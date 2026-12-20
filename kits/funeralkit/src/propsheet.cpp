// ---- Overview (plain English) ----
// The kit main-window base class. How the kit talks to the game:
//  - Outgoing: the game exposes the automation object "SFC.OLE" (CSfcOLE in the game's sfcole.cpp). The kit
//    asks it for a "macro holder" (CreateMacro, mode 0 = run in the world, 1 = run at once and write a text
//    reply), loads CAOS script text into it (LoadMacro) and runs it (RequestMacro with a reply buffer, or
//    ExecuteMacro without). Script and reply both travel in m_buffer, a 4 KB block allocated as a BSTR; the
//    game reads it as plain 8-bit text and writes the reply into the same memory.
//  - Incoming: the game creates this kit's own automation object (CToolOLE, "Funeral.OLE") and calls its
//    Communicate method with a 4-byte event code (class, code, two data bytes; see GetAppletEvent in the
//    game's applet.cpp) and one argument. OnCommunicate splits them into the virtual OnEvent1 / OnEvent2.
// The CAOS sent from this file: "inst,app: quit %d,endm" (close), "dde: putv ownr" and "dde: getb cnam" (who is
// selected; not used by the Funeral Kit, which calls SkipSubjectQuery).
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") main window base CPropSheet (reconstruction; ticks 9-12 scaffold: every
// hooked member starts as the placeholder body, the reference bodies are in refs/propsheet/ref.cpp). Class declaration:
// src/propsheet.h. Ported from applets/injector's propsheet.cpp (re-keyed by archive/match/rekey_g9_12.py; there from
// applets/scorekit's). IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet) and its message map written out (MFC 4.0, _AFXDLL).
// OnEventData 0x00403ce0 / OnSpare 0x00403d20 (header-inline empty virtuals in the original source) are emitted in this file here.
// Compiler-generated or inline MFC code, not reconstructed as source: 0x00403c40 _GetBaseClass and 0x00403c80 _GetBaseMessageMap
// (the static functions below), 0x00403c50 / 0x00403c60 the AFX_CLASSINIT initializer (static object 0x004116b4), 0x00403d30 scalar
// deleting destructor, 0x00403d50 SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch, through the jump
// 0x00404df0), the COleException destructor of Connect's local exception 0x00404da0 (scalar deleting 0x00404d30) and the EH funclets
// 0x00403d91, 0x00403e55 .. 0x00403eb3 (constructor), 0x00403f35 .. 0x00403f85 (destructor), 0x00404068 (Init's temporary CString),
// 0x004044f8 (OpenLink's CWaitCursor), 0x004046a1 / 0x004046ba (GetMainDirectory), 0x00404779 / 0x0040478b (Connect), 0x00404d8f,
// 0x00404de7.
// Outside this file's span: the inline ~CWaitCursor 0x004036e0, the vtable's inline CWnd copies +0x88 / +0x8c / +0x90 0x00403650 /
// 0x00403660 / 0x00403670 (DoDataExchange, BeginModalState / EndModalState; all in the CPhotoPage file) and the inline ~CException
// 0x004016a0 (scalar deleting 0x004016f0; the CDIB file) that Connect's funclet / ~COleException call.
#include <windows.h>
#include <string.h>
#include "propsheet.h"
#include "soundmanager.h"

