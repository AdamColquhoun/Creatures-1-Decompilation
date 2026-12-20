// ---- Overview (plain English) ----
// The Science Kit main window. Its constructor builds the five pages; when the
// window first appears a 1 ms one-shot timer fires, and only then is the OLE
// link to the game opened and the pages added one by one (each page's Setup
// does its own first talk with the game). The rest forwards events to pages:
// new creature -> reload, close -> stop timers, pause -> freeze/unfreeze.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") main window CScienceSheet (reconstruction; queue groups 12-14 = queues 13 / 14,
// CScienceSheet A / B, prep 2026-12-13). Class declaration: src/sciencesheet.h. Ported from applets/healthkit's healthsheet.cpp
// (CHealthSheet; the bodies of its FINAL refs/healthsheet/ref.cpp, read-only; there from Breeder's Kit's CSexSheet / Owner's Kit's
// COwnerSheet) and checked against ScienceKit.exe's own bytes (archive/match/verify_ported_g12_14.py ->
// archive/logs/verify-ported-g12-14.log): identical (masked) to Health Kit: GetRuntimeClass / GetMessageMap (HK 0x0040fd10 /
// HealthKit.exe 0x0040fd30), InitSheet / CreateScienceSheet / OnCreate (HK 0x00410000..HealthKit.exe 0x0041005f; "Science.bmp", "Creatures 1\Science Kit"),
// OnTimer (HK HealthKit.exe 0x004100d0), IsSheetPaused / OnResume / OnPause (HK HealthKit.exe 0x004103f0 / HealthKit.exe 0x00410400 / HealthKit.exe 0x00410410); identical (masked) to Breeder's
// Kit's ~CSexSheet Creatures.exe 0x0040ad70 (five member pages): the destructor; the same shape as Health Kit's with other immediates: OnInitDialog
// (m_iconPaused / m_pagePaused +0xa0a4 / +0xa0a0 for +0x42e4 / +0x42e0), ShowPausedTitle / ShowTitle (strings 0x6d / 0x6c for 0x66 /
// 0x67), OnPauseChange (+0xa0a0; the pages monitor / decision / inject / scanner at Health Kit's four call places), OnSize (+0xa0a0 /
// +0xa0a4); ADAPTED (read end to end, asserted hunks in the log): the constructor (five pages), AddPages (five pages: strings 0x6b /
// 0x191 / 0x18e / 0x192 / 0x18f / 0x190; the chromosone page's Setup has no font argument; no "Health" / "Black.bmp"), OnShutdown (five
// StopTimer calls, Health Kit three); NEW: OnNewSubject (three pages' Reload; Health Kit's is empty).
// IMPLEMENT_DYNAMIC(CScienceSheet, CPropSheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00408180 _GetBaseClass and 0x004081c0 _GetBaseMessageMap (the static functions below; the
// message map 0x004129c8's pfnGetBaseMap is 0x004081c0, it returns &CPropSheet::messageMap 0x00413190), 0x00408190 / 0x004081a0 the
// AFX_CLASSINIT initializer (static object 0x00416838), 0x00408200 the scalar deleting destructor, the EH funclets 0x004082d4 /
// 0x004082e2 / 0x004082f0 / 0x004082fe / 0x0040830c / 0x00408324 (constructor: ~CInjectPage, ~CChromosonePage, ~CDecisionPage,
// ~CScannerPage, ~CMonitorPage, ~CPropSheet), 0x004083a5 / 0x004083b3 / 0x004083c1 / 0x004083cf / 0x004083dd / 0x004083f5 (destructor:
// the same), 0x00408651 (AddPages' CString), 0x0040871d / 0x00408725 / 0x0040872d / 0x0040873f (ShowPausedTitle's four CStrings),
// 0x004087d5 / 0x004087e7 (ShowTitle's two CStrings). OnEventData 0x004081e0 / OnSpare 0x004081f0 (CPropSheet's, locked queue 9) sit in
// this file's span. The base handlers are MFC 4.0 inlines: CWnd::OnSize = Default(); CWnd::SetTimer / KillTimer / IsIconic = the USER32
// calls on m_hWnd; AfxGetApp() = AfxGetModuleState()->m_pCurrentWinApp.
// ORIGINAL QUIRKs (reproduced, tested as such): OnInitDialog ignores CPropSheet::OnInitDialog's result, returns FALSE and uses m_unlinked
// as its timer id (post-incremented); the constructor leaves m_pagePaused / m_iconPaused uninitialised (OnInitDialog clears them);
// OnPauseChange toggles four pages, not the chromosone page (it has no TogglePause); OnNewSubject reloads three pages (not the decision
// / inject pages) and ignores their results; AddPages stops at the first page whose Setup fails (the pages before it stay added,
// ShowTitle is not called), and adds the chromosone page second although it is the fourth member. No uninitialised reads in these bodies
// as the program uses them (only an OnSize / OnPauseChange before OnInitDialog would read m_pagePaused / m_iconPaused unset).
#include <windows.h>
#include "sciencesheet.h"
#include "sciencekitapp.h"

