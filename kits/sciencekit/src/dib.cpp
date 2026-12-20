// ---- Overview (plain English) ----
// Loading, creating, saving and addressing 256-colour bitmaps (see dib.h).
// Load reads a .bmp file from disk, Create makes a blank one with a given
// colour table, GetPixelAddress finds the byte of one pixel so pages can draw
// directly into the picture.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") device-independent bitmap (reconstruction; queue 5 DIB, queue groups 4-6 prep
// 2026-12-13). Class declaration: src/dib.h. Generated with refs/dib/ref.cpp from one table by archive/match/port_g5_6.py: Health
// Kit's reference (applets/healthkit refs/dib/ref.cpp, read-only; there Owner's Kit's eleven members verbatim) cut to the ten CDIB
// members this program has (Owner's Kit's minus Save; the same set as Funeral Kit's / Injector's CDIB), bodies verbatim, every address
// re-keyed (archive/match/rekey_g4_6.py); every member identical (masked) to this program's bytes
// (archive/logs/verify-ported-g4-6.log). Expanded from IMPLEMENT_SERIAL(CDIB, CObject, 0) (MFC 4.0, _AFXDLL; no operator>> in this
// program). Compiler-generated, not reconstructed as source: 0x00407bc0 _GetBaseClass (the static function below), 0x00407bd0 /
// 0x00407be0 the AFX_CLASSINIT initializer (static object 0x00416834), 0x00407c70 the scalar deleting destructor, the EH funclets
// 0x00407bb2 (CreateObject: CObject::operator delete 0x00401ab0), 0x00407c61 / 0x00407d1b (constructor / destructor: ~CObject
// 0x00401d10), 0x00407fe5 / 0x00407fed / 0x00407ff5 / 0x00408007 (Load: m_strFileName's ~CString, ~CException 0x004056a0,
// ~CFileException 0x00405a60, ~CFile), and the inline CFileException constructor of Load's local (CException() MFC40 ordinal 336,
// CString() 486, vtable 0x00412798, m_cause = none, m_lOsError = -1, m_strFileName = NULL through operator= 762). The out-of-line
// CObject copies sit in other files (0x00401aa0..0x00401ad0 queue 16's Library line, ~CObject 0x00401d10 queue 7's), the CException /
// CFileException destructor copies 0x004056a0 / 0x00405a60 in queue 23's / queue 24's.
#include <windows.h>
#include <string.h>
#include "dib.h"

// RE_CLASS(CDIB)
// RE_HOOK(CreateObject, 0x00407b50)
// RE_HOOK(GetRuntimeClass, 0x00407bf0)
// RE_HOOK(CDIB, 0x00407c00)
// RE_HOOK(~CDIB, 0x00407c90)
// RE_HOOK(Serialize, 0x00407d30)
// RE_HOOK(FreeBits, 0x00407de0)
// RE_HOOK(Load, 0x00407e20)
// RE_HOOK(Create, 0x00408010)
// RE_HOOK(GetPixelAddress, 0x00408110)
// RE_HOOK(GetRect, 0x00408150)

// MFC run-time type plumbing: CDIB derives from CObject.
static CRuntimeClass* __stdcall CDIB_GetBaseClass()  // 0x00407bc0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CDIB::classCDIB = {"CDIB", sizeof(CDIB), 0, &CDIB::CreateObject, &CDIB_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIB(RUNTIME_CLASS(CDIB));  // 0x00416834

// Lets MFC create an empty CDIB from its class record (SERIAL boilerplate).
// 0x00407b50
CObject* __stdcall CDIB::CreateObject()
{
    return new CDIB;
}

// Returns the run-time class record (MFC boilerplate).
// 0x00407bf0
CRuntimeClass* CDIB::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIB::classCDIB;
}

// Constructor: no header or pixels yet; any pixels allocated later are ours.
// 0x00407c00
CDIB::CDIB()
{
    m_pBMI = NULL;
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels (only if this object allocated them) and the header.
// 0x00407c90
CDIB::~CDIB()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
    // Note: m_pBMI and m_pBits were allocated as arrays (new BYTE[]) but are freed
    // with plain delete; harmless for bytes with this compiler.
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
}

// Saves the picture to / restores it from an MFC archive: first the 0x428-byte
// header + colour table (40 + 256*4), then biSizeImage bytes of pixels.
// 0x00407d30
void CDIB::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        ar.Write(m_pBMI, 0x428);
        ar.Write(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        return;
    }

    if (m_pBMI != NULL)
        delete[] (BYTE*)m_pBMI;

    m_pBMI = (BITMAPINFO*)new BYTE[0x428];
    if (m_pBMI != NULL)
    {
        ar.Read(m_pBMI, 0x428);

        if (m_pBits != NULL && m_bMyBits)
            delete[] m_pBits;

        m_pBits = new BYTE[m_pBMI->bmiHeader.biSizeImage];
        if (m_pBits != NULL)
        {
            m_bMyBits = TRUE;
            ar.Read(m_pBits, m_pBMI->bmiHeader.biSizeImage);
        }
    }
}

// Frees the pixel memory if this object owns it. Returns FALSE if there was
// nothing of ours to free. Used when the pixels are moved into a DIB section.
// 0x00407de0
BOOL CDIB::FreeBits()
{
    // Layout (src/dib.h, packed): m_pBMI +0x4, m_pBits +0x8 (BYTE*), m_bMyBits +0xc (BOOL)
    if (m_bMyBits == FALSE || m_pBits == NULL) {   // this+0xc tested first, then this+0x8
        return FALSE;
    }
    delete m_pBits;          // scalar delete of BYTE*: plain call to operator_delete_731 (0x00410b2a)
    m_pBits = NULL;          // this+0x8
    m_bMyBits = FALSE;       // this+0xc
    return TRUE;
}

