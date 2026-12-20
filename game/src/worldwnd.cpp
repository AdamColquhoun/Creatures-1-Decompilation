// ---- Overview (plain English) ----
// CWorldWnd draws the world. It keeps an off-screen 256-colour picture (a DIB section) the size of
// the view; drawing code writes pixels straight into it (m_bits), then the changed part is copied
// to the window with BitBlt. It also handles scrolling: the world is 8352 x 1200 pixels (0x20a0 x
// 0x4b0) and wraps around horizontally, so a view rectangle whose right edge passes 8352 continues
// at x = 0. Scrolling can be instant (JumpTo), or "smooth", gliding with acceleration and braking
// (ScrollTo + SmoothScrollStep, one step per world tick), and the view can follow the selected
// creature (FollowPointer). Throughout, "pointer" in a function name means g_pointer, the selected
// creature, not the mouse.
//
// Creatures.exe (Creatures 1) world window (reconstruction): CWorldWnd draws the world into an 8-bit DIB section and
// scrolls the view over the 0x20a0-wide (wrapping) and 0x4b0-high world. Class declaration: src/sfcview.h.
// Not source: the compiler-generated out-of-line CPen destructors 0x00420770 (scalar deleting) / 0x004207e0 that Render's
// pen uses (vtable 0x004341a8).
#include <windows.h>
#include <string.h>
#include "sfcview.h"
#include "display.h"
#include "object.h"
#include "skeleton.h"
#include "gallery.h"
#include "mapdata.h"
#include "entity.h"

// RE_CLASS(CWorldWnd)
// RE_HOOK(CWorldWnd, 0x0041ea90)
// RE_HOOK(~CWorldWnd, 0x0041eb40)
// RE_HOOK(Draw, 0x0041eb70)
// RE_HOOK(Resize, 0x0041eba0)
// RE_HOOK(OnPaletteChanged, 0x0041ec00)
// RE_HOOK(RealizePalette, 0x0041ec20)
// RE_HOOK(RedrawRect, 0x0041eca0)
// RE_HOOK(PaintRect, 0x0041ed80)
// RE_HOOK(Render, 0x0041ee20)
// RE_HOOK(RenderWorld, 0x0041f0f0)
// RE_HOOK(WorldToView, 0x0041f300)
// RE_HOOK(ViewToWorld, 0x0041f390)
// RE_HOOK(Scroll, 0x0041f3d0)
// RE_HOOK(ScrollX, 0x0041f3f0)
// RE_HOOK(ScrollY, 0x0041f420)
// RE_HOOK(ScrollBy, 0x0041f450)
// RE_HOOK(StopScrolling, 0x0041f5d0)
// RE_HOOK(IsPointerInView, 0x0041f630)
// RE_HOOK(ScrollTo, 0x0041f710)
// RE_HOOK(SmoothToPointer, 0x0041f820)
// RE_HOOK(JumpToPointer, 0x0041f8e0)
// RE_HOOK(JumpToObject, 0x0041f9a0)
// RE_HOOK(FollowPointer, 0x0041fa50)
// RE_HOOK(SmoothScrollStep, 0x0041fc50)
// RE_HOOK(JumpTo, 0x0041fe00)
// RE_HOOK(CreateSurface, 0x0041fee0)
// RE_HOOK(ReleaseSurface, 0x0041ff40)
// RE_HOOK(CreateBitmap, 0x0041ffa0)
// RE_HOOK(SyncPalette, 0x00420070)

// Constructor: remembers the owning view, the maximum view size and the palette, places the view at
// (x, y), creates the off-screen drawing surface and clears the scroll state.
// 0x0041ea90
CWorldWnd::CWorldWnd(CWnd* view, int x, int y, int cx, int cy, GamePalette* palette, BOOL smooth, int overlayFile)
{
    m_view = view;
    m_maxViewSize.cx = cx;
    m_maxViewSize.cy = cy;
    m_palette = palette;
    m_ready = FALSE;
    m_viewRect.top = y;
    m_viewRect.left = x;
    m_viewRect.right = x + cx;
    m_viewRect.bottom = y + cy;
    SetRectEmpty(&m_dirty);
    CreateSurface();
    m_scrollLeft.x = 0;
    m_scrollLeft.y = 0;
    m_scrollSpeed.x = 0;
    m_scrollSpeed.y = 0;
    m_followed = NULL;
    m_overlayFile = overlayFile;
    m_overlay = NULL;
    m_smoothScrolling = smooth;
}

