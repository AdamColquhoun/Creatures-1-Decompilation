// ---- Overview (plain English) ----
// Small geometry helpers for the wrap-around world. The world is 8352 (0x20a0) pixels wide and its
// left and right edges join, like a cylinder. A rectangle that crosses the seam is stored with its
// right edge past 8352 (for example left 8300, right 8400 means 8300..8351 plus 0..47). These
// functions do the usual rectangle tests (point inside, overlap, intersection, union) with that
// convention, for the drawing and collision code.
//
// Creatures.exe (Creatures 1) world rectangles (reconstruction): the world is 0x20a0 wide and wraps around, so a
// rectangle whose right edge is at or past 0x20a0 continues at the left. Declarations: src/display.h. Free functions only.
#include <windows.h>
#include "display.h"

// RE_HOOK(WrapX, 0x00411600)
// RE_HOOK(PtInWorldRect, 0x00411630)
// RE_HOOK(WorldRectsOverlap, 0x004116a0)
// RE_HOOK(IntersectWorldRect, 0x00411750)
// RE_HOOK(UnionWorldRect, 0x004118a0)
// RE_HOOK(ExpandRedrawRect, 0x004119b0)

// Brings an x position back into 0..8351 (one wrap at most).
// 0x00411600
void WrapX(int* x)
{
    int value = *x;
    if (value >= 0x20a0) {
        *x = value - 0x20a0;
        return;
    }
    if (value < 0) {
        *x = value + 0x20a0;
    }
    return;
}

// Is the point inside the rectangle? For a rectangle that crosses the seam, the point may be in
// either the part near the right edge or the part at the start of the world.
// 0x00411630
BOOL PtInWorldRect(const RECT* rect, const POINT* pt)
{
    if (rect->right < 0x20a0) {
        return PtInRect(rect, *pt);
    }
    if (rect->top > pt->y || rect->bottom <= pt->y) {
        return FALSE;
    }
    if (pt->x < rect->right - 0x20a0 || pt->x >= rect->left) {
        return TRUE;
    }
    return FALSE;
}

// Do the two rectangles overlap at all? Handles each combination of "crosses the seam" / "does not".
// 0x004116a0
BOOL WorldRectsOverlap(const RECT* a, const RECT* b)
{
    if (b->top >= a->bottom || b->bottom <= a->top)
        return FALSE;
    if (a->right < 0x20a0 && b->right < 0x20a0)
        return a->left < b->right && b->left < a->right;
    // Two rectangles that both cross the seam always overlap (both contain x = 0).
    if (a->right >= 0x20a0 && b->right >= 0x20a0)
        return TRUE;
    if (a->right >= 0x20a0)
        return a->right - 0x20a0 > b->left || b->right > a->left;
    return b->right - 0x20a0 > a->left || b->left < a->right;
}

// Clips rectangle a to rectangle b, and returns FALSE if they don't overlap. When a crosses the seam
// and b doesn't, the result is the part of b that is inside a (only one piece is kept if there are
// two).
// 0x00411750
BOOL IntersectWorldRect(RECT* a, RECT* b)
{
    if (b->top >= a->bottom || b->bottom <= a->top)
        return FALSE;
    if (a->right < 0x20a0 && b->right < 0x20a0) {
        if (b->right <= a->left || a->right <= b->left)
            return FALSE;
        if (b->left > a->left)
            a->left = b->left;
        if (b->right < a->right)
            a->right = b->right;
    } else if (a->right >= 0x20a0 && b->right >= 0x20a0) {
        if (b->left > a->left)
            a->left = b->left;
        if (b->right < a->right)
            a->right = b->right;
    } else if (a->right >= 0x20a0) {
        int right = a->right - 0x20a0;
        if (b->left >= right && b->right <= a->left)
            return FALSE;
        if (b->right > a->left) {
            a->right = b->right;
            if (b->left > a->left)
                a->left = b->left;
        } else {
            a->left = b->left;
            a->right = b->right < right ? b->right : right;
        }
    } else {
        // REVIEW-QUIRK R-GD-36: in this case (b crosses the seam, a does not) the horizontal result is
        // written into b, so a keeps its full width and only its top / bottom are clipped below. The
        // callers (CWorldWnd::RedrawRect / PaintRect) then redraw the whole width of the view instead
        // of just the changed strip: correct on screen, just slower.
        // the mirror of the case above, writing into b (as the original does)
        int right = b->right - 0x20a0;
        if (right <= a->left && a->right <= b->left)
            return FALSE;
        if (a->right > b->left) {
            b->right = a->right;
            if (a->left > b->left)
                b->left = a->left;
        } else {
            b->left = a->left;
            b->right = a->right < right ? a->right : right;
        }
    }
    if (b->top > a->top)
        a->top = b->top;
    if (b->bottom < a->bottom)
        a->bottom = b->bottom;
    return TRUE;
}

// The smallest rectangle containing both a and b, written to out. If exactly one of them crosses the
// seam, the other is joined on whichever side keeps them together.
// 0x004118a0
RECT* UnionWorldRect(RECT* out, const RECT* a, const RECT* b)
{
    RECT r = *a;
    if (a->top > b->top)
        r.top = b->top;
    if (a->bottom < b->bottom)
        r.bottom = b->bottom;
    if ((a->right < 0x20a0 && b->right < 0x20a0) || (a->right >= 0x20a0 && b->right >= 0x20a0)) {
        if (b->left < r.left)
            r.left = b->left;
        if (b->right > r.right)
            r.right = b->right;
    } else if (a->right >= 0x20a0) {
        if (a->left < b->right) {
            if (b->left < r.left)
                r.left = b->left;
        } else if (b->right + 0x20a0 > r.right) {
            r.right = b->right + 0x20a0;
        }
    } else {
        if (a->right > b->left) {
            r.right = b->right;
            if (b->left < r.left)
                r.left = b->left;
        } else {
            r.left = b->left;
            r.right = b->right > a->right + 0x20a0 ? b->right : a->right + 0x20a0;
        }
    }
    *out = r;
    return out;
}

// Grows a redraw rectangle by 32 pixels on every side (to cover shadows / overhangs), moves it to
// the "crosses the seam" form if it now starts left of 0, and keeps it within the world's height.
// 0x004119b0
void ExpandRedrawRect(RECT* rect)
{
    rect->left -= 0x20;
    rect->right += 0x20;
    rect->top -= 0x20;
    rect->bottom += 0x20;

    if (rect->left < 0) {
        rect->left += 0x20a0;
        rect->right += 0x20a0;
    }
    if (rect->top < 0) {
        rect->top = 0;
    }
    if (rect->bottom > 0x4b0) {
        rect->bottom = 0x4b0;
    }
}
