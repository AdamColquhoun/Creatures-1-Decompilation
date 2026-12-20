// ---- Overview (plain English) ----
// CSprite is a small 8-bit picture (one byte per pixel, a palette index) that can be drawn into a
// CDIB, either as a solid block or with colour 0 treated as see-through. It can be loaded from a
// 256-colour .bmp file or from a ".spr" file (the game's own picture dump: the format the game
// writes when the kit asks it for a photo), and saved to / loaded from an MFC archive. In the
// Owner's Kit, photos and the blank album page are sprites.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sprite (queue 6, ticks 6-7 prep 2026-12-06; members in src/sprite.cpp).
// Ported from applets/breederskit src/sprite.h (read-only, its FINAL version), every address re-keyed by archive/match/rekey_g6_7.py and
// checked against this program's bytes by archive/match/verify_ported_g6.py (archive/logs/verify-ported-g6.log: the ten members
// byte-identical to Breeder's Kit's 0x0040ba10..0x0040c22f modulo relocations / call targets, one delta -0x68b0). Breeder's Kit's
// CPhasedSprite and ParseNumber (0x0040c230) are absent from this program and dropped. Stores one 8-bit bottom-up image with padded
// rows and can own its pixels or share a caller-provided block. Users here: CPhotoPage (0x004025b0 / 0x00403680 / 0x00403aa0 /
// 0x00403c50) and CItem (0x00408a60 / 0x00408b40 / 0x00408c00). IMPLEMENT_SERIAL(CSprite, CObject, 0) is expanded in src/sprite.cpp;
// SerializeBits is a non-virtual helper.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A small 8-bit picture; see the overview above.
class CSprite : public CObject {  // 0x18 bytes; target vtable 0x0040e9e8 and runtime-class symbol 0x004122b0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSprite;           // 0x004122b0 (schema 0)
    static CObject* __stdcall CreateObject();          // 0x00405160
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00405200

    BYTE* m_pBits;    // +0x04 the rows, bottom-up (own allocation, or a part of the caller's block)
    BOOL m_bMyBits;   // +0x08 TRUE: m_pBits is this object's own allocation (constructor: TRUE)
// (In a .spr file / archive, m_stride and m_height come first as two raw 32-bit numbers,
// then m_width as 16 bits, then the pixel rows.)
    int m_stride;     // +0x0c bytes per row (archived together with m_height as 8 raw bytes); not set by the constructor
    int m_height;     // +0x10 rows; not set by the constructor
    int m_width;      // +0x14 pixels per row (archived as a WORD; Load: biWidth); not set by the constructor

    CSprite();                                                          // 0x00405210
    virtual ~CSprite();                                                 // 0x004052a0
    void SerializeBits(CArchive& ar, BYTE* pBits);                      // 0x00405320; pBits supplies a caller's pixel block while loading
    BOOL LoadFile(LPCSTR pszFileName);                                  // 0x00405420 dispatches .bmp / .spr by extension
    BOOL Load(LPCSTR pszFileName);                                      // 0x004054d0 loads an 8-bit .bmp
    BOOL LoadSerialized(LPCSTR pszFileName);                            // 0x004056d0 reads a serialized .spr file
    BYTE* GetPixelAddress(int x, int y);                                // 0x00405820 NULL when x >= m_width or y >= m_height (signed)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip);  // 0x00405850 pPos / pClip in pDst coordinates (pClip may be NULL)
};
#pragma pack(pop)
VALIDATE_SIZE(CSprite, 0x18);
VALIDATE_OFFSET(CSprite, m_pBits, 0x04);
VALIDATE_OFFSET(CSprite, m_bMyBits, 0x08);
VALIDATE_OFFSET(CSprite, m_stride, 0x0c);
VALIDATE_OFFSET(CSprite, m_height, 0x10);
VALIDATE_OFFSET(CSprite, m_width, 0x14);
