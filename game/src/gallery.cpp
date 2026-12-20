// ---- Overview (plain English) ----
// CImage, one sprite picture (see gallery.h). It loads its pixels from the sprite
// file on demand (Touch / LoadBits), takes part in a shared 700000-byte pixel
// cache that throws out the least recently used pictures (AllocBits / PurgeOldest),
// draws itself into the world bitmap with clipping and world wrap-around (Draw),
// and can be drawn on: filled with a colour (Fill) or written on with the built-in
// 6 x 12 pixel font (DrawString). Blackboards and speech bubbles use those.
// Creatures.exe (Creatures 1) sprite galleries (reconstruction). Class declarations: src/gallery.h.
// Expanded from IMPLEMENT_SERIAL(CImage, CObject, 1) (MFC 4.0, _AFXDLL). CGallery: src/cgallery.cpp; the file cache
// entries: src/filecache.cpp (ReAgent places one class per file).
// Compiler-generated, not reconstructed as source: 0x00413560 CImage's scalar / vector deleting destructor,
// 0x00413000 / 0x00413010 the AFX_CLASSINIT initializer of CImage (static object below), 0x00413030 / 0x00413040 /
// 0x004130a0 / 0x004130b0 the construction and atexit destruction of g_galleries, EH unwind funclets 0x00412fe2 /
// 0x00413091 / 0x004130eb / 0x00413a29 / 0x00413a93.
#include <windows.h>
#include <string.h>
#include "gallery.h"
#include "display.h"
#include "sfcapp.h"

// RE_CLASS(CImage)
// RE_HOOK(CreateObject, 0x00412f80)
// RE_HOOK(GetRuntimeClass, 0x00413020)
// RE_HOOK(CImage, 0x004139c0)
// RE_HOOK(~CImage, 0x00413a40)
// RE_HOOK(FreeBits, 0x00413aa0)
// RE_HOOK(Serialize, 0x00413ac0)
// RE_HOOK(Touch, 0x00413c50)
// RE_HOOK(Draw, 0x00413c70)
// RE_HOOK(Fill, 0x00413e20)
// RE_HOOK(DrawString, 0x00413ea0)
// RE_HOOK(Remap, 0x00413f80)
// RE_HOOK(AllocBits, 0x00414000)
// RE_HOOK(PurgeOldest, 0x00414060)
// RE_HOOK(PurgeBits, 0x004140d0)
// RE_HOOK(TextWidth, 0x00414210)
// RE_HOOK(LoadBits, 0x00413fb0)
// RE_HOOK(LoadCharset, 0x00414120)


// Every gallery in memory (shared ones and private ones).
CPtrArray g_galleries;    // 0x0043c310
// Counter that goes up on every Touch, to tell which pictures were used least recently.
DWORD g_imageClock;       // 0x004393e4
// How many pictures have their pixels loaded, and how many bytes that is.
DWORD g_cachedImages;     // 0x004393e8
DWORD g_cachedBytes;      // 0x004393ec
// The font: 128 glyphs, each 6 x 12 bytes whose values 0..2 pick one of 3 colours.
BYTE* g_charset;          // 0x0043c324
// Per character: its width in pixels minus one (the gap is added when drawing).
WORD g_charWidths[128];   // 0x0043c210

// MFC run-time type info: the base class of CImage is CObject.
static CRuntimeClass* __stdcall CImage_GetBaseClass()  // 0x00412ff0
{
    return RUNTIME_CLASS(CObject);
}

// Class descriptor MFC uses to recreate a CImage by name when loading (schema 1).
const CRuntimeClass CImage::classCImage = {
    "CImage", sizeof(CImage), 1, &CImage::CreateObject, &CImage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CImage(RUNTIME_CLASS(CImage));

// Factory used by MFC.
// 0x00412f80
CObject* __stdcall CImage::CreateObject()
{
    return new CImage;
}

// Returns the class descriptor above.
// 0x00413020
CRuntimeClass* CImage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCImage;
}

// An empty picture: no pixels, size 0, not belonging to any gallery yet.
// 0x004139c0
CImage::CImage()
{
    m_flags = 0;
    m_bits = NULL;
    m_width = 0;
    m_height = 0;
    m_lastUsed = 0;
    m_offset = 0;
    m_gallery = NULL;
}

