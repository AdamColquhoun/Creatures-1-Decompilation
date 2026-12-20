// ---- Overview (plain English) ----
// A BodyPart is one sprite of a creature (head, body, a thigh, a forearm...). Every part has 10 basic images:
//   0..3  seen from the side facing right, at four tilt angles (e.g. a leg swung forward ... back)
//   4..7  the same facing left
//   8     facing the viewer, 9 facing away from the viewer
// The head has more (26): expressions when facing the viewer and a closed-eyes copy of every image (+13).
// SetView picks the image from the creature's direction and the part's own angle. Body (body.cpp) and Limb
// (limb.cpp) build on this, and Skeleton (skeleton.cpp) moves all the parts together.
// Creatures.exe (Creatures 1) body part (reconstruction). Class declaration: src/bodypart.h.
// Expanded from IMPLEMENT_SERIAL(BodyPart, Entity, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0042f7f0 the implicit destructor, 0x0042f840 scalar deleting
// destructor, 0x0042f740 the AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x0042f712 /
// 0x0042f837 / 0x0042f8a0 / 0x0043043c.
#include <windows.h>
#include "bodypart.h"

// RE_CLASS(BodyPart)
// RE_HOOK(CreateObject, 0x0042f6b0)
// RE_HOOK(GetRuntimeClass, 0x0042f750)
// RE_HOOK(BodyPart, 0x004303e0)
// RE_HOOK(Serialize, 0x00430450)
// RE_HOOK(SetView, 0x00430510)
// RE_HOOK(SetHeadPose, 0x00430570)

// MFC run-time type information boilerplate (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall BodyPart_GetBaseClass()  // 0x0042f720
{
    return RUNTIME_CLASS(Entity);
}

const CRuntimeClass BodyPart::classBodyPart = {
    "BodyPart", sizeof(BodyPart), 1, &BodyPart::CreateObject, &BodyPart_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_BodyPart(RUNTIME_CLASS(BodyPart));

// Factory used by MFC when loading a BodyPart from a save file.
// 0x0042f6b0
CObject* __stdcall BodyPart::CreateObject()
{
    return new BodyPart;
}

// Returns BodyPart's class descriptor.
// 0x0042f750
CRuntimeClass* BodyPart::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classBodyPart;
}

// A body part with angle 0, view 0, base pose 0 (Entity's constructor has already run).
// 0x004303e0
BodyPart::BodyPart()
{
    m_view = 0;
    m_angle = 0;
    m_basePose = 0;
}

// Saves / loads the Entity data followed by the angle and the view (two ints).
// 0x00430450
void BodyPart::Serialize(CArchive& ar)
{
    Entity::Serialize(ar);
    if (ar.IsStoring())
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_angle;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_view;
        ar.m_lpBufCur += 4;
        return;
    }
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_angle = *(LONG*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_view = *(LONG*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;
}

// Chooses the image for the creature's direction `view` (0 facing away, 1 facing the viewer, 2 facing right,
// 3 facing left): side views use the part's tilt angle (0..3), plus 4 when facing left. A part whose own angle is
// 4 or 5 (e.g. a head turned to look at the viewer / away) always shows the front / back image.
// 0x00430510
void BodyPart::SetView(int view)
{
    if (view == 1) {
        m_view = 8;
    } else if (view == 2) {
        m_view = m_angle;
    } else if (view == 3) {
        m_view = m_angle + 4;
    } else {
        m_view = 9;
    }
    if (m_angle > 3) {
        m_view = 8;
        if (m_angle == 5) {
            m_view = 9;
        }
    }
    m_pose = (BYTE)m_view + m_basePose;
}

// Picks the head's image: the view chosen by SetView, plus an expression offset (expression + 1, only when the head
// faces the viewer), plus 13 for the closed-eyes copy of the images.
// 0x00430570
void BodyPart::SetHeadPose(int view, int expression, int eyesOpen)
{
    char offset = 0;
    if (expression != 0 && (view == 1 || m_angle == 4)) {
        offset = (char)expression + 1;
    }
    if (eyesOpen == 0) {
        offset = offset + 13;
    }
    m_pose = m_basePose + (char)m_view + offset;
}
