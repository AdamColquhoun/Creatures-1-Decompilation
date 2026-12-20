// ---- Overview (plain English) ----
// A Limb is one segment of a limb chain (thigh -> shin -> foot, upper arm -> forearm, the head, the tail segments).
// For each of its 10 images it knows two joint positions: where it hangs from the previous part ("start") and
// where the next segment is attached ("end"). Skeleton::UpdateGeometry walks each chain, lining up each segment's
// start joint with the previous segment's end joint. The joint table comes from the part's .ATT file.
// Creatures.exe (Creatures 1) limb (reconstruction). Class declaration: src/limb.h.
// Expanded from IMPLEMENT_SERIAL(Limb, BodyPart, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0042f9c0 scalar deleting destructor, 0x0042f9f0 / 0x0042fa00 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x0042f97f / 0x0042f9a9 / 0x0043063a / 0x004306a3.
#include <windows.h>
#include "limb.h"

// RE_CLASS(Limb)
// RE_HOOK(CreateObject, 0x0042f930)
// RE_HOOK(GetRuntimeClass, 0x0042fa10)
// RE_HOOK(Limb, 0x004305b0)
// RE_HOOK(~Limb, 0x00430650)
// RE_HOOK(Serialize, 0x004306b0)

// MFC run-time type information boilerplate (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall Limb_GetBaseClass()  // 0x0042f9e0
{
    return RUNTIME_CLASS(BodyPart);
}

const CRuntimeClass Limb::classLimb = {
    "Limb", sizeof(Limb), 1, &Limb::CreateObject, &Limb_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Limb(RUNTIME_CLASS(Limb));

// Factory used by MFC when loading a Limb from a save file.
// 0x0042f930
CObject* __stdcall Limb::CreateObject()
{
    return new Limb;
}

// Returns Limb's class descriptor.
// 0x0042fa10
CRuntimeClass* Limb::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classLimb;
}

// Reads a Limb object (or a reference to one already read) from an archive.
// 0x0042fa20 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, Limb*& pOb)
{
    pOb = (Limb*)ar.ReadObject(RUNTIME_CLASS(Limb));
    return ar;
}

// A limb segment linked to `next` (the following segment, or NULL at the end of the chain), with its joint table
// (copied) and images from `gallery` starting at `basePose`. It starts at tilt angle 1, seen from the right.
// 0x004305b0
Limb::Limb(Limb* next, LimbData* data, CGallery* gallery, BYTE basePose)
{
    m_next = next;
    m_data = *data;
    m_gallery = gallery;
    m_basePose = basePose;
    m_angle = 1;
    SetView(2);
}

// Takes the limb out of the global entity list. The next segment is not deleted here: Skeleton::DestroyParts
// deletes each chain from its end.
// 0x00430650
Limb::~Limb()
{
    RemoveFromList();
}

// Saves / loads the BodyPart data, then per image the start x, start y, end x, end y bytes, then the next segment
// (as an MFC object reference, so a whole chain is saved through its first segment).
// 0x004306b0
void Limb::Serialize(CArchive& ar)
{
    BodyPart::Serialize(ar);
    if (ar.IsStoring()) {
        int i = 0;
        do {
            BYTE value = m_data.startX[i];
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            *ar.m_lpBufCur++ = value;

            value = m_data.startY[i];
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            *ar.m_lpBufCur++ = value;

            value = m_data.endX[i];
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            *ar.m_lpBufCur++ = value;

            value = m_data.endY[i];
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            i++;
            *ar.m_lpBufCur++ = value;
        } while (i < 10);
        ar.WriteObject(m_next);
        return;
    }

    int i = 0;
    do {
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_data.startX[i] = *ar.m_lpBufCur++;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_data.startY[i] = *ar.m_lpBufCur++;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_data.endX[i] = *ar.m_lpBufCur++;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_data.endY[i] = *ar.m_lpBufCur++;

        i++;
    } while (i < 10);
    ar >> m_next;
}
