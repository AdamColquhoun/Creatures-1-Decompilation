// ---- Overview (plain English) ----
// COverviewSheet is the Observation Kit's main window: a tabbed property sheet with three pages
// (the cover picture, the creature list CDetailsPage and the alert options COptionsPage). It also
// owns the kit's link to the game. How a session goes:
// - Creatures.exe opens the kit through OLE (the "OVERVIEW.OLE" object, CToolOLE), which starts
//   observation.exe. InitInstance creates this sheet with only the cover page.
// - OnInitDialog restores the settings from HKCU "...\Creatures 1\Overview Kit\1.0" and starts a
//   30 ms one-shot timer. OnTimer then calls OpenLink: connect to the game's "SFC.OLE" automation
//   object, allocate the 1 KB text buffer and add the two working pages.
// - Kit to game: CAOS scripts are sent as text through SFC.OLE "macro holders" (InitMacro /
//   LoadScript / SendMacro / RequestReply). CDetailsPage polls "inst,dde: getb ovvd,endm" every 3 s.
// - Game to kit: CToolOLE::Communicate passes 4-byte event codes to OnCommunicate (class 1: 3 = slot
//   number, 4 = data; class 2: 8 = no creature / selected creature died, 9 = pause toggle).
// - Closing sends "inst,app: quit 6,endm" so the game closes the kit's slot.
// The pause logic (game pause, minimise, window activation) only freezes the creature list.
// observation.exe (Creatures 1 applet "Observation Kit") main window COverviewSheet (reconstruction; ticks 5-6 scaffold (queue 5 / 6, two
// batch halves A / B of one file): every hooked member starts as the placeholder body, the reference bodies are in
// refs/overviewsheet/ref.cpp). Class declaration: src/overviewsheet.h. Patterns: applets/funeralkit src/propsheet.cpp (CPropSheet: the
// "SFC.OLE" link, the window position, the pause logic) and applets/injector src/injectorsheet.cpp (ShowTitle / ShowPausedTitle /
// OnSize); every body is written from observation.exe's own bytes (the siblings' members are all adapted here).
// IMPLEMENT_DYNAMIC(COverviewSheet, CPropertySheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00402ff0 _GetBaseClass and 0x00403300 _GetBaseMessageMap (the static functions below),
// 0x00403000 / 0x00403010 the AFX_CLASSINIT initializer (static object 0x0040a4fc), 0x00403040 the scalar deleting destructor, 0x00403060
// SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch through 0x004030a1 / the jump 0x004042d0), the EH
// funclets 0x0040321a .. 0x00403262 (constructor: CObject::operator delete 0x00401750 of the two page blocks, ~CRegistryHandler,
// SfcDispatch, ~CPropertySheet), 0x004032ca / 0x004032d8 / 0x004032f0 (destructor), 0x004033c9 / 0x004033db (Connect's local
// COleException), 0x00403738 (OpenLink's CWaitCursor), 0x00403f81 / 0x00403f89 / 0x00403f9b (ShowPausedTitle's three CStrings),
// 0x0040402d / 0x0040403f (ShowTitle's two CStrings), and the inline copies 0x00404140 .. 0x004042c7 (~CException, ~CWaitCursor,
// ~COleException with their scalar deleting destructors and funclets; the CException / COleException vtables 0x004089f8 / 0x004089d8).
#include <windows.h>
#include <string.h>
#include "overviewsheet.h"
#include "detailspage.h"
#include "optionspage.h"

