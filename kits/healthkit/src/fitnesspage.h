// ---- Overview (plain English) ----
// The "Fitness page" tab: a picture of a norn's body ("Skeleton.bmp") with a beating heart, a blinking
// eye, a scrolling heart trace (like a hospital ECG monitor) and a thermometer. Once a second it asks
// the game for four chemical levels of the selected creature: chemical 62 sets the heart rate, 59 the
// height of the heartbeat spikes, and 4 and 5 push the thermometer down and up. Every 50 ms it draws the
// next 4-pixel step of the trace and animates the heart.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") "Fitness page" CFitnessPage (reconstruction; members in src/fitnesspage.cpp; the class
// name is the program's own, from its runtime-class record "CFitnessPage" 0x004165ec / 0x00416600). CHealthSheet holds it as
// m_fitnessPage (+0x240; CHealthSheet::AddPages 0x00410100 adds it first with Setup, string 0x6e "Fitness page"): dialog template IDD 138
// (0x8a, "Fitness") with one picture frame (control 0x3fb, m_frame) and the close button (ON_COMMAND 0x463). OnCreate gets a macro from
// the sheet (InitMacro); OnInitDialog creates the picture (a CDIBStatic showing "Skeleton.bmp") in the frame, sets up the thermometer
// strip (InitThermRect, "Therm.bmp") and the ECG trace columns (InitPalette), loads the heart / blink sprites ("Hearts.spr",
// "Blink.spr"), keeps a copy of the picture's pixels (SaveBackground), fills three 256-entry tables (heart period, trace amplitude,
// temperature offset), starts two timers (1000 ms: the thermometer, 50 ms: the heart trace) and loads the chemical macro
// "inst,dde: putv chem 62,dde: putv chem 59,dde: putv chem 4,dde: putv chem 5,endm" (LoadHeartScript). The 1000 ms timer reads the
// game's four numbers (ReadReply: indices into the tables) and moves the thermometer (UpdateThermometer); the 50 ms timer animates the
// heart sprite and draws one 4-pixel step of the ECG trace (Tick -> DrawBeat: QRS spikes for m_beatCount 5..1, flat otherwise, the
// columns behind the pen fading out: FadeTrace).
// FULL DECLARATION (queues 26 / 27 / 28, queue groups 26-28 prep 2026-12-13, checked against HealthKit.exe's bytes:
// archive/match/verify_ported_g26_28.py -> archive/logs/verify-ported-g26-28.log). Replaces the minimal declaration of the queue groups
// 18-19 prep (backup archive/backups/src.pre-g26prep/fitnesspage.h): sizeof 0xec0 and the signatures of the constructor, destructor,
// Setup, StopTimer and TogglePause are kept (src/healthsheet.{h,cpp} and the locked healthsheet / healthkitapp suites use them).
// Member names are INVENTED unless marked (the siblings' page names: Setup, StopTimer, TogglePause, LoadSettings, SaveSettings,
// LoadPalette, SaveBackground, RestoreBackground, LoadSprites, InitPage, OnCmdClose).
// IMPLEMENT_DYNCREATE(CFitnessPage, CPropertyPage) and the message map are written out in src/fitnesspage.cpp.
// Constructor 0x0040c1a0 (EH states 0..8): CPropertyPage(0x8a, 0) (MFC40 439), CString m_title (486), CDIBStatic m_picture (0x0040a1d0),
// CSprite m_therm / m_unusedSprite (0x0040e530), CPhasedSprite m_hearts / m_blink (0x004061c0), CStatic m_frame (CWnd() MFC40 509 + vptr
// 0x00412260), then vptr 0x00413120 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont = 0). Everything else is left unset.
// Destructor 0x0040c330 (empty body): ~CStatic m_frame, ~CPhasedSprite x2 (0x00406270), ~CSprite x2 (0x0040e640), ~CDIBStatic
// (0x0040a290), ~CString, ~CPropertyPage.
// UNREFERENCED members (no caller, no vtable / message-map entry; kept as the program has them): InitPage 0x0040cfa0 (empty, RET),
// Unused5 0x0040db00 (empty, RET 0x14).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; OnInitDialog returns
// TRUE when the picture's Create / InitThermRect / InitPalette fails (no timers) and ignores the other helpers' results; InitPalette loads
// a palette and frees it unused (LoadPalette's -1, no registry key, counts as success); LoadSettings / SaveSettings test
// &m_pSheet->m_registry; m_unusedSprite, m_thermLeft, m_thermPos2, m_interval and m_running are written or built, never read;
// DrawBeat calls rand() twice and drops both results; FadeTrace's first redraw rectangle ends at the DIB's row width.
// ORIGINAL BUGs: ReadReply trusts the reply (the four numbers index the 256-entry tables unchecked); LoadHeartSprites' failed second
// allocation leaves m_bitsSize set; DrawBeat / TraceDown / TraceUp / FadeTrace do not check the pen against the picture's size.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "sprite.h"
#include "phasedsprite.h"

