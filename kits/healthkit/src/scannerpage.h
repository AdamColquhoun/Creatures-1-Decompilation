// ---- Overview (plain English) ----
// The "Brain activity" tab: a picture of a brain ("Lobes.bmp") on which six regions, one per brain
// lobe of the selected norn, glow brighter or darker once a second according to how active the
// neurons in that lobe are. The game is asked for the lobes' positions once ("dde: lobe") and then,
// every second, for a list of active neurons and their state.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") "Brain activity" page CScannerPage (reconstruction; members in src/scannerpage.cpp; the
// class name is the program's own, from its runtime-class record "CScannerPage" 0x00416550 / 0x00416560). CHealthSheet holds it as
// m_scannerPage (+0x2b80; CHealthSheet::AddPages 0x00410100 adds it with Setup, string 0x70 "Brain activity"): dialog template IDD 134
// (0x86, "Monitor") with one picture frame (control 0x3fb, m_frame) and the close button (ON_COMMAND 0x463). OnCreate gets a macro from
// the sheet (InitMacro); OnInitDialog creates the picture (a CDIBStatic showing "Lobes.bmp") in the frame, keeps a copy of its pixels
// (SaveBackground), asks the game for the six brain lobes' rectangles (LoadLobes: "dde: lobe,endm", then the sprites "Lobes.spr",
// LoadSpriteFile), starts a 1000 ms timer and loads the macro "inst," + "setv var0 1," + "endm" (LoadLobeScript). Every tick (OnTimer,
// unless paused) UpdateDisplay asks the game for the reply (ReadActivity: digit triples "xyv" into the 64 x 64 activity grid), restores
// the background and draws lobe i's sprite at m_drawPos[i] with the frame (sum of the grid over the lobe's rectangle, divided by its area
// unless flag bit 0, + 1) >> 1, then redraws the picture.
// FULL DECLARATION (queues 24 / 25, queue groups 24-25 prep 2026-12-12, checked against HealthKit.exe's bytes:
// archive/match/verify_ported_g24_25.py -> archive/logs/verify-ported-g24-25.log). Replaces the minimal declaration of the queue groups
// 18-19 prep (backup archive/backups/src.pre-g24prep/scannerpage.h): sizeof 0x133c and the signatures of the constructor, destructor,
// Setup, StopTimer and TogglePause are kept (src/healthsheet.{h,cpp} and the locked healthsheet / healthkitapp suites use them).
// Member names are INVENTED unless marked (the siblings' page names: Setup, StopTimer, TogglePause, SaveSettings, InitPage,
// LoadSpriteFile, SaveSpriteFile, OnCmdClose).
// IMPLEMENT_DYNCREATE(CScannerPage, CPropertyPage) and the message map are written out in src/scannerpage.cpp.
// Constructor 0x0040ae20 (EH states 0..5): CPropertyPage(0x86, 0) (MFC40 439), CString m_title (486), the inline CPoint() / CSize()
// copies 0x0040c0c0 / 0x0040c0b0 over m_lobePos / m_lobeSize, the six CPhasedSprites (the EH `vector constructor iterator' 0x00410e30
// with CPhasedSprite's constructor 0x004061c0 / destructor 0x00406270), CPoint() over m_drawPos, CDIBStatic m_picture (0x0040a1d0),
// CStatic m_frame (CWnd() MFC40 509 + vptr 0x00412260), then vptr 0x00412f60 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont,
// m_savedBits, m_pBits = 0, m_nextTimerId = 1, m_drawPos = the six fixed points). Everything else is left unset by the constructor.
// Destructor 0x0040b040 (empty body): ~CStatic m_frame (701), ~CDIBStatic (0x0040a290), the sprites (`vector destructor iterator'
// 0x00410d00 with 0x00406270), ~CString (706), ~CPropertyPage (675).
// UNREFERENCED members (no caller, no vtable / message-map entry; kept as the program has them): ClearDisplay 0x0040b790, InitPage
// 0x0040b7d0, ReloadScript 0x0040b800, Unused5 0x0040baf0 (empty, RET 0x14), LoadLobeBitmaps 0x0040bb40 ("lobe0".."lobe5", 8 frames
// each), LoadLobeSprites 0x0040bbe0 / SaveLobeSprites 0x0040bd80 ("Lobe_0.spr".."Lobe_5.spr"), SaveSpriteFile 0x0040bef0 ("Lobes.spr").
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; OnInitDialog returns
// TRUE when the picture's Create fails (no timer) and ignores SaveBackground's / LoadLobes' / InitInterval's results; InitInterval and
// SaveSettings test &m_pSheet->m_registry (never NULL for a real sheet); m_running is written, never read; RedrawPicture's client
// rectangle is unused. ORIGINAL BUGs: LoadLobes / UpdateDisplay / ReadActivity trust the reply (no range checks: a lobe rectangle or a
// digit triple outside 0..63 indexes past m_activity), UpdateDisplay divides by the lobe's area unchecked (a lobe of width or height 0
// with flag bit 0 clear: integer division by zero); SaveSpriteFile writes the archive even when the file did not open.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "phasedsprite.h"

