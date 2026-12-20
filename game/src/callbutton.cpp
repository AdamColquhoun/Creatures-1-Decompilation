// ---- Overview (plain English) ----
// A CallButton is the button on each floor of a lift shaft. Building it registers its room's floor with the
// lift built just before it (g_lastLift). Activating it (by a creature or the hand) lights it up (state 1)
// and queues a call; when the lift arrives the lift calls Release(), which switches it off again.
//
// Creatures.exe (Creatures 1) lift call button (reconstruction). Class declaration: src/simpleobject.h.
// Expanded from IMPLEMENT_SERIAL(CallButton, SimpleObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040e810 scalar deleting destructor (the implicit destructor),
// 0x0040ab00 / 0x0040ab10 the AFX_CLASSINIT initializer (static object below), EH unwind funclets.
#include <windows.h>
#include "simpleobject.h"
#include "lift.h"

// RE_CLASS(CallButton)
// RE_HOOK(CreateObject, 0x0040aa80)
// RE_HOOK(GetRuntimeClass, 0x0040ab20)
// RE_HOOK(Serialize, 0x0040b510)
// RE_HOOK(Init, 0x0040e790)
// RE_HOOK(CallButton, 0x0040e7a0)
// RE_HOOK(CallButton, 0x0040e880)
// RE_HOOK(Initialise, 0x0040e920)
// RE_HOOK(HandleActivate1, 0x0040e950)
// RE_HOOK(HandleActivate2, 0x0040e9a0)
// RE_HOOK(Release, 0x0040e9b0)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall CallButton_GetBaseClass()  // 0x0040aaf0
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass CallButton::classCallButton = {
    "CallButton", sizeof(CallButton), 1, &CallButton::CreateObject, &CallButton_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CallButton(RUNTIME_CLASS(CallButton));

// Factory used by MFC when loading a CallButton from a save file.
// 0x0040aa80
CObject* __stdcall CallButton::CreateObject()
{
    return new CallButton;
}

// Returns the MFC run-time type information for CallButton.
// 0x0040ab20
CRuntimeClass* CallButton::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCallButton;
}

// Reads a CallButton pointer from a save file.
// 0x0040ab30 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, CallButton*& pOb)
{
    pOb = (CallButton*)ar.ReadObject(RUNTIME_CLASS(CallButton));
    return ar;
}

// Saves / loads a call button: the SimpleObject part, then its lift (object ref) and its floor number (1).
// 0x0040b510
void CallButton::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (ar.IsStoring()) {
        ar << m_lift;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur++ = m_floor;
        return;
    }
    ar >> m_lift;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_floor = *ar.m_lpBufCur++;
}

// The floor is not known yet (0xff) until Initialise registers it with the lift.
// 0x0040e790
void CallButton::Init()
{
    m_floor = 0xff;
}

// Creates an empty call button (used when loading a save file).
// 0x0040e7a0
CallButton::CallButton()
{
    Init();
}

// Creates a call button: classifier 2 2 0, attribute 4 (can be activated), click action "activate 1" in state 0
// only, and creatures may activate it (flag 1). It belongs to the most recently built lift.
// 0x0040e880
CallButton::CallButton(int fileId, int index, int count, int x, int y, int plane)
    : SimpleObject(fileId, index, count, FALSE, x, y, plane, 4, 0x02020000, 0, 0xff, 0xff, 1)
{
    Init();
    // REVIEW-BUG R-GC-55: if no lift has been built yet, g_lastLift is NULL and Initialise crashes when it asks
    // the lift for a floor.
    m_lift = g_lastLift;
}

// After the creation script: registers this button's floor with its lift (first time only), then initialises.
// 0x0040e920
void CallButton::Initialise()
{
    if (m_floor == 0xff) {
        int y = GetY();
        int x = GetX();
        m_floor = (BYTE)m_lift->AddFloor(x, y);
    }
    Object::Initialise();
}

// Activate: if the button is not already lit and the lift is not already standing at this floor, light it
// (state 1, event script 1) and queue a call. Pressing a lit button just gives a creature a neutral stimulus.
// 0x0040e950
void CallButton::HandleActivate1(Message* message)
{
    if (m_value22 != 0) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    if (!m_lift->IsAtFloor(m_floor)) {
        SimpleObject::HandleActivate1(message);
        m_lift->AddCall(this);
    }
}

// Activate 2 does the same as activate 1.
// 0x0040e9a0
void CallButton::HandleActivate2(Message* message)
{
    HandleActivate1(message);
}

// Called by the lift when it arrives (or cannot take the call): the button goes dark (state 0, event script 0).
// 0x0040e9b0
void CallButton::Release()
{
    m_value22 = 0;
    FireScript(0, this, FALSE);
}
