// ---- Overview (plain English) ----
// A set of sprite frames loaded from one .spr file. File layout: WORD frame count, DWORD total pixel bytes,
// then every frame (see CSprite::SerializeBits). All frames' pixels go into one block, either the
// caller's or one this object allocates. Draw shows a chosen frame, or (frame -1) the next one in turn.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) animated sprite (reconstruction; tick 8 scaffold, the reference bodies are refs/sprite/phasedsprite_ref.cpp). Class declaration: src/phasedsprite.h.
// Expanded from IMPLEMENT_SERIAL(CPhasedSprite, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CPhasedSprite*&) is
// not in the program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00404450 _GetBaseClass (the static
// function below), 0x00404460 / 0x00404470 the AFX_CLASSINIT initializer (static object 0x0040c65c), 0x00404520 the scalar deleting
// destructor, the EH funclets 0x00404442 (CreateObject: CObject::operator delete 0x00401320), 0x004044fd / 0x00404512 (constructor:
// ~CObArray / ~CObject 0x00401300), 0x004045e7 / 0x004045fc (destructor: ~CObArray / ~CObject), 0x00404776 (SerializeFrames: CObject::
// operator delete on the new CSprite). The last function of this span, 0x00404870 (a decimal-prefix parser), is CScorePage's.
#include <windows.h>
#include "phasedsprite.h"
#include "sprite.h"

// RE_CLASS(CPhasedSprite)
// RE_HOOK(CreateObject, 0x004043e0)
// RE_HOOK(GetRuntimeClass, 0x00404480)
// RE_HOOK(CPhasedSprite, 0x00404490)
// RE_HOOK(~CPhasedSprite, 0x00404540)
// RE_HOOK(SerializeFrames, 0x00404610)
// RE_HOOK(Draw, 0x004047f0)

// MFC run-time type info: the base class of CPhasedSprite is CObject.
static CRuntimeClass* __stdcall CPhasedSprite_GetBaseClass()  // 0x00404450
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CPhasedSprite::classCPhasedSprite = {"CPhasedSprite", sizeof(CPhasedSprite), 0, &CPhasedSprite::CreateObject,
                                                         &CPhasedSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhasedSprite(RUNTIME_CLASS(CPhasedSprite));  // 0x0040c65c

// MFC factory: a new, empty frame set.
// 0x004043e0
CObject* __stdcall CPhasedSprite::CreateObject()
{
    return new CPhasedSprite;
}

// Returns the class descriptor above.
// 0x00404480
CRuntimeClass* CPhasedSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhasedSprite::classCPhasedSprite;
}

// Constructor: no frames, no pixel block, start at frame 0.
// 0x00404490
CPhasedSprite::CPhasedSprite()
{
    m_bMyBits = TRUE;
    m_phase = 0;
    m_pBits = NULL;
}

// Destructor: deletes every frame object, then the pixel block if it is this object's own.
// 0x00404540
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

// Save / load the frame set (layout in the overview). When loading, the old block is freed (if owned),
// the new block is either the caller's (pBits) or a fresh allocation of the stated size, and the frames
// are read one after another into consecutive parts of it.
// 0x00404610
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
        // REVIEW-QUIRK R-SCO-27: frames from an earlier load are not deleted before the array is resized (they
        // would leak). Each frame set is only loaded once, so it does not happen.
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

        // The frames are trusted to fit in the block: nothing checks that the sum of their sizes stays within
        // m_bitsSize (or the caller's block).
        int i = 0;
        BYTE* p = m_pBits;
        if (0 < m_frames.GetSize())
        {
            do
            {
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

// Draws frame `frame` (ignored if past the last frame), or with frame -1 the current phase, moving on
// to the next phase (and back to 0 after the last).
// REVIEW-QUIRK R-SCO-28: a negative frame other than -1 passes the "not past the end" test and reads
// before the start of the frame array. Score Kit only passes 0..9 and -1 is never used.
// 0x004047f0
void CPhasedSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame)
{
    if (frame != -1) {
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
