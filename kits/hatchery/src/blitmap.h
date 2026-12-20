// ---- Overview (plain English) ----
// Declares Blitmap, a small 256-colour picture (background, eggs, fan frames...) that draws itself into
// the Hatchery's 320 x 240 off-screen buffer, with clipping and optional transparency (colour 0).
// The pictures' pixels come from one big fixed memory pool.
// Hatchery.exe (Creatures 1 applet) 8-bit bitmaps and the off-screen buffer they are drawn into (reconstruction; members in
// src/blitmap.cpp). A Blitmap holds width * height palette indices, rows top-down, loaded from a .BMP (8-bit, bottom-up rows
// padded to 4 bytes, the 256-entry palette skipped) or from a raw file (a 12-byte header: a DWORD, the WORD width and height,
// the DWORD pixel byte count, then the pixels). Pixels come from one static bump arena (PixelAlloc / PixelFree, last in first
// out). Draw* copy into the 320 x 240 screen buffer s_screen (a bottom-up DIB: screen row y is at 0x12ac0 - y * 0x140)
// clipped to s_clip; the masked draw skips colour 0.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// One picture, plus (static) the shared screen buffer, clip rectangle and pixel pool.
class Blitmap : public CObject {  // 0x18 bytes, vtable 0x004084a0, CRuntimeClass 0x0040a1c8 (schema 1)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00401f60
    static const CRuntimeClass classBlitmap;         // 0x0040a1c8 (its _GetBaseClass, 0x00401fd0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00402000

    int m_width;        // +0x04
    int m_height;       // +0x08
    int m_unknown0c;    // +0x0c 0x80 after construction and after every successful Load (not read by these members)
    BOOL m_opaque;      // +0x10 Load's second argument: nonzero = no transparent colour (Draw / DrawMasked use DrawOpaque)
    BYTE* m_pixels;     // +0x14 m_width * m_height bytes from PixelAlloc (NULL: nothing loaded)

    Blitmap();                                                                     // 0x00402010
    virtual ~Blitmap();                                                            // 0x004020a0 (scalar deleting destructor 0x00402080, vtable +0x04)
    BOOL Load(LPCSTR path, BOOL opaque);                                           // 0x00402120
    void DrawMasked(int x, int y, int width, int height, int srcX, int srcY);      // 0x00402370 colour 0 transparent (DrawOpaque when m_opaque)
    void Draw(int x, int y);                                                       // 0x004024d0 the whole bitmap
    void DrawAt(const POINT* pos);                                                 // 0x00402500 the whole bitmap at *pos
    void DrawOpaque(int x, int y, int width, int height, int srcX, int srcY);      // 0x00402530 dwords, then the remaining bytes

    // the screen buffer and the pixel arena (static: cdecl, no object)
    static RECT s_clip;                    // 0x0040a8b0 inclusive clip rectangle in screen pixels (initially 0, 0, 319, 239)
    static BYTE* s_screen;                 // 0x0040a8c4 the 320 x 240 screen buffer (bottom-up rows of 0x140 bytes)
    static BYTE* s_pixelCursor;            // 0x0040a1e0 next free arena byte (NULL until the first PixelAlloc)
    static BYTE s_pixelArena[0x1ceb20];    // 0x0040a8c8 .. 0x005d93e8
    static void SetScreen(BYTE* screen);                              // 0x004026d0
    static void SetClip(int left, int top, int right, int bottom);    // 0x004026e0 each clamped to the screen, then SetRect(&s_clip, ...)
    static void SetClipRect(RECT rect);                               // 0x00402750 SetClip of the rectangle's four fields
    static BYTE* PixelAlloc(int size);                                // 0x00402810 bump allocation (the arena start when it does not fit)
    static void PixelFree(int size);                                  // 0x00402840 gives back the last `size` bytes
};
#pragma pack(pop)
VALIDATE_SIZE(Blitmap, 0x18);
VALIDATE_OFFSET(Blitmap, m_width, 0x04);
VALIDATE_OFFSET(Blitmap, m_height, 0x08);
VALIDATE_OFFSET(Blitmap, m_unknown0c, 0x0c);
VALIDATE_OFFSET(Blitmap, m_opaque, 0x10);
VALIDATE_OFFSET(Blitmap, m_pixels, 0x14);
