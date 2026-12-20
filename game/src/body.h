// ---- Overview (plain English) ----
// Declaration of Body, the creature's trunk sprite, and BodyData, its table of where the head, legs, arms and tail
// attach for each of its 10 images.
// Creatures.exe (Creatures 1) creature body (reconstruction): the body part the head, limbs and tail attach to, with
// the joint positions of the 6 attachment points per pose. Members are in src/body.cpp; the DECLARE_SERIAL members
// are written out.
#pragma once
#include "bodypart.h"

#pragma pack(push, 1)
// Plain English: x[j][i], y[j][i] = pixel position of attachment point j on body image i.
struct BodyData {      // 0x78 bytes: attachment point j (0 head, 1 left leg, 2 right leg, 3 left arm, 4 right arm,
    BYTE x[6][10];     // +0x00 5 tail) in pose i
    BYTE y[6][10];     // +0x3c
};

// Plain English: the trunk of a creature, the part every limb chain hangs from.
class Body : public BodyPart {  // vtable 0x00434808, CRuntimeClass 0x0043a748
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0042f760
    static const CRuntimeClass classBody;            // 0x0043a748 (its _GetBaseClass, 0x0042f8d0, returns RUNTIME_CLASS(BodyPart))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0042f900

    // where each limb chain attaches, per image
    BodyData m_data;  // +0x26

    Body() {}  // only for CreateObject: the BodyPart() constructor, inlined into 0x0042f760
    Body(BodyData* data, CGallery* gallery, BYTE basePose, int plane);  // 0x00430820
    virtual ~Body();                       // 0x004308b0 (scalar deleting destructor 0x0042f8b0, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x00430910, vtable +0x08
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, Body*& pOb);  // 0x0042f910 (IMPLEMENT_SERIAL)
VALIDATE_SIZE(Body, 0x9e);
VALIDATE_OFFSET(Body, m_data, 0x26);
