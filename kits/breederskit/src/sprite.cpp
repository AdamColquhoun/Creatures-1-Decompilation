// ---- Overview (plain English) ----
// Bodies of CSprite: loading an 8-bit picture from .bmp or .spr, finding pixels, and blitting the
// picture into a CDIB (straight copy, or skipping colour-0 pixels for transparency). Rows are stored
// bottom-up and padded to 4 bytes, like a .bmp file.
//
// BreedersKit.exe CSprite source reconstruction. CSprite::Load reads the applet BMP format, while LoadFile dispatches .bmp and .spr.
// IMPLEMENT_SERIAL(CSprite, CObject, 0) and the compiler-generated helpers / EH funclets are documented in the library index.
#include <windows.h>
#include <string.h>
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CSprite)
// RE_HOOK(CreateObject, 0x0040ba10)
// RE_HOOK(GetRuntimeClass, 0x0040bab0)
// RE_HOOK(CSprite, 0x0040bac0)
// RE_HOOK(~CSprite, 0x0040bb50)
// RE_HOOK(SerializeBits, 0x0040bbd0)
// RE_HOOK(LoadFile, 0x0040bcd0)
// RE_HOOK(Load, 0x0040bd80)
// RE_HOOK(LoadSerialized, 0x0040bf80)
// RE_HOOK(GetPixelAddress, 0x0040c0d0)
// RE_HOOK(Draw, 0x0040c100)
// RE_HOOK(ParseNumber, 0x0040c230)

// Runtime-type plumbing: the parent class is CObject.
static CRuntimeClass* __stdcall CSprite_GetBaseClass()  // 0x0040ba80
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CSprite::classCSprite = {"CSprite", sizeof(CSprite), 0, &CSprite::CreateObject, &CSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSprite(RUNTIME_CLASS(CSprite));  // 0x0040baa0

// Builds an empty sprite (MFC dynamic creation).
// 0x0040ba10
CObject* __stdcall CSprite::CreateObject()
{
    return new CSprite;
}

// MFC boilerplate: runtime type record.
// 0x0040bab0
CRuntimeClass* CSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSprite::classCSprite;
}

// Constructor: no pixels yet; future pixels will be our own.
// 0x0040bac0
CSprite::CSprite()
{
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels if we own them.
// 0x0040bb50
CSprite::~CSprite()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Saves or loads the sprite in the ".spr" layout: row stride and height (two 4-byte ints), width
// (2 bytes), then height x stride pixel bytes. When loading, pBits may supply memory to read the pixels
// into (shared, not freed by us); otherwise a new block is allocated.
// 0x0040bbd0
void CSprite::SerializeBits(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring())
    {
        ar.Write(&m_stride, 2 * sizeof(int));

        // The WORD is written straight into the archive buffer (what MFC's "ar << w" expands to).
        WORD w = (WORD)m_width;
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = w;
        ar.m_lpBufCur += sizeof(WORD);

        ar.Write(m_pBits, m_height * m_stride);
        return;
    }

    ar.Read(&m_stride, 2 * sizeof(int));

    WORD width;
    if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(WORD));
    width = *(WORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += sizeof(WORD);
    m_width = width;

    if (m_pBits != NULL && m_bMyBits)
        delete m_pBits;

    if (pBits != NULL)
    {
        m_bMyBits = FALSE;
        m_pBits = pBits;
    }
    else
    {
        m_pBits = new BYTE[m_height * m_stride];
        if (m_pBits == NULL)
            return;
        m_bMyBits = TRUE;
    }

    ar.Read(m_pBits, m_height * m_stride);
}

// Loads by file extension: ".bmp" or ".spr" (lower case only; anything else fails).
// 0x0040bcd0
BOOL CSprite::LoadFile(LPCSTR pszFileName)
{
    LPCSTR extension = strrchr(pszFileName, '.');
    if (extension == NULL) {
        return FALSE;
    }
    // REVIEW-QUIRK R-BRK-17: the extension test is case-sensitive, so "PICTURE.BMP" is rejected even though
    // Windows file names are not case-sensitive.
    if (strcmp(extension, ".bmp") == 0) {
        return Load(pszFileName);
    }
    if (strcmp(extension, ".spr") == 0) {
        return LoadSerialized(pszFileName);
    }
    return FALSE;
}

