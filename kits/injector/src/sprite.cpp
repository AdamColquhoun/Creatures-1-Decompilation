// ---- Overview (plain English) ----
// CSprite: a small 8-bit (256-colour) picture that can be drawn into a larger CDIB, either opaque or
// with colour 0 treated as transparent. In the Injector it holds each object's picture (read from the
// .cob file by SerializeBits) and the empty canvas Alima.bmp (read by Load). Rows are stored bottom-up,
// the way Windows DIBs are, each padded to a multiple of 4 bytes (the stride).
// Injector.exe (Creatures 1 applet "Object Injector") sprite (reconstruction; queue 9 scaffold, the reference bodies are refs/sprite/ref.cpp). Class declaration: src/sprite.h.
// Expanded from IMPLEMENT_SERIAL(CSprite, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CSprite*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x004045c0 _GetBaseClass (the static function
// below), 0x004045d0 / 0x004045e0 the AFX_CLASSINIT initializer (static object 0x0040e6cc), 0x00404670 the scalar deleting
// destructor, the EH funclets 0x004045b2 (CreateObject: CObject::operator delete 0x00401360), 0x0040465e / 0x004046fe (constructor /
// destructor: ~CObject 0x00401340). Load's EH funclets 0x004049e6 / 0x004049ee / 0x004049f6 / 0x00404a08 (m_strFileName's
// ~CString, ~CException 0x00403620, ~CFileException 0x00403920, ~CFile) and the inline CFileException constructor of its local (as in
// CDIB::Load). Score Kit's CFileException copies (its CSprite span) are in Injector's CObjectInjectorDlg file.
#include <windows.h>
#include <string.h>
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CSprite)
// RE_HOOK(CreateObject, 0x00404550)
// RE_HOOK(GetRuntimeClass, 0x004045f0)
// RE_HOOK(CSprite, 0x00404600)
// RE_HOOK(~CSprite, 0x00404690)
// RE_HOOK(SerializeBits, 0x00404710)
// RE_HOOK(Load, 0x00404810)
// RE_HOOK(GetPixelAddress, 0x00404a10)
// RE_HOOK(Draw, 0x00404a40)

// MFC plumbing (IMPLEMENT_SERIAL): base class and run-time class record, schema 0.
static CRuntimeClass* __stdcall CSprite_GetBaseClass()  // 0x004045c0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CSprite::classCSprite = {"CSprite", sizeof(CSprite), 0, &CSprite::CreateObject, &CSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSprite(RUNTIME_CLASS(CSprite));  // 0x0040e6cc

// Factory function used by MFC's run-time class system.
// 0x00404550
CObject* __stdcall CSprite::CreateObject()
{
    return new CSprite;
}

// MFC run-time type information: says "I am a CSprite".
// 0x004045f0
CRuntimeClass* CSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSprite::classCSprite;
}

