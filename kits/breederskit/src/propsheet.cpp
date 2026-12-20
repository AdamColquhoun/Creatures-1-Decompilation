// ---- Overview (plain English) ----
// The main-window base class of Breeder's Kit (and, in near-identical copies, of the other kits).
// What happens here, roughly in order of a session:
//   1. Init: change to the game's folder (read from the registry) and set the window icon.
//   2. CreateSheet / OnCreate / OnInitDialog: build the tabbed window, restore its saved position,
//      "on top" flag and open tab, start a 90 ms timer for the sound system.
//   3. OpenLink: connect to the game's "SFC.OLE" object, get a 4 KB text buffer, and ask the game
//      for the selected creature ("dde: putv ownr") and its name ("dde: getb cnam").
//   4. While running: the game sends events through CToolOLE -> OnCommunicate (pause toggles,
//      new creature selected, please close), and the window pauses itself while the player is
//      switching to it.
//   5. OnClose / OnDestroy: send "app: quit" to the game, save position and settings.
// CAOS helpers: InitMacro makes a game-side script holder, LoadScript gives it text, RequestReply
// runs it and collects the reply in m_buffer, SendMacro is a fire-and-forget run.
//
// Queues 10 / 11 batches (2026-12-05, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") main window base CPropSheet (reconstruction; queues 10 CPropSheet A / 11
// CPropSheet B, ticks 10-11; both halves in this one file). Class declaration: src/propsheet.h. Ported from applets/funeralkit's
// propsheet.cpp (re-keyed by archive/match/rekey_g10.py; there from Injector's / Score Kit's). All 38 members are identical to Funeral
// Kit's byte for byte modulo relocated dwords and call / jmp targets (archive/logs/verify-propsheet-bytes-g10.log: 87 rel32 operands
// resolving to the same imports / mapped functions, 0 bad; strings, EH tables, vtable, message map equal). Funeral Kit's
// SkipSubjectQuery (another exe: one of FuneralKit.exe / OwnersKit.exe 0x004043f0 there) is absent from BreedersKit.exe. IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet) and its message
// map written out (MFC 4.0, _AFXDLL). OnEventData 0x00405b90 / OnSpare 0x00405bd0 (header-inline empty virtuals in the original
// source) are emitted in this file here.
// Compiler-generated or inline MFC code, not reconstructed as source: 0x00405af0 _GetBaseClass and 0x00405b30 _GetBaseMessageMap
// (the static functions below), 0x00405b00 / 0x00405b10 the AFX_CLASSINIT initializer (static object 0x00412844), 0x00405be0 scalar
// deleting destructor, 0x00405c00 SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch, through the jump
// 0x00406ca0), the COleException destructor of Connect's local exception 0x00406c50 (scalar deleting 0x00406be0) and the EH funclets
// 0x00405c41, 0x00405d05 .. 0x00405d63 (constructor), 0x00405de5 .. 0x00405e35 (destructor), 0x00405f18 (Init's temporary CString),
// 0x00406398 (OpenLink's CWaitCursor), 0x00406541 / 0x0040655a (GetMainDirectory), 0x00406619 / 0x0040662b (Connect), 0x00406c3f,
// 0x00406c97.
// Also library, in this file's span: the inline ~CWaitCursor 0x00406bd0 (OpenLink's funclet; Funeral Kit's copy 0x004036e0 is in
// another file). Outside the span: the vtable's inline CWnd copies +0x88 / +0x8c / +0x90 0x00403a30 / 0x00403a40 / 0x00403a50
// (DoDataExchange, BeginModalState / EndModalState) and the inline ~CException 0x00403870 (scalar deleting 0x004038c0) that Connect's
// funclet / ~COleException call (all at the end of the CPregnancyPage file).
// ORIGINAL QUIRKs (tagged in refs/propsheet/ref.cpp; no ORIGINAL BUG): m_timerId +0x21c is never initialised by this class
// (OnInitDialog passes it to SetTimer and post-increments it, OnTimer compares it, OnDestroy kills it: an uninitialised read, modelled
// by the scenarios' tid, default 0x10); m_skipSubject +0x210 is never set in this program (OpenLink always queries the subject);
// OnInitDialog clamps the saved position only from above (OnDestroy clamps both ways); OnDestroy frees m_buffer without clearing it;
// WindowProc tests WM_CONTEXTMENU twice.
#include <windows.h>
#include <string.h>
#include "propsheet.h"
#include "soundmanager.h"

