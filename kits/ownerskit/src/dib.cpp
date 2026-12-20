// ---- Overview (plain English) ----
// The 8-bit bitmap class's functions (see dib.h). The "0x428" seen throughout is the size of the
// bitmap header (40 bytes) plus a 256-colour table (256 x 4 bytes); "0x436" adds the 14-byte
// file header in front of it, i.e. where the pixels start in a .bmp file.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") device-independent bitmap (reconstruction; queue 5 scaffold, tick 5 prep 2026-12-06):
// ten members ported from Breeder's Kit (= Funeral Kit's), Breeder's Kit's ScrollBits / FillRect dropped (absent here), Save 0x0040b610
// NEW (reconstructed from this executable). Class declaration: src/dib.h; ORIGINAL QUIRK notes: refs/dib/ref.cpp (Save).
// Ported from applets/breederskit src/dib.cpp / refs/dib/ref.cpp (read-only, its FINAL version), every address re-keyed by
// archive/match/rekey_dib_g5.py (checked: archive/logs/verify-ported-g5.log; the ported members byte-identical to Breeder's
// Kit's modulo relocations / call targets). Breeder's Kit's stale Funeral Kit addresses in this prose were rewritten by hand.
// Expanded from IMPLEMENT_SERIAL(CDIB, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIB*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x0040b050 _GetBaseClass (the static function
// below), 0x0040b060 / 0x0040b070 the AFX_CLASSINIT initializer (static object 0x00412920), 0x0040b100 the scalar deleting
// destructor, the EH funclets 0x0040b042 (CreateObject: CObject::operator delete 0x004022a0), 0x0040b0f1 / 0x0040b1ab (constructor /
// destructor: ~CObject 0x00402320), 0x0040b475 / 0x0040b47d / 0x0040b485 / 0x0040b497 (Load: m_strFileName's ~CString, ~CException
// 0x004022d0, ~CFileException 0x00402440, ~CFile), 0x0040b890 / 0x0040b898 / 0x0040b8a0 / 0x0040b8b2 (Save, the same four; Save's
// normal exits call 0x0040b8a0 / 0x0040b8b2 too: the NOTES queue entry's "inline helper (2 instructions)" labels of 0x0040b890 /
// 0x0040b8a0 are these funclets; EH handler stub 0x0040b8a8, FuncInfo 0x00410ec0), and the inline CFileException constructor of
// Load's / Save's local (CException() MFC40 ordinal 336, CString() 486, vtable 0x0040e180, m_cause = none, m_lOsError = -1,
// m_strFileName = NULL through operator= 762). The out-of-line CObject / CException / CFileException copies they reach
// (0x00402290..0x004024bf: CObject::Serialize / operator delete / AssertValid / Dump, ~CException 0x004022d0, ~CObject 0x00402320,
// CObject / CException / CFileException scalar deleting destructors 0x00402330 / 0x00402350 / 0x004023c0, ~CFileException
// 0x00402440) sit at the end of COwnerSheet's file (queue 15), not in this one.
#include <windows.h>
#include <string.h>
#include "dib.h"

// RE_CLASS(CDIB)
// RE_HOOK(CreateObject, 0x0040afe0)
// RE_HOOK(GetRuntimeClass, 0x0040b080)
// RE_HOOK(CDIB, 0x0040b090)
// RE_HOOK(~CDIB, 0x0040b120)
// RE_HOOK(Serialize, 0x0040b1c0)
// RE_HOOK(FreeBits, 0x0040b270)
// RE_HOOK(Load, 0x0040b2b0)
// RE_HOOK(Create, 0x0040b4a0)
// RE_HOOK(GetPixelAddress, 0x0040b5a0)
// RE_HOOK(GetRect, 0x0040b5e0)
// RE_HOOK(Save, 0x0040b610)

