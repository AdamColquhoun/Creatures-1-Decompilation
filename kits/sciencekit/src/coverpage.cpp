// ---- Overview (plain English) ----
// The cover page (first tab): a picture, the app icon on the tab, and palette
// handling so the picture's colours are right on 256-colour screens. Most
// handlers just pass through to MFC's defaults.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") property-sheet cover page CCoverPage (reconstruction; queue 8 CoverPage, queue
// groups 7-8 prep 2026-12-13). Class declaration: src/coverpage.h. Generated with refs/coverpage/ref.cpp from one table by
// archive/match/port_g7_8.py: Health Kit's reference (applets/healthkit refs/coverpage/ref.cpp, read-only; there Owner's Kit's 16
// members and Breeder's Kit's OnTimer verbatim), all 17 members, bodies verbatim, every address re-keyed
// (archive/match/rekey_g7_8.py); every member identical (masked) to this program's bytes (archive/logs/verify-ported-g7-8.log; the 16
// also to Owner's Kit's). OnTimer 0x00408e10 is this file's own member (message map entry 3), as in Health Kit / Breeder's Kit.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x004089f0 _GetBaseClass and 0x00408a30 _GetBaseMessageMap (the static functions below),
// 0x00408a00 / 0x00408a10 the AFX_CLASSINIT initializer (static object 0x0041683c), 0x00408b50 the scalar deleting destructor, the EH
// funclets 0x004089e5 (CreateObject: CObject::operator delete copy 0x00401ab0), 0x00408af7 / 0x00408b05 / 0x00408b13 / 0x00408b21 /
// 0x00408b2f / 0x00408b47 (constructor: ~CWnd, ~CStatic, ~CDIBStatic, ~CString x2, ~CPropertyPage), 0x00408bdc / 0x00408bea /
// 0x00408bf8 / 0x00408c06 / 0x00408c1e (destructor: ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
// ~CPropertyPage). Health Kit's file-end inline copies (CWnd::DoDataExchange / BeginModalState / EndModalState and m_frame's CStatic
// scalar deleting destructor) sit in CScannerPage's file here: 0x00401af0 / 0x00401b00 / 0x00401b10 / 0x00401b20 (vtable 0x004121f0,
// slot 1; queue 16's Library line). The base handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default();
// CWnd::GetClientRect = ::GetClientRect. No ORIGINAL BUG in this class. ORIGINAL QUIRKs (reproduced, tested as such): OnSetFont
// ignores its argument and forwards m_pFont; OnInitDialog ignores the results of CDialog::OnInitDialog, ::GetClientRect and
// m_picture.Create. Uninitialised data: the constructor leaves m_unknown98 and m_psp.hIcon / pszTitle unset, but no member reads them;
// OnInitDialog's RECT is read uninitialised only if ::GetClientRect fails (it is not checked): the suite's GetClientRect fakes
// (emulator and driver) always write it, {0, 0, 0, 0} for any window but hwnd.frame (scenario fw=0x777), so that case is modelled as a
// zero RECT.
#include <windows.h>
#include "coverpage.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00408980)
// RE_HOOK(GetRuntimeClass, 0x00408a20)
// RE_HOOK(GetMessageMap, 0x00408a40)
// RE_HOOK(CCoverPage, 0x00408a50)
// RE_HOOK(~CCoverPage, 0x00408b70)
// RE_HOOK(DoDataExchange, 0x00408c30)
// RE_HOOK(OnCreate, 0x00408c50)
// RE_HOOK(OnDestroy, 0x00408ca0)
// RE_HOOK(OnSetFont, 0x00408cd0)
// RE_HOOK(OnInitDialog, 0x00408ce0)
// RE_HOOK(OnPaint, 0x00408d40)
// RE_HOOK(OnPaletteChanged, 0x00408d50)
// RE_HOOK(OnQueryNewPalette, 0x00408d60)
// RE_HOOK(Setup, 0x00408d70)
// RE_HOOK(OnKillActive, 0x00408df0)
// RE_HOOK(OnSetActive, 0x00408e00)
// RE_HOOK(OnTimer, 0x00408e10)

// MFC run-time type plumbing: the base class is CPropertyPage.
static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x004089f0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x004179cc)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};  // 0x00416418 ("CCoverPage" 0x0041640c)
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x0041683c

// Messages not handled here go on to CPropertyPage's table.
static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x00408a30
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x004179c4)
}

// Window messages handled by the page.
// message map 0x00412b30 (entries 0x00412b38): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CCoverPage::OnTimer},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCoverPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCoverPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// Lets MFC create a cover page from its class record (DYNCREATE boilerplate).
// 0x00408980
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// Returns the run-time class record (MFC boilerplate).
// 0x00408a20
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// Returns the message table (MFC boilerplate).
// 0x00408a40
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Constructor: uses dialog template 140; no sheet and no font yet.
// 0x00408a50
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Destructor: nothing to do.
// 0x00408b70
CCoverPage::~CCoverPage()
{
}

// Connects the dialog's control 0x474 (the picture frame) to m_frame.
// 0x00408c30
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x474, m_frame);
}

// WM_CREATE: refuses to be created before Setup gave it a sheet, then applies the font.
// 0x00408c50
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL) {
        return -1;
    }
    if (Default() == -1) {
        return -1;
    }
    if (m_pFont != NULL) {
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    }
    return 0;
}

// WM_DESTROY: frees the two strings, then default handling.
// 0x00408ca0
void CCoverPage::OnDestroy()
{
    m_title.Empty();
    m_text.Empty();
    Default();
}

// Always applies the sheet's font, whatever font Windows suggests.
// 0x00408cd0
void CCoverPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Dialog ready: creates the picture control filling the placeholder frame and
// loads the bitmap file into it.
// 0x00408ce0
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    RECT rect;
    m_frame.GetClientRect(&rect);
    m_picture.Create(&m_frame, rect, m_text, 0x474, 1, NULL);
    return TRUE;
}

// WM_PAINT: default painting (the picture control paints itself).
// 0x00408d40
void CCoverPage::OnPaint()
{
    Default();
}

// Another window changed the system palette: re-apply our picture's palette.
// 0x00408d50
void CCoverPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// We are getting the focus: let the picture realise its palette; returns
// TRUE if colours changed.
// 0x00408d60
BOOL CCoverPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Prepares the page before it is added to the sheet: remembers the sheet, tab
// text, picture file and font, and makes the tab show the app icon (resource 128).
// 0x00408d70
BOOL CCoverPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_text = text;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= PSP_USEHICON;
    // Leftover of an inlined MFC macro; the result is not used.
    AfxGetModuleState();
    HINSTANCE hInstance = AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON);
    m_psp.hIcon = ::LoadIconA(hInstance, MAKEINTRESOURCE(128));
    m_pFont = font;
    return TRUE;
}

// Leaving the page: default behaviour.
// 0x00408df0
BOOL CCoverPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the page: default behaviour.
// 0x00408e00
BOOL CCoverPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: default handling (the cover page has no timers of its own).
// 0x00408e10
void CCoverPage::OnTimer(UINT nIDEvent)
{
    CPropertyPage::OnTimer(nIDEvent);
}