// RE_CLASS(CPropSheet)
// RE_HOOK(GetRuntimeClass, 0x00405b20)
// RE_HOOK(GetMessageMap, 0x00405b40)
// RE_HOOK(ShowTitle, 0x00405b50)
// RE_HOOK(ShowPausedTitle, 0x00405b60)
// RE_HOOK(OnNewSubject, 0x00405b70)
// RE_HOOK(OnShutdown, 0x00405b80)
// RE_HOOK(OnEventData, 0x00405b90)
// RE_HOOK(OnPauseChange, 0x00405ba0)
// RE_HOOK(OnResume, 0x00405bb0)
// RE_HOOK(OnPause, 0x00405bc0)
// RE_HOOK(OnSpare, 0x00405bd0)
// RE_HOOK(CPropSheet, 0x00405c50)
// RE_HOOK(~CPropSheet, 0x00405d70)
// RE_HOOK(Init, 0x00405e40)
// RE_HOOK(CreateSheet, 0x00405f20)
// RE_HOOK(OnCreate, 0x00405f80)
// RE_HOOK(OnDestroy, 0x00405fd0)
// RE_HOOK(OnClose, 0x004060d0)
// RE_HOOK(OnInitDialog, 0x00406150)
// RE_HOOK(OnPaint, 0x004062a0)
// RE_HOOK(OnTimer, 0x004062b0)
// RE_HOOK(OpenLink, 0x004062e0)
// RE_HOOK(QuerySubject, 0x004063a0)
// RE_HOOK(QueryName, 0x00406430)
// RE_HOOK(GetMainDirectory, 0x00406480)
// RE_HOOK(Connect, 0x00406570)
// RE_HOOK(InitMacro, 0x00406640)
// RE_HOOK(FreeMacro, 0x004066c0)
// RE_HOOK(IsPaused, 0x00406710)
// RE_HOOK(EnableAutoPause, 0x00406720)
// RE_HOOK(LoadScript, 0x00406740)
// RE_HOOK(SendMacro, 0x004067d0)
// RE_HOOK(RequestReply, 0x00406890)
// RE_HOOK(OnCommunicate, 0x004068f0)
// RE_HOOK(OnEvent1, 0x00406950)
// RE_HOOK(OnEvent2, 0x004069a0)
// RE_HOOK(WindowProc, 0x00406ac0)
// RE_HOOK(OnShowWindow, 0x00406bc0)

// Runtime-type plumbing: the parent class is CPropertySheet.
static CRuntimeClass* __stdcall CPropSheet_GetBaseClass()  // 0x00405af0
{
    return RUNTIME_CLASS(CPropertySheet);
}

const CRuntimeClass CPropSheet::classCPropSheet = {
    "CPropSheet", sizeof(CPropSheet), 0xFFFF, NULL, &CPropSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPropSheet(RUNTIME_CLASS(CPropSheet));

static const AFX_MSGMAP* __stdcall CPropSheet_GetBaseMessageMap()  // 0x00405b30
{
    return &CPropertySheet::messageMap;
}

// 0x0040f840: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_CLOSE, ON_WM_SHOWWINDOW
// Which Windows messages this class handles itself (create, destroy, paint, timer, close, show).
static const AFX_MSGMAP_ENTRY CPropSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPropSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPropSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnClose},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CPropSheet::OnShowWindow},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPropSheet::messageMap = {&CPropSheet_GetBaseMessageMap, CPropSheet_messageEntries};

// MFC boilerplate: this class's runtime type record.
// 0x00405b20
CRuntimeClass* CPropSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPropSheet::classCPropSheet;
}

// MFC boilerplate: this class's message routing table.
// 0x00405b40
const AFX_MSGMAP* CPropSheet::GetMessageMap() const
{
    return &CPropSheet::messageMap;
}

// Empty default hooks. CSexSheet overrides most of them (caption, music, page pausing...).
// 0x00405b50
void CPropSheet::ShowTitle()
{
}

// Hook: caption while paused (CSexSheet fills it in).
// 0x00405b60
void CPropSheet::ShowPausedTitle()
{
}

// Hook: a different creature was selected.
// 0x00405b70
void CPropSheet::OnNewSubject()
{
}

