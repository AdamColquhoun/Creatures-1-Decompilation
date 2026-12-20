// ---- Overview (plain English) ----
// Code of the unfinished, never-shown pedigree page (see pedigreepage.h). Every handler just does
// the default thing; the only real work is creating the font and the pedigree box.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") pedigree page CPedigreePage (reconstruction; queue 16, tick 16 prep 2026-12-11;
// scaffold: every hooked member starts as the placeholder body, the reference bodies are in refs/pedigreepage/ref.cpp).
// Class declaration, users and layout: src/pedigreepage.h. IMPLEMENT_DYNCREATE(CPedigreePage, CPropertyPage) and its message map written
// out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x00404890 _GetBaseClass and 0x004048d0
// _GetBaseMessageMap (the static functions below), 0x004048a0 / 0x004048b0 the AFX_CLASSINIT initializer (static object 0x004127d0),
// 0x004049f0 the scalar deleting destructor, the EH funclets 0x00404885 (CreateObject: CObject::operator delete copy 0x004022a0),
// 0x00404997 / 0x004049a5 / 0x004049b3 / 0x004049c1 / 0x004049cf / 0x004049e7 (constructor: ~CWnd and ~CStatic of m_frame, ~CWeightFont
// m_font, ~CPedigreeStatic m_pedigree, ~CString m_title, ~CPropertyPage), 0x00404a98 / 0x00404aa6 / 0x00404ab4 / 0x00404ac2 / 0x00404ada
// (destructor: ~CStatic m_frame, ~CWeightFont m_font, ~CPedigreeStatic m_pedigree, ~CString m_title, ~CPropertyPage). The base handlers
// are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer / OnLButtonDblClk = Default() (MFC40 2081); OnDestroy
// 0x00404b80 and OnPaint 0x00404c00 are the single `jmp CWnd::Default`, OnKillActive / OnSetActive the single jmp to the CPropertyPage
// base (MFC40 4205 / 4429). CWnd::GetSafeHwnd is the afxwin.inl inline (this == NULL ? NULL : m_hWnd: the destructor's CMP ECX, -0x94).
// No ORIGINAL BUG in this class. ORIGINAL QUIRKs (reproduced, tested as such): OnSetFont ignores its argument and forwards m_pFont;
// OnInitDialog ignores the results of CDialog::OnInitDialog and m_pedigree.Create (virtual +0xbc) and passes the box style 0 / nID 0xffff;
// OnCreate turns m_font.Create's BOOL into 0 (nonzero) / -1 (zero) and creates a font nothing selects; the destructor calls
// m_pedigree.DestroyWindow() (virtual +0x5c) itself when the box has a window. m_pSheet and m_pFont are never set in OwnersKit.exe, so at
// run time OnCreate would always return -1 (the page is never created: see the header).
#include <windows.h>
#include "pedigreepage.h"

#ifndef FF_ROMAN
#define FF_ROMAN 0x10  // wingdi.h (not in behavior-test/fake_win/windows.h)
#endif

// RE_CLASS(CPedigreePage)
// RE_HOOK(CreateObject, 0x00404820)
// RE_HOOK(GetRuntimeClass, 0x004048c0)
// RE_HOOK(GetMessageMap, 0x004048e0)
// RE_HOOK(CPedigreePage, 0x004048f0)
// RE_HOOK(~CPedigreePage, 0x00404a10)
// RE_HOOK(DoDataExchange, 0x00404af0)
// RE_HOOK(OnCreate, 0x00404b10)
// RE_HOOK(OnDestroy, 0x00404b80)
// RE_HOOK(OnSetFont, 0x00404b90)
// RE_HOOK(OnInitDialog, 0x00404ba0)
// RE_HOOK(OnPaint, 0x00404c00)
// RE_HOOK(OnKillActive, 0x00404c10)
// RE_HOOK(OnSetActive, 0x00404c20)
// RE_HOOK(OnLButtonDblClk, 0x00404c30)
// RE_HOOK(OnTimer, 0x00404c40)

