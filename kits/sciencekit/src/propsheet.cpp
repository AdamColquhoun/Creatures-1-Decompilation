// ---- Overview (plain English) ----
// Implementation of the kit main window base class CPropSheet (see
// propsheet.h). The important parts for understanding the Science Kit:
//  - Connect / InitMacro / LoadScript / RequestReply / SendMacro: the client
//    side of the conversation with the game. A "macro" is a script runner the
//    game creates on request; the kit fills it with CAOS text such as
//    "dde: putv ownr" and asks the game to run it. Replies come back as text
//    in a shared 4 KB buffer, usually numbers each followed by '|'.
//  - OnCommunicate / OnEvent1 / OnEvent2: notifications from the game
//    (selected creature changed, name changed, close, pause).
//  - WindowProc / OnEvent2 case 9: automatic pausing when the kit loses focus
//    or is minimised, and resuming when the user comes back.
//  - OnInitDialog / OnDestroy: restore / save window position, "On Top" and
//    the active tab in the registry.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") main window base CPropSheet (reconstruction; queues 9 CPropSheet A
// 0x0040b0a0..0x0040b50f + 0x004081e0..0x004081ff, 10 CPropSheet B 0x0040b510..0x0040bb3f, 11 CPropSheet C 0x0040bb40..0x0040c36f,
// queue groups 9-11 prep 2026-12-13; all three in this one file). Class declaration: src/propsheet.h. Generated with
// refs/propsheet/ref.cpp from one table by archive/match/port_g9_11.py: Health Kit's reference (applets/healthkit
// refs/propsheet/ref.cpp, read-only; there Owner's Kit's 38 members, Funeral Kit's SkipSubjectQuery, Owner's Kit's
// CCertificatePage::DecodeMoniker text, Health Kit's UINT-caption constructor and NEW CheckPrivileges) cut to the 40 members this
// program has (no UINT-caption constructor, no SkipSubjectQuery), bodies verbatim, every address re-keyed
// (archive/match/rekey_g9_11.py); every member identical (masked) to this program's bytes, to Health Kit's and to Owner's Kit's
// (archive/logs/verify-ported-g9-11.log, problems 0).
// IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet) and its message map written out (MFC 4.0, _AFXDLL). OnEventData 0x004081e0 and OnSpare
// 0x004081f0 (header-inline empty virtuals in the original source) are emitted in CScienceSheet's file here (queue 13's span; slots
// +0xe0 / +0xf0 of both CPropSheet's vtable 0x00413240 and CScienceSheet's 0x00412a30, so CPropSheet's own bodies; hooked in queue 9).
// Compiler-generated or inline MFC code, not reconstructed as source: 0x0040b0a0 _GetBaseClass and 0x0040b0e0 _GetBaseMessageMap (the
// static functions below), 0x0040b0b0 / 0x0040b0c0 the AFX_CLASSINIT initializer (static object 0x0041697c), 0x0040b170 the scalar
// deleting destructor, 0x0040b190 SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch, through the jump
// 0x0040c360), the COleException destructor of Connect's local exception 0x0040c310 (scalar deleting 0x0040c2a0), the inline
// ~CWaitCursor 0x0040c290 OpenLink's funclet calls (in this file's span), and the EH funclets 0x0040b1d1, 0x0040b295 .. 0x0040b2f3
// (constructor), 0x0040b375 .. 0x0040b3c5 (destructor), 0x0040b4a8 (Init's temporary CString), 0x0040b928 (OpenLink's CWaitCursor),
// 0x0040bb2e (CheckPrivileges' CRegistryHandler), 0x0040bc01 / 0x0040bc1a (GetMainDirectory), 0x0040bcd9 / 0x0040bceb (Connect),
// 0x0040c2ff, 0x0040c357.
// Outside this file's span (library of other queues): the vtable's inline CWnd copies +0x88 / +0x8c / +0x90 0x00401af0 / 0x00401b00 /
// 0x00401b10 and the CObject copies +0x08 / +0x0c / +0x10 0x00401aa0 / 0x00401ac0 / 0x00401ad0 (CScannerPage's file, queue 16) and the
// inline ~CException 0x004056a0 (scalar deleting 0x004056f0) that Connect's funclet / ~COleException call (CMonitorPage's file, queue
// 23).
// ORIGINAL QUIRKs (tagged below; Owner's Kit's): m_timerId +0x21c is never initialised by this class (OnInitDialog passes it to
// SetTimer and post-increments it, OnTimer compares it, OnDestroy kills it: an uninitialised read, modelled by the scenarios' tid,
// default 0x10); m_skipSubject +0x210 is never set in this program (no SkipSubjectQuery here; CreateSheet clears it: OpenLink always
// queries the subject); OnInitDialog clamps the saved position only from above (OnDestroy clamps both ways); OnDestroy frees m_buffer
// without clearing it; WindowProc tests WM_CONTEXTMENU twice. ORIGINAL BUG (Owner's Kit's): DecodeMoniker's "%lx" target is
// uninitialised and sscanf's result is ignored (modelled as 0x5a; its one caller here, CChromosonePage 0x00410130, queue 26, passes
// the sheet's m_reply text). CheckPrivileges: none (its buffer is always written: Open succeeded, so GetString writes the value or the
// default); its one caller, CInjectPage 0x0040a460 (queue 18), asks for "Cheese".
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "propsheet.h"
#include "soundmanager.h"

