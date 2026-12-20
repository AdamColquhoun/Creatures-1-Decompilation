// ---- Overview (plain English) ----
// The Hatchery's main window frame. It is sized to fit the 320 x 240 scene plus caption and menu, cannot
// be resized or maximised, remembers its position in the registry, forwards palette messages to the
// view, and when the user closes it, it asks the game to unload the Hatchery instead of closing at once
// (the game then releases the OLE object, which closes the window for real).
// Hatchery.exe (Creatures 1 applet) main window (reconstruction). Class declaration: src/mainframe.h.
// IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or
// inline MFC code, not reconstructed as source: 0x00401b80 _GetBaseClass and 0x00401bc0 _GetBaseMessageMap (the static
// functions below), 0x00401b90 / 0x00401ba0 the AFX_CLASSINIT initializer (static object 0x0040a898), 0x00401c70 scalar
// deleting destructor, 0x00401f50 the empty inline CWnd::DoDataExchange copy of the vtable (+0x88, shared with
// CHatcheryView), the CObject Serialize / AssertValid / Dump copies 0x00401800 / 0x00401820 / 0x00401830, and the EH
// funclets 0x00401b75 (CreateObject: operator delete 0x00401810), 0x00401c44 / 0x00401c5c (constructor: ~CRegistryHandler
// of m_registry, ~CFrameWnd), 0x00401cda / 0x00401cf2 (destructor: the same two, called directly at its end).
#include <windows.h>
#include "mainframe.h"
#include "hatcherydoc.h"

// RE_CLASS(CMainFrame)
// RE_HOOK(CreateObject, 0x00401b10)
// RE_HOOK(GetRuntimeClass, 0x00401bb0)
// RE_HOOK(GetMessageMap, 0x00401bd0)
// RE_HOOK(CMainFrame, 0x00401be0)
// RE_HOOK(~CMainFrame, 0x00401c90)
// RE_HOOK(PreCreateWindow, 0x00401d00)
// RE_HOOK(OnCreate, 0x00401d20)
// RE_HOOK(OnDestroy, 0x00401e20)
// RE_HOOK(OnQueryNewPalette, 0x00401ea0)
// RE_HOOK(OnPaletteChanged, 0x00401f00)
// RE_HOOK(OnClose, 0x00401f30)

// MFC run-time type info: the base class of CMainFrame is CFrameWnd.
static CRuntimeClass* __stdcall CMainFrame_GetBaseClass()  // 0x00401b80
{
    return RUNTIME_CLASS(CFrameWnd);
}

const CRuntimeClass CMainFrame::classCMainFrame = {
    "CMainFrame", sizeof(CMainFrame), 0xFFFF, &CMainFrame::CreateObject, &CMainFrame_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CMainFrame(RUNTIME_CLASS(CMainFrame));

// MFC message routing: unhandled messages go to CFrameWnd's table.
static const AFX_MSGMAP* __stdcall CMainFrame_GetBaseMessageMap()  // 0x00401bc0
{
    return &CFrameWnd::messageMap;
}

// 0x00408318: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_QUERYNEWPALETTE, ON_WM_PALETTECHANGED, ON_WM_CLOSE
// Window messages handled by the frame.
static const AFX_MSGMAP_ENTRY CMainFrame_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CMainFrame::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMainFrame::OnDestroy},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CMainFrame::OnQueryNewPalette},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CMainFrame::OnPaletteChanged},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMainFrame::OnClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CMainFrame::messageMap = {&CMainFrame_GetBaseMessageMap, CMainFrame_messageEntries};

// MFC factory: the document template creates the frame through this.
// 0x00401b10
CObject* __stdcall CMainFrame::CreateObject()
{
    return new CMainFrame;
}

// Returns the class descriptor above.
// 0x00401bb0
CRuntimeClass* CMainFrame::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CMainFrame::classCMainFrame;
}

// Returns the message table above.
// 0x00401bd0
const AFX_MSGMAP* CMainFrame::GetMessageMap() const
{
    return &CMainFrame::messageMap;
}

// Constructor: by default closing the window goes through the game.
// 0x00401be0
CMainFrame::CMainFrame()
{
    m_notifyGameOnClose = TRUE;
}

// Destructor: nothing by hand.
// 0x00401c90
CMainFrame::~CMainFrame()
{
}

