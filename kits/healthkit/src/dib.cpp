// ---- Overview (plain English) ----
// The 256-colour picture class (see dib.h): loading / saving .bmp files, creating blank pictures,
// pixel addressing (bottom-up rows), copying rectangles with or without transparency, filling, and
// a few routines nothing in the Health Kit uses (scrolling, grey conversion).
//
// HealthKit.exe (Creatures 1 applet "Health Kit") device-independent bitmap (reconstruction; queues 6 DIB A / 7 DIB B, queue groups
// 6-7 prep 2026-12-12). Class declaration: src/dib.h. Generated with src/dib.cpp from one table by archive/match/gen_dib_g6_7.py.
// Owner's Kit's eleven members (applets/ownerskit refs/dib/ref.cpp, read-only, its FINAL version; Save 0x0040f920 included) copied
// verbatim, Breeder's Kit's ScrollBits / FillRect and Score Kit's Fill verbatim; every one identical (masked) to this program's bytes
// (archive/logs/verify-ported-g6-7.log). NEW (written from the disassembly, same log section 3): operator>> 0x0040f080, CopyColorTable
// 0x0040f2c0, SetColorTable 0x0040f2f0, CreateFromInfo 0x0040f600, CopyBits 0x0040f760, ConvertToGrey 0x0040fbd0, MakeGreyMap
// 0x0040fc60. Expanded from IMPLEMENT_SERIAL(CDIB, CObject, 0) (MFC 4.0, _AFXDLL; its operator>>(CArchive&, CDIB*&) 0x0040f080 is
// in the program, unreferenced, and written out below). Compiler-generated, not reconstructed as source: 0x0040f040 _GetBaseClass (the
// static function below), 0x0040f050 / 0x0040f060 the AFX_CLASSINIT initializer (static object 0x00416994), 0x0040f110 the scalar
// deleting destructor, the EH funclets 0x0040f032 (CreateObject: CObject::operator delete 0x004013b0), 0x0040f101 / 0x0040f1bb
// (constructor / destructor: ~CObject 0x00401390), 0x0040f4d5 / 0x0040f4dd / 0x0040f4e5 / 0x0040f4f7 (Load: m_strFileName's ~CString,
// ~CException 0x004040a0, ~CFileException 0x004041e0, ~CFile), 0x0040fba0 / 0x0040fba8 / 0x0040fbb0 / 0x0040fbc2 (Save, the same four;
// Save's normal exits call 0x0040fbb0 / 0x0040fbc2 too), and the inline CFileException constructor of Load's / Save's local
// (CException() MFC40 ordinal 336, CString() 486, vtable 0x004124f8, m_cause = none, m_lOsError = -1, m_strFileName = NULL through
// operator= 762). The out-of-line CObject copies (0x00401370..0x004013df) sit at the end of CDIBPal's file (queue 7's Library line),
// the CException / CFileException destructor copies 0x004040a0 / 0x004041e0 in CStatePage's file (queue 23's Library line).
// ORIGINAL QUIRKs: CreateFromInfo (FALSE on success, no NULL test, m_bMyBits not tested), Save (pRect unchecked; see its body),
// CopyBits / FillRect (no rectangle check).
#include <windows.h>
#include <string.h>
#include "dib.h"

// RE_CLASS(CDIB)
// RE_HOOK(CreateObject, 0x0040efd0)
// RE_HOOK(GetRuntimeClass, 0x0040f070)
// RE_HOOK(operator>>, 0x0040f080)
// RE_HOOK(CDIB, 0x0040f0a0)
// RE_HOOK(~CDIB, 0x0040f130)
// RE_HOOK(Serialize, 0x0040f1d0)
// RE_HOOK(FreeBits, 0x0040f280)
// RE_HOOK(CopyColorTable, 0x0040f2c0)
// RE_HOOK(SetColorTable, 0x0040f2f0)
// RE_HOOK(Load, 0x0040f310)
// RE_HOOK(Create, 0x0040f500)
// RE_HOOK(CreateFromInfo, 0x0040f600)
// RE_HOOK(GetPixelAddress, 0x0040f680)
// RE_HOOK(GetRect, 0x0040f6c0)
// RE_HOOK(ScrollBits, 0x0040f6f0)
// RE_HOOK(CopyBits, 0x0040f760)
// RE_HOOK(Fill, 0x0040f860)
// RE_HOOK(FillRect, 0x0040f8a0)
// RE_HOOK(Save, 0x0040f920)
// RE_HOOK(ConvertToGrey, 0x0040fbd0)
// RE_HOOK(MakeGreyMap, 0x0040fc60)

