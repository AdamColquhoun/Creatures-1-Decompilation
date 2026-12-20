// ---- Overview (plain English) ----
// An in-memory 256-colour bitmap. Load reads a .bmp file, Create makes a blank one from a colour table;
// the pixel rows are stored bottom-up (the first row in memory is the bottom of the picture) and each row
// is padded to a multiple of 4 bytes, as Windows requires. CDIBStatic later moves the pixels into a DIB
// section so they can be shown; the sprites draw directly into them.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) device-independent bitmap (reconstruction; tick 7 scaffold, the reference bodies are refs/dib/ref.cpp). Class declaration: src/dib.h.
// Expanded from IMPLEMENT_SERIAL(CDIB, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIB*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00406cd0 _GetBaseClass (the static function
// below), 0x00406ce0 / 0x00406cf0 the AFX_CLASSINIT initializer (static object 0x0040c738), 0x00406d80 the scalar deleting
// destructor, the EH funclets 0x00406cc2 (CreateObject: CObject::operator delete 0x00401320), 0x00406d71 / 0x00406e2b (constructor /
// destructor: ~CObject 0x00401300), 0x004070f5 / 0x004070fd / 0x00407105 / 0x00407117 (Load: m_strFileName's ~CString, ~CException
// 0x00402880, ~CFileException 0x00402f00, ~CFile), and the inline CFileException constructor of Load's local (CException() MFC40
// ordinal 336, CString() 486, vtable 0x0040a360, m_cause = none, m_lOsError = -1, m_strFileName = NULL through operator= 762).
#include <windows.h>
#include <string.h>
#include "dib.h"

// RE_CLASS(CDIB)
// RE_HOOK(CreateObject, 0x00406c60)
// RE_HOOK(GetRuntimeClass, 0x00406d00)
// RE_HOOK(CDIB, 0x00406d10)
// RE_HOOK(~CDIB, 0x00406da0)
// RE_HOOK(Serialize, 0x00406e40)
// RE_HOOK(FreeBits, 0x00406ef0)
// RE_HOOK(Load, 0x00406f30)
// RE_HOOK(Create, 0x00407120)
// RE_HOOK(GetPixelAddress, 0x00407220)
// RE_HOOK(GetRect, 0x00407260)
// RE_HOOK(Fill, 0x00407290)

// MFC run-time type info: the base class of CDIB is CObject.
static CRuntimeClass* __stdcall CDIB_GetBaseClass()  // 0x00406cd0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDIB::classCDIB = {"CDIB", sizeof(CDIB), 0, &CDIB::CreateObject, &CDIB_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIB(RUNTIME_CLASS(CDIB));  // 0x0040c738

// MFC factory: a new, empty bitmap.
// 0x00406c60
CObject* __stdcall CDIB::CreateObject()
{
    return new CDIB;
}

// Returns the class descriptor above.
// 0x00406d00
CRuntimeClass* CDIB::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIB::classCDIB;
}

// Constructor: no header, no pixels yet.
// 0x00406d10
CDIB::CDIB()
{
    m_pBMI = NULL;
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the header and, if they are its own, the pixels.
// 0x00406da0
CDIB::~CDIB()
{
    // vtable reset, SEH frame and trailing ~CObject (0x00406e2b) are
    // compiler-generated.
    if (m_bMyBits && m_pBits != NULL) {
        ::operator delete(m_pBits);     // Ordinal_731
        m_pBits = NULL;
    }
    if (m_pBMI != NULL) {
        ::operator delete(m_pBMI);      // Ordinal_731
        m_pBMI = NULL;
    }
}

// Save / load in an MFC archive: the 0x428-byte header with colour table, then biSizeImage bytes of
// pixels. Not used by Score Kit.
// 0x00406e40
void CDIB::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.Write(m_pBMI, 0x428);
        ar.Write(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        return;
    }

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

// Frees the pixels if this object owns them; afterwards the object no longer owns any. Returns TRUE if
// something was freed.
// 0x00406ef0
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

// Reads an 8-bit .bmp file: the 14-byte file header, then exactly 0x428 bytes taken to be the 40-byte
// info header plus a full 256-entry colour table, then the pixels (file size minus pixel offset).
// REVIEW-QUIRK R-SCO-23: the pixel offset in the file header is never used for seeking; a .bmp with fewer
// than 256 colours stored, or a larger info header, would be read with its pixels shifted. The kit's own
// bitmaps all have the expected layout.
// 0x00406f30
BOOL CDIB::Load(LPCSTR pszFileName)
{
    // The default-constructed CFile / CFileException locals account for the
    // inlined constructor calls (Ordinals 340, 336, 486, 762) and the two
    // destructor calls on each exit path (_dtor_Load_file / _dtor_Load_fexc).
    CFile file;
    CFileException e;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (!e.ReportError()) {
            AfxMessageBox("Failed to open file.", MB_OK, 0);
        }
        return FALSE;
    }

    BITMAPFILEHEADER bfh;
    if (file.Read(&bfh, sizeof(bfh)) != sizeof(bfh)) {
        AfxMessageBox("Failed to read file.", MB_OK, 0);
        return FALSE;
    }
// REVIEW-QUIRK R-SCO-24: on the failure returns below, the half-loaded header stays allocated and the
// old pixels may already be gone; the object is left half-built. Callers delete the CDIB on failure.

    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }

    m_pBMI = (BITMAPINFO*)new BYTE[0x428];
    if (m_pBMI == NULL) {
        return FALSE;
    }

    if (file.Read(m_pBMI, 0x428) != 0x428) {
        AfxMessageBox("Failed to read file.", MB_OK, 0);
        return FALSE;
    }

    if (m_pBMI->bmiHeader.biBitCount != 8) {
        AfxMessageBox("256 colour bit map required.", MB_OK, 0);
        return FALSE;
    }

    UINT size = bfh.bfSize - bfh.bfOffBits;

    // The old pixels are deleted even if they are not this object's own (m_bMyBits FALSE). Load is only
    // used on fresh CDIBs, so this does not happen.
    if (m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }

    m_bMyBits = TRUE;
    m_pBits = new BYTE[size];
    if (m_pBits == NULL) {
        return FALSE;
    }

    if (file.Read(m_pBits, size) != size) {
        AfxMessageBox("Failed to read file", MB_OK, 0);
        return FALSE;
    }

    file.Close();
    return TRUE;
}

