// ---- Overview (plain English) ----
// One sprite frame (see sprite.h): reading / writing its pixels from a sprite
// file and copying it into a destination bitmap.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") sprite (reconstruction; queue 6 Sprite, queue groups 4-6 prep 2026-12-13). Class
// declaration: src/sprite.h. Generated with refs/sprite/ref.cpp from one table by archive/match/port_g5_6.py: Health Kit's reference
// (applets/healthkit refs/sprite/ref.cpp, read-only; there Owner's Kit's members verbatim) cut to the seven CSprite members this
// program has (the same set as Score Kit's CSprite; no Load / LoadFile / LoadSerialized / operator>> / NEW members here), bodies
// verbatim, every address re-keyed (archive/match/rekey_g4_6.py); every member identical (masked) to this program's bytes
// (archive/logs/verify-ported-g4-6.log). Expanded from IMPLEMENT_SERIAL(CSprite, CObject, 0) (MFC 4.0, _AFXDLL; no operator>> in this
// program). Compiler-generated, not reconstructed as source: 0x00408e90 _GetBaseClass (the static function below), 0x00408ea0 /
// 0x00408eb0 the AFX_CLASSINIT initializer (static object 0x00416840), 0x00408f40 the scalar deleting destructor, the EH funclets
// 0x00408e82 (CreateObject: CObject::operator delete 0x00401ab0), 0x00408f2e / 0x00408fce (constructor / destructor: ~CObject
// 0x00401d10).
#include <windows.h>
#include <string.h>
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CSprite)
// RE_HOOK(CreateObject, 0x00408e20)
// RE_HOOK(GetRuntimeClass, 0x00408ec0)
// RE_HOOK(CSprite, 0x00408ed0)
// RE_HOOK(~CSprite, 0x00408f60)
// RE_HOOK(SerializeBits, 0x00408fe0)
// RE_HOOK(GetPixelAddress, 0x004090e0)
// RE_HOOK(Draw, 0x00409110)

// MFC run-time type plumbing: the base class is CObject.
static CRuntimeClass* __stdcall CSprite_GetBaseClass()  // 0x00408e90
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CSprite::classCSprite = {"CSprite", sizeof(CSprite), 0, &CSprite::CreateObject, &CSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSprite(RUNTIME_CLASS(CSprite));  // 0x00416840

// Lets MFC create a CSprite from its class record (SERIAL boilerplate).
// 0x00408e20
CObject* __stdcall CSprite::CreateObject()
{
    return new CSprite;
}

// Returns the run-time class record (MFC boilerplate).
// 0x00408ec0
CRuntimeClass* CSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSprite::classCSprite;
}

// Constructor: no pixels yet.
// 0x00408ed0
CSprite::CSprite()
{
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels only if this frame allocated them itself.
// 0x00408f60
CSprite::~CSprite()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Writes or reads one frame in a sprite file. Layout: row stride and height
// (two 4-byte ints), width (2 bytes), then stride * height pixel bytes. When
// loading, pBits (if given) is where in the caller's shared block to put the
// pixels; otherwise the frame allocates its own.
// 0x00408fe0
void CSprite::SerializeBits(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring())
    {
        ar.Write(&m_stride, 2 * sizeof(int));

        // The width is written straight into the archive buffer (an inlined
        // "ar << WORD"): flush first if fewer than 2 bytes are free.
        WORD w = (WORD)m_width;
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = w;
        ar.m_lpBufCur += sizeof(WORD);

        ar.Write(m_pBits, m_height * m_stride);
        return;
    }

    ar.Read(&m_stride, 2 * sizeof(int));

    // Inlined "ar >> WORD": refill the buffer if fewer than 2 bytes are left.
    if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(WORD));
    WORD width = *(WORD*)ar.m_lpBufCur;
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

// Address of pixel (x, y), y counted from the top (rows are stored bottom-up).
// NULL if x or y is too large; negative values are not checked.
// 0x004090e0
BYTE* CSprite::GetPixelAddress(int x, int y)
{
    if (x < m_width) {
        if (y < m_height) {
            return m_pBits + (m_height - y - 1) * m_stride + x;
        }
    }
    return NULL;
}

// Copies this frame into the bitmap pDst with its top-left corner at *pPos.
// pClip (if given) limits the copy to that rectangle of pDst. With
// "transparent" set, pixels of colour 0 are skipped so the background shows.
// REVIEW-BUG R-SCI-09: nothing checks that the frame (or pClip) lies inside
// pDst. A position partly outside it makes GetPixelAddress return NULL or an
// out-of-range address, and the copy then writes outside the bitmap. The
// pages only draw at fixed positions that fit, so it does not happen there.
// 0x00409110
void CSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip)
{
    if (pDst != NULL) {
        int srcX = 0;
        int srcY = 0;
        UINT width = m_width;
        int dstX = pPos->x;
        int dstY = pPos->y;
        int height = m_height;

        if (pClip != NULL) {
            dstX = pClip->left;
            dstY = pClip->top;
            srcY = pClip->top - pPos->y;
            width = pClip->right - dstX;
            srcX = dstX - pPos->x;
            height = pClip->bottom - pClip->top;
        }

        // Start at the lowest row of the area: because rows are stored bottom-up it is
        // the first in memory, and adding the stride then moves one row up.
        BYTE* src = GetPixelAddress(srcX, height + srcY - 1);
        BYTE* dst = pDst->GetPixelAddress(dstX, dstY + height - 1);
        int srcStride = m_stride;
        // Destination row length, padded to a multiple of 4 bytes.
        UINT dstStride = (pDst->m_pBMI->bmiHeader.biWidth + 3) & ~3;

        if (transparent == 0) {
            while (height != 0) {
                height--;
                BYTE* s = src;
                BYTE* d = dst;
                // Opaque copy: 4 bytes at a time, then the 0-3 leftover bytes.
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
        // Transparent copy: byte by byte, skipping colour 0.
        } else if (height != 0) {
            do {
                height--;
                UINT n = width;
                while (n != 0) {
                    n--;
                    BYTE c = *src;
                    src++;
                    if (c != 0) {
                        *dst = c;
                    }
                    dst++;
                }
                src += srcStride - width;
                // Steps to the start of the next row: (dstStride - width) in the end.
                dst += (dstStride - srcStride) + (srcStride - width);
            } while (height != 0);
            return;
        }
    }
    return;
}
