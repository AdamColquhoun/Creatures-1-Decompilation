// ---- Overview (plain English) ----
// The Object Injector's main window base class and its whole conversation with the running game.
// The window is a property sheet (a tabbed dialog); this base class does the work every kit shares:
//   OpenLink / Connect       connect to Creatures.exe's OLE automation object "SFC.OLE";
//   InitMacro / FreeMacro    ask the game for / give back a "macro holder" (a private CAOS script runner);
//   LoadScript / RequestReply / SendMacro
//                            hand the game a CAOS script, run it, and read its text reply; all text
//                            travels through one 4 KB buffer (m_buffer);
//   QuerySubject / QueryName ask which creature is selected in the game, and its name;
//   OnCommunicate            the game's notifications (creature changed, renamed, gone, game paused);
//   OnClose                  tells the game "app: quit <slot>" so it drops its link to the kit;
//   OnInitDialog / OnDestroy restore / save window position, "On Top" and the last tab in the registry.
// The Injector-specific part (the page that actually injects objects) is CInjectorSheet and
// CObjectInjectorDlg; they call SendMacro here.
// Injector.exe (Creatures 1 applet "Object Injector") main window base CPropSheet (reconstruction; tick 5 scaffold: every
// hooked member starts as the placeholder body, the reference bodies are in refs/propsheet/ref.cpp). Class declaration:
// src/propsheet.h. Port of applets/scorekit's propsheet.cpp,
// re-keyed by archive/match/rekey_propsheet.py. IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet) and its message map written out
// (MFC 4.0, _AFXDLL). OnEventData 0x00405330 / OnSpare 0x00405340 lie in the CInjectorSheet file (header-inline empty virtuals in
// the original source; defined here). Compiler-generated or inline MFC code, not reconstructed as source: 0x00408d50
// _GetBaseClass and 0x00408d90 _GetBaseMessageMap (the static functions below), 0x00408d60 / 0x00408d70 the AFX_CLASSINIT
// initializer (static object 0x0040e814), 0x00408e20 scalar deleting destructor, 0x00408e40 SfcDispatch's implicit destructor
// (inline ~COleDispatchDriver: ReleaseDispatch, through the jump 0x00409ee0), 0x00409e10 the inline ~CWaitCursor, the
// COleException destructor of Connect's local exception 0x00409e90 (scalar deleting 0x00409e20) and the EH funclets 0x00408e81,
// 0x00408f45 .. 0x00408fa3 (constructor), 0x00409025 .. 0x00409075 (destructor), 0x00409158 (Init's temporary CString), 0x004095d8
// (OpenLink's CWaitCursor), 0x00409781 / 0x0040979a (GetMainDirectory), 0x00409859 / 0x0040986b (Connect), 0x00409e7f, 0x00409ed7.
// Outside this file's span (Injector has one copy each, in the CObjectInjectorDlg file): the inline ~CException 0x00403620 (scalar
// deleting 0x00403670) that Connect's funclet / ~COleException call, and the vtable's inline CWnd copies +0x88 / +0x8c / +0x90
// 0x00403e80 / 0x00403e90 / 0x00403ea0 (DoDataExchange, BeginModalState / EndModalState).
#include <windows.h>
#include <string.h>
#include "propsheet.h"
#include "soundmanager.h"

// RE_CLASS(CPropSheet)
// RE_HOOK(GetRuntimeClass, 0x00408d80)
// RE_HOOK(GetMessageMap, 0x00408da0)
// RE_HOOK(ShowTitle, 0x00408db0)
// RE_HOOK(ShowPausedTitle, 0x00408dc0)
// RE_HOOK(OnNewSubject, 0x00408dd0)
// RE_HOOK(OnShutdown, 0x00408de0)
// RE_HOOK(OnEventData, 0x00405330)
// RE_HOOK(OnPauseChange, 0x00408df0)
// RE_HOOK(OnResume, 0x00408e00)
// RE_HOOK(OnPause, 0x00408e10)
// RE_HOOK(OnSpare, 0x00405340)
// RE_HOOK(CPropSheet, 0x00408e90)
// RE_HOOK(~CPropSheet, 0x00408fb0)
// RE_HOOK(Init, 0x00409080)
// RE_HOOK(CreateSheet, 0x00409160)
// RE_HOOK(OnCreate, 0x004091c0)
// RE_HOOK(OnDestroy, 0x00409210)
// RE_HOOK(OnClose, 0x00409310)
// RE_HOOK(OnInitDialog, 0x00409390)
// RE_HOOK(OnPaint, 0x004094e0)
// RE_HOOK(OnTimer, 0x004094f0)
// RE_HOOK(OpenLink, 0x00409520)
// RE_HOOK(QuerySubject, 0x004095e0)
// RE_HOOK(QueryName, 0x00409670)
// RE_HOOK(GetMainDirectory, 0x004096c0)
// RE_HOOK(Connect, 0x004097b0)
// RE_HOOK(InitMacro, 0x00409880)
// RE_HOOK(FreeMacro, 0x00409900)
// RE_HOOK(IsPaused, 0x00409950)
// RE_HOOK(EnableAutoPause, 0x00409960)
// RE_HOOK(LoadScript, 0x00409980)
// RE_HOOK(SendMacro, 0x00409a10)
// RE_HOOK(RequestReply, 0x00409ad0)
// RE_HOOK(OnCommunicate, 0x00409b30)
// RE_HOOK(OnEvent1, 0x00409b90)
// RE_HOOK(OnEvent2, 0x00409be0)
// RE_HOOK(WindowProc, 0x00409d00)
// RE_HOOK(OnShowWindow, 0x00409e00)

