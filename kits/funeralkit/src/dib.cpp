// ---- Overview (plain English) ----
// The 8-bit bitmap class: load from a .bmp file, create blank, archive, and find a pixel's address.
// The colour table is always 256 entries, so the header block is always 0x28 + 0x400 = 0x428 bytes.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") device-independent bitmap (reconstruction; ticks 5-8 scaffold (queue 6), ported from applets/injector, re-keyed by archive/match/rekey_g5_8.py; the reference bodies are refs/dib/ref.cpp). Class declaration: src/dib.h.
// Expanded from IMPLEMENT_SERIAL(CDIB, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIB*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00401070 _GetBaseClass (the static function
// below), 0x00401080 / 0x00401090 the AFX_CLASSINIT initializer (static object 0x004116a8), 0x00401120 the scalar deleting
// destructor, the EH funclets 0x00401062 (CreateObject: CObject::operator delete 0x00401670), 0x00401111 / 0x004011cb (constructor /
// destructor: ~CObject 0x00401650), 0x00401495 / 0x0040149d / 0x004014a5 / 0x004014b7 (Load: m_strFileName's ~CString, ~CException
// 0x004016a0, ~CFileException 0x004017e0, ~CFile), and the inline CFileException constructor of Load's local (CException() MFC40
// ordinal 336, CString() 486, vtable 0x0040e030, m_cause = none, m_lOsError = -1, m_strFileName = NULL through operator= 762).
// The inline CObject / CException / CFileException copies at the end of this file (0x00401630..0x0040184f) were indexed in ticks 1-4.
#include <windows.h>
#include <string.h>
#include "dib.h"

// RE_CLASS(CDIB)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(GetRuntimeClass, 0x004010a0)
// RE_HOOK(CDIB, 0x004010b0)
// RE_HOOK(~CDIB, 0x00401140)
// RE_HOOK(Serialize, 0x004011e0)
// RE_HOOK(FreeBits, 0x00401290)
// RE_HOOK(Load, 0x004012d0)
// RE_HOOK(Create, 0x004014c0)
// RE_HOOK(GetPixelAddress, 0x004015c0)
// RE_HOOK(GetRect, 0x00401600)

// MFC run-time type information (serialisable, schema 0).
static CRuntimeClass* __stdcall CDIB_GetBaseClass()  // 0x00401070
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDIB::classCDIB = {"CDIB", sizeof(CDIB), 0, &CDIB::CreateObject, &CDIB_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIB(RUNTIME_CLASS(CDIB));  // 0x004116a8

// MFC factory function: makes an empty bitmap.
// 0x00401000
CObject* __stdcall CDIB::CreateObject()
{
    return new CDIB;
}

// Returns the run-time class record ("CDIB").
// 0x004010a0
CRuntimeClass* CDIB::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIB::classCDIB;
}

// Constructor: empty, and any pixels allocated later are its own.
// 0x004010b0
CDIB::CDIB()
{
    m_pBMI = NULL;
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels (only if they are its own) and the header.
// 0x00401140
CDIB::~CDIB()
{
    if (m_bMyBits && m_pBits != NULL) {
        operator delete(m_pBits);
        m_pBits = NULL;
    }
    if (m_pBMI != NULL) {
        operator delete(m_pBMI);
        m_pBMI = NULL;
    }
}

// Writes or reads the bitmap raw: 0x428 header bytes, then biSizeImage pixel bytes. (Not used by this kit.)
// 0x004011e0
void CDIB::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.Write(m_pBMI, 0x428);
        ar.Write(m_pBits, m_pBMI->bmiHeader.biSizeImage);
    } else {
        if (m_pBMI != NULL) {
            delete m_pBMI;
        }
        m_pBMI = (BITMAPINFO*)new BYTE[0x428];
        if (m_pBMI == NULL) {
            return;
        }
        ar.Read(m_pBMI, 0x428);
        if (m_pBits != NULL && m_bMyBits) {
            delete m_pBits;
        }
        m_pBits = new BYTE[m_pBMI->bmiHeader.biSizeImage];
        if (m_pBits == NULL) {
            return;
        }
        m_bMyBits = TRUE;
        ar.Read(m_pBits, m_pBMI->bmiHeader.biSizeImage);
    }
}

// Frees the pixel memory if this object owns it, leaving m_pBits NULL and not owned. TRUE if something was freed.
// 0x00401290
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

