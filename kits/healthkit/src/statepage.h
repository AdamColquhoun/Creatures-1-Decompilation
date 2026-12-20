// ---- Overview (plain English) ----
// The "Drives and needs" tab: five meters (a scale with a sliding pointer) labelled Pain, Hunger, Exhaustion, Sleepiness and
// Boredom. Once a second it asks the game for sixteen numbers about the selected creature
// ("dde: putv chem 1" .. "chem 16") and moves each meter's pointer to one of them. See R-HLT-07 in
// statepage.cpp: CHEM reads chemical levels, while the labels follow the numbering of the drives.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") "Drives and needs" page CStatePage (reconstruction; members in src/statepage.cpp; the
// class name is the program's own, from its runtime-class record "CStatePage" 0x004160f0 / 0x00416100). CHealthSheet holds it as
// m_statePage (+0x1100; CHealthSheet::AddPages 0x00410100 adds it with Setup, string 0x71 "Drives and needs"): dialog template IDD 139
// (0x8b, "State") with five label statics (0x43c..0x440), five gauge frames (0x417 / 0x41b / 0x418 / 0x442 / 0x41a) and the close button
// (ON_COMMAND 0x463). OnCreate gets a macro from the sheet (InitMacro); OnInitDialog creates five CGauges (src/gauge.h) in the frames
// (CreateGauges: one palette, gauges 1..4 share gauge 0's sprite), labels them (InitLabels: strings 0x68..0x6c) and starts a 1000 ms
// timer; InitDisplay loads the macro "inst," + "dde: putv chem 1.. 16," + "endm" (LoadDriveScript); every tick (OnTimer, unless paused)
// UpdateGauges asks the game for the reply (ReadDrives: sixteen numbers, the drives) and sets gauge i to drive m_driveIndex[i]
// (1 pain, 3 hunger, 6 tiredness, 7 sleepiness, 11 boredom: 1-based).
// FULL DECLARATION (queues 22 / 23, queue groups 22-23 prep 2026-12-12, checked against HealthKit.exe's bytes:
// archive/match/verify_ported_g22_23.py -> archive/logs/verify-ported-g22-23.log). Replaces the minimal declaration of the queue groups
// 18-19 prep (backup archive/backups/src.pre-g22prep/statepage.h): sizeof 0x1a80 and the signatures of the constructor, destructor,
// Setup, StopTimer and TogglePause are kept (src/healthsheet.{h,cpp} and the locked healthsheet / healthkitapp suites use them).
// Member names are INVENTED unless marked (the siblings' page names: Setup, StopTimer, TogglePause, LoadSettings, SaveSettings,
// LoadPalette, InitPage, OnCmdClose).
// IMPLEMENT_DYNCREATE(CStatePage, CPropertyPage) and the message map are written out in src/statepage.cpp.
// Constructor 0x00402d30 (EH states 0..0x16): CPropertyPage(0x8b, 0) (MFC40 439), CString m_title (486), CWeightFont m_font (0x004081a0),
// the five CGauges (the EH `vector constructor iterator' 0x00410e30 with CGauge's constructor 0x0040ddb0 / destructor 0x0040de40), ten
// CStatic (CWnd() MFC40 509 + vptr 0x00412260), then vptr 0x00412400 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont = 0).
// Everything else is left unset by the constructor (m_initialised, m_values, m_drives, m_driveIndex, the timer fields, the pointer
// arrays, m_paused, m_running; m_timerRunning until Setup).
// Destructor 0x004030c0 (empty body): the ten ~CStatic (701), the gauges (`vector destructor iterator' 0x00410d00 with 0x0040de40),
// ~CWeightFont (0x00408270), ~CString (706), ~CPropertyPage (675).
// UNREFERENCED members (no caller, no vtable / message-map entry; kept as the program has them): SaveDriveNames 0x004035f0 (writes
// "driveout.str": WORD 5 + the five labels' texts), Unused5 0x00404040 (empty, RET 0x14).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; OnInitDialog returns TRUE
// even when CreateGauges fails (the timer is then never started); CreateGauges leaks the palette when a gauge's Create fails and treats
// LoadPalette's -1 (no registry key) as success; OnQueryNewPalette returns TRUE on both paths; m_initialised and m_running are written,
// never read; ReadDrives trusts the reply to hold sixteen numbers and m_driveIndex to be 1..16.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "weightfont.h"
#include "gauge.h"

