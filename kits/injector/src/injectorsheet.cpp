// ---- Overview (plain English) ----
// The Object Injector's main window. It starts as a sheet showing only the cover picture with the
// caption "Please wait..."; a 1 ms one-shot timer then opens the link to the game and adds the single
// working page (CObjectInjectorDlg, the injector itself). It also sets the window title, starts /
// stops the background music when the game pauses or resumes, and marks itself "paused" when
// minimised. Most of the machinery lives in the base class CPropSheet (propsheet.cpp).
// Injector.exe (Creatures 1 applet "Object Injector") main window CInjectorSheet (reconstruction; tick 11 scaffold: every hooked
// member starts as the placeholder body, the reference bodies are in refs/injectorsheet/ref.cpp). Class declaration: src/injectorsheet.h.
// IMPLEMENT_DYNAMIC(CInjectorSheet, CPropSheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x004052d0 _GetBaseClass and 0x00405310 _GetBaseMessageMap (the static functions below),
// 0x004052e0 / 0x004052f0 the AFX_CLASSINIT initializer (static object 0x0040e7a4), 0x00405350 the scalar deleting destructor, the EH
// funclets 0x004053e8 / 0x00405400 (constructor: ~CObjectInjectorDlg m_injectorPage, ~CPropSheet), 0x0040545a / 0x00405472 (destructor:
// the same), 0x00405607 (AddInjectorPage's CString), 0x0040575d / 0x0040576f (ShowTitle's two CStrings), 0x004056b1 / 0x004056b9 /
// 0x004056cb (ShowPausedTitle's three CStrings). CPropSheet's empty OnEventData 0x00405330 / OnSpare 0x00405340 sit in this file
// (defined in src/propsheet.cpp). The base handlers are MFC 4.0 inlines: CWnd::OnSize = Default(); CWnd::SetTimer / KillTimer /
// IsIconic = the USER32 calls on m_hWnd; AfxGetApp() = AfxGetModuleState()->m_pCurrentWinApp.
#include <windows.h>
#include "injectorsheet.h"
#include "injectorapp.h"

// RE_CLASS(CInjectorSheet)
// RE_HOOK(GetRuntimeClass, 0x00405300)
// RE_HOOK(GetMessageMap, 0x00405320)
// RE_HOOK(CInjectorSheet, 0x00405370)
// RE_HOOK(~CInjectorSheet, 0x00405410)
// RE_HOOK(InitSheet, 0x00405480)
// RE_HOOK(CreateInjectorSheet, 0x00405490)
// RE_HOOK(OnCreate, 0x004054a0)
// RE_HOOK(OnInitDialog, 0x004054e0)
// RE_HOOK(OnShutdown, 0x00405520)
// RE_HOOK(OnTimer, 0x00405530)
// RE_HOOK(AddInjectorPage, 0x00405560)
// RE_HOOK(ShowPausedTitle, 0x00405610)
// RE_HOOK(ShowTitle, 0x004056e0)
// RE_HOOK(OnNewSubject, 0x00405780)
// RE_HOOK(OnResume, 0x00405790)
// RE_HOOK(OnPause, 0x004057a0)
// RE_HOOK(OnPauseChange, 0x004057b0)
// RE_HOOK(OnSize, 0x004057d0)

static CRuntimeClass* __stdcall CInjectorSheet_GetBaseClass()  // 0x004052d0
{
    return RUNTIME_CLASS(CPropSheet);  // 0x0040e570
}

const CRuntimeClass CInjectorSheet::classCInjectorSheet = {
    "CInjectorSheet", sizeof(CInjectorSheet), 0xFFFF, NULL, &CInjectorSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CInjectorSheet(RUNTIME_CLASS(CInjectorSheet));  // 0x0040e7a4

static const AFX_MSGMAP* __stdcall CInjectorSheet_GetBaseMessageMap()  // 0x00405310
{
    return &CPropSheet::messageMap;  // 0x0040bc08
}

// 0x0040b770: ON_WM_CREATE, ON_WM_TIMER, ON_WM_SIZE
static const AFX_MSGMAP_ENTRY CInjectorSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CInjectorSheet::OnCreate},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CInjectorSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CInjectorSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CInjectorSheet::messageMap = {&CInjectorSheet_GetBaseMessageMap, CInjectorSheet_messageEntries};

// MFC run-time type information: says "I am a CInjectorSheet".
// 0x00405300
CRuntimeClass* CInjectorSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CInjectorSheet::classCInjectorSheet;
}

// Returns this window's message table (WM_CREATE, WM_TIMER, WM_SIZE).
// 0x00405320
const AFX_MSGMAP* CInjectorSheet::GetMessageMap() const
{
    return &CInjectorSheet::messageMap;
}

// Constructor: the base class does the set-up; InitSheet repeats CPropSheet::Init (so the folder change,
// icon and link state are set twice, harmlessly).
// 0x00405370
CInjectorSheet::CInjectorSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropSheet(caption, font, pParentWnd, iSelectPage)
{
    InitSheet(font);
}

// Destructor: nothing to do by hand.
// 0x00405410
CInjectorSheet::~CInjectorSheet()
{
}

// Runs the shared set-up of the base class again (see the constructor).
// 0x00405480
void CInjectorSheet::InitSheet(CFont* font)
{
    CPropSheet::Init(font);
}

// Creates the window with the cover page showing Jigsaw.bmp (from the game folder).
// 0x00405490
BOOL CInjectorSheet::CreateInjectorSheet()
{
    return CPropSheet::CreateSheet("Jigsaw.bmp");
}

