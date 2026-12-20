// ---- Overview (plain English) ----
// Declaration of Limb, one segment of a creature's limb chain, and LimbData, its joint positions per image.
// Creatures.exe (Creatures 1) limb (reconstruction): a body part with joint positions per pose and a link to the
// next limb of its chain (thigh -> shin -> foot). Members are in src/limb.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "bodypart.h"

#pragma pack(push, 1)
// Plain English: for each of the 10 images, the pixel positions of the two joints of the segment.
struct LimbData {      // 0x28 bytes, one entry per pose (10 poses)
    BYTE startX[10];   // +0x00 joint to the previous part
    BYTE startY[10];   // +0x0a
    BYTE endX[10];     // +0x14 joint to the next limb
    BYTE endY[10];     // +0x1e
};

// Plain English: one segment of a limb chain, linked to the next segment.
class Limb : public BodyPart {  // vtable 0x00434838, CRuntimeClass 0x0043a760
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0042f930
    static const CRuntimeClass classLimb;            // 0x0043a760 (its _GetBaseClass, 0x0042f9e0, returns RUNTIME_CLASS(BodyPart))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0042fa10

    Limb* m_next;     // +0x26 next limb of the chain, NULL at the end
    LimbData m_data;  // +0x2a

    Limb() {}  // only for CreateObject: the BodyPart() constructor, inlined into 0x0042f930
    Limb(Limb* next, LimbData* data, CGallery* gallery, BYTE basePose);  // 0x004305b0
    virtual ~Limb();                       // 0x00430650 (scalar deleting destructor 0x0042f9c0, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x004306b0, vtable +0x08
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, Limb*& pOb);  // 0x0042fa20 (IMPLEMENT_SERIAL)
VALIDATE_SIZE(Limb, 0x52);
VALIDATE_OFFSET(Limb, m_next, 0x26);
VALIDATE_OFFSET(Limb, m_data, 0x2a);
