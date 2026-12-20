// ---- Overview (plain English) ----
// SFCView is the MFC "view" of the world document: the client area of the main window where the
// world is shown. The drawing itself is done by its helper CWorldWnd (worldwnd.cpp). The view:
//   - records the mouse position and clicks, which the hand (the player's on-screen pointer object)
//     picks up on the next world tick, and passes typed keys to the keyboard queue;
//   - drives the scroll bars, which work like a "nudge" control: the thumb sits in the middle and
//     moving it scrolls the world by that amount (the world wraps around left / right);
//   - decides whether the view keeps following the selected creature;
//   - mutes the game when it loses focus, unless the CAOS command SNDF CONS asked for sound always.
//
// Creatures.exe (Creatures 1) world view (reconstruction). Class declaration: src/sfcview.h.
// IMPLEMENT_DYNCREATE(SFCView, CView) and its message map expanded (MFC 4.0, _AFXDLL). Compiler-generated, not
// reconstructed as source: 0x00407860 / 0x00407870 the AFX_CLASSINIT initializer (static object below), 0x004079f0
// scalar deleting destructor and the EH funclets.
#include <windows.h>
#include "sfcview.h"
#include "display.h"
#include "registry.h"
#include "skeleton.h"
#include "soundmanager.h"
#include "blackboard.h"
#include "sfcdoc.h"
#include "object.h"

// RE_CLASS(SFCView)
// RE_HOOK(CreateObject, 0x004077e0)
// RE_HOOK(GetRuntimeClass, 0x00407880)
// RE_HOOK(GetMessageMap, 0x004078a0)
// RE_HOOK(SFCView, 0x004078b0)
// RE_HOOK(~SFCView, 0x00407a10)
// RE_HOOK(PreCreateWindow, 0x00407ac0)
// RE_HOOK(OnInitialUpdate, 0x00407b20)
// RE_HOOK(OnDraw, 0x00407b40)
// RE_HOOK(GetMouseWorldPos, 0x00407b50)
// RE_HOOK(OnSize, 0x00407b90)
// RE_HOOK(OnPaletteChanged, 0x00407bc0)
// RE_HOOK(OnQueryNewPalette, 0x00407be0)
// RE_HOOK(OnMouseMove, 0x00407c00)
// RE_HOOK(OnLButtonDown, 0x00407c40)
// RE_HOOK(OnRButtonDown, 0x00407c80)
// RE_HOOK(OnChar, 0x00407ca0)
// RE_HOOK(UpdateScrollRanges, 0x00407cc0)
// RE_HOOK(OnHScroll, 0x00407d20)
// RE_HOOK(OnVScroll, 0x00407df0)
// RE_HOOK(OnViewSize, 0x00407ec0)
// RE_HOOK(OnUpdateViewSize, 0x00407f00)
// RE_HOOK(SoundOn, 0x00407f40)
// RE_HOOK(SoundOff, 0x00407f70)
// RE_HOOK(SoundAlways, 0x00407f90)
// RE_HOOK(SoundForeground, 0x00407fc0)
// RE_HOOK(OnSetFocus, 0x00407ff0)
// RE_HOOK(OnKillFocus, 0x00408020)
// RE_HOOK(SuspendFollowing, 0x00408050)
// RE_HOOK(TickFollowing, 0x004080a0)
// RE_HOOK(FollowSelection, 0x00408120)
// RE_HOOK(OnFollow, 0x00408160)
// RE_HOOK(OnUpdateFollow, 0x004081b0)
// RE_HOOK(OnSmoothScrolling, 0x00408200)
// RE_HOOK(OnUpdateSmoothScrolling, 0x00408260)

// MFC run-time class plumbing: SFCView derives from CView.
static CRuntimeClass* __stdcall SFCView_GetBaseClass()  // 0x00407850
{
    return RUNTIME_CLASS(CView);
}

