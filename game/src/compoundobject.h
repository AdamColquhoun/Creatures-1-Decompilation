// ---- Overview (plain English) ----
// Declares CompoundObject: an object made of up to 10 sprites ("parts") that move together, with up to 6
// clickable hotspots (for example the buttons of a machine). Vehicle and Lift derive from it.
//
// Creatures.exe (Creatures 1) compound object (reconstruction): an Object drawn by up to 10 entities ("parts"), each at
// an offset from part 0, with up to 6 hotspot rectangles (relative to part 0) and the hotspot each of its 6 functions
// uses (activate 1 / activate 2 / deactivate, for creatures 0..2 and for the hand 3..5). Members are in
// src/compoundobject.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "object.h"

#pragma pack(push, 1)
// One part: its sprite and where it sits relative to part 0.
struct CompoundPart {  // 12 bytes
    Entity* entity;    // +0x00 NULL: no part
    int dx;            // +0x04 offset from part 0's position (part 0's own is 0)
    int dy;            // +0x08
};

// CompoundObject: see compoundobject.cpp.
class CompoundObject : public Object {  // 0x13c bytes, vtable 0x00433820, CRuntimeClass 0x00439070
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040ac20
    static const CRuntimeClass classCompoundObject;  // 0x00439070 (its _GetBaseClass, 0x0040ac90, returns RUNTIME_CLASS(Object))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040acc0

    int m_partCount;              // +0x48 1 + the highest part index added
    CompoundPart m_parts[10];     // +0x4c
    RECT m_hotspots[6];           // +0xc4 relative to part 0 (left -1: unused)
    // Functions 0-2 are what creatures can do (activate 1, activate 2, deactivate), 3-5 the same for the hand;
    // each holds the index of the hotspot that triggers it.
    int m_hotspotFunctions[6];    // +0x124 the hotspot (index into m_hotspots) of each function, -1 none

    CompoundObject();                                                // 0x0040eea0
    CompoundObject(int fileId, int index, int count, BOOL locked);  // 0x0040efc0
    virtual ~CompoundObject();                         // 0x0040f060 (scalar deleting destructor 0x0040efa0, vtable +0x04)
    virtual void Serialize(CArchive& ar);              // 0x0040b670, vtable +0x08
    virtual void HandleActivate1(Message* message);    // +0x14 0x0040f440
    virtual void HandleActivate2(Message* message);    // +0x18 0x0040f4e0
    virtual void HandleDeactivate(Message* message);   // +0x1c 0x0040f580
    virtual void HandleHit(Message* message);          // +0x28 0x0040f620
    virtual void MoveBy(int dx, int dy);               // +0x50 0x0040f190 every part
    virtual void MoveTo(int x, int y);                 // +0x54 0x0040f1e0 every part, at its offset
    virtual void MoveByAndRedraw(int dx, int dy);      // +0x58 0x0040f230 redraws the union of part 0's old and new rects
    virtual void MoveToAndRedraw(int x, int y);        // +0x5c 0x0040f2f0 redraws part 0's old and new rects
    virtual void GetRect(RECT* rect);                  // +0x68 0x0040f6b0 part 0's
    virtual int GetPlane();                            // +0x6c 0x0040f6c0 part 0's
    virtual int GetActivePose(int x, int y);           // +0x70 0x0040f6d0 the hand function (0..2) whose hotspot holds (x, y), or -1
    virtual void GetCenter(int* x, int* y, int function);  // +0x74 0x0040f760 the middle of the function's hotspot (or of part 0)
    virtual int GetX();                                // +0x78 0x0040ef30 part 0's
    virtual int GetY();                                // +0x7c 0x0040ef40
    virtual int GetWidth();                            // +0x80 0x0040ef50 part 0's current image
    virtual int GetHeight();                           // +0x84 0x0040ef70
    virtual char* SetAnimation(char* text, int part);  // +0x88 0x0040f830
    virtual BOOL IsAnimationDone(int part);            // +0x8c 0x0040f850
    virtual BOOL SetPose(BYTE pose, int part);         // +0x90 0x0040f870 (redraws; always TRUE)
    virtual int GetPose(int part);                     // +0x94 0x0040f890 relative to the part's base pose
    virtual char* TouchAnimation(char* text, int part);  // +0x98 0x0040f8b0
    virtual void SetBasePose(BYTE pose, int part);     // +0x9c 0x0040f8d0
    virtual void UpdateSound();                        // +0xa0 0x0040f650 the timer script and the parts' animations
    virtual void Update();                             // +0xa4 0x0040ef20 nothing
    void Init();                                                       // 0x0040ee50
    void AddPart(int index, int dx, int dy, BYTE pose, int plane);     // 0x0040f0e0 a new entity on the object's gallery
    void Redraw();                                                     // 0x0040f3d0 part 0's rect
};
#pragma pack(pop)
VALIDATE_OFFSET(CompoundObject, m_partCount, 0x48);
VALIDATE_OFFSET(CompoundObject, m_parts, 0x4c);
VALIDATE_OFFSET(CompoundObject, m_hotspots, 0xc4);
VALIDATE_OFFSET(CompoundObject, m_hotspotFunctions, 0x124);
VALIDATE_SIZE(CompoundObject, 0x13c);
