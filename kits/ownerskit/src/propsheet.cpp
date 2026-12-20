// ---- Overview (plain English) ----
// The kit's main-window base class (see propsheet.h). This file holds:
//   - window housekeeping: creation, position / on-top / last page saved in the registry, closing;
//   - the OLE link to Creatures.exe and the script helpers. A typical query is:
//       m_macro = InitMacro(1, m_macro);       // a fresh "reply mode" script runner in the game
//       LoadScript(m_macro, "dde: getb monk");  // give it a CAOS script
//       RequestReply(m_macro);                  // run it; the text reply lands in m_buffer
//     The game runs such scripts with OWNR set to the currently selected creature.
//   - the game's event dispatcher OnCommunicate and the auto-pause logic in WindowProc.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") main window base CPropSheet (reconstruction; queues 10 CPropSheet A / 11
// CPropSheet B, ticks 10-11 prep 2026-12-06; both halves in this one file). Class declaration: src/propsheet.h. Ported from
// applets/breederskit's propsheet.cpp (read-only, its FINAL post-audit version; = Funeral Kit's minus SkipSubjectQuery), every address
// re-keyed by archive/match/rekey_propsheet_g10.py (checked: archive/logs/verify-ported-g10.log, archive/logs/pair-propsheet-g10.log:
// all 38 members byte-identical to Breeder's Kit's modulo relocated dwords and call / jmp targets; vtable, message map, class record,
// strings equal; problems 0). IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet) and its message map written out (MFC 4.0, _AFXDLL).
// OnEventData 0x00405a20 (header-inline empty virtual in the original source) is emitted in this file's span; OnSpare 0x00401060 (the
// same) is emitted in COwnerSheet's file here (between COwnerSheet's members 0x00401050 and 0x00401070), hooked as a CPropSheet member
// of queue 10 all the same (slot 60 of both CPropSheet's vtable 0x0040eab0 and COwnerSheet's 0x0040e080).
// Compiler-generated or inline MFC code, not reconstructed as source: 0x00405980 _GetBaseClass and 0x004059c0 _GetBaseMessageMap
// (the static functions below), 0x00405990 / 0x004059a0 the AFX_CLASSINIT initializer (static object 0x00412834), 0x00405a60 scalar
// deleting destructor, 0x00405a80 SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch, through the jump
// 0x00406b10), the COleException destructor of Connect's local exception 0x00406ac0 (scalar deleting 0x00406a50) and the EH funclets
// 0x00405ac1, 0x00405b85 .. 0x00405be3 (constructor), 0x00405c65 .. 0x00405cb5 (destructor), 0x00405d98 (Init's temporary CString),
// 0x00406218 (OpenLink's CWaitCursor), 0x004063c1 / 0x004063da (GetMainDirectory), 0x00406499 / 0x004064ab (Connect), 0x00406aaf,
// 0x00406b07.
// Outside this file's span (library of other queues): the inline ~CWaitCursor 0x004044b0 that OpenLink's funclet calls (in CPhotoPage's
// file here; Breeder's Kit's copy follows OnShowWindow), the vtable's inline CWnd copies +0x88 / +0x8c / +0x90 0x004024b0 / 0x004024c0 /
// 0x004024d0 (DoDataExchange, BeginModalState / EndModalState) and the inline ~CException 0x004022d0 (scalar deleting 0x00402350) that
// Connect's funclet / ~COleException call (all in COwnerSheet's file).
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
// RE_HOOK(GetRuntimeClass, 0x004059b0)
// RE_HOOK(GetMessageMap, 0x004059d0)
// RE_HOOK(ShowTitle, 0x004059e0)
// RE_HOOK(ShowPausedTitle, 0x004059f0)
// RE_HOOK(OnNewSubject, 0x00405a00)
// RE_HOOK(OnShutdown, 0x00405a10)
// RE_HOOK(OnEventData, 0x00405a20)
// RE_HOOK(OnPauseChange, 0x00405a30)
// RE_HOOK(OnResume, 0x00405a40)
// RE_HOOK(OnPause, 0x00405a50)
// RE_HOOK(OnSpare, 0x00401060)
// RE_HOOK(CPropSheet, 0x00405ad0)
// RE_HOOK(~CPropSheet, 0x00405bf0)
// RE_HOOK(Init, 0x00405cc0)
// RE_HOOK(CreateSheet, 0x00405da0)
// RE_HOOK(OnCreate, 0x00405e00)
// RE_HOOK(OnDestroy, 0x00405e50)
// RE_HOOK(OnClose, 0x00405f50)
// RE_HOOK(OnInitDialog, 0x00405fd0)
// RE_HOOK(OnPaint, 0x00406120)
// RE_HOOK(OnTimer, 0x00406130)
// RE_HOOK(OpenLink, 0x00406160)
// RE_HOOK(QuerySubject, 0x00406220)
// RE_HOOK(QueryName, 0x004062b0)
// RE_HOOK(GetMainDirectory, 0x00406300)
// RE_HOOK(Connect, 0x004063f0)
// RE_HOOK(InitMacro, 0x004064c0)
// RE_HOOK(FreeMacro, 0x00406540)
// RE_HOOK(IsPaused, 0x00406590)
// RE_HOOK(EnableAutoPause, 0x004065a0)
// RE_HOOK(LoadScript, 0x004065c0)
// RE_HOOK(SendMacro, 0x00406650)
// RE_HOOK(RequestReply, 0x00406710)
// RE_HOOK(OnCommunicate, 0x00406770)
// RE_HOOK(OnEvent1, 0x004067d0)
// RE_HOOK(OnEvent2, 0x00406820)
// RE_HOOK(WindowProc, 0x00406940)
// RE_HOOK(OnShowWindow, 0x00406a40)