// RE_CLASS(CPropSheet)
// RE_HOOK(GetRuntimeClass, 0x0040b0d0)
// RE_HOOK(GetMessageMap, 0x0040b0f0)
// RE_HOOK(ShowTitle, 0x0040b100)
// RE_HOOK(ShowPausedTitle, 0x0040b110)
// RE_HOOK(OnNewSubject, 0x0040b120)
// RE_HOOK(OnShutdown, 0x0040b130)
// RE_HOOK(OnEventData, 0x004081e0)
// RE_HOOK(OnPauseChange, 0x0040b140)
// RE_HOOK(OnResume, 0x0040b150)
// RE_HOOK(OnPause, 0x0040b160)
// RE_HOOK(OnSpare, 0x004081f0)
// RE_HOOK(CPropSheet, 0x0040b1e0)
// RE_HOOK(~CPropSheet, 0x0040b300)
// RE_HOOK(Init, 0x0040b3d0)
// RE_HOOK(CreateSheet, 0x0040b4b0)
// RE_HOOK(OnCreate, 0x0040b510)
// RE_HOOK(OnDestroy, 0x0040b560)
// RE_HOOK(OnClose, 0x0040b660)
// RE_HOOK(OnInitDialog, 0x0040b6e0)
// RE_HOOK(OnPaint, 0x0040b830)
// RE_HOOK(OnTimer, 0x0040b840)
// RE_HOOK(OpenLink, 0x0040b870)
// RE_HOOK(QuerySubject, 0x0040b930)
// RE_HOOK(QueryName, 0x0040b9c0)
// RE_HOOK(DecodeMoniker, 0x0040ba10)
// RE_HOOK(CheckPrivileges, 0x0040ba50)
// RE_HOOK(GetMainDirectory, 0x0040bb40)
// RE_HOOK(Connect, 0x0040bc30)
// RE_HOOK(InitMacro, 0x0040bd00)
// RE_HOOK(FreeMacro, 0x0040bd80)
// RE_HOOK(IsPaused, 0x0040bdd0)
// RE_HOOK(EnableAutoPause, 0x0040bde0)
// RE_HOOK(LoadScript, 0x0040be00)
// RE_HOOK(SendMacro, 0x0040be90)
// RE_HOOK(RequestReply, 0x0040bf50)
// RE_HOOK(OnCommunicate, 0x0040bfb0)
// RE_HOOK(OnEvent1, 0x0040c010)
// RE_HOOK(OnEvent2, 0x0040c060)
// RE_HOOK(WindowProc, 0x0040c180)
// RE_HOOK(OnShowWindow, 0x0040c280)

