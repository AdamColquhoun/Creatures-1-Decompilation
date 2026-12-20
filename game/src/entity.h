// ---- Overview (plain English) ----
// Declaration of Entity, the basic sprite of the game world: a gallery (sprite file), a current pose (image
// number), a world position and an optional pose animation. Body parts (bodypart.h), limbs (limb.h), the body
// (body.h) and objects are built on it.
// Creatures.exe (Creatures 1) entity (reconstruction): a 30 byte saved object drawn from a gallery image (one per pose)
// at a world position, with an optional pose animation string. Every entity is in the list g_entityList. Members are
// in src/entity.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CGallery;

#pragma pack(push, 1)
// Plain English: one sprite in the world (see entity.cpp).
class Entity : public CObject {  // vtable 0x00434850, CRuntimeClass 0x0043a718
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0042f5e0
    static const CRuntimeClass classEntity;          // 0x0043a718 (its _GetBaseClass, 0x0042f650, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0042f680

    CGallery* m_gallery;   // +0x04 images, indexed by pose
    BYTE m_pose;           // +0x08 current image
    BYTE m_basePose;       // +0x09 first image of this entity's poses
    // drawing depth: entities on higher planes are drawn in front of lower ones
    int m_plane;           // +0x0a
    int m_x;               // +0x0e world position (0..0x209f)
    int m_y;               // +0x12
    char* m_anim;          // +0x16 32 byte animation string (pose digits / letters, 'R' repeats), or NULL
    char* m_animCursor;    // +0x1a the next animation character

    Entity();                                                      // 0x0042fa40
    Entity(int plane, int x, int y, CGallery* gallery, BYTE pose);  // 0x0042fae0
    virtual ~Entity();                     // 0x0042fb80 (scalar deleting destructor 0x0042fac0, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x0042fbf0, vtable +0x08
    void SetPosition(int x, int y);        // 0x0042fea0
    void MoveBy(int dx, int dy);           // 0x0042fed0
    BOOL HitTest(RECT* rect);              // 0x0042ff00
    void Draw(void* target, RECT* view, RECT* clip);  // 0x0042ff90
    void AddToList();                      // 0x0042ffd0
    void RemoveFromList();                 // 0x0042fff0
    void GetRect(RECT* rect);              // 0x00430030
    char* SetAnimation(char* text);        // 0x00430090
    void Animate();                        // 0x004300f0
    void AnimateAndRedraw();               // 0x00430120
    char* TouchAnimation(char* text);      // 0x00430200
    BOOL IsAnimationDone();                // 0x00430250
    void SetPoseAndRedraw(char pose);      // 0x00430270
    void SetPose(char pose);               // 0x00430320
    void SetBasePose(BYTE pose);           // 0x00430340
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, Entity*& pOb);  // 0x0042f690 (IMPLEMENT_SERIAL)
extern CPtrArray g_entityList;  // 0x0043b068 (constructed at startup, 0x00401010)
VALIDATE_SIZE(Entity, 0x1e);
VALIDATE_OFFSET(Entity, m_plane, 0x0a);
VALIDATE_OFFSET(Entity, m_animCursor, 0x1a);