static CRuntimeClass* __stdcall CPropSheet_GetBaseClass()  // 0x00408d50
{
    return RUNTIME_CLASS(CPropertySheet);
}

const CRuntimeClass CPropSheet::classCPropSheet = {
    "CPropSheet", sizeof(CPropSheet), 0xFFFF, NULL, &CPropSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPropSheet(RUNTIME_CLASS(CPropSheet));

static const AFX_MSGMAP* __stdcall CPropSheet_GetBaseMessageMap()  // 0x00408d90
{
    return &CPropertySheet::messageMap;
}

// 0x0040bc10: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_CLOSE, ON_WM_SHOWWINDOW
static const AFX_MSGMAP_ENTRY CPropSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPropSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPropSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnClose},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CPropSheet::OnShowWindow},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPropSheet::messageMap = {&CPropSheet_GetBaseMessageMap, CPropSheet_messageEntries};

// MFC run-time type information: says "I am a CPropSheet".
// 0x00408d80
CRuntimeClass* CPropSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPropSheet::classCPropSheet;
}

// Returns this window's message table (the list above).
// 0x00408da0
const AFX_MSGMAP* CPropSheet::GetMessageMap() const
{
    return &CPropSheet::messageMap;
}

// Hook for "show the normal window title". Empty here; CInjectorSheet overrides it.
// 0x00408db0
void CPropSheet::ShowTitle()
{
}

// Hook for "show the title for the paused state". Empty here; CInjectorSheet overrides it.
// 0x00408dc0
void CPropSheet::ShowPausedTitle()
{
}

// Hook called when the game selects a different creature. Empty here (and in CInjectorSheet).
// 0x00408dd0
void CPropSheet::OnNewSubject()
{
}

// Hook called when the window closes or is destroyed, so pages can stop their work. Empty here.
// 0x00408de0
void CPropSheet::OnShutdown()
{
}

// Hook for "data event" notifications from the game (event 1 / 4). Nothing uses it in the Injector.
// 0x00405330
void CPropSheet::OnEventData(VARIANT* argument)
{
}

// Hook called on every pause / resume change. Empty here; CInjectorSheet just flips a flag.
// 0x00408df0
void CPropSheet::OnPauseChange()
{
}

// Hook called when the game resumes (un-pauses). CInjectorSheet restarts the music.
// 0x00408e00
void CPropSheet::OnResume()
{
}

// Hook called when the game pauses. CInjectorSheet stops the music.
// 0x00408e10
void CPropSheet::OnPause()
{
}

// A spare hook that nothing ever calls.
// 0x00405340
void CPropSheet::OnSpare()
{
}

// Constructor: builds the MFC property sheet, then does the shared set-up in Init.
// 0x00408e90
CPropSheet::CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Destructor: nothing to do by hand (members clean themselves up).
// 0x00408fb0
CPropSheet::~CPropSheet()
{
}

// Shared set-up: moves the working folder to the game's install folder (so relative file names
// like "Jigsaw.bmp" or "Sounds\kito.wav" are found), gives the sheet the application icon and
// clears the link state.
// 0x00409080
void CPropSheet::Init(CFont* font)
{
    if (!SetCurrentDirectory(GetMainDirectory())) {
        AfxMessageBox("Unable to locate Creatures directory.\nUsing current directory instead\n", MB_OK, 0);
    }
    // PSH_USEHICON: the sheet uses the icon handle stored in m_psh.hIcon (icon resource 128).
    m_psh.dwFlags |= PSH_USEHICON;
    m_psh.hIcon = AfxGetApp()->LoadIcon(128);
    m_onTop = FALSE;
    m_buffer = NULL;
    m_quitCode = 0;
    // 1 = "not linked to the game yet"; OpenLink sets it to 0.
    m_unlinked = 1;
    m_font = font;
    m_name.Empty();
}

