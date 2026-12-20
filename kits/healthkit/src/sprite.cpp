// ---- Overview (plain English) ----
// The sprite class (see sprite.h): creating, loading (.bmp or archived .spr), archiving, flipping and
// drawing small 8-bit pictures. Rows are stored bottom-up like a .bmp, padded to 4 bytes (m_stride).
//
// HealthKit.exe (Creatures 1 applet "Health Kit") sprite (reconstruction; queue 8 Sprite A, queue groups 8-9 prep 2026-12-12). Class
// declaration: src/sprite.h. Generated with refs/sprite/ref.cpp from one table by archive/match/gen_sprite_g8_9.py. Owner's Kit's ten
// members (applets/ownerskit refs/sprite/ref.cpp, read-only, its FINAL version) copied verbatim, LoadFile with strchr for strrchr;
// every one identical (masked) to this program's bytes but that import (archive/logs/verify-ported-g8-9.log). NEW (from the
// disassembly, same log section 3): operator>> 0x0040e510, the second constructor 0x0040e5c0, CreateFromBits 0x0040e7c0, Create
// 0x0040e850, FlipVertical 0x0040ece0, Mirror 0x0040edc0.
// Expanded from IMPLEMENT_SERIAL(CSprite, CObject, 0) (MFC 4.0, _AFXDLL; its operator>>(CArchive&, CSprite*&) 0x0040e510 is in the
// program, unreferenced, and written out below). Compiler-generated, not reconstructed as source: 0x0040e4d0 _GetBaseClass (the static
// function below), 0x0040e4e0 / 0x0040e4f0 the AFX_CLASSINIT initializer (static object 0x00416990), 0x0040e5a0 the scalar deleting
// destructor, the EH funclets 0x0040e4c2 (CreateObject: CObject::operator delete 0x004013b0), 0x0040e58e / 0x0040e634 / 0x0040e6ae
// (the two constructors / destructor: ~CObject 0x00401390), 0x0040eb36 / 0x0040eb3e / 0x0040eb46 / 0x0040eb58 (Load: m_strFileName's
// ~CString, ~CException 0x004040a0, ~CFileException 0x004041e0, ~CFile) and 0x0040ec7d / 0x0040ec85 / 0x0040ec8d / 0x0040ec95 /
// 0x0040eca7 (LoadSerialized: ~CArchive + the same four), and the inline CFileException constructor of the locals (as in CDIB::Load).
// The out-of-line CException / CFileException / CObject copies sit in CDIBPal's file (0x00401370..0x004042bf).
#include <windows.h>
#include <string.h>
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CSprite)
// RE_HOOK(CreateObject, 0x0040e460)
// RE_HOOK(GetRuntimeClass, 0x0040e500)
// RE_HOOK(operator>>, 0x0040e510)
// RE_HOOK(CSprite, 0x0040e530)
// RE_HOOK(CSprite, 0x0040e5c0)
// RE_HOOK(~CSprite, 0x0040e640)
// RE_HOOK(SerializeBits, 0x0040e6c0)
// RE_HOOK(CreateFromBits, 0x0040e7c0)
// RE_HOOK(Create, 0x0040e850)
// RE_HOOK(LoadFile, 0x0040e8b0)
// RE_HOOK(Load, 0x0040e960)
// RE_HOOK(LoadSerialized, 0x0040eb60)
// RE_HOOK(GetPixelAddress, 0x0040ecb0)
// RE_HOOK(FlipVertical, 0x0040ece0)
// RE_HOOK(Mirror, 0x0040edc0)
// RE_HOOK(Draw, 0x0040eea0)

static CRuntimeClass* __stdcall CSprite_GetBaseClass()  // 0x0040e4d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CSprite::classCSprite = {"CSprite", sizeof(CSprite), 0, &CSprite::CreateObject, &CSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSprite(RUNTIME_CLASS(CSprite));  // 0x00416990