class CHealthSheet;  // src/healthsheet.h

// One tab of the sheet; the gauges, labels and frames are member controls of its dialog template.
class CStatePage : public CPropertyPage {  // 0x1a80 bytes, vtable 0x00412400 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 / +0x88 /
                                           // +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00416100
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCStatePage;        // 0x00416100 ("CStatePage" 0x004160f0; _GetBaseClass 0x00402cd0 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x00402c60
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00402d00

    enum { IDD = 139 };                                // the dialog template (0x8b)
    CStatePage();                                      // 0x00402d30 (CHealthSheet's constructors build its member)
    virtual ~CStatePage();                             // 0x004030c0 (scalar deleting destructor 0x004030a0, vtable +0x04; CHealthSheet's
                                                       // destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00402d20
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00403260 (ten DDX_Control)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00403420
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00403410 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00404030 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00404020 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x00412338, entries 0x00412340)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00403330 WM_CREATE
    void OnDestroy();                                  // 0x004033d0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x00404050 WM_TIMER
    void OnPaint();                                    // 0x004034e0 WM_PAINT (jmp CWnd::Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x004034f0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00403500 WM_QUERYNEWPALETTE
    void OnCmdClose();                                 // 0x00404090 ON_COMMAND(0x463): m_pSheet->OnClose()

    // called by CHealthSheet (the siblings' names, kept: src/healthsheet.cpp calls them)
    BOOL Setup(CHealthSheet* sheet, LPCSTR title, CFont* font);  // 0x00403550 (ret 0xc; CHealthSheet::AddPages 0x00410100: string 0x71)
    void StopTimer();                                  // 0x004034b0 (CHealthSheet::OnShutdown 0x004100a0, OnTimer)
    void TogglePause();                                // 0x00403bc0 (CHealthSheet::OnPauseChange 0x00410430)

    // helpers (callers in the comments)
    BOOL LoadSettings();                               // 0x004035b0 (OnInitDialog): &m_pSheet->m_registry != NULL
    BOOL SaveSettings();                               // 0x004035d0 (OnDestroy): the same body
    BOOL CreateGauges();                               // 0x004037d0 (invented name; OnInitDialog)
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x004038e0 (CreateGauges): "palette.dta" in the registry's palette directory
                                                       //            (-1: no registry key)
    BOOL InitDisplay();                                // 0x00403b90 (invented name; OnInitDialog): m_values = 0, InitPage, LoadDriveScript
    void InitPage();                                   // 0x00403be0 (InitDisplay): empty body
    BOOL InitLabels();                                 // 0x00403bf0 (invented name; OnInitDialog): label texts / fonts, m_driveIndex
    void UpdateGauges();                               // 0x00403db0 (invented name; OnTimer)
    BOOL ReadDrives();                                 // 0x00403df0 (invented name; UpdateGauges)
    BOOL InitControls();                               // 0x00403e90 (invented name; OnInitDialog): the two pointer arrays
    BOOL LoadDriveScript();                            // 0x00403f10 (invented name; InitDisplay): 0x1060 bytes of locals (__chkstk)

    // UNREFERENCED members (no caller in HealthKit.exe; invented names)
    BOOL SaveDriveNames();                             // 0x004035f0: "driveout.str" <- WORD 5 + the five label texts
    void Unused5(UINT a, UINT b, UINT c, UINT d, UINT e);  // 0x00404040: empty (RET 0x14)

    static const AFX_MSGMAP messageMap;                // 0x00412338

    CHealthSheet* m_pSheet;        // +0x08c the owning sheet (Setup; 0 from the constructor)
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    LONG m_macro;                  // +0x094 the sheet's macro (OnCreate: InitMacro; 0 from the constructor)
    BOOL m_scriptLoaded;           // +0x098 LoadDriveScript's result (ReadDrives needs it; 0 from the constructor)
    CWeightFont m_font;            // +0x09c OnCreate: Create(18, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL) (the labels)
    BOOL m_initialised;            // +0x0b8 OnInitDialog: TRUE (never read)
    CFont* m_pFont;                // +0x0bc WM_SETFONT in OnCreate, OnSetFont (Setup; 0 from the constructor)
    int m_values[5];               // +0x0c0 the gauges' values (InitDisplay: 0; ReadDrives)
    DWORD m_unusedD4;              // +0x0d4 never used (ReadDrives' m_drives[index - 1] addresses it as [index * 4 + 0xd4])
    int m_drives[16];              // +0x0d8 the reply's sixteen numbers (ReadDrives)
    int m_driveIndex[5];           // +0x118 1-based m_drives index per gauge (InitLabels: 1, 3, 6, 7, 11)
    UINT m_nextTimerId;            // +0x12c the next timer id (OnCreate: 1; OnInitDialog: SetTimer(m_nextTimerId++))
    UINT m_timer;                  // +0x130 the timer (OnInitDialog; OnTimer's id; StopTimer / OnDestroy kill it)
    DWORD m_unused134;             // +0x134 never used
    CGauge m_gauges[5];            // +0x138 the five gauges (CreateGauges; UpdateGauges: SetValue)
    CStatic* m_gaugeFrames[5];     // +0x17cc &m_statics[5..9] (InitControls): the gauges' parents
    CStatic* m_labels[5];          // +0x17e0 &m_statics[0..4] (InitControls): the labels
    BOOL m_paused;                 // +0x17f4 the sheet's pause state (OnInitDialog: IsSheetPaused; TogglePause); OnTimer skips while set
    BOOL m_running;                // +0x17f8 !m_paused after TogglePause (never read)
    BOOL m_timerRunning;           // +0x17fc OnInitDialog: TRUE; StopTimer: FALSE (Setup: FALSE)
    CStatic m_statics[10];         // +0x1800 controls 0x43c, 0x43d, 0x43e, 0x43f, 0x440 (labels), 0x417, 0x41b, 0x418, 0x442, 0x41a (frames)
};
VALIDATE_SIZE(CStatePage, 0x1a80);
VALIDATE_OFFSET(CStatePage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CStatePage, m_title, 0x90);
VALIDATE_OFFSET(CStatePage, m_macro, 0x94);
VALIDATE_OFFSET(CStatePage, m_scriptLoaded, 0x98);
VALIDATE_OFFSET(CStatePage, m_font, 0x9c);
VALIDATE_OFFSET(CStatePage, m_initialised, 0xb8);
VALIDATE_OFFSET(CStatePage, m_pFont, 0xbc);
VALIDATE_OFFSET(CStatePage, m_values, 0xc0);
VALIDATE_OFFSET(CStatePage, m_unusedD4, 0xd4);
VALIDATE_OFFSET(CStatePage, m_drives, 0xd8);
VALIDATE_OFFSET(CStatePage, m_driveIndex, 0x118);
VALIDATE_OFFSET(CStatePage, m_nextTimerId, 0x12c);
VALIDATE_OFFSET(CStatePage, m_timer, 0x130);
VALIDATE_OFFSET(CStatePage, m_unused134, 0x134);
VALIDATE_OFFSET(CStatePage, m_gauges, 0x138);
VALIDATE_OFFSET(CStatePage, m_gaugeFrames, 0x17cc);
VALIDATE_OFFSET(CStatePage, m_labels, 0x17e0);
VALIDATE_OFFSET(CStatePage, m_paused, 0x17f4);
VALIDATE_OFFSET(CStatePage, m_running, 0x17f8);
VALIDATE_OFFSET(CStatePage, m_timerRunning, 0x17fc);
VALIDATE_OFFSET(CStatePage, m_statics, 0x1800);