const CRuntimeClass SFCView::classSFCView = {"SFCView", sizeof(SFCView), 0xFFFF, &SFCView::CreateObject, &SFCView_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_SFCView(RUNTIME_CLASS(SFCView));

// MFC message-map plumbing: mouse, keyboard, scroll bar, focus and View menu messages.
static const AFX_MSGMAP* __stdcall SFCView_GetBaseMessageMap()  // 0x00407890
{
    return &CView::messageMap;
}

// 0x00432c58
static const AFX_MSGMAP_ENTRY SFCView_messageEntries[] = {
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&SFCView::OnSize},
    {WM_LBUTTONDOWN, 0, 0, 0, AfxSig_vwp, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&SFCView::OnLButtonDown},
    {WM_RBUTTONDOWN, 0, 0, 0, AfxSig_vwp, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&SFCView::OnRButtonDown},
    {WM_CHAR, 0, 0, 0, AfxSig_vwww, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&SFCView::OnChar},
    {WM_COMMAND, CN_COMMAND, 32774, 32774, AfxSig_vv, (AFX_PMSG)&SFCView::OnViewSize},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32774, 32774, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCView::OnUpdateViewSize},
    {WM_MOUSEMOVE, 0, 0, 0, AfxSig_vwp, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&SFCView::OnMouseMove},
    {WM_HSCROLL, 0, 0, 0, AfxSig_vwwW, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&SFCView::OnHScroll},
    {WM_VSCROLL, 0, 0, 0, AfxSig_vwwW, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&SFCView::OnVScroll},
    {WM_SETFOCUS, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&SFCView::OnSetFocus},
    {WM_KILLFOCUS, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&SFCView::OnKillFocus},
    {WM_COMMAND, CN_COMMAND, 32783, 32783, AfxSig_vv, (AFX_PMSG)&SFCView::OnFollow},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32783, 32783, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCView::OnUpdateFollow},
    {WM_COMMAND, CN_COMMAND, 32866, 32866, AfxSig_vv, (AFX_PMSG)&SFCView::OnSmoothScrolling},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 32866, 32866, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCView::OnUpdateSmoothScrolling},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP SFCView::messageMap = {&SFCView_GetBaseMessageMap, SFCView_messageEntries};

// Half the scroll-bar ranges: small (normal) view by default; OnViewSize switches to the big values.
int SFCView::s_scrollHeight = 0xfa;
int SFCView::s_scrollWidth = 400;

// Factory used by MFC's document template to create the view.
// 0x004077e0
CObject* __stdcall SFCView::CreateObject()
{
    return new SFCView;
}

// Returns SFCView's run-time class description.
// 0x00407880
CRuntimeClass* SFCView::GetRuntimeClass() const
{
    return (CRuntimeClass*)&SFCView::classSFCView;
}

// Returns SFCView's message table.
// 0x004078a0
const AFX_MSGMAP* SFCView::GetMessageMap() const
{
    return &SFCView::messageMap;
}

// Constructor: becomes g_view, reads the maximum view size (default 700 x 350) and the smooth-scroll
// setting from the registry, creates the CWorldWnd that draws the world, and starts out following
// the selected creature with sound on.
// 0x004078b0
SFCView::SFCView()
{
    if (g_view == NULL) {
        g_view = this;
    }
    SIZE size = { 700, 350 };
    BOOL smooth = FALSE;
    g_registry.GetSize(TRUE, "MaxViewSize", &size, size.cx, size.cy);
    g_registry.GetInt(TRUE, "SmoothScrolling", &smooth, smooth);
    m_worldWnd = new CWorldWnd(this, 0, 0, size.cx, size.cy, &g_gamePalette, smooth, 0);
    m_clicks = 0;
    m_followDelay = 0;
    m_followState = 2;
    m_mouse.x = 0;
    m_mouse.y = 0;
    m_soundOn = TRUE;
    m_soundAlways = TRUE;
    m_hasFocus = TRUE;
}

// Destructor: remembers the view size and smooth-scroll setting in the registry and deletes the
// CWorldWnd.
// 0x00407a10
SFCView::~SFCView()
{
    g_registry.SetSize(TRUE, "MaxViewSize", m_worldWnd->m_maxViewSize);
    g_registry.SetInt(TRUE, "SmoothScrolling", m_worldWnd->m_smoothScrolling);
    // REVIEW-QUIRK R-GD-25: m_worldWnd is used on the two lines above before this NULL check, so the
    // check could never help. (It is never NULL in practice.)
    if (m_worldWnd != NULL) {
        m_worldWnd->~CWorldWnd();
        ::operator delete(m_worldWnd);
    }
}

