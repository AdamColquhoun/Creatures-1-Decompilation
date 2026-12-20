// ---- Overview (plain English) ----
// The registration page's code. The CAOS scripts it sends to the game (all run in "reply" mode
// with OWNR = the selected creature, see CPropSheet):
//   "dde: putv gend"          - the creature's sex: "1|" male, "2|" female;
//   "dde: getb ctim"          - its age as text, e.g. " 1:05" (the game's clock; labelled hh:mm);
//   "dde: getb data"          - its ten register strings, each followed by '|';
//   "dde: putb [a|b|...|] data,endm" - stores ten new register strings in the game's creature
//                               (the game splits the text at the '|'s and also renames the norn);
//   "rmev norn"               - removes the selected creature (NORN) from the game's event bar.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") registration page COwnerPage (reconstruction; queues 21 / 22 = COwnerPage A / B,
// ticks 21-22 prep 2026-12-12). Class declaration, users and layout: src/ownerpage.h. IMPLEMENT_DYNCREATE(COwnerPage, CPropertyPage)
// and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x00408c90
// _GetBaseClass and 0x00408cd0 _GetBaseMessageMap (the static functions below), 0x00408ca0 / 0x00408cb0 the AFX_CLASSINIT initializer
// (static object 0x00412844), 0x00409290 the scalar deleting destructor, the EH funclets 0x00408c85 (CreateObject: CObject::operator
// delete copy 0x004022a0), 0x00409048 .. 0x00409282 (constructor: the members' partial-construction destructors and ~CPropertyPage),
// 0x004093ac .. 0x004094ce (destructor: the members' destructors in reverse order, ~CPropertyPage), 0x00409d2b (ExchangeRecord:
// ~CWaitCursor), 0x00409e5a (OnRegister: the CString argument's destructor). Inline MFC used by the bodies: the member controls'
// constructors (CWnd() + their vtables; CBitmapButton = CButton + four CBitmaps, built in line) and destructors (the inline
// ~CBitmapButton copy 0x00404770), CWaitCursor (AfxGetApp() = AfxGetModuleState()->m_pCurrentWinApp, BeginWaitCursor / EndWaitCursor;
// ~CWaitCursor 0x004044b0), strcat (rep scasb / movs), CWnd::GetSafeHwnd / SendMessage / SetTimer / KillTimer (USER32 on m_hWnd),
// CWnd::OnPaint / OnQueryNewPalette / OnTimer's base = Default(). ORIGINAL BUGs and QUIRKs: see the header; the ones in a body are
// tagged there.
#include <windows.h>
#include <string.h>
#include "ownerpage.h"
#include "ownersheet.h"

// RE_CLASS(COwnerPage)
// RE_HOOK(CreateObject, 0x00408c20)
// RE_HOOK(GetRuntimeClass, 0x00408cc0)
// RE_HOOK(GetMessageMap, 0x00408ce0)
// RE_HOOK(COwnerPage, 0x00408cf0)
// RE_HOOK(~COwnerPage, 0x004092b0)
// RE_HOOK(DoDataExchange, 0x004094e0)
// RE_HOOK(OnCreate, 0x004095e0)
// RE_HOOK(QuerySex, 0x00409660)
// RE_HOOK(QueryAge, 0x004096e0)
// RE_HOOK(OnDestroy, 0x00409740)
// RE_HOOK(OnSetFont, 0x00409780)
// RE_HOOK(OnInitDialog, 0x00409790)
// RE_HOOK(StopTimer, 0x00409840)
// RE_HOOK(OnPaint, 0x00409870)
// RE_HOOK(OnPaletteChanged, 0x00409880)
// RE_HOOK(OnQueryNewPalette, 0x00409890)
// RE_HOOK(Setup, 0x004098a0)
// RE_HOOK(Refresh, 0x00409900)
// RE_HOOK(LoadSettings, 0x00409980)
// RE_HOOK(SaveSettings, 0x004099a0)
// RE_HOOK(TogglePause, 0x004099c0)
// RE_HOOK(InitPage, 0x004099e0)
// RE_HOOK(InitFields, 0x004099f0)
// RE_HOOK(RunScript, 0x00409a70)
// RE_HOOK(ExchangeRecord, 0x00409ac0)
// RE_HOOK(RegisterBirth, 0x00409d40)
// RE_HOOK(OnKillActive, 0x00409d80)
// RE_HOOK(OnSetActive, 0x00409d90)
// RE_HOOK(OnRegister, 0x00409da0)
// RE_HOOK(OnTimer, 0x00409e70)
// RE_HOOK(OnCmdClose, 0x00409eb0)

