// ---- Overview (plain English) ----
// The Health Kit's main window. Start-up runs in two steps: the window opens on its cover picture,
// then a 1 ms timer fires once and AddPages connects to the game and adds the four real pages. The
// title shows "Health Kit - <creature name>" (with " Paused - " while paused). Minimising the window
// pauses the pages, restoring it resumes them; game pause / resume also stops / restarts the music.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") main window CHealthSheet (reconstruction; queue groups 18-19 = queues 18 / 19,
// CHealthSheet A / B, prep 2026-12-12). Class declaration: src/healthsheet.h. Ported from applets/breederskit's sexsheet.cpp (CSexSheet;
// the bodies of its FINAL refs/sexsheet/ref.cpp, read-only) and Owner's Kit's ownersheet.cpp (COwnerSheet::IsSheetPaused 0x00401f90) and
// checked against HealthKit.exe's own bytes (archive/match/verify_ported_g18_19.py -> archive/logs/verify-ported-g18-19.log): identical
// (masked) to Breeder's Kit (and Owner's Kit where it has them): GetRuntimeClass / GetMessageMap (BK 0x0040ac10 / 0x0040ac30), InitSheet /
// CreateHealthSheet / OnCreate (0x0040ae40..BreedersKit.exe 0x0040ae9f -> 0x00410000; "Health.bmp", "Creatures 1\Health Kit"), OnTimer (0x0040af00),
// OnResume / OnPause (BreedersKit.exe 0x0040b1f0 / BreedersKit.exe 0x0040b200), ShowPausedTitle / ShowTitle (0x0040b210 / BreedersKit.exe 0x0040b300; strings 0x66 / 0x67 for BK's 0x6c /
// 0x6d), OnNewSubject (BreedersKit.exe 0x0040b3b0), OnSize (0x0040b3c0; m_pagePaused / m_iconPaused +0x42e0 / +0x42e4 for +0x3594 / +0x3598),
// IsSheetPaused (OK OwnersKit.exe 0x00401f90); the UINT-caption constructor 0x0040fd40 = the LPCSTR one 0x0040fe50 except the base constructor
// (CPropSheet's UINT one 0x00406de0); ADAPTED (read end to end, same log section 3): the constructors (four pages), the destructor,
// OnInitDialog (no moniker macro), AddPages (four pages: strings 0x65 / 0x6e / 0x71 / 0x70 / 0x6f, "Health" / "Black.bmp"), OnPauseChange
// (four pages); NEW: OnShutdown (StopTimer of three pages).
// IMPLEMENT_DYNAMIC(CHealthSheet, CPropSheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code,
// not reconstructed as source: 0x0040fce0 _GetBaseClass and 0x0040fd20 _GetBaseMessageMap (the static functions below; the message map
// 0x00413360's pfnGetBaseMap is 0x0040fd20, it returns &CPropSheet::messageMap 0x004129c8), 0x0040fcf0 / 0x0040fd00 the AFX_CLASSINIT
// initializer (static object 0x00416998), 0x0040fe30 the scalar deleting destructor, the EH funclets 0x0040fde5 / 0x0040fdf3 /
// 0x0040fe01 / 0x0040fe0f / 0x0040fe27 (UINT constructor: ~CAddObjectPage, ~CScannerPage, ~CStatePage, ~CFitnessPage, ~CPropSheet),
// 0x0040fef5 / 0x0040ff03 / 0x0040ff11 / 0x0040ff1f / 0x0040ff37 (LPCSTR constructor: the same), 0x0040ffac / 0x0040ffba / 0x0040ffc8 /
// 0x0040ffd6 / 0x0040ffee (destructor: the same), 0x00410250 (AddPages' CString), 0x0041031d / 0x00410325 / 0x0041032d / 0x0041033f
// (ShowPausedTitle's four CStrings), 0x004103d5 / 0x004103e7 (ShowTitle's two CStrings). The base handlers are MFC 4.0 inlines:
// CWnd::OnSize = Default(); CWnd::SetTimer / KillTimer / IsIconic = the USER32 calls on m_hWnd; AfxGetApp() =
// AfxGetModuleState()->m_pCurrentWinApp.
// ORIGINAL QUIRKs (reproduced, tested as such): OnInitDialog ignores CPropSheet::OnInitDialog's result, returns FALSE and uses m_unlinked
// as its timer id (post-incremented); the constructors leave m_pagePaused / m_iconPaused uninitialised (OnInitDialog clears them);
// OnShutdown stops three pages' timers, not the add-object page's (CAddObjectPage has no StopTimer); AddPages stops at the first page
// whose Setup fails (the pages before it stay added, ShowTitle is not called); the UINT-caption constructor is dead code. No
// uninitialised reads in these bodies as the program uses them (only an OnSize / OnPauseChange before OnInitDialog would read
// m_pagePaused / m_iconPaused unset).
#include <windows.h>
#include "healthsheet.h"
#include "healthkitapp.h"

