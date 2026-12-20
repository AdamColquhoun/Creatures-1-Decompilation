// ---- Overview (plain English) ----
// Declares Vehicle: a compound object that moves by itself and carries passengers in its cabin (the cable car,
// the submarine; Lift derives from it).
//
// Creatures.exe (Creatures 1) vehicle (reconstruction): a CompoundObject that moves by a velocity in 8.8 fixed point,
// stops (script event 6) when it bumps into its limits or the floor, and carries the objects whose carrier it is
// (the passengers it picks up from its cabin). Members are in src/vehicle.cpp; the DECLARE_SERIAL members are
// written out.
#pragma once
#include "compoundobject.h"

#pragma pack(push, 1)
// Vehicle: see vehicle.cpp.
class Vehicle : public CompoundObject {  // 0x160 bytes, vtable 0x004338d0, CRuntimeClass 0x00439088
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040acd0
    static const CRuntimeClass classVehicle;         // 0x00439088 (its _GetBaseClass, 0x0040ad40, returns RUNTIME_CLASS(CompoundObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040ad70

    int m_velocityX;     // +0x13c pixels per update, 8.8 fixed point
    int m_velocityY;     // +0x140
    int m_fixedX;        // +0x144 the position, 8.8 fixed point
    int m_fixedY;        // +0x148
    RECT m_cabin;        // +0x14c relative to part 0: where passengers ride
    DWORD m_bumps;       // +0x15c the sides it touched in the last move: 1 left, 2 right, 4 top, 8 bottom

    Vehicle();                                  // 0x0040f940
    Vehicle(int fileId, int index, int count);  // 0x0040fa20
    // no destructor of its own: the scalar deleting destructor 0x0040f9b0 (vtable +0x04) only runs ~CompoundObject
    virtual void Serialize(CArchive& ar);              // 0x0040b890, vtable +0x08
    virtual void HandleActivate1(Message* message);    // +0x14 0x0040ff20 starts it (script event 1)
    virtual void HandleActivate2(Message* message);    // +0x18 0x0040ffa0 (script event 2)
    virtual void HandleDeactivate(Message* message);   // +0x1c 0x00410020 stops it
    virtual void Initialise();                         // +0x34 0x0040faa0
    virtual void UpdateSound();                        // +0xa0 0x0040fc40 moves it (and its passengers) one step
    void Init();                      // 0x0040f8f0
    void SyncPosition();              // 0x0040fac0 the fixed-point position from GetX / GetY
    void GetCabinRect(RECT* rect);    // 0x0040faf0 the cabin in world coordinates
    int GetDropPlane();               // 0x0040fb50 a plane next to the cabin's (5 nearer or farther than its back)
    void PickUpPassengers();          // 0x0040fb70 pick-up messages to the creatures in the cabin
    void DropPassengers();            // 0x0040fbf0 drop messages to the creatures it carries
    void Stop();                      // 0x00410080
};
#pragma pack(pop)
VALIDATE_OFFSET(Vehicle, m_velocityX, 0x13c);
VALIDATE_OFFSET(Vehicle, m_cabin, 0x14c);
VALIDATE_OFFSET(Vehicle, m_bumps, 0x15c);
VALIDATE_SIZE(Vehicle, 0x160);
