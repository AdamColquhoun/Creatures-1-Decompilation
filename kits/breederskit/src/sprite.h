// ---- Overview (plain English) ----
// CSprite is one small 256-colour picture (for example one frame of an animation) that can be copied
// into a larger CDIB picture, optionally treating colour 0 as transparent. It loads from a .bmp file or
// from a ".spr" file (the same pixels saved in MFC's archive format; the game writes one, temp.spr, when a
// kit asks it for a picture of an object with the CAOS "dde: pict"). CPhasedSprite builds animations from these.
//
// BreedersKit.exe CSprite (18-member sprite group; class methods in src/sprite.cpp). Stores one 8-bit bottom-up image with padded
// rows and can own its pixels or share a caller-provided block. CSprite is used by CPhasedSprite and the applet pages.
// IMPLEMENT_SERIAL(CSprite, CObject, 0) is expanded in src/sprite.cpp; SerializeBits is a non-virtual helper.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// One 8-bit image with its size; can own its pixels or point into a block owned by someone else.
class CSprite : public CObject {  // 0x18 bytes; target vtable 0x0040ffd0 and runtime-class symbol 0x004126e8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSprite;           // 0x004126e8 (schema 0)
    static CObject* __stdcall CreateObject();          // 0x0040ba10
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040bab0

    BYTE* m_pBits;    // +0x04 the rows, bottom-up (own allocation, or a part of the caller's block)
    BOOL m_bMyBits;   // +0x08 TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_stride;     // +0x0c bytes per row (archived together with m_height as 8 raw bytes); not set by the constructor
    int m_height;     // +0x10 rows; not set by the constructor
    int m_width;      // +0x14 pixels per row (archived as a WORD; Load: biWidth); not set by the constructor

    // Members: loading (by file extension), pixel lookup and drawing into a CDIB.
    CSprite();                                                          // 0x0040bac0
    virtual ~CSprite();                                                 // 0x0040bb50
    void SerializeBits(CArchive& ar, BYTE* pBits);                      // 0x0040bbd0; pBits supplies a caller's pixel block while loading
    BOOL LoadFile(LPCSTR pszFileName);                                  // 0x0040bcd0 dispatches .bmp / .spr by extension
    BOOL Load(LPCSTR pszFileName);                                      // 0x0040bd80 loads an 8-bit .bmp
    BOOL LoadSerialized(LPCSTR pszFileName);                            // 0x0040bf80 reads a serialized .spr file
    BYTE* GetPixelAddress(int x, int y);                                // 0x0040c0d0 NULL when x >= m_width or y >= m_height (signed)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip);  // 0x0040c100 pPos / pClip in pDst coordinates (pClip may be NULL)
};

// Reads a decimal number at the start of a string; also returns how many digits it used.
int __cdecl ParseNumber(LPCSTR psz, int* length);  // 0x0040c230
#pragma pack(pop)
VALIDATE_SIZE(CSprite, 0x18);
VALIDATE_OFFSET(CSprite, m_pBits, 0x04);
VALIDATE_OFFSET(CSprite, m_bMyBits, 0x08);
VALIDATE_OFFSET(CSprite, m_stride, 0x0c);
VALIDATE_OFFSET(CSprite, m_height, 0x10);
VALIDATE_OFFSET(CSprite, m_width, 0x14);
