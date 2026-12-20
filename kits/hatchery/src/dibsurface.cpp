// ---- Overview (plain English) ----
// The Hatchery's off-screen drawing surface: a 320 x 240, 8-bit picture. It starts as a plain memory
// buffer; once the scene's palette is known (SetPalette) it becomes a Windows DIB section with those
// colours, and the Blitmaps draw straight into its pixels. Blit copies a rectangle of it to the window.
// Hatchery.exe (Creatures 1 applet) off-screen 8-bit surface (reconstruction). Class declaration: src/dibsurface.h.
// Compiler-generated or inline MFC code, not reconstructed as source: the scalar deleting destructor 0x00402950, the
// inline CObject constructor (CObject vtable 0x004084b8 store) and destructor (0x00402880 through the EH funclets
// 0x00402946 (constructor) / 0x00402a0b (destructor)), and CObject's own scalar deleting destructor copy 0x00402860
// (vtable 0x004084b8).
#include <windows.h>
#include <string.h>
#include "dibsurface.h"
#include "blitmap.h"

// RE_CLASS(DibSurface)
// RE_HOOK(DibSurface, 0x00402890)
// RE_HOOK(~DibSurface, 0x00402970)
// RE_HOOK(Create, 0x00402a20)
// RE_HOOK(SetPalette, 0x00402b80)
// RE_HOOK(Blit, 0x00402c40)

typedef HBITMAP(WINAPI* CREATEDIBSECTION)(HDC, const BITMAPINFO*, UINT, void**, HANDLE, DWORD);

// Constructor: makes the 320 x 240 buffer and looks up CreateDIBSection in GDI32. The version test
// skips that on Win32s (Windows 3.1 running 32-bit programs), which has no DIB sections.
// 0x00402890
DibSurface::DibSurface()
{
    m_info = NULL;
    m_bits = NULL;
    m_palInfo = NULL;
    m_haveDibSection = FALSE;
    m_bitmap = NULL;
    m_ownsBits = TRUE;

    Create(320, 240);

    // REVIEW-BUG R-HAT-20: on Win32s (or if the lookup fails) m_createDIBSection is left unset and
    // m_haveDibSection FALSE, but SetPalette calls the pointer anyway without checking, which would crash.
    // The Hatchery therefore cannot run on Win32s; on Windows 95 / NT it is always found.
    if ((GetVersion() & 0x800000ff) != 0x80000003) {
        HMODULE gdi = GetModuleHandleA("gdi32");
        if (gdi != NULL) {
            m_createDIBSection = GetProcAddress(gdi, "CreateDIBSection");
            if (m_createDIBSection != NULL) {
                m_haveDibSection = TRUE;
            }
        }
    }
}

// Destructor: frees the headers, the buffer (if owned) and the DIB section.
// 0x00402970
DibSurface::~DibSurface()
{
    if (m_info != NULL) {
        delete[] (BYTE*)m_info;
    }
    if (m_ownsBits && m_bits != NULL) {
        delete[] m_bits;
    }
    if (m_palInfo != NULL) {
        delete[] (BYTE*)m_palInfo;
    }
    if (m_bitmap != NULL) {
        DeleteObject(m_bitmap);
    }
}