class CHealthSheet;  // src/healthsheet.h

// One tab of the sheet. m_activity is a 64 x 64 map of the brain's neurons (the game places every
// lobe's neurons on such a grid); each lobe is a rectangle on it.
class CScannerPage : public CPropertyPage {  // 0x133c bytes, vtable 0x00412f60 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                             // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00416560
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCScannerPage;      // 0x00416560 ("CScannerPage" 0x00416550; _GetBaseClass 0x0040adc0 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x0040ad50
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040adf0

    enum { IDD = 134 };                                // the dialog template (0x86)
    CScannerPage();                                    // 0x0040ae20 (CHealthSheet's constructors build its member)
    virtual ~CScannerPage();                           // 0x0040b040 (scalar deleting destructor 0x0040b020, vtable +0x04; CHealthSheet's
                                                       // destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040ae10
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x0040b100 (DDX_Control 0x3fb, m_frame)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x0040b220
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x0040b210 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x0040bae0 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x0040bad0 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x00412e98, entries 0x00412ea0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040b120 WM_CREATE
    void OnDestroy();                                  // 0x0040b1a0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x0040bb00 WM_TIMER
    void OnPaint();                                    // 0x0040b310 WM_PAINT (jmp CWnd::Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040b320 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040b330 WM_QUERYNEWPALETTE (jmp m_picture.OnQueryNewPalette)
    void OnCmdClose();                                 // 0x0040c0a0 ON_COMMAND(0x463): m_pSheet->OnClose()

    // called by CHealthSheet (the siblings' names, kept: src/healthsheet.cpp calls them)
    BOOL Setup(CHealthSheet* sheet, LPCSTR title, CFont* font);  // 0x0040b340 (ret 0xc; CHealthSheet::AddPages 0x00410100: string 0x70)
    void StopTimer();                                  // 0x0040b2e0 (CHealthSheet::OnShutdown 0x004100a0, OnTimer)
    void TogglePause();                                // 0x0040b7a0 (CHealthSheet::OnPauseChange 0x00410430)

    // helpers (callers in the comments)
    BOOL InitInterval();                               // 0x0040b3a0 (OnInitDialog): &m_pSheet->m_registry != NULL -> m_interval = 1000
    BOOL SaveSettings();                               // 0x0040b3c0 (OnDestroy): &m_pSheet->m_registry != NULL
    BOOL LoadLobes();                                  // 0x0040b3e0 (OnInitDialog): the lobes' rectangles from the game, LoadSpriteFile
    BOOL LoadSpriteFile();                             // 0x0040b4e0 (LoadLobes): "Lobes.spr" (WORD, DWORD m_bitsSize, six sprites)
    BOOL SaveBackground();                             // 0x0040b6f0 (OnInitDialog): m_savedBits = a copy of the picture's pixels
    BOOL RestoreBackground();                          // 0x0040b750 (ClearPicture): the copy back into the picture
    BOOL ClearPicture();                               // 0x0040b7c0 (ReadActivity, ClearDisplay): RestoreBackground
    BOOL ClearActivity();                              // 0x0040b7e0 (ReadActivity): m_activity = 0
    void UpdateDisplay();                              // 0x0040b810 (OnTimer)
    BOOL ReadActivity();                               // 0x0040b910 (UpdateDisplay)
    void RedrawPicture();                              // 0x0040b990 (UpdateDisplay)
    BOOL LoadLobeScript();                             // 0x0040b9c0 (OnInitDialog, ReloadScript): 0x1060 bytes of locals (__chkstk)

    // UNREFERENCED members (no caller in HealthKit.exe; invented names)
    BOOL ClearDisplay();                               // 0x0040b790: ClearPicture
    BOOL InitPage();                                   // 0x0040b7d0: return TRUE
    BOOL ReloadScript();                               // 0x0040b800: LoadLobeScript
    void Unused5(UINT a, UINT b, UINT c, UINT d, UINT e);  // 0x0040baf0: empty (RET 0x14)
    BOOL LoadLobeBitmaps();                            // 0x0040bb40: m_lobes[i].LoadFrames("lobe<i>", 8)
    BOOL LoadLobeSprites();                            // 0x0040bbe0: "Lobe_0.spr".."Lobe_5.spr" read
    void SaveLobeSprites();                            // 0x0040bd80: "Lobe_0.spr".."Lobe_5.spr" written
    void SaveSpriteFile();                             // 0x0040bef0: "Lobes.spr" written

    static const AFX_MSGMAP messageMap;                // 0x00412e98

