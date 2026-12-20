// ---- Overview (plain English) ----
// COptionsPage is the "Options" tab: check boxes for the three alerts (life force below the warn
// level, pregnancy, birth soon) and for showing message boxes at all, the warn level (0..99 percent,
// digits only, with a spin button), "Always On Top", "About" and "Close". Each change is passed to
// the sheet at once (SetOptions), and the sheet saves the settings to the registry when the kit
// closes. The creature list reads the alert settings from THIS page (its getters), not the sheet.
// observation.exe (Creatures 1 applet "Observation Kit") alert options page COptionsPage (reconstruction; tick 10 scaffold (queue 10):
// every hooked member starts as the placeholder body, the reference bodies are in refs/optionspage/ref.cpp). Class declaration:
// src/optionspage.h; the sheet it reads and writes: src/overviewsheet.h; the About box OnAbout shows: src/versiondlg.h (CVersionDlg).
// IMPLEMENT_DYNCREATE(COptionsPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00401070 _GetBaseClass and 0x004012e0 _GetBaseMessageMap (the static functions below), 0x00401080
// / 0x00401090 the AFX_CLASSINIT initializer (static object 0x0040a3b8), 0x004011a0 the scalar deleting destructor, the EH funclets
// 0x00401065 (CreateObject: CObject::operator delete 0x00401750), 0x00401161 / 0x0040116f / 0x0040117d / 0x00401195 (constructor:
// ~CNumEdit, ~CWnd / ~CSpinButtonCtrl of the spin button, ~CPropertyPage), 0x0040121a / 0x00401228 / 0x00401240 (destructor: the same
// members), 0x004013bd (OnAbout: the implicit ~CVersionDlg 0x004013d0 of its local, with its funclets 0x00401414 ~CString / 0x00401429
// ~CDialog), 0x0040150a (GetWarnLevel: ~CString of its local), and the shared inline MFC copies at the end of the file (CObject
// Serialize / operator delete / AssertValid / Dump 0x00401740..0x00401770, CWnd DoDataExchange / BeginModalState / EndModalState
// 0x00401780..0x004017a0, CSpinButtonCtrl's scalar deleting destructor 0x004017b0). The inline MFC used: the CSpinButtonCtrl()
// constructor, CPropertyPage::OnDestroy (= CWnd::Default()), CEdit::LimitText / CSpinButtonCtrl::SetRange (SendMessageA).
#include <windows.h>
#include "optionspage.h"
#include "overviewsheet.h"
#include "versiondlg.h"

// RE_CLASS(COptionsPage)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(GetRuntimeClass, 0x004010a0)
// RE_HOOK(COptionsPage, 0x004010b0)
// RE_HOOK(~COptionsPage, 0x004011c0)
// RE_HOOK(DoDataExchange, 0x00401250)
// RE_HOOK(GetMessageMap, 0x004012f0)
// RE_HOOK(OnCloseButton, 0x00401300)
// RE_HOOK(OnAlwaysOnTop, 0x00401340)
// RE_HOOK(OnAbout, 0x00401370)
// RE_HOOK(Setup, 0x00401440)
// RE_HOOK(GetWarnLevel, 0x00401480)
// RE_HOOK(GetAlertNearDeath, 0x00401520)
// RE_HOOK(GetAlertOnPregnancy, 0x00401530)
// RE_HOOK(GetAlertOnBirth, 0x00401540)
// RE_HOOK(GetMessageBox, 0x00401550)
// RE_HOOK(OnInitDialog, 0x00401560)
// RE_HOOK(OnAlertNearDeath, 0x00401620)
// RE_HOOK(OnAlertOnBirth, 0x00401640)
// RE_HOOK(OnMessageBox, 0x00401660)
// RE_HOOK(OnAlertOnPregnancy, 0x00401680)
// RE_HOOK(OnDestroy, 0x004016a0)
// RE_HOOK(SaveOptions, 0x004016c0)
// RE_HOOK(OnKillActive, 0x00401700)
// RE_HOOK(TogglePause, 0x00401720)