// MFC plumbing: creates an object for the run-time class system.
// 0x0040e460
CObject* __stdcall CSprite::CreateObject()
{
    return new CSprite;
}

// MFC plumbing: run-time type information.
// 0x0040e500
CRuntimeClass* CSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSprite::classCSprite;
}

// MFC plumbing: reads a CSprite pointer from an archive.
// 0x0040e510
CArchive& AFXAPI operator>>(CArchive& ar, CSprite*& pOb)
{
    pOb = (CSprite*)ar.ReadObject(RUNTIME_CLASS(CSprite));
    return ar;
}

// Constructor: an empty sprite.
// 0x0040e530
CSprite::CSprite()
{
    m_pBits = NULL;
    m_bMyBits = TRUE;
}

// Constructor that wraps an existing pixel block (borrowed, not freed by this sprite).
// 0x0040e5c0
CSprite::CSprite(int width, int height, BYTE* pBits)
{
    m_bMyBits = FALSE;
    m_width = width;
    m_height = height;
    m_pBits = pBits;
    m_stride = (width + 3) & ~3;
}

// Destructor: frees the pixels if this sprite owns them.
// 0x0040e640
CSprite::~CSprite()
{
    if (m_bMyBits != 0 && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Archive layout of one sprite: DWORD stride, DWORD height, WORD width, then height * stride pixels.
// When reading, pBits (if given) is a shared block to read the pixels into, so that all frames of a
// sprite file share one allocation.
// 0x0040e6c0
void CSprite::SerializeBits(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring())
    {
        ar.Write(&m_stride, 8);
        WORD width = (WORD)m_width;
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
        {
            ar.Flush();
        }
        *(WORD*)ar.m_lpBufCur = width;
        ar.m_lpBufCur += sizeof(WORD);
        ar.Write(m_pBits, m_height * m_stride);
    }
    else
    {
        ar.Read(&m_stride, 8);
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
        {
            ar.FillBuffer(sizeof(WORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        WORD width = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += sizeof(WORD);
        m_width = width;
        if (m_pBits != NULL && m_bMyBits)
        {
            delete m_pBits;
        }
        if (pBits == NULL)
        {
            m_pBits = new BYTE[m_height * m_stride];
            if (m_pBits == NULL)
            {
                return;
            }
            m_bMyBits = TRUE;
        }
        else
        {
            m_bMyBits = FALSE;
            m_pBits = pBits;
        }
        ar.Read(m_pBits, m_height * m_stride);
    }
}

// Makes the sprite from a copy of the given pixels.
// 0x0040e7c0
BOOL CSprite::CreateFromBits(int width, int height, const BYTE* pBits)
{
    m_width = width;
    m_stride = (width + 3) & ~3;
    m_height = height;
    if (m_pBits != NULL && m_bMyBits) {
        delete m_pBits;
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;
    m_pBits = new BYTE[m_stride * m_height];
    if (m_pBits == NULL) {
        return FALSE;
    }
    memcpy(m_pBits, pBits, m_stride * m_height);
    return TRUE;
}

// Makes an empty (uninitialised) sprite of the given size.
// 0x0040e850
void CSprite::Create(int width, int height)
{
    m_width = width;
    m_height = height;
    m_stride = (width + 3) & ~3;
    if (m_pBits != NULL && m_bMyBits) {
        delete m_pBits;
        m_pBits = NULL;
    }
    m_bMyBits = TRUE;
    m_pBits = new BYTE[m_stride * m_height];
}

// Loads a sprite, choosing the format by the file name's extension: ".bmp" or ".spr".
// 0x0040e8b0
BOOL CSprite::LoadFile(LPCSTR pszFileName)
{
    const char* pszExt = strchr(pszFileName, '.');
    if (pszExt == NULL) {
        return FALSE;
    }
    if (strcmp(pszExt, ".bmp") == 0) {
        return Load(pszFileName);
    }
    if (strcmp(pszExt, ".spr") == 0) {
        return LoadSerialized(pszFileName);
    }
    return FALSE;
}

// Loads an 8-bit .bmp as a sprite (the colour table is read and thrown away). Same 256-colour
// assumption as CDIB::Load (R-HLT-14).
// 0x0040e960
BOOL CSprite::Load(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;
    BITMAPFILEHEADER bfh;
    BITMAPINFOHEADER bih;
    RGBQUAD palette[256];
    LPCSTR pszMessage = NULL;
    BOOL result = FALSE;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        // ReportError nonzero: the error was already shown, skip AfxMessageBox
        if (!e.ReportError(0, 0)) {
            pszMessage = "Failed to open file.";
        }
    }
    else if (file.Read(&bfh, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER)) {
        pszMessage = "Failed to read file.";
    }
    else if (file.Read(&bih, sizeof(BITMAPINFOHEADER)) != sizeof(BITMAPINFOHEADER)) {
        pszMessage = "Failed to read file.";
    }
    else if (bih.biBitCount != 8) {
        pszMessage = "256 colour bit map required.";
    }
    else {
        m_width = bih.biWidth;
        m_height = bih.biHeight;
        m_stride = (bih.biWidth + 3U) & 0xfffffffc;
        if (file.Read(palette, sizeof(palette)) != sizeof(palette)) {
            pszMessage = "Failed to read file.";
        }
        else {
            UINT size = bfh.bfSize - bfh.bfOffBits;
            if (m_pBits != NULL && m_bMyBits) {
                delete m_pBits;
                m_pBits = NULL;
            }
            m_bMyBits = TRUE;
            m_pBits = (BYTE*)operator new(size);
            if (m_pBits != NULL) {
                if (file.Read(m_pBits, size) == size) {
                    file.Close();
                    result = TRUE;
                }
                else {
                    pszMessage = "Failed to read file";
                }
            }
            // allocation failure: return FALSE without a message
        }
    }

    if (pszMessage != NULL) {
        AfxMessageBox(pszMessage, 0, 0);
    }
    return result;
}

// Loads a sprite stored by SerializeBits in a file of its own.
// 0x0040eb60
BOOL CSprite::LoadSerialized(LPCSTR pszFileName)
{
    CFile file;
    CFileException e;

    if (!file.Open(pszFileName, CFile::modeRead | CFile::shareDenyWrite, &e)) {
        if (!e.ReportError()) {
            AfxMessageBox("Failed to open file.", MB_OK, 0);
        }
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    SerializeBits(ar, NULL);
    ar.Flush();
    file.Close();
    return TRUE;
}

// Address of pixel (x, y), y counted from the top. NULL when x or y is too large; negative values are
// not caught.
// 0x0040ecb0
BYTE* CSprite::GetPixelAddress(int x, int y)
{
    if (x < m_width) {
        if (y < m_height) {
            return m_pBits + x + ((m_height - y) - 1) * m_stride;
        }
    }
    return NULL;
}

// Turns the sprite upside down (game .spr pictures are stored top-down). Only called from
// CAddObjectPage::AddSpriteItem, which is itself dead code.
// 0x0040ece0
BOOL CSprite::FlipVertical()
{
    int rows = m_height;
    UINT stride = m_stride;
    UINT size = (WORD)((short)stride * (short)rows);
    BYTE* pNew = new BYTE[size];
    if (pNew == NULL) {
        return FALSE;
    }
    BYTE* src = m_pBits - stride + size;
    BYTE* dst = pNew;
    while (rows != 0) {
        rows--;
        BYTE* s = src;
        BYTE* d = dst;
        for (UINT n = stride >> 2; n != 0; n--) {
            *(DWORD*)d = *(DWORD*)s;
            s += 4;
            d += 4;
        }
        for (UINT n = stride & 3; n != 0; n--) {
            *d = *s;
            s++;
            d++;
        }
        dst += stride;
        src -= stride;
    }
    if (m_bMyBits == 0) {
        rows = m_height;
        BYTE* d = m_pBits;
        BYTE* s = pNew;
        while (rows != 0) {
            rows--;
            BYTE* dNext = d + stride;
            BYTE* sNext = s + stride;
            for (UINT n = stride >> 2; n != 0; n--) {
                *(DWORD*)d = *(DWORD*)s;
                s += 4;
                d += 4;
            }
            for (UINT n = stride & 3; n != 0; n--) {
                *d = *s;
                s++;
                d++;
            }
            d = dNext;
            s = sNext;
        }
        operator delete(pNew);
    } else {
        operator delete(m_pBits);
        m_pBits = pNew;
    }
    return TRUE;
}

// Mirrors the sprite left to right. Dead code (see the ORIGINAL BUG note in the header).
// 0x0040edc0
BOOL CSprite::Mirror()
{
    UINT stride = m_stride;
    int rows = m_height;
    BYTE* pNew = (BYTE*)::operator new((UINT)(WORD)(stride * rows));
    if (pNew == NULL) {
        return FALSE;
    }
    BYTE* src = m_pBits + stride;
    BYTE* dst = pNew;
    while (rows != 0) {
        rows--;
        BYTE* s = src;
        BYTE* d = dst;
        for (; stride != 0; stride--) {
            *d++ = *s--;
        }
        stride = m_stride;
        src += stride;
        dst += stride;
    }
    if (m_bMyBits == 0) {
        rows = m_height;
        BYTE* to = m_pBits;
        BYTE* from = pNew;
        while (rows != 0) {
            rows--;
            BYTE* toNext = to + stride;
            BYTE* fromNext = from + stride;
            UINT n;
            for (n = stride >> 2; n != 0; n--) {
                *(DWORD*)to = *(DWORD*)from;
                from += 4;
                to += 4;
            }
            for (n = stride & 3; n != 0; n--) {
                *to++ = *from++;
            }
            to = toNext;
            from = fromNext;
        }
        ::operator delete(pNew);
    } else {
        ::operator delete(m_pBits);
        m_pBits = pNew;
    }
    return TRUE;
}

// Draws the sprite into a picture with its top-left corner at *pPos; with pClip, only that rectangle
// of the destination is drawn. transparent: colour 0 pixels are skipped. Rows are copied from the
// bottom row upwards (both pictures are stored bottom-up).
// 0x0040eea0
void CSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip)
{
    int srcX = 0;
    if (pDst != NULL) {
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
        BYTE* pSrc = GetPixelAddress(srcX, height + srcY - 1);
        // REVIEW-BUG R-HLT-13: nothing checks that the sprite fits inside the destination picture: CDIB's
        // GetPixelAddress has no range check, so a sprite placed partly outside (negative position, or past
        // the right / bottom edge) writes outside the picture's pixel block. The Health Kit's fixed positions
        // fit its shipped pictures; a shop item picture larger than the item window (from a modified "Health"
        // file) would not, since DrawItem centres it and can give a negative position.
        BYTE* pDstBits = pDst->GetPixelAddress(dstX, dstY + height - 1);
        int srcStride = m_stride;
        UINT dstStride = (pDst->m_pBMI->bmiHeader.biWidth + 3) & ~3;
        if (transparent == 0) {
            while (height != 0) {
                height--;
                BYTE* s = pSrc;
                BYTE* d = pDstBits;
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
                pSrc += srcStride;
                pDstBits += dstStride;
            }
        } else if (height != 0) {
            do {
                height--;
                UINT count = width;
                while (count != 0) {
                    count--;
                    BYTE pixel = *pSrc;
                    pSrc++;
                    if (pixel != 0) {
                        *pDstBits = pixel;
                    }
                    pDstBits++;
                }
                pSrc += (srcStride - width);
                pDstBits += (dstStride - srcStride) + (srcStride - width);
            } while (height != 0);
            return;
        }
    }
}