// RE_CLASS(CPropSheet)
// RE_HOOK(GetRuntimeClass, 0x00403c70)
// RE_HOOK(GetMessageMap, 0x00403c90)
// RE_HOOK(ShowTitle, 0x00403ca0)
// RE_HOOK(ShowPausedTitle, 0x00403cb0)
// RE_HOOK(OnNewSubject, 0x00403cc0)
// RE_HOOK(OnShutdown, 0x00403cd0)
// RE_HOOK(OnEventData, 0x00403ce0)
// RE_HOOK(OnPauseChange, 0x00403cf0)
// RE_HOOK(OnResume, 0x00403d00)
// RE_HOOK(OnPause, 0x00403d10)
// RE_HOOK(OnSpare, 0x00403d20)
// RE_HOOK(CPropSheet, 0x00403da0)
// RE_HOOK(~CPropSheet, 0x00403ec0)
// RE_HOOK(Init, 0x00403f90)
// RE_HOOK(CreateSheet, 0x00404070)
// RE_HOOK(OnCreate, 0x004040d0)
// RE_HOOK(OnDestroy, 0x00404120)
// RE_HOOK(OnClose, 0x00404220)
// RE_HOOK(OnInitDialog, 0x004042a0)
// RE_HOOK(SkipSubjectQuery, 0x004043f0)
// RE_HOOK(OnPaint, 0x00404400)
// RE_HOOK(OnTimer, 0x00404410)
// RE_HOOK(OpenLink, 0x00404440)
// RE_HOOK(QuerySubject, 0x00404500)
// RE_HOOK(QueryName, 0x00404590)
// RE_HOOK(GetMainDirectory, 0x004045e0)
// RE_HOOK(Connect, 0x004046d0)
// RE_HOOK(InitMacro, 0x004047a0)
// RE_HOOK(FreeMacro, 0x00404820)
// RE_HOOK(IsPaused, 0x00404870)
// RE_HOOK(EnableAutoPause, 0x00404880)
// RE_HOOK(LoadScript, 0x004048a0)
// RE_HOOK(SendMacro, 0x00404930)
// RE_HOOK(RequestReply, 0x004049f0)
// RE_HOOK(OnCommunicate, 0x00404a50)
// RE_HOOK(OnEvent1, 0x00404ab0)
// RE_HOOK(OnEvent2, 0x00404b00)
// RE_HOOK(WindowProc, 0x00404c20)
// RE_HOOK(OnShowWindow, 0x00404d20)

// MFC run-time type information: CPropSheet derives from CPropertySheet.
static CRuntimeClass* __stdcall CPropSheet_GetBaseClass()  // 0x00403c40
{
    return RUNTIME_CLASS(CPropertySheet);
}

const CRuntimeClass CPropSheet::classCPropSheet = {
    "CPropSheet", sizeof(CPropSheet), 0xFFFF, NULL, &CPropSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPropSheet(RUNTIME_CLASS(CPropSheet));

// The window messages handled here: create, destroy, paint, timer, close, show.
static const AFX_MSGMAP* __stdcall CPropSheet_GetBaseMessageMap()  // 0x00403c80
{
    return &CPropertySheet::messageMap;
}

// 0x0040e5b0: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_CLOSE, ON_WM_SHOWWINDOW
static const AFX_MSGMAP_ENTRY CPropSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPropSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPropSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnClose},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CPropSheet::OnShowWindow},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPropSheet::messageMap = {&CPropSheet_GetBaseMessageMap, CPropSheet_messageEntries};

// Returns the run-time class record ("CPropSheet").
// 0x00403c70
CRuntimeClass* CPropSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPropSheet::classCPropSheet;
}

// Returns this class's message map.
// 0x00403c90
const AFX_MSGMAP* CPropSheet::GetMessageMap() const
{
    return &CPropSheet::messageMap;
}

// Hook for derived sheets: refresh the caption (e.g. with the creature's name). Empty here.
// 0x00403ca0
void CPropSheet::ShowTitle()
{
}

// Hook: show a "paused" caption. Empty here.
// 0x00403cb0
void CPropSheet::ShowPausedTitle()
{
}

// Hook: the game selected a different creature. Empty here.
// 0x00403cc0
void CPropSheet::OnNewSubject()
{
}

// Hook: the window is about to close. Empty here.
// 0x00403cd0
void CPropSheet::OnShutdown()
{
}

// Hook: the game sent a data event (class 1, code 4) with an argument. Empty here; the Funeral Kit uses it for
// "a creature died".
// 0x00403ce0
void CPropSheet::OnEventData(VARIANT* argument)
{
}

// Hook: the paused state changed. Empty here.
// 0x00403cf0
void CPropSheet::OnPauseChange()
{
}

// Hook: resume (e.g. restart music). Empty here.
// 0x00403d00
void CPropSheet::OnResume()
{
}

// Hook: pause (e.g. stop music). Empty here.
// 0x00403d10
void CPropSheet::OnPause()
{
}

// Spare hook, never called. Empty.
// 0x00403d20
void CPropSheet::OnSpare()
{
}

// Constructor: builds the MFC property sheet and runs Init.
// 0x00403da0
CPropSheet::CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Destructor: nothing to do by hand.
// 0x00403ec0
CPropSheet::~CPropSheet()
{
}