// RE_CLASS(CScienceSheet)
// RE_HOOK(GetRuntimeClass, 0x004081b0)
// RE_HOOK(GetMessageMap, 0x004081d0)
// RE_HOOK(CScienceSheet, 0x00408220)
// RE_HOOK(~CScienceSheet, 0x00408330)
// RE_HOOK(InitSheet, 0x00408400)
// RE_HOOK(CreateScienceSheet, 0x00408410)
// RE_HOOK(OnCreate, 0x00408420)
// RE_HOOK(OnInitDialog, 0x00408460)
// RE_HOOK(OnTimer, 0x004084a0)
// RE_HOOK(AddPages, 0x004084d0)
// RE_HOOK(ShowPausedTitle, 0x00408660)
// RE_HOOK(ShowTitle, 0x00408750)
// RE_HOOK(OnNewSubject, 0x004087f0)
// RE_HOOK(OnShutdown, 0x00408820)
// RE_HOOK(IsSheetPaused, 0x00408860)
// RE_HOOK(OnResume, 0x00408870)
// RE_HOOK(OnPause, 0x00408880)
// RE_HOOK(OnPauseChange, 0x00408890)
// RE_HOOK(OnSize, 0x004088e0)

// MFC run-time type plumbing: the base class is CPropSheet.
static CRuntimeClass* __stdcall CScienceSheet_GetBaseClass()  // 0x00408180
{
    return RUNTIME_CLASS(CPropSheet);  // 0x00416598
}

const CRuntimeClass CScienceSheet::classCScienceSheet = {
    "CScienceSheet", sizeof(CScienceSheet), 0xFFFF, NULL, &CScienceSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CScienceSheet(RUNTIME_CLASS(CScienceSheet));  // 0x00416838

// Messages not handled here go on to CPropSheet's table.
static const AFX_MSGMAP* __stdcall CScienceSheet_GetBaseMessageMap()  // 0x004081c0
{
    return &CPropSheet::messageMap;  // 0x00413190
}

// Window messages handled here: create, timer, size.
// 0x004129d0: ON_WM_CREATE, ON_WM_TIMER, ON_WM_SIZE
static const AFX_MSGMAP_ENTRY CScienceSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CScienceSheet::OnCreate},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CScienceSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CScienceSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CScienceSheet::messageMap = {&CScienceSheet_GetBaseMessageMap, CScienceSheet_messageEntries};

// Returns the run-time class record (MFC boilerplate).
// 0x004081b0
CRuntimeClass* CScienceSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CScienceSheet::classCScienceSheet;
}

// Returns the message table (MFC boilerplate).
// 0x004081d0
const AFX_MSGMAP* CScienceSheet::GetMessageMap() const
{
    return &CScienceSheet::messageMap;
}

// Constructor: builds the base sheet and (implicitly) the five page objects,
// then runs the common Init again (see InitSheet).
// 0x00408220
CScienceSheet::CScienceSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage)
    : CPropSheet(caption, font, pParentWnd, iSelectPage)
{
    InitSheet(font);
}

// Destructor: empty; the pages are destroyed automatically afterwards.
// 0x00408330
CScienceSheet::~CScienceSheet()
{
}

// Runs CPropSheet::Init a second time (the base constructor already ran it);
// harmless, it only sets the directory and state fields again.
// 0x00408400
void CScienceSheet::InitSheet(CFont* font)
{
    CPropSheet::Init(font);
}

// Creates the window with "Science.bmp" as the cover page picture.
// 0x00408410
BOOL CScienceSheet::CreateScienceSheet()
{
    return CPropSheet::CreateSheet("Science.bmp");
}

// WM_CREATE: after the base handling, opens the kit's own registry key
// HKEY_CURRENT_USER\...\Creatures 1\Science Kit\1.0 (window position etc.).
// Failing to open it aborts the window creation (-1).
// 0x00408420
int CScienceSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropSheet::OnCreate(lpCreateStruct) == -1)
        return -1;
    BOOL r = m_registry.OpenUser("Gameware Development", "Creatures 1\\Science Kit", "1.0");
    return (r == 0) ? -1 : 0;
}

// Dialog ready: clears the pause flags and starts a one-shot 1 ms timer that
// adds the pages (see OnTimer), so the window can paint first.
// 0x00408460
BOOL CScienceSheet::OnInitDialog()
{
    CPropSheet::OnInitDialog();
    // Uses the CPropSheet field m_unlinked (1 at this point) as the timer id; an
    // odd choice already flagged as an ORIGINAL QUIRK in the header.
    UINT timerId = m_unlinked;
    m_iconPaused = FALSE;
    m_pagePaused = FALSE;
    m_unlinked = timerId + 1;
    m_unknown220 = ::SetTimer(m_hWnd, timerId, 1, NULL);
    return FALSE;
}

