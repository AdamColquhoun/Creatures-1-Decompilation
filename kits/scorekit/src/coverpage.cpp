// ---- Overview (plain English) ----
// The first tab of the kit's window: it only shows a picture (Score.bmp), filling the dialog's frame
// control. The sheet sets it up (Setup) and adds it before the window is created.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) property-sheet cover page CCoverPage (reconstruction; tick 10 scaffold: every hooked member
// starts as the placeholder body, the reference bodies are in refs/coverpage/ref.cpp). Class declaration: src/coverpage.h.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00403590 _GetBaseClass and 0x004035d0 _GetBaseMessageMap (the static functions below),
// 0x004035a0 / 0x004035b0 the AFX_CLASSINIT initializer (static object 0x0040c654), 0x004036f0 the scalar deleting destructor, the EH
// funclets 0x00403585 (CreateObject: CObject::operator delete 0x00401320), 0x00403697 / 0x004036a5 / 0x004036b3 / 0x004036c1 /
// 0x004036cf / 0x004036e7 (constructor: ~CWnd, ~CStatic, ~CDIBStatic, ~CString x2, ~CPropertyPage), 0x0040377c / 0x0040378a /
// 0x00403798 / 0x004037a6 / 0x004037be (destructor: ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
// ~CPropertyPage), 0x004039c0 the inline CStatic's scalar deleting destructor (m_frame's vtable 0x0040a690, slot 1). The base
// handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default(); CWnd::GetClientRect = ::GetClientRect.
#include <windows.h>
#include "coverpage.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00403520)
// RE_HOOK(GetRuntimeClass, 0x004035c0)
// RE_HOOK(GetMessageMap, 0x004035e0)
// RE_HOOK(CCoverPage, 0x004035f0)
// RE_HOOK(~CCoverPage, 0x00403710)
// RE_HOOK(DoDataExchange, 0x004037d0)
// RE_HOOK(OnCreate, 0x004037f0)
// RE_HOOK(OnDestroy, 0x00403840)
// RE_HOOK(OnSetFont, 0x00403870)
// RE_HOOK(OnInitDialog, 0x00403880)
// RE_HOOK(OnPaint, 0x004038e0)
// RE_HOOK(OnPaletteChanged, 0x004038f0)
// RE_HOOK(OnQueryNewPalette, 0x00403900)
// RE_HOOK(Setup, 0x00403910)
// RE_HOOK(OnKillActive, 0x00403990)
// RE_HOOK(OnSetActive, 0x004039a0)
// RE_HOOK(OnTimer, 0x004039b0)

// MFC run-time type info: the base class of CCoverPage is CPropertyPage.
static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x00403590
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x0040c654

// MFC message routing: unhandled messages go to CPropertyPage's table.
static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x004035d0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x0040a4f0: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
// Window messages handled by the cover page.
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CCoverPage::OnTimer},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCoverPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCoverPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// MFC factory: a new, empty cover page.
// 0x00403520
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// Returns the class descriptor above.
// 0x004035c0
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// Returns the message table above.
// 0x004035e0
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Constructor: page from dialog template 140, no sheet or font yet.
// 0x004035f0
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Destructor: nothing by hand.
// 0x00403710
CCoverPage::~CCoverPage()
{
}

// Connects the dialog's frame control (id 0x474) to m_frame.
// 0x004037d0
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x474, m_frame);
}

// WM_CREATE: refuses to open without a sheet; gives the page the sheet's font.
// 0x004037f0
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

// WM_DESTROY: clears the title and file name strings.
// 0x00403840
void CCoverPage::OnDestroy()
{
    m_title.Empty();
    m_text.Empty();
    CPropertyPage::OnDestroy();
}

// WM_SETFONT / CDialog::OnSetFont: always uses the sheet's font, whatever is offered.
// 0x00403870
void CCoverPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// WM_INITDIALOG: creates the picture control inside the frame, the size of the frame, centred, loading
// the file named in m_text. The result is not checked: a missing file just leaves the tab blank (after
// CDIB::Load's error box).
// 0x00403880
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    RECT rect;
    m_frame.GetClientRect(&rect);

    m_picture.Create(&m_frame, rect, m_text, 0x474, 1, NULL);

    return TRUE;
}

// WM_PAINT: default painting (the picture paints itself).
// 0x004038e0
void CCoverPage::OnPaint()
{
    Default();
}

// WM_PALETTECHANGED: re-realise the picture's palette unless we caused the change.
// 0x004038f0
void CCoverPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// WM_QUERYNEWPALETTE: realise the picture's palette.
// 0x00403900
BOOL CCoverPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by the sheet before adding the page: stores the sheet, tab title, picture file and font, and
// gives the tab the application icon (resource 128).
// Score Kit passes title NULL, so the tab shows the icon with an empty title.
// 0x00403910
BOOL CCoverPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_text = text;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= PSP_USEHICON;
    AfxGetModuleState();
    HINSTANCE hInstance = AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON);
    m_psp.hIcon = ::LoadIcon(hInstance, MAKEINTRESOURCE(128));
    m_pFont = font;
    return TRUE;
}

// Leaving the tab: default behaviour.
// 0x00403990
BOOL CCoverPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: default behaviour.
// 0x004039a0
BOOL CCoverPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: default handling (the page starts no timers).
// 0x004039b0
void CCoverPage::OnTimer(UINT nIDEvent)
{
    Default();
}
