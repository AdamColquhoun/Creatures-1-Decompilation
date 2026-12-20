// ---- Overview (plain English) ----
// The kit's main window (a modeless property sheet) and its link to the running game. It:
//  - on start-up sets the working directory to the Creatures folder (registry "Main Directory");
//  - connects to the game's "SFC.OLE" automation object, then talks to it with short CAOS scripts
//    ("macros") through a 4 KB text buffer shared by the scripts and the game's replies;
//  - remembers its screen position, "On Top" setting and last tab in the registry;
//  - receives the game's applet events (through CToolOLE) and turns them into virtual calls that the
//    derived CScoreSheet fills in: new creature, name changed, close, pause / resume, data changed;
//  - pauses itself when it is activated from the keyboard and resumes on the next click or mouse move.
// When it closes it asks the game to unload it ("app: quit <slot>").
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) main window CPropSheet (reconstruction; tick 5 scaffold: every hooked member
// starts as the placeholder body, the reference bodies are in refs/propsheet/ref.cpp). Class declaration: src/propsheet.h.
// IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or
// inline MFC code, not reconstructed as source: 0x004017a0 _GetBaseClass and 0x004017e0 _GetBaseMessageMap (the static
// functions below), 0x004017b0 / 0x004017c0 the AFX_CLASSINIT initializer (static object 0x0040c648), 0x00401890 scalar
// deleting destructor, 0x004018b0 SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch, through the
// jump 0x00402a50), the inline MFC copies of the vtable 0x00402950 (CWnd::DoDataExchange) / 0x00402960 / 0x00402970
// (BeginModalState / EndModalState), 0x00402980 the inline ~CWaitCursor, the COleException / CException destructors of
// Connect's local exception (0x00402a00 / 0x00402880, scalar deleting 0x00402990 / 0x004028d0) and the EH funclets
// 0x004018f1, 0x004019b5 .. 0x00401a13 (constructor), 0x00401a95 .. 0x00401ae5 (destructor), 0x00401bc8 (Init's temporary
// CString), 0x00402058 (OpenLink's CWaitCursor), 0x00402201 / 0x0040221a (GetMainDirectory), 0x004022d9 / 0x004022eb
// (Connect), 0x004028c7, 0x0040292f, 0x004029ef, 0x00402a47.
#include <windows.h>
#include <string.h>
#include "propsheet.h"
#include "soundmanager.h"

// RE_CLASS(CPropSheet)
// RE_HOOK(GetRuntimeClass, 0x004017d0)
// RE_HOOK(GetMessageMap, 0x004017f0)
// RE_HOOK(ShowTitle, 0x00401800)
// RE_HOOK(ShowPausedTitle, 0x00401810)
// RE_HOOK(OnNewSubject, 0x00401820)
// RE_HOOK(OnShutdown, 0x00401830)
// RE_HOOK(OnEventData, 0x00401840)
// RE_HOOK(OnPauseChange, 0x00401850)
// RE_HOOK(OnResume, 0x00401860)
// RE_HOOK(OnPause, 0x00401870)
// RE_HOOK(OnSpare, 0x00401880)
// RE_HOOK(CPropSheet, 0x00401900)
// RE_HOOK(~CPropSheet, 0x00401a20)
// RE_HOOK(Init, 0x00401af0)
// RE_HOOK(CreateSheet, 0x00401bd0)
// RE_HOOK(OnCreate, 0x00401c30)
// RE_HOOK(OnDestroy, 0x00401c80)
// RE_HOOK(OnClose, 0x00401d80)
// RE_HOOK(OnInitDialog, 0x00401e00)
// RE_HOOK(SkipSubjectQuery, 0x00401f50)
// RE_HOOK(OnPaint, 0x00401f60)
// RE_HOOK(OnTimer, 0x00401f70)
// RE_HOOK(OpenLink, 0x00401fa0)
// RE_HOOK(QuerySubject, 0x00402060)
// RE_HOOK(QueryName, 0x004020f0)
// RE_HOOK(GetMainDirectory, 0x00402140)
// RE_HOOK(Connect, 0x00402230)
// RE_HOOK(InitMacro, 0x00402300)
// RE_HOOK(FreeMacro, 0x00402380)
// RE_HOOK(IsPaused, 0x004023d0)
// RE_HOOK(EnableAutoPause, 0x004023e0)
// RE_HOOK(LoadScript, 0x00402400)
// RE_HOOK(SendMacro, 0x00402490)
// RE_HOOK(RequestReply, 0x00402550)
// RE_HOOK(OnCommunicate, 0x004025b0)
// RE_HOOK(OnEvent1, 0x00402610)
// RE_HOOK(OnEvent2, 0x00402660)
// RE_HOOK(WindowProc, 0x00402780)
// RE_HOOK(OnShowWindow, 0x00402940)

// MFC run-time type info: the base class of CPropSheet is CPropertySheet.
static CRuntimeClass* __stdcall CPropSheet_GetBaseClass()  // 0x004017a0
{
    return RUNTIME_CLASS(CPropertySheet);
}

const CRuntimeClass CPropSheet::classCPropSheet = {
    "CPropSheet", sizeof(CPropSheet), 0xFFFF, NULL, &CPropSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPropSheet(RUNTIME_CLASS(CPropSheet));

// MFC message routing: unhandled messages go to CPropertySheet's table.
static const AFX_MSGMAP* __stdcall CPropSheet_GetBaseMessageMap()  // 0x004017e0
{
    return &CPropertySheet::messageMap;
}

// Window messages handled by the sheet.
// 0x0040a168: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_CLOSE, ON_WM_SHOWWINDOW
static const AFX_MSGMAP_ENTRY CPropSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPropSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPropSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnClose},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CPropSheet::OnShowWindow},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPropSheet::messageMap = {&CPropSheet_GetBaseMessageMap, CPropSheet_messageEntries};