// Destructor: releases the overlay picture and the drawing surface.
// 0x0041eb40
CWorldWnd::~CWorldWnd()
{
    if (m_overlay != NULL) {
        m_overlay->Release();
    }
    m_ready = FALSE;
    ReleaseSurface();
}

// Full repaint (WM_PAINT): from now on drawing is allowed (m_ready) and the whole view is drawn.
// 0x0041eb70
void CWorldWnd::Draw(CDC* dc)
{
    m_ready = TRUE;
    PaintRect(dc, m_viewRect);
}

// The window changed size: makes a new off-screen bitmap of the new size (width rounded up to a
// multiple of 4, which is how Windows lays out 8-bit bitmap rows) and resizes the view rectangle,
// moving it up if it would now hang below the bottom of the world.
// 0x0041eba0
void CWorldWnd::Resize(UINT type, int cx, int cy)
{
    if (cx != 0 && cy != 0) {
        if ((cx & 3) != 0) {
            cx = (cx & ~3) + 4;
        }
        // CreateBitmap selects the new bitmap and returns the previous one, which is deleted here.
        // REVIEW-BUG R-GD-31: if CreateDIBSection fails (very large window, low memory), CreateBitmap
        // returns NULL and sets m_bits to NULL (or leaves the old, smaller bitmap selected), yet the
        // view rectangle below still grows. The next render then writes outside the bitmap.
        DeleteObject(this->CWorldWnd::CreateBitmap(cx, cy));
        m_viewRect.right = m_viewRect.left + cx;
        int bottom = m_viewRect.top + cy;
        m_viewRect.bottom = bottom;
        if (bottom > 0x4b0) {
            m_viewRect.bottom = 0x4b0;
            // REVIEW-BUG R-GD-32: if the window is taller than the world (cy > 1200), top becomes
            // negative. Once it is below -150, RenderWorld computes background row -1 and reads
            // m_images[-1 + 8 * column], i.e. the wrong tile or memory before the image array.
            // Possible only when the window size is not capped (developer mode or smooth scrolling off).
            m_viewRect.top = (m_viewRect.top - bottom) + 0x4b0;
        }
    }
}

// Another program changed the palette: re-apply ours unless the change came from our own view.
// 0x0041ec00
void CWorldWnd::OnPaletteChanged(CWnd* focus)
{
    if (m_view->m_hWnd != focus->m_hWnd) {
        RealizePalette();
    }
}

// Selects and realises the game palette in the view's device context (256-colour displays) and
// repaints the view. Returns the number of colours that changed (1 if there is no palette yet).
// 0x0041ec20
BOOL CWorldWnd::RealizePalette()
{
    UINT changed = 1;
    // REVIEW-BUG R-GD-33: ReleaseDC is inside the "if" below, so when the palette handle is still NULL
    // the device context from GetDC is never released (a DC leak; Windows 95 had very few of them).
    HDC hdc = GetDC(m_view->m_hWnd);
    if (*(HPALETTE*)m_palette != NULL)
    {
        HPALETTE old = SelectPalette(hdc, *(HPALETTE*)m_palette, FALSE);
        changed = ::RealizePalette(hdc);
        SelectPalette(hdc, old, TRUE);
        ::RealizePalette(hdc);
        ReleaseDC(m_view->m_hWnd, hdc);
        InvalidateRect(m_view->m_hWnd, NULL, TRUE);
    }
    return changed;
}

// Redraws one rectangle of the world (in world coordinates) straight onto the window, if any of it is
// visible and drawing is allowed. Used when an object moves or changes.
// 0x0041eca0
void CWorldWnd::RedrawRect(int left, int top, int right, int bottom)
{
    RECT view = m_viewRect;

    if (m_ready && left < right && top < bottom)
    {
        RECT rect = { left, top, right, bottom };

        if (IntersectWorldRect(&view, &rect))
        {
            CClientDC dc(m_view);
            Render(&dc, view, m_viewRect);
        }
    }
}