class CHealthSheet;  // src/healthsheet.h
class CDIB;          // src/dib.h

// One tab of the sheet. Most members are drawing state: the pen of the trace, the thermometer strip,
// and lookup tables that turn a chemical level (0..255) into a heart period, a spike height and a
// thermometer offset.
class CFitnessPage : public CPropertyPage {  // 0xec0 bytes, vtable 0x00413120 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                             // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00416600
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCFitnessPage;      // 0x00416600 ("CFitnessPage" 0x004165ec; _GetBaseClass 0x0040c140 returns
                                                       // RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x0040c0d0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040c170

    enum { IDD = 138 };                                // the dialog template (0x8a)
    CFitnessPage();                                    // 0x0040c1a0 (CHealthSheet's constructors build its member)
    virtual ~CFitnessPage();                           // 0x0040c330 (scalar deleting destructor 0x0040c310, vtable +0x04; CHealthSheet's
                                                       // destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040c190
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x0040c430 (DDX_Control 0x3fb, m_frame)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x0040c590
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x0040c580 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x0040daf0 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x0040dae0 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x00413058, entries 0x00413060)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040c450 WM_CREATE
    void OnDestroy();                                  // 0x0040c4d0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x0040db10 WM_TIMER
    void OnPaint();                                    // 0x0040c870 WM_PAINT (Default, RedrawTrace)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040c890 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040c8a0 WM_QUERYNEWPALETTE (jmp m_picture.OnQueryNewPalette)
    void OnCmdClose();                                 // 0x0040dcd0 ON_COMMAND(0x463): m_pSheet->OnClose()

    // called by CHealthSheet (the siblings' names, kept: src/healthsheet.cpp calls them)
    BOOL Setup(CHealthSheet* sheet, LPCSTR title, CFont* font);  // 0x0040c8b0 (ret 0xc; CHealthSheet::AddPages 0x00410100: string 0x6e)
    void StopTimer();                                  // 0x0040c7d0 (CHealthSheet::OnShutdown 0x004100a0, OnTimer): both timers
    void TogglePause();                                // 0x0040c810 (CHealthSheet::OnPauseChange 0x00410430)

    // helpers (callers in the comments)
    void InitTrace();                                  // 0x0040c830 (OnInitDialog): pen at m_traceLeft / 0xa5, period 20, ClearTraceArea
    BOOL LoadSettings();                               // 0x0040c910 (OnInitDialog): &m_pSheet->m_registry != NULL
    BOOL SaveSettings();                               // 0x0040c930 (OnDestroy): the same body
    BOOL InitPalette();                                // 0x0040c950 (OnInitDialog): trace columns 0x1d..0xb7; LoadPalette into a
                                                       // temporary block (freed unused)
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x0040c9b0 (InitPalette): "palette.dta" (CStatePage::LoadPalette's text)
    BOOL InitThermRect();                              // 0x0040cc60 (OnInitDialog): the thermometer strip 0x37..0xb1 x 0x60..0x6a
    BOOL SaveBackground();                             // 0x0040ccc0 (OnInitDialog): m_bgBits = a copy of the picture's pixels
    BOOL RestoreBackground();                          // 0x0040cd20 (RedrawTrace): the copy back, the thermometer redrawn
    BOOL ClearTraceArea();                             // 0x0040cdc0 (InitTrace): RedrawTrace
    BOOL RedrawTrace();                                // 0x0040cdd0 (OnPaint, ClearTraceArea, CheckTraceWrap): RestoreBackground, the
                                                       // trace area filled with colour 0
    BOOL ResetBeat();                                  // 0x0040ce20 (InitTrace, DrawBeat): m_beatCount = m_period
    BOOL Tick();                                       // 0x0040ce40 (OnTimer): jmp DrawBeat
    void UpdateThermometer();                          // 0x0040ce50 (OnTimer)
    BOOL LoadSprites();                                // 0x0040cf60 (OnInitDialog): LoadTherm, LoadHeartSprites
    BOOL LoadTherm();                                  // 0x0040cf80 (LoadSprites): m_therm.Load("Therm.bmp")
    BOOL LoadHeartSprites();                           // 0x0040cfb0 (LoadSprites): "Hearts.spr" and "Blink.spr"
    BOOL DrawBeat();                                   // 0x0040d2c0 (Tick): one step of the trace
    BOOL CheckTraceWrap();                             // 0x0040d530 (DrawBeat): past m_traceRight: RedrawTrace, back to m_traceLeft
    BOOL TraceFlat();                                  // 0x0040d560 (DrawBeat): a flat step at m_traceY
    BOOL TraceDown(int y);                             // 0x0040d5d0 (DrawBeat): the pen from m_traceY down to y
    BOOL TraceUp(int y);                               // 0x0040d680 (DrawBeat): the pen from m_traceY up to y
    void PlotPoint(BYTE* p, int stride);               // 0x0040d730 (TraceDown, TraceUp): 5 pixels 1e / 56 / bc / 56 / 1e
    void PlotDown(BYTE* p, int stride);                // 0x0040d760 (TraceDown): bc / 56 / 1e upwards in memory
    void PlotUp(BYTE* p, int stride);                  // 0x0040d780 (TraceUp): bc / 56 / 1e downwards in memory
    void FadeTrace(int x, CDIB* pDIB);                 // 0x0040d7a0 (TraceFlat, TraceDown, TraceUp): the three columns behind x
    void RedrawRect(RECT* pRect, int unused);          // 0x0040d990 (DrawBeat, FadeTrace): m_picture.Draw(pRect, 0, 0)
    BOOL ReadReply();                                  // 0x0040d9b0 (OnTimer): the four numbers -> amplitude, period, temperature
    BOOL LoadHeartScript(LPCSTR script);               // 0x0040da90 (OnInitDialog): m_scriptLoaded = LoadScript(m_macro, script)

    // UNREFERENCED members (no caller in HealthKit.exe; invented names)
    void InitPage();                                   // 0x0040cfa0: empty (RET)
    void Unused5(UINT a, UINT b, UINT c, UINT d, UINT e);  // 0x0040db00: empty (RET 0x14)

    static const AFX_MSGMAP messageMap;                // 0x00413058

    CHealthSheet* m_pSheet;        // +0x08c the owning sheet (Setup; 0 from the constructor)
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    CDIBStatic m_picture;          // +0x094 the picture ("Skeleton.bmp"; OnInitDialog: Create); its m_pDIB (+0xdc) is drawn into
    DWORD m_bgSize;                // +0x0f8 the picture's biSizeImage (SaveBackground)
    BYTE* m_bgBits;                // +0x0fc a copy of the picture's pixels (SaveBackground; OnDestroy deletes it)
    int m_traceLeft;               // +0x100 the trace's first column (InitPalette: 0x1d)
    int m_traceRight;              // +0x104 its last column (InitPalette: 0xb7)
    DWORD m_unused108;             // +0x108 never used
    CSprite m_therm;               // +0x10c the thermometer ("Therm.bmp", LoadTherm)
    CSprite m_unusedSprite;        // +0x124 built and destroyed, never used
    RECT m_thermRect;              // +0x13c the strip UpdateThermometer fills
    RECT* m_pThermRect;            // +0x14c &m_thermRect (UpdateThermometer)
    RECT m_levelRect;              // +0x150 the thermometer's level rectangle (InitThermRect, RestoreBackground)
    RECT* m_pLevelRect;            // +0x160 &m_levelRect (InitThermRect, RestoreBackground)
    POINT m_thermPos;              // +0x164 where the thermometer sprite is drawn (OnInitDialog: (0x1b, 0x59))
    POINT m_thermPos2;             // +0x16c (OnInitDialog: (0x1b, 0x59); never read)
    DWORD m_unused174;             // +0x174 never used
    int m_thermTop;                // +0x178 the strip's top row (InitThermRect: 0x60)
    int m_thermBottom;             // +0x17c its bottom row (0x6a)
    int m_thermRight;              // +0x180 its right column (0xb1)
    int m_thermLeft;               // +0x184 its left column (0x37; never read)
    int m_traceX;                  // +0x188 the pen's column (InitTrace: m_traceLeft; DrawBeat: += 4)
    int m_traceY;                  // +0x18c the pen's row (InitTrace: 0xa5)
    int m_amplitude;               // +0x190 the spikes' height (InitTrace: 0; ReadReply: m_ampTable[n1]); OnTimer draws nothing while 0
    int m_period;                  // +0x194 the steps per beat (InitTrace: 20; ReadReply: m_periodTable[n0])
    int m_temperature;             // +0x198 (ReadReply) the thermometer's reading
    int m_thermTarget;             // +0x19c the column the thermometer moves to (UpdateThermometer)
    int m_thermLevel;              // +0x1a0 the column it shows (OnInitDialog: 0x37; UpdateThermometer)
    DWORD m_unused1a4;             // +0x1a4 never used
    int m_reply[4];                // +0x1a8 the reply's four numbers (ReadReply)
    int m_beatCount;               // +0x1b8 steps left in the beat (ResetBeat: m_period; DrawBeat: -1; 5..1 are the spikes)
    int m_periodTable[256];        // +0x1bc 26 * (256 - i) / 256 + 8 (OnInitDialog)
    int m_ampTable[256];           // +0x5bc 26 * i / 256
    int m_tempTable[256];          // +0x9bc ((m_levelRect.right - m_levelRect.left) >> 1) * i / 256
    LONG m_macro;                  // +0xdbc the sheet's macro (OnCreate: InitMacro(1); 0 from the constructor)
    BOOL m_scriptLoaded;           // +0xdc0 LoadHeartScript's result (ReadReply needs it; 0 from the constructor)
    BOOL m_timerRunning;           // +0xdc4 OnInitDialog: TRUE; StopTimer: FALSE (Setup: FALSE)
    DWORD m_bitsSize;              // +0xdc8 the last sprite file's pixel block size (LoadHeartSprites)
    CPhasedSprite m_hearts;        // +0xdcc the heart ("Hearts.spr": frames into m_heartBits)
    BYTE* m_heartBits;             // +0xdf4 (LoadHeartSprites; OnDestroy deletes it)
    BYTE* m_blinkBits;             // +0xdf8 (LoadHeartSprites; OnDestroy deletes it)
    int m_heartFrame;              // +0xdfc the heart's frame (OnInitDialog: 0; OnTimer: 1 / 0)
    CPhasedSprite m_blink;         // +0xe00 the blinking eye ("Blink.spr": frames into m_blinkBits)
    DWORD m_unusede28[6];          // +0xe28 never used
    int m_blinkCount;              // +0xe40 DrawBeat's blink counter (OnInitDialog: 0)
    int m_beatPhase;               // +0xe44 OnTimer's heart animation counter 1..0x1d (OnInitDialog: 500)
    int m_firstBeat;               // +0xe48 OnInitDialog: 1; DrawBeat's third spike step clears it and m_beatPhase
    DWORD m_unusede4c;             // +0xe4c never used
    CFont* m_pFont;                // +0xe50 WM_SETFONT in OnCreate, OnSetFont (Setup; 0 from the constructor)
    DWORD m_unusede54[5];          // +0xe54 never used
    UINT m_nextTimerId;            // +0xe68 the next timer id (OnCreate: 1; OnInitDialog: SetTimer(m_nextTimerId++) twice)
    UINT m_timer;                  // +0xe6c the 50 ms heart timer (OnInitDialog; OnTimer's first id)
    UINT m_timer2;                 // +0xe70 the 1000 ms thermometer timer (OnInitDialog; OnTimer's second id)
    UINT m_interval;               // +0xe74 the heart timer's period (OnInitDialog: 50; never read)
    BOOL m_paused;                 // +0xe78 the sheet's pause state (OnInitDialog: IsSheetPaused; TogglePause); OnTimer skips while set
    BOOL m_running;                // +0xe7c !m_paused after TogglePause (never read)
    CStatic m_frame;               // +0xe80 control 0x3fb (the picture's parent)
};
VALIDATE_SIZE(CFitnessPage, 0xec0);
VALIDATE_OFFSET(CFitnessPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CFitnessPage, m_title, 0x90);
VALIDATE_OFFSET(CFitnessPage, m_picture, 0x94);
VALIDATE_OFFSET(CFitnessPage, m_bgSize, 0xf8);
VALIDATE_OFFSET(CFitnessPage, m_bgBits, 0xfc);
VALIDATE_OFFSET(CFitnessPage, m_traceLeft, 0x100);
VALIDATE_OFFSET(CFitnessPage, m_traceRight, 0x104);
VALIDATE_OFFSET(CFitnessPage, m_unused108, 0x108);
VALIDATE_OFFSET(CFitnessPage, m_therm, 0x10c);
VALIDATE_OFFSET(CFitnessPage, m_unusedSprite, 0x124);
VALIDATE_OFFSET(CFitnessPage, m_thermRect, 0x13c);
VALIDATE_OFFSET(CFitnessPage, m_pThermRect, 0x14c);
VALIDATE_OFFSET(CFitnessPage, m_levelRect, 0x150);
VALIDATE_OFFSET(CFitnessPage, m_pLevelRect, 0x160);
VALIDATE_OFFSET(CFitnessPage, m_thermPos, 0x164);
VALIDATE_OFFSET(CFitnessPage, m_thermPos2, 0x16c);
VALIDATE_OFFSET(CFitnessPage, m_unused174, 0x174);
VALIDATE_OFFSET(CFitnessPage, m_thermTop, 0x178);
VALIDATE_OFFSET(CFitnessPage, m_thermBottom, 0x17c);
VALIDATE_OFFSET(CFitnessPage, m_thermRight, 0x180);
VALIDATE_OFFSET(CFitnessPage, m_thermLeft, 0x184);
VALIDATE_OFFSET(CFitnessPage, m_traceX, 0x188);
VALIDATE_OFFSET(CFitnessPage, m_traceY, 0x18c);
VALIDATE_OFFSET(CFitnessPage, m_amplitude, 0x190);
VALIDATE_OFFSET(CFitnessPage, m_period, 0x194);
VALIDATE_OFFSET(CFitnessPage, m_temperature, 0x198);
VALIDATE_OFFSET(CFitnessPage, m_thermTarget, 0x19c);
VALIDATE_OFFSET(CFitnessPage, m_thermLevel, 0x1a0);
VALIDATE_OFFSET(CFitnessPage, m_unused1a4, 0x1a4);
VALIDATE_OFFSET(CFitnessPage, m_reply, 0x1a8);
VALIDATE_OFFSET(CFitnessPage, m_beatCount, 0x1b8);
VALIDATE_OFFSET(CFitnessPage, m_periodTable, 0x1bc);
VALIDATE_OFFSET(CFitnessPage, m_ampTable, 0x5bc);
VALIDATE_OFFSET(CFitnessPage, m_tempTable, 0x9bc);
VALIDATE_OFFSET(CFitnessPage, m_macro, 0xdbc);
VALIDATE_OFFSET(CFitnessPage, m_scriptLoaded, 0xdc0);
VALIDATE_OFFSET(CFitnessPage, m_timerRunning, 0xdc4);
VALIDATE_OFFSET(CFitnessPage, m_bitsSize, 0xdc8);
VALIDATE_OFFSET(CFitnessPage, m_hearts, 0xdcc);
VALIDATE_OFFSET(CFitnessPage, m_heartBits, 0xdf4);
VALIDATE_OFFSET(CFitnessPage, m_blinkBits, 0xdf8);
VALIDATE_OFFSET(CFitnessPage, m_heartFrame, 0xdfc);
VALIDATE_OFFSET(CFitnessPage, m_blink, 0xe00);
VALIDATE_OFFSET(CFitnessPage, m_unusede28, 0xe28);
VALIDATE_OFFSET(CFitnessPage, m_blinkCount, 0xe40);
VALIDATE_OFFSET(CFitnessPage, m_beatPhase, 0xe44);
VALIDATE_OFFSET(CFitnessPage, m_firstBeat, 0xe48);
VALIDATE_OFFSET(CFitnessPage, m_unusede4c, 0xe4c);
VALIDATE_OFFSET(CFitnessPage, m_pFont, 0xe50);
VALIDATE_OFFSET(CFitnessPage, m_unusede54, 0xe54);
VALIDATE_OFFSET(CFitnessPage, m_nextTimerId, 0xe68);
VALIDATE_OFFSET(CFitnessPage, m_timer, 0xe6c);
VALIDATE_OFFSET(CFitnessPage, m_timer2, 0xe70);
VALIDATE_OFFSET(CFitnessPage, m_interval, 0xe74);
VALIDATE_OFFSET(CFitnessPage, m_paused, 0xe78);
VALIDATE_OFFSET(CFitnessPage, m_running, 0xe7c);
VALIDATE_OFFSET(CFitnessPage, m_frame, 0xe80);