// Returns the class descriptor above.
// 0x004017d0
CRuntimeClass* CPropSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPropSheet::classCPropSheet;
}

// Returns the message table above.
// 0x004017f0
const AFX_MSGMAP* CPropSheet::GetMessageMap() const
{
    return &CPropSheet::messageMap;
}

// Hook: show the normal window title. Empty here; CScoreSheet fills it in.
// 0x00401800
void CPropSheet::ShowTitle()
{
}

// Hook: show the "paused" window title. Empty here; CScoreSheet fills it in.
// 0x00401810
void CPropSheet::ShowPausedTitle()
{
}

// Hook: the game selected a different creature. Empty here (and in CScoreSheet).
// 0x00401820
void CPropSheet::OnNewSubject()
{
}

// Hook: the window is closing; stop timers. Empty here; CScoreSheet stops the score page's timer.
// 0x00401830
void CPropSheet::OnShutdown()
{
}

// Hook: the game sent a data event (for Score Kit: "the score changed"). Empty here.
// 0x00401840
void CPropSheet::OnEventData(VARIANT* argument)
{
}

// Hook: the pause state flipped. Empty here; CScoreSheet pauses / resumes the score page.
// 0x00401850
void CPropSheet::OnPauseChange()
{
}

// Hook: resume after a game pause. Empty here; CScoreSheet restarts the music.
// 0x00401860
void CPropSheet::OnResume()
{
}

// Hook: game pause. Empty here; CScoreSheet stops the music.
// 0x00401870
void CPropSheet::OnPause()
{
}

// Spare hook, never called and never overridden.
// 0x00401880
void CPropSheet::OnSpare()
{
}

// Constructor: builds the MFC property sheet with the given caption, then does the common set-up (Init).
// 0x00401900
CPropSheet::CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage)
    : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Destructor: nothing by hand; members clean up after themselves.
// 0x00401a20
CPropSheet::~CPropSheet()
{
}

// Common set-up: changes the current directory to the Creatures folder so that the bitmaps, sprites
// and sounds are found by relative name, gives the sheet the application icon (resource 128), and
// clears the flags. CScoreSheet's constructor calls it a second time (harmless).
// REVIEW-QUIRK R-SCO-12: m_timerId and m_skipSubject are not initialised here (nor anywhere before use);
// see OnInitDialog.
// 0x00401af0
void CPropSheet::Init(CFont* font)
{
    // The CString temporary from GetMainDirectory() dies at the end of this
    // full-expression (_unwind_Init_directory), before the failure test below.
    BOOL failed = !SetCurrentDirectory(GetMainDirectory());
    if (failed) {
        AfxMessageBox("Unable to locate Creatures directory.\nUsing current directory instead\n", MB_OK, 0);
    }
    m_psh.dwFlags |= PSH_USEHICON;                  // +0x44 |= 2
    AfxGetApp();                                    // Ordinal_1035, result unused
    HINSTANCE hInstance = AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON); // Ordinal_1014 (0x80, 0xe)
    m_psh.hIcon = ::LoadIcon(hInstance, MAKEINTRESOURCE(128));                        // +0x50
    m_onTop = FALSE;                                // +0x1fc (4-byte store)
    m_buffer = NULL;                                // +0x22c
    m_quitCode = 0;                                 // +0x200 (BYTE store)
    m_unlinked = 1;                                 // +0x218
    m_font = font;                                  // +0x214
    m_name.Empty();                                 // Ordinal_2293 on this+0x20c
}