// Same as RedrawRect but onto a device context the caller already has (for example during WM_PAINT).
// 0x0041ed80
void CWorldWnd::PaintRect(CDC* dc, RECT rect)
{
    RECT view = m_viewRect;
    if (m_ready && rect.left < rect.right && rect.top < rect.bottom) {
        if (IntersectWorldRect(&view, &rect)) {
            Render(dc, view, m_viewRect);
        }
    }
}

// Draws the "clip" part of the world into the off-screen bitmap, then copies it to the window.
// "view" is the current view rectangle. Also outlines the m_dirty rectangle (an editing aid).
// 0x0041ee20
void CWorldWnd::Render(CDC* dc, RECT clip, RECT view)
{
    // Make the width a multiple of 4 pixels (so each copied row starts on a 4-byte boundary): widen
    // to the right, or if that would pass the view's right edge, shift the clip left instead. The
    // second branch does the same when the view straddles the wrap-around point.
    if ((clip.right - clip.left) & 3) {
        int pad = 4 - (clip.right - clip.left) % 4;
        clip.right += pad;
        if (view.right < 0x20a0) {
            if (view.right < clip.right) {
                clip.right -= pad;
                clip.left -= pad;
            }
            if (clip.left < view.left) {
                clip.left += pad;
            }
        } else {
            int wrapped = view.right - 0x20a0;
            int right;
            if (clip.right < 0x20a0) {
                right = clip.right;
            } else {
                right = clip.right - 0x20a0;
            }
            if (wrapped < right) {
                clip.right -= pad;
                clip.left -= pad;
                if (clip.left < 0) {
                    clip.left += 0x20a0;
                    clip.right += 0x20a0;
                }
            }
            if (wrapped <= clip.left && clip.left < view.left) {
                clip.left += pad;
            }
        }
    }

    RenderWorld(clip, view);

    RECT screen;
    // From world coordinates to positions in the bitmap / window.
    clip = *WorldToView(&screen, &clip);

    HDC hdc = dc->m_hDC;
    HPALETTE oldPalette = SelectPalette(hdc, *(HPALETTE*)m_palette, FALSE);
    ::RealizePalette(hdc);

    BitBlt(hdc, clip.left, clip.top, clip.right - clip.left, clip.bottom - clip.top,
           m_dc, clip.left, clip.top, SRCCOPY);

    if (m_dirty.right != 0) {
        RECT dirty;
        WorldToView(&dirty, &m_dirty);
        if (IntersectRect(&clip, &dirty, &clip)) {
            CPen pen;
            CPen* oldPen = NULL;
            // A 2-pixel pen, colour 0xff80ff (pale pink-violet in Windows' 0x00BBGGRR order).
            HPEN hPen = CreatePen(PS_SOLID, 2, 0xff80ff);
            if (pen.Attach(hPen)) {
                oldPen = dc->SelectObject(&pen);
            }
            MoveToEx(hdc, dirty.left, dirty.top, NULL);
            LineTo(hdc, dirty.right, dirty.top);
            LineTo(hdc, dirty.right, dirty.bottom);
            LineTo(hdc, dirty.left, dirty.bottom);
            LineTo(hdc, dirty.left, dirty.top);
            if (oldPen != NULL) {
                dc->SelectObject(oldPen);
            }
        }
    }

    // Make sure GDI has finished drawing before the game writes into the bitmap memory again.
    GdiFlush();
    SelectPalette(hdc, oldPalette, FALSE);
    ::RealizePalette(hdc);
}

