// ---- Overview (plain English) ----
// The Lift is an elevator: a vehicle that moves only up and down between up to 8 floors. Each floor is
// registered by a CallButton placed in that room. Pressing a button queues a call; when the lift is idle it
// goes to the nearest called floor, stops when its cabin floor lines up with the room floor, and releases
// the button. Creatures (or the hand) can also send it up (activate 1) or down (activate 2) one floor.
// The scripts do the actual moving (they set the vertical speed); this class decides where to go and when
// to stop. OBV0 acts as a "busy" flag: while it is not 0 the lift ignores calls and requests.
//
// Creatures.exe (Creatures 1) lift (reconstruction). Class declaration: src/lift.h.
// Expanded from IMPLEMENT_SERIAL(Lift, Vehicle, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004101c0 scalar deleting destructor, 0x0040ae00 / 0x0040ae10 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x0041015c / 0x004101b1 / 0x0041021a / 0x0041029c.
#include <windows.h>
#include "lift.h"
#include "simpleobject.h"
#include "mapdata.h"

// RE_CLASS(Lift)
// RE_HOOK(CreateObject, 0x0040ad80)
// RE_HOOK(GetRuntimeClass, 0x0040ae20)
// RE_HOOK(Serialize, 0x0040ba80)
// RE_HOOK(Init, 0x004100c0)
// RE_HOOK(Lift, 0x00410100)
// RE_HOOK(~Lift, 0x00410170)
// RE_HOOK(Lift, 0x00410230)
// RE_HOOK(Initialise, 0x004102b0)
// RE_HOOK(AddFloor, 0x00410360)
// RE_HOOK(UpdateSound, 0x00410400)
// RE_HOOK(Update, 0x004104a0)
// RE_HOOK(HandleActivate1, 0x004104d0)
// RE_HOOK(HandleActivate2, 0x00410530)
// RE_HOOK(HandleDeactivate, 0x00410590)
// RE_HOOK(AddCall, 0x004105c0)
// RE_HOOK(ServeNextCall, 0x00410600)
// RE_HOOK(IsAtFloor, 0x004106d0)

// The last lift created: a call button built afterwards belongs to it (so a world's scripts must build each
// lift right before its buttons).
Lift* g_lastLift;  // 0x004390e8

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall Lift_GetBaseClass()  // 0x0040adf0
{
    return RUNTIME_CLASS(Vehicle);
}

const CRuntimeClass Lift::classLift = {
    "Lift", sizeof(Lift), 1, &Lift::CreateObject, &Lift_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Lift(RUNTIME_CLASS(Lift));

// Factory used by MFC when loading a Lift from a save file.
// 0x0040ad80
CObject* __stdcall Lift::CreateObject()
{
    return new Lift;
}

// Returns the MFC run-time type information for Lift.
// 0x0040ae20
CRuntimeClass* Lift::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classLift;
}

// Reads a Lift pointer from a save file.
// 0x0040ae30 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, Lift*& pOb)
{
    pOb = (Lift*)ar.ReadObject(RUNTIME_CLASS(Lift));
    return ar;
}

