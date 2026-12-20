// ---- Overview (plain English) ----
// CDIB holds one 256-colour picture in memory in the Windows "device-independent bitmap" layout: a
// header, a 256-entry colour table and the raw pixel bytes (one byte per pixel = palette index, rows
// padded to 4 bytes and stored bottom row first). It can load a .bmp file, create a blank picture,
// find the address of a pixel, fill a rectangle and shift the image sideways. CDIBStatic displays it;
// CSprite draws animation frames into it.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") device-independent bitmap (reconstruction; members in src/dib.cpp). Nigel
// Thompson's CDIB ("Animation Techniques in Win32": m_pBMI / m_pBits / m_bMyBits) reduced to 8-bit DIBs with a full 256-entry colour
// table: the BITMAPINFO block is always sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD) = 0x428 bytes, the pixel rows are DWORD
// aligned ((width + 3) & ~3) and stored bottom-up. Ten members match Funeral Kit; two additional helpers at 0x404660 and 0x4046d0
// were reconstructed from this executable and behavior-checked. The class (0x404030; 12 members) is used by CDIBStatic / CSprite.
// ScrollBits(int) and FillRect(BYTE, RECT*) were inferred from their callers and target behavior. Score Kit's unrelated Fill is absent.
// IMPLEMENT_SERIAL(CDIB, CObject, 0) is written out in src/dib.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// An in-memory 8-bit bitmap: header + colour table (m_pBMI) and pixels (m_pBits).
class CDIB : public CObject {  // 0x10 bytes, vtable 0x0040f588 (5 slots; overrides Serialize), runtime-class symbol 0x00412258
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIB;
    static CObject* __stdcall CreateObject();
    virtual CRuntimeClass* GetRuntimeClass() const;

    BITMAPINFO* m_pBMI;  // +0x04 header + 256-entry colour table (0x428 bytes, new BYTE[])
    BYTE* m_pBits;       // +0x08 the pixel rows (new BYTE[biSizeImage] when m_bMyBits)
    BOOL m_bMyBits;      // +0x0c TRUE: m_pBits is this object's own allocation (FALSE: CDIBStatic's DIB-section bits)

    // Members: construction, file loading, blank creation and pixel helpers (see dib.cpp).
    CDIB();
    virtual ~CDIB();
    virtual void Serialize(CArchive& ar);
    BOOL FreeBits();
    BOOL Load(LPCSTR pszFileName);
    BOOL Create(int width, int height, RGBQUAD* pColors);
    BYTE* GetPixelAddress(int x, int y);
    void GetRect(RECT* pRect);
    void ScrollBits(int offset);                             // 0x00404660; horizontal shift by |offset| within each padded row
    void FillRect(BYTE index, RECT* pRect);                   // 0x004046d0; fills the half-open rectangle with an indexed color
};
#pragma pack(pop)
VALIDATE_SIZE(CDIB, 0x10);
VALIDATE_OFFSET(CDIB, m_pBMI, 0x04);
VALIDATE_OFFSET(CDIB, m_pBits, 0x08);
VALIDATE_OFFSET(CDIB, m_bMyBits, 0x0c);