// Frees the pixels.
// 0x00413a40
CImage::~CImage()
{
    FreeBits();
}

// Frees the pixels: deletes them if the picture owns them, or gives them back to
// the cache if they were loaded from the file.
// REVIEW-QUIRK R-GE-25: nothing in the game ever sets BITS_OWNED, so the "owned"
// branches here and in Serialize are dead code.
// 0x00413aa0
void CImage::FreeBits()
{
    if (m_flags & BITS_OWNED) {
        delete m_bits;
        return;
    }
    if (m_flags & BITS_CACHED) {
        PurgeBits();
    }
}

// Save/load. File layout: gallery reference (MFC object reference), BYTE flags,
// int width, int height, DWORD offset of the pixels in the sprite file. The pixels
// are not saved: on loading the "loaded" flag is cleared so they are read from the
// file again on first use. (An owned picture would get a fresh, uninitialised
// pixel buffer.)
// 0x00413ac0
void CImage::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        ar << m_gallery;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur = m_flags;
        ar.m_lpBufCur += 1;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(int*)ar.m_lpBufCur = m_width;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(int*)ar.m_lpBufCur = m_height;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_offset;
        ar.m_lpBufCur += 4;
        return;
    }

    CArchive& in = operator>>(ar, m_gallery);

    if (in.m_lpBufCur + 1 > in.m_lpBufMax)
        in.FillBuffer(1 - (UINT)(in.m_lpBufMax - in.m_lpBufCur));
    m_flags = *in.m_lpBufCur;
    in.m_lpBufCur += 1;

    if (in.m_lpBufCur + 4 > in.m_lpBufMax)
        in.FillBuffer(4 - (UINT)(in.m_lpBufMax - in.m_lpBufCur));
    m_width = *(int*)in.m_lpBufCur;
    in.m_lpBufCur += 4;

    if (in.m_lpBufCur + 4 > in.m_lpBufMax)
        in.FillBuffer(4 - (UINT)(in.m_lpBufMax - in.m_lpBufCur));
    m_height = *(int*)in.m_lpBufCur;
    in.m_lpBufCur += 4;

    if (in.m_lpBufCur + 4 > in.m_lpBufMax)
        in.FillBuffer(4 - (UINT)(in.m_lpBufMax - in.m_lpBufCur));
    m_offset = *(DWORD*)in.m_lpBufCur;
    in.m_lpBufCur += 4;

    BYTE flags = m_flags;
    m_lastUsed = 0;
    m_flags = flags & ~BITS_CACHED;
    if (flags & BITS_OWNED)
        m_bits = new BYTE[m_width * m_height];
}

// Marks the picture as just used and returns its pixels, loading them from the
// sprite file if they are not in memory. (flags & 3 = loaded or owned.)
// 0x00413c50
BYTE* CImage::Touch()
{
    g_imageClock++;
    m_lastUsed = g_imageClock;
    if ((m_flags & 3) == 0) {
        return LoadBits();
    }
    return m_bits;
}