// Makes a blank 8-bit bitmap of the given size with the given 256 colours. The width is rounded up to a
// multiple of 4 and stored as the bitmap's width. The pixels are not cleared (Fill does that).
// 0x00407120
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

    // Clear the whole 0x428-byte header block (0x10a DWORDs).
    DWORD* pDst = (DWORD*)m_pBMI;
    for (int i = 0x10a; i != 0; i--) {
        *pDst = 0;
        pDst++;
    }

    m_pBMI->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    m_pBMI->bmiHeader.biWidth = storageWidth;
    m_pBMI->bmiHeader.biHeight = height;
    m_pBMI->bmiHeader.biPlanes = 1;
    m_pBMI->bmiHeader.biBitCount = 8;
    m_pBMI->bmiHeader.biCompression = BI_RGB;
    m_pBMI->bmiHeader.biSizeImage = height * storageWidth;
    // 0xece / 0xec4 = 3790 / 3780 pixels per metre, about 96 dots per inch.
    m_pBMI->bmiHeader.biXPelsPerMeter = 0xece;
    m_pBMI->bmiHeader.biYPelsPerMeter = 0xec4;
    m_pBMI->bmiHeader.biClrUsed = 0;
    m_pBMI->bmiHeader.biClrImportant = 0;

    // Copy the 256 colours (pColors must not be NULL).
    DWORD* pColorDst = (DWORD*)m_pBMI->bmiColors;
    DWORD* pColorSrc = (DWORD*)pColors;
    for (int i = 0x100; i != 0; i--) {
        *pColorDst = *pColorSrc;
        pColorSrc++;
        pColorDst++;
    }

    if (m_pBits != NULL) {
        ::operator delete(m_pBits);
        m_pBits = NULL;
    }

    m_bMyBits = TRUE;
    m_pBits = (BYTE*)::operator new(m_pBMI->bmiHeader.biSizeImage);
    return m_pBits != NULL;
}

// Address of pixel (x, y), y counted from the top. Rows are stored bottom-up, hence (height - y - 1).
// NULL if x or y is too large; negative values are not checked.
// 0x00407220
BYTE* CDIB::GetPixelAddress(int x, int y)
{
    int width = m_pBMI->bmiHeader.biWidth;
    if (x < width) {
        int height = m_pBMI->bmiHeader.biHeight;
        if (y < height) {
            return (BYTE*)(((height - y) - 1) * ((width + 3U) & 0xfffffffc) + (INT_PTR)m_pBits + x);
        }
    }
    return NULL;
}

// The bitmap's rectangle: (0, 0) to (width, height).
// 0x00407260
void CDIB::GetRect(RECT* pRect)
{
    pRect->top = 0;
    pRect->left = 0;
    pRect->bottom = m_pBMI->bmiHeader.biHeight;
    pRect->right = m_pBMI->bmiHeader.biWidth;
}

// Fills every pixel with one colour index, 4 bytes at a time.
// 0x00407290
void CDIB::Fill(BYTE index)
{
    BYTE* p = m_pBits;
    for (UINT count = ((m_pBMI->bmiHeader.biWidth + 3U & 0xfffffffc) * m_pBMI->bmiHeader.biHeight) >> 2; count != 0; count--) {
        *(DWORD*)p = ((DWORD)index << 24) | ((DWORD)index << 16) | ((DWORD)index << 8) | (DWORD)index;
        p += 4;
    }
    // REVIEW-QUIRK R-SCO-25: this "leftover bytes" loop starts its counter at 0, so it never runs. It is not
    // needed anyway, because the row length is always a multiple of 4.
    for (int remainder = 0; remainder != 0; remainder--) {
        *p = index;
        p++;
    }
}