// Saves / loads a lift: the Vehicle part, then floor count, current floor, the call being served (4 each), the
// delay (1), and for each of the 8 slots the floor's y (4) and the queued call button (object ref).
// 0x0040ba80
void Lift::Serialize(CArchive& ar)
{
    Vehicle::Serialize(ar);

    if (!ar.IsStoring())
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_floorCount = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_currentFloor = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_targetCall = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_delay = *ar.m_lpBufCur;
        ar.m_lpBufCur += 1;

        int i = 0;
        do
        {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            m_floors[i] = *(int*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            ar >> m_calls[i];
            i++;
        } while (i < 8);
        return;
    }

    int value = m_floorCount;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_currentFloor;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    value = m_targetCall;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;

    BYTE delay = m_delay;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.Flush();
    *ar.m_lpBufCur = delay;
    ar.m_lpBufCur += 1;

    int i = 0;
    do
    {
        value = m_floors[i];
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(int*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;
        ar.WriteObject((CObject*)m_calls[i]);
        i++;
    } while (i < 8);
}

// Default members; also records this lift as g_lastLift for the call buttons that follow.
// 0x004100c0
void Lift::Init()
{
    g_lastLift = this;
    m_targetCall = -1;
    // Clear attributes 0x40 and 0x80: a lift does not use the vehicle's bump tests, it stops at its floors itself.
    m_attributes &= 0x3f;
    m_floorCount = 0;
    m_currentFloor = 0;
    m_delay = 0;
    for (int i = 0; i < 8; i++)
        m_calls[i] = NULL;
}

// Creates an empty lift (used when loading a save file).
// 0x00410100
Lift::Lift()
{
    Init();
}

// Nothing extra to free.
// 0x00410170
Lift::~Lift()
{
}

// Creates a lift using sprite file fileId.
// 0x00410230
Lift::Lift(int fileId, int index, int count)
    : Vehicle(fileId, index, count)
{
    Init();
}

// After the creation script: snaps the lift so that its cabin floor sits on the floor of the room its middle
// is in, then the usual initialisation.
// 0x004102b0
void Lift::Initialise()
{
    RECT rect;
    POINT center;

    GetRect(&rect);
    int i = 0;
    if (0 < g_mapData->m_roomCount) {
        center.x = rect.left + (rect.right - rect.left) / 2;
        center.y = (rect.bottom - rect.top) / 2 + rect.top;
        // If the middle is in several (overlapping) rooms, each match moves it again and the last one wins.
        do {
            if (PtInRect(&g_mapData->m_rooms[i].m_rect, center)) {
                MoveToAndRedraw(rect.left, g_mapData->m_rooms[i].m_rect.bottom - m_cabin.bottom);
            }
            i++;
        } while (i < g_mapData->m_roomCount);
    }
    Object::Initialise();
}

// Registers a new floor: the bottom of the room at x, y (where a call button is). If the lift is currently in
// that room, that becomes its current floor. Returns the floor's number.
// 0x00410360
int Lift::AddFloor(int x, int y)
{
    RECT rect;
    GetRect(&rect);
    Room* room = g_mapData->RoomAt(x, y);
    // REVIEW-BUG R-GC-49: neither the room nor the count is checked. A button outside every room makes RoomAt
    // return NULL (crash), and a 9th button writes past m_floors[8] into m_floorCount itself.
    m_floors[m_floorCount] = room->m_rect.bottom;
    int centerY = GetHeight() / 2 + GetY();
    int centerX = GetWidth() / 2 + GetX();
    if (g_mapData->RoomAt(centerX, centerY) == room) {
        m_currentFloor = m_floorCount;
    }
    return m_floorCount++;
}

// Called every tick: while moving, checks whether the cabin floor has reached the target floor; if so it stops,
// releases the call button it was serving and waits one tick. Then the normal vehicle movement.
// 0x00410400
void Lift::UpdateSound()
{
    if (m_value22 != 0) {
        int y = GetY();
        int step = m_velocityY >> 8;
        if (step == 0) {
            step = 1;
        }
        // "Reached" means: in the same band of `step` pixels as the floor (step = whole pixels moved per tick), so a
        // lift moving several pixels a tick still notices it passed the floor line.
        // REVIEW-BUG R-GC-50: with a speed that is not a whole number of pixels (8.8 fixed point), the lift moves
        // step or step + 1 pixels per tick going down, so it can jump over a band and miss its floor; it then keeps
        // going until it bumps into something.
        if (m_floors[m_currentFloor] / step == (m_cabin.bottom + y) / step) {
            Stop();
            if (m_targetCall != -1) {
                // REVIEW-BUG R-GC-51: the call button is used without any check that it still exists. Neither Lift nor
                // CallButton reports its pointers in References / ForgetReferences, so if a button (or the lift a button
                // points to) is killed, it can be deleted while still referenced, and this call uses freed memory.
                m_calls[m_targetCall]->Release();
                m_calls[m_targetCall] = NULL;
                m_targetCall = -1;
            }
            m_delay = 1;
        }
    }
    Vehicle::UpdateSound();
}

// Called every tick: after the short delay, if the lift is idle and not busy (OBV0 = 0), serves the next call.
// 0x004104a0
void Lift::Update()
{
    if (m_delay != 0) {
        m_delay--;
        return;
    }
    if (m_value22 == 0 && m_objectVars[0] == 0) {
        ServeNextCall();
    }
}

// Activate 1: go up one floor if idle, not busy and not at the top; runs event script 1, which starts it.
// Otherwise a creature that asked just gets a neutral stimulus.
// 0x004104d0
void Lift::HandleActivate1(Message* message)
{
    if (m_value22 == 0 && m_objectVars[0] == 0 && m_currentFloor < m_floorCount - 1) {
        m_value22 = 1;
        m_currentFloor++;
        SyncPosition();
        FireScript(1, message->m_from, FALSE);
        return;
    }
    StimulateCreature(this, message->m_from, 0);
}

// Activate 2: go down one floor if possible; runs event script 2.
// 0x00410530
void Lift::HandleActivate2(Message* message)
{
    // REVIEW-QUIRK R-GC-52: the state is set to 1 even when going down (Vehicle uses 2 for activate 2). Harmless,
    // since IsAtFloor treats 1 and 2 alike, but a script reading ACTV cannot tell the direction.
    if (m_value22 == 0 && m_objectVars[0] == 0 && m_currentFloor > 0) {
        m_value22 = 1;
        m_currentFloor--;
        SyncPosition();
        FireScript(2, message->m_from, FALSE);
        return;
    }
    StimulateCreature(this, message->m_from, 0);
}

// Deactivate: a lift cannot be stopped this way; a creature that tries just gets a stimulus.
// 0x00410590
void Lift::HandleDeactivate(Message* message)
{
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
        StimulateCreature(this, message->m_from, 0);
    }
}