// Draws the picture with its top-left corner at world position (x, y) into the
// target bitmap. view is the part of the world the bitmap shows; clip is the
// part being redrawn (its width is the target's row length). flags 0 = skip
// transparent (zero) pixels, otherwise copy every pixel.
// right/bottom are the last column/row of the picture to copy, sx/sy the first.
// 0x00413c70
void CImage::Draw(void* target, int x, int y, RECT* view, RECT* clip, int flags)
{
    int pitch = m_width;
    int sx = 0;
    int right = pitch - 1;
    int sy = 0;
    int bottom = m_height - 1;
    int dx = x - view->left;
    int dy = y - view->top;
// The world is 8352 (0x20a0) pixels wide and wraps round: take the nearer copy.
    if (dx > 0x1050) {
        dx -= 0x20a0;
    } else if (dx < -0x1050) {
        dx += 0x20a0;
    }
    int x1 = right + dx;
    int y1 = bottom + dy;
    int viewRight = (view->right - view->left) - 1;
    int viewBottom = (view->bottom - view->top) - 1;
// Draw only if the picture overlaps the view at all; then cut off the parts
// outside it.
    if (dx <= viewRight && dy <= viewBottom && x1 >= 0 && y1 >= 0) {
        if (dx < 0) {
            sx = -dx;
            dx = 0;
        }
        if (dy < 0) {
            sy = -dy;
            dy = 0;
        }
        if (viewRight < x1) {
            right = (right - x1) + viewRight;
        }
        if (viewBottom < y1) {
            bottom = (bottom - y1) + viewBottom;
        }
// From view coordinates to coordinates inside the clip rectangle's bitmap.
        dx = (dx - clip->left) + view->left;
        dy = (dy - clip->top) + view->top;
        if (dx < 0) {
            dx += 0x20a0;
        }
        if (flags == 0) {
            bottom = (bottom - sy) + 1;
            right = (right - sx) + 1;
            int dstPitch = clip->right - clip->left;
            BYTE* bits = Touch();
            BlitTransparent(bits, sx, sy, pitch, target, dx, dy, dstPitch, right, bottom);
            return;
        }
        bottom = (bottom - sy) + 1;
        right = (right - sx) + 1;
        int dstPitch = clip->right - clip->left;
        BYTE* bits = Touch();
        BlitOpaque(bits, sx, sy, pitch, target, dx, dy, dstPitch, right, bottom);
    }
}

// Fills the rectangle [left, right) x [top, bottom) of the picture with one colour,
// 4 bytes at a time where possible. Used to blank a blackboard or a speech bubble.
// No clipping: the caller must stay inside the picture.
// 0x00413e20
void CImage::Fill(int left, int top, int right, int bottom, BYTE color)
{
    BYTE* bits = Touch();
    BYTE* row = bits + top * m_width;
    if (row < bits + m_width * bottom) {
        do {
            if (left < right) {
                BYTE* p = row + left;
                for (UINT n = (UINT)(right - left) >> 2; n != 0; n--) {
// The colour byte repeated 4 times, to write 4 pixels in one go.
                    *(DWORD*)p = ((DWORD)color << 24) | ((DWORD)color << 16) | ((DWORD)color << 8) | color;
                    p += 4;
                }
                for (UINT n = (right - left) & 3; n != 0; n--) {
                    *p = color;
                    p++;
                }
            }
            row += m_width;
        } while (row < bits + m_width * bottom);
    }
}

// Writes text into the picture with the built-in font, starting at (x, y). '|' starts
// a new line 12 pixels lower. Each glyph pixel is 0, 1 or 2 and picks color0..2
// (0 is normally the background). Characters advance by their own width + 1.
// REVIEW-BUG R-GE-26: there is no clipping. Text that runs past the right or bottom
// edge of the picture (or starts left of it) writes outside the picture's pixel
// buffer, corrupting other memory.
// REVIEW-BUG R-GE-27: the character code is used as a signed char, so characters
// 128..255 (accented letters such as those of German or French text) give a
// negative index and read glyph and width data from before the start of g_charset
// and g_charWidths. TextWidth has the same problem.
// 0x00413ea0
void CImage::DrawString(int x, int y, const char* text, BYTE color0, BYTE color1, BYTE color2)
{
    int startX = x;
    BYTE* bits = Touch();
    BYTE colors[3];
    colors[0] = color0;
    colors[1] = color1;
    colors[2] = color2;

    while (*text != '\0') {
        if (*text == '|') {
            y = y + 12;
            x = startX;
        } else {
            int rows = 12;
            const BYTE* glyph = g_charset + (signed char)*text * 0x48;
            BYTE* dst = bits + m_width * y + x;
            do {
                int col = 0;
                do {
                    dst[col] = colors[*glyph++];  // QUIRK-5: the glyph byte indexes the 3-byte table unchecked (0x413f2f `mov bl, [esp+ebx+0x10]`); CHARSET.DTA has pixel values 3..244 (the '!' glyph: four 0xf4), which take a byte of the stack past the table
                    col++;
                } while (col < 6);
                dst += m_width;
                rows--;
            } while (rows != 0);
            x = x + g_charWidths[(signed char)*text] + 1;
        }
        text++;
    }
}