// Hook: the window is closing (CSexSheet stops its pages' timers).
// 0x00405b80
void CPropSheet::OnShutdown()
{
}

// Hook: "game data changed" event with its argument.
// 0x00405b90
void CPropSheet::OnEventData(VARIANT* argument)
{
}

// Hook: pause the pages / un-pause them (a toggle).
// 0x00405ba0
void CPropSheet::OnPauseChange()
{
}

// Hook: the game resumed (CSexSheet restarts the music).
// 0x00405bb0
void CPropSheet::OnResume()
{
}

// Hook: the game paused (CSexSheet stops the music).
// 0x00405bc0
void CPropSheet::OnPause()
{
}

// Spare hook: never called, never overridden.
// 0x00405bd0
void CPropSheet::OnSpare()
{
}

// Constructor: builds the underlying property sheet, then runs the common set-up (Init).
// 0x00405c50
CPropSheet::CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Destructor: nothing to do by hand; members clean up after themselves.
// 0x00405d70
CPropSheet::~CPropSheet()
{
}

// Common set-up: make the game folder the current directory (so files such as "Sex.bmp" and sounds
// are found), give the window the program's icon, and reset the state fields.
// 0x00405e40
void CPropSheet::Init(CFont* font)
{
    BOOL failed;
    {
        CString directory = GetMainDirectory();
        failed = !SetCurrentDirectory(directory);
    }
    if (failed) {
        AfxMessageBox("Unable to locate Creatures directory.\nUsing current directory instead\n", MB_OK, 0);
    }
    m_psh.dwFlags |= PSH_USEHICON;
    AfxGetModuleState();
    // Icon resource 128: the kit's own icon, shown in the caption and taskbar.
    m_psh.hIcon = ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON), MAKEINTRESOURCE(128));
    m_onTop = FALSE;
    m_buffer = NULL;
    m_quitCode = 0;
    // 1 = "not yet connected to the game" (OpenLink clears it).
    m_unlinked = 1;
    m_font = font;
    m_name.Empty();
}

// Adds the cover page (showing the bitmap named by "text") and creates the window as a modeless popup.
// 0x00405f20
BOOL CPropSheet::CreateSheet(LPCSTR text)
{
    if (!m_coverPage.Setup(this, NULL, text, m_font)) {
        return FALSE;
    }
    AddPage(&m_coverPage);
    m_skipSubject = FALSE;
    return Create(NULL, WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, WS_EX_DLGMODALFRAME);
}

// Window just created: give it the kit's font and clear the "closing" flag.
// 0x00405f80
int CPropSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1) {
        return -1;
    }
    WPARAM wParam;
    if (m_font == NULL) {
        wParam = 0;
    } else {
        wParam = (WPARAM)m_font->m_hObject;
    }
    ::SendMessageA(m_hWnd, WM_SETFONT, wParam, 0);
    m_closing = FALSE;
    return 0;
}

// Window being destroyed: stop page timers, drop the link to the game, save the window position
// (kept fully on screen), "On Top" and the current tab in the registry, free the text buffer and
// stop the sound timer.
// 0x00405fd0
void CPropSheet::OnDestroy()
{
    OnShutdown();
    m_sfc.ReleaseDispatch();

    RECT rect;
    GetWindowRect(&rect);

    // The largest left / top coordinate at which the whole window still fits on the screen.
    int maxX = (GetSystemMetrics(SM_CXFULLSCREEN) - rect.right) + rect.left;
    int maxY = (GetSystemMetrics(SM_CYFULLSCREEN) - rect.bottom) + rect.top;

    POINT pos;
    if (rect.left < 0) {
        pos.x = 0;
    } else {
        pos.x = rect.left;
        if (maxX < rect.left) {
            pos.x = maxX;
        }
    }
    if (rect.top < 0) {
        pos.y = 0;
    } else {
        pos.y = rect.top;
        if (maxY < rect.top) {
            pos.y = maxY;
        }
    }

    m_registry.SetPoint(FALSE, "Location", &pos);
    m_registry.SetInt(FALSE, "On Top", m_onTop);
    m_registry.SetInt(FALSE, "Page", GetActiveIndex());

    m_name.Empty();
    SysFreeString((BSTR)m_buffer);

    // REVIEW-BUG R-BRK-03 (second half): OnInitDialog started the timer with the id m_timerId had BEFORE
    // its "++", so this kills a timer id that was never set; the real sound timer is only removed by
    // Windows when the window goes away.
    if (m_timerId != 0) {
        KillTimer(m_timerId);
    }

    CPropertySheet::OnDestroy();
}