// RE_CLASS(COverviewSheet)
// RE_HOOK(GetRuntimeClass, 0x00403020)
// RE_HOOK(OnEventData, 0x00403030)
// RE_HOOK(COverviewSheet, 0x004030b0)
// RE_HOOK(~COverviewSheet, 0x00403270)
// RE_HOOK(GetMessageMap, 0x00403310)
// RE_HOOK(Connect, 0x00403320)
// RE_HOOK(InitMacro, 0x004033f0)
// RE_HOOK(FreeMacro, 0x00403470)
// RE_HOOK(LoadScript, 0x004034c0)
// RE_HOOK(SendMacro, 0x00403540)
// RE_HOOK(RequestReply, 0x00403600)
// RE_HOOK(OpenLink, 0x00403660)
// RE_HOOK(OnCommunicate, 0x00403740)
// RE_HOOK(OnEvent1, 0x004037a0)
// RE_HOOK(OnEvent2, 0x004037f0)
// RE_HOOK(OnClose, 0x004038a0)
// RE_HOOK(OnCreate, 0x00403910)
// RE_HOOK(OnDestroy, 0x00403980)
// RE_HOOK(OpenRegistry, 0x00403ac0)
// RE_HOOK(OnInitDialog, 0x00403ae0)
// RE_HOOK(OnTimer, 0x00403c80)
// RE_HOOK(ApplyOnTop, 0x00403cb0)
// RE_HOOK(SetOnTop, 0x00403ce0)
// RE_HOOK(CloseSheet, 0x00403cf0)
// RE_HOOK(GetOnTop, 0x00403d00)
// RE_HOOK(SetOptions, 0x00403d10)
// RE_HOOK(GetWarnLevel, 0x00403d50)
// RE_HOOK(GetAlertNearDeath, 0x00403d60)
// RE_HOOK(GetAlertOnPregnancy, 0x00403d70)
// RE_HOOK(GetAlertOnBirth, 0x00403d80)
// RE_HOOK(GetMessageBox, 0x00403d90)
// RE_HOOK(WindowProc, 0x00403da0)
// RE_HOOK(IsPaused, 0x00403ea0)
// RE_HOOK(OnPauseChange, 0x00403eb0)
// RE_HOOK(ShowPausedTitle, 0x00403ee0)
// RE_HOOK(ShowTitle, 0x00403fb0)
// RE_HOOK(OnSize, 0x00404050)

// MFC plumbing: run-time class record (IMPLEMENT_DYNAMIC) and the message map (close, create,
// destroy, timer, size).
static CRuntimeClass* __stdcall COverviewSheet_GetBaseClass()  // 0x00402ff0
{
    return RUNTIME_CLASS(CPropertySheet);
}

const CRuntimeClass COverviewSheet::classCOverviewSheet = {
    "COverviewSheet", sizeof(COverviewSheet), 0xFFFF, NULL, &COverviewSheet_GetBaseClass, NULL};  // 0x0040a1f8
static const AFX_CLASSINIT _init_COverviewSheet(RUNTIME_CLASS(COverviewSheet));  // 0x0040a4fc

static const AFX_MSGMAP* __stdcall COverviewSheet_GetBaseMessageMap()  // 0x00403300
{
    return &CPropertySheet::messageMap;
}

// 0x00408878: ON_WM_CLOSE, ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_SIZE
static const AFX_MSGMAP_ENTRY COverviewSheet_messageEntries[] = {
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COverviewSheet::OnClose},
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&COverviewSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COverviewSheet::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&COverviewSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&COverviewSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP COverviewSheet::messageMap = {&COverviewSheet_GetBaseMessageMap, COverviewSheet_messageEntries};  // 0x00408870

// MFC run-time type information: says "I am a COverviewSheet".
// 0x00403020
CRuntimeClass* COverviewSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COverviewSheet::classCOverviewSheet;
}

// Hook for event class 1 / 4 (a data event from the game). Empty: the Observation Kit uses no data
// events.
// 0x00403030
void COverviewSheet::OnEventData(VARIANT* argument)
{
}

