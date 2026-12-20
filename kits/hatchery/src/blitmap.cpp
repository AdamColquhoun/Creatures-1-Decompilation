// ---- Overview (plain English) ----
// Simple 256-colour pictures for the Hatchery scene and the code that draws them into the 320 x 240
// off-screen screen buffer. Pixels are kept top-down, one byte per pixel (a palette index), with no
// row padding. Drawing clips to s_clip (inclusive coordinates); the masked draw treats colour 0 as
// transparent, the opaque one copies every pixel 4 at a time. The screen buffer itself is bottom-up
// (like every Windows DIB): screen row y starts at byte (239 - y) * 320.
// The pixel memory of all pictures comes from one fixed 1.9 MB pool, handed out and given back like a
// stack (last loaded, first freed).
// Hatchery.exe (Creatures 1 applet) 8-bit bitmaps and the screen buffer (reconstruction). Class declaration: src/blitmap.h.
// Expanded from IMPLEMENT_SERIAL(Blitmap, CObject, 1) (MFC 4.0, _AFXDLL; its operator>> is not in the binary).
// Compiler-generated, not reconstructed as source: 0x00402080 scalar deleting destructor, 0x00401fe0 / 0x00401ff0 the
// AFX_CLASSINIT initializer (static object below, 0x0040a8a4), 0x00402690 / 0x004026a0 the dynamic initializer of s_clip
// (a CRect(0, 0, 319, 239) in the original), EH funclets 0x00401fc2 (CreateObject: operator delete 0x00401810) /
// 0x00402077 / 0x00402111 (the implicit CObject::~CObject 0x00402880) / 0x00402342 / 0x0040234a / 0x0040235c (Load's
// CString / CFile destructors), 0x00402770 / 0x00402780 and 0x004027c0 / 0x004027d0 the dynamic initializers of the two
// CStrings below (atexit destructors 0x004027a0 / 0x004027f0).
#include <windows.h>
#include <string.h>
#include "blitmap.h"

// RE_CLASS(Blitmap)
// RE_HOOK(CreateObject, 0x00401f60)
// RE_HOOK(GetRuntimeClass, 0x00402000)
// RE_HOOK(Blitmap, 0x00402010)
// RE_HOOK(~Blitmap, 0x004020a0)
// RE_HOOK(Load, 0x00402120)
// RE_HOOK(DrawMasked, 0x00402370)
// RE_HOOK(Draw, 0x004024d0)
// RE_HOOK(DrawAt, 0x00402500)
// RE_HOOK(DrawOpaque, 0x00402530)
// RE_HOOK(SetScreen, 0x004026d0)
// RE_HOOK(SetClip, 0x004026e0)
// RE_HOOK(SetClipRect, 0x00402750)
// RE_HOOK(PixelAlloc, 0x00402810)
// RE_HOOK(PixelFree, 0x00402840)

// MFC run-time type info: the base class of Blitmap is CObject.
static CRuntimeClass* __stdcall Blitmap_GetBaseClass()  // 0x00401fd0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Blitmap::classBlitmap = {
    "Blitmap", sizeof(Blitmap), 1, &Blitmap::CreateObject, &Blitmap_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Blitmap(RUNTIME_CLASS(Blitmap));

// The clip rectangle starts as the whole screen (inclusive: 0..319, 0..239).
RECT Blitmap::s_clip = {0, 0, 319, 239};  // 0x0040a8b0
BYTE* Blitmap::s_screen;                  // 0x0040a8c4
BYTE* Blitmap::s_pixelCursor = NULL;      // 0x0040a1e0
BYTE Blitmap::s_pixelArena[0x1ceb20];     // 0x0040a8c8

