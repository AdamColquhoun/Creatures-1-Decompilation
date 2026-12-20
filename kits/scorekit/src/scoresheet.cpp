// ---- Overview (plain English) ----
// Score Kit's main window. It is the generic kit sheet (CPropSheet) plus the score tab: shortly after
// the window opens (a 1 ms one-shot timer, so the window is visible first) it connects to the game and
// adds the score tab. It shows the title "Leistungs-Set" (this copy carries the German resources; the
// string means "Score Kit"), adds " - Unterbrochen" ("interrupted") while paused, and routes the game's
// events: "score changed" refreshes the tab, pause / resume pauses the tab and stops / restarts the
// music. Minimizing the window pauses the tab too.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) main window CScoreSheet (reconstruction; tick 11 scaffold: every hooked member
// starts as the placeholder body, the reference bodies are in refs/scoresheet/ref.cpp). Class declaration: src/scoresheet.h.
// IMPLEMENT_DYNAMIC(CScoreSheet, CPropSheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00402f70 _GetBaseClass and 0x00402fb0 _GetBaseMessageMap (the static functions below),
// 0x00402f80 / 0x00402f90 the AFX_CLASSINIT initializer (static object 0x0040c650), 0x00402fd0 the scalar deleting destructor, the EH
// funclets 0x00403068 / 0x00403080 (constructor: ~CScorePage m_scorePage, ~CPropSheet), 0x004030da / 0x004030f2 (destructor: the
// same), 0x004032ae (AddScorePage's CString), 0x0040333d / 0x0040334f (ShowTitle's two CStrings), 0x00403441 / 0x00403449 /
// 0x0040345b (ShowPausedTitle's three CStrings). The base handlers are MFC 4.0 inlines: CWnd::OnSize = Default(); CWnd::SetTimer /
// KillTimer / IsIconic = the USER32 calls on m_hWnd; AfxGetApp() = AfxGetModuleState()->m_pCurrentWinApp.
#include <windows.h>
#include "scoresheet.h"
#include "scorekitapp.h"

// RE_CLASS(CScoreSheet)
// RE_HOOK(GetRuntimeClass, 0x00402fa0)
// RE_HOOK(GetMessageMap, 0x00402fc0)
// RE_HOOK(CScoreSheet, 0x00402ff0)
// RE_HOOK(~CScoreSheet, 0x00403090)
// RE_HOOK(InitSheet, 0x00403100)
// RE_HOOK(CreateScoreSheet, 0x00403110)
// RE_HOOK(OnCreate, 0x00403120)
// RE_HOOK(OnInitDialog, 0x00403160)
// RE_HOOK(OnShutdown, 0x004031b0)
// RE_HOOK(OnEventData, 0x004031c0)
// RE_HOOK(OnTimer, 0x004031d0)
// RE_HOOK(AddScorePage, 0x00403200)
// RE_HOOK(ShowTitle, 0x004032c0)
// RE_HOOK(OnPauseChange, 0x00403360)
// RE_HOOK(OnResume, 0x00403380)
// RE_HOOK(OnPause, 0x00403390)
// RE_HOOK(ShowPausedTitle, 0x004033a0)
// RE_HOOK(OnNewSubject, 0x00403470)
// RE_HOOK(OnSize, 0x00403480)

// MFC run-time type info: the base class of CScoreSheet is CPropSheet.
static CRuntimeClass* __stdcall CScoreSheet_GetBaseClass()  // 0x00402f70
{
    return RUNTIME_CLASS(CPropSheet);  // 0x0040c0c8
}

const CRuntimeClass CScoreSheet::classCScoreSheet = {
    "CScoreSheet", sizeof(CScoreSheet), 0xFFFF, NULL, &CScoreSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CScoreSheet(RUNTIME_CLASS(CScoreSheet));  // 0x0040c650

// MFC message routing: unhandled messages go to CPropSheet's table.
static const AFX_MSGMAP* __stdcall CScoreSheet_GetBaseMessageMap()  // 0x00402fb0
{
    return &CPropSheet::messageMap;  // 0x0040a160
}

// 0x0040a388: ON_WM_CREATE, ON_WM_TIMER, ON_WM_SIZE
// Window messages handled here (the rest go to CPropSheet).
static const AFX_MSGMAP_ENTRY CScoreSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CScoreSheet::OnCreate},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CScoreSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CScoreSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CScoreSheet::messageMap = {&CScoreSheet_GetBaseMessageMap, CScoreSheet_messageEntries};

// Returns the class descriptor above.
// 0x00402fa0
CRuntimeClass* CScoreSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CScoreSheet::classCScoreSheet;
}

// Returns the message table above.
// 0x00402fc0
const AFX_MSGMAP* CScoreSheet::GetMessageMap() const
{
    return &CScoreSheet::messageMap;
}

// Constructor: the generic sheet, the score page member, then the common set-up once more.
// 0x00402ff0
CScoreSheet::CScoreSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage)
    : CPropSheet(caption, font, pParentWnd, iSelectPage)
{
    InitSheet(font);
}

// Destructor: nothing by hand.
// 0x00403090
CScoreSheet::~CScoreSheet()
{
}