// Constructor: the window icon, the default settings (always on top, alerts for near death,
// pregnancy and birth on, message boxes off, warn level 25) and the two working pages. The pages are
// created here but only added to the sheet once the game link is open (OpenLink).
// 0x004030b0
COverviewSheet::COverviewSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropertySheet(caption, pParentWnd, iSelectPage)
{
    m_psh.dwFlags |= PSH_USEHICON;
    AfxGetModuleState();
    HICON hIcon = ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON), MAKEINTRESOURCE(128));
    m_onTop = TRUE;
    m_psh.hIcon = hIcon;
    m_messageBox = FALSE;
    m_alertNearDeath = TRUE;
    m_paused = FALSE;
    m_pagesPaused = FALSE;
    m_activatePaused = FALSE;
    m_autoPaused = FALSE;
    m_alertPregnancy = TRUE;
    m_iconPaused = FALSE;
    m_font = font;
    m_alertBirth = TRUE;
    m_warnLevel = 25;
    m_ignoreActivate = TRUE;
    // m_buffer, m_closing, m_quitCode and m_timerId are not set here (see R-OBS-05).
    m_detailsPage = new CDetailsPage;
    m_optionsPage = new COptionsPage;
}

// Destructor: empty. The two pages made by the constructor are never deleted (see R-OBS-20).
// 0x00403270
COverviewSheet::~COverviewSheet()
{
}

// Returns the message table.
// 0x00403310
const AFX_MSGMAP* COverviewSheet::GetMessageMap() const
{
    return &COverviewSheet::messageMap;
}