// MFC helper: tells the runtime-class system that CDIB derives from CObject.
static CRuntimeClass* __stdcall CDIB_GetBaseClass()  // 0x0040b050
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDIB::classCDIB = {"CDIB", sizeof(CDIB), 0, &CDIB::CreateObject, &CDIB_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIB(RUNTIME_CLASS(CDIB));  // 0x00412920

// MFC factory function used when a bitmap is read back from an archive.
// 0x0040afe0
CObject* __stdcall CDIB::CreateObject()
{
    return new CDIB;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x0040b080
CRuntimeClass* CDIB::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIB::classCDIB;
}

// New, empty bitmap that will own its pixel memory.
// 0x0040b090
CDIB::CDIB()
{
    m_pBMI = NULL;
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Frees the header and (if this object owns them) the pixels.
// 0x0040b120
CDIB::~CDIB()
{
    if (m_bMyBits != 0 && m_pBits != NULL) {
        operator delete(m_pBits);
        m_pBits = NULL;
    }
    if (m_pBMI != NULL) {
        operator delete(m_pBMI);
        m_pBMI = NULL;
    }
}

// Saves or loads the bitmap in an archive: the 0x428-byte header + colour table, then the pixels
// (as many bytes as the header's biSizeImage says).
// 0x0040b1c0
void CDIB::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.Write(m_pBMI, 0x428);
        ar.Write(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        return;
    }

    if (m_pBMI != NULL) {
        operator delete(m_pBMI);
    }
    m_pBMI = (BITMAPINFO*)operator new(0x428);
    if (m_pBMI != NULL) {
        ar.Read(m_pBMI, 0x428);
        if (m_pBits != NULL && m_bMyBits != FALSE) {
            operator delete(m_pBits);
        }
        m_pBits = (BYTE*)operator new(m_pBMI->bmiHeader.biSizeImage);
        if (m_pBits != NULL) {
            m_bMyBits = TRUE;
            ar.Read(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        }
    }
}

// Throws away the pixel memory if this object owns it. Returns FALSE if there was nothing to free.
// 0x0040b270
BOOL CDIB::FreeBits()
{
    if (m_bMyBits == FALSE || m_pBits == NULL) {
        return FALSE;
    }
    delete m_pBits;
    m_pBits = NULL;
    m_bMyBits = FALSE;
    return TRUE;
}

// Loads an 8-bit .bmp file. Shows a message box and returns FALSE on any problem (cannot open,
// short read, not 256 colours).
// 0x0040b2b0
BOOL CDIB::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    BITMAPFILEHEADER bfh;
    LPCSTR pszText;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (e.ReportError(MB_OK, 0))
            return FALSE;
        pszText = "Failed to open file.";
    } else {
        if (file.Read(&bfh, sizeof(BITMAPFILEHEADER)) == sizeof(BITMAPFILEHEADER)) {
            if (m_pBMI != NULL) {
                delete[] (BYTE*)m_pBMI;
                m_pBMI = NULL;
            }
            m_pBMI = (BITMAPINFO*)new BYTE[0x428];
            if (m_pBMI == NULL)
                return FALSE;

            // Assumes the file has a 40-byte header followed by a full 256-entry colour table; a .bmp
            // with a shorter colour table would be read wrongly (its pixels taken as colours).
            if (file.Read(m_pBMI, 0x428) == 0x428) {
                if (m_pBMI->bmiHeader.biBitCount == 8) {
                    // The pixel byte count is taken as "file size minus pixel offset" from the file header.
                    UINT size = bfh.bfSize - bfh.bfOffBits;
                    if (m_pBits != NULL) {
                        delete[] m_pBits;
                        m_pBits = NULL;
                    }
                    m_bMyBits = TRUE;
                    m_pBits = new BYTE[size];
                    if (m_pBits == NULL)
                        return FALSE;

                    UINT nRead = file.Read(m_pBits, size);
                    if (nRead == size) {
                        file.Close();
                        return TRUE;
                    }
                    pszText = "Failed to read file";
                } else {
                    pszText = "256 colour bit map required.";
                }
            } else {
                pszText = "Failed to read file.";
            }
        } else {
            pszText = "Failed to read file.";
        }
    }

    AfxMessageBox(pszText, MB_OK, 0);
    return FALSE;
}