// MFC helper: tells the runtime-class system that CPropSheet derives from CPropertySheet.
static CRuntimeClass* __stdcall CPropSheet_GetBaseClass()  // 0x00405980
{
    return RUNTIME_CLASS(CPropertySheet);
}

const CRuntimeClass CPropSheet::classCPropSheet = {
    "CPropSheet", sizeof(CPropSheet), 0xFFFF, NULL, &CPropSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPropSheet(RUNTIME_CLASS(CPropSheet));

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall CPropSheet_GetBaseMessageMap()  // 0x004059c0
{
    return &CPropertySheet::messageMap;
}

// Which Windows messages this class handles itself, and with which member function.
// 0x0040ea08: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_CLOSE, ON_WM_SHOWWINDOW
static const AFX_MSGMAP_ENTRY CPropSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPropSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPropSheet::OnTimer},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPropSheet::OnClose},
    {WM_SHOWWINDOW, 0, 0, 0, 14 /* AfxSig_vbw */, (AFX_PMSG)(void (CCmdTarget::*)(BOOL, UINT))&CPropSheet::OnShowWindow},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPropSheet::messageMap = {&CPropSheet_GetBaseMessageMap, CPropSheet_messageEntries};

// MFC boilerplate: returns this class's runtime-class record.
// 0x004059b0
CRuntimeClass* CPropSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPropSheet::classCPropSheet;
}

// MFC boilerplate: returns this class's message map.
// 0x004059d0
const AFX_MSGMAP* CPropSheet::GetMessageMap() const
{
    return &CPropSheet::messageMap;
}

// Empty hook: show the normal window title. COwnerSheet overrides it.
// 0x004059e0
void CPropSheet::ShowTitle()
{
}

// Empty hook: show the "paused" window title. COwnerSheet overrides it.
// 0x004059f0
void CPropSheet::ShowPausedTitle()
{
}

// Empty hook: the game selected another creature. COwnerSheet overrides it.
// 0x00405a00
void CPropSheet::OnNewSubject()
{
}

// Empty hook: the window is closing; stop timers etc. COwnerSheet overrides it.
// 0x00405a10
void CPropSheet::OnShutdown()
{
}

// Empty hook: the game sent a data event (event 1, sub-code 4). COwnerSheet's override is empty too.
// 0x00405a20
void CPropSheet::OnEventData(VARIANT* argument)
{
}

// Empty hook: the pause state flipped. COwnerSheet overrides it.
// 0x00405a30
void CPropSheet::OnPauseChange()
{
}

// Empty hook: the game was un-paused. COwnerSheet restarts its music here.
// 0x00405a40
void CPropSheet::OnResume()
{
}

// Empty hook: the game was paused. COwnerSheet stops its music here.
// 0x00405a50
void CPropSheet::OnPause()
{
}

// Empty spare hook; nothing calls it.
// 0x00401060
void CPropSheet::OnSpare()
{
}

// Builds the sheet (MFC does the tab dialog part) and then runs the shared set-up in Init.
// 0x00405ad0
CPropSheet::CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    Init(font);
}

// Nothing to do: the members clean themselves up.
// 0x00405bf0
CPropSheet::~CPropSheet()
{
}