// Basic set-up: makes the game's main directory the working directory (so relative file names such as
// "Funeral.bmp" or "Sounds\kitf.wav" are found there), gives the sheet the application icon and sets defaults.
// 0x00403f90
void CPropSheet::Init(CFont* font)
{
    // GetMainDirectory() temporary: operator LPCSTR reads its m_pchData; it is destroyed
    // at the end of the condition, before the message box branch
    if (!SetCurrentDirectory(GetMainDirectory()))
        AfxMessageBox("Unable to locate Creatures directory.\nUsing current directory instead\n", MB_OK, 0);
    m_psh.dwFlags |= PSH_USEHICON;                  // +0x44 |= 2
    m_psh.hIcon = AfxGetApp()->LoadIcon(128);       // +0x50: AfxGetModuleState, AfxFindResourceHandle(0x80, RT_GROUP_ICON), LoadIconA
    m_onTop = FALSE;                                // +0x1fc (dword)
    m_buffer = NULL;                                // +0x22c (dword)
    m_quitCode = 0;                                 // +0x200 (BYTE)
    m_unlinked = 1;                                 // +0x218 (dword)
    m_font = font;                                  // +0x214
    m_name.Empty();                                 // +0x20c
}

// Adds the cover page (showing the given picture file) and creates the sheet window as a modeless popup with a
// caption, system menu and minimise box.
// 0x00404070
BOOL CPropSheet::CreateSheet(LPCSTR text)
{
    if (!m_coverPage.Setup(this, NULL, text, m_font))
        return FALSE;
    AddPage(&m_coverPage);
    // Cleared before Create: Create runs OnInitDialog, where the Funeral Kit sets it again (SkipSubjectQuery).
    m_skipSubject = FALSE;
    return Create(NULL, WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, WS_EX_DLGMODALFRAME);
}

// WM_CREATE: gives the sheet the kit's font.
// 0x004040d0
int CPropSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1)
        return -1;
    WPARAM wParam = m_font ? (WPARAM)m_font->m_hObject : 0;
    ::SendMessageA(m_hWnd, WM_SETFONT, wParam, 0);
    m_closing = FALSE;
    return 0;
}

// WM_DESTROY: drops the OLE link, saves the window position (kept on screen), "On Top" and the active tab in the
// registry, frees the shared text buffer and stops the sound timer.
// 0x00404120
void CPropSheet::OnDestroy()
{
    OnShutdown();
    m_sfc.ReleaseDispatch();

    CRect rect;
    GetWindowRect(&rect);

    int maxX = GetSystemMetrics(SM_CXFULLSCREEN) - rect.Width();
    int maxY = GetSystemMetrics(SM_CYFULLSCREEN) - rect.Height();

    POINT pos;
    if (rect.left < 0)
        pos.x = 0;
    else {
        pos.x = rect.left;
        if (maxX < rect.left)
            pos.x = maxX;
    }
    if (rect.top < 0)
        pos.y = 0;
    else {
        pos.y = rect.top;
        if (maxY < rect.top)
            pos.y = maxY;
    }

    m_registry.SetPoint(FALSE, "Location", &pos);
    m_registry.SetInt(FALSE, "On Top", m_onTop);
    m_registry.SetInt(FALSE, "Page", GetActiveIndex());

    m_name.Empty();
    SysFreeString((BSTR)m_buffer);

    // See R-FUN-09 in OnInitDialog: this is the sound timer's id + 1, so the wrong timer id is killed
    // (harmless: Windows removes a window's timers when the window is destroyed).
    if (m_timerId != 0)
        KillTimer(m_timerId);

    CPropertySheet::OnDestroy();
}

// WM_CLOSE: if linked to the game, asks the game to close this kit; otherwise closes the help system and posts
// "exit" to itself.
// 0x00404220
void CPropSheet::OnClose()
{
    OnShutdown();
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        char macro[96];
        // CAOS: INST = run the rest of the script within one game tick; APP: QUIT n = the game closes its applet
        // slot n (CloseApplet: releases its connection to this kit, which then shuts down); ENDM = end of script.
        // m_quitCode is the slot number the game sent at connection time (event class 1, code 3).
        wsprintf(macro, "inst,app: quit %d,endm", m_quitCode);
        SendMacro(macro);
    } else {
        WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
    }
    CPropertySheet::OnClose();
}