// Registers a window class with the game's own icon (0x80) and cursor (0x84) for the view.
// 0x00407ac0
BOOL SFCView::PreCreateWindow(CREATESTRUCT& cs)
{
    // Ordinal_1035 (AfxGetApp) x2: the CWinApp::LoadIcon / LoadCursor inlines evaluate
    // AfxGetApp() for an unused 'this', so the calls survive with their results discarded.
    AfxGetApp();
    AfxGetApp();
    HICON icon = ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(0x80), RT_GROUP_ICON), MAKEINTRESOURCE(0x80));
    HCURSOR cursor = ::LoadCursor(AfxFindResourceHandle(MAKEINTRESOURCE(0x84), RT_GROUP_CURSOR), MAKEINTRESOURCE(0x84));
    cs.lpszClass = AfxRegisterWndClass(CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW, cursor, NULL, icon);
    return CView::PreCreateWindow(cs);
}

// First display: shows both scroll bars and centres their thumbs.
// 0x00407b20
void SFCView::OnInitialUpdate()
{
    EnableScrollBarCtrl(SB_BOTH, TRUE);
    UpdateScrollRanges();
    CView::OnInitialUpdate();
}

// Windows asked for a repaint: the CWorldWnd redraws everything visible.
// 0x00407b40
void SFCView::OnDraw(CDC* dc)
{
    m_worldWnd->Draw(dc);
}

// Converts the last known mouse position from window pixels to world coordinates.
// 0x00407b50
void SFCView::GetMouseWorldPos(int* x, int* y)
{
    POINT p;
    m_worldWnd->ViewToWorld(&p, &m_mouse);
    *x = p.x;
    *y = p.y;
}

// The window was resized: lets the CWorldWnd resize its off-screen bitmap.
// 0x00407b90
void SFCView::OnSize(UINT nType, int cx, int cy)
{
    CView::OnSize(nType, cx, cy);
    m_worldWnd->Resize(nType, cx, cy);
}

// Another window changed the system palette (256-colour displays): remap our colours, unless the
// change was ours.
// 0x00407bc0
void SFCView::OnPaletteChanged(CWnd* focus)
{
    CView::OnPaletteChanged(focus);
    if (this != focus) {
        m_worldWnd->OnPaletteChanged(focus);
    }
}

// We are getting the focus on a 256-colour display: put our palette back in.
// 0x00407be0
BOOL SFCView::OnQueryNewPalette()
{
    CView::OnQueryNewPalette();
    return m_worldWnd->RealizePalette();
}

// Remembers where the mouse is. While paused, the standard arrow cursor is shown (the hand does not
// move then).
// 0x00407c00
void SFCView::OnMouseMove(UINT nFlags, CPoint point)
{
    if (g_0043a15c != 0) {
        SetCursor(LoadCursor(NULL, IDC_ARROW));
    }
    m_mouse.x = point.x;
    m_mouse.y = point.y;
}

// Left click: flagged in m_clicks for the hand to handle on the next tick. Shift + left click
// (developers only) also sets bit 2, used by the editing tools.
// 0x00407c40
void SFCView::OnLButtonDown(UINT nFlags, CPoint point)
{
    Default();
    m_clicks |= 1;
    if ((nFlags & MK_SHIFT) && g_app->m_privileges) {
        m_clicks |= 4;
    }
}

// Right click: flagged in m_clicks (bit 1) for the hand, or to drop an object being placed.
// 0x00407c80
void SFCView::OnRButtonDown(UINT nFlags, CPoint point)
{
    Default();
    m_clicks |= 2;
}

// Typed character: queued for the keyboard handling done in the world tick.
// 0x00407ca0
void SFCView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    Default();
    PushKey((char)nChar);
}

// Sets both scroll ranges to 0..2 * half-range and puts the thumbs in the middle, so a scroll bar
// shows "how far you nudged" rather than an absolute position in the world.
// 0x00407cc0
void SFCView::UpdateScrollRanges()
{
    SetScrollRange(SB_HORZ, 0, 2 * s_scrollWidth, FALSE);
    SetScrollRange(SB_VERT, 0, 2 * s_scrollHeight, FALSE);
    SetScrollPos(SB_HORZ, s_scrollWidth, TRUE);
    SetScrollPos(SB_VERT, s_scrollHeight, TRUE);
}