// Makes a blank width x height 8-bit buffer with a placeholder colour table (shades of green) and a
// second header with palette indexes; then makes it the Blitmaps' screen.
// 0x00402a20
BOOL DibSurface::Create(int width, int height)
{
    if (m_info != NULL) {
        ::operator delete(m_info);
    }
    if (m_ownsBits != 0 && m_bits != NULL) {
        ::operator delete(m_bits);
    }

    m_info = (BITMAPINFO*)::operator new(sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD));
    if (m_info == NULL) {
        return FALSE;
    }

    UINT size = ((width + 3) & ~3) * height;
    m_bits = (BYTE*)::operator new(size);
    if (m_bits == NULL) {
        ::operator delete(m_info);
        m_info = NULL;
        return FALSE;
    }

    DWORD* header = (DWORD*)m_info;
    m_ownsBits = TRUE;
    // The info header: size 40, width, height (positive: bottom-up), 1 plane, 8 bits per pixel, the rest 0.
    header[0] = sizeof(BITMAPINFOHEADER);
    header[1] = width;
    header[2] = height;
    int i = 0;
    *(WORD*)&header[3] = 1;
    *(WORD*)((BYTE*)header + 0xe) = 8;
    header[4] = 0;
    header[5] = 0;
    header[6] = 0;
    header[7] = 0;
    header[8] = 0;
    header[9] = 0;

    BYTE* color = (BYTE*)m_info + sizeof(BITMAPINFOHEADER);
    do {
        color[2] = 0;
        color[0] = 0;
        color[1] = (BYTE)i;
        i = i + 1;
        color[3] = 0;
        color = color + 4;
    } while (i < 256);

    if (m_palInfo != NULL) {
        ::operator delete(m_palInfo);
    }

    DWORD* dst = (DWORD*)::operator new(sizeof(BITMAPINFOHEADER) + 256 * sizeof(WORD));
    m_palInfo = (BITMAPINFO*)dst;
    if (dst == NULL) {
        return FALSE;
    }

    DWORD* src = header;
    for (i = 10; i != 0; i = i - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    i = 0;
    m_palInfo->bmiHeader.biClrUsed = 0;
    WORD* indices = (WORD*)((BYTE*)m_palInfo + sizeof(BITMAPINFOHEADER));
    do {
        *indices = (WORD)i;
        indices = indices + 1;
        i = i + 1;
    } while (i < 256);

    // Clear the buffer to colour 0, 4 bytes at a time.
    DWORD* zero = (DWORD*)m_bits;
    for (UINT n = size >> 2; n != 0; n = n - 1) {
        *zero = 0;
        zero = zero + 1;
    }
    // This "leftover bytes" loop starts at 0 and never runs (the buffer size is a multiple of 4 anyway).
    for (i = 0; i != 0; i = i - 1) {
        *(BYTE*)zero = 0;
        zero = (DWORD*)((BYTE*)zero + 1);
    }

    Blitmap::SetScreen(m_bits);
    return TRUE;
}

// Copies the 256 palette colours into the colour table, frees the plain buffer and creates a DIB section
// with those colours (the palette selected into the window's DC); its pixels become the Blitmaps'
// screen. Called once, from CHatcheryView::LoadPalette.
// 0x00402b80
void DibSurface::SetPalette(CDC* pDC, CPalette* pPalette, const PALETTEENTRY* entries)
{
    if (m_bitmap != NULL) {
        DeleteObject(m_bitmap);
    }
    // The buffer is freed whether or not it is owned, and m_ownsBits is not cleared; harmless, since the
    // pointer is set to NULL.
    if (m_bits != NULL) {
        delete[] m_bits;
        m_bits = NULL;
    }

    for (int i = 0; i < 256; i++) {
        m_info->bmiColors[i].rgbBlue = entries[i].peBlue;
        m_info->bmiColors[i].rgbRed = entries[i].peRed;
        m_info->bmiColors[i].rgbGreen = entries[i].peGreen;
        m_info->bmiColors[i].rgbReserved = 0;
    }

    // The test of pDC below comes after pDC has already been used, so it can never help.
    HDC hdc = NULL;
    CPalette* oldPalette = pDC->SelectPalette(pPalette, FALSE);
    pDC->RealizePalette();
    if (pDC != NULL) {
        hdc = pDC->m_hDC;
    }

    void* bits = NULL;
    // REVIEW-BUG R-HAT-21: the result is not checked. If CreateDIBSection fails (low memory, unusual display),
    // bits stays NULL and becomes the screen, and the next drawing writes near address 0 and crashes.
    m_bitmap = ((CREATEDIBSECTION)m_createDIBSection)(hdc, m_info, DIB_RGB_COLORS, &bits, NULL, 0);

    pDC->SelectPalette(oldPalette, FALSE);
    Blitmap::SetScreen((BYTE*)bits);
}

// Copies a rectangle of the DIB section (srcX, srcY, width x height) to the DC at (x, y) through a
// temporary memory DC.
// 0x00402c40
void DibSurface::Blit(CDC* pDC, int x, int y, int srcX, int srcY, int width, int height)
{
    HDC hdcDest = NULL;
    if (pDC != NULL) {
        hdcDest = pDC->m_hDC;
    }
    HDC memDC = CreateCompatibleDC(hdcDest);
    HGDIOBJ oldBitmap = SelectObject(memDC, m_bitmap);
    hdcDest = NULL;
    if (pDC != NULL) {
        hdcDest = pDC->m_hDC;
    }
    BitBlt(hdcDest, x, y, width, height, memDC, srcX, srcY, SRCCOPY);
    SelectObject(memDC, oldBitmap);
    DeleteDC(memDC);
}