// Dialog start-up: restores the saved position (default 256, 128; clamped to the screen), "On Top" and the last
// active tab, and starts the 90 ms timer that keeps the sound manager going.
// 0x004042a0
BOOL CPropSheet::OnInitDialog()
{
    CPropertySheet::OnInitDialog();
    m_activatePaused = FALSE;
    m_ignoreActivate = FALSE;
    m_paused = FALSE;
    m_autoPaused = FALSE;

    CRect rect;
    GetWindowRect(&rect);
    int maxX = GetSystemMetrics(SM_CXFULLSCREEN) - rect.Width();
    int maxY = GetSystemMetrics(SM_CYFULLSCREEN) - rect.Height();

    POINT pos;
    POINT def = { 256, 128 };
    m_registry.GetPoint(FALSE, "Location", &pos, &def);
    m_registry.GetInt(FALSE, "On Top", &m_onTop, m_onTop);

    int page = 0;
    m_registry.GetInt(FALSE, "Page", &page, 0);
    SetActivePage(page);

    const CWnd* after = m_onTop ? &wndTopMost : &wndNoTopMost;

    if (pos.x > maxX)
        pos.x = maxX;
    if (pos.y > maxY)
        pos.y = maxY;

    SetWindowPos(after, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);

    // REVIEW-BUG R-FUN-09: m_timerId is never initialised (the object comes from new, so it is whatever the heap
    // held, normally 0), and the post-increment means the timer is created with the OLD value while m_timerId
    // keeps value + 1. OnTimer compares nIDEvent with m_timerId, so the test never matches and
    // SoundManager::Update is never called from here (finished one-shot sounds are never freed; harmless for the
    // Funeral Kit, which only plays its looping music). With m_timerId starting at 0 the timer gets id 0 and
    // m_timerId becomes 1, which is also the id CFuneralSheet uses for its start timer.
    m_timer = SetTimer(m_timerId++, 90, NULL);
    return FALSE;
}

// Tells OpenLink not to ask the game for the selected creature (the Funeral Kit does not need one).
// 0x004043f0
void CPropSheet::SkipSubjectQuery()
{
    m_skipSubject = TRUE;
}

// WM_PAINT: default painting.
// 0x00404400
void CPropSheet::OnPaint()
{
    Default();
}

// WM_TIMER: on the sound timer, lets the sound manager do its housekeeping (queued sounds, fades).
// 0x00404410
void CPropSheet::OnTimer(UINT nIDEvent)
{
    if (m_timerId == nIDEvent)
        g_soundManager->Update();
    Default();
}

// Opens the OLE link to the game: connects to "SFC.OLE", allocates the 4 KB script / reply buffer and, unless
// told to skip it, asks the game which creature is selected and its name.
// 0x00404440
BOOL CPropSheet::OpenLink()
{
    CWaitCursor wait;

    m_unlinked = 0;
    if (!Connect("SFC.OLE"))
        return FALSE;

    m_macro = 0;
    // A 4096-byte BSTR used as a plain char buffer: the game reads the script from it and writes replies into it.
    m_buffer = (char*)SysAllocStringByteLen(NULL, 0x1000);
    if (m_buffer == NULL)
        return FALSE;

    if (!m_skipSubject) {
        QuerySubject();
        QueryName();
    }
    return TRUE;
}

// Asks the game whether a creature is selected, retrying while the user agrees.
// 0x00404500
BOOL CPropSheet::QuerySubject()
{
    char* reply = m_buffer;
    BOOL retry;

    do {
        m_macro = InitMacro(1, m_macro);
        if (m_macro == 0)
            return FALSE;

        // CAOS: DDE: PUTV value writes "<value>|" into the reply buffer. OWNR is the script's owner, i.e. the
        // creature selected in the game (kit scripts run on its behalf), as a raw number (a pointer), so the
        // reply is "0|" when no creature is selected.
        if (!LoadScript(m_macro, "dde: putv ownr"))
            return FALSE;

        if (!RequestReply(m_macro))
            return FALSE;

        // Empty reply or a reply starting with '0': no creature selected.
        if (reply[0] == '\0' || reply[0] == '0') {
            if (AfxMessageBox("There is no subject", MB_RETRYCANCEL | MB_ICONHAND, 0) == IDCANCEL)
                return FALSE;
            retry = TRUE;
        } else {
            retry = FALSE;
        }
    } while (retry);

    return TRUE;
}

// Asks the game for the selected creature's name.
// 0x00404590
void CPropSheet::QueryName()
{
    m_name.Empty();
    // CAOS: DDE: GETB CNAM replaces the reply buffer with the selected creature's name (register string 1),
    // NUL-terminated; m_reply points at that buffer.
    if (LoadScript(m_macro, "dde: getb cnam") && RequestReply(m_macro))
        m_name = (LPCSTR)m_reply;
}

