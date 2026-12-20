// ---- Overview (plain English) ----
// One sprite image, read from a .spr file as part of a CPhasedSprite. Its pixels are stored bottom-up
// with a fixed row length (stride), like a DIB. Draw copies it into a CDIB, either every pixel or skipping
// colour 0 (transparent).
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) sprite (reconstruction; tick 8 scaffold, the reference bodies are refs/sprite/ref.cpp). Class declaration: src/sprite.h.
// Expanded from IMPLEMENT_SERIAL(CSprite, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CSprite*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00402ad0 _GetBaseClass (the static function
// below), 0x00402ae0 / 0x00402af0 the AFX_CLASSINIT initializer (static object 0x0040c64c), 0x00402b80 the scalar deleting
// destructor, the EH funclets 0x00402ac2 (CreateObject: CObject::operator delete 0x00401320), 0x00402b6e / 0x00402c0e (constructor /
// destructor: ~CObject 0x00401300). Also in this span but not CSprite's: the CFileException destructor copies 0x00402e80 / 0x00402f00
// (+ funclets 0x00402ee2 / 0x00402ef7 / 0x00402f4a / 0x00402f5f), inline MFC code emitted out of line for CDIB::Load / CScorePage.
#include <windows.h>
#include <string.h>
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CSprite)
// RE_HOOK(CreateObject, 0x00402a60)
// RE_HOOK(GetRuntimeClass, 0x00402b00)
// RE_HOOK(CSprite, 0x00402b10)
// RE_HOOK(~CSprite, 0x00402ba0)
// RE_HOOK(SerializeBits, 0x00402c20)
// RE_HOOK(GetPixelAddress, 0x00402d20)
// RE_HOOK(Draw, 0x00402d50)

// MFC run-time type info: the base class of CSprite is CObject.
static CRuntimeClass* __stdcall CSprite_GetBaseClass()  // 0x00402ad0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CSprite::classCSprite = {"CSprite", sizeof(CSprite), 0, &CSprite::CreateObject, &CSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSprite(RUNTIME_CLASS(CSprite));  // 0x0040c64c

// MFC factory: a new, empty sprite.
// 0x00402a60
CObject* __stdcall CSprite::CreateObject()
{
    return new CSprite;
}

// Returns the class descriptor above.
// 0x00402b00
CRuntimeClass* CSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSprite::classCSprite;
}

// Constructor: no pixels yet; size fields are set by SerializeBits.
// 0x00402b10
CSprite::CSprite()
{
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels if they belong to this sprite (not when they are part of a shared block).
// 0x00402ba0
CSprite::~CSprite()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Save / load one frame. Layout: int stride, int height (8 raw bytes), WORD width, then height * stride
// pixel bytes. When loading with pBits given, the pixels are read into the caller's block at that place
// (the frame does not own them); with pBits NULL the frame allocates its own.
// 0x00402c20
void CSprite::SerializeBits(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring()) {
        ar.Write(&m_stride, 2 * sizeof(int));

        // inline CArchive::operator<<(WORD)
        WORD wWidth = (WORD)m_width;
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = wWidth;
        ar.m_lpBufCur += sizeof(WORD);

        ar.Write(m_pBits, m_height * m_stride);
        return;
    }

    ar.Read(&m_stride, 2 * sizeof(int));

    // inline CArchive::operator>>(WORD&)
    if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(WORD));
    WORD width = *(WORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += sizeof(WORD);
    m_width = width;

    if (m_pBits != NULL && m_bMyBits)
        delete m_pBits;

    if (pBits == NULL) {
        m_pBits = new BYTE[m_height * m_stride];
        if (m_pBits == NULL)
            return;
        m_bMyBits = TRUE;
    } else {
        m_bMyBits = FALSE;
        m_pBits = pBits;
    }

    ar.Read(m_pBits, m_height * m_stride);
}

// Address of pixel (x, y), y counted from the top (rows are stored bottom-up). NULL if out of range
// (negative values are not checked).
// 0x00402d20
BYTE* CSprite::GetPixelAddress(int x, int y)
{
    if (x >= m_width || y >= m_height)
        return NULL;
    return m_pBits + (m_height - y - 1) * m_stride + x;
}

// Copies the sprite into pDst with its top-left corner at *pPos, optionally limited to the clip rectangle
// pClip. With transparent set, colour 0 pixels are skipped. Both images are walked from their bottom row
// upwards, one row at a time.
// REVIEW-BUG R-SCO-26: without a clip rectangle there is no check that the sprite fits inside pDst. If it
// sticks out at the bottom or right, GetPixelAddress returns NULL (or an address in the wrong row) and the
// copy writes through it. Score Kit's positions are chosen to fit its boards, so this does not happen
// with the original files, but a larger replacement sprite would crash the kit.
// 0x00402d50
void CSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip)
{
    if (pDst == NULL)
        return;

    int srcX = 0;
    int srcY = 0;
    UINT width = m_width;
    int height = m_height;
    int dstX = pPos->x;
    int dstY = pPos->y;

    if (pClip != NULL) {
        dstX = pClip->left;
        dstY = pClip->top;
        srcY = pClip->top - pPos->y;
        width = pClip->right - pClip->left;
        srcX = pClip->left - pPos->x;
        height = pClip->bottom - pClip->top;
    }

    BYTE* src = GetPixelAddress(srcX, height + srcY - 1);
    BYTE* dst = pDst->GetPixelAddress(dstX, dstY + height - 1);
    int srcStride = m_stride;
    // DIB rows are padded to a multiple of 4 bytes.
    UINT dstStride = (pDst->m_pBMI->bmiHeader.biWidth + 3) & ~3;

    if (transparent == 0) {
        while (height != 0) {
            height--;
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
    } else if (height != 0) {
        do {
            height--;
            UINT n = width;
            while (n != 0) {
                n--;
                BYTE c = *src;
                src++;
                if (c != 0)
                    *dst = c;
                dst++;
            }
            src += srcStride - width;
            // Step to the start of the next row: srcStride - width for the source, dstStride - width for the
            // destination (written as a sum that comes out the same).
            dst += (dstStride - srcStride) + (srcStride - width);
        } while (height != 0);
    }
}
