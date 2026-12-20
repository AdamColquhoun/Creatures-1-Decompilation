// ---- Overview (plain English) ----
// The "Decisions" tab: shows what the norn's brain is inclined to do. In
// Creatures 1 brain lobe 6 is the "decision" lobe: each of its 16 neurons
// stands for one action (rest, approach, retreat, get, drop, go left...),
// and the most excited one wins. Once a second this page asks the game for
// the state of those neurons and draws 12 horizontal bars, one per labelled
// action, plus two more bars for chemicals 54 and 55 ("Reward Echo" and
// "Punish Echo" in allchemicals.str), which show the reward or punishment the
// creature has just felt.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Decisions" page CDecisionPage (reconstruction; members in src/decisionpage.cpp; the
// class name is the program's own, from its runtime-class record "CDecisionPage" 0x0041628c / 0x004162a0). CScienceSheet holds it as
// m_decisionPage (+0x7fc0; CScienceSheet::AddPages 0x004084d0 adds it fourth with Setup, string 0x18f "Decisions" / German
// "Entscheidungen"): dialog template IDD 135 (0x87; caption "Rest" in 1033 / 1041, "Decisions" in 1031 / 1036) with 14 empty STATIC bar
// frames (0x416 0x419 0x41b 0x41d 0x41f 0x421 0x423 0x425 0x427 0x429 0x42b 0x42d 0x437 0x439), 12 STATIC labels (0x415 0x41a 0x41c ..
// 0x42e: Quiescent, Get, Activate 1, Drop, Activate 2, Say Need, Deactivate, Rest, Approach, Go Left, Retreat, Go Right) and the close
// button (ON_COMMAND 0x488). OnCreate gets a macro from the sheet (InitMacro(1)) and makes the two brushes (CreateBrushes: the bar brush
// CreateSolidBrush(m_barColour = 0x80, dark red), the background the stock WHITE_BRUSH); OnInitDialog points m_bars / m_labels at the
// statics (InitControls), builds the 256-entry value -> pixel table from the first bar's client width (InitBarTable), starts a 1000 ms
// timer and loads the macro (LoadDecisionScript): "inst," "dde: putv _it_," "dde: putv chem 54," "dde: putv chem 55," "setv var0 0,"
// "reps 16," "dde: cell 6 var0 0," "addv var0 1," "repe," "endm". Every tick (OnTimer, unless paused) UpdateDisplay asks for the reply
// (ReadReply: the first number a flag, then chem 54 / chem 55, then 12 columns of 7 numbers (the 16 cells' first 7 x 12 used), each
// through m_barTable[min(v, 255)]) and draws each bar as a white rectangle with its value's width filled with the bar brush: the 12
// decision bars from m_values[m_row] (m_row = 1 from OnInitDialog), bar 12 chem 54, bar 13 chem 55.
// No data file: game/decision.str / decout.str are named nowhere in the program (string 0x65 "Decision OutPut" is not loaded by the page).
// FULL DECLARATION (queues 19 / 20, queue groups 19-20 prep 2026-12-13, checked against ScienceKit.exe's bytes:
// archive/match/verify_ported_g19_20.py -> archive/logs/verify-ported-g19-20.log). Replaces the minimal declaration of the queue groups
// 12-14 prep (backup archive/backups/decisionpage.h.pre-g19prep): sizeof 0xd2c and the signatures of the constructor, destructor, Setup,
// StopTimer and TogglePause are kept (src/sciencesheet.{h,cpp} and the locked sciencesheet / sciencekitapp suites use them).
// Member names are INVENTED unless marked (the siblings' page names: Setup, StopTimer, TogglePause, SaveSettings, InitPage,
// InitInterval, UpdateDisplay, OnCmdClose).
// IMPLEMENT_DYNCREATE(CDecisionPage, CPropertyPage) and the message map are written out in src/decisionpage.cpp.
// Constructor 0x00406370 (EH states 0..0x39): CPropertyPage(0x87, 0) (MFC40 439), CString m_title (486), m_backBrush / m_barBrush (the
// inline CGdiObject() copy 0x00407af0 + CBrush's vptr 0x004127b8), the 26 CStatic members (CWnd() MFC40 509 + vptr 0x004121f0), then
// vptr 0x004128b8 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont = 0, m_barColour = 0x80). Everything else is left unset by
// the constructor (m_nextTimerId too: OnCreate sets it to 0; m_timer / m_interval / m_paused / m_running / m_row / m_barRect /
// m_barTable / m_values / m_bar54 / m_bar55 / m_itFlag / m_bars / m_labels until OnInitDialog / ReadReply; m_timerRunning until Setup).
// Destructor 0x00406b40 (EMPTY body; 30 unwind states): the 26 ~CStatic from +0xcec down to +0x6ac (701), ~CBrush m_barBrush /
// m_backBrush (the inline copy 0x00406060: vptr, ~CGdiObject 0x00401da0 = DeleteObject (2115) + ~CObject), ~CString (706),
// ~CPropertyPage (675).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; OnInitDialog ignores
// every helper's result (m_interval stays unset when InitInterval fails); InitInterval and SaveSettings test &m_pSheet->m_registry
// (never NULL for a real sheet); m_running is written, never read; TogglePause does not update it; m_labels and m_itFlag are written,
// never read; PrepareValues does nothing (InitPage's text); the reply's 16 cells per row are read only for 7 (rows) x 12 (columns) and
// only row m_row = 1 is drawn; +0x698..+0x69f are never used.
// ORIGINAL BUGs: ReadReply trusts the reply: it clamps the values only above (a negative number - ParseNumber's int overflow - indexes
// m_barTable below its start) and steps over the separator after every number with p += length + 1 even at the terminating NUL, so a
// reply shorter than its 87 numbers is read past its end; OnTimer's GetSafeHwnd test also takes this == NULL into StopTimer.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CScienceSheet;  // src/sciencesheet.h

