// ---- Overview (plain English) ----
// Declares DibSurface, the Hatchery's off-screen drawing surface: a 320 x 240, 256-colour Windows DIB
// section that the Blitmaps draw into and that is then copied to the window.
// Hatchery.exe (Creatures 1 applet) off-screen 8-bit surface the view draws the scene into (an invented name;
// reconstruction, members in src/dibsurface.cpp; CHatcheryView embeds one at +0x60). It owns the 320 x 240 pixel buffer
// that Blitmap draws into (Create passes it to Blitmap::SetScreen), its BITMAPINFO with 256 RGBQUADs, and (when gdi32
// exports CreateDIBSection, i.e. not on Win32s) a DIB section made for the palette by SetPalette, which then becomes the
// screen instead of m_bits; Blit copies a rectangle of the DIB section to a DC.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The off-screen 8-bit drawing surface.
class DibSurface : public CObject {  // 0x20 bytes, vtable 0x004084d0 (not DYNAMIC: GetRuntimeClass is CObject's)
public:
    BITMAPINFO* m_info;         // +0x04 0x428 bytes: BITMAPINFOHEADER + 256 RGBQUADs
    BYTE* m_bits;               // +0x08 the pixel buffer (width rounded up to 4, times height); SetPalette frees it
    BOOL m_ownsBits;            // +0x0c m_bits was allocated here (the destructor and Create free it only then)
    BITMAPINFO* m_palInfo;      // +0x10 0x228 bytes: the header + 256 WORD palette indices (DIB_PAL_COLORS form; built by Create, never read)
    BOOL m_haveDibSection;      // +0x14 CreateDIBSection was found (not on Win32s)
    FARPROC m_createDIBSection; // +0x18 GetProcAddress(gdi32, "CreateDIBSection") (SetPalette calls it unchecked)
    HBITMAP m_bitmap;           // +0x1c the DIB section (SetPalette), selected by Blit

    DibSurface();                                                                       // 0x00402890 (320 x 240)
    virtual ~DibSurface();                                                              // 0x00402970 (scalar deleting 0x00402950)
    BOOL Create(int width, int height);                                                 // 0x00402a20
    void SetPalette(CDC* pDC, CPalette* pPalette, const PALETTEENTRY* entries);         // 0x00402b80 256 entries
    virtual void Blit(CDC* pDC, int x, int y, int srcX, int srcY, int width, int height);  // vtable +0x14, 0x00402c40
};
VALIDATE_SIZE(DibSurface, 0x20);
VALIDATE_OFFSET(DibSurface, m_bitmap, 0x1c);
