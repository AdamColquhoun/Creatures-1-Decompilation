// ---- Overview (plain English) ----
// The Breeder's Kit main window. Start-up runs in stages: the constructor builds the page objects,
// CreateSexSheet shows the window with just its cover picture, OnInitDialog starts a 1 ms one-shot timer,
// and on that timer AddPages connects to the game and adds the Fertility and Aphrodisiac (shop) tabs.
// After that it mostly reacts: the game's pause/resume events stop or restart the music and pause the
// pages; minimizing pauses too; and the fertility page regularly calls CheckSubjectChange, which asks the
// game for the selected creature's moniker ("dde: getb monk") to see whether the player picked another norn.
//
// Queues 13 / 14 batches (2026-12-06, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") main window CSexSheet (reconstruction; bodies
// written from BreedersKit.exe's bytes (ticks 13-14 prep = queues 13 / 14, CSexSheet A / B; archive/match/verify_sexsheet_g13.py ->
// archive/logs/verify-sexsheet-bytes-g13.log): GetRuntimeClass / GetMessageMap / OnCreate / OnTimer / OnResume / OnPause / OnNewSubject
// = Funeral Kit's CFuneralSheet (0x00407130 / 0x00407150 / 0x00407450 / 0x004075b0 / 0x004083c0 / 0x004083d0 / 0x00408300), InitSheet /
// CreateSexSheet = Injector's CInjectorSheet (0x00405480 / 0x00405490), OnShutdown / OnEventData = Score Kit's CScoreSheet (0x004031b0 /
// another exe: one of ScienceKit.exe / ScoreKit.exe 0x004031c0), the destructor = Funeral Kit's ~CPropSheet text (0x00403ec0) and OnSize = Injector's 0x004057d0, modulo relocated
// dwords, call targets and member offsets; the constructor, OnInitDialog, AddPages, OnPauseChange, ShowPausedTitle and ShowTitle
// adapted and OnEvent2 / ReadMoniker / CheckSubjectChange written from the disassembly; the reference bodies are refs/sexsheet/ref.cpp). Class
// declaration: src/sexsheet.h.
// IMPLEMENT_DYNAMIC(CSexSheet, CPropSheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code,
// not reconstructed as source: 0x0040abe0 _GetBaseClass and 0x0040ac20 _GetBaseMessageMap (the static functions below; the message map
// 0x0040fe38's pfnGetBaseMap is 0x0040ac20, it returns &CPropSheet::messageMap 0x0040f838), 0x0040abf0 / 0x0040ac00 the AFX_CLASSINIT
// initializer (static object 0x004128b8), 0x0040ac40 the scalar deleting destructor, the EH funclets 0x0040ad14 / 0x0040ad22 /
// 0x0040ad30 / 0x0040ad3e / 0x0040ad4c / 0x0040ad64 (constructor: ~CString m_lastMoniker / m_moniker, ~CAddObjectPage,
// ~CPregnancyPage, ~CFertilityPage, ~CPropSheet), 0x0040ade5 / 0x0040adf3 / 0x0040ae01 / 0x0040ae0f / 0x0040ae1d / 0x0040ae35
// (destructor: the same), 0x0040b01a (AddPages' CString), 0x0040b2cd / 0x0040b2d5 / 0x0040b2dd / 0x0040b2ef (ShowPausedTitle's four
// CStrings), 0x0040b385 / 0x0040b397 (ShowTitle's two CStrings). The base handlers are MFC 4.0 inlines: CWnd::OnSize = Default();
// CWnd::SetTimer / KillTimer / IsIconic = the USER32 calls on m_hWnd; AfxGetApp() = AfxGetModuleState()->m_pCurrentWinApp;
// CString's operator!= = _mbscmp.
// ORIGINAL QUIRKs (reproduced, tested as such): AddPages never adds m_pregnancyPage (constructed and destroyed only); OnInitDialog
// ignores CPropSheet::OnInitDialog's result, returns FALSE and uses m_unlinked as its timer id (post-incremented; Injector's); OnEvent2
// ignores the base's result and always answers TRUE, and swallows event 6 (new subject) once the fertility page is initialised (its
// timer polls CheckSubjectChange instead); ReadMoniker / CheckSubjectChange pass InitMacro's result (0 when it failed) on to LoadScript;
// CheckSubjectChange compares the old m_moniker when the "monk" script does not load, and shows the title and answers TRUE after a
// change even when the name query fails (m_name kept); OnEventData does not read its argument; the constructor leaves m_pagePaused /
// m_iconPaused / m_monikerMacro uninitialised (OnInitDialog clears them) and nothing reads or writes m_unknown35a4. No uninitialised
// reads in these bodies.
#include <windows.h>
#include "sexsheet.h"
#include "breederskitapp.h"