// Adds the cover page (a picture: the Injector passes "Jigsaw.bmp") and creates the sheet as a
// modeless popup window with a caption, a system menu and a minimise box.
// 0x00409160
BOOL CPropSheet::CreateSheet(LPCSTR text)
{
    if (!m_coverPage.Setup(this, NULL, text, m_font)) {
        return FALSE;
    }
    AddPage(&m_coverPage);
    m_skipSubject = FALSE;
    return Create(NULL, WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, WS_EX_DLGMODALFRAME);
}

// WM_CREATE: lets Windows create the window, then applies the kit's font to it.
// 0x004091c0
int CPropSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    WPARAM wParam;

    if (Default() == -1) {
        return -1;
    }
    if (m_font == NULL) {
        wParam = 0;
    } else {
        wParam = (WPARAM)m_font->m_hObject;
    }
    // wParam 0 means "system font" (no font given).
    ::SendMessageA(m_hWnd, WM_SETFONT, wParam, 0);
    m_closing = 0;
    return 0;
}

// WM_DESTROY: drops the link to the game, then saves the window position (pulled back on screen if
// it was partly off the left / top / right / bottom), the "On Top" choice and the current tab in the
// registry, and frees the text buffer.
// 0x00409210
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

    // FALSE = the per-user key HKCU\Software\Gameware Development\Creatures 1\Injector Kit\1.0.
    m_registry.SetPoint(FALSE, "Location", &pos);
    m_registry.SetInt(FALSE, "On Top", m_onTop);
    m_registry.SetInt(FALSE, "Page", GetActiveIndex());

    m_name.Empty();
    // m_buffer is freed but not set back to NULL; nothing uses it after this point.
    SysFreeString((BSTR)m_buffer);

    // (See R-INJ-01 in OnInitDialog: m_timerId was incremented after SetTimer used it, so this kills a
    // timer id that was never created. Harmless: destroying the window kills its timers anyway.)
    if (m_timerId != 0) {
        KillTimer(m_timerId);
    }

    Default();
}

// WM_CLOSE (the user clicked X, or the game asked the kit to go): tells the game to drop the kit.
// It sends the CAOS script "inst,app: quit <n>,endm": INST makes the script run to the end in one go,
// APP: QUIT <n> makes the game close kit slot n (CloseApplet: release its OLE link to the kit, count
// one open kit fewer); n is the slot number the game gave in event 1 / 3 (7 for the Injector). Without
// a link it just quits the program.
// 0x00409310
void CPropSheet::OnClose()
{
    OnShutdown();
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        char macro[96];
        // REVIEW-BUG R-INJ-02: when the GAME closes the kit (its toolbar button: CloseApplet(7) releases the
        // kit's CToolOLE), MFC normally destroys this window at once (AfxOleUnlockApp, last OLE object gone)
        // and the WM_CLOSE that OnFinalRelease posted is lost. But if the window is disabled at that moment
        // (a message box or the Open File dialog is showing), it survives, the WM_CLOSE arrives here later
        // and APP: QUIT 7 is sent for a slot the game has already closed: CloseApplet runs twice and the
        // game's open-kit counter drops by two, loosening its "at most 4 kits open" limit.
        wsprintf(macro, "inst,app: quit %d,endm", m_quitCode);
        SendMacro(macro);
    } else {
        WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
    }
    CPropertySheet::OnClose();
}

// Called when the sheet window is first created: resets the pause flags, puts the window where it was
// last time (default 256, 128; kept on screen at the right / bottom), restores "On Top" and the last tab
// and starts a 90 ms timer meant to drive the sound manager.
// 0x00409390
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
    // At this point only the cover page exists (the injector page is added later from a timer), so a
    // saved tab number 1 is out of range and the cover page is shown anyway.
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
    // REVIEW-BUG R-INJ-01: m_timerId is never initialised (the sheet is allocated with new, so it holds
    // heap garbage), and the post-increment means SetTimer gets the OLD value while OnTimer compares with
    // the NEW one. The ids never match, so g_soundManager->Update() never runs. The Injector only plays one
    // looping tune, which does not need Update, so nothing audible breaks; but should the garbage value be
    // 1, this timer is silently replaced by CInjectorSheet's start timer (also id 1).
    m_timer = ::SetTimer(m_hWnd, m_timerId++, 90, NULL);
    return FALSE;
}

// WM_PAINT: default painting only.
// 0x004094e0
void CPropSheet::OnPaint()
{
    Default();
}

