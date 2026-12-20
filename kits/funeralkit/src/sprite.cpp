// ---- Overview (plain English) ----
// The sprite: archive / load the pixels and paste them into a bitmap. Archive layout: stride and height as
// two 4-byte ints, width as a WORD, then height * stride pixel bytes.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") sprite (reconstruction; ticks 1-4 scaffold (queue 2), ported from applets/injector; the reference bodies are refs/sprite/ref.cpp). Class declaration: src/sprite.h.
// Expanded from IMPLEMENT_SERIAL(CSprite, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CSprite*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00406450 _GetBaseClass (the static function
// below), 0x00406460 / 0x00406470 the AFX_CLASSINIT initializer (static object 0x0041171c), 0x00406500 the scalar deleting
// destructor, the EH funclets 0x00406442 (CreateObject: CObject::operator delete 0x00401670), 0x004064ee / 0x0040658e (constructor /
// destructor: ~CObject 0x00401650). Load's EH funclets 0x00406876 / 0x0040687e / 0x00406886 / 0x00406898 (m_strFileName's
// ~CString, ~CException 0x004016a0, ~CFileException 0x004017e0, ~CFile) and the inline CFileException constructor of its local (as in
// CDIB::Load). The inline CException / CFileException copies are at the end of Funeral Kit's CDIB file (0x004016a0..).
#include <windows.h>
#include <string.h>
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CSprite)
// RE_HOOK(CreateObject, 0x004063e0)
// RE_HOOK(GetRuntimeClass, 0x00406480)
// RE_HOOK(CSprite, 0x00406490)
// RE_HOOK(~CSprite, 0x00406520)
// RE_HOOK(SerializeBits, 0x004065a0)
// RE_HOOK(Load, 0x004066a0)
// RE_HOOK(GetPixelAddress, 0x004068a0)
// RE_HOOK(Draw, 0x004068d0)

// MFC run-time type information (serialisable, schema 0).
static CRuntimeClass* __stdcall CSprite_GetBaseClass()  // 0x00406450
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CSprite::classCSprite = {"CSprite", sizeof(CSprite), 0, &CSprite::CreateObject, &CSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSprite(RUNTIME_CLASS(CSprite));  // 0x0041171c

// MFC factory function: makes an empty sprite.
// 0x004063e0
CObject* __stdcall CSprite::CreateObject()
{
    return new CSprite;
}

// Returns the run-time class record ("CSprite").
// 0x00406480
CRuntimeClass* CSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSprite::classCSprite;
}

// Constructor: no pixels yet; any allocated later are its own.
// 0x00406490
CSprite::CSprite()
{
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels if it owns them.
// 0x00406520
CSprite::~CSprite()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Writes or reads the sprite (layout in the overview). When reading, pBits may supply memory for the pixels;
// otherwise the sprite allocates its own.
// 0x004065a0
void CSprite::SerializeBits(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring())
    {
        ar.Write(&m_stride, 2 * sizeof(int));

        // inlined "ar << (WORD)width": flush the buffer if fewer than 2 bytes are free, then store
        WORD w = (WORD)m_width;
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = w;
        ar.m_lpBufCur += sizeof(WORD);

        ar.Write(m_pBits, m_height * m_stride);
        return;
    }

    // m_stride and m_height are adjacent members: read both at once. The sizes are trusted as they come.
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

// Loads an 8-bit .bmp file (same assumptions as CDIB::Load, see R-FUN-26): the colour table is read and
// thrown away; only the pixels are kept.
// 0x004066a0
BOOL CSprite::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    BITMAPFILEHEADER bfh;
    BITMAPINFOHEADER bih;
    RGBQUAD colors[256];
    UINT size;
    LPCSTR pszText;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (e.ReportError()) {
            goto fail;
        }
        pszText = "Failed to open file.";
        goto message;
    }

    if (file.Read(&bfh, sizeof(bfh)) != sizeof(bfh)) {
        pszText = "Failed to read file.";
        goto message;
    }

    if (file.Read(&bih, sizeof(bih)) != sizeof(bih)) {
        pszText = "Failed to read file.";
        goto message;
    }

    if (bih.biBitCount != 8) {
        pszText = "256 colour bit map required.";
        goto message;
    }

    m_width = bih.biWidth;
    m_height = bih.biHeight;
    m_stride = (bih.biWidth + 3) & ~3;

    if (file.Read(colors, sizeof(colors)) != sizeof(colors)) {
        pszText = "Failed to read file.";
        goto message;
    }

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
        pszText = "Failed to read file";
        goto message;
    }

    file.Close();
    return TRUE;

message:
    AfxMessageBox(pszText, MB_OK, 0);
fail:
    return FALSE;
}

// Address of pixel (x, y), y counted from the top. NULL if x or y is past the right / bottom edge.
// 0x004068a0
BYTE* CSprite::GetPixelAddress(int x, int y)
{
    if (x >= m_width || y >= m_height)
        return NULL;
    return m_pBits + (m_height - y - 1) * m_stride + x;
}

// Pastes the sprite into pDst with its top-left at *pPos. With pClip, only that rectangle (in pDst coordinates)
// is copied. transparent = TRUE skips colour-0 pixels.
// 0x004068d0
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

    // REVIEW-BUG R-FUN-15: nothing is clipped. The rectangle is not checked against the sprite or the target
    // bitmap, and the NULL that GetPixelAddress returns for an out-of-range row is used as is: a sprite that is
    // partly outside the target, or a clip rectangle bigger than the sprite, crashes or writes past the bitmap
    // (negative coordinates are not caught at all). The callers rely on hard-coded sizes that match the shipped
    // pictures (see R-FUN-14 in photopage.cpp for one that does not quite).
    BYTE* src = GetPixelAddress(srcX, srcY + height - 1);
    BYTE* dst = pDst->GetPixelAddress(dstX, dstY + height - 1);
    int stride = m_stride;
    unsigned int dstStride = (pDst->m_pBMI->bmiHeader.biWidth + 3) & 0xfffffffc;

    if (transparent == 0) {
        // Rows go from the bottom one (lowest address) upwards: each step adds one row stride.
        while (height != 0) {
            height--;
            BYTE* s = src;
            BYTE* d = dst;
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
            dst += (dstStride - stride) + (stride - width);
        } while (height != 0);
        return;
    }
}
