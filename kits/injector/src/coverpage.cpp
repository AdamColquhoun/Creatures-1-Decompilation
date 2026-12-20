// ---- Overview (plain English) ----
// CCoverPage: the first page of the kit's tabbed window, showing just a picture (Jigsaw.bmp for the
// Injector). It is visible while the kit connects to the game; the injector page is added next to it
// once the link is open.
// Injector.exe (Creatures 1 applet "Object Injector") property-sheet cover page CCoverPage (reconstruction; queue 11 scaffold = Score Kit's tick 10 one, re-keyed: every hooked member
// starts as the placeholder body, the reference bodies are in refs/coverpage/ref.cpp). Class declaration: src/coverpage.h.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00404120 _GetBaseClass and 0x00404160 _GetBaseMessageMap (the static functions below),
// 0x00404130 / 0x00404140 the AFX_CLASSINIT initializer (static object 0x0040e6c8), 0x00404280 the scalar deleting destructor, the EH
// funclets 0x00404115 (CreateObject: CObject::operator delete 0x00401360), 0x00404227 / 0x00404235 / 0x00404243 / 0x00404251 /
// 0x0040425f / 0x00404277 (constructor: ~CWnd, ~CStatic, ~CDIBStatic, ~CString x2, ~CPropertyPage), 0x0040430c / 0x0040431a /
// 0x00404328 / 0x00404336 / 0x0040434e (destructor: ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
// ~CPropertyPage); m_frame's inline CStatic scalar deleting destructor (vtable 0x0040b2c8, slot 1) is 0x00403eb0 in the
// CObjectInjectorDlg file (Score Kit emitted it in this file). The base
// handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default(); CWnd::GetClientRect = ::GetClientRect.
#include <windows.h>
#include "coverpage.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x004040b0)
// RE_HOOK(GetRuntimeClass, 0x00404150)
// RE_HOOK(GetMessageMap, 0x00404170)
// RE_HOOK(CCoverPage, 0x00404180)
// RE_HOOK(~CCoverPage, 0x004042a0)
// RE_HOOK(DoDataExchange, 0x00404360)
// RE_HOOK(OnCreate, 0x00404380)
// RE_HOOK(OnDestroy, 0x004043d0)
// RE_HOOK(OnSetFont, 0x00404400)
// RE_HOOK(OnInitDialog, 0x00404410)
// RE_HOOK(OnPaint, 0x00404470)
// RE_HOOK(OnPaletteChanged, 0x00404480)
// RE_HOOK(OnQueryNewPalette, 0x00404490)
// RE_HOOK(Setup, 0x004044a0)
// RE_HOOK(OnKillActive, 0x00404520)
// RE_HOOK(OnSetActive, 0x00404530)
// RE_HOOK(OnTimer, 0x00404540)

// MFC plumbing (IMPLEMENT_DYNCREATE): base class, run-time class record and the message map.
static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x00404120
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x0040e6c8

static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x00404160
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x0040b4c0: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CCoverPage::OnTimer},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCoverPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCoverPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// Factory function used by MFC's run-time class system.
// 0x004040b0
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC run-time type information: says "I am a CCoverPage".
// 0x00404150
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// Returns this page's message table.
// 0x00404170
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Constructor: dialog template 140, no sheet or font yet.
// 0x00404180
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Destructor: nothing by hand.
// 0x004042a0
CCoverPage::~CCoverPage()
{
}

// MFC data exchange: ties the frame control 0x474 to m_frame.
// 0x00404360
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x474, m_frame);
}

// WM_CREATE: refuses to be created without a sheet, then applies the sheet's font.
// 0x00404380
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (CPropertyPage::OnCreate(lpCreateStruct) == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// WM_DESTROY: empties the title and file name strings.
// 0x004043d0
void CCoverPage::OnDestroy()
{
    m_title.Empty();
    m_text.Empty();
    Default();
}

// Ignores the font Windows suggests and uses the sheet's font instead.
// 0x00404400
void CCoverPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Page set-up: creates the picture control inside the frame, centred (style 1), from m_text.
// 0x00404410
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    RECT rect;
    m_frame.GetClientRect(&rect);
    // The picture gets the same control id as its frame (0x474); harmless, they have different parents.
    m_picture.Create(&m_frame, rect, m_text, 0x474, 1, NULL);

    return TRUE;
}

// WM_PAINT: default painting (the picture paints itself).
// 0x00404470
void CCoverPage::OnPaint()
{
    CPropertyPage::OnPaint();
}

// WM_PALETTECHANGED: realise the picture's palette again unless this page caused the change.
// 0x00404480
void CCoverPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// WM_QUERYNEWPALETTE: let the picture realise its palette.
// 0x00404490
BOOL CCoverPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by the sheet before the page is added: stores the sheet, the tab title (NULL here: an empty
// tab caption), the picture file and the font, and gives the tab the application icon (resource 128).
// 0x004044a0
BOOL CCoverPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_text = text;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= PSP_USEHICON;
    // (an inline AfxGetApp()->LoadIcon(128) written out: the module state call's result is unused)
    AfxGetModuleState();
    HINSTANCE hInstance = AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON);
    m_psp.hIcon = ::LoadIcon(hInstance, MAKEINTRESOURCE(128));
    m_pFont = font;
    return TRUE;
}

// The page is being left: default behaviour.
// 0x00404520
BOOL CCoverPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// The page is being shown: default behaviour.
// 0x00404530
BOOL CCoverPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: default handling (the page starts no timers of its own).
// 0x00404540
void CCoverPage::OnTimer(UINT nIDEvent)
{
    Default();
}