// Re-colours every pixel through a 256-entry table (new colour = table[old colour]),
// e.g. to adapt pictures to the palette.
// 0x00413f80
void CImage::Remap(const BYTE* table)
{
    BYTE* p = Touch();
    int n = m_width * m_height;
    if (0 < n) {
        do {
            n--;
            *p = table[*p];
            p++;
        } while (n != 0);
    }
}

// Reads the picture's pixels from its sprite file into a newly allocated cache buffer.
// 0x00413fb0
BYTE* CImage::LoadBits()
{
    CFile* file = CGallery::GetFile(m_gallery->m_fileId);
    file->Seek(m_offset, CFile::begin);
    m_bits = AllocBits();
    file->Read(m_bits, m_width * m_height);
    m_flags |= BITS_CACHED;
    return m_bits;
}

// Gets a buffer for the pixels from the cache: first throws out least recently used
// pictures until the total stays within 700000 bytes. Sizes are rounded up to even.
// REVIEW-BUG R-GE-24: if the cache can't be brought under the limit (all loaded
// pictures are locked, or this one picture alone is bigger than 700000 bytes),
// the loop never ends; see PurgeOldest for what happens meanwhile.
// 0x00414000
BYTE* CImage::AllocBits()
{
    DWORD size = (m_width * m_height + 1) & ~1;
    while (g_cachedBytes + size > 700000) {
        PurgeOldest();
    }
    BYTE* bits;
// (MFC's new throws instead of returning NULL, so this retry loop never repeats.)
    while ((bits = new BYTE[size]) == NULL) {
        PurgeOldest();
    }
    g_cachedBytes += size;
    g_cachedImages++;
    return bits;
}

// Throws out the pixels of the least recently used loaded picture that is not locked.
// The picture touched last (lastUsed == g_imageClock) is never picked.
// If no picture qualifies (all loaded pictures locked or just used), victim is
// never set and PurgeBits runs on an uninitialised pointer (part of R-GE-24).
// 0x00414060
void CImage::PurgeOldest()
{
    if (g_cachedImages != 0) {
        DWORD oldest;
        CImage* victim;
        int galleryCount = g_galleries.GetSize();
        if (0 < galleryCount) {
            oldest = g_imageClock;
            int g = 0;
            do {
                CGallery* gallery = (CGallery*)g_galleries[g];
                int count = gallery->m_count;
                if (0 < count) {
                    CImage* image = gallery->m_images;
                    do {
                        if ((image->m_flags & BITS_CACHED) != 0) {
                            if ((image->m_flags & BITS_LOCKED) == 0) {
                                if (image->m_lastUsed < oldest) {
                                    victim = image;
                                    oldest = image->m_lastUsed;
                                }
                            }
                        }
                        image++;
                        count--;
                    } while (count != 0);
                }
                g++;
                galleryCount--;
            } while (galleryCount != 0);
        }
        victim->PurgeBits();
    }
}

// Gives the picture's pixels back to the cache, if they were loaded from the file.
// 0x004140d0
void CImage::PurgeBits()
{
    if (m_flags & BITS_CACHED) {
        m_flags &= ~BITS_CACHED;
        delete m_bits;
        g_cachedImages--;
        g_cachedBytes -= (m_width * m_height + 1) & ~1;
    }
}

// Start-up: loads the font file CHARSET.DTA from the Images folder: 0x2400 bytes of
// glyphs (128 x 72) and then 128 WORD widths.
// 0x00414120
void CImage::LoadCharset()
{
    char path[128];
    g_app->CopyPath(4, path, FALSE);
    strcat(path, "CHARSET.DTA");
    CFile file(path, CFile::shareDenyNone);
    g_charset = new BYTE[0x2400];  // 128 glyphs of 6 x 12
    file.Read(g_charset, 0x2400);
    file.Read(g_charWidths, sizeof(g_charWidths));
}

// Width in pixels of a text in the built-in font (each character's width + 1), for
// centring text. Steps through the string as multi-byte text (_mbsinc).
// 0x00414210
short CImage::TextWidth(const unsigned char* text)
{
    short width = 0;
    while (*text) {
        width += g_charWidths[(char)*text] + 1;
        text = _mbsinc(text);
    }
    return width;
}