// Loads an 8-bit .bmp file: file header, then 0x428 bytes of info header + colour table, then the pixels.
// Shows a message box and returns FALSE on any problem.
// 0x004012d0
BOOL CDIB::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    BITMAPFILEHEADER bfh;
    LPCSTR lpszText;
    UINT size;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (e.ReportError()) {
            goto fail;
        }
        lpszText = "Failed to open file.";
        goto message;
    }

    if (file.Read(&bfh, sizeof(bfh)) != sizeof(bfh)) {
        lpszText = "Failed to read file.";
        goto message;
    }

    if (m_pBMI != NULL) {
        operator delete(m_pBMI);
        m_pBMI = NULL;
    }
    m_pBMI = (BITMAPINFO*)operator new(0x428);
    if (m_pBMI == NULL) {
        goto fail;
    }

    // REVIEW-QUIRK R-FUN-26: assumes the classic layout: a 40-byte info header immediately followed by exactly
    // 256 colours and then the pixels. bfOffBits and biClrUsed are ignored, so a valid .bmp with a shorter
    // colour table or a larger header loads with shifted colours and pixels. (CSprite::Load does the same.)
    if (file.Read(m_pBMI, 0x428) != 0x428) {
        lpszText = "Failed to read file.";
        goto message;
    }

    if (m_pBMI->bmiHeader.biBitCount != 8) {
        lpszText = "256 colour bit map required.";
        goto message;
    }

    // pixel byte count, trusting the file header's sizes
    size = bfh.bfSize - bfh.bfOffBits;

    // Note: freed even when m_bMyBits is FALSE (pixels borrowed from a DIB section). That would be wrong, but
    // CDIBStatic always loads into a brand-new CDIB, so it does not happen.
    if (m_pBits != NULL) {
        operator delete(m_pBits);
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;
    m_pBits = (BYTE*)operator new(size);
    if (m_pBits == NULL) {
        goto fail;
    }

    if (file.Read(m_pBits, size) != size) {
        lpszText = "Failed to read file";
        goto message;
    }

    file.Close();
    return TRUE;

message:
    AfxMessageBox(lpszText, MB_OK, 0);
fail:
    return FALSE;
}

// Makes a blank 8-bit bitmap of the given size with the given 256 colours (pixels not cleared).
// 0x004014c0
BOOL CDIB::Create(int width, int height, RGBQUAD* pColors)
{
    UINT storageWidth = (width + 3U) & 0xfffffffc;

    if (m_pBMI != NULL) {
        operator delete(m_pBMI);
        m_pBMI = NULL;
    }

    m_pBMI = (BITMAPINFO*)operator new(0x428);
    if (m_pBMI == NULL) {
        return FALSE;
    }

    DWORD* pZero = (DWORD*)m_pBMI;
    // 0x10a DWORDs = 0x428 bytes: clear the whole header + colour table
    for (int n = 0x10a; n != 0; n--) {
        *pZero = 0;
        pZero++;
    }

    m_pBMI->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    m_pBMI->bmiHeader.biWidth = storageWidth;
    m_pBMI->bmiHeader.biHeight = height;
    m_pBMI->bmiHeader.biPlanes = 1;
    m_pBMI->bmiHeader.biBitCount = 8;
    m_pBMI->bmiHeader.biCompression = BI_RGB;
    m_pBMI->bmiHeader.biSizeImage = height * storageWidth;
    // 0xece / 0xec4 pixels per metre: about 96 dpi (printing resolution hint only)
    m_pBMI->bmiHeader.biXPelsPerMeter = 0xece;
    m_pBMI->bmiHeader.biYPelsPerMeter = 0xec4;
    m_pBMI->bmiHeader.biClrUsed = 0;
    m_pBMI->bmiHeader.biClrImportant = 0;

    DWORD* pDst = (DWORD*)((BYTE*)m_pBMI + 0x28);
    DWORD* pSrc = (DWORD*)pColors;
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

// Address of pixel (x, y), y counted from the top. NULL if x or y is past the right / bottom edge.
// 0x004015c0
BYTE* CDIB::GetPixelAddress(int x, int y)
{
    int width = m_pBMI->bmiHeader.biWidth;
    // Negative x or y are not rejected (signed compare only against the size): see R-FUN-15 in sprite.cpp.
    if (x < width) {
        int height = m_pBMI->bmiHeader.biHeight;
        if (y < height) {
            return m_pBits + ((height - y) - 1) * ((width + 3U) & 0xfffffffc) + x;
        }
    }
    return NULL;
}

// The bitmap's rectangle: (0, 0) to (width, height).
// 0x00401600
void CDIB::GetRect(RECT* pRect)
{
    pRect->top = 0;
    pRect->left = 0;
    pRect->bottom = m_pBMI->bmiHeader.biHeight;
    pRect->right = m_pBMI->bmiHeader.biWidth;
}