static CRuntimeClass* __stdcall COwnerPage_GetBaseClass()  // 0x00408c90
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x00413698)
}

const CRuntimeClass COwnerPage::classCOwnerPage = {
    "COwnerPage", sizeof(COwnerPage), 0xFFFF, &COwnerPage::CreateObject, &COwnerPage_GetBaseClass, NULL};  // 0x004125a0 ("COwnerPage" 0x00412590)
static const AFX_CLASSINIT _init_COwnerPage(RUNTIME_CLASS(COwnerPage));  // 0x00412844

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall COwnerPage_GetBaseMessageMap()  // 0x00408cd0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x0041369c)
}

// Which Windows messages and button clicks this page handles.
// message map 0x0040ef40 (entries 0x0040ef48): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_COMMAND(0x41b "Register Birth"),
// ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_TIMER, ON_COMMAND(0x45f "Close")
static const AFX_MSGMAP_ENTRY COwnerPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&COwnerPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COwnerPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COwnerPage::OnPaint},
    {WM_COMMAND, CN_COMMAND, 0x41b, 0x41b, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COwnerPage::OnRegister},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&COwnerPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&COwnerPage::OnQueryNewPalette},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&COwnerPage::OnTimer},
    {WM_COMMAND, CN_COMMAND, 0x45f, 0x45f, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COwnerPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP COwnerPage::messageMap = {&COwnerPage_GetBaseMessageMap, COwnerPage_messageEntries};

// MFC factory function (the class is DYNCREATE).
// 0x00408c20
CObject* __stdcall COwnerPage::CreateObject()
{
    return new COwnerPage;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x00408cc0
CRuntimeClass* COwnerPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COwnerPage::classCOwnerPage;
}

// MFC boilerplate: returns this class's message map.
// 0x00408ce0
const AFX_MSGMAP* COwnerPage::GetMessageMap() const
{
    return &COwnerPage::messageMap;
}

// Builds the page from dialog template 136 and clears the text fields. The timer id is 1.
// 0x00408cf0
COwnerPage::COwnerPage() : CPropertyPage(COwnerPage::IDD), m_initialized(FALSE)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptOk = FALSE;
    m_timerId = 1;
    m_pFont = NULL;
    m_name = "";
    m_ownerName = "";
    m_address = "";
    m_phone = "";
    m_email = "";
    m_sex = "";
    m_age = "";
}

// Nothing to do: the members clean themselves up.
// 0x004092b0
COwnerPage::~COwnerPage()
{
}

// Connects the dialog's controls to the member variables (in both directions). The creature's
// name is limited to 10 characters; the other edit boxes have no limit.
// 0x004094e0
void COwnerPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x45d, m_ageLabel);
    DDX_Control(pDX, 0x420, m_phoneEdit);
    DDX_Control(pDX, 0x41f, m_ownerEdit);
    DDX_Control(pDX, 0x423, m_emailEdit);
    DDX_Control(pDX, 0x41e, m_addressEdit);
    DDX_Control(pDX, 0x419, m_nameEdit);
    DDX_Text(pDX, 0x419, m_name);
    DDV_MaxChars(pDX, m_name, 10);
    DDX_Text(pDX, 0x41f, m_ownerName);
    DDX_Text(pDX, 0x41e, m_address);
    DDX_Text(pDX, 0x420, m_phone);
    DDX_Text(pDX, 0x423, m_email);
    DDX_Text(pDX, 0x45b, m_sex);
    DDX_Text(pDX, 0x45c, m_age);
}

