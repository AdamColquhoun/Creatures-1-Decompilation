// ---- Overview (plain English) ----
// Declares Lift: a vehicle that only moves up and down between fixed floors and answers the call buttons on
// those floors, like a real elevator.
//
// Creatures.exe (Creatures 1) lift (reconstruction): a Vehicle that moves up and down between up to 8 floors (the
// bottoms of the rooms its CallButtons are in) and serves the queued calls of those buttons, nearest floor first.
// Members are in src/lift.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "vehicle.h"

class CallButton;  // src/simpleobject.h

#pragma pack(push, 1)
// Lift: see lift.cpp.
class Lift : public Vehicle {  // 0x1ad bytes, vtable 0x00433980, CRuntimeClass 0x004390a0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040ad80
    static const CRuntimeClass classLift;            // 0x004390a0 (its _GetBaseClass, 0x0040adf0, returns RUNTIME_CLASS(Vehicle))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040ae20

    int m_floors[8];           // +0x160 the y of each floor (the bottom of its room)
    int m_floorCount;          // +0x180
    int m_currentFloor;        // +0x184 the floor it is at, or moving to
    CallButton* m_calls[8];    // +0x188 queued calls (NULL: a free slot; ServeNextCall only looks at the first 4)
    int m_targetCall;          // +0x1a8 the m_calls index being served, -1 when none
    BYTE m_delay;              // +0x1ac updates to wait before serving the next call

    Lift();                                  // 0x00410100
    Lift(int fileId, int index, int count);  // 0x00410230
    virtual ~Lift();                         // 0x00410170 (scalar deleting destructor 0x004101c0, vtable +0x04)
    virtual void Serialize(CArchive& ar);              // 0x0040ba80, vtable +0x08
    virtual void HandleActivate1(Message* message);    // +0x14 0x004104d0 up one floor (script event 1)
    virtual void HandleActivate2(Message* message);    // +0x18 0x00410530 down one floor (script event 2)
    virtual void HandleDeactivate(Message* message);   // +0x1c 0x00410590 only stimulates a creature
    virtual void Initialise();                         // +0x34 0x004102b0 snaps to the floor of the room it is in
    virtual void UpdateSound();                        // +0xa0 0x00410400 stops at the target floor, then moves
    virtual void Update();                             // +0xa4 0x004104a0 waits, then serves the next call
    void Init();                       // 0x004100c0
    int AddFloor(int x, int y);        // 0x00410360 adds the floor of the room at (x, y); returns its index
    void AddCall(CallButton* button);  // 0x004105c0 queues the call (8 at most; a full queue releases the button)
    void ServeNextCall();              // 0x00410600 heads for the nearest called floor
    BOOL IsAtFloor(int floor);         // 0x004106d0 stopped (not moving up or down) at that floor
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, Lift*& pOb);  // 0x0040ae30 (IMPLEMENT_SERIAL)
extern Lift* g_lastLift;  // 0x004390e8 the last lift built (set by Lift::Init); new CallButtons call it
VALIDATE_OFFSET(Lift, m_floors, 0x160);
VALIDATE_OFFSET(Lift, m_floorCount, 0x180);
VALIDATE_OFFSET(Lift, m_currentFloor, 0x184);
VALIDATE_OFFSET(Lift, m_calls, 0x188);
VALIDATE_OFFSET(Lift, m_targetCall, 0x1a8);
VALIDATE_OFFSET(Lift, m_delay, 0x1ac);
VALIDATE_SIZE(Lift, 0x1ad);
