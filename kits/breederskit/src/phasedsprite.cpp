// ---- Overview (plain English) ----
// Animation helper used by the kit's pages for their moving pictures (see phasedsprite.h).
//
// BreedersKit.exe CPhasedSprite source reconstruction; LoadFrames is target-specific.
// Expanded from IMPLEMENT_SERIAL(CPhasedSprite, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CPhasedSprite*&) is
// not in the program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00407340 _GetBaseClass (the static
// function below), 0x00407350 / 0x00407360 the AFX_CLASSINIT initializer (static object 0x0040c65c), 0x00407410 the scalar deleting
// destructor, the EH funclets 0x00407332 (CreateObject: CObject::operator delete 0x00401320), FuneralKit.exe 0x004073cd / 0x004073e2 (constructor:
// ~CObArray / ~CObject 0x00401300), 0x004074d7 / 0x004074ec (destructor: ~CObArray / ~CObject), 0x004077a6 (SerializeFrames: CObject::
// operator delete on the new CSprite). The last function of this span, 0x0040c230 (a decimal-prefix parser), is Breeder's Kit CSprite's.
#include <windows.h>
#include "phasedsprite.h"
#include "sprite.h"

// RE_CLASS(CPhasedSprite)
// RE_HOOK(CreateObject, 0x004072d0)
// RE_HOOK(GetRuntimeClass, 0x00407370)
// RE_HOOK(CPhasedSprite, 0x00407380)
// RE_HOOK(~CPhasedSprite, 0x00407430)
// RE_HOOK(SerializeFrames, 0x00407500)
// RE_HOOK(LoadFrames, 0x004076e0)
// RE_HOOK(Draw, 0x004077d0)

// Runtime-type plumbing: the parent class is CObject.
static CRuntimeClass* __stdcall CPhasedSprite_GetBaseClass()  // 0x00407340
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CPhasedSprite::classCPhasedSprite = {"CPhasedSprite", sizeof(CPhasedSprite), 0, &CPhasedSprite::CreateObject,
                                                         &CPhasedSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhasedSprite(RUNTIME_CLASS(CPhasedSprite));  // 0x00407360

// Builds an empty animation (MFC dynamic creation).
// 0x004072d0
CObject* __stdcall CPhasedSprite::CreateObject()
{
    return new CPhasedSprite;
}

// MFC boilerplate: runtime type record.
// 0x00407370
CRuntimeClass* CPhasedSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhasedSprite::classCPhasedSprite;
}

// Constructor: no frames, start at frame 0, any future pixel block is our own.
// 0x00407380
CPhasedSprite::CPhasedSprite()
{
    m_bMyBits = TRUE;
    m_phase = 0;
    m_pBits = NULL;
}

// Destructor: deletes every frame, empties the list, frees the shared pixel block if it is ours.
// 0x00407430
CPhasedSprite::~CPhasedSprite()
{
    int i = 0;
    if (0 < m_frames.GetSize()) {
        do {
            CSprite* pFrame = (CSprite*)m_frames[i];
            i++;
            if (pFrame != NULL) {
                delete pFrame;
            }
        } while (i < m_frames.GetSize());
    }
    m_frames.SetSize(0, -1);
    if (m_bMyBits) {
        if (m_pBits != NULL) {
            delete m_pBits;
            m_pBits = NULL;
        }
    }
}

// Saves or loads the whole animation: frame count (2 bytes), total pixel size (4 bytes), then each frame
// in CSprite's layout. When loading, all frames' pixels are packed one after another into one block
// (ours, or the caller's pBits).
// 0x00407500
void CPhasedSprite::SerializeFrames(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring())
    {
        WORD count = (WORD)m_frames.GetSize();
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = count;
        ar.m_lpBufCur += sizeof(WORD);

        DWORD bitsSize = m_bitsSize;
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(DWORD))
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = bitsSize;
        ar.m_lpBufCur += sizeof(DWORD);

        int i = 0;
        if (0 < m_frames.GetSize())
        {
            do
            {
                ((CSprite*)m_frames[i])->SerializeBits(ar, NULL);
                i++;
            } while (i < m_frames.GetSize());
        }
    }
    else
    {
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(WORD)));
        WORD count = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += sizeof(WORD);
        m_frames.SetSize(count, 0);

        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(DWORD))
            ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(DWORD)));
        m_bitsSize = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += sizeof(DWORD);

        if (m_pBits != NULL && m_bMyBits)
        {
            delete m_pBits;
        }

        if (pBits == NULL)
        {
            m_pBits = new BYTE[m_bitsSize];
            if (m_pBits == NULL)
                return;
            m_bMyBits = TRUE;
        }
        else
        {
            m_bMyBits = FALSE;
            m_pBits = pBits;
        }

        int i = 0;
        BYTE* p = m_pBits;
        if (0 < m_frames.GetSize())
        {
            do
            {
                // REVIEW-QUIRK R-BRK-20: the frames' total size read from the archive is trusted: nothing checks
                // that the frames really fit in the m_bitsSize-byte block they are read into.
                CSprite* pFrame = new CSprite;
                if (pFrame == NULL)
                    break;
                pFrame->SerializeBits(ar, p);
                m_frames[i] = pFrame;
                i++;
                p += pFrame->m_stride * pFrame->m_height;
            } while (i < m_frames.GetSize());
        }
    }
}

// Loads "count" frames from the files "<base>_0.bmp" ... "<base>_<count-1>.bmp" (in the game folder).
// Each frame keeps its own pixel memory here. FALSE as soon as one frame fails.
// 0x004076e0
BOOL CPhasedSprite::LoadFrames(LPCSTR pszBase, int count)
{
    m_bitsSize = 0;
    m_frames.SetSize(count, 0);
    for (int i = 0; i < count; ++i) {
        char filename[128];
        wsprintfA(filename, "%s_%d.bmp", pszBase, i);
        CSprite* sprite = new CSprite;
        if (sprite == NULL) {
            return FALSE;
        }
        // REVIEW-BUG R-BRK-21: on failure the new sprite is neither stored nor deleted (a small leak), and the
        // remaining list slots stay NULL. A later Draw of such a frame (including Draw(-1) cycling onto it)
        // calls through a NULL pointer and crashes, unless the caller gives up on the animation.
        if (!sprite->LoadFile(filename)) {
            return FALSE;
        }
        m_frames[i] = sprite;
        m_bitsSize += sprite->m_stride * sprite->m_height;
    }
    return TRUE;
}

// Draws one frame: frame = -1 means "the current frame, then advance (wrapping to 0)"; otherwise the
// given frame number, silently ignored if too big.
// 0x004077d0
void CPhasedSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame)
{
    if (frame != -1) {
        // REVIEW-QUIRK R-BRK-22: only the upper bound is checked; a negative frame number other than -1 would
        // index before the start of the list. Draw(-1) on an empty animation also reads m_frames[0], which
        // does not exist.
        if (frame <= m_frames.GetSize() - 1) {
            ((CSprite*)m_frames[frame])->Draw(pDst, transparent, pPos, pClip);
        }
        return;
    }
    ((CSprite*)m_frames[m_phase])->Draw(pDst, transparent, pPos, pClip);
    if (m_phase < m_frames.GetSize() - 1) {
        m_phase++;
        return;
    }
    m_phase = 0;
}
