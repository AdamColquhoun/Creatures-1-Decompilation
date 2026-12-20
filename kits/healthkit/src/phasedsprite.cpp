// ---- Overview (plain English) ----
// The animation class (see phasedsprite.h): reading and writing a set of frames from an archive into
// one shared pixel block, loading frames from numbered .bmp files (developer tool), and drawing.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") animated sprite (reconstruction; queue 9 Sprite B, queue groups 8-9 prep
// 2026-12-12). Class declaration: src/phasedsprite.h. Generated with refs/sprite/phasedsprite_ref.cpp from one table by
// archive/match/gen_sprite_g8_9.py. Breeder's Kit's seven members (applets/breederskit refs/sprite/phasedsprite_ref.cpp, read-only, its
// FINAL version) copied verbatim, identical (masked) to this program's bytes (archive/logs/verify-ported-g8-9.log). NEW: operator>>
// 0x004061a0.
// Expanded from IMPLEMENT_SERIAL(CPhasedSprite, CObject, 0) (MFC 4.0, _AFXDLL; its operator>>(CArchive&, CPhasedSprite*&) 0x004061a0 is
// in the program, unreferenced, and written out below). Compiler-generated, not reconstructed as source: 0x00406160 _GetBaseClass (the
// static function below), 0x00406170 / 0x00406180 the AFX_CLASSINIT initializer (static object 0x00416844), 0x00406250 the scalar
// deleting destructor, the EH funclets 0x00406152 (CreateObject: CObject::operator delete 0x004013b0), 0x0040622d / 0x00406242
// (constructor: ~CObArray / ~CObject 0x00401390), 0x00406317 / 0x0040632c (destructor: ~CObArray / ~CObject), 0x004064a6
// (SerializeFrames) and 0x004065fd (LoadFrames): CObject::operator delete on the new CSprite.
#include <windows.h>
#include "phasedsprite.h"
#include "sprite.h"

// RE_CLASS(CPhasedSprite)
// RE_HOOK(CreateObject, 0x004060f0)
// RE_HOOK(GetRuntimeClass, 0x00406190)
// RE_HOOK(operator>>, 0x004061a0)
// RE_HOOK(CPhasedSprite, 0x004061c0)
// RE_HOOK(~CPhasedSprite, 0x00406270)
// RE_HOOK(SerializeFrames, 0x00406340)
// RE_HOOK(LoadFrames, 0x00406520)
// RE_HOOK(Draw, 0x00406610)

static CRuntimeClass* __stdcall CPhasedSprite_GetBaseClass()  // 0x00406160
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CPhasedSprite::classCPhasedSprite = {"CPhasedSprite", sizeof(CPhasedSprite), 0, &CPhasedSprite::CreateObject,
                                                         &CPhasedSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhasedSprite(RUNTIME_CLASS(CPhasedSprite));  // 0x00416844

// MFC plumbing: creates an object for the run-time class system.
// 0x004060f0
CObject* __stdcall CPhasedSprite::CreateObject()
{
    return new CPhasedSprite;
}

// MFC plumbing: run-time type information.
// 0x00406190
CRuntimeClass* CPhasedSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhasedSprite::classCPhasedSprite;
}

// MFC plumbing: reads a CPhasedSprite pointer from an archive.
// 0x004061a0
CArchive& AFXAPI operator>>(CArchive& ar, CPhasedSprite*& pOb)
{
    pOb = (CPhasedSprite*)ar.ReadObject(RUNTIME_CLASS(CPhasedSprite));
    return ar;
}

// Constructor: no frames, current frame 0.
// 0x004061c0
CPhasedSprite::CPhasedSprite()
{
    m_bMyBits = TRUE;
    m_phase = 0;
    m_pBits = NULL;
}

// Destructor: deletes the frames and, if owned, the shared pixel block.
// 0x00406270
CPhasedSprite::~CPhasedSprite()
{
    int i = 0;
    int next;
    if (0 < m_frames.GetSize()) {
        do {
            next = i + 1;
            CObject* frame = m_frames.GetAt(i);
            if (frame != NULL)
                delete frame;
            i = next;
        } while (next < m_frames.GetSize());
    }
    m_frames.SetSize(0, -1);
    if (m_bMyBits != 0 && m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
}

// Archive layout: WORD frame count, DWORD total pixel bytes, then each frame (CSprite::SerializeBits).
// When reading, all frames' pixels go into one block (given by the caller in pBits, or allocated).
// 0x00406340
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

// Loads count frames from "<base>_0.bmp", "<base>_1.bmp", ... Only used by the developers' tools
// (LoadLobeBitmaps, LoadGaugeBitmaps), which nothing calls: dead code in the kit.
// 0x00406520
BOOL CPhasedSprite::LoadFrames(LPCSTR pszBase, int count)
{
    char szFile[128];
    int i = 0;

    m_bitsSize = 0;
    m_frames.SetSize(count, 0);
    if (0 < count)
    {
        do
        {
            CSprite* pSprite = NULL;
            wsprintfA(szFile, "%s_%d.bmp", pszBase, i);
            pSprite = new CSprite;
            if (pSprite == NULL)
            {
                i = 0;
                goto done;
            }
            // REVIEW-BUG R-HLT-11: on a failed load the new CSprite is neither deleted nor stored (a leak), and
            // the frames not yet loaded stay NULL in m_frames although the array already has count entries;
            // a later Draw of such a frame would call through NULL. Only reachable from the dead tools above.
            if (pSprite->LoadFile(szFile) == 0)
            {
                i = 0;
                goto done;
            }
            i = i + 1;
            m_frames.m_pData[i - 1] = pSprite;
            m_bitsSize = m_bitsSize + pSprite->m_stride * pSprite->m_height;
        } while (i < count);
    }
    i = 1;
done:
    return i;
}

// Draws frame number frame (silently nothing if it is past the last frame), or with frame == -1 the
// current frame, then advances the current frame, wrapping to 0.
// 0x00406610
void CPhasedSprite::Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame)
{
    if (frame != -1) {
        if (frame <= m_frames.GetSize() - 1) {
            ((CSprite*)m_frames.GetAt(frame))->Draw(pDst, transparent, pPos, pClip);
        }
        return;
    }
    ((CSprite*)m_frames.GetAt(m_phase))->Draw(pDst, transparent, pPos, pClip);
    if (m_phase < m_frames.GetSize() - 1) {
        m_phase++;
        return;
    }
    m_phase = 0;
}