// Adds the cover page (showing the picture file `text`) and creates the sheet as a modeless popup window
// with a caption, close box and minimize box.
// 0x00401bd0
BOOL CPropSheet::CreateSheet(LPCSTR text)
{
    if (!m_coverPage.Setup(this, NULL, text, m_font))
        return FALSE;
    AddPage(&m_coverPage);
    m_skipSubject = FALSE;
    return Create(NULL, WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, WS_EX_DLGMODALFRAME);
}

// WM_CREATE: gives the sheet window the application's font.
// 0x00401c30
int CPropSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropertySheet::OnCreate(lpCreateStruct) == -1) {
        return -1;
    }
    ::SendMessage(m_hWnd, WM_SETFONT, m_font == NULL ? 0 : (WPARAM)m_font->m_hObject, 0);
    m_closing = FALSE;
    return 0;
}

// WM_DESTROY: tells the derived class to stop, lets go of the game's OLE object, stores the window's
// position (kept on screen), the "On Top" flag and the active tab in the registry, and frees the shared
// script buffer.
// 0x00401c80
void CPropSheet::OnDestroy()
{
    OnShutdown();
    m_sfc.ReleaseDispatch();

    CRect rect;
    GetWindowRect(&rect);

    int maxX = GetSystemMetrics(SM_CXFULLSCREEN) - rect.Width();
    int maxY = GetSystemMetrics(SM_CYFULLSCREEN) - rect.Height();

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

    // REVIEW-BUG R-SCO-13: this kills timer id m_timerId, but OnInitDialog started its timer with the value
    // m_timerId had before it was incremented, so the wrong id is killed. (The window is being destroyed
    // anyway, which removes its timers, so there is no lasting harm.)
    if (m_timerId != 0) {
        KillTimer(m_timerId);
    }

    CPropertySheet::OnDestroy();
}

// WM_CLOSE (also the score page's close button): if connected, asks the game to unload this kit with
// the CAOS script "inst,app: quit <n>,endm" (APP: QUIT closes the applet in slot n; the game told us
// our slot with event 1/3). Without a connection it posts "exit" to itself instead.
// 0x00401d80
void CPropSheet::OnClose()
{
    OnShutdown();
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        char macro[96];
        wsprintf(macro, "inst,app: quit %d,endm", m_quitCode);
        // SendMacro sees m_closing set and keeps the temporary macro holder (the game is about to drop all of
        // this kit's holders when it closes the applet).
        SendMacro(macro);
    } else {
        WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
    }
    CPropertySheet::OnClose();
}

// WM_INITDIALOG: restores the window position (default 256, 128, kept on screen), the "On Top" setting
// and the last active tab from the registry, and starts a 90 ms timer that drives the sound manager.
// 0x00401e00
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

    const CWnd* after;
    if (m_onTop) {
        after = &wndTopMost;
    } else {
        after = &wndNoTopMost;
    }

    if (pos.x > maxX) {
        pos.x = maxX;
    }
    if (pos.y > maxY) {
        pos.y = maxY;
    }

    // Topmost or normal window as the "On Top" setting says; the size is left alone.
    SetWindowPos(after, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);

    // REVIEW-BUG R-SCO-14: m_timerId was never initialised, so the timer gets a random id; and because of the
    // post-increment, OnTimer compares incoming ids with the incremented value, which never matches. The
    // result is that g_soundManager->Update() is never called. In Score Kit this goes unnoticed, since the
    // only sound is the looping music, which needs no updates; queued sounds and fades would never work.
    m_timer = SetTimer(m_timerId++, 90, NULL);
    return FALSE;
}

// Called by CScoreSheet before the sheet is initialised: OpenLink will not ask the game for the current
// creature, because Score Kit is not about one creature.
// 0x00401f50
void CPropSheet::SkipSubjectQuery()
{
    m_skipSubject = TRUE;
}

// WM_PAINT: default painting.
// 0x00401f60
void CPropSheet::OnPaint()
{
    CPropertySheet::OnPaint();
}