static CRuntimeClass* __stdcall CDIB_GetBaseClass()  // 0x0040f040
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDIB::classCDIB = {"CDIB", sizeof(CDIB), 0, &CDIB::CreateObject, &CDIB_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIB(RUNTIME_CLASS(CDIB));  // 0x00416994

// MFC plumbing: creates an object for the run-time class system (IMPLEMENT_SERIAL).
// 0x0040efd0
CObject* __stdcall CDIB::CreateObject()
{
    return new CDIB;
}

// MFC plumbing: run-time type information.
// 0x0040f070
CRuntimeClass* CDIB::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIB::classCDIB;
}

// MFC plumbing: reads a CDIB pointer from an archive.
// 0x0040f080
CArchive& AFXAPI operator>>(CArchive& ar, CDIB*& pOb)
{
    pOb = (CDIB*)ar.ReadObject(RUNTIME_CLASS(CDIB));
    return ar;
}

// Constructor: an empty picture.
// 0x0040f0a0
CDIB::CDIB()
{
    m_pBMI = NULL;
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the header and, if this object owns them, the pixels.
// 0x0040f130
CDIB::~CDIB()
{
    // Compiler-generated (CDIB : public CObject): CDIB vtable store (0x00413348),
    // SEH frame, and the trailing ~CObject call (_dtor_CObject, 0x0040f1bb).
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;   // BYTE*: plain operator delete (ordinal 731)
        m_pBits = NULL;
    }
    if (m_pBMI != NULL) {
        delete m_pBMI;    // BITMAPINFO*: trivial type, plain operator delete (ordinal 731)
        m_pBMI = NULL;
    }
}

// Archive read / write of the picture (header block and pixels).
// 0x0040f1d0
void CDIB::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        ar.Write(m_pBMI, 0x428);
        ar.Write(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        return;
    }

    if (m_pBMI != NULL)
        ::operator delete(m_pBMI);

    m_pBMI = (BITMAPINFO*)::operator new(0x428);
    if (m_pBMI != NULL)
    {
        ar.Read(m_pBMI, 0x428);

        if (m_pBits != NULL && m_bMyBits != FALSE)
            ::operator delete(m_pBits);

        m_pBits = (BYTE*)::operator new(m_pBMI->bmiHeader.biSizeImage);
        if (m_pBits != NULL)
        {
            m_bMyBits = TRUE;
            ar.Read(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        }
    }
}

// Frees the pixels if this object owns them (they may belong to a Windows DIB section instead).
// 0x0040f280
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

// Copies another picture's colour table into this one.
// 0x0040f2c0
BOOL CDIB::CopyColorTable(CDIB* pDIB)
{
    memcpy(m_pBMI->bmiColors, pDIB->m_pBMI->bmiColors, 256 * sizeof(RGBQUAD));
    return TRUE;
}

// Replaces the colour table with 256 given colours.
// 0x0040f2f0
BOOL CDIB::SetColorTable(RGBQUAD* pColors)
{
    memcpy(m_pBMI->bmiColors, pColors, 256 * sizeof(RGBQUAD));
    return TRUE;
}

