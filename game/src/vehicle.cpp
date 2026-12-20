// ---- Overview (plain English) ----
// A Vehicle is a compound object that can move by itself and carry passengers: the cable car, the submarine,
// the lift (which derives from it). Scripts give it a velocity (CAOS XVEC / YVEC); every tick it moves,
// takes whatever it carries along, and stops when it bumps into the edge of its allowed area or into the
// ground, running its "bump" script (event 6). Creatures and objects inside its cabin rectangle ride with it.
// Positions and velocities are 8.8 fixed point (256 = one pixel) so slow speeds are possible.
//
// Creatures.exe (Creatures 1) vehicle (reconstruction). Class declaration: src/vehicle.h.
// Expanded from IMPLEMENT_SERIAL(Vehicle, CompoundObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040f9b0 scalar deleting destructor (the implicit destructor),
// 0x0040ad50 / 0x0040ad60 the AFX_CLASSINIT initializer (static object below), EH unwind funclets (0x0040f99c,
// 0x0040fa0a, 0x0040fa8e).
#include <windows.h>
#include "vehicle.h"
#include "entity.h"
#include "display.h"
#include "mapdata.h"

// RE_CLASS(Vehicle)
// RE_HOOK(CreateObject, 0x0040acd0)
// RE_HOOK(GetRuntimeClass, 0x0040ad70)
// RE_HOOK(Serialize, 0x0040b890)
// RE_HOOK(Init, 0x0040f8f0)
// RE_HOOK(Vehicle, 0x0040f940)
// RE_HOOK(Vehicle, 0x0040fa20)
// RE_HOOK(Initialise, 0x0040faa0)
// RE_HOOK(SyncPosition, 0x0040fac0)
// RE_HOOK(GetCabinRect, 0x0040faf0)
// RE_HOOK(GetDropPlane, 0x0040fb50)
// RE_HOOK(PickUpPassengers, 0x0040fb70)
// RE_HOOK(DropPassengers, 0x0040fbf0)
// RE_HOOK(UpdateSound, 0x0040fc40)
// RE_HOOK(HandleActivate1, 0x0040ff20)
// RE_HOOK(HandleActivate2, 0x0040ffa0)
// RE_HOOK(HandleDeactivate, 0x00410020)
// RE_HOOK(Stop, 0x00410080)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall Vehicle_GetBaseClass()  // 0x0040ad40
{
    return RUNTIME_CLASS(CompoundObject);
}

const CRuntimeClass Vehicle::classVehicle = {
    "Vehicle", sizeof(Vehicle), 1, &Vehicle::CreateObject, &Vehicle_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Vehicle(RUNTIME_CLASS(Vehicle));

// Factory used by MFC when loading a Vehicle from a save file.
// 0x0040acd0
CObject* __stdcall Vehicle::CreateObject()
{
    return new Vehicle;
}

// Returns the MFC run-time type information for Vehicle.
// 0x0040ad70
CRuntimeClass* Vehicle::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classVehicle;
}

// Saves / loads a vehicle: the CompoundObject part, then velocity x, y, fixed-point position x, y (4 bytes
// each), the cabin rectangle (16) and the last bump flags (4).
// 0x0040b890
void Vehicle::Serialize(CArchive& ar)
{
    CompoundObject::Serialize(ar);
    if (ar.IsStoring())
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_velocityX;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_velocityY;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_fixedX;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_fixedY;
        ar.m_lpBufCur += 4;

        ar.Write(&m_cabin, 16);

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_bumps;
        ar.m_lpBufCur += 4;
        return;
    }

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_velocityX = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_velocityY = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_fixedX = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_fixedY = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    ar.Read(&m_cabin, 16);

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_bumps = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;
}

// Default members: not moving, empty cabin, and attribute 8 (it is a container that can carry things).
// 0x0040f8f0
void Vehicle::Init()
{
    m_velocityX = 0;
    m_velocityY = 0;
    m_fixedX = 0;
    m_fixedY = 0;
    m_bumps = 0;
    m_cabin.left = 0;
    m_cabin.top = 0;
    m_cabin.right = 0;
    m_cabin.bottom = 0;
    m_attributes |= 8;
}

// Creates an empty vehicle (used when loading a save file).
// 0x0040f940
Vehicle::Vehicle()
{
    Init();
}

// Creates a vehicle using sprite file fileId (its parts and cabin are set up by its script).
// 0x0040fa20
Vehicle::Vehicle(int fileId, int index, int count)
    : CompoundObject(fileId, index, count, FALSE)
{
    Init();
}