// xpvalidate KD05: two file-level CStrings of this unit, constructed at start-up (C++ initialiser table entries 0x0040a020 /
// 0x0040a024, between Blitmap's AFX_CLASSINIT 0x0040a018 / s_clip 0x0040a01c and CHatcheryView's 0x0040a028; their code
// lies between SetClipRect 0x00402750 and PixelAlloc 0x00402810) and destroyed at exit; no code reads them. Names invented.
static CString s_rootDir("C:\\");        // 0x0040a8c0 ("C:\\" 0x0040a134)
static CString s_dataDir("C:\\Data\\");  // 0x0040a8a0 ("C:\\Data\\" 0x0040a1e8)

// MFC factory: a new, empty picture.
// 0x00401f60
CObject* __stdcall Blitmap::CreateObject()
{
    return new Blitmap;
}

// Returns the class descriptor above.
// 0x00402000
CRuntimeClass* Blitmap::GetRuntimeClass() const
{
    return (CRuntimeClass*)&Blitmap::classBlitmap;
}

// Constructor: an empty picture (transparent mode, no pixels).
// 0x00402010
Blitmap::Blitmap()
{
    m_opaque = FALSE;
    m_width = 0;
    m_height = 0;
    m_pixels = NULL;
    m_unknown0c = 0x80;
}

// Destructor: gives the picture's pixels back to the pool.
// 0x004020a0
Blitmap::~Blitmap()
{
    // Compiler-generated around this body: the Blitmap_vftable (0x004084a0) store
    // into this+0 (shared with the constructor), the SEH frame, and the trailing
    // call of FUN_00402111 (EH funclet for the CObject base destructor, 0x00402880).
    if (m_pixels != NULL) {
        PixelFree(m_width * m_height);
        m_pixels = NULL;
    }
}

// Loads a picture. A .BMP file: file header, info header, the 1 KB colour table skipped, then the
// bottom-up rows (each padded to 4 bytes), stored top-down without padding. Any other file: a 12-byte
// header (unknown DWORD, WORD width, WORD height, DWORD byte count) and the raw pixels. `opaque` says
// whether colour 0 is drawn (TRUE, used for the background) or transparent.
// 0x00402120
BOOL Blitmap::Load(LPCSTR path, BOOL opaque)
{
    CFile file;
    CString name(path);
    CString ext = name.Right(3);
    ext.MakeUpper();

    if (!file.Open(name, CFile::modeRead, NULL)) {
        // REVIEW-QUIRK R-HAT-17: on failure the only message is a box showing the bare file name, with no
        // explanation; the picture then stays empty (draws nothing).
        AfxMessageBox(name, 0, 0);
        return FALSE;
    }

    m_opaque = opaque;

    if (_mbscmp((const unsigned char*)(LPCSTR)ext, (const unsigned char*)"BMP") == 0) {
        // The .BMP is assumed to be 8-bit, bottom-up and to have a full 256-entry colour table; nothing is
        // checked, and the read results are not checked either.
        BITMAPFILEHEADER fileHeader;
        BITMAPINFOHEADER infoHeader;

        file.Read(&fileHeader, sizeof(BITMAPFILEHEADER));
        file.Read(&infoHeader, sizeof(BITMAPINFOHEADER));
        file.Seek(256 * sizeof(RGBQUAD), CFile::current);

        if (m_pixels != NULL) {
            PixelFree(m_width * m_height);
        }

        int width = infoHeader.biWidth;
        int rows = infoHeader.biHeight;
        // REVIEW-QUIRK R-HAT-18: when the pool is full, PixelAlloc silently returns the start of the pool, so the
        // new picture would overwrite the first loaded ones. The Hatchery's pictures use only a small part of
        // the 1.9 MB pool, so it never happens.
        m_pixels = PixelAlloc(rows * width);
        m_width = width;
        m_height = rows;

        int padding = 0;
        if (width % 4 != 0) {
            padding = 4 - width % 4;
        }

        // Rows are stored top-down, so the first row in the file (the bottom row) goes to the last line.
        BYTE* row = m_pixels + (rows - 1) * width;
        if (rows > 0) {
            do {
                file.Read(row, width);
                if (padding != 0) {
                    file.Seek(padding, CFile::current);
                }
                row -= width;
                rows--;
            } while (rows != 0);
        }
    } else {
        struct {
            DWORD unknown;
            WORD width;
            WORD height;
            DWORD size;
        } header;

        file.Read(&header, 12);

        if (m_pixels != NULL) {
            PixelFree(m_width * m_height);
        }

        m_pixels = PixelAlloc(header.size);
        m_width = header.width;
        m_height = header.height;
        file.Read(m_pixels, header.size);
    }

    file.Close();
    m_unknown0c = 0x80;
    return TRUE;
}