// Shared set-up: switch the working directory to the Creatures folder (so relative file names
// such as "Owner.bmp" are found there), give the window the kit's icon, and reset the fields.
// 0x00405cc0
void CPropSheet::Init(CFont* font)
{
    if (!SetCurrentDirectory(GetMainDirectory())) {
        AfxMessageBox("Unable to locate Creatures directory.\nUsing current directory instead\n", MB_OK, 0);
    }
    // Use our own icon (resource 128) for the sheet's title bar.
    m_psh.dwFlags |= PSH_USEHICON;
    m_psh.hIcon = AfxGetApp()->LoadIcon(128);
    m_onTop = FALSE;
    m_buffer = NULL;
    m_quitCode = 0;
    m_unlinked = 1;
    m_font = font;
    m_name.Empty();
}

// Adds the cover page (the picture shown before the link to the game is ready) and creates the
// sheet as a modeless popup window with a title bar, close box and minimize button.
// 0x00405da0
BOOL CPropSheet::CreateSheet(LPCSTR text)
{
    if (!m_coverPage.Setup(this, NULL, text, m_font))
        return FALSE;
    AddPage(&m_coverPage);
    m_skipSubject = FALSE;
    return Create(NULL, WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, WS_EX_DLGMODALFRAME);
}

// WM_CREATE: let Windows build the window, then give it the kit's font.
// 0x00405e00
int CPropSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1)
        return -1;
    WPARAM wParam = (m_font == NULL) ? 0 : (WPARAM)m_font->m_hObject;
    ::SendMessageA(m_hWnd, WM_SETFONT, wParam, 0);
    m_closing = FALSE;
    return 0;
}

// WM_DESTROY: tell the subclass we are closing, drop the link to the game, and remember the window
// position (kept on screen), the on-top setting and the open tab in the registry.
// 0x00405e50
void CPropSheet::OnDestroy()
{
    OnShutdown();
    m_sfc.ReleaseDispatch();

    CRect rect;
    GetWindowRect(&rect);

    int maxX = GetSystemMetrics(SM_CXFULLSCREEN) - rect.Width();
    int maxY = GetSystemMetrics(SM_CYFULLSCREEN) - rect.Height();

    POINT pos;
    pos.x = rect.left;
    pos.y = rect.top;

    if (pos.x < 0)
        pos.x = 0;
    else if (pos.x > maxX)
        pos.x = maxX;

    if (pos.y < 0)
        pos.y = 0;
    else if (pos.y > maxY)
        pos.y = maxY;

    m_registry.SetPoint(FALSE, "Location", &pos);
    m_registry.SetInt(FALSE, "On Top", m_onTop);
    m_registry.SetInt(FALSE, "Page", GetActiveIndex());

    m_name.Empty();
    // m_buffer was allocated with SysAllocStringByteLen in OpenLink, so it is freed the same way.
    SysFreeString((BSTR)m_buffer);

    // REVIEW-BUG R-OWN-01 (second half): this kills the timer id m_timerId holds NOW, one more than
    // the id OnInitDialog actually started. The real 90 ms timer is never killed here (Windows removes
    // it anyway when the window goes away, so the effect is nil).
    if (m_timerId != 0)
        KillTimer(m_timerId);

    Default();
}

// WM_CLOSE: if the game is connected, ask it to close this applet; otherwise shut down directly.
// 0x00405f50
void CPropSheet::OnClose()
{
    OnShutdown();
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        // The CAOS sent is "inst,app: quit <n>,endm": INST makes the script run to the end in one
        // go, APP: QUIT <n> tells the game to close applet number n (the number the game gave us in
        // event 1 / 3, see OnEvent1), ENDM ends the script. The game then releases our OLE object.
        char macro[96];
        wsprintf(macro, "inst,app: quit %d,endm", m_quitCode);
        SendMacro(macro);
    } else {
        // No game: close help and post the "exit application" command to ourselves.
        WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
    }
    CPropertySheet::OnClose();
}

