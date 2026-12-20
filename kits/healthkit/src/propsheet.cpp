// ---- Overview (plain English) ----
// The main window base of the Health Kit and its link to the running game. The important parts:
//   OpenLink / Connect      connect to the game's "SFC.OLE" automation object;
//   InitMacro / FreeMacro   create / free a game-side "macro holder" (a private CAOS script runner);
//   LoadScript, RequestReply, SendMacro
//                           give a holder a CAOS script, run it and read its text reply, or send a
//                           one-off script; all of them pass text through the 4 KB buffer m_buffer;
//   QuerySubject / QueryName
//                           find out which creature is selected in the game, and its name;
//   OnCommunicate           the game's notifications (creature changed / renamed / gone, pause);
//   OnClose                 sends "app: quit <slot>" so the game drops its link to the kit;
//   OnInitDialog / OnDestroy restore / save the window position, "On Top" and the last tab.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") main window base CPropSheet (reconstruction; queues 13 CPropSheet A 0x00406d80..0x0040732f,
// 14 CPropSheet B 0x00407330..0x0040796f, 15 CPropSheet C 0x00407970..0x0040819f, queue groups 13-15 prep 2026-12-12; all three in this
// one file). Class declaration: src/propsheet.h. Generated with refs/propsheet/ref.cpp from one table by archive/match/gen_propsheet_g13_15.py.
// Owner's Kit's 38 members (applets/ownerskit refs/propsheet/ref.cpp, read-only, its FINAL version; = Breeder's Kit's), Funeral Kit's
// SkipSubjectQuery (applets/funeralkit refs/propsheet/ref.cpp, read-only) and Owner's Kit's CCertificatePage::DecodeMoniker (applets/ownerskit
// refs/certificatepage/ref.cpp; here a CPropSheet member in this file) copied verbatim; all 40 identical (masked) to this program's bytes
// (archive/match/verify_ported_g13_15.py, archive/logs/verify-ported-g13-15.log, problems 0). Health Kit's own: the UINT-caption constructor
// 0x00406de0 (byte for byte the LPCSTR constructor 0x00407000 with its 7 funclets, but the base call MFC40 446 CPropertySheet(UINT, CWnd*,
// UINT), INFERRED, for 447; same log) and NEW CheckPrivileges 0x00407880 (invented name; same log, section 3, read end to end).
// IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet) and its message map written out (MFC 4.0, _AFXDLL). OnEventData 0x00406f40 and OnSpare
// 0x00406f80 (header-inline empty virtuals in the original source) are emitted in this file's span.
// Compiler-generated or inline MFC code, not reconstructed as source: 0x00406d80 _GetBaseClass and 0x00406dc0 _GetBaseMessageMap (the
// static functions below), 0x00406d90 / 0x00406da0 the AFX_CLASSINIT initializer (static object 0x0041691c), 0x00406f90 the scalar
// deleting destructor, 0x00406fb0 SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch, through the jump
// 0x00408190), the COleException destructor of Connect's local exception 0x00408140 (scalar deleting 0x004080d0), the inline ~CWaitCursor
// 0x004080c0 OpenLink's funclet calls (in this file's span, as in Breeder's Kit), and the EH funclets 0x00406e95 .. 0x00406ef3 (UINT
// constructor), 0x00406ff1, 0x004070b5 .. 0x00407113 (constructor), 0x00407195 .. 0x004071e5 (destructor), 0x004072c8 (Init's temporary
// CString), 0x00407758 (OpenLink's CWaitCursor), 0x0040795e (CheckPrivileges' CRegistryHandler), 0x00407a31 / 0x00407a4a
// (GetMainDirectory), 0x00407b09 / 0x00407b1b (Connect), 0x0040812f, 0x00408187.
// Outside this file's span (library of other queues): the vtable's inline CWnd copies +0x88 / +0x8c / +0x90 0x00401a20 / 0x00401a30 /
// 0x00401a40 (CCoverPage's file, queue 11), the CObject copies +0x08 / +0x0c / +0x10 0x004013a0 / 0x004013c0 / 0x004013d0 (CDIBPal's file,
// queue 7) and the inline ~CException 0x004040a0 (scalar deleting 0x004040f0) that Connect's funclet / ~COleException call (CStatePage's
// file, queue 23).
// ORIGINAL QUIRKs (tagged below; Owner's Kit's): m_timerId +0x21c is never initialised by this class (OnInitDialog passes it to SetTimer and
// post-increments it, OnTimer compares it, OnDestroy kills it: an uninitialised read, modelled by the scenarios' tid, default 0x10);
// m_skipSubject +0x210 is never set in this program (SkipSubjectQuery is unreferenced: OpenLink always queries the subject); OnInitDialog
// clamps the saved position only from above (OnDestroy clamps both ways); OnDestroy frees m_buffer without clearing it; WindowProc tests
// WM_CONTEXTMENU twice. ORIGINAL BUG (Owner's Kit's): DecodeMoniker's "%lx" target is uninitialised and sscanf's result is ignored
// (modelled as 0x5a). CheckPrivileges: none (its buffer is always written: Open succeeded, so GetString writes the value or the default).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "propsheet.h"
#include "soundmanager.h"