    CHealthSheet* m_pSheet;        // +0x08c the owning sheet (Setup; 0 from the constructor)
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    LONG m_macro;                  // +0x094 the sheet's macro (OnCreate: InitMacro(1); LoadLobes: InitMacro(2); 0 from the constructor)
    BOOL m_scriptLoaded;           // +0x098 LoadLobeScript's result (ReadActivity needs it; 0 from the constructor)
    CPoint m_lobePos[6];           // +0x09c the lobes' top-left grid cells (LoadLobes; x = the grid's first index)
    CSize m_lobeSize[6];           // +0x0cc their widths / heights in grid cells (LoadLobes)
    BYTE m_lobeFlags[6];           // +0x0fc bit 0: the lobe's sum is not divided by its area (LoadLobes)
    BYTE m_pad102[2];              // +0x102 never used
    int m_lobeArea[6];             // +0x104 width * height (LoadLobes)
    int m_lobeFrame[6];            // +0x11c the frame drawn last (UpdateDisplay; never read)
    BOOL m_timerRunning;           // +0x134 OnInitDialog: TRUE; StopTimer: FALSE (Setup: FALSE)
    CFont* m_pFont;                // +0x138 WM_SETFONT in OnCreate, OnSetFont (Setup; 0 from the constructor)
    BYTE m_activity[64][64];       // +0x13c the reply's activity grid (ClearActivity, ReadActivity)
    CPhasedSprite m_lobes[6];      // +0x113c the lobes' sprites (LoadSpriteFile: frames into m_pBits)
    CPoint m_drawPos[6];           // +0x122c where each lobe's sprite is drawn (the constructor: (18, 6), (172, 25), (199, 116), (103, 124),
                                   //         (25, 149), (9, 72))
    DWORD m_bitsSize;              // +0x125c the sprites' pixel block size (LoadSpriteFile / LoadLobeSprites)
    BYTE* m_pBits;                 // +0x1260 the sprites' pixel block (LoadSpriteFile; OnDestroy deletes it; 0 from the constructor)
    DWORD m_unused1264[4];         // +0x1264 never used
    CDIBStatic m_picture;          // +0x1274 the picture ("Lobes.bmp"; OnInitDialog: Create)
    DWORD m_savedSize;             // +0x12d8 the picture's biSizeImage (SaveBackground)
    BYTE* m_savedBits;             // +0x12dc a copy of the picture's pixels (SaveBackground; OnDestroy deletes it; 0 from the constructor)
    UINT m_nextTimerId;            // +0x12e0 the next timer id (the constructor: 1; OnInitDialog: SetTimer(m_nextTimerId++))
    UINT m_timer;                  // +0x12e4 the timer (OnInitDialog; OnTimer's id; StopTimer / OnDestroy kill it)
    UINT m_interval;               // +0x12e8 the timer's period (InitInterval: 1000)
    DWORD m_unused12ec[2];         // +0x12ec never used
    BOOL m_paused;                 // +0x12f4 the sheet's pause state (OnInitDialog: IsSheetPaused; TogglePause); OnTimer skips while set
    BOOL m_running;                // +0x12f8 !m_paused after TogglePause (never read)
    CStatic m_frame;               // +0x12fc control 0x3fb (the picture's parent)
};
VALIDATE_SIZE(CScannerPage, 0x133c);
VALIDATE_OFFSET(CScannerPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CScannerPage, m_title, 0x90);
VALIDATE_OFFSET(CScannerPage, m_macro, 0x94);
VALIDATE_OFFSET(CScannerPage, m_scriptLoaded, 0x98);
VALIDATE_OFFSET(CScannerPage, m_lobePos, 0x9c);
VALIDATE_OFFSET(CScannerPage, m_lobeSize, 0xcc);
VALIDATE_OFFSET(CScannerPage, m_lobeFlags, 0xfc);
VALIDATE_OFFSET(CScannerPage, m_pad102, 0x102);
VALIDATE_OFFSET(CScannerPage, m_lobeArea, 0x104);
VALIDATE_OFFSET(CScannerPage, m_lobeFrame, 0x11c);
VALIDATE_OFFSET(CScannerPage, m_timerRunning, 0x134);
VALIDATE_OFFSET(CScannerPage, m_pFont, 0x138);
VALIDATE_OFFSET(CScannerPage, m_activity, 0x13c);
VALIDATE_OFFSET(CScannerPage, m_lobes, 0x113c);
VALIDATE_OFFSET(CScannerPage, m_drawPos, 0x122c);
VALIDATE_OFFSET(CScannerPage, m_bitsSize, 0x125c);
VALIDATE_OFFSET(CScannerPage, m_pBits, 0x1260);
VALIDATE_OFFSET(CScannerPage, m_unused1264, 0x1264);
VALIDATE_OFFSET(CScannerPage, m_picture, 0x1274);
VALIDATE_OFFSET(CScannerPage, m_savedSize, 0x12d8);
VALIDATE_OFFSET(CScannerPage, m_savedBits, 0x12dc);
VALIDATE_OFFSET(CScannerPage, m_nextTimerId, 0x12e0);
VALIDATE_OFFSET(CScannerPage, m_timer, 0x12e4);
VALIDATE_OFFSET(CScannerPage, m_interval, 0x12e8);
VALIDATE_OFFSET(CScannerPage, m_unused12ec, 0x12ec);
VALIDATE_OFFSET(CScannerPage, m_paused, 0x12f4);
VALIDATE_OFFSET(CScannerPage, m_running, 0x12f8);
VALIDATE_OFFSET(CScannerPage, m_frame, 0x12fc);