// MFC helper: tells the runtime-class system that the page derives from CPropertyPage.
static CRuntimeClass* __stdcall CPedigreePage_GetBaseClass()  // 0x00404890
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x00413698)
}

const CRuntimeClass CPedigreePage::classCPedigreePage = {
    "CPedigreePage", sizeof(CPedigreePage), 0xFFFF, &CPedigreePage::CreateObject, &CPedigreePage_GetBaseClass, NULL};  // 0x00412208 ("CPedigreePage" 0x004121f8)
static const AFX_CLASSINIT _init_CPedigreePage(RUNTIME_CLASS(CPedigreePage));  // 0x004127d0

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall CPedigreePage_GetBaseMessageMap()  // 0x004048d0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x0041369c)
}

// Which Windows messages this page handles (all of them only pass on to the defaults).
// message map 0x0040e740 (entries 0x0040e748): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_LBUTTONDBLCLK
static const AFX_MSGMAP_ENTRY CPedigreePage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPedigreePage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPedigreePage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPedigreePage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPedigreePage::OnTimer},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_vwp, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CPedigreePage::OnLButtonDblClk},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPedigreePage::messageMap = {&CPedigreePage_GetBaseMessageMap, CPedigreePage_messageEntries};

// MFC factory function (the class is DYNCREATE); the only way the page could be created.
// 0x00404820
CObject* __stdcall CPedigreePage::CreateObject()
{
    return new CPedigreePage;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x004048c0
CRuntimeClass* CPedigreePage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPedigreePage::classCPedigreePage;
}

// MFC boilerplate: returns this class's message map.
// 0x004048e0
const AFX_MSGMAP* CPedigreePage::GetMessageMap() const
{
    return &CPedigreePage::messageMap;
}

// Builds the page from dialog template 142 (which does not exist in the resources).
// 0x004048f0
CPedigreePage::CPedigreePage() : CPropertyPage(CPedigreePage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Destroys the pedigree box's window if it has one.
// 0x00404a10
CPedigreePage::~CPedigreePage()
{
    if (m_pedigree.GetSafeHwnd() != NULL)
        m_pedigree.DestroyWindow();
}

// Binds the frame control 0x456 to m_frame.
// 0x00404af0
void CPedigreePage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x456, m_frame);
}

// WM_CREATE: needs its sheet (never set, so this always fails); otherwise creates an 18-pixel
// normal-weight serif font that nothing uses.
// 0x00404b10
int CPedigreePage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if ((int)Default() == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    if (!m_font.Create(18, 1, 0, VARIABLE_PITCH, FF_ROMAN, NULL))
        return -1;
    return 0;
}

// WM_DESTROY: default handling.
// 0x00404b80
void CPedigreePage::OnDestroy()
{
    CPropertyPage::OnDestroy();
}

// The dialog asked for a font: use m_pFont instead (never set, so NULL).
// 0x00404b90
void CPedigreePage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// The page's window is first shown: creates the pedigree box at (20,20)-(200,100).
// 0x00404ba0
BOOL CPedigreePage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    RECT rect;
    rect.left = 20;
    rect.top = 20;
    rect.right = 200;
    rect.bottom = 100;
    m_pedigree.Create("Pedigree", rect, this, 0, 0xffff);

    return TRUE;
}

// WM_PAINT: default painting.
// 0x00404c00
void CPedigreePage::OnPaint()
{
    CPropertyPage::OnPaint();
}

// The page loses focus: default handling.
// 0x00404c10
BOOL CPedigreePage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// The page becomes the visible tab: default handling.
// 0x00404c20
BOOL CPedigreePage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Double-click: default handling (perhaps meant to open a parent's details one day).
// 0x00404c30
void CPedigreePage::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    Default();
}

// WM_TIMER: default handling. (The same machine code also serves CCoverPage's timer.)
// 0x00404c40
void CPedigreePage::OnTimer(UINT nIDEvent)
{
    Default();
}