// Connects to the game's automation object (progId is "SFC.OLE"). On failure shows the OLE error,
// or a generic message box, and returns FALSE.
// 0x00403320
BOOL COverviewSheet::Connect(LPCSTR progId)
{
    COleException e;
    if (!m_sfc.CreateDispatch(progId, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not communicate with application", MB_OK, 0);
        return FALSE;
    }
    return TRUE;
}

// Makes a new macro holder in the game (SFC.OLE method 3) in the given mode, first freeing the old
// holder 'macro' if there is one (method 4). Mode 0 starts the script in the world, mode 1 runs it
// at once and writes its DDE reply text into the caller's buffer. Returns the holder's handle (its
// address in the game), or 0 on failure.
// 0x004033f0
LONG COverviewSheet::InitMacro(short mode, LONG macro)
{
    VARIANT modeVar;
    VARIANT macroVar;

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

// Frees a macro holder in the game (method 4). Freeing a holder also kills its script.
// 0x00403470
BOOL COverviewSheet::FreeMacro(LONG macro)
{
    VARIANT macroVar;

    macroVar.vt = VT_I4;
    if (macro != 0) {
        macroVar.lVal = macro;
        if (!m_sfc.DestroyMacro(&macroVar, &macroVar))
            return FALSE;
    }
    return TRUE;
}

// Gives a holder its CAOS script (method 5). The text is copied into m_buffer, which travels as the
// string of a BSTR VARIANT (8-bit text in a BSTR, which is what the game expects).
// 0x004034c0
BOOL COverviewSheet::LoadScript(LONG macro, LPCSTR text)
{
    // No length or NULL check: m_buffer is 0x400 bytes, or NULL / garbage if OpenLink never allocated it
    // (see R-OBS-05). The only caller passes the short GETB OVVD script.
    strcpy(m_buffer, text);
    VARIANT macroVar;
    VARIANT scriptVar;
    macroVar.vt = VT_I4;
    macroVar.lVal = macro;
    scriptVar.vt = VT_BSTR;
    scriptVar.bstrVal = (BSTR)m_buffer;
    return m_sfc.LoadMacro(&macroVar, &scriptVar) != FALSE;
}

// Sends a one-off CAOS script: a fresh mode-0 holder, ExecuteMacro (method 2: load the script and
// start it), then the holder is freed again. The game runs an "inst" script to the end inside
// the call. While closing, the holder is not freed (see below).
// 0x00403540
BOOL COverviewSheet::SendMacro(LPCSTR script)
{
    LONG macro = InitMacro(0, 0);
    if (macro == 0)
        return FALSE;

    strcpy(m_buffer, script);

    VARIANT macroVar;
    VARIANT scriptVar;
    macroVar.vt = VT_I4;
    macroVar.lVal = macro;
    scriptVar.vt = VT_BSTR;
    scriptVar.bstrVal = (BSTR)m_buffer;

    if (!m_sfc.ExecuteMacro(&macroVar, &scriptVar))
    {
        FreeMacro(macro);
        return FALSE;
    }

    // While closing, the script was "app: quit". The game ran it inside ExecuteMacro: CloseApplet released
    // the kit's CToolOLE, which (most likely already during the call) let MFC destroy this window, and
    // OnDestroy released m_sfc. FreeMacro would then call through a released link, so it is skipped. The
    // holder is freed by the game when the link goes (CSfcOLE's destructor frees all its holders).
    if (!m_closing)
        FreeMacro(macro);

    return TRUE;
}

// Runs the holder's stored script (method 1) and lets the game write the reply text into the string
// it is given. The kit runs in its own process, so the BSTR is copied to the game and back by COM;
// the reply comes back as the VARIANT's (possibly new) string, which m_buffer then adopts. Its length
// stays 0x400 bytes, so later strcpy calls still fit.
// 0x00403600
BOOL COverviewSheet::RequestReply(LONG macro)
{
    VARIANT macroVar;
    VARIANT request;

    macroVar.vt = VT_I4;
    request.vt = VT_BSTR;
    request.bstrVal = (BSTR)m_buffer;
    macroVar.lVal = macro;
    if (!m_sfc.RequestMacro(&macroVar, &request))
        return FALSE;
    // LoadScript and SendMacro pass m_buffer the same way but do not re-read the pointer afterwards. That
    // works because COM reallocates a same-size string in place in practice.
    m_buffer = (char*)request.bstrVal;
    return TRUE;
}

// Started by the 30 ms timer after the window appears: connects to the game, allocates the 1 KB
// text buffer and adds the creature list and options pages (each told about the sheet).
// 0x00403660
BOOL COverviewSheet::OpenLink()
{
    CWaitCursor wait;

    if (!Connect("SFC.OLE"))
        return FALSE;

    m_macro = 0;
    // REVIEW-BUG R-OBS-03: only 1 KB for replies. GETB OVVD returns about 45 bytes plus the name for every
    // creature in the world, '&'-separated, and the game writes it with strcat and no size check (game
    // R-GC-13) into the copy of this string. With about 18-20 creatures, or fewer with long names, the
    // game's copy overflows: heap corruption in Creatures.exe, not in the kit.
    m_buffer = (char*)SysAllocStringByteLen(NULL, 0x400);
    if (m_buffer == NULL)
        return FALSE;

    AddPage(m_detailsPage);
    m_detailsPage->Setup(this, m_optionsPage);
    AddPage(m_optionsPage);
    m_optionsPage->Setup(this);
    return TRUE;
}

// The game's notification, forwarded by CToolOLE::Communicate. The 32-bit code packs four bytes (the
// game's GetAppletEvent): byte 0 the event class, bytes 1..3 its data. Classes 1 and 2 are handled,
// anything else is just acknowledged with TRUE.
// 0x00403740
BOOL COverviewSheet::OnCommunicate(VARIANT* event, VARIANT* argument)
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

// Event class 1: data[0] 3 = "you are open, in kit slot data[1]" (the game sends this right after
// opening the kit; the slot is what the quit script names, 6 here); 4 = a data event (ignored).
// 0x004037a0
BOOL COverviewSheet::OnEvent1(BYTE* data, VARIANT* argument)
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

// Event class 2: 8 closes the kit; 9 is the game's pause / play toggle (paused title and frozen list,
// or the normal title). 6 (another creature selected) and 7 (renamed) are ignored.
// 0x004037f0
BOOL COverviewSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    // REVIEW-BUG R-OBS-02: the game sends 8 when nothing is selected any more or when the SELECTED creature
    // dies. This was copied from the per-creature kits (Injector: R-INJ-06). The Observation Kit watches
    // every creature and works without a selection, but it shuts itself whenever the selected norn dies.
    // That is exactly the moment its near-death warnings are about.
    if (data[0] == 8) {
        ::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
        return TRUE;
    }
    if (data[0] != 9) {
        return TRUE;
    }
    // REVIEW-BUG R-OBS-07: while the window has auto-paused itself (see WindowProc), the game's pause
    // toggle is dropped completely, so m_paused no longer matches the game. Pause the game while
    // auto-paused, unpause it later, and the "play" event is taken as a pause: the list freezes and the
    // title says paused while the game runs, until the next toggle.
    if (m_autoPaused != 0) {
        return TRUE;
    }
    if (m_paused == 0) {
        if (!::IsIconic(m_hWnd)) {
            OnPauseChange();
        }
        ShowPausedTitle();
        m_paused = TRUE;
        return TRUE;
    }
    if (!::IsIconic(m_hWnd)) {
        OnPauseChange();
        ShowTitle();
    }
    m_paused = FALSE;
    return TRUE;
}

// WM_CLOSE (the system menu, the Options page's Close button, or event 2 / 8): tells the game to
// close the kit's slot with APP: QUIT. Without a game link it just quits the program.
// 0x004038a0
void COverviewSheet::OnClose()
{
    m_closing = TRUE;
    if (m_sfc.m_lpDispatch != NULL) {
        char macro[96];
        // "inst,app: quit 6,endm" runs the game's CloseApplet(6): it releases this kit's CToolOLE and lowers
        // the game's open-kit count. Releasing the last OLE object normally makes MFC destroy this window
        // (AfxOleOnReleaseAllObjects), since the kit was started for automation.
        // REVIEW-BUG R-OBS-06: the same also happens when the GAME closes the kit (its toolbar button). If an
        // alert box is open then, the main window is disabled, MFC does not destroy it and the kit stays
        // open, still polling. When the user closes it later, this sends APP: QUIT 6 for a slot the game has
        // already closed: CloseApplet runs twice and the game's "at most 4 kits" counter drifts (as R-INJ-02).
        wsprintf(macro, "inst,app: quit %d,endm", m_quitCode);
        SendMacro(macro);
    } else {
        WinHelp(0, HELP_QUIT);
        ::PostMessage(m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
    }
    CPropertySheet::OnClose();
}

// WM_CREATE: the app font, and the kit's own registry key (HKCU only). Creation fails without it.
// 0x00403910
int COverviewSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1)
        return -1;
    SetFont(m_font, FALSE);
    if (!OpenRegistry("Gameware Development", "Creatures 1\\Overview Kit", "1.0"))
        return -1;
    m_closing = FALSE;
    return 0;
}