// WM_CREATE: after the base class, opens the kit's own registry key
// HKCU\Software\Gameware Development\Creatures 1\Injector Kit\1.0 (window position etc.); the window is
// not created if that fails.
// 0x004054a0
int CInjectorSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropSheet::OnCreate(lpCreateStruct) == -1) {
        return -1;
    }
    return m_registry.OpenUser("Gameware Development", "Creatures 1\\Injector Kit", "1.0") ? 0 : -1;
}

// Called when the window is first shown: clears the minimise-pause flags and starts the one-shot
// "start" timer (1 ms) whose tick adds the injector page.
// 0x004054e0
BOOL CInjectorSheet::OnInitDialog()
{
    CPropSheet::OnInitDialog();
    m_iconPaused = FALSE;
    m_pagePaused = FALSE;
    // REVIEW-QUIRK R-INJ-09: the timer id is m_unlinked (1 = "not linked yet"), post-incremented to 2, so the
    // flag doubles as a timer counter. Harmless, because OpenLink sets it to 0 anyway; but id 1 may collide
    // with the base class's sound timer, whose id is uninitialised (R-INJ-01), and replace it.
    m_unknown220 = SetTimer(m_unlinked++, 1, NULL);
    return FALSE;
}

// Closing hook: nothing to stop in the Injector.
// 0x00405520
void CInjectorSheet::OnShutdown()
{
}

// WM_TIMER: the start timer fires once (killed at once) and adds the injector page; every other timer
// goes to the base class (the sound timer).
// 0x00405530
void CInjectorSheet::OnTimer(UINT nIDEvent)
{
    if (m_unknown220 == nIDEvent) {
        KillTimer(nIDEvent);
        AddInjectorPage();
        return;
    }
    CPropSheet::OnTimer(nIDEvent);
    return;
}

// Connects to the game and, if that works, adds the injector page and shows the normal title.
// Meanwhile the caption is string 0x65, "Object Injector... ".
// 0x00405560
void CInjectorSheet::AddInjectorPage()
{
    CString text;
    text.LoadString(0x65);
    SetWindowText(text);
    // REVIEW-QUIRK R-INJ-10: if the link or the page set-up fails, nothing tells the user beyond OpenLink's
    // own error boxes: the window stays open on the cover picture with the "Object Injector..." caption and
    // no way to inject anything until it is closed.
    if (OpenLink())
    {
        if (m_injectorPage.Setup(this, NULL, "Black.bmp", m_font))
        {
            AddPage(&m_injectorPage);
            ShowTitle();
        }
    }
}

// Title for the paused state: string 0x66 "Object Injector " followed by string 0x67, which Injector.exe
// does not contain, so the paused title looks exactly like the normal one.
// 0x00405610
void CInjectorSheet::ShowPausedTitle()
{
    CString text;
    CString suffix;
    text.LoadString(0x66);
    suffix.LoadString(0x67);
    CString title = text + suffix;
    SetWindowText(title);
    title.Empty();
}

// Normal title: string 0x66, "Object Injector ".
// 0x004056e0
void CInjectorSheet::ShowTitle()
{
    CString text;
    text.LoadString(0x66);
    CString title(text);
    SetWindowText(title);
    title.Empty();
}

// New-creature hook: nothing to do for the Injector.
// 0x00405780
void CInjectorSheet::OnNewSubject()
{
}

// Game resumed: start the background music again (the app plays "kith").
// 0x00405790
void CInjectorSheet::OnResume()
{
    ((CInjectorApp*)AfxGetApp())->PlayMusic();
}

// Game paused: stop the background music.
// 0x004057a0
void CInjectorSheet::OnPause()
{
    ((CInjectorApp*)AfxGetModuleState()->m_pCurrentWinApp)->StopMusic();
}

// Pause / resume hook: only flips m_pagePaused, which only OnSize reads.
// 0x004057b0
void CInjectorSheet::OnPauseChange()
{
    // m_pagePaused is a 32-bit BOOL at +0xa20 (m_iconPaused follows at +0xa24).
    // The binary contains only this single store and no calls (CFG: one block,
    // no callees). The Ghidra remark "Score Kit also toggled its page" refers to
    // Score Kit's CScoreSheet, not to this binary, so no page call is made here.
    m_pagePaused = !m_pagePaused;
}

// WM_SIZE: minimising "pauses" the kit (flag + paused title); restoring un-pauses it. Ignored while
// the game itself is paused.
// 0x004057d0
void CInjectorSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (IsPaused())
        return;
    // REVIEW-QUIRK R-INJ-11: the minimise pause only flips m_pagePaused and changes the title (to the same
    // text, see ShowPausedTitle): the music keeps playing while minimised. Because m_pagePaused is also
    // flipped by the activation auto-pause in CPropSheet::WindowProc, the two can get out of step, so a
    // later restore may "un-pause" a kit that was never paused (or skip one that was). Nothing visible
    // depends on the flag in the Injector.
    if (nType == SIZE_MINIMIZED && !m_iconPaused)
    {
        EnableAutoPause(TRUE);
        OnPauseChange();
        ShowPausedTitle();
        m_iconPaused = TRUE;
    }
    if (m_pagePaused == TRUE && nType != SIZE_MINIMIZED)
    {
        if (!IsIconic())
        {
            EnableAutoPause(FALSE);
            OnPauseChange();
            ShowTitle();
            m_iconPaused = FALSE;
        }
    }
}