// Returns the game's install directory, "Main Directory" under HKEY_LOCAL_MACHINE (default "C:\").
// 0x004045e0
CString CPropSheet::GetMainDirectory()
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return CString("");

    // Only 96 bytes (other readers use MAX_PATH): a longer directory makes the query fail and the default is
    // used (see R-FUN-19 in registryhandler.cpp).
    char path[96] = "";
    registry.GetString(TRUE, "Main Directory", path, sizeof(path), "C:\\");
    return CString(path);
}

// Starts or attaches to the game's OLE automation object (normally "SFC.OLE"). Shows an error if it fails.
// 0x004046d0
BOOL CPropSheet::Connect(LPCSTR progId)
{
    COleException e;
    if (!m_sfc.CreateDispatch(progId, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not communicate with application", MB_OK, 0);
        return FALSE;
    }
    return TRUE;
}

// Gets a new script runner ("macro holder") from the game, first freeing the old one if given. mode: 0 = run
// the script in the world, 1 = run it at once and return its text output. Returns the new handle, 0 on failure.
// 0x004047a0
LONG CPropSheet::InitMacro(short mode, LONG macro)
{
    VARIANT macroVar;
    VARIANT modeVar;

    // The game only accepts a VT_I2 mode, and writes the new handle into macroVar's 4-byte value.
    modeVar.iVal = mode;
    macroVar.vt = VT_I4;
    modeVar.vt = VT_I2;
    if (macro != 0) {
        macroVar.lVal = macro;
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar))
            return 0;
    }
    if (!m_sfc.CreateMacro(&modeVar, &macroVar))
        return 0;
    return macroVar.lVal;
}

// Frees a script runner in the game. TRUE if there was nothing to free or it worked.
// 0x00404820
BOOL CPropSheet::FreeMacro(LONG macro)
{
    VARIANT v;
    v.vt = VT_I4;
    if (macro != 0) {
        v.lVal = macro;
        if (!m_sfc.DestroyMacro(&v, &v))
            return FALSE;
    }
    return TRUE;
}

// TRUE while the game is paused (base-class flag; never set when a derived sheet replaces OnEvent2).
// 0x00404870
BOOL CPropSheet::IsPaused()
{
    return m_paused;
}

// enable = FALSE: the next window activation will not trigger the automatic pause.
// 0x00404880
void CPropSheet::EnableAutoPause(BOOL enable)
{
    m_ignoreActivate = !enable;
}

