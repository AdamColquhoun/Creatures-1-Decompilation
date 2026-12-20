// ---- Overview (plain English) ----
// CSprite is one small 256-colour picture (one frame of an animation) that
// can be drawn into a bigger bitmap, optionally with colour 0 treated as
// transparent. Frames are read from the game's sprite files by CPhasedSprite,
// which keeps several of them as an animation (the syringe on the Injection
// page, the gene animation on the Genetics page).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") sprite (queue 6 Sprite, queue groups 4-6 prep 2026-12-13; members in
// src/sprite.cpp). Ported from applets/healthkit src/sprite.h (read-only; there from Owner's Kit's = Breeder's Kit's CSprite), cut to
// the seven members this program has (Score Kit's set: no Load / LoadFile / LoadSerialized, no operator>> or Health Kit's NEW members),
// every address re-keyed and checked against this program's bytes by archive/match/verify_ported_g4_6.py
// (archive/logs/verify-ported-g4-6.log: the seven members identical modulo relocations / call targets). Stores one 8-bit bottom-up image
// with padded rows and can own its pixels or share a caller-provided block. Its only user here is CPhasedSprite (src/phasedsprite.h:
// SerializeFrames creates the frames, Draw draws them). IMPLEMENT_SERIAL(CSprite, CObject, 0) is expanded in src/sprite.cpp;
// SerializeBits is a non-virtual helper.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// One picture frame: pixel rows (bottom-up) plus their size.
class CSprite : public CObject {  // 0x18 bytes; target vtable 0x00412cd8 and runtime-class symbol 0x00416438
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSprite;           // 0x00416438 (schema 0)
    static CObject* __stdcall CreateObject();          // 0x00408e20
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00408ec0

    BYTE* m_pBits;    // +0x04 the rows, bottom-up (own allocation, or a part of the caller's block)
    BOOL m_bMyBits;   // +0x08 TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_stride;     // +0x0c bytes per row (archived together with m_height as 8 raw bytes); not set by the constructor
    int m_height;     // +0x10 rows; not set by the constructor
    int m_width;      // +0x14 pixels per row (archived as a WORD); not set by the constructor

    CSprite();                                                          // 0x00408ed0
    virtual ~CSprite();                                                 // 0x00408f60 (scalar deleting destructor 0x00408f40)
    void SerializeBits(CArchive& ar, BYTE* pBits);                      // 0x00408fe0; pBits supplies a caller's pixel block while loading
    BYTE* GetPixelAddress(int x, int y);                                // 0x004090e0 NULL when x >= m_width or y >= m_height (signed)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip);  // 0x00409110 pPos / pClip in pDst coordinates (pClip may be NULL)
};
#pragma pack(pop)
VALIDATE_SIZE(CSprite, 0x18);
VALIDATE_OFFSET(CSprite, m_pBits, 0x04);
VALIDATE_OFFSET(CSprite, m_bMyBits, 0x08);
VALIDATE_OFFSET(CSprite, m_stride, 0x0c);
VALIDATE_OFFSET(CSprite, m_height, 0x10);
VALIDATE_OFFSET(CSprite, m_width, 0x14);