// The player closed the window. If linked to the game, send it the CAOS line
// "inst,app: quit <n>,endm": INST makes the game run it in one go, APP: QUIT asks the game to close
// kit applet number <n> (the code the game gave us in event 3), ENDM ends the script. The game then
// releases our OLE object, which posts another close (CToolOLE::OnFinalRelease).
// Without a link, just end the program.
// 0x004060d0
void CPropSheet::OnClose()
{
    OnShutdown();
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        char macro[96];
        wsprintf(macro, "inst,app: quit %d,endm", m_quitCode);
        SendMacro(macro);
    } else {
        WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
    }
    // REVIEW-QUIRK R-BRK-04: m_closing makes SendMacro leave its game-side script holder alive (the
    // game is told to close us, so the kit does not wait to free it); that holder is never freed and
    // stays in the game's list until the game's OLE object goes away.
    CPropertySheet::OnClose();
}

// The dialog is ready: clear the pause flags, restore saved position, "On Top" and tab from the
// registry (default position 256,128), and start the 90 ms timer that keeps the sound system going.
// 0x00406150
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
    POINT def = {256, 128};
    m_registry.GetPoint(FALSE, "Location", &pos, &def);
    m_registry.GetInt(FALSE, "On Top", &m_onTop, m_onTop);
    int page = 0;
    m_registry.GetInt(FALSE, "Page", &page, 0);
    SetActivePage(page);
    const CWnd* after;
    if (m_onTop == 0) {
        after = &wndNoTopMost;
    } else {
        after = &wndTopMost;
    }
    if (pos.x > maxX) {
        pos.x = maxX;
    }
    if (pos.y > maxY) {
        pos.y = maxY;
    }
    SetWindowPos(after, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);
    // REVIEW-BUG R-BRK-03: the post-increment means the timer is created with the OLD value of
    // m_timerId, but OnTimer compares the message with the NEW (incremented) value. They never match,
    // so g_soundManager->Update() is never called from this timer (and OnDestroy kills the wrong id).
    // Update would start delayed sounds, run fade-outs and free finished one-shot sounds. In Breeder's
    // Kit the only sound is the looping music (started with Play, stopped with Stop without fade), so
    // nothing audible is lost; a kit copy that played one-shot sounds would run out of its 32 slots.
    m_timer = SetTimer(m_timerId++, 90, NULL);
    return FALSE;
}

// Paint: nothing extra, just the standard property-sheet painting.
// 0x004062a0
void CPropSheet::OnPaint()
{
    CPropertySheet::OnPaint();
}

// Timer tick: if it is the sound timer, let the sound manager do its periodic work.
// 0x004062b0
void CPropSheet::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId) {
        g_soundManager->Update();
    }
    Default();
}

// Opens the conversation with the game: connect to "SFC.OLE", allocate the shared 4 KB text buffer
// (as a BSTR, the string type OLE understands), then find out who the selected creature is and its name.
// Shows the hourglass meanwhile.
// 0x004062e0
BOOL CPropSheet::OpenLink()
{
    CWaitCursor wait;

    m_unlinked = 0;
    if (!Connect("SFC.OLE")) {
        return FALSE;
    }
    m_macro = 0;
    // 0x1000 = 4096 bytes: holds every script sent and every reply received.
    m_buffer = (char*)SysAllocStringByteLen(NULL, 0x1000);
    if (m_buffer == NULL) {
        return FALSE;
    }
    if (!m_skipSubject) {
        QuerySubject();
        QueryName();
    }
    return TRUE;
}

// Asks the game "is a creature selected?" by running the CAOS "dde: putv ownr": PUTV writes a number
// into the reply, and OWNR (for a kit's script) is the selected creature, as a raw pointer, or 0
// for none. While the reply is empty or "0" the player is asked to select one (Retry) or give up.
// 0x004063a0
BOOL CPropSheet::QuerySubject()
{
    char* reply = m_buffer;
    BOOL retry;
    do {
        // Mode 1 = a holder that runs scripts at once and returns their text output.
        m_macro = InitMacro(1, m_macro);
        if (m_macro == 0) {
            return FALSE;
        }
        if (!LoadScript(m_macro, "dde: putv ownr")) {
            return FALSE;
        }
        if (!RequestReply(m_macro)) {
            return FALSE;
        }
        // Only the first character is checked: "0|" means no creature selected.
        if (reply[0] == '\0' || reply[0] == '0') {
            if (AfxMessageBox("There is no subject", MB_RETRYCANCEL | MB_ICONHAND, 0) == IDCANCEL) {
                return FALSE;
            }
            retry = TRUE;
        } else {
            retry = FALSE;
        }
    } while (retry);
    return TRUE;
}