// Window first shown: clear the pause flags, restore the saved position (default 256,128), the
// on-top setting and the last open tab, then start a 90 ms timer that drives the sound manager.
// 0x00405fd0
BOOL CPropSheet::OnInitDialog()
{
    CPropertySheet::OnInitDialog();

    m_activatePaused = FALSE;
    m_ignoreActivate = FALSE;
    m_paused = FALSE;
    m_autoPaused = FALSE;

    RECT rect;
    GetWindowRect(&rect);
    // The largest x / y that still keeps the whole window on screen.
    int maxX = (GetSystemMetrics(SM_CXFULLSCREEN) - rect.right) + rect.left;
    int maxY = (GetSystemMetrics(SM_CYFULLSCREEN) - rect.bottom) + rect.top;

    POINT pos;
    POINT def;
    def.x = 256;
    def.y = 128;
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

    // Only pushed back from the right / bottom edge; a negative saved position is not corrected
    // (an ORIGINAL QUIRK, see the file header).
    if (maxX < pos.x)
        pos.x = maxX;
    if (maxY < pos.y)
        pos.y = maxY;

    SetWindowPos(after, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);

    // REVIEW-BUG R-OWN-01: the timer is started with the OLD value of m_timerId (post-increment), but
    // OnTimer and OnDestroy compare / kill the NEW value. The ids never match, so OnTimer never calls
    // g_soundManager->Update(): delayed sounds would never start, fades would never progress and
    // finished one-off sounds would never free their slots. In this kit the only sound is the looping
    // music, played with Play and stopped without a fade, so nothing audible is lost; the shared code
    // is broken all the same. (m_timerId is also never initialised: see the header.)
    m_timer = SetTimer(m_timerId++, 90, NULL);
    return FALSE;
}

// WM_PAINT: just the normal property-sheet painting.
// 0x00406120
void CPropSheet::OnPaint()
{
    CPropertySheet::OnPaint();
}

// WM_TIMER: on our own timer, let the sound manager do its periodic work (queued sounds, fades,
// freeing finished sounds). See R-OWN-01: in practice the ids never match.
// 0x00406130
void CPropSheet::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId)
        g_soundManager->Update();
    Default();
}

// Opens the link to the game: connect to "SFC.OLE", allocate the 4 KB buffer used for every script
// and reply, then find out which creature is selected and what it is called.
// Shows an hourglass while it works.
// 0x00406160
BOOL CPropSheet::OpenLink()
{
    CWaitCursor wait;

    m_unlinked = 0;
    if (!Connect("SFC.OLE"))
        return FALSE;

    m_macro = 0;
    // A BSTR is used only as a 4 KB char buffer: the game reads and writes it as 8-bit text.
    m_buffer = (char*)SysAllocStringByteLen(NULL, 0x1000);
    if (m_buffer == NULL)
        return FALSE;

    if (!m_skipSubject)
    {
        QuerySubject();
        QueryName();
    }
    return TRUE;
}

// Asks the game whether a creature is selected. Sends "dde: putv ownr": PUTV writes a number and a
// '|' into the reply, and OWNR is the selected creature (the game runs kit scripts as owned by
// it), so the reply is the creature's memory address in decimal, or "0|" when nothing is selected.
// If none, asks the user to Retry or Cancel. Returns FALSE on cancel or on a link failure.
// 0x00406220
BOOL CPropSheet::QuerySubject()
{
    char* reply = m_buffer;
    BOOL retry;
    do {
        // Mode 1 = run at once and write the output into our buffer. The old runner is freed first.
        m_macro = InitMacro(1, m_macro);
        if (m_macro == 0)
            return FALSE;
        if (!LoadScript(m_macro, "dde: putv ownr"))
            return FALSE;
        if (!RequestReply(m_macro))
            return FALSE;
        // Only the first character is looked at: an empty reply or a leading '0' means "no creature".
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

// Reads the selected creature's name: "dde: getb cnam" replies with register string 1, the name.
// The name is stored in m_name and used in the window title.
// 0x004062b0
void CPropSheet::QueryName()
{
    m_name.Empty();
    if (LoadScript(m_macro, "dde: getb cnam"))
    {
        if (RequestReply(m_macro))
        {
            m_name = (LPCSTR)m_reply;
        }
    }
}

// Reads the Creatures folder from the registry
// (HKLM\Software\Gameware Development\Creatures 1\1.0, value "Main Directory"; default "C:\").
// Returns "" if the key cannot be opened.
// 0x00406300
CString CPropSheet::GetMainDirectory()
{
    CRegistryHandler registry;
    char path[96];
    const char* lpsz;

    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
    {
        lpsz = "";
    }
    else
    {
        // (An empty string written in an odd way: the first byte is the terminator of "".)
        path[0] = ""[0];
        memset(&path[1], 0, sizeof(path) - 1);
        registry.GetString(TRUE, "Main Directory", path, sizeof(path), "C:\\");
        lpsz = path;
    }
    return CString(lpsz);
}

// Creates the OLE connection to the game's automation object (progId "SFC.OLE"). On failure shows
// the OLE error, or a generic "Can not communicate" box, and returns FALSE.
// 0x004063f0
BOOL CPropSheet::Connect(LPCSTR progId)
{
    COleException e;
    if (m_sfc.CreateDispatch(progId, &e) == 0)
    {
        if (e.ReportError(0, 0) == 0)
            AfxMessageBox("Can not communicate with application", 0, 0);
        return FALSE;
    }
    return TRUE;
}

// Gets a fresh macro holder (script runner) from the game in the given mode, freeing the old one
// "macro" first if there is one. Returns the new handle, or 0 if anything failed.
// 0x004064c0
LONG CPropSheet::InitMacro(short mode, LONG macro)
{
    VARIANT modeVar;
    VARIANT macroVar;

    modeVar.iVal = mode;
    macroVar.vt = VT_I4;
    modeVar.vt = VT_I2;
    if (macro != 0)
    {
        macroVar.lVal = macro;
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar))
            return 0;
    }
    if (!m_sfc.CreateMacro(&modeVar, &macroVar))
        return 0;
    return macroVar.lVal;
}