// Makes a blank bitmap of the given size with the given 256 colours. The width is rounded up to a
// multiple of 4. The pixels are left uninitialised. Returns FALSE if out of memory.
// 0x0040b4a0
BOOL CDIB::Create(int width, int height, RGBQUAD* pColors)
{
    UINT stride = (width + 3U) & 0xfffffffc;

    if (m_pBMI != NULL) {
        operator delete(m_pBMI);
        m_pBMI = NULL;
    }
    m_pBMI = (BITMAPINFO*)operator new(0x428);
    if (m_pBMI == NULL) {
        return FALSE;
    }

    // Clear the 0x428-byte header + colour table: 0x10a DWORDs.
    DWORD* pClear = (DWORD*)m_pBMI;
    for (int n = 0x10a; n != 0; n--) {
        *pClear = 0;
        pClear++;
    }

    m_pBMI->bmiHeader.biSize = 0x28;
    m_pBMI->bmiHeader.biWidth = stride;
    m_pBMI->bmiHeader.biHeight = height;
    m_pBMI->bmiHeader.biPlanes = 1;
    m_pBMI->bmiHeader.biBitCount = 8;
    m_pBMI->bmiHeader.biCompression = BI_RGB;
    m_pBMI->bmiHeader.biSizeImage = height * stride;
    // (3790 horizontally but 3780 vertically: a slightly odd pair, harmless; 3780 per metre = 96 dpi.)
    m_pBMI->bmiHeader.biXPelsPerMeter = 3790;
    m_pBMI->bmiHeader.biYPelsPerMeter = 3780;
    m_pBMI->bmiHeader.biClrUsed = 0;
    m_pBMI->bmiHeader.biClrImportant = 0;

    // Copy the 256 colours just after the 40-byte header.
    DWORD* pDst = (DWORD*)((BYTE*)m_pBMI + 0x28);
    const DWORD* pSrc = (const DWORD*)pColors;
    for (int n = 0x100; n != 0; n--) {
        *pDst = *pSrc;
        pSrc++;
        pDst++;
    }

    if (m_pBits != NULL) {
        operator delete(m_pBits);
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;
    m_pBits = (BYTE*)operator new(m_pBMI->bmiHeader.biSizeImage);
    return m_pBits != NULL;
}

// Returns the address of pixel (x, y), with y counted from the top, or NULL if x or y is too large.
// (Negative values are not checked.) Rows are stored bottom-up, hence (height - y - 1).
// 0x0040b5a0
BYTE* CDIB::GetPixelAddress(int x, int y)
{
    int width = m_pBMI->bmiHeader.biWidth;
    if (x < width) {
        int height = m_pBMI->bmiHeader.biHeight;
        if (y < height) {
            return m_pBits + (((height - y) - 1) * ((width + 3U) & 0xfffffffc)) + x;
        }
    }
    return NULL;
}

// Fills in a rectangle covering the whole bitmap.
// 0x0040b5e0
void CDIB::GetRect(RECT* pRect)
{
    pRect->top = 0;
    pRect->left = 0;
    pRect->bottom = m_pBMI->bmiHeader.biHeight;
    pRect->right = m_pBMI->bmiHeader.biWidth;
}

// Writes the bitmap, or just the rectangle pRect of it, as an 8-bit .bmp file. Returns FALSE (with
// a message) if the file cannot be created.
// 0x0040b610
BOOL CDIB::Save(LPCSTR pszFileName, RECT* pRect)
{
    CFile file;
    CFileException e;
    if (!file.Open(pszFileName, CFile::modeCreate | CFile::modeWrite, &e)) {
        if (!e.ReportError())
            AfxMessageBox("Could not create file.", MB_OK, 0);
        return FALSE;
    }
    int left, top, height;
    UINT width;
    DWORD sizeImage;
    if (pRect != NULL) {
        // ORIGINAL QUIRK: pRect is not checked against the DIB (nor right >= left / bottom >= top): a rectangle reaching past the
        // right or bottom edge makes GetPixelAddress return NULL and the row copy below read through it; a negative left / top reads
        // before the pixel block; bottom < top gives a negative height (a huge allocation and a ~4G-row loop).
        left = pRect->left;
        top = pRect->top;
        width = pRect->right - left;
        height = pRect->bottom - top;
        sizeImage = ((width + 3) & ~3) * height;
    } else {
        // ORIGINAL QUIRK: the whole DIB is written with its stored biSizeImage as the pixel byte count (BI_RGB allows 0 there: then no
        // pixel byte is written and bfSize is 0x436) and its stored BITMAPINFOHEADER as it is.
        left = 0;
        top = 0;
        width = m_pBMI->bmiHeader.biWidth;
        height = m_pBMI->bmiHeader.biHeight;
        sizeImage = m_pBMI->bmiHeader.biSizeImage;
    }
    BITMAPFILEHEADER bfh;
    bfh.bfType = 0x4d42;  // "BM"
    bfh.bfOffBits = 0x436;  // sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD): always 256 colours
    bfh.bfSize = sizeImage + 0x436;
    bfh.bfReserved1 = 0;
    bfh.bfReserved2 = 0;
    file.Write(&bfh, sizeof(BITMAPFILEHEADER));
    if (pRect != NULL) {
        BITMAPINFOHEADER bih;
        bih.biSize = sizeof(BITMAPINFOHEADER);
        bih.biWidth = width;  // the unpadded width (the rows below are padded to (width + 3) & ~3)
        bih.biHeight = height;
        bih.biPlanes = 1;
        bih.biBitCount = 8;
        bih.biCompression = BI_RGB;
        bih.biSizeImage = sizeImage;
        bih.biXPelsPerMeter = 3790;  // 0xece, as Create's
        bih.biYPelsPerMeter = 3780;  // 0xec4
        bih.biClrUsed = 0;
        bih.biClrImportant = 0;
        file.Write(&bih, sizeof(BITMAPINFOHEADER));
        file.Write(m_pBMI->bmiColors, 256 * sizeof(RGBQUAD));
    } else {
        file.Write(m_pBMI, sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD));
    }
    if (pRect != NULL) {
        // Copy the rectangle row by row, starting with its bottom row, because .bmp files store the
        // bottom row first. Moving "up" the picture means moving forward in memory here.
        BYTE* buffer = (BYTE*)operator new(sizeImage);
        if (buffer == NULL)
            return FALSE;  // ORIGINAL QUIRK: no message, and the file keeps the headers / colour table already written (no pixels)
        BYTE* dst = buffer;
        BYTE* src = GetPixelAddress(left, top + height - 1);  // the rectangle's bottom row (rows are stored bottom-up)
        UINT dstStride = (width + 3) & ~3;
        UINT srcStride = (m_pBMI->bmiHeader.biWidth + 3) & ~3;
        // (The padding bytes at the end of each output row are left as whatever the new memory held.)
        while (height-- != 0) {
            memcpy(dst, src, width);
            src += srcStride;
            dst += dstStride;
        }
        file.Write(buffer, sizeImage);
        operator delete(buffer);
    } else {
        file.Write(m_pBits, sizeImage);
    }
    file.Close();
    return TRUE;
}