// Constructor: no pixels yet (the size fields are left unset until a load).
// 0x00404600
CSprite::CSprite()
{
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Destructor: frees the pixels if this sprite owns them.
// 0x00404690
CSprite::~CSprite()
{
    if (m_bMyBits && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Writes or reads the picture in a .cob file: stride and height as two raw 32-bit ints, the width as
// a WORD, then height * stride bytes of pixel rows. When loading, pBits may supply the memory (used by
// CPhasedSprite's frames); otherwise the sprite allocates its own.
// 0x00404710
void CSprite::SerializeBits(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring())
    {
        ar.Write(&m_stride, 2 * sizeof(int));

        WORD width = (WORD)m_width;
        if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = width;
        ar.m_lpBufCur += 2;

        ar.Write(m_pBits, m_height * m_stride);
        return;
    }

    // reads m_stride and m_height in one go (they are adjacent members)
    ar.Read(&m_stride, 2 * sizeof(int));

    if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
        ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 2);
    WORD width = *(WORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 2;
    m_width = width;

    if (m_pBits != NULL && m_bMyBits)
        delete m_pBits;

    if (pBits == NULL)
    {
        // REVIEW-QUIRK R-INJ-35: the size comes straight from the file and is not checked against anything
        // (nor the width against the stride). A damaged file gives a huge allocation or a picture that Draw
        // reads past. If the allocation fails the pixel bytes are not read, so the rest of the file is
        // misread (MFC's new normally throws instead).
        m_pBits = new BYTE[m_height * m_stride];
        if (m_pBits == NULL)
            return;
        m_bMyBits = TRUE;
    }
    else
    {
        m_bMyBits = FALSE;
        m_pBits = pBits;
    }

    ar.Read(m_pBits, m_height * m_stride);
}

// Loads an uncompressed 256-colour .bmp file as the sprite (the Injector's canvas background).
// 0x00404810
BOOL CSprite::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (!e.ReportError())
            AfxMessageBox("Failed to open file.", MB_OK, 0);
        return FALSE;
    }

    BITMAPFILEHEADER bfh;
    if (file.Read(&bfh, sizeof(bfh)) != sizeof(bfh)) {
        AfxMessageBox("Failed to read file.", MB_OK, 0);
        return FALSE;
    }

    BITMAPINFOHEADER bih;
    if (file.Read(&bih, sizeof(bih)) != sizeof(bih)) {
        AfxMessageBox("Failed to read file.", MB_OK, 0);
        return FALSE;
    }

    if (bih.biBitCount != 8) {
        AfxMessageBox("256 colour bit map required.", MB_OK, 0);
        return FALSE;
    }

    m_width = bih.biWidth;
    m_height = bih.biHeight;
    // round the width up to a multiple of 4: the DWORD-aligned row length of a DIB
    m_stride = (bih.biWidth + 3) & ~3;

    // REVIEW-QUIRK R-INJ-27: like CDIB::Load, this assumes the file has exactly 256 palette entries right
    // after the header and the pixels right after those (bfOffBits is never used), sizes the pixel block
    // from bfSize - bfOffBits rather than from width x height, and ignores top-down (negative height)
    // bitmaps. Fine for the game's own files; another .bmp may come out garbled or be read past its end.
    RGBQUAD colors[256];
    if (file.Read(colors, sizeof(colors)) != sizeof(colors)) {
        AfxMessageBox("Failed to read file.", MB_OK, 0);
        return FALSE;
    }

    UINT size = bfh.bfSize - bfh.bfOffBits;

    if (m_pBits != NULL && m_bMyBits) {
        delete m_pBits;
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;
    m_pBits = new BYTE[size];
    if (m_pBits == NULL)
        return FALSE;

    if (file.Read(m_pBits, size) != size) {
        AfxMessageBox("Failed to read file", MB_OK, 0);
        return FALSE;
    }

    file.Close();
    return TRUE;
}

// Address of pixel (x, y) with y counted from the TOP (rows are stored bottom-up). NULL when x or y is
// too large; negative values are not checked.
// 0x00404a10
BYTE* CSprite::GetPixelAddress(int x, int y)
{
    if (x < m_width) {
        if (y < m_height) {
            return m_pBits + (m_height - y - 1) * m_stride + x;
        }
    }
    return NULL;
}

// Draws the sprite into pDst with its top-left corner at *pPos. With pClip only the part inside that
// rectangle (in pDst coordinates) is drawn. transparent: pixels of colour 0 are skipped.
// 0x00404a40
void CSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip)
{
    if (pDst == NULL) {
        return;
    }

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

    // Start at the BOTTOM row of the area (the lowest address, rows are stored bottom-up) and walk up
    // through memory, row by row.
    BYTE* src = GetPixelAddress(srcX, height + srcY - 1);
    // (R-INJ-23: no clipping against pDst. If the sprite reaches below the destination's last row this is
    // NULL and the loops write through it; if it is too wide, each row spills into the next.)
    BYTE* dst = pDst->GetPixelAddress(dstX, dstY + height - 1);
    int srcStride = m_stride;
    UINT dstStride = (pDst->m_pBMI->bmiHeader.biWidth + 3) & ~3;

    if (transparent == 0) {
        while (height != 0) {
            height--;
            BYTE* s = src;
            BYTE* d = dst;
            // opaque copy: 4 bytes at a time, then the 0..3 left over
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
                if (c != 0) {
                    *dst = c;
                }
                dst++;
            }
            // next row up: skip the rest of this row (stride minus what was drawn)
            src += srcStride - width;
            dst += (dstStride - srcStride) + (srcStride - width);
        } while (height != 0);
    }
}