// The Decisions tab of the Science Kit.
class CDecisionPage : public CPropertyPage {  // 0xd2c bytes, vtable 0x004128b8 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                              // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x004162a0
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDecisionPage;     // 0x004162a0 ("CDecisionPage" 0x0041628c; _GetBaseClass 0x00406310 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x004062a0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00406340

    enum { IDD = 135 };                                // the dialog template (0x87)
    CDecisionPage();                                   // 0x00406370 (CScienceSheet's constructor 0x00408220 builds its member)
    virtual ~CDecisionPage();                          // 0x00406b40 (scalar deleting destructor 0x00406b20, vtable +0x04;
                                                       // CScienceSheet's destructor / funclets 0x004082f0 / 0x004083c1)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00406360
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00406e40 (DDX_Control: the 14 bars, then the 12 labels)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00407140
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00407130 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00407a90 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00407a80 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x004127f0, entries 0x004127f8)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00407030 WM_CREATE
    void OnDestroy();                                  // 0x004070c0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x00407aa0 WM_TIMER
    void OnPaint();                                    // 0x004071d0 WM_PAINT (jmp CWnd::Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x004071e0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x004071f0 WM_QUERYNEWPALETTE (jmp CWnd::Default: OnPaint's text)
    void OnCmdClose();                                 // 0x00407ae0 ON_COMMAND(0x488): m_pSheet->OnClose()

    // called by CScienceSheet (the siblings' names, kept: src/sciencesheet.cpp calls them)
    BOOL Setup(CScienceSheet* sheet, LPCSTR title, CFont* font);  // 0x00407200 (ret 0xc; CScienceSheet::AddPages 0x004084d0: string 0x18f)
    void StopTimer();                                  // 0x00407810 (CScienceSheet::OnShutdown 0x00408820, OnTimer)
    void TogglePause();                                // 0x004077f0 (CScienceSheet::OnPauseChange 0x00408890)

    // helpers (callers in the comments)
    BOOL InitInterval();                               // 0x00407260 (OnInitDialog): &m_pSheet->m_registry != NULL -> m_interval = 1000
    BOOL SaveSettings();                               // 0x00407280 (OnDestroy): &m_pSheet->m_registry != NULL
    BOOL CreateBrushes();                              // 0x004072a0 (OnCreate): the bar brush (CreateSolidBrush), the white brush
    BOOL InitPage();                                   // 0x004072e0 (OnInitDialog): return TRUE
    BOOL PrepareValues();                              // 0x004072f0 (ReadReply): return TRUE (InitPage's text)
    void UpdateDisplay();                              // 0x00407300 (OnTimer): ReadReply, then the 14 bars
    BOOL ReadReply();                                  // 0x00407520 (UpdateDisplay): the reply's numbers into the bar values
    BOOL InitControls();                               // 0x00407650 (OnInitDialog): m_bars / m_labels -> the statics
    BOOL InitBarTable();                               // 0x00407790 (OnInitDialog): m_barRect, m_barTable[i] = i * width / 256
    BOOL LoadDecisionScript();                         // 0x00407840 (OnInitDialog): 0x1000 bytes of locals (__chkstk)

    static const AFX_MSGMAP messageMap;                // 0x004127f0

    // The main window.
    CScienceSheet* m_pSheet;       // +0x08c the owning sheet (Setup; 0 from the constructor)
    // Tab text.
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    // Handle of this page's query macro in the game.
    LONG m_macro;                  // +0x094 the sheet's macro (OnCreate: InitMacro(1); 0 from the constructor)
    // TRUE once the macro has its script; replies are only asked for then.
    BOOL m_scriptLoaded;           // +0x098 LoadDecisionScript's result (ReadReply needs it; 0 from the constructor)
    // Font for the page.
    CFont* m_pFont;                // +0x09c WM_SETFONT in OnCreate, OnSetFont (Setup; 0 from the constructor)
    // White brush for the empty part of each bar.
    CBrush m_backBrush;            // +0x0a0 the bars' background (CreateBrushes: GetStockObject(WHITE_BRUSH); OnDestroy deletes it)
    // Dark red brush for the filled part.
    CBrush m_barBrush;             // +0x0a8 the bars' colour (CreateBrushes: CreateSolidBrush(m_barColour); OnDestroy deletes it)
    // Bar colour (0x000080 = dark red; Windows colours are 0x00BBGGRR).
    COLORREF m_barColour;          // +0x0b0 0x80 (dark red) from the constructor
    // Bar lengths in pixels: [field][neuron], where field is one of the 7 numbers
    // the game reports per neuron (0 output, 1 state, 2 dendrite count, 3-6 sums
    // of dendrite values) and neuron is decision 0-11.
    int m_values[7][12];           // +0x0b4 the reply's bar widths, [row][column] (ReadReply); UpdateDisplay draws row m_row
    // Level 0-255 -> bar length in pixels.
    int m_barTable[256];           // +0x204 value -> bar width in pixels (InitBarTable)
    // Bar length for chemical 54 (Reward Echo).
    int m_bar54;                   // +0x604 chem 54's bar width (ReadReply; bar 12)
    // Bar length for chemical 55 (Punish Echo).
    int m_bar55;                   // +0x608 chem 55's bar width (ReadReply; bar 13)
    // Whether the creature is paying attention to something (unused).
    BOOL m_itFlag;                 // +0x60c the reply's first number != 0 (_it_; ReadReply; never read)
    // Size of one bar (all bars are assumed to be the same size).
    RECT m_barRect;                // +0x610 the first bar's client rectangle (InitBarTable; every bar's background)
    // Counter used to make timer ids.
    UINT m_nextTimerId;            // +0x620 the last timer id (OnCreate: 0; OnInitDialog: SetTimer(++m_nextTimerId))
    // Id of the 1-second refresh timer.
    UINT m_timer;                  // +0x624 the timer (OnInitDialog; OnTimer's id; StopTimer / OnDestroy kill it)
    // Refresh period in milliseconds (1000).
    UINT m_interval;               // +0x628 the timer's period (InitInterval: 1000)
    // The 12 action labels (unused after set-up).
    CStatic* m_labels[12];         // +0x62c the 12 label statics (InitControls; never read)
    // The 14 bar controls (12 actions + 2 chemicals).
    CStatic* m_bars[14];           // +0x65c the 14 bar statics (InitControls; UpdateDisplay's CClientDC windows, InitBarTable's bar 0)
    // Which of the 7 fields is drawn: 1 = the neurons' state.
    int m_row;                     // +0x694 the m_values row drawn (OnInitDialog: 1)
    DWORD m_unused698[2];          // +0x698 never used
    // TRUE while the kit is paused: no refreshing.
    BOOL m_paused;                 // +0x6a0 the sheet's pause state (OnInitDialog: IsSheetPaused; TogglePause); OnTimer skips while set
    BOOL m_running;                // +0x6a4 !m_paused (OnInitDialog only; never read)
    // TRUE while the refresh timer exists.
    BOOL m_timerRunning;           // +0x6a8 OnInitDialog: TRUE; StopTimer: FALSE (Setup: FALSE)
    // the 26 statics: separate members (the constructor builds each inline, no vector constructor), in DoDataExchange's order
    CStatic m_barFrame0;           // +0x6ac control 0x416: decision bar 0 (label 0x415 'Quiescent')
    CStatic m_barFrame1;           // +0x6ec control 0x419: decision bar 1 (label 0x41a 'Get')
    CStatic m_barFrame2;           // +0x72c control 0x41b: decision bar 2 (label 0x41c 'Activate 1')
    CStatic m_barFrame3;           // +0x76c control 0x41d: decision bar 3 (label 0x41e 'Drop')
    CStatic m_barFrame4;           // +0x7ac control 0x41f: decision bar 4 (label 0x420 'Activate 2')
    CStatic m_barFrame5;           // +0x7ec control 0x421: decision bar 5 (label 0x422 'Say Need')
    CStatic m_barFrame6;           // +0x82c control 0x423: decision bar 6 (label 0x424 'Deactivate')
    CStatic m_barFrame7;           // +0x86c control 0x425: decision bar 7 (label 0x426 'Rest')
    CStatic m_barFrame8;           // +0x8ac control 0x427: decision bar 8 (label 0x428 'Approach')
    CStatic m_barFrame9;           // +0x8ec control 0x429: decision bar 9 (label 0x42a 'Go Left')
    CStatic m_barFrame10;          // +0x92c control 0x42b: decision bar 10 (label 0x42c 'Retreat')
    CStatic m_barFrame11;          // +0x96c control 0x42d: decision bar 11 (label 0x42e 'Go Right')
    CStatic m_barFrame12;          // +0x9ac control 0x437: the chem 54 bar
    CStatic m_barFrame13;          // +0x9ec control 0x439: the chem 55 bar
    CStatic m_labelText0;          // +0xa2c control 0x415: the label 'Quiescent' (1033)
    CStatic m_labelText1;          // +0xa6c control 0x41a: the label 'Get' (1033)
    CStatic m_labelText2;          // +0xaac control 0x41c: the label 'Activate 1' (1033)
    CStatic m_labelText3;          // +0xaec control 0x41e: the label 'Drop' (1033)
    CStatic m_labelText4;          // +0xb2c control 0x420: the label 'Activate 2' (1033)
    CStatic m_labelText5;          // +0xb6c control 0x422: the label 'Say Need' (1033)
    CStatic m_labelText6;          // +0xbac control 0x424: the label 'Deactivate' (1033)
    CStatic m_labelText7;          // +0xbec control 0x426: the label 'Rest' (1033)
    CStatic m_labelText8;          // +0xc2c control 0x428: the label 'Approach' (1033)
    CStatic m_labelText9;          // +0xc6c control 0x42a: the label 'Go Left' (1033)
    CStatic m_labelText10;         // +0xcac control 0x42c: the label 'Retreat' (1033)
    CStatic m_labelText11;         // +0xcec control 0x42e: the label 'Go Right' (1033)
};
VALIDATE_SIZE(CDecisionPage, 0xd2c);
VALIDATE_OFFSET(CDecisionPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CDecisionPage, m_title, 0x90);
VALIDATE_OFFSET(CDecisionPage, m_macro, 0x94);
VALIDATE_OFFSET(CDecisionPage, m_scriptLoaded, 0x98);
VALIDATE_OFFSET(CDecisionPage, m_pFont, 0x9c);
VALIDATE_OFFSET(CDecisionPage, m_backBrush, 0xa0);
VALIDATE_OFFSET(CDecisionPage, m_barBrush, 0xa8);
VALIDATE_OFFSET(CDecisionPage, m_barColour, 0xb0);
VALIDATE_OFFSET(CDecisionPage, m_values, 0xb4);
VALIDATE_OFFSET(CDecisionPage, m_barTable, 0x204);
VALIDATE_OFFSET(CDecisionPage, m_bar54, 0x604);
VALIDATE_OFFSET(CDecisionPage, m_bar55, 0x608);
VALIDATE_OFFSET(CDecisionPage, m_itFlag, 0x60c);
VALIDATE_OFFSET(CDecisionPage, m_barRect, 0x610);
VALIDATE_OFFSET(CDecisionPage, m_nextTimerId, 0x620);
VALIDATE_OFFSET(CDecisionPage, m_timer, 0x624);
VALIDATE_OFFSET(CDecisionPage, m_interval, 0x628);
VALIDATE_OFFSET(CDecisionPage, m_labels, 0x62c);
VALIDATE_OFFSET(CDecisionPage, m_bars, 0x65c);
VALIDATE_OFFSET(CDecisionPage, m_row, 0x694);
VALIDATE_OFFSET(CDecisionPage, m_unused698, 0x698);
VALIDATE_OFFSET(CDecisionPage, m_paused, 0x6a0);
VALIDATE_OFFSET(CDecisionPage, m_running, 0x6a4);
VALIDATE_OFFSET(CDecisionPage, m_timerRunning, 0x6a8);
VALIDATE_OFFSET(CDecisionPage, m_barFrame0, 0x6ac);
VALIDATE_OFFSET(CDecisionPage, m_barFrame1, 0x6ec);
VALIDATE_OFFSET(CDecisionPage, m_barFrame2, 0x72c);
VALIDATE_OFFSET(CDecisionPage, m_barFrame3, 0x76c);
VALIDATE_OFFSET(CDecisionPage, m_barFrame4, 0x7ac);
VALIDATE_OFFSET(CDecisionPage, m_barFrame5, 0x7ec);
VALIDATE_OFFSET(CDecisionPage, m_barFrame6, 0x82c);
VALIDATE_OFFSET(CDecisionPage, m_barFrame7, 0x86c);
VALIDATE_OFFSET(CDecisionPage, m_barFrame8, 0x8ac);
VALIDATE_OFFSET(CDecisionPage, m_barFrame9, 0x8ec);
VALIDATE_OFFSET(CDecisionPage, m_barFrame10, 0x92c);
VALIDATE_OFFSET(CDecisionPage, m_barFrame11, 0x96c);
VALIDATE_OFFSET(CDecisionPage, m_barFrame12, 0x9ac);
VALIDATE_OFFSET(CDecisionPage, m_barFrame13, 0x9ec);
VALIDATE_OFFSET(CDecisionPage, m_labelText0, 0xa2c);
VALIDATE_OFFSET(CDecisionPage, m_labelText1, 0xa6c);
VALIDATE_OFFSET(CDecisionPage, m_labelText2, 0xaac);
VALIDATE_OFFSET(CDecisionPage, m_labelText3, 0xaec);
VALIDATE_OFFSET(CDecisionPage, m_labelText4, 0xb2c);
VALIDATE_OFFSET(CDecisionPage, m_labelText5, 0xb6c);
VALIDATE_OFFSET(CDecisionPage, m_labelText6, 0xbac);
VALIDATE_OFFSET(CDecisionPage, m_labelText7, 0xbec);
VALIDATE_OFFSET(CDecisionPage, m_labelText8, 0xc2c);
VALIDATE_OFFSET(CDecisionPage, m_labelText9, 0xc6c);
VALIDATE_OFFSET(CDecisionPage, m_labelText10, 0xcac);
VALIDATE_OFFSET(CDecisionPage, m_labelText11, 0xcec);
