// ---- Overview (plain English) ----
// CDIB: a 256-colour "device-independent bitmap" in memory: a header plus a 256-entry colour table
// (always 0x428 = 1064 bytes together) and the pixel rows (bottom-up, each padded to 4 bytes). It can be
// loaded from a .bmp file or created blank. CDIBStatic shows one on screen; CSprite draws into one.
// Injector.exe (Creatures 1 applet "Object Injector") device-independent bitmap (reconstruction; queue 8 scaffold, the reference bodies are refs/dib/ref.cpp). Class declaration: src/dib.h.
// Expanded from IMPLEMENT_SERIAL(CDIB, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIB*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00409f60 _GetBaseClass (the static function
// below), 0x00409f70 / 0x00409f80 the AFX_CLASSINIT initializer (static object 0x0040e818), 0x0040a010 the scalar deleting
// destructor, the EH funclets 0x00409f52 (CreateObject: CObject::operator delete 0x00401360), 0x0040a001 / 0x0040a0bb (constructor /
// destructor: ~CObject 0x00401340), 0x0040a385 / 0x0040a38d / 0x0040a395 / 0x0040a3a7 (Load: m_strFileName's ~CString, ~CException
// 0x00403620, ~CFileException 0x00403920, ~CFile), and the inline CFileException constructor of Load's local (CException() MFC40
// ordinal 336, CString() 486, vtable 0x0040b478, m_cause = none, m_lOsError = -1, m_strFileName = NULL through operator= 762).
#include <windows.h>
#include <string.h>
#include "dib.h"

// RE_CLASS(CDIB)
// RE_HOOK(CreateObject, 0x00409ef0)
// RE_HOOK(GetRuntimeClass, 0x00409f90)
// RE_HOOK(CDIB, 0x00409fa0)
// RE_HOOK(~CDIB, 0x0040a030)
// RE_HOOK(Serialize, 0x0040a0d0)
// RE_HOOK(FreeBits, 0x0040a180)
// RE_HOOK(Load, 0x0040a1c0)
// RE_HOOK(Create, 0x0040a3b0)
// RE_HOOK(GetPixelAddress, 0x0040a4b0)
// RE_HOOK(GetRect, 0x0040a4f0)

// MFC plumbing (IMPLEMENT_SERIAL): base class and run-time class record, schema 0.
static CRuntimeClass* __stdcall CDIB_GetBaseClass()  // 0x00409f60
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDIB::classCDIB = {"CDIB", sizeof(CDIB), 0, &CDIB::CreateObject, &CDIB_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIB(RUNTIME_CLASS(CDIB));  // 0x0040e818

// Factory function used by MFC's run-time class system.
// 0x00409ef0
CObject* __stdcall CDIB::CreateObject()
{
    return new CDIB;
}

// MFC run-time type information: says "I am a CDIB".
// 0x00409f90
CRuntimeClass* CDIB::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIB::classCDIB;
}

// Constructor: empty picture.
// 0x00409fa0
CDIB::CDIB()
{
    m_pBMI = NULL;
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels (only if they are its own) and the header.
// 0x0040a030
CDIB::~CDIB()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
}

// Writes / reads the picture in MFC archive form: the 0x428-byte header + colour table, then the
// pixels (biSizeImage bytes). Unused by the Injector.
// 0x0040a0d0
void CDIB::Serialize(CArchive& ar)
{
    // mode bit 0 = loading; clear = storing
    if ((ar.m_nMode & 1) == 0) {
        ar.Write(m_pBMI, 0x428);
        ar.Write(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        return;
    }
    if (m_pBMI != NULL) {
        ::operator delete((void*)m_pBMI);
    }
    m_pBMI = (BITMAPINFO*)::operator new(0x428);
    if (m_pBMI != NULL) {
        ar.Read(m_pBMI, 0x428);
        if (m_pBits != NULL && m_bMyBits != FALSE) {
            ::operator delete((void*)m_pBits);
        }
        m_pBits = (BYTE*)::operator new(m_pBMI->bmiHeader.biSizeImage);
        if (m_pBits != NULL) {
            m_bMyBits = TRUE;
            ar.Read(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        }
    }
}

// Frees the pixel memory if the DIB owns it; TRUE if there was something to free.
// 0x0040a180
BOOL CDIB::FreeBits()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
        m_bMyBits = FALSE;
        return TRUE;
    }
    return FALSE;
}