// Paints the clip area of the world into the off-screen bitmap: first the background tiles, then
// every visible entity (sprite) from the back plane to the front, then an optional overlay picture.
// 0x0041f0f0
void CWorldWnd::RenderWorld(RECT clip, RECT view)
{
    // the background: 144 x 150 tiles, 8 rows per column, the columns repeat every 58
    // 8 rows of 150 = 1200 pixels high; 58 columns of 144 = 8352 pixels wide (so the world is made of
    // 464 background tiles; column % 58 handles the wrap-around).
    for (int row = clip.top / 150; row <= (clip.bottom - 1) / 150; row++) {
        for (int column = clip.left / 144; column <= (clip.right - 1) / 144; column++) {
            int wrapped = column % 58;
            g_mapData->m_background->m_images[row + 8 * wrapped].Draw(m_bits, wrapped * 144, row * 150, &clip, &view, 1);
        }
    }
    // the entities in the clip, lowest plane first (the first of equal planes first)
    // REVIEW-BUG R-GD-34: index[] and plane[] hold 640 (0x280) entries but count is never checked.
    // If more than 640 entities touch the clip area (a crowded world in a big view), the loop writes
    // past the end of these stack arrays.
    int index[0x280];
    int plane[0x280];
    int count = 0;
    for (int i = 0; i < g_entityList.GetSize(); i++) {
        Entity* entity = (Entity*)g_entityList.GetAt(i);
        if (entity->HitTest(&clip)) {
            index[count] = i;
            plane[count] = entity->m_plane;
            count++;
        }
    }
    // A simple selection sort: repeatedly draw the entity with the lowest plane number (furthest
    // back) and mark it done with 0x7fff. Fine for small counts, slow for many (n squared).
    for (;;) {
        int lowest = 0x7fff;
        int best = 0;
        for (int k = 0; k < count; k++) {
            if (plane[k] < lowest) {
                lowest = plane[k];
                best = k;
            }
        }
        if (lowest == 0x7fff)
            break;
        ((Entity*)g_entityList.GetAt(index[best]))->Draw(m_bits, &clip, &view);
        plane[best] = 0x7fff;
    }
    // m_overlayFile is 0 for the game's view, so this normally does nothing.
    // the picture drawn over the view
    if (m_overlayFile != 0) {
        if (m_overlay == NULL) {
            m_overlay = CGallery::Get(m_overlayFile, 0, 1, FALSE);
            if (m_overlay == NULL) {
                m_overlayFile = 0;
                return;
            }
        }
        m_overlay->m_images[0].Draw(m_bits, m_viewRect.left, m_viewRect.top, &clip, &view, 0);
    }
}

// Converts a world rectangle to window coordinates (relative to the top-left of the view), taking
// the wrap-around into account: an x more than one world width away is moved by 8352.
// 0x0041f300
RECT* CWorldWnd::WorldToView(RECT* out, const RECT* rect)
{
    int dx = rect->left - m_viewRect.left;
    if (m_viewRect.left - m_viewRect.right + 0x20a0 < dx) {
        dx -= 0x20a0;
    } else if (m_viewRect.right - m_viewRect.left - 0x20a0 > dx) {
        dx += 0x20a0;
    }
    int top = rect->top - m_viewRect.top;
    int bottom = rect->bottom - m_viewRect.top;
    out->left = dx;
    out->top = top;
    out->right = rect->right - rect->left + dx;
    out->bottom = bottom;
    return out;
}

// Converts a window position (e.g. the mouse) to a world position, wrapping x round the world.
// 0x0041f390
void CWorldWnd::ViewToWorld(POINT* world, const POINT* view)
{
    int y = m_viewRect.top;
    int x = m_viewRect.left + view->x;
    int viewY = view->y;
    if (x >= 0x20a0) {
        x -= 0x20a0;
    }
    world->x = x;
    world->y = viewY + y;
}

// Scrolls by (dx, dy) if either is non-zero.
// 0x0041f3d0
void CWorldWnd::Scroll(int dx, int dy)
{
    if (dx != 0 || dy != 0) {
        ScrollBy(&dx, &dy);
    }
}

// Scrolls horizontally by dx; returns how far it actually scrolled.
// 0x0041f3f0
int CWorldWnd::ScrollX(int dx)
{
    int dy = 0;
    ScrollBy(&dx, &dy);
    return dx;
}

// Scrolls vertically by dy; returns how far it actually scrolled (less if the world's top or
// bottom edge was reached).
// 0x0041f420
int CWorldWnd::ScrollY(int dy)
{
    int dx = 0;
    ScrollBy(&dx, &dy);
    return dy;
}