// WM_CREATE: needs its sheet; asks the game for this page's own reply-mode macro holder and sets
// the font. Returning -1 aborts the page.
// 0x004095e0
int COwnerPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (Default() == -1)
        return -1;
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// Asks the game for the creature's sex ("dde: putv gend", reply "1|" = male) and shows
// "Male" (string 0x6e) or "Female" (string 0x6f). On a failed query the old text stays.
// 0x00409660
void COwnerPage::QuerySex()
{
    if (m_pSheet->LoadScript(m_macro, "dde: putv gend") && m_pSheet->RequestReply(m_macro)) {
        if (((LPCSTR)m_pSheet->m_reply)[0] == '1') {
            m_sex.LoadString(0x6e);
            UpdateData(FALSE);
            return;
        }
        m_sex.LoadString(0x6f);
    }
    UpdateData(FALSE);
}

// Asks the game for the creature's age ("dde: getb ctim") and shows the reply as it is.
// 0x004096e0
void COwnerPage::QueryAge()
{
    if (m_pSheet->LoadScript(m_macro, "dde: getb ctim") && m_pSheet->RequestReply(m_macro))
        m_age = (LPCSTR)m_pSheet->m_reply;
    UpdateData(FALSE);
}

// WM_DESTROY: clear the title and the ten record strings, then the default handling.
// 0x00409740
void COwnerPage::OnDestroy()
{
    SaveSettings();
    m_title.Empty();
    for (int i = 0; i < 10; i++)
        // (m_fields is only set by InitFields in OnInitDialog: see the ORIGINAL BUG in the header.)
        m_fields[i]->Empty();
    Default();
}

// The dialog asked for a font: always use the kit's own font instead.
// 0x00409780
void COwnerPage::OnSetFont(CFont* pFont)
{
    // The pFont argument is intentionally ignored (the binary never reads it):
    // the page always forwards its own font, m_pFont (offset 0xf0), to the base
    // handler, which is MFC40 Ordinal_4450 (CDialog::OnSetFont).
    CPropertyPage::OnSetFont(m_pFont);
}

// The page's window is first shown: remember whether the game is paused, read the creature's
// register from the game, show the certificate page if it is already registered, load the
// "Register Birth" bitmap button, show sex and age, and start a one-minute timer for the age.
// 0x00409790
BOOL COwnerPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_paused = m_pSheet->IsSheetPaused();
    m_initialized = TRUE;
    InitFields();
    LoadSettings();
    ExchangeRecord(FALSE);
    if (m_pSheet->SelectRecord(m_moniker, TRUE))
        m_unregistered = FALSE;
    m_registerButton.AutoLoad(0x41b, this);
    QuerySex();
    QueryAge();
    UINT_PTR t = SetTimer(m_timerId, 60000, NULL);
    m_timerSet = TRUE;
    m_timer = t;
    return TRUE;
}

// Stops the age timer if it is running (the window is closing).
// 0x00409840
void COwnerPage::StopTimer()
{
    if (m_timerSet) {
        KillTimer(m_timer);
        m_timerSet = FALSE;
    }
}

// WM_PAINT: default painting.
// 0x00409870
void COwnerPage::OnPaint()
{
    Default();
}

// Another window changed the palette: re-realize ours (default handling).
// 0x00409880
void COwnerPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// The page gets focus: default palette handling.
// 0x00409890
BOOL COwnerPage::OnQueryNewPalette()
{
    return (BOOL)Default();
}

// Called by the sheet before the page is added: remember the sheet, set the tab title and font,
// and start out assuming the creature is not registered. The fourth argument is not used.
// 0x004098a0
BOOL COwnerPage::Setup(COwnerSheet* sheet, LPCSTR title, CFont* font, DWORD flags)
{
    m_pSheet = sheet;
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.hIcon = NULL;
    m_psp.dwFlags |= PSP_USEHICON;
    m_pFont = font;
    m_timerSet = FALSE;
    m_unregistered = TRUE;
    return TRUE;
}

