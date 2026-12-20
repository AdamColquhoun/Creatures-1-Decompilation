// ---- Overview (plain English) ----
// A 256-colour bitmap held in memory: a Windows BITMAPINFO header with a full 256-entry colour table, plus the
// pixel bytes (one byte per pixel, rows padded to a multiple of 4 bytes, bottom row first, as in .bmp files).
// The picture controls (CDIBStatic) load one from a .bmp file and then draw sprites and photos straight into
// its pixels.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") device-independent bitmap (reconstruction; members in src/dib.cpp). Nigel
// Thompson's CDIB ("Animation Techniques in Win32": m_pBMI / m_pBits / m_bMyBits) reduced to 8-bit DIBs with a full 256-entry colour
// table: the BITMAPINFO block is always sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD) = 0x428 bytes, the pixel rows are DWORD
// aligned ((width + 3) & ~3) and stored bottom-up. Ported (ticks 1-4, as the CSprite group's dependency: CSprite::Draw calls
// GetPixelAddress; the CDIB members themselves are queue 6) from applets/injector src/dib.h, re-keyed by archive/match/rekey_g1_4.py
// (Injector's CDIB 0x00409ef0..0x0040a51f = Funeral Kit's 0x00401000..0x0040162f, 21 / 21 functions identical modulo addresses,
// archive/logs/pair-dib-header.log; Funeral Kit's CDIB file comes FIRST). Users: CDIBStatic 0x00405340 (new CDIB, Load), 0x00405450 (Create), 0x004054a0
// (FreeBits, then its own DIB-section bits with m_bMyBits = FALSE), 0x00405690 (GetRect); CDIBPal::Create (the colour table); CSprite
// 0x004068d0 (GetPixelAddress). The same source as Injector's / Score Kit's CDIB, all 10 members identical
// modulo addresses; Score Kit's Fill(BYTE) (used only by its CScorePage) is absent from Injector.exe and FuneralKit.exe (/OPT:REF).
// IMPLEMENT_SERIAL(CDIB, CObject, 0) is written out in src/dib.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// An 8-bit bitmap in memory (see the overview above).
class CDIB : public CObject {  // 0x10 bytes, vtable 0x0040e000 (5 slots; overrides Serialize), CRuntimeClass 0x00411068 (schema 0)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIB;             // 0x00411068 (its _GetBaseClass, 0x00401070, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();         // 0x00401000
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004010a0

    // m_pBMI: header + colour table.
    BITMAPINFO* m_pBMI;  // +0x04 header + 256-entry colour table (0x428 bytes, new BYTE[])
    // m_pBits: the pixels.
    BYTE* m_pBits;       // +0x08 the pixel rows (new BYTE[biSizeImage] when m_bMyBits)
    // m_bMyBits: this object allocated m_pBits and must free it.
    BOOL m_bMyBits;      // +0x0c TRUE: m_pBits is this object's own allocation (FALSE: CDIBStatic's DIB-section bits)

    CDIB();                                                  // 0x004010b0
    virtual ~CDIB();                                         // 0x00401140 (scalar deleting destructor 0x00401120, vtable +0x04)
    virtual void Serialize(CArchive& ar);                    // vtable +0x08, 0x004011e0
    BOOL FreeBits();                                         // 0x00401290 (invented name) frees the own bits: TRUE when there were any
    BOOL Load(LPCSTR pszFileName);                           // 0x004012d0 reads an 8-bit .bmp file through a CFile
    BOOL Create(int width, int height, RGBQUAD* pColors);    // 0x004014c0 a blank 8-bit DIB with the given 256 colours
    BYTE* GetPixelAddress(int x, int y);                     // 0x004015c0 NULL when x >= width or y >= height (signed)
    void GetRect(RECT* pRect);                               // 0x00401600 {0, 0, width, height}
};
#pragma pack(pop)
VALIDATE_SIZE(CDIB, 0x10);
VALIDATE_OFFSET(CDIB, m_pBMI, 0x04);
VALIDATE_OFFSET(CDIB, m_pBits, 0x08);
VALIDATE_OFFSET(CDIB, m_bMyBits, 0x0c);
