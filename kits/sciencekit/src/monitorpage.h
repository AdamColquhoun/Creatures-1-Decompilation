// ---- Overview (plain English) ----
// The "Biochemistry" tab: a chart recorder for a norn's blood chemistry. A
// norn's body holds 256 chemicals (hormones, nutrients, drive chemicals...)
// whose levels, 0-255, the game simulates (biochemistry.cpp). The user picks
// four chemicals in four drop-down lists; once a second the page asks the
// game for their levels ("dde: putv chem N" four times) and draws four
// coloured lines scrolling from left to right.
// A "theme" is a named set of four chemicals (e.g. everything to do with
// hunger), kept in themes.str in the game folder; the user can add and
// remove themes (CAddThemeDlg asks for the name). Theme 0 is special: it is
// the "custom" slot that remembers chemicals picked by hand.
// Chemical names come from allchemicals.str; the page writes a filtered list
// of the useful ones to chemicals.str and fills the drop-downs from that.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Biochemistry" page CMonitorPage (reconstruction; members in src/monitorpage.cpp; the
// class name is the program's own, from its runtime-class record "CMonitorPage" 0x00416178 / 0x00416188). CScienceSheet holds it as
// m_monitorPage (+0x240; CScienceSheet::AddPages 0x004084d0 adds it first with Setup, string 0x191 "Biochemistry" / German
// "Biochemiebeobachtung"): dialog template IDD 133 (0x85, caption "Monitor") with the theme combo box 0x405, the four chemical combo
// boxes 0x404 / 0x409 / 0x40a / 0x40b, the trace frame STATIC 0x3fb, the buttons Remove 0x459 / Add 0x45a / Close 0x488 / Themes 0x48e
// (id -1 in the 1041 template). The page traces the levels of four chemicals: a memory DC with a compatible bitmap the size of the frame
// (InitBitmap), five pens (CreatePens: four trace colours, the axis pen), OnPaint blits the bitmap into the frame.
// Data files: allchemicals.str (current directory; WORD 256 + 256 CArchive CStrings: LoadAllChemicals -> m_allChemicals),
// <Main Directory>\chemicals.str (MakeChemicalsFile writes the usable names, no count, and m_chemMap / m_chemCount: name index -> chemical
// number), <Main Directory>\themes.str (WORD n + n x (CString, DWORD): SaveThemes writes the theme combo's names and m_themeData).
// FULL DECLARATION (queues 21 / 22, queue groups 21-22 prep 2026-12-18, checked against ScienceKit.exe's bytes:
// archive/match/verify_ported_g21_22.py -> archive/logs/verify-ported-g21-22.log). Replaces the minimal declaration of the queue groups
// 12-14 prep (backup archive/backups/monitorpage.h.pre-g21prep): sizeof 0xbec and the signatures of the constructor, destructor, Setup,
// StopTimer, TogglePause and Reload are kept (src/sciencesheet.{h,cpp} and the locked sciencesheet / sciencekitapp suites use them).
// Member names are INVENTED unless marked (the siblings' page names: Setup, StopTimer, TogglePause, LoadSettings, SaveSettings).
// The class spans queues 21-24. QUEUES 23 / 24 (queue groups 23-24 prep 2026-12-18, archive/match/verify_ported_g23_24.py ->
// archive/logs/verify-ported-g23-24.log): every member is declared below (the queue 21 / 22 prep's names of LoadChemicals, LoadThemes,
// InitTraceTable, ClearTrace, DrawGrid and OnThemeSelChange kept; the others invented from their bodies), the message map in
// src/monitorpage.cpp is complete (program order). The field names marked provisional by the queue 21 / 22 prep are kept (the locked
// bodies use them); their comments now say what queues 23 / 24 do with them. OnAdd's dialog is CAddThemeDlg (src/addthemedlg.h).
// IMPLEMENT_DYNCREATE(CMonitorPage, CPropertyPage) and the message map are written out in src/monitorpage.cpp.
// Constructor 0x004031e0 (EH states 0..0x1c): CPropertyPage(0x85, 0) (MFC40 439), CString m_title (486), m_axisPen (inline: CObject /
// CGdiObject / CPen vptrs, m_hObject = 0), m_pens (`eh vector constructor iterator' 0x004110a0 with the CPen() copy 0x00405eb0 and the
// ~CPen copy 0x00405fa0, 4 x 8 bytes), m_memDC (CDC() 314), m_bitmap (inline: CObject / CGdiObject / CBitmap vptrs), the two
// CStringArray (487), m_themeData (CDWordArray() 327), the two CButton, five CComboBox and one CStatic (CWnd() 509 + their vptrs), then
// vptr 0x004124e0 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont = 0, m_timerId = 1, the four trace colours).
// Destructor 0x00403600 (EMPTY body; 17 unwind states, Funeral Kit's ~CGravePage text): ~CStatic m_frame (701), ~CComboBox x5 (548),
// ~CButton x2 (542), ~CDWordArray (580), ~CStringArray x2 (707), ~CBitmap (inline copy 0x00406120), ~CDC (569), the m_pens vector
// (`eh vector destructor iterator' 0x00410f70 with 0x00405fa0), ~CPen m_axisPen (0x00405fa0), ~CString (706), ~CPropertyPage (675).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; OnInitDialog ignores
// every helper's result; LoadSettings / SaveSettings test &m_pSheet->m_registry (never NULL for a real sheet); m_running is written,
// never read; InitBitmap sizes the white fill as bmBitsPixel * height * width BYTES (bits, not bytes: eight times too large at 8 bpp)
// and ignores DrawGrid's result; MakeChemicalsFile closes neither the archive nor the file explicitly (the destructors flush and close).
// ORIGINAL BUGs: LoadAllChemicals goes on after a failed CFile::Open (the archive reads from the unopened file); SaveThemes writes
// m_themeData[i] for every combo entry without a bounds check.
// Queues 23 / 24: ORIGINAL QUIRKs: LoadThemes reads themes.str from the CURRENT directory (SaveThemes writes <Main Directory>\themes.str);
// LoadChemicals / LoadThemes close neither the archive nor the file explicitly; FillBackground deletes its stock brush (DeleteObject),
// the brush's destructor tries again; DrawGrid centres 'Time' at (m_rect.right - m_rect.left) >> 1 (without m_rect.left) and copies
// string 0x68 into a second CString; OnAdd ignores DoModal's result (a cancelled dialog's text counts too) and keeps the incremented
// m_theme when the insert fails; OnRemove selects m_theme + 1 after the removal (clamped to the last theme: it skips the theme that
// moved into the removed one's place); LoadMonitorScript ignores its argument; UpdateTrace draws nothing the first time after ClearTrace.
// ORIGINAL BUGs: OnChemSelChange reads the combo m_combos[m_chemMap[nCombo]] (a chemical number as the index of the 4-entry array) and
// its result is overwritten by ReadSelections; ReadReply indexes m_traceTable with the reply's numbers unchecked; ApplyTheme reads
// m_themeData[m_theme] unchecked; OnAdd copies the dialog's text into a 96-byte buffer without a bound (DDV_MaxChars 32 limits it).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CScienceSheet;  // src/sciencesheet.h