// WM_DESTROY: drops the game link, saves the window position (kept on screen) and the settings, and
// frees the text buffer.
// 0x00403980
void COverviewSheet::OnDestroy()
{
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
    m_registry.SetInt(FALSE, "Alert near Death", m_alertNearDeath);
    m_registry.SetInt(FALSE, "Alert on Pregnancy", m_alertPregnancy);
    m_registry.SetInt(FALSE, "Alert on Birth", m_alertBirth);
    m_registry.SetInt(FALSE, "Message Box", m_messageBox);
    m_registry.SetInt(FALSE, "Warn Level", m_warnLevel);
    m_registry.SetInt(FALSE, "Page", GetActiveIndex());

    // REVIEW-BUG R-OBS-05: m_buffer is never initialised (the sheet comes from new). If OpenLink never got
    // as far as the allocation (window closed within the first 30 ms, or Connect failed), this frees a
    // garbage pointer. LoadScript / SendMacro would also strcpy into it, but they cannot run then.
    SysFreeString((BSTR)m_buffer);

    Default();
}

// Opens the kit's settings key under HKCU only (no HKLM key is opened).
// 0x00403ac0
BOOL COverviewSheet::OpenRegistry(LPCSTR company, LPCSTR product, LPCSTR version)
{
    return m_registry.OpenUser(company, product, version);
}