// RE_CLASS(CSexSheet)
// RE_HOOK(GetRuntimeClass, 0x0040ac10)
// RE_HOOK(GetMessageMap, 0x0040ac30)
// RE_HOOK(CSexSheet, 0x0040ac60)
// RE_HOOK(~CSexSheet, 0x0040ad70)
// RE_HOOK(InitSheet, 0x0040ae40)
// RE_HOOK(CreateSexSheet, 0x0040ae50)
// RE_HOOK(OnCreate, 0x0040ae60)
// RE_HOOK(OnInitDialog, 0x0040aea0)
// RE_HOOK(OnShutdown, 0x0040aef0)
// RE_HOOK(OnTimer, 0x0040af00)
// RE_HOOK(AddPages, 0x0040af30)
// RE_HOOK(OnPauseChange, 0x0040b030)
// RE_HOOK(OnEvent2, 0x0040b060)
// RE_HOOK(ReadMoniker, 0x0040b0b0)
// RE_HOOK(CheckSubjectChange, 0x0040b100)
// RE_HOOK(OnResume, 0x0040b1f0)
// RE_HOOK(OnPause, 0x0040b200)
// RE_HOOK(ShowPausedTitle, 0x0040b210)
// RE_HOOK(ShowTitle, 0x0040b300)
// RE_HOOK(OnEventData, 0x0040b3a0)
// RE_HOOK(OnNewSubject, 0x0040b3b0)
// RE_HOOK(OnSize, 0x0040b3c0)

// Runtime-type plumbing: the parent class is CPropSheet.
static CRuntimeClass* __stdcall CSexSheet_GetBaseClass()  // 0x0040abe0
{
    return RUNTIME_CLASS(CPropSheet);  // 0x00412358
}

const CRuntimeClass CSexSheet::classCSexSheet = {
    "CSexSheet", sizeof(CSexSheet), 0xFFFF, NULL, &CSexSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSexSheet(RUNTIME_CLASS(CSexSheet));  // 0x004128b8

static const AFX_MSGMAP* __stdcall CSexSheet_GetBaseMessageMap()  // 0x0040ac20
{
    return &CPropSheet::messageMap;  // 0x0040f838
}

// 0x0040fe40: ON_WM_CREATE, ON_WM_TIMER, ON_WM_SIZE
// The Windows messages this class handles itself: create, timer, resize.
static const AFX_MSGMAP_ENTRY CSexSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CSexSheet::OnCreate},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CSexSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CSexSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CSexSheet::messageMap = {&CSexSheet_GetBaseMessageMap, CSexSheet_messageEntries};

// MFC boilerplate: runtime type record.
// 0x0040ac10
CRuntimeClass* CSexSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSexSheet::classCSexSheet;
}

// MFC boilerplate: message routing table.
// 0x0040ac30
const AFX_MSGMAP* CSexSheet::GetMessageMap() const
{
    return &CSexSheet::messageMap;
}