// MFC run-time type plumbing: CPropSheet's base class is CPropertySheet.
static CRuntimeClass* __stdcall CPropSheet_GetBaseClass()  // 0x0040b0a0
{
    return RUNTIME_CLASS(CPropertySheet);  // MFC40 data ordinal 1663
}

const CRuntimeClass CPropSheet::classCPropSheet = {
    "CPropSheet", sizeof(CPropSheet), 0xFFFF, NULL, &CPropSheet_GetBaseClass, NULL};  // 0x00416598 ("CPropSheet" 0x00416588)
static const AFX_CLASSINIT _init_CPropSheet(RUNTIME_CLASS(CPropSheet));  // 0x0041697c

// Messages not handled here go on to CPropertySheet's table.
static const AFX_MSGMAP* __stdcall CPropSheet_GetBaseMessageMap()  // 0x0040b0e0
{
    return &CPropertySheet::messageMap;  // MFC40 data ordinal 3746
}

// Window messages handled by this class: create, destroy, paint, timer, close
// and show.
// message map 0x00413190 (entries 0x00413198): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_CLOSE, ON_WM_SHOWWINDOW
static const AFX_MSGMAP_ENTRY CPropSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPropSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPropSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnClose},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CPropSheet::OnShowWindow},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPropSheet::messageMap = {&CPropSheet_GetBaseMessageMap, CPropSheet_messageEntries};

// Returns CPropSheet's run-time class record (MFC boilerplate).
// 0x0040b0d0
CRuntimeClass* CPropSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPropSheet::classCPropSheet;
}

// Returns CPropSheet's message table (MFC boilerplate).
// 0x0040b0f0
const AFX_MSGMAP* CPropSheet::GetMessageMap() const
{
    return &CPropSheet::messageMap;
}

// Empty hook: the derived sheet sets the normal window title here.
// 0x0040b100
void CPropSheet::ShowTitle()
{
}

// Empty hook: the derived sheet sets the "paused" window title here.
// 0x0040b110
void CPropSheet::ShowPausedTitle()
{
}

// Empty hook: called when the game says another creature has been selected.
// 0x0040b120
void CPropSheet::OnNewSubject()
{
}

// Empty hook: called when the window is about to close, to stop page timers.
// 0x0040b130
void CPropSheet::OnShutdown()
{
}

// Empty hook for game event 1/4 (extra data from the game); unused in this kit.
// 0x004081e0
void CPropSheet::OnEventData(VARIANT* argument)
{
}

// Empty hook: called whenever the kit switches between paused and running.
// 0x0040b140
void CPropSheet::OnPauseChange()
{
}

// Empty hook: called when the game un-pauses the kit (CScienceSheet restarts its music).
// 0x0040b150
void CPropSheet::OnResume()
{
}

// Empty hook: called when the game pauses the kit (CScienceSheet stops its music).
// 0x0040b160
void CPropSheet::OnPause()
{
}

// Empty spare hook, never called.
// 0x004081f0
void CPropSheet::OnSpare()
{
}

// Constructor: builds the MFC property sheet with the given title and runs Init.
// 0x0040b1e0
CPropSheet::CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Destructor: nothing to do; members clean themselves up.
// 0x0040b300
CPropSheet::~CPropSheet()
{
}

// Common set-up: makes the game folder the current directory (so data files
// such as chemicals.str and the sound files can be opened by bare name), gives
// the window its icon (resource 128) and resets the state fields.
// 0x0040b3d0
void CPropSheet::Init(CFont* font)
{
    if (!SetCurrentDirectory(GetMainDirectory())) {
        AfxMessageBox("Unable to locate Creatures directory.\nUsing current directory instead\n", MB_OK, 0);
    }
    m_psh.dwFlags |= PSH_USEHICON;
    m_psh.hIcon = AfxGetApp()->LoadIcon(128);
    m_onTop = FALSE;
    m_buffer = NULL;
    m_quitCode = 0;
    m_unlinked = 1;
    m_font = font;
    m_name.Empty();
}