// MFC plumbing: run-time class record (IMPLEMENT_DYNCREATE) and the message map (the buttons and
// check boxes, WM_DESTROY).
static CRuntimeClass* __stdcall COptionsPage_GetBaseClass()  // 0x00401070
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass COptionsPage::classCOptionsPage = {
    "COptionsPage", sizeof(COptionsPage), 0xFFFF, &COptionsPage::CreateObject, &COptionsPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_COptionsPage(RUNTIME_CLASS(COptionsPage));  // 0x0040a3b8

static const AFX_MSGMAP* __stdcall COptionsPage_GetBaseMessageMap()  // 0x004012e0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x00408008: ON_COMMAND 0x3f6 / 0x3ee / 0x3f5 / 0x3ef / 0x3f1 / 0x3f2 / 0x3f0, ON_WM_DESTROY
static const AFX_MSGMAP_ENTRY COptionsPage_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, 0x3f6, 0x3f6, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnCloseButton},
    {WM_COMMAND, CN_COMMAND, 0x3ee, 0x3ee, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnAlwaysOnTop},
    {WM_COMMAND, CN_COMMAND, 0x3f5, 0x3f5, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnAbout},
    {WM_COMMAND, CN_COMMAND, 0x3ef, 0x3ef, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnAlertNearDeath},
    {WM_COMMAND, CN_COMMAND, 0x3f1, 0x3f1, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnAlertOnBirth},
    {WM_COMMAND, CN_COMMAND, 0x3f2, 0x3f2, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnMessageBox},
    {WM_COMMAND, CN_COMMAND, 0x3f0, 0x3f0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnAlertOnPregnancy},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COptionsPage::OnDestroy},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP COptionsPage::messageMap = {&COptionsPage_GetBaseMessageMap, COptionsPage_messageEntries};

// Factory function used by MFC (DYNCREATE).
// 0x00401000
CObject* __stdcall COptionsPage::CreateObject()
{
    return new COptionsPage;
}

// MFC run-time type information: says "I am a COptionsPage".
// 0x004010a0
CRuntimeClass* COptionsPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COptionsPage::classCOptionsPage;
}

// Constructor: the built-in defaults (on top, the three alerts on, message boxes off).
// 0x004010b0
COptionsPage::COptionsPage() : CPropertyPage(COptionsPage::IDD)
{
    // REVIEW-BUG R-OBS-04: these defaults, not the saved settings, are what the creature list uses until
    // the Options tab has been opened once: only OnInitDialog copies the sheet's (registry) values in,
    // and property pages are created when first shown. So a user who switched "Message Box" on gets no
    // alert boxes in the next session until they visit this tab. And when the tab is first shown, the
    // check boxes are filled (DDX in CPropertyPage::OnInitDialog) BEFORE OnInitDialog loads the saved
    // values, so they show these defaults while the members hold the saved ones. A click then flips the
    // member, which can leave the box and the real setting opposite.
    m_onTop = TRUE;
    m_messageBox = FALSE;
    m_alertNearDeath = TRUE;
    m_paused = FALSE;
    m_alertPregnancy = TRUE;
    m_alertBirth = TRUE;
}

// Destructor: nothing to do.
// 0x004011c0
COptionsPage::~COptionsPage()
{
}

// Connects the spin button and the warn-level field, and moves the five check boxes to and from
// their members.
// 0x00401250
void COptionsPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x3f3, m_spin);
    DDX_Check(pDX, 0x3ee, m_onTop);
    DDX_Control(pDX, 0x3f4, m_warnEdit);
    DDX_Check(pDX, 0x3ef, m_alertNearDeath);
    DDX_Check(pDX, 0x3f0, m_alertPregnancy);
    DDX_Check(pDX, 0x3f1, m_alertBirth);
    DDX_Check(pDX, 0x3f2, m_messageBox);
}

// Returns the message table.
// 0x004012f0
const AFX_MSGMAP* COptionsPage::GetMessageMap() const
{
    return &COptionsPage::messageMap;
}

// "Close": hands the settings to the sheet and closes the kit.
// 0x00401300
void COptionsPage::OnCloseButton()
{
    m_sheet->SetOptions(m_alertNearDeath, m_alertPregnancy, m_alertBirth, m_messageBox, GetWarnLevel());
    m_sheet->CloseSheet();
}