// Moves the view by (*dx, *dy): wraps x, keeps y inside the world, moves the objects that are
// attached to the screen with it, and repaints the whole view.
// 0x0041f450
void CWorldWnd::ScrollBy(int* dx, int* dy)
{
    // wrap horizontally, clamp vertically; *dx and *dy become the distance actually scrolled
    int wrap = 0;
    int x = m_viewRect.left + *dx;
    int y = m_viewRect.top + *dy;
    if (x < 0) {
        wrap = -1;
        x += 0x20a0;
    } else if (x >= 0x20a0) {
        wrap = 1;
        x -= 0x20a0;
    }
    if (y < 0)
        y = 0;
    else if (y > m_viewRect.top - m_viewRect.bottom + 0x4b0)
        y = m_viewRect.top - m_viewRect.bottom + 0x4b0;
    *dx = x - m_viewRect.left;
    *dy = y - m_viewRect.top;
    if (*dx != 0 || *dy != 0) {
        m_viewRect.left += *dx;
        m_viewRect.top += *dy;
        m_viewRect.right += *dx;
        m_viewRect.bottom += *dy;
        // mouse-driven and floating objects stay where they are on screen
        for (int i = 0; i < g_objects.GetSize(); i++) {
            Object* object = (Object*)g_objects.GetAt(i);
            // movementStatus 1 = carried by the mouse (the hand and what it holds), 2 = floating
            // (fixed to the screen, like the toolbar-style objects).
            if (object->m_movementStatus == 2 || object->m_movementStatus == 1)
                object->MoveBy(*dx, *dy);
        }
        CClientDC dc(m_view);
        PaintRect(&dc, m_viewRect);
    }
    // Report the distance including the wrap, so the caller's scroll-bar arithmetic stays right.
    *dx += wrap * 0x20a0;
}

// Cancels any smooth scroll in progress.
// 0x0041f5d0
void CWorldWnd::StopScrolling()
{
    m_scrollLeft.x = 0;
    m_scrollLeft.y = 0;
    m_scrolled.x = 0;
    m_followed = NULL;
    m_scrolled.y = 0;
    m_scrollSpeed.x = 0;
    m_scrollSpeed.y = 0;
}

// Is the selected creature's foot inside the middle part of the view (the middle 3/4 across and
// half of the height, centred a little below the middle)? Used to decide when to resume following.
// 0x0041f630
BOOL CWorldWnd::IsPointerInView()
{
    if (g_pointer == NULL)
        return FALSE;

    RECT middle;
    POINT foot;

    int width = m_viewRect.right - m_viewRect.left;
    middle.left = m_viewRect.left + width / 8;
    if (middle.left >= 0x20a0)
        middle.left -= 0x20a0;
    middle.right = middle.left + width * 3 / 4;

    int height = m_viewRect.bottom - m_viewRect.top;
    middle.top = m_viewRect.top + height * 3 / 8;
    middle.bottom = middle.top + height / 2;

    foot.x = ((Skeleton*)g_pointer)->m_footX;
    foot.y = ((Skeleton*)g_pointer)->m_footY;

    return PtInWorldRect(&middle, &foot);
}

// Scrolls to put (x, y) at the view's top-left. Without smooth scrolling it jumps; with it, a near
// target becomes a glide carried out by SmoothScrollStep, and a target more than one screen away is
// jumped to directly.
// 0x0041f710
void CWorldWnd::ScrollTo(int x, int y)
{
    if (m_smoothScrolling == 0)
        JumpTo(x, y);
    // REVIEW-QUIRK R-GD-35: there is no "return" after this jump, so the smooth-scroll state below is
    // still set up (with the distance left after the jump). It is not used while smooth scrolling is
    // off, but turning smooth scrolling on later could replay a stale leftover scroll.

    int dx = x - m_viewRect.left;
    int dy = y - m_viewRect.top;

    // Take the shorter way round the world (half the width is 0x1050).
    if (dx < -0x104f)
        dx += 0x20a0;
    else if (dx > 0x1050)
        dx -= 0x20a0;

    if (m_viewRect.right - m_viewRect.left < dx ||
        dx < m_viewRect.left - m_viewRect.right ||
        m_viewRect.bottom - m_viewRect.top < dy ||
        dy < m_viewRect.top - m_viewRect.bottom)
    {
        m_scrollLeft.x = 0;
        m_scrollLeft.y = 0;
        m_scrollSpeed.x = 0;
        m_scrollSpeed.y = 0;
        m_scrolled.x = 0;
        m_scrolled.y = 0;
        JumpTo(x, y);
        return;
    }

    m_scrollLeft.x = dx;
    m_scrolled.x = 0;
    m_scrollLeft.y = dy;
    m_scrolled.y = 0;
    m_scrollSpeed.x = 0;
    m_scrollSpeed.y = 0;
}

