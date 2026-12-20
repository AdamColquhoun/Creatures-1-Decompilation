// ---- Overview (plain English) ----
// Code of the unfinished family-tree box (see pedigreestatic.h): creation as a bordered child
// window, and three message handlers that only pass the messages on.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") pedigree box CPedigreeStatic (reconstruction; queue 12, tick 12 prep 2026-12-06; scaffold:
// every hooked member starts as the placeholder body, the reference bodies are in refs/pedigreestatic/ref.cpp).
// Class declaration and users: src/pedigreestatic.h. Its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00407340 _GetBaseMessageMap (the static function below: &CWnd::messageMap, which is CStatic's in
// MFC 4.0), 0x004072d0 the scalar deleting destructor, the EH funclets 0x004072a9 / 0x004072bb (constructor: ~CWnd / ~CStatic while the
// inline CStatic() runs) and 0x00407337 (destructor: ~CStatic). The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate /
// OnLButtonDblClk / OnPaint = Default() (MFC40 2081); OnPaint's body is the single `jmp CWnd::Default` thunk (the same text as
// CPropSheet::OnPaint 0x00406120, a separate copy, not folded). CStatic::Create is MFC40 1842 (not virtual in MFC 4.0).
// ORIGINAL QUIRK: Create takes the style as its 4th argument and ORs WS_CHILD | WS_VISIBLE | WS_BORDER (0x50800000) into it, then
// passes the arguments on in CStatic::Create's order (text, style, rect, parent, nID); its only caller (CPedigreePage::OnInitDialog
// 0x00404ba0) passes style 0 and nID 0xffff.
// ORIGINAL QUIRK: OnCreate returns 0 for every Default() result except -1 (the ClassWizard `== -1` test), and the three handlers only
// pass the message on: the pedigree box draws nothing of its own.
#include <windows.h>
#include "pedigreestatic.h"

#ifndef WS_BORDER
#define WS_BORDER 0x00800000L  // winuser.h (not in behavior-test/fake_win/windows.h)
#endif

// RE_CLASS(CPedigreeStatic)
// RE_HOOK(CPedigreeStatic, 0x00407250)
// RE_HOOK(~CPedigreeStatic, 0x004072f0)
// RE_HOOK(GetMessageMap, 0x00407350)
// RE_HOOK(Create, 0x00407360)
// RE_HOOK(OnCreate, 0x00407390)
// RE_HOOK(OnLButtonDblClk, 0x004073a0)
// RE_HOOK(OnPaint, 0x004073b0)

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall CPedigreeStatic_GetBaseMessageMap()  // 0x00407340
{
    return &CWnd::messageMap;  // CStatic::messageMap = CWnd's (MFC40 data ordinal 3762)
}

// Which Windows messages the box handles (all only passed on).
// 0x0040ed90: ON_WM_CREATE, ON_WM_LBUTTONDBLCLK, ON_WM_PAINT
static const AFX_MSGMAP_ENTRY CPedigreeStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPedigreeStatic::OnCreate},
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_vwp, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CPedigreeStatic::OnLButtonDblClk},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPedigreeStatic::OnPaint},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPedigreeStatic::messageMap = {&CPedigreeStatic_GetBaseMessageMap, CPedigreeStatic_messageEntries};

// Nothing to set up.
// 0x00407250
CPedigreeStatic::CPedigreeStatic()
{
}

// Nothing to clean up.
// 0x004072f0
CPedigreeStatic::~CPedigreeStatic()
{
}

// MFC boilerplate: returns this class's message map.
// 0x00407350
const AFX_MSGMAP* CPedigreeStatic::GetMessageMap() const
{
    return &CPedigreeStatic::messageMap;
}

// Creates the box as a visible, bordered child window of pParentWnd.
// 0x00407360
BOOL CPedigreeStatic::Create(LPCSTR lpszText, const RECT& rect, CWnd* pParentWnd, DWORD dwStyle, UINT nID)
{
    return CStatic::Create(lpszText, dwStyle | WS_CHILD | WS_VISIBLE | WS_BORDER, rect, pParentWnd, nID);
}

// WM_CREATE: default handling; returns -1 (abort) only if that failed, else 0.
// 0x00407390
int CPedigreeStatic::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    int r = (int)Default();
    return -(int)(r == -1);
}

// Double-click: default handling.
// 0x004073a0
void CPedigreeStatic::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    CStatic::OnLButtonDblClk(nFlags, point);
}

// WM_PAINT: default painting (draws nothing of its own).
// 0x004073b0
void CPedigreeStatic::OnPaint()
{
    CStatic::OnPaint();
}