// WM_TIMER: the 90 ms sound timer would call the sound manager's Update (see R-INJ-01: never matches).
// 0x004094f0
void CPropSheet::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId) {
        g_soundManager->Update();
    }
    Default();
}

// Opens the link to the game: connects to "SFC.OLE", allocates the 4 KB text buffer used for every
// script and reply, then asks which creature is selected and what it is called. Shows the hourglass.
// 0x00409520
BOOL CPropSheet::OpenLink()
{
    CWaitCursor wait;

    m_unlinked = 0;
    if (!Connect("SFC.OLE")) {
        return FALSE;
    }

    m_macro = 0;
    // A BSTR (OLE string) of 0x1000 = 4096 bytes. It is used as a plain 8-bit char buffer: the game reads
    // the script from it and writes replies into it.
    m_buffer = (char*)SysAllocStringByteLen(NULL, 0x1000);
    if (m_buffer == NULL) {
        return FALSE;
    }

    if (!m_skipSubject) {
        // REVIEW-BUG R-INJ-03: QuerySubject's result is ignored. If no creature is selected and the user presses
        // Cancel in the "There is no subject" box, QueryName still sends "dde: getb cnam", which makes the game
        // read the name of a NULL creature; the game catches the crash and shows "An exception was encountered
        // during a DDE (OnMacro) command. You are advised to exit Creatures now". If InitMacro itself failed,
        // m_macro is 0 and LoadScript hands the game a 0 holder handle, which the game uses without checking
        // (game R-GD-27) and crashes outright.
        QuerySubject();
        QueryName();
    }
    return TRUE;
}

// Asks the game which creature is selected, and keeps asking (Retry / Cancel box) while there is none.
// CAOS "dde: putv ownr" runs in a mode-1 holder (run now, reply with text): OWNR is the creature the
// script runs for, which the game sets to the selected creature; PUTV writes it as a number and a "|",
// and the game turns the last "|" into the string end. So the reply is the creature's address in
// decimal, or "0" when nothing is selected.
// 0x004095e0
BOOL CPropSheet::QuerySubject()
{
    char* reply = m_buffer;
    BOOL retry;
    do {
        // Mode 1 = "run the script at once and write its DDE replies into our buffer". Each round frees the
        // previous holder and creates a fresh one.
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
            // REVIEW-QUIRK R-INJ-04: the Object Injector never uses the selected creature (nor its name: the title is
            // a fixed string). It still asks for one because the game only enables the Injector's toolbar button
            // while a live creature is selected (game CMainFrame::OnUpdateApplet) and the kits share this code;
            // with no creature the user gets a pointless "There is no subject" nag.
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

// Reads the selected creature's name into m_name. CAOS "dde: getb cnam" makes the game reply with the
// name of TARG (the selected creature): its register string 1. Nothing in the Injector shows m_name.
// 0x00409670
void CPropSheet::QueryName()
{
    m_name.Empty();
    if (LoadScript(m_macro, "dde: getb cnam") && RequestReply(m_macro))
        m_name = (LPCSTR)m_reply;
}

// Reads the game's install folder from HKLM\Software\Gameware Development\Creatures 1\1.0 value
// "Main Directory" (default "C:\"); "" if the key cannot be opened.
// 0x004096c0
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

// Connects to the game's OLE automation object (progId "SFC.OLE"); shows an error box on failure (for
// example when Creatures.exe is not running and cannot be started by OLE).
// 0x004097b0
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

// Frees the old macro holder (if any) and asks the game for a new one in the given mode (0: start the
// script in the world, 1: run it at once and reply with text, 2: describe brain neurons). Returns the
// holder's handle (its address inside the game), or 0 on failure.
// 0x00409880
LONG CPropSheet::InitMacro(short mode, LONG macro)
{
    VARIANT macroVar;
    VARIANT modeVar;

    modeVar.iVal = mode;
    macroVar.vt = VT_I4;
    modeVar.vt = VT_I2;
    if (macro != 0) {
        macroVar.lVal = macro;
        // If the old holder is unknown to the game, no new one is made: the caller gets 0.
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar)) {
            return 0;
        }
    }
    if (!m_sfc.CreateMacro(&modeVar, &macroVar)) {
        return 0;
    }
    return macroVar.lVal;
}

// Gives a macro holder back to the game (0 = nothing to free).
// 0x00409900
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

// TRUE while the game is paused (as last reported by event 2 / 9).
// 0x00409950
BOOL CPropSheet::IsPaused()
{
    return m_paused;
}