// Starts a smooth scroll that brings the selected creature's foot to the centre of the view, 5/8 of
// the way down (so there is more room above the creature than below).
// 0x0041f820
void CWorldWnd::SmoothToPointer()
{
    if (g_pointer == NULL) {
        m_followed = NULL;
        return;
    }

    int x = ((Skeleton*)g_pointer)->m_footX;
    int y = ((Skeleton*)g_pointer)->m_footY;

    RECT world;
    world.left = 0;
    world.top = 0;
    world.right = 0x20a0;
    world.bottom = 0x4b0;

    POINT foot;
    foot.x = x;
    foot.y = y;

    if (PtInRect(&world, foot)) {
        x += (m_viewRect.left - m_viewRect.right) / 2;
        y += (m_viewRect.top - m_viewRect.bottom) * 5 / 8;
        if (x < 0)
            x += 0x20a0;
        else if (x >= 0x20a0)
            x -= 0x20a0;
        ScrollTo(x, y);
    }
}

// The same, but jumps there at once.
// 0x0041f8e0
void CWorldWnd::JumpToPointer()
{
    if (g_pointer == NULL)
    {
        m_followed = NULL;
        return;
    }

    int x = ((Skeleton*)g_pointer)->m_footX;
    int y = ((Skeleton*)g_pointer)->m_footY;

    RECT world;
    world.left = 0;
    world.top = 0;
    world.right = 0x20a0;
    world.bottom = 0x4b0;

    POINT foot;
    foot.x = x;
    foot.y = y;

    if (PtInRect(&world, foot))
    {
        x += (m_viewRect.left - m_viewRect.right) / 2;
        int dy = (m_viewRect.top - m_viewRect.bottom) * 5;
        if (x < 0)
            x += 0x20a0;
        else if (x >= 0x20a0)
            x -= 0x20a0;
        JumpTo(x, y + dy / 8);
    }
}

// Jumps so the given object is in the centre of the view.
// 0x0041f9a0
void CWorldWnd::JumpToObject(Object* object)
{
    if (object == NULL) {
        m_followed = NULL;
        return;
    }

    int x = object->GetX();
    int y = object->GetY();

    RECT world;
    world.left = 0;
    world.top = 0;
    world.right = 0x20a0;
    world.bottom = 0x4b0;

    POINT pt;
    pt.x = x;
    pt.y = y;

    if (PtInRect(&world, pt)) {
        x += (m_viewRect.left - m_viewRect.right) / 2;
        if (x < 0)
            x += 0x20a0;
        else if (x >= 0x20a0)
            x -= 0x20a0;
        JumpTo(x, y + (m_viewRect.top - m_viewRect.bottom) / 2);
    }
}

// Called every tick while following: keeps the selected creature in view. Does nothing while the
// creature is being placed or carried. Without smooth scrolling it re-centres in one go whenever the
// creature leaves the middle part; with smooth scrolling it builds up speed (in steps of 3, up to
// 24, so up to 8 pixels per tick) while the creature is away from the centre, and coasts to a stop.
// 0x0041fa50
void CWorldWnd::FollowPointer()
{
    if (g_pointer == NULL) {
        m_followed = NULL;
        return;
    }
    // (A redundant test: the assignment alone would do.)
    if (m_followed != g_pointer)
        m_followed = g_pointer;
    if (g_pointer == g_freeObject || g_pointer->m_movementStatus == 1)
        return;
    if (!m_smoothScrolling && IsPointerInView())
        return;
    // how far the foot is from the point the view keeps it at (centre, 5/8 down)
    int dx = ((Skeleton*)g_pointer)->m_footX - (m_viewRect.left + m_viewRect.right) / 2;
    int dy = ((Skeleton*)g_pointer)->m_footY - (m_viewRect.bottom * 5 + m_viewRect.top * 3) / 8;
    if (dx < -0x1050)
        dx += 0x20a0;
    else if (dx >= 0x1050)
        dx -= 0x20a0;
    if (!m_smoothScrolling) {
        Scroll(dx, dy);
        return;
    }
    // accelerate (by 3, up to 0x18) when the foot is out of the middle part, scroll a third, slow down by 1
    int ax = 0;
    int ay = 0;
    if ((m_viewRect.left - m_viewRect.right) / 4 > dx && m_scrollSpeed.x >= -0x18)
        ax = -3;
    if ((m_viewRect.right - m_viewRect.left) / 4 < dx && m_scrollSpeed.x <= 0x18)
        ax = 3;
    if ((m_viewRect.top - m_viewRect.bottom) / 6 > dy && m_scrollSpeed.y >= -0x18)
        ay = -3;
    if ((m_viewRect.bottom - m_viewRect.top) / 6 < dy && m_scrollSpeed.y <= 0x18)
        ay = 3;
    m_scrollSpeed.x += ax;
    m_scrollSpeed.y += ay;
    Scroll(m_scrollSpeed.x / 3, m_scrollSpeed.y / 3);
    if (m_scrollSpeed.x > 0)
        m_scrollSpeed.x--;
    else if (m_scrollSpeed.x < 0)
        m_scrollSpeed.x++;
    if (m_scrollSpeed.y > 0)
        m_scrollSpeed.y--;
    else if (m_scrollSpeed.y < 0)
        m_scrollSpeed.y++;
}

