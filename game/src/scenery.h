// ---- Overview (plain English) ----
// Declares Scenery: a fixed decoration of the world (a backdrop piece, a plant pot drawn in front of the
// background) that nothing interacts with. Scenery lives in its own list, g_sceneryList, not in g_objects.
//
// Creatures.exe (Creatures 1) scenery (reconstruction): an Object drawn by one Entity (its image, plane and position),
// such as the backdrop pieces. Every scenery object is also in the list g_sceneryList. Members are in src/scenery.cpp;
// the DECLARE_SERIAL members are written out.
#pragma once
#include "object.h"

#pragma pack(push, 1)
// Scenery: see scenery.cpp.
class Scenery : public Object {  // 0x4c bytes, vtable 0x004334a8, CRuntimeClass 0x00438ff8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040a850
    static const CRuntimeClass classScenery;         // 0x00438ff8 (its _GetBaseClass, 0x0040a8c0, returns RUNTIME_CLASS(Object))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040a8f0

    Entity* m_entity;  // +0x48 the image, plane and position

    Scenery();                                                          // 0x0040cd30
    Scenery(int fileId, int count, BYTE pose, int x, int y, int plane);  // 0x0040ce20 (the gallery: Object's constructor)
    virtual ~Scenery();                     // 0x0040cee0 (scalar deleting destructor 0x0040ce00, vtable +0x04)
    virtual void Serialize(CArchive& ar);   // 0x0040b1e0, vtable +0x08
    virtual void MoveBy(int dx, int dy);    // +0x50 0x0040cfa0
    virtual void MoveTo(int x, int y);      // +0x54 0x0040cf80
    virtual void MoveToAndRedraw(int x, int y);  // +0x5c 0x0040cfc0 redraws the old and the new rectangle
    virtual void GetRect(RECT* rect);       // +0x68 0x0040d090
    virtual int GetPlane();                 // +0x6c 0x0040d0a0
    virtual int GetX();                     // +0x78 0x0040cda0
    virtual int GetY();                     // +0x7c 0x0040cdb0
    virtual int GetWidth();                 // +0x80 0x0040cdc0 the current image's width
    virtual int GetHeight();                // +0x84 0x0040cde0

    void Init();                            // 0x0040ccf0 the members (both constructors)
};
#pragma pack(pop)

extern CObArray g_sceneryList;  // 0x0043a7c0 every scenery object
VALIDATE_SIZE(Scenery, 0x4c);
VALIDATE_OFFSET(Scenery, m_entity, 0x48);