// Queues a call from a button in the first free slot; if all 8 are taken the button is released at once.
// 0x004105c0
void Lift::AddCall(CallButton* button)
{
    for (int i = 0; i < 8; i++) {
        if (m_calls[i] == NULL) {
            m_calls[i] = button;
            return;
        }
    }
    button->Release();
}

// Picks the queued call nearest to the current floor, makes that floor the target, and starts the lift up or
// down by sending itself an activate message (the vehicle versions, which run event script 1 or 2).
// 0x00410600
void Lift::ServeNextCall()
{
    m_targetCall = -1;
    int best = 999;
    // REVIEW-BUG R-GC-53: only slots 0-3 are looked at, but AddCall uses all 8. A call that went into slots
    // 4-7 (when 4 calls were already waiting) is never served: its button stays lit forever.
    for (int i = 0; i < 4; i++) {
        if (m_calls[i] != NULL) {
            int distance = abs((int)m_calls[i]->m_floor - m_currentFloor);
            if (distance < best) {
                m_targetCall = i;
                best = distance;
            }
        }
    }
    if (m_targetCall != -1) {
        int from = m_currentFloor;
        m_currentFloor = m_calls[m_targetCall]->m_floor;
        Message message;
        message.m_from = this;
        message.m_to = this;
        // REVIEW-QUIRK R-GC-54: a call for the floor the lift is already on (e.g. a button pressed while the lift
        // was on its way to that same floor) takes the "down" branch: the lift starts its down script and stops
        // again on the next tick.
        if (from < m_currentFloor) {
            message.m_type = 0;
            message.m_param1 = 0;
            message.m_param2 = 0;
            message.m_delay = 0;
            Vehicle::HandleActivate1(&message);
            return;
        }
        message.m_type = 1;
        message.m_param1 = 0;
        message.m_param2 = 0;
        message.m_delay = 0;
        Vehicle::HandleActivate2(&message);
    }
    return;
}

// TRUE if the lift is standing (not moving) at the given floor.
// 0x004106d0
BOOL Lift::IsAtFloor(int floor)
{
    if (m_value22 == 1 || m_value22 == 2 || m_currentFloor != floor) {
        return FALSE;
    }
    return TRUE;
}