// One step of a smooth scroll towards the target set by ScrollTo: speeds up by 2 pixels per tick
// while less than half-way, slows down by 2 afterwards (but never below 4), and finishes exactly on
// the target. Returns FALSE when there is nothing to do.
// 0x0041fc50
BOOL CWorldWnd::SmoothScrollStep()
{
    if (!m_smoothScrolling || (m_scrollLeft.x == 0 && m_scrollLeft.y == 0))
        return FALSE;

    if (m_scrollLeft.x < 0) {
        if (m_scrollLeft.x < -2) {
            if (m_scrollLeft.x < m_scrolled.x + m_scrollSpeed.x - 2)
                m_scrollSpeed.x -= 2;
            else if (m_scrollSpeed.x + 2 < -3)
                m_scrollSpeed.x += 2;
            else
                m_scrollSpeed.x = -4;
        } else {
            m_scrollSpeed.x = m_scrollLeft.x;
        }
    } else if (m_scrollLeft.x <= 0) {
        m_scrollSpeed.x = 0;
    } else {
        if (m_scrollLeft.x < 3) {
            m_scrollSpeed.x = m_scrollLeft.x;
        } else if (m_scrolled.x + m_scrollSpeed.x + 2 < m_scrollLeft.x) {
            m_scrollSpeed.x += 2;
        } else if (m_scrollSpeed.x - 2 < 4) {
            m_scrollSpeed.x = 4;
        } else {
            m_scrollSpeed.x -= 2;
        }
    }

    if (m_scrollLeft.y < 0) {
        if (m_scrollLeft.y < -2) {
            if (m_scrollLeft.y < m_scrolled.y + m_scrollSpeed.y - 2)
                m_scrollSpeed.y -= 2;
            else if (m_scrollSpeed.y + 2 < -3)
                m_scrollSpeed.y += 2;
            else
                m_scrollSpeed.y = -4;
        } else {
            m_scrollSpeed.y = m_scrollLeft.y;
        }
    } else if (m_scrollLeft.y <= 0) {
        m_scrollSpeed.y = 0;
    } else {
        if (m_scrollLeft.y < 3) {
            m_scrollSpeed.y = m_scrollLeft.y;
        } else if (m_scrolled.y + m_scrollSpeed.y + 2 < m_scrollLeft.y) {
            m_scrollSpeed.y += 2;
        } else if (m_scrollSpeed.y - 2 < 4) {
            m_scrollSpeed.y = 4;
        } else {
            m_scrollSpeed.y -= 2;
        }
    }

    Scroll(m_scrollSpeed.x, m_scrollSpeed.y);

    m_scrolled.x = m_scrolled.x + m_scrollSpeed.x;
    m_scrolled.y = m_scrolled.y + m_scrollSpeed.y;
    m_scrollLeft.x = m_scrollLeft.x - m_scrollSpeed.x;
    m_scrollLeft.y = m_scrollLeft.y - m_scrollSpeed.y;
    return TRUE;
}

