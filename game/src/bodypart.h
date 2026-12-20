// ---- Overview (plain English) ----
// Declaration of BodyPart: one sprite of a creature whose image is chosen from the direction the creature faces
// and the part's own tilt angle (see bodypart.cpp for the image layout).
// Creatures.exe (Creatures 1) body part (reconstruction): an Entity whose pose is chosen from its facing angle and a view
// row. Members are in src/bodypart.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "entity.h"

#pragma pack(push, 1)
// Plain English: one creature sprite (head, body, limb segment) posed by direction and angle.
class BodyPart : public Entity {  // vtable 0x00434820, CRuntimeClass 0x0043a730
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0042f6b0
    static const CRuntimeClass classBodyPart;        // 0x0043a730 (its _GetBaseClass, 0x0042f720, returns RUNTIME_CLASS(Entity))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0042f750

    int m_angle;  // +0x1e facing: 0..3, 4, 5 (see SetView)
    int m_view;   // +0x22 pose offset from m_basePose

    BodyPart();                            // 0x004303e0 (the implicit destructor is 0x0042f7f0, scalar deleting 0x0042f840)
    virtual void Serialize(CArchive& ar);  // 0x00430450, vtable +0x08
    void SetView(int view);                // 0x00430510
    void SetHeadPose(int view, int expression, int eyesOpen);  // 0x00430570
};
#pragma pack(pop)
VALIDATE_SIZE(BodyPart, 0x26);
VALIDATE_OFFSET(BodyPart, m_angle, 0x1e);
VALIDATE_OFFSET(BodyPart, m_view, 0x22);
