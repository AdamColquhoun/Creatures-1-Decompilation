// ---- Overview (plain English) ----
// CDIB: a 256-colour bitmap held in memory (header + colour table + pixel rows), loaded from a .bmp
// file or created blank. The base of all on-screen pictures in the kit.
// Injector.exe (Creatures 1 applet "Object Injector") device-independent bitmap (reconstruction; members in src/dib.cpp). Nigel
// Thompson's CDIB ("Animation Techniques in Win32": m_pBMI / m_pBits / m_bMyBits) reduced to 8-bit DIBs with a full 256-entry colour
// table: the BITMAPINFO block is always sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD) = 0x428 bytes, the pixel rows are DWORD
// aligned ((width + 3) & ~3) and stored bottom-up. Users: CDIBStatic 0x00408890 (new CDIB, Load), 0x004089a0 (Create), 0x004089f0
// (FreeBits, then its own DIB-section bits with m_bMyBits = FALSE), 0x00408be0 (GetRect); CDIBPal::Create (the colour table); CSprite
// 0x00404a40 (GetPixelAddress). The same source as Score Kit's CDIB (applets/scorekit src/dib.h), all 10 members identical
// modulo addresses; Score Kit's Fill(BYTE) (used only by its CScorePage) is absent from Injector.exe (/OPT:REF).
// IMPLEMENT_SERIAL(CDIB, CObject, 0) is written out in src/dib.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// An 8-bit device-independent bitmap.
class CDIB : public CObject {  // 0x10 bytes, vtable 0x0040bdd0 (5 slots; overrides Serialize), CRuntimeClass 0x0040e688 (schema 0)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIB;             // 0x0040e688 (its _GetBaseClass, 0x00409f60, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();         // 0x00409ef0
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00409f90

    BITMAPINFO* m_pBMI;  // +0x04 header + 256-entry colour table (0x428 bytes, new BYTE[])
    BYTE* m_pBits;       // +0x08 the pixel rows (new BYTE[biSizeImage] when m_bMyBits)
    BOOL m_bMyBits;      // +0x0c TRUE: m_pBits is this object's own allocation (FALSE: CDIBStatic's DIB-section bits)

    CDIB();                                                  // 0x00409fa0
    virtual ~CDIB();                                         // 0x0040a030 (scalar deleting destructor 0x0040a010, vtable +0x04)
    virtual void Serialize(CArchive& ar);                    // vtable +0x08, 0x0040a0d0
    BOOL FreeBits();                                         // 0x0040a180 (invented name) frees the own bits: TRUE when there were any
    BOOL Load(LPCSTR pszFileName);                           // 0x0040a1c0 reads an 8-bit .bmp file through a CFile
    BOOL Create(int width, int height, RGBQUAD* pColors);    // 0x0040a3b0 a blank 8-bit DIB with the given 256 colours
    BYTE* GetPixelAddress(int x, int y);                     // 0x0040a4b0 NULL when x >= width or y >= height (signed)
    void GetRect(RECT* pRect);                               // 0x0040a4f0 {0, 0, width, height}
};
#pragma pack(pop)
VALIDATE_SIZE(CDIB, 0x10);
VALIDATE_OFFSET(CDIB, m_pBMI, 0x04);
VALIDATE_OFFSET(CDIB, m_pBits, 0x08);
VALIDATE_OFFSET(CDIB, m_bMyBits, 0x0c);