// The Biochemistry (chemical graph) tab.
class CMonitorPage : public CPropertyPage {  // 0xbec bytes, vtable 0x004124e0 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 / +0x88
                                             // / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00416188
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCMonitorPage;      // 0x00416188 ("CMonitorPage" 0x00416178; _GetBaseClass 0x00403180 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x00403110
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004031b0

    enum { IDD = 133 };                                // the dialog template (0x85)
    CMonitorPage();                                    // 0x004031e0 (CScienceSheet's constructor 0x00408220 builds its member)
    virtual ~CMonitorPage();                           // 0x00403600 (scalar deleting destructor 0x004035e0, vtable +0x04;
                                                       // CScienceSheet's funclets 0x0040830c / 0x004083dd)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004031d0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x004037e0 (DDX_Control: 8 controls)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00403a40
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00403a30 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00405900 (queue 24)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x004058f0 (queue 24)

    // message handlers of queue 21 (message map 0x00412358, entries 0x00412360)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00403880 WM_CREATE
    void OnDestroy();                                  // 0x00403920 WM_DESTROY
    void OnPaint();                                    // 0x00403b40 WM_PAINT: Default, then the trace bitmap into the frame
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00403c00 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00403c10 WM_QUERYNEWPALETTE (jmp CWnd::Default: HK OnPaint's text)

    // called by CScienceSheet (the siblings' names, kept: src/sciencesheet.cpp calls them)
    BOOL Setup(CScienceSheet* sheet, LPCSTR title, CFont* font);  // 0x00403c20 (ret 0xc; CScienceSheet::AddPages 0x004084d0: string 0x191)
    void StopTimer();                                  // 0x00403ca0 (CScienceSheet::OnShutdown 0x00408820, OnTimer 0x00405910)
    void TogglePause();                                // 0x00403a10 (CScienceSheet::OnPauseChange 0x00408890)
    BOOL Reload();                                     // 0x00403c80 (CScienceSheet::OnNewSubject 0x004087f0; result ignored):
                                                       // with a window, ClearTrace's result; else TRUE

    // helpers of queue 22 (callers in the comments)
    BOOL LoadSettings();                               // 0x00403cd0 (OnInitDialog): m_theme from the registry (string 0x67 "Theme")
    BOOL SaveSettings();                               // 0x00403da0 (OnDestroy): m_theme into the registry
    void LoadAllChemicals();                           // 0x00403e50 (OnInitDialog): allchemicals.str -> m_allChemicals (256)
    BOOL MakeChemicalsFile();                          // 0x00404030 (OnInitDialog): <Main Directory>\chemicals.str, m_chemMap
    BOOL SaveThemes();                                 // 0x00404330 (OnDestroy): <Main Directory>\themes.str
    BOOL InitComboPointers();                          // 0x004045f0 (OnInitDialog): m_combos -> the four chemical combo boxes
    BOOL CreatePens();                                 // 0x00404630 (OnCreate): m_pens (m_colours, m_penWidth), m_axisPen
    BOOL InitBitmap();                                 // 0x004046a0 (OnInitDialog): m_rect, m_memDC, m_bitmap (white), DrawGrid

    // helpers of queue 23 (callers in the comments)
    BOOL LoadChemicals();                              // 0x00404840 (OnInitDialog): <Main Directory>\chemicals.str (m_chemCount CArchive
                                                       // CStrings) into the 4 chemical combos
    BOOL LoadThemes();                                 // 0x00404b00 (OnInitDialog): themes.str of the CURRENT directory (WORD n + n x
                                                       // (CString, DWORD)) into the theme combo and m_themeData; m_theme = 0
    BOOL InitTraceTable();                             // 0x00404d50 (OnInitDialog): the plot rectangle m_plotLeft..m_plotBottom, m_traceTable
    BOOL ClearTrace();                                 // 0x00404de0 (OnInitDialog, ResetTrace; Reload's tail jump): white plot, blit
    BOOL FillBackground(LPCRECT lpRect, int nWidth);   // 0x00404ec0 (ret 8; ClearTrace, ScrollTrace): a WHITE_BRUSH fill of lpRect, else
                                                       // of m_traceRect (nWidth != 0: its right nWidth pixels)
    BOOL ApplyTheme();                                 // 0x00404fc0 (OnThemeSelChange, OnRemove): the theme's four chemicals selected
    BOOL ReadSelections();                             // 0x00405070 (OnChemSelChange): m_selection from the four combos
    BOOL ResetTrace();                                 // 0x004050d0 (ApplyTheme, ReadSelections, OnReset): ClearTrace, TRUE
    void UpdateTrace();                                // 0x004050e0 (OnTimer): ReadReply, ScrollTrace, the four segments, the blit
    BOOL ReadReply();                                  // 0x004052e0 (UpdateTrace): the sheet's reply -> m_lastY (m_traceTable)
    BOOL ScrollTrace();                                // 0x00405360 (UpdateTrace): ScrollDC by m_scrollStep past m_plotRight
    BOOL DrawGrid();                                   // 0x004053c0 (InitBitmap): m_traceRect, the axes, 'Time' / 'MAX' / '0'

    // queue 24: the handlers (message map 0x00412358) and their helpers
    void OnChemSelChange(int nCombo);                  // 0x00405760 (ret 4; OnSelChangeChem0..3): theme 0, ReadSelections
    BOOL LoadMonitorScript(int unused);                // 0x004057d0 (ret 4; ApplyTheme, ReadSelections pass 0): the 'putv chem' macro
    void OnTimer(UINT nIDEvent);                       // 0x00405910 WM_TIMER: UpdateTrace (StopTimer without a window)
    void OnThemeSelChange();                           // 0x00405950 CBN_SELCHANGE 0x405 (and OnInitDialog): ApplyTheme
    void OnSelChangeChem0();                           // 0x00405a50 CBN_SELCHANGE 0x404: OnChemSelChange(0)
    void OnSelChangeChem1();                           // 0x00405ad0 CBN_SELCHANGE 0x409: OnChemSelChange(1)
    void OnSelChangeChem2();                           // 0x00405ae0 CBN_SELCHANGE 0x40a: OnChemSelChange(2)
    void OnSelChangeChem3();                           // 0x00405af0 CBN_SELCHANGE 0x40b: OnChemSelChange(3)
    void OnReset();                                    // 0x00405b00 BN_CLICKED 0x40e (no control 0x40e in dialog 133): jmp ResetTrace
    void OnAdd();                                      // 0x00405b10 BN_CLICKED 0x45a: the "Add Theme" dialog (CAddThemeDlg)
    void OnRemove();                                   // 0x00405d20 BN_CLICKED 0x459: 'Remove the <name> theme ?'
    void OnCmdClose();                                 // 0x00405ea0 command 0x488: the sheet's OnClose

    static const AFX_MSGMAP messageMap;                // 0x00412358

    // The main window.
    CScienceSheet* m_pSheet;       // +0x08c the owning sheet (Setup; 0 from the constructor)
    // Tab text.
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    // Handle of this page's query macro in the game.
    LONG m_macro;                  // +0x094 the sheet's macro (OnCreate: InitMacro(1); 0 from the constructor)
    // TRUE once the macro holds the current "read four chemicals" script.
    BOOL m_scriptLoaded;           // +0x098 0 from the constructor; LoadMonitorScript: LoadScript's result (FALSE without a macro);
                                   // ReadReply reads only while it is set
    // Font for the page.
    CFont* m_pFont;                // +0x09c WM_SETFONT in OnCreate, OnSetFont (Setup; 0 from the constructor)
    // Thin black pen for the axes.
    CPen m_axisPen;                // +0x0a0 CreatePen(PS_SOLID, 0, black) (CreatePens; OnDestroy deletes it)
    // One pen per graph line.
    CPen m_pens[4];                // +0x0a8 the four traces' pens (CreatePens; OnDestroy deletes them)
    // Line colours: red, blue, green, purple (Windows colours are 0x00BBGGRR).
    COLORREF m_colours[4];         // +0x0c8 0xff (red), 0xff0000 (blue), 0x8000 (green), 0x800080 (purple) from the constructor
    // Line thickness in pixels (2).
    int m_penWidth;                // +0x0d8 the traces' pen width (OnCreate: 2)
    // Space kept free at the right of the graph (6 pixels).
    int m_margin;                  // +0x0dc OnCreate: 6 (InitTraceTable: the plot's right margin; provisional name)
    // How far the graph jumps left when it reaches the right edge (50 pixels).
    int m_scrollStep;              // +0x0e0 OnCreate: 0x32 (ScrollTrace: the trace's scroll step; provisional name)
    // Off-screen drawing surface: the graph is drawn here, then copied to the screen.
    CDC m_memDC;                   // +0x0e4 the trace buffer's memory DC (InitBitmap; OnDestroy deletes it; OnPaint's blit source)
    // The off-screen picture itself.
    CBitmap m_bitmap;              // +0x0f4 the trace buffer (InitBitmap; OnDestroy deletes it)
    // What the off-screen surface held before (put back on destroy).
    CBitmap* m_pOldBitmap;         // +0x0fc m_memDC's bitmap before InitBitmap's SelectObject (OnDestroy selects it back)
    // Size of the graph frame.
    RECT m_rect;                   // +0x100 the frame's client rectangle (InitBitmap; OnPaint's blit rectangle)
    // The plotting area inside the axes.
    RECT m_traceRect;              // +0x110 the plot rectangle (DrawGrid: m_rect less the axes' margins, inflated by -1; provisional)
    // Unused.
    CStringArray m_unusedNames;    // +0x120 constructed / destroyed only
    // TRUE right after the graph was cleared: the next tick draws no line.
    BOOL m_redraw;                 // +0x134 ClearTrace: 1; UpdateTrace clears it and draws no segment that time (provisional name)
    // Timer id requested (1).
    UINT m_timerId;                // +0x138 the timer's id (1 from the constructor; OnInitDialog: SetTimer(m_timerId, 1000 ms))
    // Id of the running 1-second timer.
    UINT m_timer;                  // +0x13c SetTimer's result (OnInitDialog; StopTimer / OnDestroy kill it)
    // The names of all 256 chemicals.
    CStringArray m_allChemicals;   // +0x140 the 256 chemical names (LoadAllChemicals)
    // The four chemical drop-down lists, as an array.
    CComboBox* m_combos[4];        // +0x154 the four chemical combo boxes (InitComboPointers)
    // TRUE during start-up, so theme 0 is not overwritten by the first theme selection.
    BOOL m_initialising;           // +0x164 OnInitDialog: 1 (OnThemeSelChange: saves theme 0's selections only when clear, then clears
                                   // it; provisional name)
    // The four chemicals being graphed (chemical numbers 0-255).
    int m_selection[4];            // +0x168 the four chemical combo selections (OnInitDialog: CB_SETCURSEL)
    // Unused.
    int m_unused178[4];            // +0x178 never used
    // The themes: each DWORD packs four chemical numbers, one per byte (lowest
    // byte = first line).
    CDWordArray m_themeData;       // +0x188 one DWORD per theme (four chemical bytes; SaveThemes; OnDestroy: RemoveAll)
    // Selected theme (index in the theme list; saved in the registry).
    int m_theme;                   // +0x19c the selected theme (LoadSettings / SaveSettings; OnInitDialog: CB_SETCURSEL)
    // Theme selected before the current one.
    int m_lastTheme;               // +0x1a0 OnInitDialog: m_theme
    // Chemical level (0-255) -> y pixel of the graph.
    int m_traceTable[256];         // +0x1a4 value -> y (InitTraceTable; ReadReply; provisional name)
    // The newest y position of each line.
    int m_lastY[4];                // +0x5a4 OnInitDialog: m_plotBottom; ReadReply: the LATEST y of each trace (provisional name)
    // The previous y position of each line.
    int m_y[4];                    // +0x5b4 OnInitDialog: m_plotBottom; the PREVIOUS y (UpdateTrace draws m_y -> m_lastY, then copies
                                   // m_lastY here; provisional name)
    // Drop-down entry number -> chemical number (only useful chemicals are listed).
    int m_chemMap[256];            // +0x5c4 combo entry -> chemical number (MakeChemicalsFile)
    // Number of entries in the drop-down lists.
    int m_chemCount;               // +0x9c4 the names written to chemicals.str (MakeChemicalsFile)
    // The four edges of the area the lines are drawn in.
    int m_plotLeft;                // +0x9c8 InitTraceTable: m_traceRect.left + m_penWidth (provisional name)
    int m_plotTop;                 // +0x9cc InitTraceTable: m_traceRect.top + m_penWidth (provisional name)
    int m_plotRight;               // +0x9d0 InitTraceTable: m_traceRect.right - m_margin - m_penWidth - 4 (provisional name)
    int m_plotBottom;              // +0x9d4 InitTraceTable: m_traceRect.bottom - m_penWidth (OnInitDialog reads it; provisional name)
    // x where the newest line segment ends.
    int m_cursorX;                 // +0x9d8 ClearTrace: m_plotLeft; UpdateTrace: m_scrollX + 4 (the segments' end; provisional name)
    // x where the newest line segment starts.
    int m_scrollX;                 // +0x9dc ClearTrace: m_plotLeft; the segments' start (UpdateTrace: m_cursorX after drawing;
                                   // ScrollTrace: - m_scrollStep past m_plotRight; provisional name)
    // TRUE while the kit is paused: no updates.
    BOOL m_paused;                 // +0x9e0 the sheet's pause state (OnInitDialog: IsSheetPaused; TogglePause)
    BOOL m_running;                // +0x9e4 !m_paused (TogglePause; never read)
    // TRUE while the update timer exists.
    BOOL m_timerRunning;           // +0x9e8 OnInitDialog: TRUE; StopTimer: FALSE (Setup: FALSE)
    // the controls: separate members (the constructor builds each inline, no vector constructor), in DoDataExchange's order
    CButton m_removeButton;        // +0x9ec control 0x459 'Remove'
    CButton m_addButton;           // +0xa2c control 0x45a 'Add'
    CComboBox m_themeCombo;        // +0xa6c control 0x405: the themes
    CComboBox m_chemCombo0;        // +0xaac control 0x404: chemical 1
    CComboBox m_chemCombo1;        // +0xaec control 0x409: chemical 2
    CComboBox m_chemCombo2;        // +0xb2c control 0x40a: chemical 3
    CComboBox m_chemCombo3;        // +0xb6c control 0x40b: chemical 4
    CStatic m_frame;               // +0xbac control 0x3fb: the trace frame
};
VALIDATE_SIZE(CMonitorPage, 0xbec);
VALIDATE_OFFSET(CMonitorPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CMonitorPage, m_title, 0x90);
VALIDATE_OFFSET(CMonitorPage, m_macro, 0x94);
VALIDATE_OFFSET(CMonitorPage, m_scriptLoaded, 0x98);
VALIDATE_OFFSET(CMonitorPage, m_pFont, 0x9c);
VALIDATE_OFFSET(CMonitorPage, m_axisPen, 0xa0);
VALIDATE_OFFSET(CMonitorPage, m_pens, 0xa8);
VALIDATE_OFFSET(CMonitorPage, m_colours, 0xc8);
VALIDATE_OFFSET(CMonitorPage, m_penWidth, 0xd8);
VALIDATE_OFFSET(CMonitorPage, m_margin, 0xdc);
VALIDATE_OFFSET(CMonitorPage, m_scrollStep, 0xe0);
VALIDATE_OFFSET(CMonitorPage, m_memDC, 0xe4);
VALIDATE_OFFSET(CMonitorPage, m_bitmap, 0xf4);
VALIDATE_OFFSET(CMonitorPage, m_pOldBitmap, 0xfc);
VALIDATE_OFFSET(CMonitorPage, m_rect, 0x100);
VALIDATE_OFFSET(CMonitorPage, m_traceRect, 0x110);
VALIDATE_OFFSET(CMonitorPage, m_unusedNames, 0x120);
VALIDATE_OFFSET(CMonitorPage, m_redraw, 0x134);
VALIDATE_OFFSET(CMonitorPage, m_timerId, 0x138);
VALIDATE_OFFSET(CMonitorPage, m_timer, 0x13c);
VALIDATE_OFFSET(CMonitorPage, m_allChemicals, 0x140);
VALIDATE_OFFSET(CMonitorPage, m_combos, 0x154);
VALIDATE_OFFSET(CMonitorPage, m_initialising, 0x164);
VALIDATE_OFFSET(CMonitorPage, m_selection, 0x168);
VALIDATE_OFFSET(CMonitorPage, m_unused178, 0x178);
VALIDATE_OFFSET(CMonitorPage, m_themeData, 0x188);
VALIDATE_OFFSET(CMonitorPage, m_theme, 0x19c);
VALIDATE_OFFSET(CMonitorPage, m_lastTheme, 0x1a0);
VALIDATE_OFFSET(CMonitorPage, m_traceTable, 0x1a4);
VALIDATE_OFFSET(CMonitorPage, m_lastY, 0x5a4);
VALIDATE_OFFSET(CMonitorPage, m_y, 0x5b4);
VALIDATE_OFFSET(CMonitorPage, m_chemMap, 0x5c4);
VALIDATE_OFFSET(CMonitorPage, m_chemCount, 0x9c4);
VALIDATE_OFFSET(CMonitorPage, m_plotLeft, 0x9c8);
VALIDATE_OFFSET(CMonitorPage, m_plotBottom, 0x9d4);
VALIDATE_OFFSET(CMonitorPage, m_cursorX, 0x9d8);
VALIDATE_OFFSET(CMonitorPage, m_scrollX, 0x9dc);
VALIDATE_OFFSET(CMonitorPage, m_paused, 0x9e0);
VALIDATE_OFFSET(CMonitorPage, m_running, 0x9e4);
VALIDATE_OFFSET(CMonitorPage, m_timerRunning, 0x9e8);
VALIDATE_OFFSET(CMonitorPage, m_removeButton, 0x9ec);
VALIDATE_OFFSET(CMonitorPage, m_addButton, 0xa2c);
VALIDATE_OFFSET(CMonitorPage, m_themeCombo, 0xa6c);
VALIDATE_OFFSET(CMonitorPage, m_chemCombo0, 0xaac);
VALIDATE_OFFSET(CMonitorPage, m_chemCombo1, 0xaec);
VALIDATE_OFFSET(CMonitorPage, m_chemCombo2, 0xb2c);
VALIDATE_OFFSET(CMonitorPage, m_chemCombo3, 0xb6c);
VALIDATE_OFFSET(CMonitorPage, m_frame, 0xbac);