// "Always On Top": toggles the setting and applies it to the window at once.
// 0x00401340
void COptionsPage::OnAlwaysOnTop()
{
    m_onTop = !m_onTop;
    m_sheet->SetOnTop(m_onTop);
    m_sheet->ApplyOnTop();
}

// "About": shows the version box.
// 0x00401370
void COptionsPage::OnAbout()
{
    CVersionDlg dlg(NULL);
    dlg.DoModal();
}

// Called by OpenLink: remembers the sheet and copies its "on top" and pause state.
// 0x00401440
void COptionsPage::Setup(COverviewSheet* sheet)
{
    m_dialogReady = FALSE;
    m_sheet = sheet;
    m_onTop = sheet->GetOnTop();
    m_paused = m_sheet->IsPaused();
}

// The warn level: what the edit field holds once the page exists (an empty field gives 0, which
// switches the warning off), otherwise the sheet's value.
// 0x00401480
int COptionsPage::GetWarnLevel()
{
    CString text;
    int level;
    if (!m_dialogReady) {
        level = m_sheet->GetWarnLevel();
    } else {
        m_warnEdit.GetWindowText(text);
        level = atoi(text);
    }
    return level;
}

// Returns this page's "alert near death" setting (see R-OBS-04).
// 0x00401520
BOOL COptionsPage::GetAlertNearDeath()
{
    return m_alertNearDeath;
}

// Returns this page's "alert on pregnancy" setting.
// 0x00401530
BOOL COptionsPage::GetAlertOnPregnancy()
{
    return m_alertPregnancy;
}

// Returns this page's "alert on birth" setting.
// 0x00401540
BOOL COptionsPage::GetAlertOnBirth()
{
    return m_alertBirth;
}

// Returns this page's "show message boxes" setting.
// 0x00401550
BOOL COptionsPage::GetMessageBox()
{
    return m_messageBox;
}

// Page start-up: loads the alert settings and warn level from the sheet (see R-OBS-04: after the
// check boxes were already filled), limits the field to 2 digits and the spin button to 0..99.
// 0x00401560
BOOL COptionsPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_dialogReady = TRUE;
    m_alertNearDeath = m_sheet->GetAlertNearDeath();
    m_alertPregnancy = m_sheet->GetAlertOnPregnancy();
    m_alertBirth = m_sheet->GetAlertOnBirth();
    m_messageBox = m_sheet->GetMessageBox();
    char text[8];
    _itoa(m_sheet->GetWarnLevel(), text, 10);
    m_warnEdit.SetWindowText(text);
    m_warnEdit.LimitText(2);
    m_spin.SetRange(0, 99);
    return TRUE;
}

// Check box: alert near death (toggle, then hand the settings to the sheet).
// 0x00401620
void COptionsPage::OnAlertNearDeath()
{
    m_alertNearDeath = !m_alertNearDeath;
    SaveOptions();
}

// Check box: alert on birth.
// 0x00401640
void COptionsPage::OnAlertOnBirth()
{
    m_alertBirth = !m_alertBirth;
    SaveOptions();
}

// Check box: show message boxes.
// 0x00401660
void COptionsPage::OnMessageBox()
{
    m_messageBox = !m_messageBox;
    SaveOptions();
}

// Check box: alert on pregnancy.
// 0x00401680
void COptionsPage::OnAlertOnPregnancy()
{
    m_alertPregnancy = !m_alertPregnancy;
    SaveOptions();
}

// WM_DESTROY: hands the settings to the sheet one last time.
// 0x004016a0
void COptionsPage::OnDestroy()
{
    CPropertyPage::OnDestroy();
    SaveOptions();
}

// Passes the four alert settings and the warn level to the sheet.
// 0x004016c0
void COptionsPage::SaveOptions()
{
    int warnLevel = GetWarnLevel();
    m_sheet->SetOptions(m_alertNearDeath, m_alertPregnancy, m_alertBirth, m_messageBox, warnLevel);
}

// Leaving the tab: hands the settings to the sheet.
// 0x00401700
BOOL COptionsPage::OnKillActive()
{
    SaveOptions();
    return CPropertyPage::OnKillActive();
}

// Flips the pause flag (kept, but read by nothing).
// 0x00401720
void COptionsPage::TogglePause()
{
    m_paused = !m_paused;
}