// Loads an 8-bit .bmp: headers, the 256-colour table (read and thrown away: the kit uses one shared
// palette), then the pixel rows. Same assumptions as CDIB::Load (full palette right after the header).
// 0x0040bd80
BOOL CSprite::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    BITMAPFILEHEADER bfh;
    BITMAPINFOHEADER bih;
    RGBQUAD colors[256];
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
    if (file.Read(&bih, sizeof(bih)) != sizeof(bih)) {
        lpszText = "Failed to read file.";
        goto message;
    }
    if (bih.biBitCount != 8) {
        lpszText = "256 colour bit map required.";
        goto message;
    }

    m_width = bih.biWidth;
    m_height = bih.biHeight;
    m_stride = (bih.biWidth + 3) & ~3;
    if (file.Read(colors, sizeof(colors)) != sizeof(colors)) {
        lpszText = "Failed to read file.";
        goto message;
    }

    // The pixel byte count is taken from the file header rather than computed from width x height.
    size = bfh.bfSize - bfh.bfOffBits;
    if (m_pBits != NULL && m_bMyBits) {
        delete m_pBits;
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;
    m_pBits = new BYTE[size];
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

// Loads a ".spr" file (an MFC archive holding one sprite, see SerializeBits).
// 0x0040bf80
BOOL CSprite::LoadSerialized(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (e.ReportError()) {
            return FALSE;
        }
        AfxMessageBox("Failed to open file.", MB_OK, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    // REVIEW-QUIRK R-BRK-18: always returns TRUE once the file opens. A truncated .spr makes the archive
    // throw an MFC exception (not caught here) rather than return FALSE, and the size fields read from
    // the file are trusted without any sanity check.
    SerializeBits(ar, NULL);
    ar.Flush();
    file.Close();
    return TRUE;
}

// Address of pixel (x, y), y counted from the top. NULL past the right / bottom edge (negative values
// are not checked).
// 0x0040c0d0
BYTE* CSprite::GetPixelAddress(int x, int y)
{
    if (x >= m_width || y >= m_height)
        return NULL;
    return m_pBits + (m_height - y - 1) * m_stride + x;
}

// Copies the sprite into pDst with its top-left corner at *pPos. With pClip, only the part inside that
// rectangle (in pDst coordinates) is copied. transparent = TRUE skips pixels of colour 0, so the
// background shows through. Works from the bottom row upwards (lowest address first).
// 0x0040c100
void CSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip)
{
    if (pDst == NULL)
        return;

    int srcX = 0;
    int srcY = 0;
    unsigned int width = m_width;
    int height = m_height;
    int dstX = pPos->x;
    int dstY = pPos->y;

    if (pClip != NULL) {
        dstX = pClip->left;
        dstY = pClip->top;
        srcY = pClip->top - pPos->y;
        width = pClip->right - dstX;
        srcX = dstX - pPos->x;
        height = pClip->bottom - pClip->top;
    }

    // REVIEW-BUG R-BRK-19: nothing checks that the sprite (or the clip rectangle) lies inside both images.
    // Without pClip, a sprite placed partly past pDst's right or bottom edge makes GetPixelAddress return
    // NULL (crash), and past the left/top edge, or a clip rectangle larger than the sprite, reads or writes
    // outside the pixel buffers.
    BYTE* src = GetPixelAddress(srcX, srcY + height - 1);
    BYTE* dst = pDst->GetPixelAddress(dstX, dstY + height - 1);
    int stride = m_stride;
    unsigned int dstStride = (pDst->m_pBMI->bmiHeader.biWidth + 3) & 0xfffffffc;

    if (transparent == 0) {
        while (height != 0) {
            height--;
            BYTE* s = src;
            BYTE* d = dst;
            // Opaque copy: 4 bytes at a time, then the 0..3 leftover bytes.
            for (unsigned int n = width >> 2; n != 0; n--) {
                *(DWORD*)d = *(DWORD*)s;
                s += 4;
                d += 4;
            }
            for (unsigned int n = width & 3; n != 0; n--) {
                *d = *s;
                s++;
                d++;
            }
            src += stride;
            dst += dstStride;
        }
    } else if (height != 0) {
        do {
            height--;
            unsigned int n = width;
            while (n != 0) {
                n--;
                BYTE c = *src;
                src++;
                if (c != 0)
                    *dst = c;
                dst++;
            }
            src += stride - width;
            // i.e. dst moves on by dstStride - width: to the start of the same columns one row up.
            dst += (dstStride - stride) + (stride - width);
        } while (height != 0);
        return;
    }
}

// Reads the decimal digits at the start of psz (no sign) and returns the number; *length gets the
// count of digits read. Used to parse numbers out of the game's text replies.
// 0x0040c230
int __cdecl ParseNumber(LPCSTR psz, int* length)
{
    int value = 0;
    LPCSTR p = psz;
    while (*p >= '0' && *p <= '9') {
        value = value * 10 + (*p - '0');
        ++p;
    }
    *length = (int)(p - psz);
    return value;
}