// Asks the game for the selected creature's name with "dde: getb cnam" (GETB CNAM copies the
// creature's name into the reply) and stores it in m_name. Empty if the query fails.
// 0x00406430
void CPropSheet::QueryName()
{
    m_name.Empty();
    if (LoadScript(m_macro, "dde: getb cnam") && RequestReply(m_macro)) {
        m_name = (LPCSTR)m_reply;
    }
}

// Reads the game's install folder ("Main Directory") from the game's key under HKEY_LOCAL_MACHINE
// (written by the game's installer); "C:\" when missing.
// 0x00406480
CString CPropSheet::GetMainDirectory()
{
    CRegistryHandler registry;

    if (!registry.Open("Gameware Development", "Creatures 1", "1.0")) {
        return CString("");
    }

    // REVIEW-QUIRK R-BRK-05: only 96 bytes for a folder path (Windows allows 260). For a longer install
    // path the registry query fails (value too big), GetString falls back to "C:\", and Init quietly
    // switches to C:\ (which exists, so no warning) where the kit's pictures and sounds are not found.
    char path[96] = "";
    registry.GetString(TRUE, "Main Directory", path, sizeof(path), "C:\\");
    return CString(path);
}

// Connects to the game's OLE automation object (normally "SFC.OLE"). On failure shows OLE's error,
// or a generic "Can not communicate" box.
// 0x00406570
BOOL CPropSheet::Connect(LPCSTR progId)
{
    COleException e;
    if (!m_sfc.CreateDispatch(progId, &e)) {
        if (!e.ReportError(MB_OK, 0)) {
            AfxMessageBox("Can not communicate with application", MB_OK, 0);
        }
        return FALSE;
    }
    return TRUE;
}

// Gets a fresh game-side script holder: frees the old one (if any), then asks for a new one in the
// given mode (0 = run in the world, 1 = run now and reply). Returns its handle, or 0 on failure.
// 0x00406640
LONG CPropSheet::InitMacro(short mode, LONG macro)
{
    VARIANT modeVar;
    VARIANT macroVar;

    modeVar.iVal = mode;
    // The handle travels as a 32-bit integer VARIANT (it is really the holder's address inside the game).
    macroVar.vt = VT_I4;
    modeVar.vt = VT_I2;
    if (macro != 0) {
        macroVar.lVal = macro;
        // REVIEW-QUIRK R-BRK-06: if freeing the old holder fails, 0 is returned and the caller overwrites its
        // only copy of the old handle with 0, so the old holder is never freed (a small leak in the game).
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar)) {
            return 0;
        }
    }
    if (!m_sfc.CreateMacro(&modeVar, &macroVar)) {
        return 0;
    }
    return macroVar.lVal;
}