// Sheet start-up: reads the saved position and settings (writing the defaults back if missing),
// restores the active page, applies "always on top" and starts the one-shot 30 ms link timer (id 3).
// 0x00403ae0
BOOL COverviewSheet::OnInitDialog()
{
    CPropertySheet::OnInitDialog();

    CRect rect;
    GetWindowRect(&rect);
    int maxX = GetSystemMetrics(SM_CXFULLSCREEN) - rect.Width();
    int maxY = GetSystemMetrics(SM_CYFULLSCREEN) - rect.Height();

    POINT pos;
    POINT def;
    def.x = 256;
    def.y = 128;
    m_registry.GetPoint(FALSE, "Location", &pos, &def);
    m_registry.GetInt(FALSE, "On Top", &m_onTop, m_onTop);
    m_registry.GetInt(FALSE, "Alert near Death", &m_alertNearDeath, m_alertNearDeath);
    m_registry.GetInt(FALSE, "Alert on Pregnancy", &m_alertPregnancy, m_alertPregnancy);
    m_registry.GetInt(FALSE, "Alert on Birth", &m_alertBirth, m_alertBirth);
    m_registry.GetInt(FALSE, "Message Box", &m_messageBox, m_messageBox);
    m_registry.GetInt(FALSE, "Warn Level", &m_warnLevel, m_warnLevel);

    int page = 0;
    m_registry.GetInt(FALSE, "Page", &page, 0);
    // REVIEW-QUIRK R-OBS-15: the saved page cannot be restored. Only the cover page exists at this point
    // (the other two are added by OpenLink later), so selecting page 1 or 2 fails quietly and the kit
    // always opens on the cover page. The "Page" value is saved on exit but has no effect.
    SetActivePage(page);

    const CWnd* after = m_onTop ? &wndTopMost : &wndNoTopMost;

    // Only the right / bottom edges are clamped here; OnDestroy already kept the saved values non-negative.
    if (pos.x > maxX)
        pos.x = maxX;
    if (pos.y > maxY)
        pos.y = maxY;

    SetWindowPos(after, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW);

    m_timerId = 3;
    SetTimer(m_timerId, 30, NULL);
    return FALSE;
}

// WM_TIMER: the start timer opens the game link (once).
// 0x00403c80
void COverviewSheet::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_timerId) {
        KillTimer(m_timerId);
        // REVIEW-QUIRK R-OBS-19: the result is ignored. If the link fails (after Connect's message box) the kit
        // stays open showing just the cover page, with no list and no way to retry except closing it.
        OpenLink();
    }
    Default();
}