// WM_TIMER: the start timer fires once, is killed and the pages are added.
// Other timers (the sound timer) go to CPropSheet.
// 0x004084a0
void CScienceSheet::OnTimer(UINT nIDEvent)
{
    // m_unknown220 is the UINT start-timer id at +0x220 declared in CPropSheet (src/propsheet.h); that header is locked, so the name stays.
    if (m_unknown220 == nIDEvent) {
        ::KillTimer(m_hWnd, nIDEvent);
        AddPages();
        return;
    }
    CPropSheet::OnTimer(nIDEvent);
    return;
}

// Connects to the game and adds the pages. The title first shows string 0x6b
// (a "connecting" message). Each page's Setup talks to the game; if one fails,
// the remaining pages are not added. On success the title shows the norn's name.
// 0x004084d0
void CScienceSheet::AddPages()
{
    CString text;
    text.LoadString(0x6b);
    SetWindowText(text);
    if (OpenLink()) {
        text.LoadString(0x191);
        if (m_monitorPage.Setup(this, text, m_font)) {
            AddPage(&m_monitorPage);
            text.LoadString(0x18e);
            if (m_chromosonePage.Setup(this, text)) {
                AddPage(&m_chromosonePage);
                text.LoadString(0x192);
                if (m_scannerPage.Setup(this, text, m_font)) {
                    AddPage(&m_scannerPage);
                    text.LoadString(0x18f);
                    if (m_decisionPage.Setup(this, text, m_font)) {
                        AddPage(&m_decisionPage);
                        text.LoadString(0x190);
                        if (m_injectPage.Setup(this, text, m_font)) {
                            AddPage(&m_injectPage);
                            ShowTitle();
                        }
                    }
                }
            }
        }
    }
}

// Title while paused: kit name (0x6d) + "paused" text (0x6c) + creature name.
// 0x00408660
void CScienceSheet::ShowPausedTitle()
{
    CString text;
    CString suffix;
    text.LoadString(0x6d);
    suffix.LoadString(0x6c);
    CString title = (text + suffix) + m_name;
    SetWindowText(title);
    title.Empty();
}

// Normal title: kit name (string 0x6d) followed by the creature's name.
// 0x00408750
void CScienceSheet::ShowTitle()
{
    CString text;
    text.LoadString(0x6d);
    CString title = text + m_name;
    SetWindowText(title);
    title.Empty();
}

// A different creature was selected in the game: the Biochemistry, Genetics and
// Brain scanner pages reload their data for it.
// 0x004087f0
void CScienceSheet::OnNewSubject()
{
    m_monitorPage.Reload();
    m_chromosonePage.Reload();
    m_scannerPage.Reload();
}

// Window closing: every page stops its refresh timer.
// 0x00408820
void CScienceSheet::OnShutdown()
{
    m_chromosonePage.StopTimer();
    m_monitorPage.StopTimer();
    m_decisionPage.StopTimer();
    m_injectPage.StopTimer();
    m_scannerPage.StopTimer();
}

// TRUE while the game has paused the kit.
// 0x00408860
BOOL CScienceSheet::IsSheetPaused()
{
    return IsPaused();
}

// The game resumed the kit: start the theme music again.
// 0x00408870
void CScienceSheet::OnResume()
{
    ((CScienceKitApp*)AfxGetApp())->PlayMusic();
}

// The game paused the kit: stop the music.
// 0x00408880
void CScienceSheet::OnPause()
{
    ((CScienceKitApp*)AfxGetApp())->StopMusic();
}

// Pause state changed: flip the flag and freeze / unfreeze four pages (the
// Genetics page shows static data and has no pause).
// 0x00408890
void CScienceSheet::OnPauseChange()
{
    m_pagePaused = !m_pagePaused;
    m_monitorPage.TogglePause();
    m_decisionPage.TogglePause();
    m_injectPage.TogglePause();
    m_scannerPage.TogglePause();
}

// WM_SIZE: minimising the window pauses the pages and shows the paused title;
// restoring it un-pauses them, and EnableAutoPause(FALSE) makes the activation
// that comes with restoring not pause them again. Does nothing while the game
// itself has paused the kit.
// REVIEW-QUIRK R-SCI-04: the restore branch tests m_pagePaused, not
// m_iconPaused, so it also fires when the pages were paused for another reason
// (the keyboard-activation pause in CPropSheet::WindowProc). Then the pages are
// resumed but m_activatePaused stays set, and the next mouse move toggles them
// back to paused under a normal title. Only reachable with a non-minimise
// WM_SIZE during that pause, which is rare for this fixed-size window.
// 0x004088e0
void CScienceSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (IsPaused()) {
        return;
    }
    if (nType == SIZE_MINIMIZED && !m_iconPaused) {
        EnableAutoPause(TRUE);
        OnPauseChange();
        ShowPausedTitle();
        m_iconPaused = TRUE;
    }
    if (m_pagePaused == TRUE && nType != SIZE_MINIMIZED) {
        if (!IsIconic()) {
            EnableAutoPause(FALSE);
            OnPauseChange();
            ShowTitle();
            m_iconPaused = FALSE;
        }
    }
}
