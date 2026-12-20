// ---- Overview (plain English) ----
// Declares CDIB, an in-memory 256-colour bitmap (a Windows "device-independent bitmap"): a header with
// its colour table, plus the pixel rows. Pictures are loaded from .bmp files or created blank, and the
// sprites draw straight into the pixel rows.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) device-independent bitmap (reconstruction; members in src/dib.cpp). Nigel
// Thompson's CDIB ("Animation Techniques in Win32": m_pBMI / m_pBits / m_bMyBits) reduced to 8-bit DIBs with a full 256-entry colour
// table: the BITMAPINFO block is always sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD) = 0x428 bytes, the pixel rows are DWORD
// aligned ((width + 3) & ~3) and stored bottom-up. Users: CDIBStatic 0x00403f20 (new CDIB, Load), 0x00404030 (Create), 0x00404080
// (FreeBits, then its own DIB-section bits with m_bMyBits = FALSE), 0x00404270 (GetRect); CDIBPal::Create (the colour table); CSprite
// 0x00402d50 (GetPixelAddress); CScorePage 0x004081c0 / 0x004084e0 (Fill(0xd6)).
// IMPLEMENT_SERIAL(CDIB, CObject, 0) is written out in src/dib.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// An 8-bit (256-colour) bitmap held in memory.
class CDIB : public CObject {  // 0x10 bytes, vtable 0x0040aa48 (5 slots; overrides Serialize), CRuntimeClass 0x0040c488 (schema 0)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIB;             // 0x0040c488 (its _GetBaseClass, 0x00406cd0, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();         // 0x00406c60
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00406d00

    BITMAPINFO* m_pBMI;  // +0x04 header + 256-entry colour table (0x428 bytes, new BYTE[])
    BYTE* m_pBits;       // +0x08 the pixel rows (new BYTE[biSizeImage] when m_bMyBits)
    BOOL m_bMyBits;      // +0x0c TRUE: m_pBits is this object's own allocation (FALSE: CDIBStatic's DIB-section bits)

    CDIB();                                                  // 0x00406d10
    virtual ~CDIB();                                         // 0x00406da0 (scalar deleting destructor 0x00406d80, vtable +0x04)
    virtual void Serialize(CArchive& ar);                    // vtable +0x08, 0x00406e40
    BOOL FreeBits();                                         // 0x00406ef0 (invented name) frees the own bits: TRUE when there were any
    BOOL Load(LPCSTR pszFileName);                           // 0x00406f30 reads an 8-bit .bmp file through a CFile
    BOOL Create(int width, int height, RGBQUAD* pColors);    // 0x00407120 a blank 8-bit DIB with the given 256 colours
    BYTE* GetPixelAddress(int x, int y);                     // 0x00407220 NULL when x >= width or y >= height (signed)
    void GetRect(RECT* pRect);                               // 0x00407260 {0, 0, width, height}
    void Fill(BYTE index);                                   // 0x00407290 (invented name) memset of all the rows
};
#pragma pack(pop)
VALIDATE_SIZE(CDIB, 0x10);
VALIDATE_OFFSET(CDIB, m_pBMI, 0x04);
VALIDATE_OFFSET(CDIB, m_pBits, 0x08);
VALIDATE_OFFSET(CDIB, m_bMyBits, 0x0c);