// After the creation script: take the fixed-point position from where the object actually is, then the
// usual initialisation.
// 0x0040faa0
void Vehicle::Initialise()
{
    SyncPosition();
    Object::Initialise();
}

// Sets the precise (fixed point) position from the pixel position of part 0.
// 0x0040fac0
void Vehicle::SyncPosition()
{
    m_fixedX = GetX() << 8;
    m_fixedY = GetY() << 8;
}

// The cabin (where passengers ride) in world coordinates: the cabin rectangle is stored relative to part 0.
// 0x0040faf0
void Vehicle::GetCabinRect(RECT* rect)
{
    rect->left = m_cabin.left;
    rect->top = m_cabin.top;
    rect->right = m_cabin.right;
    rect->bottom = m_cabin.bottom;
    Entity* entity = m_parts[0].entity;
    int x = entity->m_x;
    int y = entity->m_y;
    rect->left = rect->left + x;
    rect->right = rect->right + x;
    rect->top = rect->top + y;
    rect->bottom = rect->bottom + y;
}

// The drawing plane for an object dropped into the cabin: 5 in front of part 0 if part 1 is drawn in front of
// part 0, otherwise 5 behind it, so the passenger appears between the vehicle's back and front parts.
// 0x0040fb50
int Vehicle::GetDropPlane()
{
    // REVIEW-BUG R-GC-47: assumes the vehicle has a part 1; for a vehicle built with only one part,
    // m_parts[1].entity is NULL and dropping an object into it crashes.
    int plane = m_parts[0].entity->m_plane;
    if (plane < m_parts[1].entity->m_plane) {
        return plane + 5;
    }
    return plane - 5;
}

// GPAS: sends a pick-up message (4) to every creature that overlaps the cabin and is not already riding.
// (Only creatures; objects get in by being dropped into the cabin.)
// 0x0040fb70
void Vehicle::PickUpPassengers()
{
    RECT cabin;
    int i = 0;
    GetCabinRect(&cabin);
    if (0 < g_creatures.GetSize()) {
        do {
            Object* creature = (Object*)g_creatures[i];
            RECT rect;
            creature->GetRect(&rect);
            if (creature->m_carrier != this) {
                if (WorldRectsOverlap(&cabin, &rect) != 0) {
                    PostObjectMessage(this, creature, 4, 0, 0, 0);
                }
            }
            i++;
        } while (i < g_creatures.GetSize());
    }
}

// DPAS: sends a drop message (5) to every creature riding in this vehicle.
// 0x0040fbf0
void Vehicle::DropPassengers()
{
    int i = 0;
    if (0 < g_creatures.GetSize()) {
        do {
            Object* creature = (Object*)g_creatures[i];
            if (creature->m_carrier == this) {
                PostObjectMessage(this, creature, 5, 0, 0, 0);
            }
            i++;
        } while (i < g_creatures.GetSize());
    }
}