// Reads a 256-colour .bmp file. Shows a message box and returns FALSE if the
// file cannot be opened or read, or is not 8 bits per pixel.
// REVIEW-QUIRK R-SCI-05: the file layout is assumed rather than read: the
// 0x428 bytes after the 14-byte file header are taken as a 40-byte header plus
// a full 256-colour table, and the pixels are read straight after them instead
// of from bfOffBits. A .bmp with a smaller colour table or a bigger header would
// load garbled. The game's own .bmp files all have the assumed layout.
// 0x00407e20
BOOL CDIB::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException fexc;
    BITMAPFILEHEADER bfh;
    LPCSTR pszText;
    int nRead;
    UINT nSize;
    UINT nGot;
    BOOL bResult;

    if (file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &fexc) == 0) {
        // ReportError shows MFC's own message for the open failure; only if it could
        // not, the generic text is shown instead.
        if (fexc.ReportError(0, 0) == 0) {
            pszText = "Failed to open file.";
            goto showMessage;
        }
    }
    else {
        nRead = file.Read(&bfh, sizeof(BITMAPFILEHEADER));
        if (nRead == sizeof(BITMAPFILEHEADER)) {
            if (m_pBMI != NULL) {
                delete m_pBMI;
                m_pBMI = NULL;
            }
            m_pBMI = (BITMAPINFO*)new BYTE[0x428];
            if (m_pBMI == NULL) goto fail;
            nRead = file.Read(m_pBMI, 0x428);
            if (nRead == 0x428) {
                if (m_pBMI->bmiHeader.biBitCount == 8) {
                    // Pixel data size = file size minus the offset where the pixels start.
                    nSize = bfh.bfSize - bfh.bfOffBits;
                    // The old pixels are deleted without looking at m_bMyBits; harmless in this
                    // program, because Load is only ever called on a brand-new CDIB.
                    if (m_pBits != NULL) {
                        delete m_pBits;
                        m_pBits = NULL;
                    }
                    m_bMyBits = TRUE;
                    m_pBits = new BYTE[nSize];
                    if (m_pBits == NULL) goto fail;
                    nGot = file.Read(m_pBits, nSize);
                    if (nGot == nSize) {
                        file.Close();
                        bResult = TRUE;
                        goto done;
                    }
                    pszText = "Failed to read file";
                }
                else {
                    pszText = "256 colour bit map required.";
                }
            }
            else {
                pszText = "Failed to read file.";
            }
        }
        else {
            pszText = "Failed to read file.";
        }
showMessage:
        AfxMessageBox(pszText, 0, 0);
    }
fail:
    bResult = FALSE;
done:
    return bResult;
}

// Makes a blank picture of the given size with the given 256-colour table.
// The width is rounded up to a multiple of 4 (stored as the picture width too,
// so the picture becomes slightly wider). Pixel contents are left undefined.
// 0x00408010
BOOL CDIB::Create(int width, int height, RGBQUAD* pColors)
{
    DWORD stride = (width + 3U) & 0xfffffffc;

    if (m_pBMI != NULL) {
        operator delete((void*)m_pBMI);
        m_pBMI = NULL;
    }

    m_pBMI = (BITMAPINFO*)operator new(0x428);
    if (m_pBMI == NULL) {
        return FALSE;
    }

    // 0x10a DWORDs = 0x428 bytes: clear header and colour table.
    DWORD* pDword = (DWORD*)m_pBMI;
    for (int n = 0x10a; n != 0; n--) {
        *pDword = 0;
        pDword++;
    }

    // 0x28 = 40, the size of BITMAPINFOHEADER.
    m_pBMI->bmiHeader.biSize = 0x28;
    m_pBMI->bmiHeader.biWidth = stride;
    m_pBMI->bmiHeader.biHeight = height;
    m_pBMI->bmiHeader.biPlanes = 1;
    m_pBMI->bmiHeader.biBitCount = 8;
    m_pBMI->bmiHeader.biCompression = 0;
    m_pBMI->bmiHeader.biSizeImage = height * stride;
    // About 96 dots per inch, expressed in pixels per metre (3790 / 3780).
    m_pBMI->bmiHeader.biXPelsPerMeter = 0xece;
    m_pBMI->bmiHeader.biYPelsPerMeter = 0xec4;
    m_pBMI->bmiHeader.biClrUsed = 0;
    m_pBMI->bmiHeader.biClrImportant = 0;

    pDword = (DWORD*)m_pBMI->bmiColors;
    DWORD* pSrc = (DWORD*)pColors;
    for (int n = 0x100; n != 0; n--) {
        *pDword = *pSrc;
        pSrc++;
        pDword++;
    }

    if (m_pBits != NULL) {
        operator delete((void*)m_pBits);
        m_pBits = NULL;
    }

    m_bMyBits = TRUE;
    m_pBits = (BYTE*)operator new(m_pBMI->bmiHeader.biSizeImage);
    return m_pBits != NULL;
}

// Returns the address of the byte for pixel (x, y), with y counted from the
// top. Because rows are stored bottom-up, row y is at (height - 1 - y). NULL
// if x or y is too big.
// REVIEW-BUG R-SCI-06: negative x or y are not rejected, so they produce an
// address outside the pixel buffer. The scanner page only passes positions it
// computed itself, so this does not happen in practice.
// 0x00408110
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

// Fills *pRect with the picture's size, (0,0)-(width,height).
// 0x00408150
void CDIB::GetRect(RECT* pRect)
{
    pRect->top = 0;
    pRect->left = 0;
    pRect->bottom = m_pBMI->bmiHeader.biHeight;
    pRect->right = m_pBMI->bmiHeader.biWidth;
}
