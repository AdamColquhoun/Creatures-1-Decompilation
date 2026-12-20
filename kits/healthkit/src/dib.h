// ---- Overview (plain English) ----
// CDIB is an in-memory 256-colour picture ("device-independent bitmap"): a BITMAPINFO header with a
// 256-entry colour table, plus a block of pixels, one byte per pixel, rows stored bottom-up and padded
// to a multiple of 4 bytes. It can load and save .bmp files, create a blank picture, copy rectangles
// between pictures (optionally treating colour 0 as transparent) and fill areas. Every picture the
// kit draws on (the body, the brain, the gauges, the shop item) lives in one of these.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") device-independent bitmap (queues 6 DIB A / 7 DIB B, queue groups 6-7 prep
// 2026-12-12; members in src/dib.cpp). Ported from applets/ownerskit src/dib.h (read-only, its FINAL version) plus Breeder's Kit's
// ScrollBits / FillRect (applets/breederskit src/dib.h) and Score Kit's Fill (applets/scorekit src/dib.h), every address re-keyed and
// checked against this program's bytes by archive/match/verify_ported_g6_7.py (archive/logs/verify-ported-g6-7.log: the 14 ported CDIB
// members identical modulo relocations / call targets; Save, the setup's "ADAPTED 0.97", is identical too: only its data addresses
// differed). NEW here (read end to end from the bytes; unreferenced unless said; names invented unless said): operator>> 0x0040f080
// (IMPLEMENT_SERIAL's extraction operator), CopyColorTable 0x0040f2c0, SetColorTable 0x0040f2f0, CreateFromInfo 0x0040f600 (Nigel
// Thompson's Create(BITMAPINFO*, BYTE*) overload, renamed: the splicer cannot place overloads), CopyBits 0x0040f760 (Thompson's name;
// transparency = palette index 0 instead of his COLORREF), ConvertToGrey 0x0040fbd0, MakeGreyMap 0x0040fc60 (its only caller is
// ConvertToGrey). Nigel Thompson's CDIB ("Animation Techniques in Win32": m_pBMI / m_pBits / m_bMyBits) reduced to 8-bit DIBs with a
// full 256-entry colour table: the BITMAPINFO block is always sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD) = 0x428 bytes, the
// pixel rows are DWORD aligned ((width + 3) & ~3) and stored bottom-up. The class (0x0040efd0..0x0040fcdf; 21 members + operator>>)
// is used by CDIBStatic (LoadDIB 0x0040a640, CreateDIB 0x0040a750, MakeBitmap 0x0040a7a0, Draw 0x0040a990), CSprite::Draw 0x0040eea0
// and the CFitnessPage drawing helpers (GetPixelAddress), CAddObjectPage::DrawItem 0x00405a60 and CFitnessPage 0x0040cd20 / 0x0040cdd0
// / 0x0040ce50 (FillRect). Save, ScrollBits, Fill, CopyBits, CreateFromInfo, CopyColorTable, SetColorTable and ConvertToGrey have no
// caller here. IMPLEMENT_SERIAL(CDIB, CObject, 0) is written out in src/dib.cpp.
// ORIGINAL QUIRKs (refs/dib/ref.cpp): CreateFromInfo returns FALSE on success too, deletes m_pBits without testing m_bMyBits and does
// not test the new BITMAPINFO block for NULL; Save does not check pRect; CopyBits / FillRect do not check their rectangles (a row past
// the DIB makes GetPixelAddress return NULL).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// A 256-colour picture in memory (header + colour table + pixels).
class CDIB : public CObject {  // 0x10 bytes, vtable 0x00413348 (5 slots; overrides Serialize), runtime-class record 0x00416758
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
    BOOL CopyColorTable(CDIB* pDIB);    // 0x0040f2c0 NEW: copies pDIB's 256 RGBQUADs over this one's, returns TRUE
    BOOL SetColorTable(RGBQUAD* pColors);  // 0x0040f2f0 NEW: copies 256 RGBQUADs from pColors, returns TRUE
    BOOL Load(LPCSTR pszFileName);
    BOOL Create(int width, int height, RGBQUAD* pColors);
    BOOL CreateFromInfo(BITMAPINFO* pBMI, BYTE* pBits);  // 0x0040f600 NEW: a copy of pBMI's 0x428 bytes over borrowed bits
    BYTE* GetPixelAddress(int x, int y);
    void GetRect(RECT* pRect);
    void ScrollBits(int offset);               // 0x0040f6f0 (Breeder's Kit's): horizontal shift by |offset| within each row
    void CopyBits(CDIB* pDest, int xd, int yd, int w, int h, int xs, int ys, BOOL bTransparent);  // 0x0040f760 NEW
    void Fill(BYTE index);                     // 0x0040f860 (Score Kit's): memset of all the rows
    void FillRect(BYTE index, RECT* pRect);    // 0x0040f8a0 (Breeder's Kit's): fills the half-open rectangle
    BOOL Save(LPCSTR pszFileName, RECT* pRect);  // 0x0040f920 (Owner's Kit's): writes an 8-bit .bmp (the whole DIB, or pRect's rows)
    BYTE* ConvertToGrey(BOOL bKeepCopy);       // 0x0040fbd0 NEW: maps every pixel through MakeGreyMap; returns the old bits' copy
    void MakeGreyMap(DWORD* pMap);             // 0x0040fc60 NEW: the 256-entry colour -> system grey index table
};
#pragma pack(pop)
VALIDATE_SIZE(CDIB, 0x10);
VALIDATE_OFFSET(CDIB, m_pBMI, 0x04);
VALIDATE_OFFSET(CDIB, m_pBits, 0x08);
VALIDATE_OFFSET(CDIB, m_bMyBits, 0x0c);

CArchive& AFXAPI operator>>(CArchive& ar, CDIB*& pOb);  // 0x0040f080 (IMPLEMENT_SERIAL; NEW, unreferenced)
