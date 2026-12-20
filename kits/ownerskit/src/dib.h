// ---- Overview (plain English) ----
// CDIB is a simple in-memory 256-colour bitmap: a header with a 256-entry colour table plus the
// pixel bytes, one byte per pixel, rows padded to a multiple of 4 bytes and stored bottom row
// first (the Windows .bmp layout). It can load an 8-bit .bmp file, create a blank bitmap, find
// the address of a pixel, save itself (or a rectangle of itself) as a .bmp file, and be written to
// / read from an MFC archive. Sprites draw into CDIBs, and CDIBStatic shows them on screen.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") device-independent bitmap (queue 5, tick 5 prep 2026-12-06; members in src/dib.cpp).
// Ported from applets/breederskit src/dib.h (read-only, its FINAL version), every address re-keyed by archive/match/rekey_dib_g5.py and
// checked against this program's bytes by archive/match/verify_ported_g5.py (archive/logs/verify-ported-g5.log: the ten ported members
// byte-identical to Breeder's Kit's 0x00404030..0x0040465f modulo relocations / call targets, one delta +0x6fb0). Breeder's Kit's
// ScrollBits (0x00404660) / FillRect (0x004046d0) are absent from this program and dropped. NEW here: Save 0x0040b610 (from the bytes;
// its only caller is CPhotoItem 0x00404e90, called by CPhotoPage's "Save as" handler 0x00403c70; ORIGINAL QUIRK notes in
// refs/dib/ref.cpp). Nigel Thompson's CDIB ("Animation Techniques in Win32": m_pBMI / m_pBits / m_bMyBits) reduced to 8-bit DIBs with
// a full 256-entry colour table: the BITMAPINFO block is always sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD) = 0x428 bytes, the
// pixel rows are DWORD aligned ((width + 3) & ~3) and stored bottom-up. The class (0x0040afe0..0x0040b8bf; 11 members) is used by
// CDIBStatic (LoadDIB 0x0040ab20, CreateDIB 0x0040ac30, MakeBitmap 0x0040ac80, Draw 0x0040ae70), CSprite::Draw 0x00405850
// (GetPixelAddress) and CPhotoItem 0x00404e90 (Save). IMPLEMENT_SERIAL(CDIB, CObject, 0) is written out in src/dib.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// An 8-bit bitmap in memory; see the overview above.
class CDIB : public CObject {  // 0x10 bytes, vtable 0x0040f368 (5 slots; overrides Serialize), runtime-class symbol 0x00412698
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIB;
    static CObject* __stdcall CreateObject();
    virtual CRuntimeClass* GetRuntimeClass() const;

    BITMAPINFO* m_pBMI;  // +0x04 header + 256-entry colour table (0x428 bytes, new BYTE[])
    BYTE* m_pBits;       // +0x08 the pixel rows (new BYTE[biSizeImage] when m_bMyBits)
    BOOL m_bMyBits;      // +0x0c TRUE: m_pBits is this object's own allocation (FALSE: CDIBStatic's DIB-section bits)

    CDIB();
    virtual ~CDIB();
    virtual void Serialize(CArchive& ar);
    BOOL FreeBits();
    BOOL Load(LPCSTR pszFileName);
    BOOL Create(int width, int height, RGBQUAD* pColors);
    BYTE* GetPixelAddress(int x, int y);
    void GetRect(RECT* pRect);
    BOOL Save(LPCSTR pszFileName, RECT* pRect);  // 0x0040b610 NEW: writes an 8-bit .bmp (the whole DIB, or pRect's rows)
};
#pragma pack(pop)
VALIDATE_SIZE(CDIB, 0x10);
VALIDATE_OFFSET(CDIB, m_pBMI, 0x04);
VALIDATE_OFFSET(CDIB, m_pBits, 0x08);
VALIDATE_OFFSET(CDIB, m_bMyBits, 0x0c);