// Constructor: builds the base sheet, then runs Init a second time (harmless: same values again).
// 0x0040ac60
CSexSheet::CSexSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropSheet(caption, font, pParentWnd, iSelectPage)
{
    InitSheet(font);
}

// Destructor: nothing by hand; the pages and strings destroy themselves.
// 0x0040ad70
CSexSheet::~CSexSheet()
{
}

// Re-runs the base set-up (change to the game folder, icon, reset fields).
// 0x0040ae40
void CSexSheet::InitSheet(CFont* font)
{
    CPropSheet::Init(font);
}

// Creates the window showing the cover bitmap "Sex.bmp" from the game folder.
// 0x0040ae50
BOOL CSexSheet::CreateSexSheet()
{
    return CPropSheet::CreateSheet("Sex.bmp");
}

// After the base set-up, opens this kit's own registry key
// "Gameware Development\Creatures 1\Breeder's Kit\1.0" (per user) for its saved settings.
// Returning -1 aborts window creation if the key cannot be opened.
// 0x0040ae60
int CSexSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropSheet::OnCreate(lpCreateStruct) == -1)
        return -1;
    return m_registry.OpenUser("Gameware Development", "Creatures 1\\Breeder's Kit", "1.0") ? 0 : -1;
}

// Dialog ready: reset pause flags and start a 1 ms timer. Its first tick (OnTimer) does the slow part of
// start-up (connecting to the game) after the window has been drawn, so the player sees it at once.
// 0x0040aea0
BOOL CSexSheet::OnInitDialog()
{
    CPropSheet::OnInitDialog();
    m_iconPaused = FALSE;
    m_pagePaused = FALSE;
    m_monikerMacro = 0;
    // m_unlinked is 1 at this point, so this is timer id 1 (the field is reused as a counter).
    m_unknown220 = SetTimer(m_unlinked++, 1, NULL);
    return FALSE;
}

// Shutdown hook: stop the fertility page's polling timer.
// 0x0040aef0
void CSexSheet::OnShutdown()
{
    m_fertilityPage.StopTimer();
}

// The one-shot start timer: kill it and add the real pages. Other timers go to the base class.
// 0x0040af00
void CSexSheet::OnTimer(UINT nIDEvent)
{
    if (m_unknown220 == nIDEvent) {
        ::KillTimer(m_hWnd, nIDEvent);
        AddPages();
        return;
    }
    CPropSheet::OnTimer(nIDEvent);
    return;
}

// Connect to the game, then add the Fertility tab (caption string 0x70) and the Aphrodisiac shop tab
// (string 0x6f; shop items under registry/folder name "Aphro", picture "Shop.bmp"), then show the title.
// The caption shows string 0x6b (a "connecting..." style message) meanwhile.
// 0x0040af30
void CSexSheet::AddPages()
{
    CString text;
    text.LoadString(0x6b);
    SetWindowText(text);
    if (OpenLink()) {
        text.LoadString(0x70);
        if (m_fertilityPage.Setup(this, text, m_font)) {
            AddPage(&m_fertilityPage);
            text.LoadString(0x6f);
            if (m_addObjectPage.Setup(this, text, "Aphro", "Shop.bmp", m_font)) {
                AddPage(&m_addObjectPage);
                ShowTitle();
            }
        }
    }
}

// Toggle the paused state of the window's pages (their animations and timers).
// 0x0040b030
void CSexSheet::OnPauseChange()
{
    m_pagePaused = !m_pagePaused;
    m_fertilityPage.TogglePause();
    m_addObjectPage.TogglePause();
}

// Game event group 2. "New creature selected" (6) is ignored once the fertility page is running,
// since that page notices the change itself through CheckSubjectChange; everything else goes to the base.
// 0x0040b060
BOOL CSexSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    if (data[0] != 6 || !m_fertilityPage.m_initialized)
        CPropSheet::OnEvent2(data, argument);
    return TRUE;
}