// RE_CLASS(CPropSheet)
// RE_HOOK(GetRuntimeClass, 0x00406db0)
// RE_HOOK(GetMessageMap, 0x00406dd0)
// RE_HOOK(CPropSheet, 0x00406de0)
// RE_HOOK(ShowTitle, 0x00406f00)
// RE_HOOK(ShowPausedTitle, 0x00406f10)
// RE_HOOK(OnNewSubject, 0x00406f20)
// RE_HOOK(OnShutdown, 0x00406f30)
// RE_HOOK(OnEventData, 0x00406f40)
// RE_HOOK(OnPauseChange, 0x00406f50)
// RE_HOOK(OnResume, 0x00406f60)
// RE_HOOK(OnPause, 0x00406f70)
// RE_HOOK(OnSpare, 0x00406f80)
// RE_HOOK(CPropSheet, 0x00407000)
// RE_HOOK(~CPropSheet, 0x00407120)
// RE_HOOK(Init, 0x004071f0)
// RE_HOOK(CreateSheet, 0x004072d0)
// RE_HOOK(OnCreate, 0x00407330)
// RE_HOOK(OnDestroy, 0x00407380)
// RE_HOOK(OnClose, 0x00407480)
// RE_HOOK(OnInitDialog, 0x00407500)
// RE_HOOK(SkipSubjectQuery, 0x00407650)
// RE_HOOK(OnPaint, 0x00407660)
// RE_HOOK(OnTimer, 0x00407670)
// RE_HOOK(OpenLink, 0x004076a0)
// RE_HOOK(QuerySubject, 0x00407760)
// RE_HOOK(QueryName, 0x004077f0)
// RE_HOOK(DecodeMoniker, 0x00407840)
// RE_HOOK(CheckPrivileges, 0x00407880)
// RE_HOOK(GetMainDirectory, 0x00407970)
// RE_HOOK(Connect, 0x00407a60)
// RE_HOOK(InitMacro, 0x00407b30)
// RE_HOOK(FreeMacro, 0x00407bb0)
// RE_HOOK(IsPaused, 0x00407c00)
// RE_HOOK(EnableAutoPause, 0x00407c10)
// RE_HOOK(LoadScript, 0x00407c30)
// RE_HOOK(SendMacro, 0x00407cc0)
// RE_HOOK(RequestReply, 0x00407d80)
// RE_HOOK(OnCommunicate, 0x00407de0)
// RE_HOOK(OnEvent1, 0x00407e40)
// RE_HOOK(OnEvent2, 0x00407e90)
// RE_HOOK(WindowProc, 0x00407fb0)
// RE_HOOK(OnShowWindow, 0x004080b0)