// The game selected another creature: re-read sex, age and register data, and show or hide the
// certificate page depending on whether the new creature is in the birth register.
// 0x00409900
BOOL COwnerPage::Refresh()
{
    if (!UpdateData(TRUE))
        return FALSE;
    if (GetSafeHwnd() != NULL) {
        QuerySex();
        QueryAge();
        ExchangeRecord(FALSE);
        if (m_pSheet->SelectRecord(m_moniker, TRUE)) {
            m_unregistered = FALSE;
            return TRUE;
        }
        m_pSheet->RemoveCertificatePage();
        m_unregistered = TRUE;
        return TRUE;
    }
    return TRUE;
}

// Placeholder for loading page settings from the registry: it only checks a pointer.
// 0x00409980
BOOL COwnerPage::LoadSettings()
{
    // ORIGINAL QUIRK: &m_pSheet->m_registry is never NULL; nothing is read (SaveSettings 0x004099a0 is the same body)
    CRegistryHandler* registry = &m_pSheet->m_registry;
    if (registry == NULL)
        return FALSE;
    return TRUE;
}

// Placeholder for saving page settings: same as LoadSettings (the odd compare is how the
// compiler wrote "&m_pSheet->m_registry != NULL", the registry handler being at offset 0x94).
// 0x004099a0
BOOL COwnerPage::SaveSettings()
{
    return m_pSheet != (COwnerSheet*)-0x94;
}

// The pause state flipped (see COwnerSheet::OnPauseChange, which in practice never calls this).
// 0x004099c0
void COwnerPage::TogglePause()
{
    m_paused = !m_paused;
    m_active = !m_paused;
}

// Hook called after the record was split; does nothing.
// 0x004099e0
BOOL COwnerPage::InitPage()
{
    return TRUE;
}

// Fills m_fields with the address of the member holding each register slot:
// 0 moniker, 1 name, 2 / 3 parents' monikers, 4 birth time, 5 birthplace, 6 owner, 7 address,
// 8 phone, 9 e-mail.
// 0x004099f0
BOOL COwnerPage::InitFields()
{
    m_fields[1] = &m_name;
    m_fields[6] = &m_ownerName;
    m_fields[7] = &m_address;
    m_fields[8] = &m_phone;
    m_fields[9] = &m_email;
    m_fields[4] = &m_birthTime;
    m_fields[0] = &m_moniker;
    m_fields[2] = &m_field2;
    m_fields[3] = &m_field3;
    m_fields[5] = &m_field5;
    return TRUE;
}

// Loads a script into this page's macro holder (does not run it). Remembers and returns success.
// 0x00409a70
BOOL COwnerPage::RunScript(LPCSTR script)
{
    if (m_macro == 0 || script == NULL) {
        m_scriptOk = FALSE;
        return FALSE;
    }
    m_scriptOk = m_pSheet->LoadScript(m_macro, script);
    return m_scriptOk;
}