// Remembers the selected creature's moniker (its unique ID string): "dde: getb monk" makes the game
// write the moniker (as hex) into the reply.
// 0x0040b0b0
void CSexSheet::ReadMoniker()
{
    m_monikerMacro = InitMacro(1, m_monikerMacro);
    if (LoadScript(m_monikerMacro, "dde: getb monk") && RequestReply(m_monikerMacro))
        m_lastMoniker = (LPCSTR)m_reply;
}

// Asks the game for the selected creature's moniker again; if it differs from the remembered one,
// the player has picked another norn: re-read its name, update the caption and return TRUE.
// 0x0040b100
BOOL CSexSheet::CheckSubjectChange()
{
    if (!::IsWindow(m_hWnd)) {
        return FALSE;
    }
    m_monikerMacro = InitMacro(1, m_monikerMacro);
    if (LoadScript(m_monikerMacro, "dde: getb monk")) {
        if (!RequestReply(m_monikerMacro)) {
            return FALSE;
        }
        m_moniker.operator=((LPCSTR)m_reply);
    }
    // Compare the new moniker with the remembered one (multi-byte-safe string compare).
    if (_mbscmp((const unsigned char*)(LPCSTR)m_moniker, (const unsigned char*)(LPCSTR)m_lastMoniker) != 0) {
        if (LoadScript(m_monikerMacro, "dde: getb cnam")) {
            if (RequestReply(m_monikerMacro)) {
                m_name.operator=((LPCSTR)m_reply);
            }
        }
        m_lastMoniker.operator=(m_moniker);
        ShowTitle();
        return TRUE;
    }
    return FALSE;
}

// Game resumed: start the music again.
// 0x0040b1f0
void CSexSheet::OnResume()
{
    ((CBreedersKitApp*)AfxGetApp())->PlayMusic();
}

// Game paused: stop the music.
// 0x0040b200
void CSexSheet::OnPause()
{
    ((CBreedersKitApp*)AfxGetApp())->StopMusic();
}

// Caption while paused: string 0x6c (kit title) + string 0x6d (a "paused" marker) + creature name.
// 0x0040b210
void CSexSheet::ShowPausedTitle()
{
    CString text;
    CString suffix;
    text.LoadString(0x6c);
    suffix.LoadString(0x6d);
    CString title = text + suffix + m_name;
    SetWindowText(title);
    title.Empty();
}

// Normal caption: string 0x6c (kit title) + the creature's name.
// 0x0040b300
void CSexSheet::ShowTitle()
{
    CString text;
    text.LoadString(0x6c);
    CString title = text + m_name;
    SetWindowText(title);
    title.Empty();
}

// "Game data changed" event: redraw the fertility page from fresh data.
// 0x0040b3a0
void CSexSheet::OnEventData(VARIANT* argument)
{
    m_fertilityPage.Refresh();
}

// New-subject hook: nothing to do here.
// 0x0040b3b0
void CSexSheet::OnNewSubject()
{
}

// Minimizing the window pauses the pages and marks the caption; restoring it un-pauses them. Does
// nothing while the game itself is paused.
// 0x0040b3c0
void CSexSheet::OnSize(UINT nType, int cx, int cy)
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
    // REVIEW-QUIRK R-BRK-10: this un-pauses whenever the pages are paused and the window is not
    // minimized, not only when minimizing caused the pause (m_iconPaused is not tested). Any resize or
    // restore message while the window has auto-paused itself (WindowProc) also un-pauses the pages,
    // leaving WindowProc's m_activatePaused flag set while the pages run; the next mouse move then
    // toggles them (OnPauseChange) back to paused while the caption says they are running.
    if (m_pagePaused == TRUE && nType != SIZE_MINIMIZED) {
        if (!IsIconic()) {
            EnableAutoPause(FALSE);
            OnPauseChange();
            ShowTitle();
            m_iconPaused = FALSE;
        }
    }
}