// Adds the cover page (showing the given bitmap file) and creates the window as
// a modeless pop-up with a title bar, system menu and minimise box. Returns
// FALSE if the cover page could not be set up or the window not created.
// 0x0040b4b0
BOOL CPropSheet::CreateSheet(LPCSTR text)
{
    if (!m_coverPage.Setup(this, NULL, text, m_font))
        return FALSE;
    AddPage(&m_coverPage);
    m_skipSubject = FALSE;
    return Create(NULL, WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, WS_EX_DLGMODALFRAME);
}

// WM_CREATE: lets the default handler create the window, then gives it the kit font.
// 0x0040b510
int CPropSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1)
        return -1;
    ::SendMessageA(m_hWnd, WM_SETFONT, (WPARAM)(m_font ? m_font->m_hObject : 0), 0);
    m_closing = FALSE;
    return 0;
}

// WM_DESTROY: tells the pages to stop, drops the OLE link to the game, saves the
// window position (kept fully on screen), "On Top" and the current tab in the
// registry, frees the shared text buffer and kills the sound timer.
// 0x0040b560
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
    // Saved to the kit's registry key (HKEY_CURRENT_USER side, FALSE).
    m_registry.SetPoint(FALSE, "Location", &pos);
    m_registry.SetInt(FALSE, "On Top", m_onTop);
    m_registry.SetInt(FALSE, "Page", GetActiveIndex());
    m_name.Empty();
    SysFreeString((BSTR)m_buffer);
    if (m_timerId != 0) {
        KillTimer(m_timerId);
    }
    Default();
}

// WM_CLOSE: stops the pages, then asks the game to close this kit. The CAOS
// "inst,app: quit N,endm" means: run instantly ("inst"), APP: QUIT closes kit
// applet number N (the game's CloseApplet), end of macro. N is the number the
// game gave us earlier (event 1/3). Without a link to the game, the kit just
// quits itself (0xE141 is MFC's ID_APP_EXIT command).
// 0x0040b660
void CPropSheet::OnClose()
{
    OnShutdown();
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        char macro[96];
        wsprintf(macro, "inst,app: quit %d,endm", (UINT)(BYTE)m_quitCode);
        SendMacro(macro);
    } else {
        WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, 0xE141, 0);
    }
    CPropertySheet::OnClose();
}

// Called once the dialog exists: clears the pause flags, restores the saved
// window position (default 256,128), the "On Top" setting and the last open
// tab from the registry, then starts the 90 ms timer that keeps sounds going.
// 0x0040b6e0
BOOL CPropSheet::OnInitDialog()
{
    CPropertySheet::OnInitDialog();

    m_activatePaused = FALSE;
    m_ignoreActivate = FALSE;
    m_paused = FALSE;
    m_autoPaused = FALSE;

    RECT rect;
    GetWindowRect(&rect);
    int maxX = GetSystemMetrics(SM_CXFULLSCREEN) - rect.right + rect.left;
    int maxY = GetSystemMetrics(SM_CYFULLSCREEN) - rect.bottom + rect.top;

    POINT pos;
    POINT def;
    def.x = 0x100;
    def.y = 0x80;
    m_registry.GetPoint(FALSE, "Location", &pos, &def);
    m_registry.GetInt(FALSE, "On Top", &m_onTop, m_onTop);

    int page = 0;
    m_registry.GetInt(FALSE, "Page", &page, 0);
    SetActivePage(page);

    const CWnd* after;
    if (m_onTop == 0)
        after = &wndNoTopMost;
    else
        after = &wndTopMost;

    // Keep the window from starting off the right / bottom edge of the screen
    // (only these two edges are checked: see the ORIGINAL QUIRK in the header).
    if (maxX < pos.x)
        pos.x = maxX;
    if (maxY < pos.y)
        pos.y = maxY;

    SetWindowPos(after, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);

    // 90 ms timer; its id comes from m_timerId, which nobody set (see header QUIRK).
    m_timer = SetTimer(m_timerId++, 90, NULL);
    return FALSE;
}