// Before the window is created: no maximise box, no resizable border, and no document name in the title.
// 0x00401d00
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    cs.style &= ~(WS_MAXIMIZEBOX | WS_THICKFRAME | FWS_ADDTOTITLE);
    return CFrameWnd::PreCreateWindow(cs);
}

// WM_CREATE: opens the Hatchery's registry key, restores the window position (default 256, 128; reset if
// off screen) and sizes the window for a 320 x 240 client area below the caption and menu.
// 0x00401d20
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    if (!m_registry.OpenUser("Gameware Development", "Creatures 1\\Hatchery", "1.0"))
        return -1;

    POINT pos;
    POINT def;
    def.x = 256;
    def.y = 128;
    m_registry.GetPoint(FALSE, "Location", &pos, &def);

    if (pos.x >= GetSystemMetrics(SM_CXFULLSCREEN) || pos.y >= GetSystemMetrics(SM_CYFULLSCREEN))
        pos = def;

    // REVIEW-QUIRK R-HAT-14: the height adds only one dialog-frame border, while the width adds two. The
    // client area may come out a few pixels short of 240, so the centred scene loses a row or two at the top
    // and bottom (OnSize centres it with a negative offset).
    int cx = GetSystemMetrics(SM_CXDLGFRAME) * 2 + 320;
    int cy = GetSystemMetrics(SM_CYCAPTION);
    cy += GetSystemMetrics(SM_CYMENU);
    cy += 240;
    cy += GetSystemMetrics(SM_CYDLGFRAME);

    if (!SetWindowPos(&wndTop, pos.x, pos.y, cx, cy, SWP_SHOWWINDOW))
        return -1;

    return 0;
}

// WM_DESTROY: stores the window's top-left corner in the registry.
// REVIEW-QUIRK R-HAT-15: the position is clamped to x 0..640 and y 0..330, numbers made for a 640 x 480
// screen; on a larger screen a window placed further right or down comes back at 640 / 330 next time.
// 0x00401e20
void CMainFrame::OnDestroy()
{
    CRect rect;
    GetWindowRect(&rect);
    if (rect.left < 0)
        rect.left = 0;
    else if (rect.left > 640)
        rect.left = 640;
    if (rect.top < 0)
        rect.top = 0;
    else if (rect.top > 330)
        rect.top = 330;
    POINT pos;
    pos.x = rect.left;
    pos.y = rect.top;
    m_registry.SetPoint(FALSE, "Location", &pos);
    CFrameWnd::OnDestroy();
}

// WM_QUERYNEWPALETTE: lets the view realise its palette; if it reports nothing realised, tells all child
// windows that the palette changed.
// 0x00401ea0
BOOL CMainFrame::OnQueryNewPalette()
{
    CView* pView = GetActiveView();
    if (pView == NULL)
        return FALSE;

    BOOL realized = (BOOL)pView->SendMessage(WM_QUERYNEWPALETTE);
    if (!realized)
        SendMessageToDescendants(WM_PALETTECHANGED, (WPARAM)pView->GetSafeHwnd(), 0, TRUE, FALSE);
    return realized;
}

// WM_PALETTECHANGED: passes the news on to every child window.
// 0x00401f00
void CMainFrame::OnPaletteChanged(CWnd* pFocusWnd)
{
    SendMessageToDescendants(WM_PALETTECHANGED, (WPARAM)pFocusWnd->GetSafeHwnd(), 0, TRUE, FALSE);
}

// WM_CLOSE: while connected to the game, asks the game to unload the Hatchery and does NOT close the
// window itself; the game's release of "Hatchery.OLE" (CToolOLE::OnFinalRelease) clears the flag and
// posts WM_CLOSE again, which then closes normally.
// REVIEW-BUG R-HAT-16: if the link to the game was never made (Connect failed) or is broken, SendQuit
// does nothing and the flag is never cleared, so the close box and "Exit" do nothing: the window cannot
// be closed. GetActiveDocument() is also used without a NULL check.
// 0x00401f30
void CMainFrame::OnClose()
{
    if (m_notifyGameOnClose) {
        ((CHatcheryDoc*)GetActiveDocument())->SendQuit();
        return;
    }
    CFrameWnd::OnClose();
}
