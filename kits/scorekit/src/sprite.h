// ---- Overview (plain English) ----
// Declares CSprite, one small 256-colour image (for example a single digit) that can be copied into a
// CDIB, either fully or with colour 0 treated as transparent.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) sprite: one 8-bit image with its own row stride, drawn into a CDIB (reconstruction;
// members in src/sprite.cpp). The pixel rows are stored bottom-up like a DIB's; index 0 is the transparent colour of the transparent
// Draw. The pixels are either the sprite's own allocation (m_bMyBits) or part of a block shared by the frames of a CPhasedSprite
// (src/phasedsprite.h; it creates the frames with new CSprite and loads them with SerializeBits(ar, p)). No other user: CScorePage
// holds CPhasedSprites only.
// IMPLEMENT_SERIAL(CSprite, CObject, 0) is written out in src/sprite.cpp. SerializeBits is NOT the virtual CObject::Serialize (vtable
// slot +0x08 stays CObject's 0x00401310): it is a separate non-virtual member with a second argument (invented name).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// One sprite image.
class CSprite : public CObject {  // 0x18 bytes, vtable 0x0040a348 (5 slots: GetRuntimeClass, scalar deleting destructor 0x00402b80,
                                  // CObject's Serialize / AssertValid / Dump 0x00401310 / 0x00401330 / 0x00401340), CRuntimeClass 0x0040c208
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSprite;           // 0x0040c208 (schema 0; its _GetBaseClass, 0x00402ad0, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x00402a60
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00402b00

    BYTE* m_pBits;    // +0x04 the rows, bottom-up (own allocation, or a part of the caller's block)
    BOOL m_bMyBits;   // +0x08 TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_stride;     // +0x0c bytes per row (archived together with m_height as 8 raw bytes); not set by the constructor
    int m_height;     // +0x10 rows; not set by the constructor
    int m_width;      // +0x14 pixels per row (archived as a WORD); not set by the constructor

    CSprite();                                                          // 0x00402b10
    virtual ~CSprite();                                                 // 0x00402ba0 (scalar deleting destructor 0x00402b80, vtable +0x04)
    void SerializeBits(CArchive& ar, BYTE* pBits);                      // 0x00402c20 (invented name) pBits: the caller's pixel block (load)
    BYTE* GetPixelAddress(int x, int y);                                // 0x00402d20 NULL when x >= m_width or y >= m_height (signed)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip);  // 0x00402d50 pPos / pClip in pDst coordinates (pClip may be NULL)
};
#pragma pack(pop)
VALIDATE_SIZE(CSprite, 0x18);
VALIDATE_OFFSET(CSprite, m_pBits, 0x04);
VALIDATE_OFFSET(CSprite, m_bMyBits, 0x08);
VALIDATE_OFFSET(CSprite, m_stride, 0x0c);
VALIDATE_OFFSET(CSprite, m_height, 0x10);
VALIDATE_OFFSET(CSprite, m_width, 0x14);