// Places the view's top-left at (x, y), kept inside the world. This does not use the wrap-around:
// a target near the right edge stops at the edge.
// 0x0041fe00
void CWorldWnd::JumpTo(int x, int y)
{
    int width = m_viewRect.right - m_viewRect.left;
    int height = m_viewRect.bottom - m_viewRect.top;

    if (x < 0)
        x = 0;
    if (x + width >= 0x20a0)
        x = 0x20a0 - width;
    if (y < 0)
        y = 0;
    if (y + height >= 0x4b0)
        y = 0x4b0 - height;

    m_viewRect.left = x;
    m_viewRect.top = y;
    m_viewRect.right = x + width;
    m_viewRect.bottom = y + height;

    CClientDC dc(m_view);
    PaintRect(&dc, m_viewRect);
}

// Creates the memory device context used for drawing, with a tiny 8 x 8 bitmap to begin with (the
// real size comes with the first Resize).
// 0x0041fee0
void CWorldWnd::CreateSurface()
{
    m_dc = NULL;
    m_bitmap = NULL;
    m_oldBitmap = NULL;
    m_unknown468 = 0;
    m_dc = CreateCompatibleDC(NULL);
    // 0x2c bytes clears the 40-byte header plus the first colour entry.
    memset(&m_bmiHeader, 0, 0x2c);
    m_bmiHeader.biPlanes = 1;
    m_bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    // Selecting the first bitmap returns the DC's original one, kept to put back at the end.
    m_oldBitmap = CreateBitmap(8, 8);
}

// Frees the drawing surface: puts the DC's original bitmap back, then deletes our bitmap and the DC.
// 0x0041ff40
void CWorldWnd::ReleaseSurface()
{
    if (m_dc && m_oldBitmap) {
        SelectObject(m_dc, m_oldBitmap);
        DeleteObject(m_bitmap);
        DeleteDC(m_dc);
        m_bitmap = NULL;
        m_dc = NULL;
        m_oldBitmap = NULL;
        m_unknown468 = 0;
    }
}

// Creates a new 8-bit, top-down (row 0 at the top) bitmap of cx x cy pixels using the game palette,
// selects it into the drawing DC and returns the bitmap that was selected before.
// 0x0041ffa0
HBITMAP CWorldWnd::CreateBitmap(int cx, int cy)
{
    if (cx <= 0 || cy <= 0)
        return NULL;
    m_bmiHeader.biWidth = cx;
    m_bmiHeader.biCompression = BI_RGB;
    m_bmiHeader.biHeight = -cy;  // top-down
    m_bmiHeader.biBitCount = 8;
    PALETTEENTRY entries[256];
    GetPaletteEntries(*(HPALETTE*)m_palette, 0, 256, entries);
    for (int i = 0; i < 256; i++) {
        m_bmiColors[i].rgbRed = entries[i].peRed;
        m_bmiColors[i].rgbGreen = entries[i].peGreen;
        m_bmiColors[i].rgbBlue = entries[i].peBlue;
        m_bmiColors[i].rgbReserved = 0;
    }
    m_bitmap = CreateDIBSection(m_dc, (BITMAPINFO*)&m_bmiHeader, DIB_RGB_COLORS, (void**)&m_bits, NULL, 0);
    if (m_bitmap == NULL)
        return NULL;
    HBITMAP old = (HBITMAP)SelectObject(m_dc, m_bitmap);
    SyncPalette();
    return old;
}

// Copies the game palette into the bitmap's colour table.
// 0x00420070
void CWorldWnd::SyncPalette()
{
    PALETTEENTRY entries[256];
    // QUIRK-6: the result is not checked; on the first call (from SFCView::CreateObject 0x004077e0, traces t1 / t2
    // seq 7) the palette handle is still 0, GetPaletteEntries writes nothing and the loop copies 1 KB of stack junk
    GetPaletteEntries(*(HPALETTE*)m_palette, 0, 256, entries);
    for (int i = 0; i < 256; i++) {
        m_bmiColors[i].rgbRed = entries[i].peRed;
        m_bmiColors[i].rgbGreen = entries[i].peGreen;
        m_bmiColors[i].rgbBlue = entries[i].peBlue;
        m_bmiColors[i].rgbReserved = 0;
    }
    SetDIBColorTable(m_dc, 0, 256, m_bmiColors);
}
