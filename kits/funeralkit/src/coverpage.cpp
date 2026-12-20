// ---- Overview (plain English) ----
// The kit's title tab: shows one 256-colour picture in a frame and keeps its palette realised.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") property-sheet cover page CCoverPage (reconstruction; ticks 5-8 scaffold (queue 8) = Injector's tick 10 one, re-keyed by archive/match/rekey_g5_8.py: every hooked member
// starts as the placeholder body, the reference bodies are in refs/coverpage/ref.cpp). Class declaration: src/coverpage.h.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00405960 _GetBaseClass and 0x004059a0 _GetBaseMessageMap (the static functions below),
// 0x00405970 / 0x00405980 the AFX_CLASSINIT initializer (static object 0x004116bc), 0x00405ac0 the scalar deleting destructor, the EH
// funclets 0x00405955 (CreateObject: CObject::operator delete 0x00401670), 0x00405a67 / 0x00405a75 / 0x00405a83 / 0x00405a91 /
// 0x00405a9f / 0x00405ab7 (constructor: ~CWnd, ~CStatic, ~CDIBStatic, ~CString x2, ~CPropertyPage), 0x00405b4c / 0x00405b5a /
// 0x00405b68 / 0x00405b76 / 0x00405b8e (destructor: ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
// ~CPropertyPage); m_frame's inline CStatic scalar deleting destructor (vtable 0x0040e3e0, slot 1) is 0x00403680 in the
// CPhotoPage file (as in Injector, where it is in the CObjectInjectorDlg file; Score Kit emitted it in this file). The base
// handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default(); CWnd::GetClientRect = ::GetClientRect.
#include <windows.h>
#include "coverpage.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x004058f0)
// RE_HOOK(GetRuntimeClass, 0x00405990)
// RE_HOOK(GetMessageMap, 0x004059b0)
// RE_HOOK(CCoverPage, 0x004059c0)
// RE_HOOK(~CCoverPage, 0x00405ae0)
// RE_HOOK(DoDataExchange, 0x00405ba0)
// RE_HOOK(OnCreate, 0x00405bc0)
// RE_HOOK(OnDestroy, 0x00405c10)
// RE_HOOK(OnSetFont, 0x00405c40)
// RE_HOOK(OnInitDialog, 0x00405c50)
// RE_HOOK(OnPaint, 0x00405cb0)
// RE_HOOK(OnPaletteChanged, 0x00405cc0)
// RE_HOOK(OnQueryNewPalette, 0x00405cd0)
// RE_HOOK(Setup, 0x00405ce0)
// RE_HOOK(OnKillActive, 0x00405d60)
// RE_HOOK(OnSetActive, 0x00405d70)
// RE_HOOK(OnTimer, 0x00405d80)

// MFC run-time type information: CCoverPage derives from CPropertyPage.
static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x00405960
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x004116bc

// Messages handled by the cover tab.
static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x004059a0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x0040e8f0: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CCoverPage::OnTimer},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCoverPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCoverPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// MFC factory function: makes a blank cover page.
// 0x004058f0
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// Returns the run-time class record ("CCoverPage").
// 0x00405990
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// Returns this class's message map.
// 0x004059b0
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Constructor: dialog template 140; no sheet, no font yet.
// 0x004059c0
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Destructor: nothing to do by hand.
// 0x00405ae0
CCoverPage::~CCoverPage()
{
}

// Connects the picture frame control (0x474) to m_frame.
// 0x00405ba0
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x474, m_frame);
}

// WM_CREATE: refuses to be created without an owning sheet, then sets the kit's font.
// 0x00405bc0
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

// WM_DESTROY: clears the two strings.
// 0x00405c10
void CCoverPage::OnDestroy()
{
    m_title.Empty();
    m_text.Empty();
    Default();
}

// Font hook: always uses the kit's font.
// 0x00405c40
void CCoverPage::OnSetFont(CFont* pFont)
{
    // pFont is ignored: the binary forwards its own font, the CFont* member at this+0xa0 (m_pFont),
    // to the base CDialog::OnSetFont (MFC40 Ordinal_4450, 0x0040ca58).
    CPropertyPage::OnSetFont(m_pFont);
}

// First display: creates the picture control over the frame, loading the picture file.
// 0x00405c50
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    RECT rect;
    m_frame.GetClientRect(&rect);
    // style 1: centre the image in the frame
    m_picture.Create(&m_frame, rect, m_text, 0x474, 1, NULL);

    return TRUE;
}

// WM_PAINT: default painting.
// 0x00405cb0
void CCoverPage::OnPaint()
{
    Default();
}

// Another window changed the palette: re-apply ours.
// 0x00405cc0
void CCoverPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// About to get the focus: realise the picture's palette.
// 0x00405cd0
BOOL CCoverPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Stores the sheet, title, picture file and font, and gives the tab the application icon (resource 128).
// 0x00405ce0
BOOL CCoverPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    m_pSheet = sheet;
    m_title.operator=(title);
    m_text.operator=(text);
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE | PSP_USEHICON;
    // (left over from the inlined AfxGetResourceHandle; its result is unused)
    AfxGetModuleState();
    HINSTANCE hInstance = AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON);
    m_psp.hIcon = ::LoadIcon(hInstance, MAKEINTRESOURCE(128));
    m_pFont = font;
    return TRUE;
}

// Leaving the tab: default handling.
// 0x00405d60
BOOL CCoverPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: default handling.
// 0x00405d70
BOOL CCoverPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: default handling.
// 0x00405d80
void CCoverPage::OnTimer(UINT nIDEvent)
{
    Default();
}