// Copies a CAOS script into the shared buffer and loads it into the given script runner in the game.
// 0x004048a0
BOOL CPropSheet::LoadScript(LONG macro, LPCSTR text)
{
    const char* scan = text;
    // The two loops below are an inlined strcpy(m_buffer, text): count the length including the NUL (the
    // classic "repne scasb" idiom), then copy 4 bytes at a time and the remainder byte by byte.
    unsigned int count = 0xffffffff;
    char c;
    do {
        if (count == 0)
            break;
        count = count - 1;
        c = *scan;
        scan = scan + 1;
    } while (c != '\0');
    count = ~count;

    const char* src = text;
    char* dst = m_buffer;
    for (unsigned int n = count >> 2; n != 0; n = n - 1) {
        *(DWORD*)dst = *(const DWORD*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (unsigned int n = count & 3; n != 0; n = n - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    VARIANT macroVar;
    VARIANT scriptVar;
    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    macroVar.lVal = macro;
    scriptVar.vt = VT_BSTR;

    if (!m_sfc.LoadMacro(&macroVar, &scriptVar))
        return FALSE;

    // The game leaves the pointer as it was, so this is m_buffer again.
    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs a one-off CAOS script in the game with no reply: makes a mode-0 runner, loads and runs the script
// (ExecuteMacro), then frees the runner, except while closing.
// 0x00404930
BOOL CPropSheet::SendMacro(LPCSTR script)
{
    LONG macro = InitMacro(0, 0);
    if (macro == 0)
        return FALSE;

    // m_buffer is 4 KB; the only caller sends a short fixed script.
    strcpy(m_buffer, script);

    VARIANT macroVar;
    VARIANT scriptVar;
    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    scriptVar.vt = VT_BSTR;
    macroVar.lVal = macro;

    if (!m_sfc.ExecuteMacro(&macroVar, &scriptVar)) {
        FreeMacro(macro);
        return FALSE;
    }

    // While closing, the runner is deliberately left to the game: the quit script closes this kit's
    // connection, so the kit does not touch it again (the game keeps the holder until its OLE object goes).
    if (!m_closing)
        FreeMacro(macro);

    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs the loaded script in a mode-1 runner; the game writes the text reply into m_buffer.
// 0x004049f0
BOOL CPropSheet::RequestReply(LONG macro)
{
    VARIANT macroVar;
    VARIANT request;

    macroVar.vt = VT_I4;
    request.vt = VT_BSTR;
    request.bstrVal = (BSTR)m_buffer;
    macroVar.lVal = macro;
    if (!m_sfc.RequestMacro(&macroVar, &request))
        return FALSE;
    m_reply = request.bstrVal;
    return TRUE;
}

// Entry point for the game's events (from CToolOLE::Communicate). The 4-byte event code is split into bytes:
// byte 0 = event class (1 = applet / data events, 2 = world events), bytes 1..3 = code and data, passed on.
// 0x00404a50
BOOL CPropSheet::OnCommunicate(VARIANT* event, VARIANT* argument)
{
    LONG code = event->lVal;
    BYTE* data = (BYTE*)&code;

    switch (data[0]) {
    case 1:
        return OnEvent1(data + 1, argument);
    case 2:
        return OnEvent2(data + 1, argument);
    }
    return TRUE;
}

// Class-1 events: code 3 = the game connected and tells the kit its slot number (kept for "app: quit");
// code 4 = a data event with an argument (Funeral Kit: a creature died; the argument is its moniker).
// 0x00404ab0
BOOL CPropSheet::OnEvent1(BYTE* data, VARIANT* argument)
{
    switch (data[0]) {
    case 3:
        m_quitCode = data[1];
        return TRUE;
    case 4:
        OnEventData(argument);
        return TRUE;
    }
    return TRUE;
}

// Class-2 (world) events: 6 = a different creature was selected, 7 = its name changed, 8 = the game asks the kit
// to close, 9 = the game was paused or resumed (toggles the kit's pause, its music and caption).
// 0x00404b00
BOOL CPropSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    switch (data[0]) {
    case 6:
        if (m_unlinked != 0)
            return FALSE;
        OnNewSubject();
        QuerySubject();
        // fall through
    case 7:
        QueryName();
        ShowTitle();
        return TRUE;
    case 8:
        ::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
        return TRUE;
    case 9:
        break;
    default:
        return TRUE;
    }

    if (m_autoPaused != 0)
        return TRUE;

    if (m_paused == 0) {
        if (!::IsIconic(m_hWnd)) {
            OnPauseChange();
            OnPause();
        }
        ShowPausedTitle();
        m_paused = TRUE;
        return TRUE;
    }

    if (!::IsIconic(m_hWnd)) {
        OnPauseChange();
        OnResume();
        ShowTitle();
    }
    m_paused = FALSE;
    return TRUE;
}

// Every window message passes here first. Implements the "auto pause": activating the window from the keyboard
// pauses the kit (OnPauseChange + paused caption); the next click, mouse move, context menu or system command
// un-pauses it.
// 0x00404c20
LRESULT CPropSheet::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (!::IsIconic(m_hWnd) && !m_paused) {
        if (message == WM_ACTIVATE && !m_activatePaused && wParam == WA_ACTIVE) {
            if (!m_ignoreActivate) {
                OnPauseChange();
                ShowPausedTitle();
                m_autoPaused = TRUE;
                m_activatePaused = TRUE;
            } else {
                m_ignoreActivate = FALSE;
            }
        }
        // REVIEW-QUIRK R-FUN-11: WM_CONTEXTMENU is tested twice in this condition (harmless duplicate).
        if ((message == WM_LBUTTONDOWN || message == WM_CONTEXTMENU || message == WM_SYSCOMMAND ||
             message == WM_MOUSEACTIVATE || message == WM_CONTEXTMENU ||
             (message == WM_ACTIVATE && wParam == WA_CLICKACTIVE) ||
             message == WM_MOUSEMOVE) && m_activatePaused) {
            OnPauseChange();
            ShowTitle();
            m_activatePaused = FALSE;
            m_autoPaused = FALSE;
        }
    }
    return CPropertySheet::WindowProc(message, wParam, lParam);
}

// WM_SHOWWINDOW: default handling only.
// 0x00404d20
void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CPropertySheet::OnShowWindow(bShow, nStatus);
}