// Horizontal scroll bar: arrows move 16 pixels, page clicks half a range; dragging moves to the
// thumb position. Any scrolling stops the view following the creature until it is back in view.
// The world is scrolled by the change of thumb position (wrapping round the world).
// 0x00407d20
void SFCView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    int old = GetScrollPos(SB_HORZ);
    SuspendFollowing(TRUE);
    int pos = old;
    switch (nSBCode) {
    case SB_LINELEFT:
        pos = old - 0x10;
        break;
    case SB_LINERIGHT:
        pos = old + 0x10;
        break;
    case SB_PAGELEFT:
        pos = old - s_scrollWidth / 2;
        break;
    case SB_PAGERIGHT:
        pos = old + s_scrollWidth / 2;
        break;
    case SB_THUMBPOSITION:
        pos = nPos;
        break;
    case SB_THUMBTRACK:
        pos = nPos;
        break;
    case SB_LEFT:
        pos = 0;
        break;
    case SB_RIGHT:
        pos = s_scrollWidth * 2;
        break;
    }
    if (pos > s_scrollWidth * 2) {
        pos = s_scrollWidth * 2;
    } else if (pos < 0) {
        pos = 0;
    }
    if (pos != old) {
        int moved = m_worldWnd->ScrollX(pos - old);
        SetScrollPos(SB_HORZ, old + moved, TRUE);
    }
}

// Vertical scroll bar: the same, but the world does not wrap vertically, so the scroll may stop
// short; the thumb is placed where the world actually got to.
// 0x00407df0
void SFCView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    int old = GetScrollPos(SB_VERT);
    SuspendFollowing(TRUE);
    int pos = old;
    switch (nSBCode) {
    case SB_LINEUP:
        pos = old - 0x10;
        break;
    case SB_LINEDOWN:
        pos = old + 0x10;
        break;
    case SB_PAGEUP:
        pos = old - s_scrollHeight / 2;
        break;
    case SB_PAGEDOWN:
        pos = old + s_scrollHeight / 2;
        break;
    case SB_THUMBPOSITION:
        pos = nPos;
        break;
    case SB_THUMBTRACK:
        pos = nPos;
        break;
    case SB_TOP:
        pos = 0;
        break;
    case SB_BOTTOM:
        pos = s_scrollHeight * 2;
        break;
    }
    if (pos > s_scrollHeight * 2) {
        pos = s_scrollHeight * 2;
    } else if (pos < 0) {
        pos = 0;
    }
    if (pos != old) {
        int scrolled = m_worldWnd->ScrollY(pos - old);
        SetScrollPos(SB_VERT, old + scrolled, TRUE);
    }
}

// View / Big view: toggles the scroll-bar ranges between the small (400 x 250 each way) and the big
// (the whole world: 0x1050 = half of the 0x20a0-pixel width, 0x4b0 = the full height) settings.
// 0x00407ec0
void SFCView::OnViewSize()
{
    if (s_scrollHeight == 0xfa) {
        s_scrollHeight = 0x4b0;
        s_scrollWidth = 0x1050;
    } else {
        s_scrollHeight = 0xfa;
        s_scrollWidth = 400;
    }
    UpdateScrollRanges();
}

// Ticks "big view"; greyed out while paused.
// 0x00407f00
void SFCView::OnUpdateViewSize(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(s_scrollHeight == 0x4b0);
    pCmdUI->Enable(!g_0043a15c);
}

// CAOS "SNDF ON": sound wanted. Unmutes now unless we are in the background and only foreground
// sound was asked for.
// 0x00407f40
void SFCView::SoundOn()
{
    m_soundOn = TRUE;
    if (m_soundAlways == 0 && m_hasFocus == 0) {
        return;
    }
    g_soundManager->Unmute();
    return;
}

// CAOS "SNDF OFF": mutes all sound.
// 0x00407f70
void SFCView::SoundOff()
{
    m_soundOn = FALSE;
    g_soundManager->Mute();
}

// CAOS "SNDF CONS": keep playing sound while the game is in the background.
// 0x00407f90
void SFCView::SoundAlways()
{
    if (m_soundAlways) {
        return;
    }
    m_soundAlways = TRUE;
    if (m_soundOn && !m_hasFocus) {
        g_soundManager->Unmute();
    }
}

