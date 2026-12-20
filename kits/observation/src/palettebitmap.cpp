// ---- Overview (plain English) ----
// CPaletteBitmap loads a 256-colour (or fewer) bitmap resource together with a palette built from
// its colour table, so the cover page and the alert box can draw it with the right colours on a
// 256-colour display. It also keeps a copy of the bitmap's header and colour table (unused
// afterwards apart from being freed).
// observation.exe (Creatures 1 applet "Observation Kit") palette bitmap CPaletteBitmap (reconstruction; tick 7-9 scaffold (queue 9): the
// hooked member starts as the placeholder body, the reference body is in refs/coverpage/palettebitmap_ref.cpp). Class declaration (with the
// inline destructor): src/palettebitmap.h. Compiler-generated or inline MFC code of this file, not reconstructed as source: the
// constructor's EH funclets 0x004029d4 / 0x004029dc (~CObject / ~CGdiObject of the new CPalette while it is built inline), 0x00402a3a
// (CObject::operator delete copy 0x00401750 on the new CPalette block), 0x00402a44 / 0x00402a4c / 0x00402a5e (~CObject / ~CGdiObject /
// ~CBitmap of m_bitmap); the inline MFC copies emitted here: CBitmap (vtable 0x00408728: scalar deleting destructor 0x00402a70 with
// 0x00402acf, ~CBitmap 0x00402ae0 with 0x00402b27) and CPalette (vtable 0x00408710: scalar deleting destructor 0x00402b30 with
// 0x00402b8f).
#include <windows.h>
#include <string.h>
#include "palettebitmap.h"

// RE_CLASS(CPaletteBitmap)
// RE_HOOK(CPaletteBitmap, 0x00402800)

// Loads bitmap resource nIDResource as a DIB section, then reads the resource's header for the size
// and colour count, copies header + colour table into a global memory block and makes a CPalette
// from the colours.
// 0x00402800
CPaletteBitmap::CPaletteBitmap(UINT nIDResource)
{
    m_bitmap.Attach(::LoadImage(::GetModuleHandle(NULL), MAKEINTRESOURCE(nIDResource), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
    m_hasPalette = FALSE;
    m_palette = NULL;

    HRSRC hRes = ::FindResource(NULL, MAKEINTRESOURCE(nIDResource), RT_BITMAP);
    if (hRes != NULL) {
        BITMAPINFOHEADER* lpbi = (BITMAPINFOHEADER*)::LockResource(::LoadResource(NULL, hRes));
        // Only bitmaps with a colour table (8 bits per pixel or less) get a palette and a size. Otherwise
        // m_width / m_height / m_hDib stay uninitialised, and the painting code would use garbage sizes
        // (the destructor would free a garbage m_hDib). All the kit's own bitmaps are 8-bit.
        if (lpbi != NULL && lpbi->biSize >= sizeof(BITMAPINFOHEADER) && lpbi->biBitCount <= 8) {
            RGBQUAD* pRgb = (RGBQUAD*)((BYTE*)lpbi + lpbi->biSize);
            int nColors = lpbi->biClrUsed;
            if (nColors == 0)
                nColors = 1 << lpbi->biBitCount;
            m_width = lpbi->biWidth;
            m_height = lpbi->biHeight;
            // sizeof(BITMAPINFO) already holds one colour, so one colour (4 bytes) more than needed is copied.
            m_dibSize = sizeof(BITMAPINFO) + nColors * sizeof(RGBQUAD);
            m_hDib = ::GlobalAlloc(GHND, m_dibSize);
            if (m_hDib != NULL) {
                m_pDib = ::GlobalLock(m_hDib);
                if (m_pDib != NULL) {
                    DWORD* pDst = (DWORD*)m_pDib;
                    DWORD* pSrc = (DWORD*)lpbi;
                    DWORD nBytes = m_dibSize;
                    for (DWORD nDwords = nBytes >> 2; nDwords != 0; nDwords--) {
                        *pDst = *pSrc;
                        pSrc++;
                        pDst++;
                    }
                    BYTE* pDstB = (BYTE*)pDst;
                    BYTE* pSrcB = (BYTE*)pSrc;
                    for (nBytes = nBytes & 3; nBytes != 0; nBytes--) {
                        *pDstB = *pSrcB;
                        pSrcB++;
                        pDstB++;
                    }
                    HGLOBAL hPal = ::GlobalAlloc(GHND, sizeof(LOGPALETTE) + nColors * sizeof(PALETTEENTRY));
                    if (hPal != NULL) {
                        LOGPALETTE* pPal = (LOGPALETTE*)::GlobalLock(hPal);
                        pPal->palVersion = 0x300;
                        pPal->palNumEntries = (WORD)nColors;
                        if (0 < nColors) {
                            int i = 0;
                            do {
                                pPal->palPalEntry[i].peRed = pRgb[i].rgbRed;
                                pPal->palPalEntry[i].peGreen = pRgb[i].rgbGreen;
                                pPal->palPalEntry[i].peBlue = pRgb[i].rgbBlue;
                                pPal->palPalEntry[i].peFlags = 0;
                                i++;
                            } while (i < nColors);
                        }
                        m_palette = new CPalette;
                        m_palette->CreatePalette(pPal);
                        ::GlobalUnlock(hPal);
                        ::GlobalFree(hPal);
                        m_hasPalette = TRUE;
                    }
                }
            }
        }
    }
}