// Called every tick: updates the sound and the timer script, then, if the vehicle is moving, works out the new
// position, checks for bumps, and moves itself and everything it carries.
// 0x0040fc40
void Vehicle::UpdateSound()
{
    int i;
    int x;
    int y;
    int oldX;
    int oldY;
    int groundLeft;
    int groundRight;
    int right;
    int bottom;
    int dx;
    int dy;
    int n;
    DWORD oldBumps;
    DWORD bumps;
    BYTE attributes;
    CompoundPart* part;

    Object::UpdateSound();

    if (0 < m_value3f && (--m_value43) < 1) {
        FireScript(9, this, FALSE);
        m_value43 = m_value3f;
    }

    // Not moving: just animate (and repaint) the parts.
    if (m_velocityX == 0 && m_velocityY == 0) {
        i = 0;
        if (m_partCount < 1) {
            return;
        }
        part = m_parts;
        do {
            if (part->entity != NULL) {
                part->entity->AnimateAndRedraw();
            }
            part++;
            i++;
        } while (i < m_partCount);
        return;
    }

    i = 0;
    if (0 < m_partCount) {
        part = m_parts;
        do {
            if (part->entity != NULL) {
                part->entity->Animate();
            }
            part++;
            i++;
        } while (i < m_partCount);
    }

    // Advance the fixed-point position; >> 8 gives whole pixels.
    m_fixedX = m_velocityX + m_fixedX;
    x = m_fixedX >> 8;
    m_fixedY = m_fixedY + m_velocityY;
    y = m_fixedY >> 8;
    WrapX(&x);

    oldX = GetX();
    oldY = GetY();
    if (oldX == x && oldY == y) {
        goto done_move;
    }

    // Collision test. Attribute 0x40: stay inside m_limits (the room); attribute 0x80: collide with the ground
    // profile of the world (m_ground holds the ground height for every 32-pixel column). Bump bits: 1 left,
    // 2 right, 4 top, 8 bottom.
    oldBumps = m_bumps;
    m_bumps = 0;
    attributes = m_attributes;
    if ((attributes & 0x40) == 0) {
        if ((attributes & 0x80) != 0) {
            groundLeft = g_mapData->m_ground[x / 32];
            right = GetWidth() + x;
            if (0x209f < right) {
                right = right - 0x20a0;
            }
            groundRight = g_mapData->m_ground[right / 32];
            bottom = GetHeight() + y;
            // The gotos are the compiler's layout of this logic: both bottom corners below the ground = landed (8);
            // only the left corner = bumped into ground rising on the left (1); only the right one = rising on the
            // right (2); above the top of the world = 4.
            if (bottom < groundLeft) {
check_right:
                if (bottom < groundRight) {
                    if (y < 0) {
                        goto set_top;
                    }
                    goto after_bumps;
                }
                bumps = m_bumps | 2;
            } else if (bottom < groundRight) {
                if (bottom < groundLeft) {
                    goto check_right;
                }
                bumps = m_bumps | 1;
            } else {
                bumps = m_bumps | 8;
            }
store_bumps:
            m_bumps = bumps;
        }
    } else {
        if (x < m_limits.left) {
            m_bumps = 1;
        } else {
            if (m_limits.right < x + GetWidth()) {
                m_bumps = m_bumps | 2;
            }
        }
        if (y < m_limits.top) {
set_top:
            bumps = m_bumps | 4;
            goto store_bumps;
        }
        if (m_limits.bottom < GetHeight() + y) {
            bumps = m_bumps | 8;
            goto store_bumps;
        }
    }
after_bumps:
    // Only a NEW bump stops the vehicle: it gets velocity 0 and its bump script (event 6) runs.
    // REVIEW-QUIRK R-GC-48: because the test is "the bump flags changed", a vehicle that is restarted into the
    // same wall or ground it is already touching has the same flags as before, so it is not stopped again and
    // drives straight through.
    if (m_bumps != 0 && oldBumps != m_bumps) {
        m_velocityY = 0;
        m_velocityX = 0;
        SyncPosition();
        FireScript(6, this, FALSE);
        return;
    }

done_move:
    // Move every object riding in it by the same amount (they are moved without their own repaint), then
    // move the vehicle itself and repaint.
    if (oldX != x || oldY != y) {
        dx = x - oldX;
        dy = y - oldY;
        i = 0;
        n = 0;
        if (0 < g_objects.GetSize()) {
            do {
                Object* object = (Object*)g_objects[i];
                if (object->m_carrier == this) {
                    object->MoveBy(dx, dy);
                    object->RecalcLimits();
                }
                i++;
                n++;
            } while (n < g_objects.GetSize());
        }
        MoveByAndRedraw(dx, dy);
    }
}

// Activate 1: if not already in state 1 (and a creature is allowed to), go to state 1 and run event script 1,
// which normally sets the velocity. Otherwise a creature just gets a neutral stimulus.
// 0x0040ff20
void Vehicle::HandleActivate1(Message* message)
{
    if (m_value22 == 1) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 && m_hotspotFunctions[0] == -1) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    m_value22 = 1;
    SyncPosition();
    FireScript(1, message->m_from, FALSE);
}

// Activate 2: the same with state 2 and event script 2.
// 0x0040ffa0
void Vehicle::HandleActivate2(Message* message)
{
    if (m_value22 == 2) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 && m_hotspotFunctions[1] == -1) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    m_value22 = 2;
    SyncPosition();
    FireScript(2, message->m_from, FALSE);
}

// Deactivate: stops the vehicle (if allowed), see Stop.
// 0x00410020
void Vehicle::HandleDeactivate(Message* message)
{
    if (m_value22 == 0) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 && m_hotspotFunctions[2] == -1) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    Stop();
}

// Stops moving; if the vehicle was active, it goes to state 0, runs event script 0 and is repainted.
// 0x00410080
void Vehicle::Stop()
{
    m_velocityY = 0;
    m_velocityX = 0;
    SyncPosition();
    if (m_value22 != 0) {
        m_value22 = 0;
        FireScript(0, this, FALSE);
        Redraw();
    }
}
