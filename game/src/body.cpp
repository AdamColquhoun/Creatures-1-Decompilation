// ---- Overview (plain English) ----
// The Body is the creature's trunk sprite. Besides its images it carries a small table of "attachment points":
// for each of its 10 images, where (in pixels from the image's top-left corner) the head, the two legs, the two arms
// and the tail are joined on. Skeleton::UpdateGeometry uses these to place every limb chain against the body. The
// table comes from the body's .ATT attachment file (Skeleton::LoadBodyData) and is saved with the creature.
// Creatures.exe (Creatures 1) creature body (reconstruction). Class declaration: src/body.h.
// Expanded from IMPLEMENT_SERIAL(Body, BodyPart, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0042f8b0 scalar deleting destructor, 0x0042f8e0 / 0x0042f8f0 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x0042f7b2 / 0x0042f7dc / 0x0043089a / 0x00430903.
#include <windows.h>
#include "body.h"

// RE_CLASS(Body)
// RE_HOOK(CreateObject, 0x0042f760)
// RE_HOOK(GetRuntimeClass, 0x0042f900)
// RE_HOOK(Body, 0x00430820)
// RE_HOOK(~Body, 0x004308b0)
// RE_HOOK(Serialize, 0x00430910)

// MFC run-time type information boilerplate (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall Body_GetBaseClass()  // 0x0042f8d0
{
    return RUNTIME_CLASS(BodyPart);
}

const CRuntimeClass Body::classBody = {
    "Body", sizeof(Body), 1, &Body::CreateObject, &Body_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Body(RUNTIME_CLASS(Body));

// Factory used by MFC when loading a Body from a save file.
// 0x0042f760
CObject* __stdcall Body::CreateObject()
{
    return new Body;
}

// Returns Body's class descriptor.
// 0x0042f900
CRuntimeClass* Body::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classBody;
}

// Reads a Body object (or a reference to one already read) from an archive.
// 0x0042f910 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, Body*& pOb)
{
    pOb = (Body*)ar.ReadObject(RUNTIME_CLASS(Body));
    return ar;
}

// A body using the given attachment table (copied), images from `gallery` starting at `basePose`, drawn on `plane`.
// Its current image is set later, when the skeleton first arranges itself.
// 0x00430820
Body::Body(BodyData* data, CGallery* gallery, BYTE basePose, int plane)
{
    m_data = *data;
    m_gallery = gallery;
    m_basePose = basePose;
    m_plane = plane;
}

// Takes the body out of the global entity list (Entity's destructor does it again harmlessly).
// 0x004308b0
Body::~Body()
{
    RemoveFromList();
}

// Saves / loads the BodyPart data, then the attachment table: for each attachment point (6) and each image (10),
// the x byte followed by the y byte. m_data.x[0][base + i] walks the 6 x 10 table as one flat array.
// 0x00430910
void Body::Serialize(CArchive& ar)
{
    BodyPart::Serialize(ar);

    if (ar.IsStoring())
    {
        int base = 0;
        do
        {
            int i = 0;
            do
            {
                BYTE value = m_data.x[0][base + i];
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.Flush();
                *ar.m_lpBufCur++ = value;

                value = m_data.y[0][base + i];
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.Flush();
                i++;
                *ar.m_lpBufCur++ = value;
            } while (i < 10);
            base += 10;
        } while (base < 60);
        return;
    }

    int base = 0;
    do
    {
        int i = 0;
        do
        {
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            m_data.x[0][base + i] = *ar.m_lpBufCur++;

            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            m_data.y[0][base + i] = *ar.m_lpBufCur++;
            i++;
        } while (i < 10);
        base += 10;
    } while (base < 60);
    return;
}