// Frees a game-side script holder. A 0 handle counts as success.
// 0x004066c0
BOOL CPropSheet::FreeMacro(LONG macro)
{
    VARIANT v;
    v.vt = VT_I4;
    if (macro != 0) {
        v.lVal = macro;
        if (!m_sfc.DestroyMacro(&v, &v)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TRUE while the game is paused (as told by event 9).
// 0x00406710
BOOL CPropSheet::IsPaused()
{
    return m_paused;
}

// FALSE = the next time the window is activated, do not auto-pause the pages (used by OnSize).
// 0x00406720
void CPropSheet::EnableAutoPause(BOOL enable)
{
    m_ignoreActivate = !enable;
}

// Copies a CAOS script into the shared buffer and hands it to a game-side holder without running it.
// 0x00406740
BOOL CPropSheet::LoadScript(LONG macro, LPCSTR text)
{
    // REVIEW-BUG R-BRK-07: no NULL or length check. If OpenLink failed after connecting (buffer not
    // allocated) or a script were longer than 4095 bytes, this writes through NULL or past the buffer.
    // The scripts used are short fixed strings, so in practice only the NULL case can bite.
    strcpy(m_buffer, text);

    VARIANT macroVar;
    VARIANT scriptVar;

    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    macroVar.lVal = macro;
    scriptVar.vt = VT_BSTR;

    if (!m_sfc.LoadMacro(&macroVar, &scriptVar)) {
        return FALSE;
    }

    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Fire-and-forget: makes a temporary mode-0 holder ("start the script running in the world"),
// loads and runs the script in it, then frees the holder - unless the kit is closing.
// 0x004067d0
BOOL CPropSheet::SendMacro(LPCSTR script)
{
    VARIANT scriptVar;
    VARIANT macroVar;
    LONG macro = InitMacro(0, 0);
    if (macro == 0) {
        return FALSE;
    }
    // REVIEW-BUG R-BRK-08: as in LoadScript, m_buffer is used unchecked. OnClose calls this whenever the
    // OLE link exists, even if OpenLink's buffer allocation failed, and OnDestroy frees the buffer
    // without clearing the pointer; a later close would then copy into freed memory.
    strcpy(m_buffer, script);
    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    scriptVar.vt = VT_BSTR;
    macroVar.lVal = macro;
    if (!m_sfc.ExecuteMacro(&macroVar, &scriptVar)) {
        FreeMacro(macro);
        return FALSE;
    }
    if (m_closing == 0) {
        FreeMacro(macro);
    }
    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs the holder's loaded script; the game writes the reply text straight into m_buffer
// (the request VARIANT carries the buffer pointer). Returns TRUE if the game accepted the request.
// 0x00406890
BOOL CPropSheet::RequestReply(LONG macro)
{
    VARIANT macroVar;
    VARIANT request;

    macroVar.vt = VT_I4;
    request.vt = VT_BSTR;
    request.bstrVal = (BSTR)m_buffer;
    macroVar.lVal = macro;
    if (!m_sfc.RequestMacro(&macroVar, &request)) {
        return FALSE;
    }
    m_reply = request.bstrVal;
    return TRUE;
}

// Entry point for game notifications (from CToolOLE::Communicate). The event code is a 32-bit number
// whose low byte is the event group (1 or 2); the next bytes are the event's own data.
// 0x004068f0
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

// Event group 1: sub-code 3 = "this is your applet number" (stored for the quit message), sub-code 4 =
// "game data changed" (CSexSheet refreshes the fertility page).
// 0x00406950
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

// Event group 2: 6 = the player selected a different creature, 7 = the creature's name changed,
// 8 = the game wants the kit to close, 9 = the game was paused or unpaused.
// 0x004069a0
BOOL CPropSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    switch (data[0]) {
    case 6:
        if (m_unlinked) {
            return FALSE;
        }
        OnNewSubject();
        QuerySubject();
    // Event 6 deliberately falls through: after a new subject the name is re-read too.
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
    // Event 9 (pause toggle) is ignored while the window has paused itself (see WindowProc).
    // REVIEW-QUIRK R-BRK-09: then m_paused stops matching the game's real pause state, and the next
    // event 9 is taken as the opposite change, so the kit's "paused" state can be inverted from then on.
    if (m_autoPaused) {
        return TRUE;
    }
    if (!m_paused) {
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

// Every window message passes here first. "Auto pause": when the window becomes active without a
// mouse click (e.g. Alt+Tab), the pages are paused and the caption says so; the first mouse move,
// click, system command or context menu afterwards un-pauses them. Nothing happens while minimized
// or while the game itself is paused.
// 0x00406ac0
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
        if ((message == WM_LBUTTONDOWN || message == WM_CONTEXTMENU || message == WM_SYSCOMMAND ||
             message == WM_MOUSEACTIVATE || message == WM_CONTEXTMENU ||
             (message == WM_ACTIVATE && wParam == WA_CLICKACTIVE) || message == WM_MOUSEMOVE) &&
            m_activatePaused) {
            OnPauseChange();
            ShowTitle();
            m_activatePaused = FALSE;
            m_autoPaused = FALSE;
        }
    }
    return CPropertySheet::WindowProc(message, wParam, lParam);
}

// Show/hide: nothing extra, just the standard handling.
// 0x00406bc0
void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CPropertySheet::OnShowWindow(bShow, nStatus);
}