// Applies the "always on top" setting to the window.
// 0x00403cb0
void COverviewSheet::ApplyOnTop()
{
    SetWindowPos(m_onTop ? &wndTopMost : &wndNoTopMost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}

// Stores the "always on top" setting (the Options page calls ApplyOnTop next).
// 0x00403ce0
void COverviewSheet::SetOnTop(BOOL onTop)
{
    m_onTop = onTop;
}

// The Options page's "Close" button: the same as closing the window.
// 0x00403cf0
void COverviewSheet::CloseSheet()
{
    OnClose();
}

// Returns the "always on top" setting.
// 0x00403d00
BOOL COverviewSheet::GetOnTop()
{
    return m_onTop;
}

// Stores the five alert options from the Options page (saved to the registry in OnDestroy).
// 0x00403d10
void COverviewSheet::SetOptions(BOOL alertNearDeath, BOOL alertPregnancy, BOOL alertBirth, BOOL messageBox, int warnLevel)
{
    m_alertNearDeath = alertNearDeath;
    m_alertPregnancy = alertPregnancy;
    m_alertBirth = alertBirth;
    m_messageBox = messageBox;
    m_warnLevel = warnLevel;
}

// Returns the life-force warning level (percent).
// 0x00403d50
int COverviewSheet::GetWarnLevel()
{
    return m_warnLevel;
}

// Returns the "alert near death" option.
// 0x00403d60
BOOL COverviewSheet::GetAlertNearDeath()
{
    return m_alertNearDeath;
}

// Returns the "alert on pregnancy" option.
// 0x00403d70
BOOL COverviewSheet::GetAlertOnPregnancy()
{
    return m_alertPregnancy;
}

// Returns the "alert on birth" option.
// 0x00403d80
BOOL COverviewSheet::GetAlertOnBirth()
{
    return m_alertBirth;
}

// Returns the "show message boxes" option.
// 0x00403d90
BOOL COverviewSheet::GetMessageBox()
{
    return m_messageBox;
}

// Every window message passes here first. Implements an "auto pause": when the window becomes active
// other than by a mouse click (e.g. Alt+Tab) the list freezes and the paused title is shown; the
// first click, mouse move or menu use resumes. Inactive while minimised or while the game is paused.
// 0x00403da0
LRESULT COverviewSheet::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (!::IsIconic(m_hWnd) && !m_paused) {
        // REVIEW-QUIRK R-OBS-16: here this is visible. Switching to the kit with the keyboard stops the creature
        // list (and its alerts) and the title says paused, although the game runs on, until the mouse moves
        // over the window. WM_CONTEXTMENU is tested twice below (harmless). Same code as R-INJ-08.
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

// TRUE while the game is paused (as far as the kit knows: see R-OBS-07).
// 0x00403ea0
BOOL COverviewSheet::IsPaused()
{
    return m_paused;
}

// Flips the pause state of the sheet and both pages. A toggle, not a set: the callers must keep it in
// step (game pause, minimise and activation all use it).
// 0x00403eb0
void COverviewSheet::OnPauseChange()
{
    m_pagesPaused = !m_pagesPaused;
    m_detailsPage->TogglePause();
    m_optionsPage->TogglePause();
}

// Shows the title with the "paused" suffix (strings 0x67 + 0x74).
// 0x00403ee0
void COverviewSheet::ShowPausedTitle()
{
    CString text;
    CString suffix;
    text.LoadString(0x67);
    suffix.LoadString(0x74);
    CString title = operator+(text, suffix);
    SetWindowText(title);
    title.Empty();
}

// Shows the normal title (string 0x67).
// 0x00403fb0
void COverviewSheet::ShowTitle()
{
    CString text;
    text.LoadString(0x67);
    CString title(text);
    SetWindowText(title);
    title.Empty();
}

// WM_SIZE: minimising freezes the list (paused title) and restoring un-freezes it, unless the game
// itself is paused, in which case the list stays frozen and only the bookkeeping flags change.
// 0x00404050
void COverviewSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (!m_paused) {
        if (nType == SIZE_MINIMIZED && !m_iconPaused) {
            m_ignoreActivate = FALSE;
            OnPauseChange();
            ShowPausedTitle();
            m_iconPaused = TRUE;
        }
        if (m_pagesPaused == TRUE && nType != SIZE_MINIMIZED) {
            if (!IsIconic()) {
                m_ignoreActivate = TRUE;
                OnPauseChange();
                ShowTitle();
                m_iconPaused = FALSE;
                return;
            }
        }
    } else {
        if (!m_pagesPaused) {
            OnPauseChange();
            ShowPausedTitle();
        }
        if (nType == SIZE_MINIMIZED) {
            m_iconPaused = TRUE;
            m_ignoreActivate = FALSE;
            return;
        }
        m_iconPaused = FALSE;
        m_ignoreActivate = TRUE;
    }
}
