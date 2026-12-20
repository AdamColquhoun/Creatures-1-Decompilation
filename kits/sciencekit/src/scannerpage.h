// ---- Overview (plain English) ----
// The "Brain scanner" tab. A norn's brain is a set of "lobes", each a
// rectangle of neurons laid out on a 64 x 64 grid (see the game's brain.cpp).
// Once a second this page asks the game which neurons are active and paints a
// small coloured "+" on a picture of the brain (Scanner.bmp) for each one,
// brighter colours for stronger activity. Before each update the picture is
// reset from a saved clean copy.
// The request goes through a mode-2 macro: the game answers it by calling the
// creature's CBrain::Query, which lists every active neuron as three
// characters: its x, its y and its activity level / 16, each offset by '0'.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Brain scanner" page CScannerPage (reconstruction; members in src/scannerpage.cpp;
// the class name is the program's own, from its runtime-class record "CScannerPage" 0x00416060 / 0x00416070). CScienceSheet holds it as
// m_scannerPage (+0xe2c; CScienceSheet::AddPages 0x004084d0 adds it third with Setup, string 0x192 "Brain scanner" / German
// "Gehirn-Scanner"): dialog template IDD 134 (0x86, "Monitor" / "Beobachten") with one picture frame (control 0x3fb, m_frame) and the
// close button (ON_COMMAND 0x488). OnCreate gets a macro from the sheet (InitMacro(2)); OnInitDialog creates the picture (a CDIBStatic
// showing "Scanner.bmp", game/scanner.bmp 336 x 241) in the frame, sets the 16 colours (InitColours), keeps a copy of its pixels
// (SaveBackground), lays out the 64 x 48 cell grid (InitPositions: cell (row, col) at (8 + 4 row, 5 + 4 col)), starts a 1000 ms timer
// and loads the macro "inst," + "setv var0 1," + "endm" (LoadLobeScript). Every tick (OnTimer, unless paused) UpdateDisplay asks the game
// for the reply (ReadActivity: digit triples "xyv" into the 64 x 64 activity grid, after restoring the background), marks every
// non-zero cell of the first 48 columns with a plus-shaped 5-pixel mark in colour m_colours[value] (PlotCell), then redraws the picture.
// FULL DECLARATION (queues 15 / 16, queue groups 15-16 prep 2026-12-13, checked against ScienceKit.exe's bytes:
// archive/match/verify_ported_g15_16.py -> archive/logs/verify-ported-g15-16.log). Replaces the minimal declaration of the queue groups
// 12-14 prep (backup archive/backups/scannerpage.h.pre-g15prep): sizeof 0x7194 and the signatures of the constructor, destructor, Setup,
// StopTimer, TogglePause and Reload are kept (src/sciencesheet.{h,cpp} and the locked sciencesheet / sciencekitapp suites use them).
// Member names are INVENTED unless marked (Health Kit's CScannerPage names where the member is the same; the siblings' page names:
// Setup, StopTimer, TogglePause, SaveSettings, InitPage, Reload, OnCmdClose).
// IMPLEMENT_DYNCREATE(CScannerPage, CPropertyPage) and the message map are written out in src/scannerpage.cpp.
// Constructor 0x004010d0 (EH states 0..4): CPropertyPage(0x86, 0) (MFC40 439), CString m_title (486), the inline CPoint() copy 0x00401ae0
// over m_cellPos (0xc00 times), CDIBStatic m_picture (0x0040c440), CStatic m_frame (CWnd() MFC40 509 + vptr 0x004121f0), then vptr
// 0x004120f8 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont, m_savedBits = 0). Everything else is left unset by the
// constructor (m_nextTimerId too: OnCreate sets it to 0).
// Destructor 0x00401210 (empty body; Funeral Kit's ~CUnMarkedPage text): ~CStatic m_frame (701), ~CDIBStatic (0x0040c500), ~CString (706),
// ~CPropertyPage (675).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; OnInitDialog returns
// TRUE when the picture's Create fails (no timer) and ignores the helpers' results; InitInterval and SaveSettings test
// &m_pSheet->m_registry (never NULL for a real sheet); InitInterval ignores LoadSettings' result; m_running is written, never read;
// TogglePause does not update it (Health Kit's does); the message map lists the palette pair twice; Reload returns TRUE always.
// ORIGINAL BUGs: ReadActivity trusts the reply (no range check: a digit triple outside 0..63 indexes past m_activity; a triple's second /
// third character is read past a terminating NUL); UpdateDisplay indexes the 16-byte m_colours with the cell's value unchecked (a value
// above 15 reads m_cellPos' bytes); PlotCell has no bounds check (the mark's neighbours of a cell on the picture's edge, or a position
// outside it, are written outside the pixels).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CScienceSheet;  // src/sciencesheet.h