// Swaps the register record with the game. With send = TRUE, first joins the ten fields from the
// dialog into "a|b|...|" and stores them in the creature with "dde: putb [...] data,endm". Then
// always reads them back with "dde: getb data", splits the reply at the '|'s into the sheet's
// m_register and the page's fields, copies the name into the window title and shows the result.
// 0x00409ac0
BOOL COwnerPage::ExchangeRecord(BOOL send)
{
    AfxGetApp()->BeginWaitCursor();

    if (send) {
        if (!UpdateData(TRUE))
            goto fail;

        // REVIEW-BUG R-OWN-04: the joined text is not checked for characters that the game's script
        // syntax treats specially. A ']' typed into any box ends the PUTB text early, and the rest of
        // the fields are then read as script commands (a syntax error, the record is cut short). A '|'
        // shifts every later field into the wrong slot. And the game copies the text between [ and ]
        // into a 256-byte buffer (Macro::DdeCommand, char text[256]) without a length check, so ten
        // fields longer than about 250 characters in total (owner name, address, phone and e-mail
        // have no length limit) overwrite the game's stack and can crash Creatures itself.
        char fields[0x1000];
        memset(fields, 0, sizeof(fields));

        for (int i = 0; i < 10; i++) {
            // inline strcat(fields, *m_fields[i])
            const char* src = (LPCSTR)*m_fields[i];
            unsigned int srcLen = 0;
            while (src[srcLen] != '\0')
                srcLen++;
            srcLen++;
            char* dst = fields;
            while (*dst != '\0')
                dst++;
            for (unsigned int n = srcLen; n != 0; n--)
                *dst++ = *src++;

            // inline strcat(fields, "|")
            const char* bar = "|";
            unsigned int barLen = 0;
            while (bar[barLen] != '\0')
                barLen++;
            barLen++;
            dst = fields;
            while (*dst != '\0')
                dst++;
            for (unsigned int n = barLen; n != 0; n--)
                *dst++ = *bar++;
        }

        // (The script buffer has the same size as the fields buffer, and wsprintf stops at 1024
        // characters: see the ORIGINAL BUG in the header.)
        char script[0x1000];
        wsprintf(script, "dde: putb [%s] data,endm", fields);

        if (!RunScript(script))
            goto fail;
        if (!m_pSheet->RequestReply(m_macro))
            goto fail;
    }

    // Read the record back from the game: ten strings, each followed by '|'.
    if (!RunScript("dde: getb data"))
        goto fail;
    if (!m_pSheet->RequestReply(m_macro))
        goto fail;

    {
        CCreatureRegister* reg = &m_pSheet->m_register;
        if (reg != NULL) {
            // The reply is cut up in place: each '|' becomes a string end.
            char* part = (char*)(LPCSTR)m_pSheet->m_reply;
            int count = 0;
            do {
                char* bar = strchr(part, '|');
                if (bar == NULL)
                    break;
                *bar = '\0';
                reg->m_strings[count] = part;
                count++;
                part = bar + 1;
            } while (count < 10);

            // Copy the record (all ten slots, including ones not updated above) into the page.
            for (int i = 0; i < 10; i++)
                *m_fields[i] = reg->m_strings[i];

            InitPage();
        }
    }

    // The (possibly new) name becomes the sheet's name and title.
    m_pSheet->m_name = (LPCSTR)m_name;
    m_pSheet->ShowTitle();

    if (UpdateData(FALSE)) {
        AfxGetApp()->EndWaitCursor();
        return TRUE;
    }

fail:
    AfxGetApp()->EndWaitCursor();
    return FALSE;
}

// First registration of a birth: add the record to the kit's register (this shows the certificate
// page), then "rmev norn" removes the creature's icon from the game's event bar.
// 0x00409d40
BOOL COwnerPage::RegisterBirth()
{
    m_pSheet->AddCertificatePage(TRUE);
    if (!RunScript("rmev norn"))
        return FALSE;
    return m_pSheet->RequestReply(m_macro) != 0;
}

// The page loses focus: default handling.
// 0x00409d80
BOOL COwnerPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// The page becomes the visible tab: default handling.
// 0x00409d90
BOOL COwnerPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// The "Register Birth" button. While the game is paused only the record is re-read. Otherwise the
// fields are sent to the game; the first time the norn is also registered (RegisterBirth); after
// that the kit's record gets the new name and the certificate page is rebuilt to show it.
// 0x00409da0
void COwnerPage::OnRegister()
{
    UpdateData(TRUE);
    if (m_paused) {
        ExchangeRecord(FALSE);
        return;
    }
    if (m_unregistered) {
        ExchangeRecord(TRUE);
        m_unregistered = FALSE;
        RegisterBirth();
        return;
    }
    ExchangeRecord(TRUE);
    m_pSheet->UpdateRecordName(m_moniker);
    m_pSheet->RemoveCertificatePage();
    m_pSheet->AddCertificatePage(FALSE);
}

// WM_TIMER: every minute, refresh the age display.
// 0x00409e70
void COwnerPage::OnTimer(UINT nIDEvent)
{
    // (Defensive: the page object or its window may already be gone.)
    if (this == NULL || m_hWnd == NULL) {
        StopTimer();
        return;
    }
    if (m_timer == nIDEvent) {
        UpdateData(TRUE);
        QueryAge();
    }
    Default();
    return;
}

// The "Close" button: close the whole kit, as the window's close box would.
// 0x00409eb0
void COwnerPage::OnCmdClose()
{
    m_pSheet->CPropSheet::OnClose();
}