// Loads an 8-bit .bmp file: the file header, then a fixed 0x428 bytes (the 40-byte info header plus
// 256 colours = 1024 bytes), then bfSize - bfOffBits bytes of pixels.
// 0x0040f310
BOOL CDIB::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    BITMAPFILEHEADER bfh;
    LPCSTR pszText;
    UINT size;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (!e.ReportError(0, 0)) {
            pszText = "Failed to open file.";
            goto showMessage;
        }
        return FALSE;
    }

    if (file.Read(&bfh, sizeof(BITMAPFILEHEADER)) == sizeof(BITMAPFILEHEADER)) {
        if (m_pBMI != NULL) {
            delete m_pBMI;
            m_pBMI = NULL;
        }
        // REVIEW-QUIRK R-HLT-14: the file is assumed to have a full 256-colour table with the pixels straight
        // after it; bfOffBits is used only for the size and biClrUsed is ignored. A valid .bmp with a shorter
        // colour table loads with pixel bytes taken as colours and fails or shows wrong colours. The shipped
        // pictures all have 256 colours. CSprite::Load makes the same assumption.
        m_pBMI = (BITMAPINFO*)new BYTE[0x428];
        if (m_pBMI == NULL) {
            return FALSE;
        }
        if (file.Read(m_pBMI, 0x428) == 0x428) {
            if (m_pBMI->bmiHeader.biBitCount == 8) {
                size = bfh.bfSize - bfh.bfOffBits;
                if (m_pBits != NULL) {
                    delete m_pBits;
                    m_pBits = NULL;
                }
                m_bMyBits = TRUE;
                m_pBits = new BYTE[size];
                if (m_pBits == NULL) {
                    return FALSE;
                }
                if (file.Read(m_pBits, size) == size) {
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

showMessage:
    AfxMessageBox(pszText, 0, 0);
    return FALSE;
}

// Creates a blank picture of the given size with the given colours. Rows are padded to 4 bytes.
// 0x0040f500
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

    DWORD* pDst = (DWORD*)m_pBMI;
    for (int n = 0x10a; n != 0; n--) {
        *pDst = 0;
        pDst++;
    }

    m_pBMI->bmiHeader.biSize = 0x28;
    m_pBMI->bmiHeader.biWidth = stride;
    m_pBMI->bmiHeader.biHeight = height;
    m_pBMI->bmiHeader.biPlanes = 1;
    m_pBMI->bmiHeader.biBitCount = 8;
    m_pBMI->bmiHeader.biCompression = BI_RGB;
    m_pBMI->bmiHeader.biSizeImage = height * stride;
    // (resolution fields have no effect on screen; 3790 / 3780 is about 96 dpi. Note that biWidth above
    // is the padded row length, not the requested width, so the picture is up to 3 pixels wider.)
    m_pBMI->bmiHeader.biXPelsPerMeter = 3790;
    m_pBMI->bmiHeader.biYPelsPerMeter = 3780;
    m_pBMI->bmiHeader.biClrUsed = 0;
    m_pBMI->bmiHeader.biClrImportant = 0;

    DWORD* pColorDst = (DWORD*)m_pBMI->bmiColors;
    DWORD* pColorSrc = (DWORD*)pColors;
    for (int n = 0x100; n != 0; n--) {
        *pColorDst = *pColorSrc;
        pColorSrc++;
        pColorDst++;
    }

    if (m_pBits != NULL) {
        operator delete(m_pBits);
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;
    m_pBits = (BYTE*)operator new(m_pBMI->bmiHeader.biSizeImage);
    return m_pBits != NULL;
}

// Uses an existing header and pixel block instead of owning copies. (Return value: see the header.)
// 0x0040f600
BOOL CDIB::CreateFromInfo(BITMAPINFO* pBMI, BYTE* pBits)
{
    if (pBMI->bmiHeader.biBitCount != 8) {
        return FALSE;
    }
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
    m_pBMI = (BITMAPINFO*)new BYTE[0x428];
    memcpy(m_pBMI, pBMI, 0x428);
    if (m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
    m_bMyBits = FALSE;
    m_pBits = pBits;
    return FALSE;
}

// Address of pixel (x, y), where y counts from the top; rows are stored bottom-up, so row y sits at
// (height - 1 - y) * row length. NULL when the picture has no pixels. No range check.
// 0x0040f680
BYTE* CDIB::GetPixelAddress(int x, int y)
{
    int width = m_pBMI->bmiHeader.biWidth;
    if (x < width) {
        int height = m_pBMI->bmiHeader.biHeight;
        if (y < height) {
            return (BYTE*)(((height - y) - 1) * ((width + 3U) & 0xfffffffc) + (UINT_PTR)m_pBits + x);
        }
    }
    return NULL;
}

// The picture's size as a rectangle starting at 0, 0.
// 0x0040f6c0
void CDIB::GetRect(RECT* pRect)
{
    pRect->top = 0;
    pRect->left = 0;
    pRect->bottom = m_pBMI->bmiHeader.biHeight;
    pRect->right = m_pBMI->bmiHeader.biWidth;
}

// Scrolls the pixels by a number of rows. Dead code in the Health Kit.
// 0x0040f6f0
void CDIB::ScrollBits(int offset)
{
    int rows = m_pBMI->bmiHeader.biHeight;
    UINT stride = (m_pBMI->bmiHeader.biWidth + 3) & ~3;
    int shift;
    if (offset < 1) {
        shift = -offset;
    } else {
        shift = offset;
        offset = -offset;
    }
    size_t count = stride + offset;
    BYTE* dst = m_pBits;
    BYTE* src = m_pBits + shift;
    for (; rows != 0; rows--) {
        memmove(dst, src, count);
        dst += stride;
        src += stride;
    }
}

// Copies a w x h rectangle from (xs, ys) in this picture to (xd, yd) in pDest; with bTransparent, pixels
// of colour 0 are skipped so the destination shows through. No clipping.
// 0x0040f760
void CDIB::CopyBits(CDIB* pDest, int xd, int yd, int w, int h, int xs, int ys, BOOL bTransparent)
{
    if (w != 0 && h != 0) {
        BYTE* pSrc = GetPixelAddress(xs, h + ys - 1);
        BYTE* pDst = pDest->GetPixelAddress(xd, h + yd - 1);
        UINT scanS = (m_pBMI->bmiHeader.biWidth + 3) & ~3;
        UINT scanD = (pDest->m_pBMI->bmiHeader.biWidth + 3) & ~3;

        if (bTransparent == 0) {
            while (h != 0) {
                h--;
                BYTE* s = pSrc;
                BYTE* d = pDst;
                for (UINT n = (UINT)w >> 2; n != 0; n--) {
                    *(DWORD*)d = *(DWORD*)s;
                    s += 4;
                    d += 4;
                }
                for (UINT n = w & 3; n != 0; n--) {
                    *d = *s;
                    s++;
                    d++;
                }
                pSrc += scanS;
                pDst += scanD;
            }
        } else if (h != 0) {
            do {
                h--;
                int count = w;
                while (count != 0) {
                    count--;
                    BYTE pixel = *pSrc;
                    pSrc++;
                    if (pixel != 0) {
                        *pDst = pixel;
                    }
                    pDst++;
                }
                pSrc += scanS - w;
                pDst += scanD - w;
            } while (h != 0);
            return;
        }
    }
}

// Fills the whole picture with one colour.
// 0x0040f860
void CDIB::Fill(BYTE index)
{
    BYTE* p = m_pBits;
    UINT pattern = ((((UINT)index << 8) | index) << 16) | (((UINT)index << 8) | index);

    for (UINT n = (((m_pBMI->bmiHeader.biWidth + 3) & ~3) * m_pBMI->bmiHeader.biHeight) >> 2; n != 0; n--) {
        *(UINT*)p = pattern;
        p += 4;
    }
    for (int n = 0; n != 0; n--) {
        *p = index;
        p++;
    }
}

// Fills a rectangle with one colour.
// 0x0040f8a0
void CDIB::FillRect(BYTE index, RECT* pRect)
{
    UINT width = pRect->right - pRect->left;
    int height = pRect->bottom - pRect->top;
    BYTE* bits = GetPixelAddress(pRect->left, pRect->top + height - 1);
    int stride = m_pBMI->bmiHeader.biWidth;
    while (height != 0) {
        height--;
        BYTE* p = bits;
        for (UINT n = width >> 2; n != 0; n--) {
            *(DWORD*)p = ((DWORD)index << 24) | ((DWORD)index << 16) | ((DWORD)index << 8) | index;
            p += 4;
        }
        for (UINT n = width & 3; n != 0; n--) {
            *p = index;
            p++;
        }
        bits += (stride + 3U) & 0xfffffffc;
    }
}

// Saves the picture (or a rectangle of it) as a .bmp file. Dead code in the Health Kit (used by the
// developers' sprite tools).
// 0x0040f920
BOOL CDIB::Save(LPCSTR pszFileName, RECT* pRect)
{
    CFile file;
    CFileException e;

    if (!file.Open(pszFileName, CFile::modeCreate | CFile::modeWrite, &e)) {
        if (!e.ReportError()) {
            AfxMessageBox("Could not create file.", MB_OK, 0);
        }
        return FALSE;
    }

    int left;
    int top;
    UINT width;
    int height;
    UINT sizeImage;

    if (pRect == NULL) {
        left = 0;
        top = 0;
        width = m_pBMI->bmiHeader.biWidth;
        height = m_pBMI->bmiHeader.biHeight;
        sizeImage = m_pBMI->bmiHeader.biSizeImage;
    } else {
        left = pRect->left;
        top = pRect->top;
        width = pRect->right - left;
        height = pRect->bottom - top;
        sizeImage = ((width + 3) & ~3) * height;
    }

    BITMAPFILEHEADER bfh;
    bfh.bfType = 0x4d42;
    bfh.bfOffBits = 0x436;
    bfh.bfSize = sizeImage + 0x436;
    bfh.bfReserved1 = 0;
    bfh.bfReserved2 = 0;
    file.Write(&bfh, sizeof(BITMAPFILEHEADER));

    if (pRect == NULL) {
        file.Write(m_pBMI, 0x428);
    } else {
        BITMAPINFOHEADER bih;
        bih.biSize = 0x28;
        bih.biWidth = width;
        bih.biHeight = height;
        bih.biPlanes = 1;
        bih.biBitCount = 8;
        bih.biCompression = BI_RGB;
        bih.biSizeImage = sizeImage;
        bih.biXPelsPerMeter = 3790;
        bih.biYPelsPerMeter = 3780;
        bih.biClrUsed = 0;
        bih.biClrImportant = 0;
        file.Write(&bih, 0x28);
        file.Write(m_pBMI->bmiColors, 0x400);
    }

    if (pRect == NULL) {
        file.Write(m_pBits, sizeImage);
    } else {
        BYTE* buffer = (BYTE*)operator new(sizeImage);
        if (buffer == NULL) {
            return FALSE;
        }
        BYTE* dst = buffer;
        BYTE* src = GetPixelAddress(left, top + height - 1);
        UINT dstStride = (width + 3) & ~3;
        UINT srcStride = (m_pBMI->bmiHeader.biWidth + 3) & ~3;
        while (height-- != 0) {
            BYTE* s = src;
            BYTE* d = dst;
            for (UINT n = width >> 2; n != 0; n--) {
                *(DWORD*)d = *(DWORD*)s;
                s += 4;
                d += 4;
            }
            for (UINT n = width & 3; n != 0; n--) {
                *d = *s;
                s++;
                d++;
            }
            src += srcStride;
            dst += dstStride;
        }
        file.Write(buffer, sizeImage);
        operator delete(buffer);
    }

    file.Close();
    return TRUE;
}

// Turns the picture grey. Dead code.
// 0x0040fbd0
BYTE* CDIB::ConvertToGrey(BOOL bKeepCopy)
{
    DWORD map[256];
    BYTE* pCopy = NULL;

    if (bKeepCopy != 0) {
        pCopy = new BYTE[m_pBMI->bmiHeader.biSizeImage];
        if (pCopy == NULL) {
            return NULL;
        }
        UINT size = m_pBMI->bmiHeader.biSizeImage;
        BYTE* s = m_pBits;
        BYTE* d = pCopy;
        for (UINT n = size >> 2; n != 0; n--) {
            *(DWORD*)d = *(DWORD*)s;
            s += 4;
            d += 4;
        }
        for (UINT n = size & 3; n != 0; n--) {
            *d = *s;
            s++;
            d++;
        }
    }

    MakeGreyMap(map);

    BYTE* p = m_pBits;
    for (int n = m_pBMI->bmiHeader.biSizeImage; n != 0; n--) {
        *p = (BYTE)map[*p];
        p++;
    }

    return pCopy;
}

// Builds a colour-to-grey lookup table. Dead code.
// 0x0040fc60
void CDIB::MakeGreyMap(DWORD* pMap)
{
    BYTE* p = (BYTE*)m_pBMI + 0x2a;
    int n = 0x100;
    do {
        UINT sum = (UINT)p[-2] + (UINT)p[-1] + (UINT)*p;
        if (sum < 0xc0) {
            *pMap = 0;
        } else if (sum < 0x1b2) {
            *pMap = 0xf8;
        } else if (sum < 0x212) {
            *pMap = 0xf7;
        } else {
            *pMap = 7;
            if (0x29e < sum) {
                *pMap = 0xff;
            }
        }
        pMap++;
        p += 4;
        n--;
    } while (n != 0);
}