// WM_PAINT: just the default property sheet painting.
// 0x0040b830
void CPropSheet::OnPaint()
{
    CPropertySheet::OnPaint();
}

// WM_TIMER: the housekeeping timer lets the sound manager refresh its sounds
// (restart loops, free finished ones). Other timers go to the default handler.
// 0x0040b840
void CPropSheet::OnTimer(UINT nIDEvent)
{
    if (m_timerId == nIDEvent) {
        g_soundManager->Update();
    }
    Default();
}

// Opens the line to the game: creates the game's SFC.OLE object, allocates the
// 4 KB shared text buffer, then asks which creature is selected and its name.
// Shows an hourglass cursor meanwhile. FALSE if the game cannot be reached.
// 0x0040b870
BOOL CPropSheet::OpenLink()
{
    CWaitCursor wait;
    m_unlinked = 0;
    if (!Connect("SFC.OLE"))
        return FALSE;
    m_macro = 0;
    // A BSTR (OLE string) is used as a plain 4096-byte char buffer, because the
    // game reads and writes it as 8-bit text.
    m_buffer = (char*)SysAllocStringByteLen(NULL, 0x1000);
    if (m_buffer == NULL)
        return FALSE;
    // REVIEW-QUIRK R-SCI-01: QuerySubject's result is ignored. If there is no
    // selected creature and the user presses Cancel in the "There is no subject"
    // box, the link still counts as open and all pages are set up anyway, with no
    // creature to look at.
    if (!m_skipSubject) {
        QuerySubject();
        QueryName();
    }
    return TRUE;
}

