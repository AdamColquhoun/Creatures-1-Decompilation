// ---- Overview (plain English) ----
// The animation class (see phasedsprite.h): reading all frames from a sprite
// file into one shared block, and drawing the current frame.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") animated sprite (reconstruction; queue 6 Sprite, queue groups 4-6 prep
// 2026-12-13). Class declaration: src/phasedsprite.h. Generated with refs/sprite/phasedsprite_ref.cpp from one table by
// archive/match/port_g5_6.py: Health Kit's reference (applets/healthkit refs/sprite/phasedsprite_ref.cpp, read-only; there Breeder's
// Kit's seven members verbatim) cut to the six members this program has (Score Kit's set; no LoadFrames / operator>> here), bodies
// verbatim, every address re-keyed (archive/match/rekey_g4_6.py); every member identical (masked) to this program's bytes
// (archive/logs/verify-ported-g4-6.log). Expanded from IMPLEMENT_SERIAL(CPhasedSprite, CObject, 0) (MFC 4.0, _AFXDLL; no operator>> in
// this program). Compiler-generated, not reconstructed as source: 0x0040d9b0 _GetBaseClass (the static function below), 0x0040d9c0 /
// 0x0040d9d0 the AFX_CLASSINIT initializer (static object 0x00416988), 0x0040da80 the scalar deleting destructor, the EH funclets
// 0x0040d9a2 (CreateObject: CObject::operator delete 0x00401ab0), 0x0040da5d / 0x0040da72 (constructor: ~CObArray / ~CObject
// 0x00401d10), 0x0040db47 / 0x0040db5c (destructor: ~CObArray / ~CObject), 0x0040dcd6 (SerializeFrames: CObject::operator delete on
// the new CSprite).
#include <windows.h>
#include "phasedsprite.h"
#include "sprite.h"

// RE_CLASS(CPhasedSprite)
// RE_HOOK(CreateObject, 0x0040d940)
// RE_HOOK(GetRuntimeClass, 0x0040d9e0)
// RE_HOOK(CPhasedSprite, 0x0040d9f0)
// RE_HOOK(~CPhasedSprite, 0x0040daa0)
// RE_HOOK(SerializeFrames, 0x0040db70)
// RE_HOOK(Draw, 0x0040dd50)

// MFC run-time type plumbing: the base class is CObject.
static CRuntimeClass* __stdcall CPhasedSprite_GetBaseClass()  // 0x0040d9b0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CPhasedSprite::classCPhasedSprite = {"CPhasedSprite", sizeof(CPhasedSprite), 0, &CPhasedSprite::CreateObject,
                                                         &CPhasedSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhasedSprite(RUNTIME_CLASS(CPhasedSprite));  // 0x00416988

// Lets MFC create a CPhasedSprite from its class record (SERIAL boilerplate).
// 0x0040d940
CObject* __stdcall CPhasedSprite::CreateObject()
{
    return new CPhasedSprite;
}

// Returns the run-time class record (MFC boilerplate).
// 0x0040d9e0
CRuntimeClass* CPhasedSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhasedSprite::classCPhasedSprite;
}

// Constructor: no frames, start at frame 0.
// 0x0040d9f0
CPhasedSprite::CPhasedSprite()
{
    m_bMyBits = TRUE;
    m_phase = 0;
    m_pBits = NULL;
}

// Destructor: deletes every frame object, then the shared pixel block if it is ours.
// 0x0040daa0
CPhasedSprite::~CPhasedSprite()
{
    int i = 0;
    int next;
    if (0 < m_frames.GetSize()) {
        do {
            next = i + 1;
            CSprite* pFrame = (CSprite*)m_frames[i];
            if (pFrame != NULL) {
                delete pFrame;
            }
            i = next;
        } while (next < m_frames.GetSize());
    }
    m_frames.SetSize(0, -1);
    if (m_bMyBits != FALSE && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Writes or reads the whole animation. File layout: frame count (2 bytes),
// size of the pixel block (4 bytes), then each frame as written by
// CSprite::SerializeBits. When loading, all frames' pixels are placed one
// after another in a single block (the caller's pBits, or a new one).
// 0x0040db70
void CPhasedSprite::SerializeFrames(CArchive& ar, BYTE* pBits)
{
    if (ar.IsStoring()) {
        ar << (WORD)m_frames.GetSize();
        ar << m_bitsSize;
        for (int i = 0; i < m_frames.GetSize(); i++)
            ((CSprite*)m_frames[i])->SerializeBits(ar, NULL);
        return;
    }

    WORD count;
    ar >> count;
    // Note: frames from an earlier load are not deleted here; the pages delete them
    // themselves before loading again.
    m_frames.SetSize(count, 0);
    ar >> m_bitsSize;
    if (m_pBits != NULL && m_bMyBits)
        delete m_pBits;
    if (pBits != NULL) {
        m_bMyBits = FALSE;
        m_pBits = pBits;
    } else {
        m_pBits = new BYTE[m_bitsSize];
        if (m_pBits == NULL)
            return;
        m_bMyBits = TRUE;
    }
    // REVIEW-BUG R-SCI-08: the frames' sizes are never checked against
    // m_bitsSize, so a damaged or mismatched sprite file makes the reads below
    // run past the end of the pixel block.
    BYTE* p = m_pBits;
    for (int i = 0; i < m_frames.GetSize(); i++) {
        CSprite* pFrame = new CSprite;
        if (pFrame == NULL)
            return;
        pFrame->SerializeBits(ar, p);
        m_frames[i] = pFrame;
        p += pFrame->m_stride * pFrame->m_height;
    }
}

// Draws one frame (0, 1, ...) or, with frame -1, the current phase and then
// advances to the next one, wrapping round to frame 0 after the last.
// 0x0040dd50
void CPhasedSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame)
{
    if (frame != -1) {
        if (frame <= m_frames.GetSize() - 1) {
            ((CSprite*)m_frames[frame])->Draw(pDst, transparent, pPos, pClip);
        }
        return;
    }
    // No check that there are any frames: with an empty animation (file not
    // loaded) this reads past the end of the empty frame list.
    ((CSprite*)m_frames[m_phase])->Draw(pDst, transparent, pPos, pClip);
    if (m_phase < m_frames.GetSize() - 1) {
        m_phase++;
        return;
    }
    m_phase = 0;
    return;
}
