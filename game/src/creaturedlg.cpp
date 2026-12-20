// ---- Overview (plain English) ----
// The "creature's eye" window: a small floating window (128 x 96 pixels) showing a
// close-up of the world around the selected creature, or of whatever it is looking
// at or reaching for. It has its own small CWorldWnd renderer. Every game tick SFCDoc
// calls Update_0040a000, which glides the close-up towards its target 16 pixels at a
// time (or jumps if the target is far away). The window position is remembered in
// the registry ("EyePosn"). It is opened and closed from a toolbar button / menu
// command through SFCDoc::OnCreatureView.
// Creatures.exe (Creatures 1) the "creature's eye" window (reconstruction). Class declaration: src/display.h.
// A small popup (CWnd) holding a 128 x 96 CWorldWnd that follows the selected creature (or what it looks at); its
// position is kept in the registry value "EyePosn". Compiler-generated, not reconstructed as source: the scalar
// deleting destructor 0x00409bf0, the CWnd base construction / destruction, the vtable stores and the EH funclets.
#include <windows.h>
#include <string.h>
#include "display.h"
#include "creature.h"
#include "registry.h"

// RE_CLASS(CreatureDialog)
// RE_HOOK(CreatureDialog, 0x00409b20)
// RE_HOOK(~CreatureDialog, 0x00409c10)
// RE_HOOK(UpdateTitle, 0x00409c80)
// RE_HOOK(Refresh, 0x00409d50)
// RE_HOOK(GetMessageMap, 0x00409d80)
// RE_HOOK(OnPaint, 0x00409d90)
// RE_HOOK(Create_bc, 0x00409e00)
// RE_HOOK(Close, 0x00409f50)
// RE_HOOK(OnSize, 0x00409f90)
// RE_HOOK(OnPaletteChanged, 0x00409fc0)
// RE_HOOK(OnQueryNewPalette, 0x00409fe0)
// RE_HOOK(Update_0040a000, 0x0040a000)

// MFC plumbing: unhandled messages go on to the plain CWnd handlers.
static const AFX_MSGMAP* __stdcall CreatureDialog_GetBaseMessageMap()  // 0x00409d70
{
    return &CWnd::messageMap;
}

// Message table: painting, resizing and the two palette messages.
// 0x004332a8
static const AFX_MSGMAP_ENTRY CreatureDialog_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)&CreatureDialog::OnPaint},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CreatureDialog::OnSize},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CreatureDialog::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CreatureDialog::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CreatureDialog::messageMap = {&CreatureDialog_GetBaseMessageMap, CreatureDialog_messageEntries};

// Creates the close-up renderer: a 128 x 96 world view starting at the selected
// creature's position, using the game palette. 0x62627562 is the four letters
// "bubb" stored as a number (an id tag for this view).
// Assumes a creature is selected (g_pointer not NULL); the menu command is only
// enabled then.
// 0x00409b20
CreatureDialog::CreatureDialog()
{
    m_y = 0;
    m_x = 0;
    m_tracking = FALSE;
    m_worldWnd = new CWorldWnd(this, g_pointer->GetX(), g_pointer->GetY(), 0x80, 0x60, &g_gamePalette, FALSE, 0x62627562);
}

// Frees the close-up renderer.
// 0x00409c10
CreatureDialog::~CreatureDialog()
{
    delete m_worldWnd;
}

// Sets the title to "<string 0xef26> - <creature's name>" (register slot 1).
// Assumes g_pointer is a creature.
// 0x00409c80
void CreatureDialog::UpdateTitle()
{
    char name[256];
    strcpy(name, ((Creature*)g_pointer)->m_register.m_strings[1]);
    CString title;
    title.LoadString(0xef26);
    title += " - ";
    title += name;
    SetWindowText(title);
}

// Called when the selected creature changes: new title, and the next update jumps
// straight to the new target instead of gliding.
// 0x00409d50
void CreatureDialog::Refresh()
{
    UpdateTitle();
    m_tracking = FALSE;
}

// MFC plumbing: returns this class's message table.
// 0x00409d80
const AFX_MSGMAP* CreatureDialog::GetMessageMap() const
{
    return &CreatureDialog::messageMap;
}

// Repaints the window by copying the close-up renderer's picture into it.
// 0x00409d90
void CreatureDialog::OnPaint()
{
    // CPaintDC ctor = thunk 0x0043111c (MFC40 ordinal 421); its dtor (ordinal 662)
    // is the unwind funclet FUN_00409de4. The SEH frame (state -1 -> 0 while dc
    // is alive -> -1) is compiler-generated from this local.
    CPaintDC dc(this);                 // 0x54 bytes: CDC 0x10 + m_hWnd 4 + PAINTSTRUCT 0x40
    m_worldWnd->Draw(&dc);             // m_worldWnd at +0x40; CWorldWnd::Draw 0x0041eb70 (CDC*)
}

