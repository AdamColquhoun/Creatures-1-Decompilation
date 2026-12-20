// ---- Overview (plain English) ----
// The cover tab (see coverpage.h): a property page holding one picture control that fills it.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") property-sheet cover page CCoverPage (reconstruction; queue 11, queue groups 11-12
// prep 2026-12-12). Class declaration: src/coverpage.h. Generated with refs/coverpage/ref.cpp from one table by
// archive/match/gen_coverpage_items_g11_12.py. Owner's Kit's 16 members (applets/ownerskit refs/coverpage/ref.cpp, read-only, its FINAL
// version; = Breeder's Kit's) and Breeder's Kit's OnTimer (applets/breederskit refs/coverpage/ref.cpp, read-only) copied verbatim; all 17
// identical (masked) to this program's bytes (archive/logs/verify-ported-g11-12.log). OnTimer 0x00401a10 is this file's own member here
// (message map entry 3), as in Breeder's Kit; Owner's Kit had folded it with CPedigreePage's handler.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x004015f0 _GetBaseClass and 0x00401630 _GetBaseMessageMap (the static functions below),
// 0x00401600 / 0x00401610 the AFX_CLASSINIT initializer (static object 0x00416834), 0x00401750 the scalar deleting destructor, the EH
// funclets 0x004015e5 (CreateObject: CObject::operator delete copy 0x004013b0), 0x004016f7 / 0x00401705 / 0x00401713 / 0x00401721 /
// 0x0040172f / 0x00401747 (constructor: ~CWnd, ~CStatic, ~CDIBStatic, ~CString x2, ~CPropertyPage), 0x004017dc / 0x004017ea /
// 0x004017f8 / 0x00401806 / 0x0040181e (destructor: ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
// ~CPropertyPage), and the inline copies at this file's end: CWnd::DoDataExchange / BeginModalState / EndModalState 0x00401a20 /
// 0x00401a30 / 0x00401a40 and m_frame's CStatic scalar deleting destructor 0x00401a50 (vtable 0x00412260, slot 1). The base handlers are
// MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default(); CWnd::GetClientRect = ::GetClientRect.
// No ORIGINAL BUG in this class. ORIGINAL QUIRKs (reproduced, tested as such): OnSetFont ignores its argument and forwards m_pFont;
// OnInitDialog ignores the results of CDialog::OnInitDialog, ::GetClientRect and m_picture.Create. Uninitialised data: the constructor
// leaves m_unknown98 and m_psp.hIcon / pszTitle unset, but no member reads them; OnInitDialog's RECT is read uninitialised only if
// ::GetClientRect fails (it is not checked): the suite's GetClientRect fakes (emulator and driver) always write it, {0, 0, 0, 0} for any
// window but hwnd.frame (scenario fw=0x777), so that case is modelled as a zero RECT.
#include <windows.h>
#include "coverpage.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00401580)
// RE_HOOK(GetRuntimeClass, 0x00401620)
// RE_HOOK(GetMessageMap, 0x00401640)
// RE_HOOK(CCoverPage, 0x00401650)
// RE_HOOK(~CCoverPage, 0x00401770)
// RE_HOOK(DoDataExchange, 0x00401830)
// RE_HOOK(OnCreate, 0x00401850)
// RE_HOOK(OnDestroy, 0x004018a0)
// RE_HOOK(OnSetFont, 0x004018d0)
// RE_HOOK(OnInitDialog, 0x004018e0)
// RE_HOOK(OnPaint, 0x00401940)
// RE_HOOK(OnPaletteChanged, 0x00401950)
// RE_HOOK(OnQueryNewPalette, 0x00401960)
// RE_HOOK(Setup, 0x00401970)
// RE_HOOK(OnKillActive, 0x004019f0)
// RE_HOOK(OnSetActive, 0x00401a00)
// RE_HOOK(OnTimer, 0x00401a10)

static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x004015f0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x004178d4)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};  // 0x00416090 ("CCoverPage" 0x00416080)
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x00416834

static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x00401630
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x004178d0)
}

// message map 0x004120b8 (entries 0x004120c0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CCoverPage::OnTimer},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCoverPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCoverPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// MFC plumbing: creates an object for the run-time class system.
// 0x00401580
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC plumbing: run-time type information.
// 0x00401620
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// MFC plumbing: this class's message table.
// 0x00401640
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Constructor: builds the picture member.
// 0x00401650
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Destructor: members clean up after themselves.
// 0x00401770
CCoverPage::~CCoverPage()
{
}

// Dialog data exchange: nothing beyond the default.
// 0x00401830
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x474, m_frame);
}

// WM_CREATE: sets the font.
// 0x00401850
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (Default() == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// WM_DESTROY: default handling.
// 0x004018a0
void CCoverPage::OnDestroy()
{
    m_title.Empty();
    m_text.Empty();
    Default();
}

// Font hook: always uses the sheet's font.
// 0x004018d0
void CCoverPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(this->m_pFont);
}

// First display: creates the picture control from the stored file name, filling the page.
// 0x004018e0
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    RECT rect;
    m_frame.GetClientRect(&rect);
    m_picture.Create(&m_frame, rect, m_text, 0x474, 1, NULL);
    return TRUE;
}

// WM_PAINT: default painting.
// 0x00401940
void CCoverPage::OnPaint()
{
    Default();
}

// Palette changed elsewhere: let the picture re-apply its colours.
// 0x00401950
void CCoverPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// Realises the picture's palette.
// 0x00401960
BOOL CCoverPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by the sheet: remembers the sheet, tab title, picture file name and font.
// 0x00401970
BOOL CCoverPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_text = text;
    UINT flags = m_psp.dwFlags;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags = flags | PSP_USETITLE;
    m_psp.dwFlags = flags | (PSP_USETITLE | PSP_USEHICON);
    AfxGetModuleState();
    m_psp.hIcon = ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON), MAKEINTRESOURCE(128));
    m_pFont = font;
    return TRUE;
}

// Tab is being left: default behaviour.
// 0x004019f0
BOOL CCoverPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Tab is being shown: default behaviour.
// 0x00401a00
BOOL CCoverPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: default handling (the cover page has no timer of its own).
// 0x00401a10
void CCoverPage::OnTimer(UINT nIDEvent)
{
    CPropertyPage::OnTimer(nIDEvent);
}