// RE_CLASS(CHealthSheet)
// RE_HOOK(GetRuntimeClass, 0x0040fd10)
// RE_HOOK(GetMessageMap, 0x0040fd30)
// RE_HOOK(CHealthSheet, 0x0040fd40)
// RE_HOOK(CHealthSheet, 0x0040fe50)
// RE_HOOK(~CHealthSheet, 0x0040ff40)
// RE_HOOK(InitSheet, 0x00410000)
// RE_HOOK(CreateHealthSheet, 0x00410010)
// RE_HOOK(OnCreate, 0x00410020)
// RE_HOOK(OnInitDialog, 0x00410060)
// RE_HOOK(OnShutdown, 0x004100a0)
// RE_HOOK(OnTimer, 0x004100d0)
// RE_HOOK(AddPages, 0x00410100)
// RE_HOOK(ShowPausedTitle, 0x00410260)
// RE_HOOK(ShowTitle, 0x00410350)
// RE_HOOK(IsSheetPaused, 0x004103f0)
// RE_HOOK(OnResume, 0x00410400)
// RE_HOOK(OnPause, 0x00410410)
// RE_HOOK(OnNewSubject, 0x00410420)
// RE_HOOK(OnPauseChange, 0x00410430)
// RE_HOOK(OnSize, 0x00410480)

// MFC plumbing (IMPLEMENT_DYNAMIC / BEGIN_MESSAGE_MAP written out): the type record and message table.
static CRuntimeClass* __stdcall CHealthSheet_GetBaseClass()  // 0x0040fce0
{
    return RUNTIME_CLASS(CPropSheet);  // 0x004162d8
}

const CRuntimeClass CHealthSheet::classCHealthSheet = {
    "CHealthSheet", sizeof(CHealthSheet), 0xFFFF, NULL, &CHealthSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CHealthSheet(RUNTIME_CLASS(CHealthSheet));  // 0x00416998

static const AFX_MSGMAP* __stdcall CHealthSheet_GetBaseMessageMap()  // 0x0040fd20
{
    return &CPropSheet::messageMap;  // 0x004129c8
}

// 0x00413368: ON_WM_CREATE, ON_WM_TIMER, ON_WM_SIZE
static const AFX_MSGMAP_ENTRY CHealthSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CHealthSheet::OnCreate},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CHealthSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CHealthSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CHealthSheet::messageMap = {&CHealthSheet_GetBaseMessageMap, CHealthSheet_messageEntries};

// MFC plumbing: run-time type information.
// 0x0040fd10
CRuntimeClass* CHealthSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CHealthSheet::classCHealthSheet;
}

// MFC plumbing: this class's message table.
// 0x0040fd30
const AFX_MSGMAP* CHealthSheet::GetMessageMap() const
{
    return &CHealthSheet::messageMap;
}

// Constructor with a resource-number caption. Dead code: nothing creates the sheet this way.
// 0x0040fd40
CHealthSheet::CHealthSheet(UINT nIDCaption, CFont* font, CWnd* pParentWnd, UINT iSelectPage)
    : CPropSheet(nIDCaption, font, pParentWnd, iSelectPage)
{
    // ORIGINAL QUIRK: unreferenced (dead code); m_pagePaused / m_iconPaused are left unset (OnInitDialog clears them)
    InitSheet(font);
}

// The constructor actually used (by InitInstance): builds the four page members and initialises the base.
// 0x0040fe50
CHealthSheet::CHealthSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage)
    : CPropSheet(caption, font, pParentWnd, iSelectPage)
{
    // ORIGINAL QUIRK: m_pagePaused / m_iconPaused are left unset (OnInitDialog clears them)
    InitSheet(font);
}

// Destructor: the pages and the base clean up after themselves.
// 0x0040ff40
CHealthSheet::~CHealthSheet()
{
}

// Runs the shared CPropSheet initialisation (game folder, icon, link state). The base constructor has
// already run it once, so it runs twice.
// 0x00410000
void CHealthSheet::InitSheet(CFont* font)
{
    CPropSheet::Init(font);
}

// Creates the window with the cover picture "Health.bmp".
// 0x00410010
BOOL CHealthSheet::CreateHealthSheet()
{
    return CPropSheet::CreateSheet("Health.bmp");
}

// WM_CREATE: also opens the kit's own registry key HKCU\...\Creatures 1\Health Kit (window position,
// "On Top", last tab). Failing to open it fails the window creation.
// 0x00410020
int CHealthSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropSheet::OnCreate(lpCreateStruct) == -1)
        return -1;
    return m_registry.OpenUser("Gameware Development", "Creatures 1\\Health Kit", "1.0") ? 0 : -1;
}