// MFC plumbing (what IMPLEMENT_DYNAMIC and BEGIN_MESSAGE_MAP would generate): the run-time type record
// and the message table below.
static CRuntimeClass* __stdcall CPropSheet_GetBaseClass()  // 0x00406d80
{
    return RUNTIME_CLASS(CPropertySheet);  // MFC40 data ordinal 1663
}

const CRuntimeClass CPropSheet::classCPropSheet = {
    "CPropSheet", sizeof(CPropSheet), 0xFFFF, NULL, &CPropSheet_GetBaseClass, NULL};  // 0x004162d8 ("CPropSheet" 0x004162cc)
static const AFX_CLASSINIT _init_CPropSheet(RUNTIME_CLASS(CPropSheet));  // 0x0041691c

static const AFX_MSGMAP* __stdcall CPropSheet_GetBaseMessageMap()  // 0x00406dc0
{
    return &CPropertySheet::messageMap;  // MFC40 data ordinal 3746
}

// Window messages this class handles itself; everything else goes to CPropertySheet.
// message map 0x004129c8 (entries 0x004129d0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_CLOSE, ON_WM_SHOWWINDOW
static const AFX_MSGMAP_ENTRY CPropSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPropSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPropSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnClose},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CPropSheet::OnShowWindow},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPropSheet::messageMap = {&CPropSheet_GetBaseMessageMap, CPropSheet_messageEntries};

// MFC plumbing: run-time type information.
// 0x00406db0
CRuntimeClass* CPropSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPropSheet::classCPropSheet;
}

// MFC plumbing: this class's message table.
// 0x00406dd0
const AFX_MSGMAP* CPropSheet::GetMessageMap() const
{
    return &CPropSheet::messageMap;
}

// Constructor taking the caption as a string-resource number. Dead code: its only caller is the
// unused CHealthSheet constructor of the same shape.
// 0x00406de0
CPropSheet::CPropSheet(UINT nIDCaption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Hook: show the normal window title (CHealthSheet: "Health Kit - <name>").
// 0x00406f00
void CPropSheet::ShowTitle()
{
}

// Hook: show the "paused" window title.
// 0x00406f10
void CPropSheet::ShowPausedTitle()
{
}

// Hook: a different creature has been selected in the game.
// 0x00406f20
void CPropSheet::OnNewSubject()
{
}

// Hook: the window is closing or being destroyed (CHealthSheet stops its pages' timers).
// 0x00406f30
void CPropSheet::OnShutdown()
{
}

// Hook: a data event (event 1 / 4) from the game. Nothing overrides it in the Health Kit.
// 0x00406f40
void CPropSheet::OnEventData(VARIANT* argument)
{
}

// Hook: pause state of the pages flips (paused <-> running).
// 0x00406f50
void CPropSheet::OnPauseChange()
{
}

// Hook: the game has been resumed (CHealthSheet restarts the music).
// 0x00406f60
void CPropSheet::OnResume()
{
}

// Hook: the game has been paused (CHealthSheet stops the music).
// 0x00406f70
void CPropSheet::OnPause()
{
}

// Hook that nothing ever calls (dead code).
// 0x00406f80
void CPropSheet::OnSpare()
{
}

// The constructor actually used: caption text, the sheet's font, no parent, first page 0.
// 0x00407000
CPropSheet::CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Destructor: nothing to do by hand (members clean themselves up).
// 0x00407120
CPropSheet::~CPropSheet()
{
}

// Shared constructor part: switches the current directory to the game's folder (so that relative
// file names such as "Health.bmp" and "Sounds\kith.wav" are found), sets the window icon and
// resets the link state.
// 0x004071f0
void CPropSheet::Init(CFont* font)
{
    if (!SetCurrentDirectory(GetMainDirectory())) {
        AfxMessageBox("Unable to locate Creatures directory.\nUsing current directory instead\n", MB_OK, 0);
    }
    m_psh.dwFlags |= PSH_USEHICON;
    AfxGetModuleState();
    // icon resource 128 = the kit's application icon
    m_psh.hIcon = ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON), MAKEINTRESOURCE(128));
    m_onTop = FALSE;
    m_buffer = NULL;
    m_quitCode = 0;
    m_unlinked = 1;
    m_font = font;
    m_name.Empty();
}