// WM_TIMER: the 90 ms sound timer keeps the sound manager going (see R-SCO-14: the test never matches).
// 0x00401f70
void CPropSheet::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId) {
        g_soundManager->Update();
    }
    CPropertySheet::OnTimer(nIDEvent);
}

// Connects to the game: creates the "SFC.OLE" object (which starts / attaches to Creatures.exe through
// COM) and allocates the 4 KB shared script / reply buffer. Unless told to skip it, it also asks which
// creature is selected and reads its name. Shows the hourglass cursor meanwhile.
// 0x00401fa0
BOOL CPropSheet::OpenLink()
{
    CWaitCursor wait;

    m_unlinked = 0;
    if (!Connect("SFC.OLE")) {
        return FALSE;
    }

    m_macro = 0;
    // SysAllocStringByteLen gives a BSTR (an OLE string) of 0x1000 bytes; it is used as plain 8-bit text,
    // which is what the game expects (see CSfcOLE::LoadMacro).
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

// Asks the game whether a creature is selected: the script "dde: putv ownr" writes the selected
// creature's address (OWNR is the macro's owner, i.e. the selected creature, as a number) followed by
// '|'. A reply of "" or starting with '0' means none; the user may retry or cancel. Each try replaces
// the sheet's macro holder with a new mode-1 one (run at once, return the output).
// 0x00402060
BOOL CPropSheet::QuerySubject()
{
    char* reply = m_buffer;
    BOOL retry;
    do {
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

// Reads the selected creature's name into m_name: "dde: getb cnam" puts the creature's name string (its
// register string 1) into the reply. Not used by Score Kit (it skips the subject query and its title has
// no name in it).
// 0x004020f0
void CPropSheet::QueryName()
{
    m_name.Empty();
    if (LoadScript(m_macro, "dde: getb cnam") && RequestReply(m_macro))
        m_name = (LPCSTR)m_reply;
}

// Reads the Creatures folder from HKLM\SOFTWARE\Gameware Development\Creatures 1\1.0 "Main Directory"
// (default "C:\"). Returns "" if the key cannot be opened.
// 0x00402140
CString CPropSheet::GetMainDirectory()
{
    CRegistryHandler registry;

    if (!registry.Open("Gameware Development", "Creatures 1", "1.0")) {
        return CString("");
    }

    char path[96] = "";
    registry.GetString(TRUE, "Main Directory", path, sizeof(path), "C:\\");
    return CString(path);
}

// Creates the game's automation object by name. On failure shows the COM error, or a generic message.
// 0x00402230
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

// Destroys the given macro holder in the game (if any) and creates a new one in the given mode (0 = run
// the script in the world, 1 = run it now and return its output). Returns the new holder's handle (its
// address inside the game), or 0 on failure.
// 0x00402300
LONG CPropSheet::InitMacro(short mode, LONG macro)
{
    VARIANT modeVar, macroVar;

    modeVar.iVal = mode;
    macroVar.vt = VT_I4;
    modeVar.vt = VT_I2;
    // REVIEW-QUIRK R-SCO-15: when an old holder is given and DestroyMacro fails, no new holder is made and 0
    // is returned, so one stale handle makes all later requests fail.
    if (macro != 0) {
        macroVar.lVal = macro;
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar)) {
            return 0;
        }
    }
    if (!m_sfc.CreateMacro(&modeVar, &macroVar)) {
        return 0;
    }
    return macroVar.lVal;
}

// Destroys a macro holder in the game; a 0 handle counts as success.
// 0x00402380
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

// TRUE while the game is paused (as last reported by event 2/9).
// 0x004023d0
BOOL CPropSheet::IsPaused()
{
    return m_paused;
}

// FALSE makes the next keyboard activation not auto-pause the window (used around minimize / restore).
// 0x004023e0
void CPropSheet::EnableAutoPause(BOOL enable)
{
    m_ignoreActivate = !enable;
}

// Copies a CAOS script into the shared buffer and loads it into the given macro holder in the game
// (it is run later by RequestReply).
// 0x00402400
BOOL CPropSheet::LoadScript(LONG macro, LPCSTR text)
{
    // REVIEW-BUG R-SCO-16: no length check (scripts over 4 KB would overflow the buffer), and m_buffer is NULL
    // if OpenLink failed or was never reached, in which case this strcpy crashes. Score Kit only calls it
    // after a successful OpenLink, so in practice the risk is small.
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
    // The script VARIANT comes back unchanged, so m_reply is simply the shared buffer again.
    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs a one-off script in the world: makes a temporary mode-0 holder, loads and runs the script with
// ExecuteMacro, then destroys the holder (unless the window is closing). Used for the quit request.
// 0x00402490
BOOL CPropSheet::SendMacro(LPCSTR script)
{
    LONG macro = InitMacro(0, 0);
    if (macro == 0) {
        return FALSE;
    }

    // inline strcpy(m_buffer, script) as expanded by the compiler
    unsigned int length = 0xffffffff;
    const char* cursor = script;
    const char* source;
    char ch;
    do {
        source = cursor;
        if (length == 0) break;
        length = length - 1;
        source = cursor + 1;
        ch = *cursor;
        cursor = source;
    } while (ch != '\0');
    length = ~length;
    source = source - length;
    char* dest = m_buffer;
    for (unsigned int words = length >> 2; words != 0; words = words - 1) {
        *(unsigned int*)dest = *(const unsigned int*)source;
        source = source + 4;
        dest = dest + 4;
    }
    for (unsigned int rest = length & 3; rest != 0; rest = rest - 1) {
        *dest = *source;
        source = source + 1;
        dest = dest + 1;
    }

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

    // While closing, the holder is deliberately left alive (the game destroys the kit's holders itself).
    if (!m_closing) {
        FreeMacro(macro);
    }

    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs the script loaded in the holder and lets the game write the output into the shared buffer (the
// buffer travels as the request VARIANT's string; the game writes straight into it, see
// CSfcOLE::RequestMacro). Afterwards m_reply points at the reply text.
// 0x00402550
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

// An applet event from the game (through CToolOLE::Communicate). The event is a 32-bit number seen as 4
// bytes: byte 0 picks the group (1 or 2), the other bytes are passed on as data[0..2]. Unknown groups
// are acknowledged with TRUE.
// 0x004025b0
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

// Event group 1: data[0] 3 = remember our applet slot number (used by the quit script); 4 = data changed
// (for Score Kit: the score changed), passed to OnEventData.
// 0x00402610
BOOL CPropSheet::OnEvent1(BYTE* data, VARIANT* argument)
{
    if (data[0] == 3) {
        m_quitCode = data[1];
        return TRUE;
    }
    if (data[0] == 4) {
        OnEventData(argument);
        return TRUE;
    }
    return TRUE;
}

// Event group 2: 6 = another creature was selected (re-query it and its name, refresh the title);
// 7 = the creature's name changed; 8 = close the kit; 9 = the game's pause key toggled.
// 0x00402660
BOOL CPropSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    switch (data[0]) {
    // REVIEW-QUIRK R-SCO-17: event 6 re-queries the subject even though Score Kit asked to skip that query
    // (SkipSubjectQuery only affects OpenLink). A "There is no subject" box can then pop up in Score Kit when
    // the selected creature goes away, although the kit does not care about creatures.
    case 6:
        if (m_unlinked != 0) {
            return FALSE;
        }
        OnNewSubject();
        QuerySubject();
        QueryName();
        ShowTitle();
        return TRUE;
    case 7:
        QueryName();
        ShowTitle();
        return TRUE;
    case 8:
        ::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
        return TRUE;
    // Pause toggle. While the window is minimized only the flag changes (CScoreSheet::OnSize handles the
    // score page then); otherwise the score page is paused / resumed and the music stopped / restarted.
    // REVIEW-BUG R-SCO-18: pausing while minimized does not stop the music, but resuming after a restore calls
    // OnResume, which starts a second copy of the looping tune and overwrites the handle of the first, so the
    // first copy can no longer be stopped. The page's pause flag is toggled rather than set, so the
    // minimized / auto-pause / game-pause sources can also cancel each other out (see CScoreSheet::OnSize).
    case 9:
        if (m_autoPaused != 0) {
            return TRUE;
        }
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
    return TRUE;
}

// Every message passes through here first. Auto-pause: when the window is activated with the keyboard
// (WA_ACTIVE, e.g. Alt+Tab), the score page pauses and the title says so; the first click, mouse move,
// context menu or system command afterwards resumes it. Nothing happens while minimized or game-paused.
// 0x00402780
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
        // REVIEW-QUIRK R-SCO-19: WM_CONTEXTMENU is tested twice (harmless duplicate). WM_MOUSEMOVE in the list
        // means simply moving the mouse over the window ends the auto-pause.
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

// WM_SHOWWINDOW: default handling only.
// 0x00402940
void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus)
{
    Default();
}