// EnableAutoPause(FALSE) makes WindowProc ignore the next window activation (used when un-minimising).
// 0x00409960
void CPropSheet::EnableAutoPause(BOOL enable)
{
    m_ignoreActivate = !enable;
}

// Copies a CAOS script into the shared buffer and gives it to a macro holder (OLE method 5). The
// script is only stored; RequestReply runs it.
// 0x00409980
BOOL CPropSheet::LoadScript(LONG macro, LPCSTR text)
{
    // REVIEW-BUG R-INJ-05: no length or NULL check. The buffer is 4 KB and is NULL if OpenLink's allocation
    // failed. The fixed scripts here are short, but SendMacro below copies scripts read from .cob object
    // files the same way: a single script longer than 4095 characters overruns the buffer on the heap.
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

// Sends a one-off CAOS script: a fresh mode-0 holder, ExecuteMacro (load the script and start it in
// the game world), then the holder is freed again. Freeing a holder kills its script, so only what
// runs at once survives: that is why every script sent this way starts with "inst" (run everything
// in one go). While closing, the holder is kept so APP: QUIT is not cut short.
// 0x00409a10
BOOL CPropSheet::SendMacro(LPCSTR script)
{
    LONG macro = InitMacro(0, 0);
    if (macro == 0) {
        return FALSE;
    }
    // (R-INJ-05: unchecked copy into the 4 KB buffer; the scripts come from .cob files the user picks.)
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
    if (!m_closing) {
        FreeMacro(macro);
    }
    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs the holder's stored script (OLE method 1) and lets the game write its reply text straight into
// m_buffer; m_reply then points at that text.
// 0x00409ad0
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

// The game's notification, forwarded by CToolOLE::Communicate. The 32-bit event code packs four bytes
// (the game's GetAppletEvent): byte 0 the event class, bytes 1..3 its data.
//   class 1: data[0] 3 = "you are open, in kit slot data[1]"; 4 = a data event.
//   class 2: data[0] 6 = another creature selected, 7 = the creature was renamed,
//            8 = no creature selected any more (or it died), 9 = the game paused / resumed.
// 0x00409b30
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

// Class-1 events: remembers the kit slot number (APP: QUIT in OnClose needs it), or passes data on.
// 0x00409b90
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

// Class-2 events: follow a newly selected creature, close the kit when the creature is gone, or
// toggle the paused state (music, title).
// 0x00409be0
BOOL CPropSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    switch (data[0]) {
    // another creature was selected: re-query it (falls through to the name query of case 7)
    case 6:
        if (m_unlinked != 0) {
            return FALSE;
        }
        OnNewSubject();
        QuerySubject();
        // fall through
    case 7:
        QueryName();
        ShowTitle();
        return TRUE;
    // REVIEW-QUIRK R-INJ-06: the Injector closes itself whenever the selected creature dies or nothing is
    // selected any more, although injecting objects has nothing to do with a creature. This mirrors the
    // game, which only lets the Injector be opened with a live creature selected, but it means killing or
    // deselecting a norn throws the user out of the kit (without saving anything beyond what OnDestroy
    // writes back).
    case 8:
        ::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
        return TRUE;
    case 9:
        break;
    default:
        return TRUE;
    }

    // While the window has paused itself (see WindowProc), the game's pause toggle is ignored entirely.
    if (m_autoPaused != 0) {
        return TRUE;
    }
    // REVIEW-BUG R-INJ-07: while the window is minimised the music calls (OnPause / OnResume) are skipped but
    // m_paused still flips. Game paused while the kit is open and resumed while it is minimised: the tune
    // was stopped and is never restarted. The other way round (paused while minimised, resumed while
    // open) PlayMusic is called with the old tune still looping; it only does no harm because the 64 KB
    // sound cache cannot hold both tunes, so the new Play quietly fails.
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

// Every window message passes here first. Implements an "auto pause": when the window becomes the
// active window (not by a mouse click) it calls the pause hooks and shows the paused title; the first
// click, mouse move or menu use resumes. In the Injector these hooks only flip a flag and the paused
// title equals the normal one (string 0x67 is missing), so the whole mechanism has no visible effect.
// 0x00409d00
LRESULT CPropSheet::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (!::IsIconic(m_hWnd) && !m_paused) {
        // REVIEW-QUIRK R-INJ-08: it is activation (Alt+Tab or another program activating the kit), not
        // deactivation, that "pauses"; a click activation (WA_CLICKACTIVE) un-pauses at once. Also
        // WM_CONTEXTMENU is tested twice below. Invisible in the Injector (see the function comment).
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

// WM_SHOWWINDOW: default handling only.
// 0x00409e00
void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CPropertySheet::OnShowWindow(bShow, nStatus);
}