// The Brain scanner tab of the Science Kit.
class CScannerPage : public CPropertyPage {  // 0x7194 bytes, vtable 0x004120f8 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                             // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00416070
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCScannerPage;      // 0x00416070 ("CScannerPage" 0x00416060; _GetBaseClass 0x00401070 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x00401000
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004010a0

    enum { IDD = 134 };                                // the dialog template (0x86)
    CScannerPage();                                    // 0x004010d0 (CScienceSheet's constructor 0x00408220 builds its member)
    virtual ~CScannerPage();                           // 0x00401210 (scalar deleting destructor 0x004011f0, vtable +0x04;
                                                       // CScienceSheet's destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004010c0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x004012b0 (DDX_Control 0x3fb, m_frame)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x004013b0
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x004013a0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00401a40 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00401a30 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x00412000, entries 0x00412008)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x004012d0 WM_CREATE
    void OnDestroy();                                  // 0x00401350 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x00401a50 WM_TIMER
    void OnPaint();                                    // 0x004014c0 WM_PAINT (jmp CWnd::Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x004014d0 WM_PALETTECHANGED (listed twice)
    BOOL OnQueryNewPalette();                          // 0x004014e0 WM_QUERYNEWPALETTE (jmp m_picture.OnQueryNewPalette; listed twice)
    void OnCmdClose();                                 // 0x00401a90 ON_COMMAND(0x488): m_pSheet->OnClose()

    // called by CScienceSheet (the siblings' names, kept: src/sciencesheet.cpp calls them)
    BOOL Setup(CScienceSheet* sheet, LPCSTR title, CFont* font);  // 0x004014f0 (ret 0xc; CScienceSheet::AddPages 0x004084d0: string 0x192)
    void StopTimer();                                  // 0x00401490 (CScienceSheet::OnShutdown 0x00408820, OnTimer)
    void TogglePause();                                // 0x004017b0 (CScienceSheet::OnPauseChange 0x00408890)
    BOOL Reload();                                     // 0x004017e0 (CScienceSheet::OnNewSubject 0x004087f0; invented name; result
                                                       // ignored)

    // helpers (callers in the comments)
    BOOL InitInterval();                               // 0x00401550 (OnInitDialog): &m_pSheet->m_registry != NULL -> m_interval = 1000,
                                                       // LoadSettings
    BOOL SaveSettings();                               // 0x00401580 (OnDestroy): &m_pSheet->m_registry != NULL
    BOOL InitPositions();                              // 0x004015a0 (OnInitDialog): m_cellPos[row * 48 + col] = (8 + 4 row, 5 + 4 col)
    BOOL InitColours();                                // 0x004015e0 (OnInitDialog): the 16 palette indexes of m_colours
    BOOL SaveBackground();                             // 0x00401660 (OnInitDialog): m_savedBits = a copy of the picture's pixels
    BOOL RestoreBackground();                          // 0x004016c0 (ClearPicture): the copy back into the picture
    void PlotCell(int row, int col, BYTE colour);      // 0x00401700 (UpdateDisplay; ret 0xc): the plus-shaped mark at m_cellPos[row][col]
    BOOL ClearDisplay();                               // 0x00401760 (OnInitDialog, Reload): ClearPicture
    BOOL ClearPicture();                               // 0x00401770 (ClearDisplay, ReadActivity): RestoreBackground
    BOOL InitPage();                                   // 0x00401780 (OnInitDialog): return TRUE
    BOOL ClearActivity();                              // 0x00401790 (Reload, ReadActivity): m_activity = 0
    BOOL LoadSettings();                               // 0x004017d0 (InitInterval): return TRUE (InitPage's text)
    void UpdateDisplay();                              // 0x00401820 (OnTimer, Reload)
    BOOL ReadActivity();                               // 0x00401880 (UpdateDisplay)
    void RedrawPicture();                              // 0x00401900 (UpdateDisplay): m_picture.Draw(NULL, 0, 0)
    BOOL LoadLobeScript();                             // 0x00401920 (OnInitDialog, Reload): 0x1060 bytes of locals (__chkstk)

    static const AFX_MSGMAP messageMap;                // 0x00412000

    // The main window.
    CScienceSheet* m_pSheet;       // +0x08c the owning sheet (Setup; 0 from the constructor)
    // Tab text.
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    // Handle of this page's brain-query macro in the game.
    LONG m_macro;                  // +0x094 the sheet's macro (OnCreate: InitMacro(2); 0 from the constructor)
    // TRUE once the macro has its script; replies are only asked for then.
    BOOL m_scriptLoaded;           // +0x098 LoadLobeScript's result (ReadActivity needs it; 0 from the constructor)
    // Font for the page.
    CFont* m_pFont;                // +0x09c WM_SETFONT in OnCreate, OnSetFont (Setup; 0 from the constructor)
    // Palette colour for each activity level 0-15.
    BYTE m_colours[16];            // +0x0a0 palette indexes by cell value (InitColours: 25 29 2b 67 6b 72 80 82 86 a9 ac b5 bc bd e4 f2 hex)
    // Pixel position of each grid cell in the picture; index = x * 48 + y
    // (brain x across, brain y down; only y < 48 is drawn).
    CPoint m_cellPos[64 * 48];     // +0x0b0 each cell's pixel position in the picture, row-major (InitPositions)
    // Latest activity per grid cell, [x][y], 0 = inactive.
    BYTE m_activity[64][64];       // +0x60b0 the reply's activity grid (ClearActivity, ReadActivity; UpdateDisplay reads columns 0..47)
    DWORD m_unused70b0[8];         // +0x70b0 never used
    // The brain picture.
    CDIBStatic m_picture;          // +0x70d0 the picture ("Scanner.bmp"; OnInitDialog: Create)
    // Size of the saved clean picture in bytes.
    DWORD m_savedSize;             // +0x7134 the picture's biSizeImage (SaveBackground)
    // Clean copy of the picture, used to wipe old marks.
    BYTE* m_savedBits;             // +0x7138 a copy of the picture's pixels (SaveBackground; OnDestroy deletes it; 0 from the constructor)
    // Counter used to make timer ids.
    UINT m_nextTimerId;            // +0x713c the last timer id (OnCreate: 0; OnInitDialog: SetTimer(++m_nextTimerId))
    // Id of the 1-second refresh timer.
    UINT m_timer;                  // +0x7140 the timer (OnInitDialog; OnTimer's id; StopTimer / OnDestroy kill it)
    // Refresh period in milliseconds (always 1000).
    UINT m_interval;               // +0x7144 the timer's period (InitInterval: 1000)
    // TRUE while the refresh timer exists.
    BOOL m_timerRunning;           // +0x7148 OnInitDialog: TRUE; StopTimer: FALSE (Setup: FALSE)
    // TRUE while the kit is paused: no refreshing.
    BOOL m_paused;                 // +0x714c the sheet's pause state (OnInitDialog: IsSheetPaused; TogglePause); OnTimer skips while set
    BOOL m_running;                // +0x7150 !m_paused (OnInitDialog only; never read)
    // Placeholder control the picture is created in.
    CStatic m_frame;               // +0x7154 control 0x3fb (the picture's parent)
};
VALIDATE_SIZE(CScannerPage, 0x7194);
VALIDATE_OFFSET(CScannerPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CScannerPage, m_title, 0x90);
VALIDATE_OFFSET(CScannerPage, m_macro, 0x94);
VALIDATE_OFFSET(CScannerPage, m_scriptLoaded, 0x98);
VALIDATE_OFFSET(CScannerPage, m_pFont, 0x9c);
VALIDATE_OFFSET(CScannerPage, m_colours, 0xa0);
VALIDATE_OFFSET(CScannerPage, m_cellPos, 0xb0);
VALIDATE_OFFSET(CScannerPage, m_activity, 0x60b0);
VALIDATE_OFFSET(CScannerPage, m_unused70b0, 0x70b0);
VALIDATE_OFFSET(CScannerPage, m_picture, 0x70d0);
VALIDATE_OFFSET(CScannerPage, m_savedSize, 0x7134);
VALIDATE_OFFSET(CScannerPage, m_savedBits, 0x7138);
VALIDATE_OFFSET(CScannerPage, m_nextTimerId, 0x713c);
VALIDATE_OFFSET(CScannerPage, m_timer, 0x7140);
VALIDATE_OFFSET(CScannerPage, m_interval, 0x7144);
VALIDATE_OFFSET(CScannerPage, m_timerRunning, 0x7148);
VALIDATE_OFFSET(CScannerPage, m_paused, 0x714c);
VALIDATE_OFFSET(CScannerPage, m_running, 0x7150);
VALIDATE_OFFSET(CScannerPage, m_frame, 0x7154);