// Adds the cover page (a picture, "Health.bmp" for this kit) and creates the sheet as a modeless,
// visible popup window with a caption, system menu and minimise box. The real pages are added later,
// once the game link is up (CHealthSheet::AddPages).
// 0x004072d0
BOOL CPropSheet::CreateSheet(LPCSTR text)
{
    if (!m_coverPage.Setup(this, NULL, text, m_font))
        return FALSE;
    AddPage(&m_coverPage);
    m_skipSubject = FALSE;
    return Create(NULL, WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, WS_EX_DLGMODALFRAME);
}

// WM_CREATE: gives the window the kit's font.
// 0x00407330
int CPropSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1)
        return -1;
    WPARAM wParam;
    if (m_font == NULL)
        wParam = 0;
    else
        wParam = (WPARAM)m_font->m_hObject;
    ::SendMessageA(m_hWnd, WM_SETFONT, wParam, 0);
    m_closing = 0;
    return 0;
}

// WM_DESTROY: drops the link to the game, saves the window position (pulled back on screen if
// needed), the "On Top" flag and the current tab to the registry, frees the text buffer and kills
// the sound timer.
// 0x00407380
void CPropSheet::OnDestroy()
{
    OnShutdown();
    m_sfc.ReleaseDispatch();
    RECT rect;
    GetWindowRect(&rect);
    int maxX = GetSystemMetrics(SM_CXFULLSCREEN) - (rect.right - rect.left);
    int maxY = GetSystemMetrics(SM_CYFULLSCREEN) - (rect.bottom - rect.top);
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
    // (ORIGINAL QUIRK, listed in the header: m_buffer is freed but not set to NULL.)
    SysFreeString((BSTR)m_buffer);
    // REVIEW-BUG R-HLT-01 (second half): OnInitDialog created the sound timer with the value m_timerId
    // had BEFORE its post-increment, so this kills a different (non-existent) timer id. Harmless here
    // because the window is being destroyed, which kills its timers anyway.
    if (m_timerId != 0) {
        KillTimer(m_timerId);
    }
    Default();
}

// WM_CLOSE: tells the pages to stop, then, if the game link is up, sends the CAOS macro
// "inst,app: quit <slot>,endm". INST makes the script run in one go; APP: QUIT <n> makes the game
// release its OLE link to the kit in slot n (the slot number the game told us in event 1 / 3), which
// in turn closes this program (CToolOLE::OnFinalRelease). Without a link it just quits.
// 0x00407480
void CPropSheet::OnClose()
{
    OnShutdown();
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        char macro[96];
        wsprintf(macro, "inst,app: quit %d,endm", (UINT)m_quitCode);
        SendMacro(macro);
    } else {
        this->WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
    }
    CPropertySheet::OnClose();
}

// Called when the sheet window is first created: resets the pause flags, restores the saved window
// position (default 256, 128), the "On Top" setting and the last used tab, and starts the 90 ms
// timer that keeps the sound manager going.
// 0x00407500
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
    // REVIEW-QUIRK R-HLT-06: at this moment the sheet holds only the cover page; the real pages are
    // added later by a timer (CHealthSheet::AddPages). So a saved tab number other than 0 points at a
    // page that does not exist yet and is ignored: the kit always opens on the cover page, although
    // OnDestroy dutifully saves the last tab each time.
    SetActivePage(page);

    const CWnd* after;
    if (m_onTop)
        after = &wndTopMost;
    else
        after = &wndNoTopMost;

    // keep the window from opening off the right / bottom edge of the screen (not the left / top)
    if (pos.x > maxX)
        pos.x = maxX;
    if (pos.y > maxY)
        pos.y = maxY;

    SetWindowPos(after, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);

    // REVIEW-BUG R-HLT-01: the post-increment makes SetTimer use the OLD value of m_timerId (itself
    // never initialised, see the header), while OnTimer compares the timer id with the NEW value. The
    // two never match, so g_soundManager->Update() is never called. Update frees finished sounds, runs
    // delayed sounds and fades; the Health Kit only plays its looping tune, so nothing audible breaks.
    m_timer = SetTimer(m_timerId++, 90, NULL);
    return FALSE;
}