// Frees a macro holder in the game (if the handle is not 0). Returns FALSE only if the game refused.
// 0x00406540
BOOL CPropSheet::FreeMacro(LONG macro)
{
    VARIANT v;
    v.vt = VT_I4;
    if (macro != 0)
    {
        v.lVal = macro;
        if (!m_sfc.DestroyMacro(&v, &v))
            return FALSE;
    }
    return TRUE;
}

// Is the game paused (as last reported by the game's pause events)?
// 0x00406590
BOOL CPropSheet::IsPaused()
{
    return m_paused;
}

// EnableAutoPause(FALSE) makes the next activation of the window NOT trigger the auto-pause.
// 0x004065a0
void CPropSheet::EnableAutoPause(BOOL enable)
{
    m_ignoreActivate = !enable;
}

// Copies a CAOS script into the shared buffer and hands it to the game's macro holder "macro".
// Nothing runs yet; RequestReply does that. Returns FALSE if the game refused.
// 0x004065c0
BOOL CPropSheet::LoadScript(LONG macro, LPCSTR text)
{
    // No length check: fine for the short constant scripts used, a long one would overflow the
    // 4 KB buffer.
    strcpy(m_buffer, text);

    VARIANT macroVar;
    VARIANT scriptVar;
    macroVar.vt = VT_I4;
    macroVar.lVal = macro;
    scriptVar.vt = VT_BSTR;
    scriptVar.bstrVal = (BSTR)m_buffer;

    if (!m_sfc.LoadMacro(&macroVar, &scriptVar))
        return FALSE;

    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs one CAOS script in the game, fire-and-forget: makes a mode-0 macro holder (run in the
// world), copies the script into the shared buffer, executes it and frees the holder again
// (except while closing: the "app: quit" script makes the game drop us, so it is left alone).
// 0x00406650
BOOL CPropSheet::SendMacro(LPCSTR script)
{
    LONG macro = InitMacro(0, 0);
    if (macro == 0)
        return FALSE;

    // The loops below are an inlined strlen + memcpy, as the compiler wrote them: the first loop
    // counts down from 0xffffffff while scanning to the terminator, so ~count is the length
    // including the '\0'; then the bytes are copied four at a time, and the 0..3 leftovers one by one.
    const char* scan = script;
    const char* end;
    UINT count = 0xffffffff;
    char ch;
    do
    {
        end = scan;
        if (count == 0)
            break;
        count--;
        end = scan + 1;
        ch = *scan;
        scan = end;
    } while (ch != '\0');

    count = ~count;
    const char* src = end - count;
    char* dst = m_buffer;
    for (UINT words = count >> 2; words != 0; words--)
    {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    for (count = count & 3; count != 0; count--)
    {
        *dst = *src;
        src++;
        dst++;
    }

    VARIANT macroVar;
    VARIANT scriptVar;
    macroVar.vt = VT_I4;
    scriptVar.bstrVal = (BSTR)m_buffer;
    scriptVar.vt = VT_BSTR;
    macroVar.lVal = macro;

    if (!m_sfc.ExecuteMacro(&macroVar, &scriptVar))
    {
        FreeMacro(macro);
        return FALSE;
    }

    if (!m_closing)
        FreeMacro(macro);

    m_reply = scriptVar.bstrVal;
    return TRUE;
}

// Runs the script already loaded into macro holder "macro" and lets the game write its text
// output into m_buffer (passed as the request's BSTR). m_reply then points at that text.
// 0x00406710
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

// Entry point for the game's events (via CToolOLE::Communicate). The event number is a packed
// 32-bit value: the lowest byte picks the handler group (1 or 2), the next bytes are passed on as
// data[0], data[1], data[2] (the sub-code and its parameter). Unknown groups are simply accepted.
// 0x00406770
BOOL CPropSheet::OnCommunicate(VARIANT* event, VARIANT* argument)
{
    LONG code = event->lVal;
    // Reading the LONG as bytes: on x86 (little-endian) data[0] is the lowest byte.
    BYTE* data = (BYTE*)&code;
    switch (data[0])
    {
    case 1:
        return OnEvent1(data + 1, argument);
    case 2:
        return OnEvent2(data + 1, argument);
    }
    return TRUE;
}

// Event group 1: sub-code 3 = the game tells us our applet number (used later in the
// "app: quit" macro); sub-code 4 = a data event, passed to OnEventData (empty in this kit).
// 0x004067d0
BOOL CPropSheet::OnEvent1(BYTE* data, VARIANT* argument)
{
    if (data[0] == 3)
    {
        m_quitCode = data[1];
        return TRUE;
    }
    if (data[0] == 4)
    {
        OnEventData(argument);
        return TRUE;
    }
    return TRUE;
}

// Event group 2, sent by the game when its state changes:
//   6 = another creature was selected: refresh everything for the new subject;
//   7 = the creature was renamed: re-read the name and update the title;
//   8 = the game wants the kit closed;
//   9 = the game's pause was toggled: stop / restart the music and change the title.
// 0x00406820
BOOL CPropSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    switch (data[0])
    {
    case 6:
        // Ignored (FALSE) until OpenLink has run.
        if (m_unlinked != 0)
            return FALSE;
        OnNewSubject();
        // (QuerySubject's result is ignored: after a Cancel the name is still read and shown.)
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
    case 9:
        // While the kit's own auto-pause is showing, the game's pause toggle is ignored.
        if (m_autoPaused != 0)
            return TRUE;
        if (m_paused == 0)
        {
            // REVIEW-BUG R-OWN-09: the music is only stopped (OnPause) when the window is not
            // minimized, but on un-pause it is always restarted (OnResume) if the window is visible
            // then. If the game is paused while the kit is minimized and un-paused after the kit was
            // restored, PlayMusic starts a second copy of the looping music while the first is still
            // playing; m_music then only remembers the second, so the first copy can never be
            // stopped (it plays on, layered, until the kit closes).
            if (!::IsIconic(m_hWnd))
            {
                OnPauseChange();
                OnPause();
            }
            ShowPausedTitle();
            m_paused = TRUE;
            return TRUE;
        }
        if (!::IsIconic(m_hWnd))
        {
            OnPauseChange();
            OnResume();
            ShowTitle();
        }
        m_paused = FALSE;
        return TRUE;
    }
    return TRUE;
}

// Every window message passes through here first. This implements the "auto-pause": when the
// window is activated (not by a click), the kit shows the paused title and sets m_autoPaused; the
// first click, mouse movement, menu, or click-activation afterwards ends it again.
// Nothing happens while minimized or while the game itself is paused.
// 0x00406940
LRESULT CPropSheet::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (!::IsIconic(m_hWnd) && !m_paused)
    {
        if (message == WM_ACTIVATE && !m_activatePaused && wParam == WA_ACTIVE)
        {
            if (!m_ignoreActivate)
            {
                OnPauseChange();
                ShowPausedTitle();
                m_autoPaused = TRUE;
                m_activatePaused = TRUE;
            }
            else
            {
                m_ignoreActivate = FALSE;
            }
        }
        // (WM_CONTEXTMENU is tested twice: an ORIGINAL QUIRK, see the file header.)
        if ((message == WM_LBUTTONDOWN || message == WM_CONTEXTMENU || message == WM_SYSCOMMAND ||
             message == WM_MOUSEACTIVATE || message == WM_CONTEXTMENU ||
             (message == WM_ACTIVATE && wParam == WA_CLICKACTIVE) || message == WM_MOUSEMOVE) &&
            m_activatePaused)
        {
            OnPauseChange();
            ShowTitle();
            m_activatePaused = FALSE;
            m_autoPaused = FALSE;
        }
    }
    return CPropertySheet::WindowProc(message, wParam, lParam);
}

// WM_SHOWWINDOW: nothing extra, the base class does it all.
// 0x00406a40
void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CPropertySheet::OnShowWindow(bShow, nStatus);
}