// Repeats CPropSheet's common set-up (already done by CPropSheet's constructor).
// 0x00403100
void CScoreSheet::InitSheet(CFont* font)
{
    CPropSheet::Init(font);
}

// Creates the window with Score.bmp on the cover tab.
// 0x00403110
BOOL CScoreSheet::CreateScoreSheet()
{
    return CPropSheet::CreateSheet("Score.bmp");
}

// WM_CREATE: after the base set-up, opens the kit's own registry key
// HKCU\SOFTWARE\Gameware Development\Creatures 1\Score Kit\1.0; the window refuses to open without it.
// 0x00403120
int CScoreSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropSheet::OnCreate(lpCreateStruct) == -1)
        return -1;
    return m_registry.OpenUser("Gameware Development", "Creatures 1\\Score Kit", "1.0") ? 0 : -1;
}

// WM_INITDIALOG: no creature query for this kit, the base set-up, then a 1 ms one-shot "start" timer
// whose id is m_unlinked (1); OnTimer adds the score tab when it fires.
// 0x00403160
BOOL CScoreSheet::OnInitDialog()
{
    SkipSubjectQuery();
    CPropSheet::OnInitDialog();
    m_iconPaused = FALSE;
    m_pagePaused = FALSE;
    m_unknown220 = SetTimer(m_unlinked++, 1, NULL);
    return FALSE;
}

// The window is closing: stop the score tab's timer.
// 0x004031b0
void CScoreSheet::OnShutdown()
{
    m_scorePage.StopTimer();
}

// The game reported a data event (the score changed, see the game's CScore::Notify): redraw at once.
// 0x004031c0
void CScoreSheet::OnEventData(VARIANT* argument)
{
    m_scorePage.Refresh();
}

// WM_TIMER: the one-shot start timer adds the score tab; other timers go to CPropSheet.
// 0x004031d0
void CScoreSheet::OnTimer(UINT nIDEvent)
{
    if (m_unknown220 == nIDEvent) {
        KillTimer(nIDEvent);
        AddScorePage();
        return;
    }
    CPropSheet::OnTimer(nIDEvent);
    return;
}

// Sets the title (string 0x65), connects to the game and, if that worked, adds the score tab with the
// title string 0x6e. Without a connection only the cover tab is shown.
// 0x00403200
void CScoreSheet::AddScorePage()
{
    CString text;
    text.LoadString(0x65);
    SetWindowText(text);
    if (OpenLink()) {
        text.LoadString(0x6e);
        if (m_scorePage.Setup(this, text, m_font)) {
            AddPage(&m_scorePage);
            ShowTitle();
        }
    }
}

// Shows the normal title (string 0x65). The extra copy into a second CString changes nothing.
// 0x004032c0
void CScoreSheet::ShowTitle()
{
    CString text;
    text.LoadString(0x65);
    CString title(text);
    SetWindowText(title);
    title.Empty();
}

// The pause state flipped: flips our own flag and pauses / resumes the score tab.
// 0x00403360
void CScoreSheet::OnPauseChange()
{
    m_pagePaused = !m_pagePaused;
    m_scorePage.TogglePause();
}

// Resume after a game pause: restart the background music.
// 0x00403380
void CScoreSheet::OnResume()
{
    ((CScoreKitApp*)AfxGetApp())->PlayMusic();
}

// Game pause: stop the background music.
// 0x00403390
void CScoreSheet::OnPause()
{
    ((CScoreKitApp*)AfxGetApp())->StopMusic();
}

// Shows the paused title: string 0x65 followed by string 0x6c (" - Unterbrochen").
// 0x004033a0
void CScoreSheet::ShowPausedTitle()
{
    CString text;
    CString suffix;
    text.LoadString(0x65);
    suffix.LoadString(0x6c);
    CString title = text + suffix;
    SetWindowText(title);
    title.Empty();
}

// A new creature was selected: nothing to do for Score Kit.
// 0x00403470
void CScoreSheet::OnNewSubject()
{
}

// WM_SIZE: minimizing pauses the score tab (unless the game is paused); restoring resumes it if it is
// still marked paused, and turns off the auto-pause for the activation that follows the restore.
// 0x00403480
void CScoreSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (IsPaused() == 0) {
        if (nType == SIZE_MINIMIZED && m_iconPaused == 0) {
            EnableAutoPause(TRUE);
            OnPauseChange();
            ShowPausedTitle();
            m_iconPaused = TRUE;
        }
        // REVIEW-QUIRK R-SCO-20: m_pagePaused is toggled by every pause source (auto-pause on activation,
        // minimizing, game pause), so it does not really say who paused the tab. Example: auto-paused by Alt+Tab
        // (flag 1), then minimized: OnPauseChange flips the tab back to running while the window is an icon.
        // Any WM_SIZE other than minimize (also a plain resize) resumes a tab paused for another reason.
        if (m_pagePaused == 1 && nType != SIZE_MINIMIZED) {
            if (!::IsIconic(m_hWnd)) {
                EnableAutoPause(FALSE);
                OnPauseChange();
                ShowTitle();
                m_iconPaused = FALSE;
            }
        }
    }
}