// Draws the part (srcX, srcY, width x height) of the picture at (x, y) on the screen, skipping colour-0
// pixels; opaque pictures go to DrawOpaque instead. Clipped to s_clip.
// The size is limited to the picture's size, but srcX / srcY are not taken into account, so a part that
// starts inside the picture can read past its right edge or bottom. The callers stay within bounds.
// 0x00402370
void Blitmap::DrawMasked(int x, int y, int width, int height, int srcX, int srcY)
{
    if (m_opaque != 0) {
        DrawOpaque(x, y, width, height, srcX, srcY);
        return;
    }
    if (m_pixels == NULL) {
        return;
    }

    int stride = m_width;
    if (stride < width) {
        width = stride;
    }
    int rows = height;
    if (m_height < height) {
        rows = m_height;
    }
    if (s_clip.bottom < y + rows - 1) {
        rows = (s_clip.bottom - y) + 1;
    }
    if (y < s_clip.top) {
        rows = (rows - s_clip.top) + y;
        srcY = srcY + (s_clip.top - y);
        y = s_clip.top;
    }
    if (0 < rows) {
        if (x < s_clip.left) {
            width = width + (x - s_clip.left);
            srcX = srcX + (s_clip.left - x);
            x = s_clip.left;
        }
        if (s_clip.right < width + x - 1) {
            width = (s_clip.right - x) + 1;
        }
        if (0 < width) {
            // 0x12ac0 = 239 * 320: the start of screen row 0 in the bottom-up buffer; each row up the screen is 0x140
            // (320) bytes lower in memory.
            BYTE* dst = s_screen + x + y * -0x140 + 0x12ac0;
            BYTE* src = m_pixels + srcX + srcY * stride;
            do {
                int i = width - 1;
                do {
                    if (src[i] != 0) {
                        dst[i] = src[i];
                    }
                    i = i - 1;
                } while (-1 < i);
                dst = dst - 0x140;
                src = src + stride;
                rows = rows - 1;
            } while (rows != 0);
        }
    }
}

// Draws the whole picture at (x, y).
// 0x004024d0
void Blitmap::Draw(int x, int y)
{
    if (m_opaque == FALSE) {
        DrawMasked(x, y, m_width, m_height, 0, 0);
        return;
    }
    DrawOpaque(x, y, m_width, m_height, 0, 0);
}

// Draws the whole picture at the given point.
// 0x00402500
void Blitmap::DrawAt(const POINT* pos)
{
    if (m_opaque == FALSE) {
        DrawMasked(pos->x, pos->y, m_width, m_height, 0, 0);
        return;
    }
    DrawOpaque(pos->x, pos->y, m_width, m_height, 0, 0);
}