// CAOS "SNDF FORE": sound only while the game has the focus (mutes now if it doesn't).
// 0x00407fc0
void SFCView::SoundForeground()
{
    if (m_soundAlways == 0) {
        return;
    }
    m_soundAlways = 0;
    if (m_soundOn == 0) {
        return;
    }
    if (m_hasFocus != 0) {
        return;
    }
    g_soundManager->Mute();
}

// The game window got the focus: unmute if sound was only muted because we were in the background.
// 0x00407ff0
void SFCView::OnSetFocus(CWnd* pOldWnd)
{
    Default();
    m_hasFocus = TRUE;
    if (!m_soundAlways && m_soundOn) {
        g_soundManager->Unmute();
    }
}

// The game window lost the focus: mute, unless sound is wanted in the background too.
// 0x00408020
void SFCView::OnKillFocus(CWnd* pNewWnd)
{
    CView::OnKillFocus(pNewWnd);
    m_hasFocus = FALSE;
    if (!m_soundAlways && m_soundOn) {
        g_soundManager->Mute();
    }
}

// Stops the view from following the selected creature. With resume = TRUE it is only "suspended":
// once the creature has stayed in view for 20 ticks, following starts again (TickFollowing).
// 0x00408050
void SFCView::SuspendFollowing(BOOL resume)
{
    if (m_followState == 0) return;
    m_followState = resume ? 1 : 0;
    m_worldWnd->StopScrolling();
    m_followDelay = 0;
    InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
}

// Called every world tick: performs one step of any smooth scroll in progress; otherwise either
// counts how long the creature has been in view (when suspended) or moves the view after it.
// 0x004080a0
void SFCView::TickFollowing()
{
    if (m_worldWnd->SmoothScrollStep() != 0)
        return;

    if (m_followState == 1) {
        if (m_worldWnd->IsPointerInView() == 0) {
            m_followDelay = 0;
            return;
        }
        m_followDelay = m_followDelay + 1;
        if (m_followDelay == 20) {
            UpdateScrollRanges();
            m_followState = 2;
            InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
            return;
        }
    } else {
        if (m_followState != 2)
            return;
        m_worldWnd->FollowPointer();
    }
}

// A creature was just selected: unless following is switched off, recentre the scroll bars and
// glide to the creature.
// 0x00408120
void SFCView::FollowSelection()
{
    if (m_followState != 0) {
        UpdateScrollRanges();
        m_followState = 2;
        m_worldWnd->SmoothToPointer();
    }
    InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
}

// View / Follow: toggles following the selected creature on and off.
// 0x00408160
void SFCView::OnFollow()
{
    if (m_followState == 2) {
        SuspendFollowing(FALSE);
        return;
    }
    UpdateScrollRanges();
    m_followState = 2;
    m_worldWnd->SmoothToPointer();
    InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
}

// Ticks "follow" while following; only available with a creature selected and the world running.
// 0x004081b0
void SFCView::OnUpdateFollow(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_followState == 2);
    if (g_pointer == NULL || g_0043a15c != 0) {
        pCmdUI->Enable(FALSE);
        return;
    }
    pCmdUI->Enable(TRUE);
    return;
}

// View / Smooth scrolling: toggles it. When switched on, the main window is "resized" to its own
// size; this makes Windows ask CMainFrame::OnGetMinMaxInfo again, which limits the window size only
// while smooth scrolling is on, so a window that is now too big shrinks to the allowed size.
// 0x00408200
void SFCView::OnSmoothScrolling()
{
    m_worldWnd->m_smoothScrolling = (m_worldWnd->m_smoothScrolling == 0);
    if (m_worldWnd->m_smoothScrolling != 0) {
        CWnd* frame = (CWnd*)g_mainFrame;
        RECT rect;
        ::GetWindowRect(frame->m_hWnd, &rect);
        frame->SetWindowPos(&CWnd::wndTop, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                            SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    }
}

// Ticks "smooth scrolling"; greyed out while paused.
// 0x00408260
void SFCView::OnUpdateSmoothScrolling(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_worldWnd->m_smoothScrolling);
    pCmdUI->Enable(!g_0043a15c);
}