// After the base set-up, clears the pause flags and starts a 1 ms one-shot timer whose handler
// (OnTimer) adds the real pages. The timer id is m_unlinked, which is 1 at this point.
// 0x00410060
BOOL CHealthSheet::OnInitDialog()
{
    CPropSheet::OnInitDialog();
    m_iconPaused = FALSE;
    m_pagePaused = FALSE;
    m_unknown220 = SetTimer(m_unlinked++, 1, NULL);
    return FALSE;
}

// The window is closing: stop the polling timers of the three pages that have them.
// 0x004100a0
void CHealthSheet::OnShutdown()
{
    m_fitnessPage.StopTimer();
    m_statePage.StopTimer();
    m_scannerPage.StopTimer();
}

// WM_TIMER: the one-shot start timer kills itself and adds the pages; other timers go to the base.
// 0x004100d0
void CHealthSheet::OnTimer(UINT nIDEvent)
{
    if (m_unknown220 == nIDEvent) {
        ::KillTimer(m_hWnd, nIDEvent);
        AddPages();
        return;
    }
    CPropSheet::OnTimer(nIDEvent);
    return;
}

// Shows "Health Kit... " (string 0x65) as the title, connects to the game and asks for the selected creature
// (OpenLink), then adds the four pages in order. The chain stops at the first page whose Setup
// fails (none of them can fail in practice: each Setup only stores its arguments).
// 0x00410100
void CHealthSheet::AddPages()
{
    CString text;
    text.LoadString(0x65);
    SetWindowText(text);
    if (OpenLink()) {
        text.LoadString(0x6e);
        if (m_fitnessPage.Setup(this, text, m_font)) {
            AddPage(&m_fitnessPage);
            text.LoadString(0x71);
            if (m_statePage.Setup(this, text, m_font)) {
                AddPage(&m_statePage);
                text.LoadString(0x70);
                if (m_scannerPage.Setup(this, text, m_font)) {
                    AddPage(&m_scannerPage);
                    text.LoadString(0x6f);
                    if (m_addObjectPage.Setup(this, text, "Health", "Black.bmp", m_font)) {
                        AddPage(&m_addObjectPage);
                        ShowTitle();
                    }
                }
            }
        }
    }
}

// Title while paused: "Health Kit - " + " Paused - " + the creature's name (strings 0x66 / 0x67).
// 0x00410260
void CHealthSheet::ShowPausedTitle()
{
    CString text;
    CString suffix;
    text.LoadString(0x66);
    suffix.LoadString(0x67);
    CString title = text + suffix + m_name;
    SetWindowText(title);
    title.Empty();
}

// Normal title: "Health Kit - " + the creature's name.
// 0x00410350
void CHealthSheet::ShowTitle()
{
    CString text;
    text.LoadString(0x66);
    CString title = text + m_name;
    SetWindowText(title);
    title.Empty();
}

// TRUE while the game is paused (used by the pages when they start).
// 0x004103f0
BOOL CHealthSheet::IsSheetPaused()
{
    return IsPaused();
}

// Game resumed: restart the music.
// 0x00410400
void CHealthSheet::OnResume()
{
    ((CHealthKitApp*)AfxGetApp())->PlayMusic();
}

// Game paused: stop the music.
// 0x00410410
void CHealthSheet::OnPause()
{
    ((CHealthKitApp*)AfxGetApp())->StopMusic();
}

// New creature selected: nothing to do here (the pages simply read the new creature next time).
// 0x00410420
void CHealthSheet::OnNewSubject()
{
}

// Flips the pause state of the sheet and of each page; paused pages skip their timer work.
// 0x00410430
void CHealthSheet::OnPauseChange()
{
    m_pagePaused = !m_pagePaused;
    m_fitnessPage.TogglePause();
    m_statePage.TogglePause();
    m_scannerPage.TogglePause();
    m_addObjectPage.TogglePause();
}

// WM_SIZE: minimising pauses the pages (and shows the paused title); restoring resumes them. Nothing
// happens while the game itself is paused.
// 0x00410480
void CHealthSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (IsPaused())
        return;
    if (nType == SIZE_MINIMIZED && !m_iconPaused) {
        EnableAutoPause(TRUE);
        OnPauseChange();
        ShowPausedTitle();
        m_iconPaused = TRUE;
    }
    // REVIEW-QUIRK R-HLT-18: m_iconPaused is cleared only here. If the game is paused while the window is
    // minimised, the restore returns early above (IsPaused), and the later game resume (event 9) unpauses
    // the pages by itself, so m_iconPaused stays TRUE. From then on minimising no longer pauses the pages
    // (the !m_iconPaused test above fails), and they keep polling the game while minimised.
    if (m_pagePaused == TRUE && nType != SIZE_MINIMIZED && !IsIconic()) {
        EnableAutoPause(FALSE);
        OnPauseChange();
        ShowTitle();
        m_iconPaused = FALSE;
    }
}