// Creates the window: a popup with a title bar, owned by the main window, sized so
// that its inside is exactly 128 x 96. It is placed at the saved "EyePosn"
// position, or at the top-left corner when the saved position is off the screen.
// 0x00409e00
BOOL CreatureDialog::Create_bc(LPCSTR title)
{
    SIZE pos;
    pos.cx = 0;
    pos.cy = 0;
    HICON icon = AfxGetApp()->LoadIcon(0x80);
    HCURSOR cursor = AfxGetApp()->LoadStandardCursor(IDC_ARROW);
    BOOL ok = CreateEx(0, AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW, cursor, 0, icon), title, WS_POPUP | WS_VISIBLE | WS_CAPTION,
                       0, 0, 0, 0, g_mainFrame->m_hWnd, 0);
    CRect rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = 0x80;
    rect.bottom = 0x60;
// Grows the rectangle to include the title bar and borders.
    CalcWindowRect(&rect);
    g_registry.GetSize(FALSE, "EyePosn", &pos, pos.cx, pos.cy);
// Only too-large positions are caught; a negative (off to the left/top) saved
// position is used as it is.
    if (pos.cx >= GetSystemMetrics(SM_CXFULLSCREEN) || pos.cy >= GetSystemMetrics(SM_CYFULLSCREEN))
    {
        pos.cx = 0;
        pos.cy = 0;
    }
    rect.right += pos.cx - rect.left;
    rect.bottom += pos.cy - rect.top;
    rect.left = pos.cx;
    rect.top = pos.cy;
    MoveWindow(&rect);
    UpdateTitle();
    return ok;
}

// Saves the window's top-left corner as "EyePosn", then destroys the window.
// 0x00409f50
void CreatureDialog::Close()
{
    CRect rect;
    GetWindowRect(&rect);

    SIZE pos;
    pos.cx = rect.left;
    pos.cy = rect.top;
    g_registry.SetSize(FALSE, "EyePosn", pos);

    DestroyWindow();
}

// Resize: default handling, then the renderer adapts its bitmap to the new size.
// 0x00409f90
void CreatureDialog::OnSize(UINT nType, int cx, int cy)
{
    Default();
    m_worldWnd->Resize(nType, cx, cy);
}

// Another window changed the palette: let the renderer re-map its colours.
// 0x00409fc0
void CreatureDialog::OnPaletteChanged(CWnd* focus)
{
    CWnd::OnPaletteChanged(focus);
    if (this != focus)
        m_worldWnd->OnPaletteChanged(focus);
}

// This window got the focus: re-apply the game palette.
// 0x00409fe0
BOOL CreatureDialog::OnQueryNewPalette()
{
    CWnd::OnQueryNewPalette();
    return m_worldWnd->RealizePalette();
}

// Called every game tick: picks the point to look at and moves the close-up there.
// The point is the creature's own centre, unless it has a target, is awake
// (m_value115 is the "asleep" flag) and the target is inside the world (y up to
// 1200): then it is the target's centre.
// 0x0040a000
void CreatureDialog::Update_0040a000()
{
    if (!g_pointer)
        return;

    Skeleton* skeleton = (Skeleton*)g_pointer;
    int x;
    int y;

    if (skeleton->m_target == NULL || skeleton->m_value115 != 0 || skeleton->m_targetY > 0x4b0) {
        x = g_pointer->GetWidth() / 2 + g_pointer->GetX();
        WrapX(&x);
        y = g_pointer->GetHeight() / 2 + g_pointer->GetY();
    } else {
        x = skeleton->m_targetX;
        y = skeleton->m_targetY;
    }

// The world is 8352 (0x20a0) pixels wide and wraps round: take the short way
// round, so dx is never more than half the width (0x1050).
// REVIEW-QUIRK R-GE-16: only dx is wrapped. When the short way crosses the seam,
// m_x is stepped by 16 in that direction but then compared with the unwrapped x
// below, which is on the other side of the world, so m_x snaps straight to x.
// Near the seam the close-up jumps instead of gliding.
    int dx = x - m_x;
    if (dx < -0x1050)
        dx += 0x20a0;
    else if (dx > 0x1050)
        dx -= 0x20a0;

// First update after a change, or the target is more than 640 pixels away: jump.
    if (!m_tracking || abs(dx) > 0x280) {
        m_y = y;
        m_x = x;
        m_tracking = TRUE;
    } else {
// Otherwise glide 16 pixels per tick in x and y, without overshooting.
        if (dx > 0) {
            m_x = m_x + 0x10;
            if (x < m_x)
                m_x = x;
        } else if (dx < 0) {
            m_x = m_x - 0x10;
            if (m_x < x)
                m_x = x;
        }

        if (m_y < y) {
            m_y = m_y + 0x10;
            if (y < m_y)
                m_y = y;
        } else if (y < m_y) {
            m_y = m_y - 0x10;
            if (m_y < y)
                m_y = y;
        }
    }

// Centre the 128 x 96 view rectangle on (m_x, m_y) and redraw it.
    m_worldWnd->m_viewRect.left = m_x - 0x40;
    m_worldWnd->m_viewRect.top = m_y - 0x30;
    m_worldWnd->m_viewRect.right = m_worldWnd->m_viewRect.left + 0x80;
    m_worldWnd->m_viewRect.bottom = m_worldWnd->m_viewRect.top + 0x60;
    m_worldWnd->RedrawRect(m_worldWnd->m_viewRect.left,
                           m_worldWnd->m_viewRect.top,
                           m_worldWnd->m_viewRect.right,
                           m_worldWnd->m_viewRect.bottom);
}