// Would make OpenLink skip the creature queries. Dead code: nothing calls it in the Health Kit.
// 0x00407650
void CPropSheet::SkipSubjectQuery()
{
    m_skipSubject = TRUE;
}

// WM_PAINT: default painting.
// 0x00407660
void CPropSheet::OnPaint()
{
    CPropertySheet::OnPaint();
}

// WM_TIMER: the 90 ms sound timer drives the sound manager (but see R-HLT-01: the ids never match).
// 0x00407670
void CPropSheet::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId)
        g_soundManager->Update();
    Default();
}

// Opens the link to the game: connects to "SFC.OLE", allocates the 4 KB text buffer, then asks which
// creature is selected and what it is called. Shows the hourglass meanwhile.
// 0x004076a0
BOOL CPropSheet::OpenLink()
{
    CWaitCursor wait;
    m_unlinked = 0;
    if (!Connect("SFC.OLE"))
        return FALSE;
    m_macro = 0;
    m_buffer = (char*)SysAllocStringByteLen(NULL, 0x1000);
    if (m_buffer == NULL)
        return FALSE;
    if (!m_skipSubject) {
        // REVIEW-BUG R-HLT-05: QuerySubject's result is ignored. If no creature is selected and the user
        // presses Cancel in the "There is no subject" box, OpenLink still returns TRUE and the pages are
        // added. Their scripts then run with no target creature: the "Brain activity" page asks the game
        // for the brain of TARG (CAOS "dde: lobe" and the mode-2 holder), and the game's code for both
        // uses TARG without a NULL check (game macro.cpp / macroholder.cpp, R-GC-37), so the game can
        // crash or show its "exception during a DDE command" box.
        QuerySubject();
        QueryName();
    }
    return TRUE;
}

// Asks the game which creature is selected, repeating while there is none (Retry / Cancel box).
// The script "dde: putv ownr" runs in a mode-1 (run-and-reply) holder: OWNR is the creature the
// script runs for, which the game sets to the selected creature (g_pointer); PUTV writes it as a
// number followed by "|". A reply of "0" (or nothing) means no creature is selected.
// 0x00407760
BOOL CPropSheet::QuerySubject()
{
    char* reply = m_buffer;
    BOOL retry;
    do {
        m_macro = InitMacro(1, m_macro);
        if (m_macro == 0)
            return FALSE;
        if (!LoadScript(m_macro, "dde: putv ownr"))
            return FALSE;
        if (!RequestReply(m_macro))
            return FALSE;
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

// Reads the selected creature's name into m_name: "dde: getb cnam" makes the game reply with the
// creature's name (its register string 1, see the game's macro.cpp DdeCommand).
// 0x004077f0
void CPropSheet::QueryName()
{
    m_name.Empty();
    if (LoadScript(m_macro, "dde: getb cnam") && RequestReply(m_macro))
        m_name = (LPCSTR)m_reply;
}

// Turns a hex string into four raw bytes (a creature "moniker", lowest byte first) plus a NUL.
// Dead code here (copied from Owner's Kit, where it decodes the "dde: getb monk" reply).
// 0x00407840
void CPropSheet::DecodeMoniker(LPCSTR hex, char* moniker)
{
    DWORD value = 0x5a;
    sscanf(hex, "%lx", &value);
    for (int i = 0; i < 4; i++) {
        *moniker++ = (char)value;
        value >>= 8;
    }
    *moniker = 0;
}

// TRUE when the game's registry value "Privileges" equals level ("User" when missing). Dead code:
// nothing in the Health Kit calls it.
// 0x00407880
BOOL CPropSheet::CheckPrivileges(LPCSTR level)
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;
    char value[96];
    registry.GetString(FALSE, "Privileges", value, sizeof(value), "User");
    return strcmp(level, value) == 0;
}

// Reads the game's install folder from HKLM "...\Creatures 1\1.0\Main Directory" ("C:\" if absent).
// 0x00407970
CString CPropSheet::GetMainDirectory()
{
    CRegistryHandler registry;
    const char* lpsz;
    char path[96];
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0")) {
        lpsz = "";
    } else {
        path[0] = '\0';
        memset(path + 1, 0, sizeof(path) - 1);
        registry.GetString(TRUE, "Main Directory", path, sizeof(path), "C:\\");
        lpsz = path;
    }
    return CString(lpsz);
}

