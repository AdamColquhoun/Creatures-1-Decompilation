// ---- Overview (plain English) ----
// CDIB holds one 256-colour picture in memory in the Windows "device
// independent bitmap" format: a header plus a 256-entry colour table, and the
// pixels, one byte (a colour number) per pixel. Rows are padded to a multiple
// of 4 bytes and stored bottom row first, as Windows expects. The kit uses it
// for its pictures (cover, brain scanner, gene and injection pictures) via
// CDIBStatic, and the sprite classes derive from it.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") device-independent bitmap (queue 5 DIB, queue groups 4-6 prep 2026-12-13; members
// in src/dib.cpp). Ported from applets/healthkit src/dib.h (read-only; there from Owner's Kit's), cut to the ten members this program has
// (Owner's Kit's minus Save: the same set as Funeral Kit's / Injector's CDIB), every address re-keyed and checked against this
// program's bytes by archive/match/verify_ported_g4_6.py (archive/logs/verify-ported-g4-6.log: the ten members identical modulo
// relocations / call targets). Nigel Thompson's CDIB ("Animation Techniques in Win32": m_pBMI / m_pBits / m_bMyBits) reduced to 8-bit
// DIBs with a full 256-entry colour table: the BITMAPINFO block is always sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD) = 0x428
// bytes, the pixel rows are DWORD aligned ((width + 3) & ~3) and stored bottom-up. The class (0x00407b50..0x0040817f) is used by
// CDIBStatic (LoadDIB 0x0040c8b0, CreateDIB 0x0040c9c0, MakeBitmap 0x0040ca10, Draw 0x0040cc00), CSprite::Draw 0x00409110 and
// CScannerPage 0x00401700 (GetPixelAddress). IMPLEMENT_SERIAL(CDIB, CObject, 0) is written out in src/dib.cpp (no operator>> here).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// One 8-bit (256-colour) bitmap: header + colour table + pixel bytes.
class CDIB : public CObject {  // 0x10 bytes, vtable 0x004129b0 (5 slots; overrides Serialize), runtime-class record 0x00416340
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIB;
    static CObject* __stdcall CreateObject();         // 0x00407b50
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00407bf0

    BITMAPINFO* m_pBMI;  // +0x04 header + 256-entry colour table (0x428 bytes, new BYTE[])
    BYTE* m_pBits;       // +0x08 the pixel rows (new BYTE[biSizeImage] when m_bMyBits)
    BOOL m_bMyBits;      // +0x0c TRUE: m_pBits is this object's own allocation (FALSE: CDIBStatic's DIB-section bits)

    CDIB();                                           // 0x00407c00
    virtual ~CDIB();                                  // 0x00407c90 (scalar deleting destructor 0x00407c70, vtable +0x04)
    virtual void Serialize(CArchive& ar);             // vtable +0x08, 0x00407d30
    BOOL FreeBits();                                  // 0x00407de0
    BOOL Load(LPCSTR pszFileName);                    // 0x00407e20
    BOOL Create(int width, int height, RGBQUAD* pColors);  // 0x00408010
    BYTE* GetPixelAddress(int x, int y);              // 0x00408110
    void GetRect(RECT* pRect);                        // 0x00408150
};
#pragma pack(pop)
VALIDATE_SIZE(CDIB, 0x10);
VALIDATE_OFFSET(CDIB, m_pBMI, 0x04);
VALIDATE_OFFSET(CDIB, m_pBits, 0x08);
VALIDATE_OFFSET(CDIB, m_bMyBits, 0x0c);
