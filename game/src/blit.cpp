// ---- Overview (plain English) ----
// "Blitting" is copying a rectangle of pixels from one image to another. The game draws everything in 8-bit
// (256-colour palette) off-screen buffers, one byte per pixel. These two functions copy a width x height block
// from a sprite (src, starting at sx, sy) into a buffer (dst, at dx, dy); the pitches are the number of bytes per
// row of each image. BlitTransparent skips colour 0, so the sprite's background shows through; BlitOpaque copies
// every pixel (used for backgrounds and solid images).
// Creatures.exe (Creatures 1) blitters (reconstruction). Declarations: src/gallery.h. Free functions only.
// The original is hand-written inline assembly (mov ax, ds / mov es, ax, lodsb / loop, rep movsd / rep movsb): the loops
// below are its C equivalent. Quirks of the assembly: a height of 0 (both blitters) or a width of 0 (BlitTransparent) makes it
// loop 2^32 times (callers clip to at least one pixel; see QUIRK-1 below), and BlitOpaque's 16-bit branch (rep movsw) is
// unreachable because it tests width & 3 twice; copying by dwords or bytes gives the same bytes.
#include <windows.h>
#include <string.h>
#include "gallery.h"

// RE_HOOK(BlitTransparent, 0x00414c20)
// RE_HOOK(BlitOpaque, 0x00414ca0)

// Copies a block of pixels, leaving the destination unchanged wherever the source pixel is colour 0 (transparent).
// 0x00414c20
void BlitTransparent(const BYTE* src, int sx, int sy, int srcPitch, void* dst, int dx, int dy, int dstPitch, int width, int height)
{
    const BYTE* from = src + sy * srcPitch + sx;
    BYTE* to = (BYTE*)dst + dy * dstPitch + dx;
    // QUIRK-1 (ORIGINAL BUG, kept): both counters are tested after the step (`loop` for the row, `dec edx; jnz` for the
    // rows, 0x00414c7f / 0x00414c86), so a width or height of 0 runs 2^32 times instead of none. Callers never pass 0.
    unsigned int rows = (unsigned int)height;
    do {
        unsigned int count = (unsigned int)width;
        do {
            BYTE c = *from++;
            if (c != 0)  // colour 0 is transparent
                *to = c;
            to++;
        } while (--count != 0);
        // move both pointers from the end of this row to the start of the next one
        from += srcPitch - width;
        to += dstPitch - width;
    } while (--rows != 0);
}

// Copies a block of pixels row by row, all colours included.
// 0x00414ca0
void BlitOpaque(const BYTE* src, int sx, int sy, int srcPitch, void* dst, int dx, int dy, int dstPitch, int width, int height)
{
    const BYTE* from = src + sy * srcPitch + sx;
    BYTE* to = (BYTE*)dst + dy * dstPitch + dx;
    // QUIRK-1 (ORIGINAL BUG, kept): the row counter is tested after the step (`dec edx; jnz` at 0x00414d06, 0x00414d1b and
    // at 0x00414d29), so a height of 0 copies 2^32 rows instead of none. A width of 0 copies nothing (`rep movs`, ECX 0).
    unsigned int rows = (unsigned int)height;
    do {
        memcpy(to, from, width);
        from += srcPitch;
        to += dstPitch;
    } while (--rows != 0);
}