// Makes sure a creature is selected in the game. Sends "dde: putv ownr": in a
// script run by a kit, OWNR is the creature currently selected in the game, and
// PUTV writes a value as text followed by '|'. OWNR is an object pointer, so
// the reply is "0|" when nothing is selected, otherwise some big number.
// Asks the user to retry until there is one, or returns FALSE on Cancel.
// 0x0040b930
BOOL CPropSheet::QuerySubject()
{
    char* reply = m_buffer;
    BOOL retry;
    do {
        // Mode 1 = "run the script at once and write its reply into our buffer". The
        // old macro (if any) is destroyed and a new one created each time round.
        m_macro = InitMacro(1, m_macro);
        if (m_macro == 0)
            return FALSE;
        if (!LoadScript(m_macro, "dde: putv ownr"))
            return FALSE;
        if (!RequestReply(m_macro))
            return FALSE;
        // The game wrote the reply into m_buffer, which "reply" points at.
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

// Fetches the selected creature's name into m_name: "dde: getb cnam" makes the
// game copy the creature's name (its register string 1) into the reply buffer.
// 0x0040b9c0
void CPropSheet::QueryName()
{
    m_name.Empty();
    if (LoadScript(m_macro, "dde: getb cnam") && RequestReply(m_macro))
        m_name = (LPCSTR)m_reply;
}

// Converts the hexadecimal text of a creature "moniker" (its unique 4-letter
// id, which the game sends as a number in hex, e.g. "6b6c6d6e") back into the
// four letters plus a terminating 0. The lowest byte becomes the first letter.
// 0x0040ba10
void CPropSheet::DecodeMoniker(LPCSTR hex, char* moniker)
{
    // ORIGINAL BUG: the binary leaves value uninitialised and ignores sscanf's result;
    // 0x5a models the stack garbage the behaviour harness sees.
    DWORD value = 0x5a;
    sscanf(hex, "%lx", &value);
    int n = 4;
    do {
        *moniker++ = (char)value;
        value >>= 8;
    } while (--n);
    *moniker = 0;
}

// Returns TRUE if the "Privileges" value in the game's registry key equals the
// given text (default "User"). The Inject page uses this to unlock extra
// features only for level "Cheese" (a hidden cheat setting).
// 0x0040ba50
BOOL CPropSheet::CheckPrivileges(LPCSTR level)
{
    CRegistryHandler registry;
    BOOL result;
    int cmp;
    BYTE value[96];
    const BYTE* a;
    const BYTE* b;
    BYTE c;
    BOOL less;

    if (!registry.Open("Gameware Development", "Creatures 1", "1.0")) {
        result = FALSE;
    } else {
        registry.GetString(FALSE, "Privileges", (char*)value, sizeof(value), "User");

        // This loop is the compiler's inlined strcmp(level, value), comparing two
        // bytes per round; cmp ends up -1, 0 or +1.
        a = (const BYTE*)level;
        b = value;
        do {
            c = a[0];
            less = c < b[0];
            if (c != b[0]) {
            differ:
                cmp = (1 - (UINT)less) - (UINT)(less != 0);
                goto done;
            }
            if (c == 0)
                break;
            c = a[1];
            less = c < b[1];
            if (c != b[1])
                goto differ;
            a += 2;
            b += 2;
        } while (c != 0);
        cmp = 0;
    done:
        result = (cmp == 0);
    }
    return result;
}

// Reads the game's installation folder ("Main Directory") from the registry
// (HKEY_LOCAL_MACHINE side, TRUE), default "C:\". Returns "" if the game's key
// does not exist.
// 0x0040bb40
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

// Asks OLE to start / attach to the object named progId (always "SFC.OLE": the
// running Creatures.exe). Shows an error message box if that fails.
// 0x0040bc30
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

// Gets a fresh macro (script runner) from the game. mode selects how the game
// treats requests on it: 0 run the script in the world, 1 run it at once and
// return its text output, 2 ask the creature's brain for neuron data. If
// "macro" is an old handle it is destroyed first. Returns the new handle, or 0.
// 0x0040bd00
LONG CPropSheet::InitMacro(short mode, LONG macro)
{
    VARIANT modeVar;
    VARIANT macroVar;

    modeVar.iVal = mode;
    macroVar.vt = VT_I4;
    modeVar.vt = VT_I2;
    // REVIEW-QUIRK R-SCI-02: if destroying the old macro fails, 0 is returned and
    // the caller overwrites its handle with 0, so the old macro (if it still
    // exists in the game) is forgotten and only freed when the link closes.
    if (macro != 0) {
        macroVar.lVal = macro;
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar))
            return 0;
    }
    if (!m_sfc.CreateMacro(&modeVar, &macroVar))
        return 0;
    return macroVar.lVal;
}

// Tells the game to delete a macro. A 0 handle is simply ignored.
// 0x0040bd80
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

// TRUE while the game has paused this kit.
// 0x0040bdd0
BOOL CPropSheet::IsPaused()
{
    return m_paused;
}

// EnableAutoPause(FALSE) makes the kit ignore the next activation instead of
// auto-pausing on it; TRUE clears that.
// 0x0040bde0
void CPropSheet::EnableAutoPause(BOOL enable)
{
    m_ignoreActivate = !enable;
}

