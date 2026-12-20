// ---- Overview (plain English) ----
// A small 8-bit picture that can be pasted into a bigger bitmap (CDIB), optionally treating colour 0 as
// transparent. Used for the photos (inside CItem / CPhotoItem) and the album tab's two backgrounds.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") sprite: one 8-bit image with its own row stride, drawn into a CDIB (reconstruction;
// members in src/sprite.cpp). The pixel rows are stored bottom-up like a DIB's; index 0 is the transparent colour of the transparent
// Draw. The pixels are either the sprite's own allocation (m_bMyBits) or part of a caller's block (SerializeBits' pBits)
// (Score Kit's / Injector's CPhasedSprite, absent from Funeral Kit). The same source as Injector's CSprite (applets/injector
// src/sprite.h, re-keyed by archive/match/rekey_g1_4.py; all 8 members identical modulo addresses, archive/logs/pair-sprite.log),
// itself Score Kit's 7 plus Load (an 8-bit .bmp file read through a CFile, CDIB::Load's pattern). Users in Funeral Kit: CItem
// (0x0040a910 SerializeBits, 0x0040a9f0 Draw), CPhotoPage (constructor 0x00401920 builds its +0x184 / +0x19c members, 0x00402e00 /
// 0x00403110 Draw, 0x00403250 Load("Unknown.bmp") / Load("Grave.bmp")).
// IMPLEMENT_SERIAL(CSprite, CObject, 0) is written out in src/sprite.cpp. SerializeBits is NOT the virtual CObject::Serialize (vtable
// slot +0x08 stays CObject's 0x00401660): it is a separate non-virtual member with a second argument (invented name).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A pasteable 8-bit picture (see the overview above).
class CSprite : public CObject {  // 0x18 bytes, vtable 0x0040ebc0 (5 slots: GetRuntimeClass, scalar deleting destructor 0x00406500,
                                  // CObject's Serialize / AssertValid / Dump 0x00401660 / 0x00401680 / 0x00401690), CRuntimeClass 0x004113d0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSprite;           // 0x004113d0 (schema 0; its _GetBaseClass, 0x00406450, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x004063e0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00406480

    // m_pBits: the pixels, bottom row first.
    BYTE* m_pBits;    // +0x04 the rows, bottom-up (own allocation, or a part of the caller's block)
    // m_bMyBits: this object owns m_pBits.
    BOOL m_bMyBits;   // +0x08 TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    // m_stride: bytes per row (width rounded up to a multiple of 4).
    int m_stride;     // +0x0c bytes per row (archived together with m_height as 8 raw bytes); not set by the constructor
    // m_height: number of rows.
    int m_height;     // +0x10 rows; not set by the constructor
    // m_width: pixels per row.
    int m_width;      // +0x14 pixels per row (archived as a WORD; Load: biWidth); not set by the constructor

    CSprite();                                                          // 0x00406490
    virtual ~CSprite();                                                 // 0x00406520 (scalar deleting destructor 0x00406500, vtable +0x04)
    void SerializeBits(CArchive& ar, BYTE* pBits);                      // 0x004065a0 (invented name) pBits: the caller's pixel block (load)
    BOOL Load(LPCSTR pszFileName);                                      // 0x004066a0 (Injector's; no Score Kit counterpart): an 8-bit .bmp file
    BYTE* GetPixelAddress(int x, int y);                                // 0x004068a0 NULL when x >= m_width or y >= m_height (signed)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip);  // 0x004068d0 pPos / pClip in pDst coordinates (pClip may be NULL)
};
#pragma pack(pop)
VALIDATE_SIZE(CSprite, 0x18);
VALIDATE_OFFSET(CSprite, m_pBits, 0x04);
VALIDATE_OFFSET(CSprite, m_bMyBits, 0x08);
VALIDATE_OFFSET(CSprite, m_stride, 0x0c);
VALIDATE_OFFSET(CSprite, m_height, 0x10);
VALIDATE_OFFSET(CSprite, m_width, 0x14);