// Loads an uncompressed 256-colour .bmp file. Shows a message box and returns FALSE on any problem.
// 0x0040a1c0
BOOL CDIB::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    BITMAPFILEHEADER bfh;
    LPCSTR lpszText;
    UINT size;
    UINT uRead;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (e.ReportError() != 0) {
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
        delete m_pBMI;
        m_pBMI = NULL;
    }

    m_pBMI = (BITMAPINFO*)new BYTE[0x428];
    if (m_pBMI == NULL) {
        goto fail;
    }

    // (R-INJ-27, see CSprite::Load: assumes a full 256-colour table directly after the header and the
    // pixels directly after that; bfOffBits is not used.)
    if (file.Read(m_pBMI, 0x428) != 0x428) {
        lpszText = "Failed to read file.";
        goto message;
    }

    if (m_pBMI->bmiHeader.biBitCount != 8) {
        lpszText = "256 colour bit map required.";
        goto message;
    }

    size = bfh.bfSize - bfh.bfOffBits;

    // (frees the old pixels even if they are not the DIB's own, unlike the destructor; never reached in
    // the Injector because CDIBStatic always loads into a fresh CDIB)
    if (m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }

    m_bMyBits = TRUE;
    m_pBits = new BYTE[size];
    if (m_pBits == NULL) {
        goto fail;
    }

    uRead = file.Read(m_pBits, size);
    if (uRead == size) {
        file.Close();
        return TRUE;
    }
    lpszText = "Failed to read file";

message:
    AfxMessageBox(lpszText, MB_OK, 0);

fail:
    return FALSE;
}

// Makes a blank 256-colour DIB of the given size with the given colour table (pixels uninitialised).
// 0x0040a3b0
BOOL CDIB::Create(int width, int height, RGBQUAD* pColors)
{
    int storageWidth = (width + 3) & ~3;

    if (m_pBMI != NULL) {
        ::operator delete(m_pBMI);
        m_pBMI = NULL;
    }

    m_pBMI = (BITMAPINFO*)::operator new(0x428);
    if (m_pBMI == NULL) {
        return FALSE;
    }

    DWORD* pZero = (DWORD*)m_pBMI;
    // clear the whole 0x428-byte block: 0x10a DWORDs
    for (int n = 0x10a; n != 0; n--) {
        *pZero = 0;
        pZero++;
    }

    m_pBMI->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    // The width is stored rounded up to a multiple of 4, so a 10-pixel request makes a 12-pixel DIB.
    m_pBMI->bmiHeader.biWidth = storageWidth;
    m_pBMI->bmiHeader.biHeight = height;
    m_pBMI->bmiHeader.biPlanes = 1;
    m_pBMI->bmiHeader.biBitCount = 8;
    m_pBMI->bmiHeader.biCompression = BI_RGB;
    m_pBMI->bmiHeader.biSizeImage = height * storageWidth;
    // 3790 / 3780 pixels per metre (about 96 dpi); informational only
    m_pBMI->bmiHeader.biXPelsPerMeter = 0xece;
    m_pBMI->bmiHeader.biYPelsPerMeter = 0xec4;
    m_pBMI->bmiHeader.biClrUsed = 0;
    m_pBMI->bmiHeader.biClrImportant = 0;

    DWORD* pDst = (DWORD*)m_pBMI->bmiColors;
    const DWORD* pSrc = (const DWORD*)pColors;
    for (int n = 0x100; n != 0; n--) {
        *pDst = *pSrc;
        pSrc++;
        pDst++;
    }

    if (m_pBits != NULL) {
        ::operator delete(m_pBits);
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;

    m_pBits = (BYTE*)::operator new(m_pBMI->bmiHeader.biSizeImage);
    return m_pBits != NULL;
}

// Address of pixel (x, y), y counted from the top. NULL if x or y is too large (negatives unchecked).
// 0x0040a4b0
BYTE* CDIB::GetPixelAddress(int x, int y)
{
    int width = m_pBMI->bmiHeader.biWidth;
    if (x < width) {
        int height = m_pBMI->bmiHeader.biHeight;
        if (y < height) {
            return m_pBits + (height - y - 1) * ((width + 3) & ~3) + x;
        }
    }
    return NULL;
}

// The picture's rectangle: (0, 0) to (width, height).
// 0x0040a4f0
void CDIB::GetRect(RECT* pRect)
{
    pRect->top = 0;
    pRect->left = 0;
    pRect->bottom = m_pBMI->bmiHeader.biHeight;
    pRect->right = m_pBMI->bmiHeader.biWidth;
}