// Copies the part (srcX, srcY, width x height) of the picture to (x, y) on the screen, every pixel,
// clipped to s_clip: 4 bytes at a time, then the remaining 1..3 bytes of each row.
// 0x00402530
void Blitmap::DrawOpaque(int x, int y, int width, int height, int srcX, int srcY)
{
    if (m_pixels == NULL) {
        return;
    }

    if (m_width < width) {
        width = m_width;
    }
    int rows = height;
    if (m_height < height) {
        rows = m_height;
    }
    if (s_clip.bottom < y + rows - 1) {
        rows = (s_clip.bottom - y) + 1;
    }
    if (y < s_clip.top) {
        rows = (rows - s_clip.top) + y;
        srcY = srcY + (s_clip.top - y);
        y = s_clip.top;
    }
    if (rows <= 0) {
        return;
    }

    if (x < s_clip.left) {
        width = (width - s_clip.left) + x;
        srcX = srcX + (s_clip.left - x);
        x = s_clip.left;
    }
    if (s_clip.right < x + width - 1) {
        width = (s_clip.right - x) + 1;
    }
    if (width <= 0) {
        return;
    }

    int stride = m_width;
    int tail = width % 4;
    int body = width - tail;

    BYTE* dst = s_screen + x + y * -0x140 + 0x12ac0;
    BYTE* src = m_pixels + srcX + srcY * m_width;

    do {
        DWORD* d = (DWORD*)dst;
        DWORD* s = (DWORD*)src;
        for (int n = body / 4; n != 0; n--) {
            *d++ = *s++;
        }
        dst = (BYTE*)d;
        src = (BYTE*)s;

        // REVIEW-BUG R-HAT-19: the leftover-bytes loop is wrong. With 1 byte left over (width = 4n + 1) it copies
        // nothing, so the rightmost column is not drawn; with none left over it copies one byte that was already
        // copied (harmless). Only the 320-pixel background is drawn opaque and always at full width, so the
        // missing column never shows in the Hatchery.
        if (tail - 1 != 0) {
            int i = tail - 1;
            do {
                dst[i] = src[i];
                i--;
            } while (-1 < i);
        }

        // Move to the next row: the source down one row (stride), the screen one row up (0x140 bytes back).
        src = src + (stride - width) + tail;
        dst = dst + (-0x140 - width) + tail;
        rows--;
    } while (rows != 0);
}

// Tells all pictures which buffer is the screen (the DibSurface's pixels).
// 0x004026d0
void Blitmap::SetScreen(BYTE* screen)
{
    s_screen = screen;
}

// Sets the clip rectangle, each edge limited to the 320 x 240 screen (inclusive coordinates).
// 0x004026e0
void Blitmap::SetClip(int left, int top, int right, int bottom)
{
    if (left < 0) {
        left = 0;
    }
    if (top < 0) {
        top = 0;
    }
    if (right < 0) {
        right = 0;
    }
    if (bottom < 0) {
        bottom = 0;
    }
    if (left > 319) {
        left = 319;
    }
    if (top > 239) {
        top = 239;
    }
    if (right > 319) {
        right = 319;
    }
    if (bottom > 239) {
        bottom = 239;
    }
    SetRect(&s_clip, left, top, right, bottom);
}

// Sets the clip rectangle from a RECT (its right / bottom are used as inclusive edges).
// 0x00402750
void Blitmap::SetClipRect(RECT rect)
{
    SetClip(rect.left, rect.top, rect.right, rect.bottom);
}

// Hands out `size` bytes from the pixel pool (bump allocation). See R-HAT-18 for the full pool.
// 0x00402810
BYTE* Blitmap::PixelAlloc(int size)
{
    BYTE* p = s_pixelCursor;
    if (s_pixelCursor == NULL) {
        p = s_pixelArena;
    }
    s_pixelCursor = p;
    if (s_pixelArena + sizeof(s_pixelArena) < p + size) {
        return s_pixelArena;
    }
    s_pixelCursor = p + size;
    return p;
}

// Gives back the last `size` bytes handed out. It does not check which picture they belonged to, so
// pictures must be freed in the reverse order of loading for the pool to stay consistent; the view's
// pictures are only freed when the program ends, when the order no longer matters.
// 0x00402840
void Blitmap::PixelFree(int size)
{
    if (s_pixelArena + size <= s_pixelCursor) {
        s_pixelCursor -= size;
    }
}
