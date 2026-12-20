// ---- Overview (plain English) ----
// CSprite is one small picture (a "sprite": the heart, an eye frame, a lobe glow, a gauge needle, a shop
// item) kept as raw 8-bit pixels without a colour table; the colours come from the picture it is drawn
// on. It can be loaded from a .bmp or from the kits' own .spr archive format, flipped, and drawn into a
// CDIB, with colour 0 treated as transparent when asked.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") sprite (queue 8 Sprite A, queue groups 8-9 prep 2026-12-12; members in
// src/sprite.cpp). Ported from applets/ownerskit src/sprite.h (read-only, its FINAL version; Owner's Kit's = Breeder's Kit's CSprite),
// every address re-keyed and checked against this program's bytes by archive/match/verify_ported_g8_9.py
// (archive/logs/verify-ported-g8-9.log: nine members identical modulo relocations / call targets; LoadFile identical but its extension
// search, MSVCRT40 strchr where the siblings call strrchr). NEW here (read end to end from the bytes; names invented unless said):
// operator>> 0x0040e510 (IMPLEMENT_SERIAL's extraction operator), the second constructor CSprite(int, int, BYTE*) 0x0040e5c0,
// CreateFromBits 0x0040e7c0, Create 0x0040e850, FlipVertical 0x0040ece0, Mirror 0x0040edc0; operator>>, the second constructor,
// CreateFromBits and Mirror are unreferenced, Create / FlipVertical are only called by CAddObjectPage 0x00405610 (itself unreferenced).
// Stores one 8-bit bottom-up image with padded rows and can own its pixels or share a caller-provided block. Users here: CPhasedSprite
// (src/phasedsprite.h), CItem::LoadFile 0x00408830. IMPLEMENT_SERIAL(CSprite, CObject, 0) is expanded in src/sprite.cpp;
// SerializeBits is a non-virtual helper.
// ORIGINAL QUIRKs / BUG (refs/sprite/ref.cpp): LoadFile takes the FIRST '.' of the name; FlipVertical / Mirror size their buffer with a
// 16-bit multiply ((WORD)(m_stride * m_height)); Mirror's rows start one byte past the row (ORIGINAL BUG).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// One small picture: width, padded row length (stride), height and the pixels (owned or borrowed).
class CSprite : public CObject {  // 0x18 bytes; target vtable 0x00413330 and runtime-class symbol 0x004166e0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSprite;           // 0x004166e0 (schema 0)
    static CObject* __stdcall CreateObject();          // 0x0040e460
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040e500

    BYTE* m_pBits;    // +0x04 the rows, bottom-up (own allocation, or a part of the caller's block)
    BOOL m_bMyBits;   // +0x08 TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_stride;     // +0x0c bytes per row (archived together with m_height as 8 raw bytes); not set by the constructor
    int m_height;     // +0x10 rows; not set by the constructor
    int m_width;      // +0x14 pixels per row (archived as a WORD; Load: biWidth); not set by the constructor

    CSprite();                                                          // 0x0040e530
    CSprite(int width, int height, BYTE* pBits);                        // 0x0040e5c0 NEW: wraps the caller's rows (not owned)
    virtual ~CSprite();                                                 // 0x0040e640
    void SerializeBits(CArchive& ar, BYTE* pBits);                      // 0x0040e6c0; pBits supplies a caller's pixel block while loading
    BOOL CreateFromBits(int width, int height, const BYTE* pBits);      // 0x0040e7c0 NEW: an own copy of the caller's rows
    void Create(int width, int height);                                 // 0x0040e850 NEW: own, uninitialised rows
    BOOL LoadFile(LPCSTR pszFileName);                                  // 0x0040e8b0 dispatches .bmp / .spr by extension (the FIRST '.')
    BOOL Load(LPCSTR pszFileName);                                      // 0x0040e960 loads an 8-bit .bmp
    BOOL LoadSerialized(LPCSTR pszFileName);                            // 0x0040eb60 reads a serialized .spr file
    BYTE* GetPixelAddress(int x, int y);                                // 0x0040ecb0 NULL when x >= m_width or y >= m_height (signed)
    BOOL FlipVertical();                                                // 0x0040ece0 NEW: reverses the row order
    BOOL Mirror();                                                      // 0x0040edc0 NEW: reverses each row (off by one)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip);  // 0x0040eea0 pPos / pClip in pDst coordinates (pClip may be NULL)
};
#pragma pack(pop)
VALIDATE_SIZE(CSprite, 0x18);
VALIDATE_OFFSET(CSprite, m_pBits, 0x04);
VALIDATE_OFFSET(CSprite, m_bMyBits, 0x08);
VALIDATE_OFFSET(CSprite, m_stride, 0x0c);
VALIDATE_OFFSET(CSprite, m_height, 0x10);
VALIDATE_OFFSET(CSprite, m_width, 0x14);

CArchive& AFXAPI operator>>(CArchive& ar, CSprite*& pOb);  // 0x0040e510 (IMPLEMENT_SERIAL; NEW, unreferenced)