// Connects to the game's OLE automation object (progId "SFC.OLE"); shows an error box on failure.
// 0x00407a60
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

// Frees the old macro holder (if any) and asks the game for a new one in the given mode
// (0 run in the world, 1 run now and reply with text, 2 report brain activity). Returns its handle,
// or 0 on failure.
// 0x00407b30
LONG CPropSheet::InitMacro(short mode, LONG macro)
{
    VARIANT modeVar, macroVar;
    modeVar.vt = VT_I2;
    modeVar.iVal = mode;
    macroVar.vt = VT_I4;
    if (macro != 0) {
        macroVar.lVal = macro;
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar))
            return 0;
    }
    if (!m_sfc.CreateMacro(&modeVar, &macroVar))
        return 0;
    return macroVar.lVal;
}

// Frees a game-side macro holder (0 = nothing to free).
// 0x00407bb0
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

// TRUE while the game is paused (as told by event 2 / 9).
// 0x00407c00
BOOL CPropSheet::IsPaused()
{
    return m_paused;
}

// EnableAutoPause(FALSE) makes WindowProc ignore the next activation (used when un-minimising).
// 0x00407c10
void CPropSheet::EnableAutoPause(BOOL enable)
{
    m_ignoreActivate = !enable;
}

// Copies a CAOS script into the shared text buffer and gives it to the macro holder (method 5).
// The script is only stored; RequestReply runs it.
// 0x00407c30
BOOL CPropSheet::LoadScript(LONG macro, LPCSTR text)
{
    VARIANT scriptVar;
    VARIANT macroVar;
    const char* src = text;
    const char* next;
    char c;
    UINT remaining = 0xffffffff;

    // REVIEW-BUG R-HLT-03: neither the script length nor m_buffer itself is checked. The buffer is 4 KB
    // (OpenLink) and may be NULL when its allocation failed; the scripts used are short, but a longer
    // one (or a NULL buffer) would write past the end / through NULL. SendMacro has the same problem.
    // inline strlen (repne scasb)
    do {
        next = src;
        if (remaining == 0)
            break;
        remaining = remaining - 1;
        next = src + 1;
        c = *src;
        src = next;
    } while (c != '\0');

    UINT length = ~remaining;
    src = next - length;
    char* dst = m_buffer;

    // inline copy (rep movsd, then rep movsb)
    for (UINT dwords = length >> 2; dwords != 0; dwords = dwords - 1) {
        *(DWORD*)dst = *(const DWORD*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (UINT bytes = length & 3; bytes != 0; bytes = bytes - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    macroVar.lVal = macro;
    scriptVar.vt = VT_BSTR;
    if (!m_sfc.LoadMacro(&macroVar, &scriptVar))
        return FALSE;
    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Sends a one-off CAOS script: a fresh mode-0 holder, ExecuteMacro (load and start the script in the
// game world), then the holder is freed again, except while closing (OnClose), when the kit is about
// to disappear anyway and APP: QUIT must be allowed to run.
// 0x00407cc0
BOOL CPropSheet::SendMacro(LPCSTR script)
{
    LONG macro = InitMacro(0, 0);
    if (macro == 0)
        return FALSE;
    // (R-HLT-03: unchecked copy into the 4 KB buffer, which is NULL if OpenLink's allocation failed;
    // OnClose calls this whenever the OLE link is up. The Doctor's page sends scripts from a data
    // file, so their length is not under the program's control either.)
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
    if (!m_closing)
        FreeMacro(macro);
    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs the holder's script and lets the game write the reply text into m_buffer (method 1);
// m_reply then points at it.
// 0x00407d80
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

// The game's event notification (via CToolOLE::Communicate). The 32-bit event code is four bytes
// (the game's GetAppletEvent): byte 0 the event class, bytes 1..3 its data.
//   class 1: data[0] 3 = "you are connected, your kit slot is data[1]"; 4 = a data event.
//   class 2: data[0] 6 = another creature was selected, 7 = the selected creature was renamed,
//            8 = no creature selected any more (or it died), 9 = the game was paused / resumed.
// 0x00407de0
BOOL CPropSheet::OnCommunicate(VARIANT* event, VARIANT* argument)
{
    LONG code = event->lVal;
    BYTE* data = (BYTE*)&code;
    UINT selector = code & 0xff;
    if (selector == 1)
        return OnEvent1(data + 1, argument);
    if (selector == 2)
        return OnEvent2(data + 1, argument);
    return TRUE;
}

// Class-1 events: remember the kit slot number (needed by APP: QUIT in OnClose), or pass data on.
// 0x00407e40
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

// Class-2 events: follow a newly selected creature (re-query it, update the title), close the kit when
// the creature is gone, or toggle the pause state (music, pages, title).
// 0x00407e90
BOOL CPropSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    switch (data[0]) {
    // the player selected another creature: forget the old one and ask again (falls through to 7)
    case 6:
        if (m_unlinked)
            return FALSE;
        OnNewSubject();
        QuerySubject();
        // fall through
    case 7:
        QueryName();
        ShowTitle();
        return TRUE;
    // no creature selected any more (or it died): the kit closes itself
    case 8:
        ::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
        return TRUE;
    case 9:
        break;
    default:
        return TRUE;
    }

    // Game pause / resume (event 9). While the window has paused itself (see WindowProc), the game's
    // toggle is ignored entirely.
    // REVIEW-BUG R-HLT-02: when the window is minimised, OnPause / OnResume (stop / start the music)
    // are skipped but m_paused still flips. Pause while minimised, then resume while restored: OnResume
    // calls PlayMusic although the tune never stopped, so a second looping copy starts and the first
    // one's handle is overwritten (StopMusic can never stop it again). The other way round (pause while
    // restored, resume while minimised) the tune is never restarted.
    if (m_autoPaused)
        return TRUE;

    if (m_paused) {
        if (!::IsIconic(m_hWnd)) {
            OnPauseChange();
            OnResume();
            ShowTitle();
        }
        m_paused = FALSE;
        return TRUE;
    }

    if (!::IsIconic(m_hWnd)) {
        OnPauseChange();
        OnPause();
    }
    ShowPausedTitle();
    m_paused = TRUE;
    return TRUE;
}

// Every window message passes here first. Implements an "auto pause": when the window becomes the
// active window, the pages pause and the title says so; the first click, mouse move or menu use on
// the window resumes them.
// 0x00407fb0
LRESULT CPropSheet::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (!::IsIconic(m_hWnd) && !m_paused) {
        // REVIEW-QUIRK R-HLT-04: it is activation (WA_ACTIVE: by keyboard or by another program), not
        // deactivation, that pauses the pages; activation by a mouse click (WA_CLICKACTIVE) resumes at
        // once. So switching to the kit with Alt+Tab freezes its displays until the mouse touches it,
        // while switching away from it leaves them running.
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
// 0x004080b0
void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus)
{
    Default();
}