// Copies a CAOS script into the shared buffer and hands it to macro "macro" in
// the game (no reply yet: RequestReply runs it). No length check: scripts must
// fit the 4 KB buffer, which all of the kit's short scripts do.
// 0x0040be00
BOOL CPropSheet::LoadScript(LONG macro, LPCSTR text)
{
    VARIANT macroVar;   // local_10
    VARIANT scriptVar;  // local_20

    // m_buffer: char* at this+0x22c; the inlined strlen + rep movs copy is strcpy
    strcpy(m_buffer, text);

    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    macroVar.lVal = macro;
    scriptVar.vt = VT_BSTR;

    // m_sfc: SfcDispatch at this+0x8c
    if (!m_sfc.LoadMacro(&macroVar, &scriptVar))
        return FALSE;

    // m_reply: BSTR at this+0x230
    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs a one-off script in the game: creates a mode-0 macro (the game just runs
// the script), sends the text and runs it, then deletes the macro again, except
// while closing: then the macro is left alive, because the script being run
// ("app: quit") makes the game close this kit and its connection anyway.
// 0x0040be90
BOOL CPropSheet::SendMacro(LPCSTR script)
{
    char cVar1;
    LONG macro;
    BOOL result;
    UINT uVar3;
    UINT uVar4;
    const char* pcVar5;
    char* pcVar6;
    VARIANT macroVar;
    VARIANT scriptVar;

    macro = InitMacro(0, 0);
    if (macro == 0)
        return FALSE;

    // The two loops below are the compiler's inlined strcpy(m_buffer, script):
    // first find the length (counting down from 0xffffffff), then copy 4 bytes at a
    // time and finally the 0-3 leftover bytes.
    uVar3 = 0xffffffff;
    do {
        pcVar5 = script;
        if (uVar3 == 0)
            break;
        uVar3 = uVar3 - 1;
        pcVar5 = script + 1;
        cVar1 = *script;
        script = pcVar5;
    } while (cVar1 != '\0');

    uVar3 = ~uVar3;
    pcVar5 = pcVar5 - uVar3;
    pcVar6 = m_buffer;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(DWORD*)pcVar6 = *(const DWORD*)pcVar5;
        pcVar5 = pcVar5 + 4;
        pcVar6 = pcVar6 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *pcVar6 = *pcVar5;
        pcVar5 = pcVar5 + 1;
        pcVar6 = pcVar6 + 1;
    }

    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    scriptVar.vt = VT_BSTR;
    macroVar.lVal = macro;

    result = m_sfc.ExecuteMacro(&macroVar, &scriptVar);
    if (result == 0) {
        FreeMacro(macro);
        return FALSE;
    }

    if (m_closing == 0)
        FreeMacro(macro);

    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs the script previously loaded into "macro" and receives its reply: the
// game writes the reply text straight into m_buffer (which we pass as the
// request string). TRUE on success.
// 0x0040bf50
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

// Entry point for notifications from the game (via CToolOLE::Communicate). The
// event code is a 32-bit number; its lowest byte is the event group (1 or 2)
// and the next bytes are passed on as data[0], data[1], data[2].
// 0x0040bfb0
BOOL CPropSheet::OnCommunicate(VARIANT* event, VARIANT* argument)
{
    LONG code = event->lVal;
    // Looks at the number byte by byte (x86 is little-endian: data[0] is the lowest byte).
    BYTE* data = (BYTE*)&code;
    UINT c = code & 0xff;

    if (c == 1)
        return OnEvent1(data + 1, argument);
    if (c == 2)
        return OnEvent2(data + 1, argument);
    return TRUE;
}

// Event group 1: data[0] = 3 sets the number to send with "app: quit"; 4
// passes extra data on to OnEventData (unused here).
// 0x0040c010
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

// Event group 2: 6 = another creature was selected (re-query it and its name),
// 7 = the creature's name changed, 8 = close the kit, 9 = the game toggled
// pause. While minimised, pausing only changes the flag and the title.
// 0x0040c060
BOOL CPropSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    switch (data[0]) {
    case 6:
        // Before the link is open we cannot query anything: refuse.
        if (m_unlinked != 0)
            return FALSE;
        OnNewSubject();
        // Result ignored: with no subject selected the pages just show nothing.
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

// Every window message passes through here first. When the kit is neither paused
// nor minimised: if the window is activated WITHOUT the mouse (WA_ACTIVE: by the
// keyboard, Alt+Tab, or by a program bringing it forward), the pages are paused
// and the "paused" title is shown; the first click, mouse move, right-click or
// system command on the window then resumes them.
// REVIEW-QUIRK R-SCI-03: so activating the kit by keyboard freezes its displays
// until the mouse touches it, while losing the focus (WA_INACTIVE) pauses
// nothing. Odd, but it is how the original behaves.
// 0x0040c180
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

// WM_SHOWWINDOW: default handling only.
// 0x0040c280
void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus)
{
    Default();
}
