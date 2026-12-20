// ---- Overview (plain English) ----
// Object is the common base of everything that exists in the world: toys, food, machines, lifts, scenery and
// creatures. It holds what all of them share: the classifier (family / genus / species, which also selects
// the object's CAOS event scripts), movement status and the rectangle it may move in, its sprite gallery,
// its three script variables (OBV0-2), its sound, and its place in the global object list g_objects.
// The base versions of most virtual functions do nothing; SimpleObject, CompoundObject, Vehicle, Creature
// and the others override them. Messages (activate, hit, pick up, ...) arrive through HandleMessage.
// The world is 8352 x 1200 pixels (0x20a0 x 0x4b0) and wraps around horizontally.
//
// Creatures.exe (Creatures 1) game object (reconstruction). Class declaration: src/object.h.
// Expanded from IMPLEMENT_SERIAL(Object, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040c170 scalar deleting destructor, 0x0040a800 / 0x0040a810 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x0040a7e2 / 0x0040c07b / 0x0040c208 / 0x0040c282 /
// 0x0040cd8c. Library code: 0x0040bff0 out-of-line CArchive::operator<<(LONG), 0x0040c2e0 / 0x00402960 out-of-line
// CArchive::operator>>(LONG&). The IMPLEMENT_SERIAL blocks of the subclasses (0x0040a850 - 0x0040aef0), their
// Serialize functions (0x0040b1e0 - 0x0040bc70) and 0x0040ccf0 belong to classes 21-29. CreatePointerTool 0x0040bf20 is here.
#include <windows.h>
#include "object.h"
#include "simpleobject.h"
#include "vehicle.h"
#include "gallery.h"
#include "macro.h"
#include "mapdata.h"
#include "display.h"
#include "entity.h"
#include "soundmanager.h"
#include "sfcdoc.h"

// RE_CLASS(Object)
// RE_HOOK(CreateObject, 0x0040a780)
// RE_HOOK(GetRuntimeClass, 0x0040a820)
// RE_HOOK(Serialize, 0x0040af00)
// RE_HOOK(Init, 0x0040bf90)
// RE_HOOK(Object, 0x0040c020)
// RE_HOOK(Object, 0x0040c190)
// RE_HOOK(~Object, 0x0040c210)
// RE_HOOK(AddToList, 0x0040c290)
// RE_HOOK(Initialise, 0x0040c2b0)
// RE_HOOK(RemoveFromList, 0x0040c320)
// RE_HOOK(HandleMessage, 0x0040c360)
// RE_HOOK(HandleActivate1, 0x0040c400)
// RE_HOOK(HandleActivate2, 0x0040c420)
// RE_HOOK(HandleDeactivate, 0x0040c440)
// RE_HOOK(HandleHit, 0x0040c460)
// RE_HOOK(HandlePickup, 0x0040c480)
// RE_HOOK(HandleDrop, 0x0040c4a0)
// RE_HOOK(HandleMessage6, 0x0040c4b0)
// RE_HOOK(HandleMessage7, 0x0040c4c0)
// RE_HOOK(HandleInitialise, 0x0040c4d0)
// RE_HOOK(HandleMessage9, 0x0040c4f0)
// RE_HOOK(IsBelowWorld, 0x0040c640)
// RE_HOOK(GetActivePose, 0x0040ca10)
// RE_HOOK(GetCategory, 0x0040ca20)
// RE_HOOK(RecalcLimits, 0x0040ca70)
// RE_HOOK(FireScript, 0x0040cc40)
// RE_HOOK(SetAnimation, 0x0040cc70)
// RE_HOOK(IsAnimationDone, 0x0040cc90)
// RE_HOOK(SetPose, 0x0040cca0)
// RE_HOOK(GetPose, 0x0040ccb0)
// RE_HOOK(TouchAnimation, 0x0040ccc0)
// RE_HOOK(SetBasePose, 0x0040cce0)
// RE_HOOK(MoveBy, 0x0040c090)
// RE_HOOK(MoveTo, 0x0040c0a0)
// RE_HOOK(MoveByAndRedraw, 0x0040c0b0)
// RE_HOOK(MoveToAndRedraw, 0x0040c0c0)
// RE_HOOK(GetRect, 0x0040c0d0)
// RE_HOOK(GetPlane, 0x0040c0e0)
// RE_HOOK(GetCenter, 0x0040c0f0)
// RE_HOOK(GetX, 0x0040c100)
// RE_HOOK(GetY, 0x0040c110)
// RE_HOOK(GetWidth, 0x0040c120)
// RE_HOOK(GetHeight, 0x0040c130)
// RE_HOOK(Update, 0x0040c140)
// RE_HOOK(SetText, 0x0040c150)
// RE_HOOK(Say, 0x0040c160)
// RE_HOOK(IsUnreferenced, 0x00410bb0)
// RE_HOOK(References, 0x00410c30)
// RE_HOOK(Kill, 0x00410c50)
// RE_HOOK(ForgetReferences, 0x00410d30)
// RE_HOOK(Dropped, 0x00410ec0)
// RE_HOOK(FindObjectUnder, 0x0040c500)
// RE_HOOK(GetSoundLevels, 0x0040c660)
// RE_HOOK(GetVisibility, 0x0040c7c0)
// RE_HOOK(UpdateSound, 0x0040c900)
// RE_HOOK(ShowBubble, 0x0040cb80)
// RE_HOOK(PlaySound, 0x00410d60)
// RE_HOOK(PlayControlledSound, 0x00410db0)
// RE_HOOK(StopSound, 0x00410e60)
// RE_HOOK(StopControlledSound, 0x00410e90)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall Object_GetBaseClass()  // 0x0040a7f0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Object::classObject = {
    "Object", sizeof(Object), 1, &Object::CreateObject, &Object_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Object(RUNTIME_CLASS(Object));

// Factory used by MFC when loading an Object from a save file.
// 0x0040a780
CObject* __stdcall Object::CreateObject()
{
    return new Object;
}

// Returns the MFC run-time type information for Object.
// 0x0040a820
CRuntimeClass* Object::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classObject;
}

// Reads an Object pointer from a save file (creating the object if it is not already loaded).
// 0x0040a830 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, Object*& pOb)
{
    pOb = (Object*)ar.ReadObject(RUNTIME_CLASS(Object));
    return ar;
}

// Loads or saves the shared part of every object. Layout: classifier (4), movement status (1), attributes (1),
// limits (16), carrier (object ref), the active-state byte m_value22 (1), sprite gallery (object ref),
// timer counter and timer rate (4 + 4), the OBJP object ref, the looping sound id (4, 0 if none), the three
// object variables (4 each), and finally this object type's event scripts (so a saved object brings its
// scripts along).
// 0x0040af00
void Object::Serialize(CArchive& ar)
{
    if (!ar.IsStoring())
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_classifier = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_movementStatus = *(BYTE*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_attributes = *(BYTE*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;

        ar.Read(&m_limits, sizeof(RECT));

        CArchive& ar2 = (ar >> m_carrier);
        if (ar2.m_lpBufCur + 1 > ar2.m_lpBufMax)
            ar2.FillBuffer(1 - (UINT)(ar2.m_lpBufMax - ar2.m_lpBufCur));
        m_value22 = *(BYTE*)ar2.m_lpBufCur;
        ar2.m_lpBufCur += 1;

        CArchive& ar3 = (ar2 >> m_gallery);
        if (ar3.m_lpBufCur + 4 > ar3.m_lpBufMax)
            ar3.FillBuffer(4 - (UINT)(ar3.m_lpBufMax - ar3.m_lpBufCur));
        m_value3f = *(int*)ar3.m_lpBufCur;
        ar3.m_lpBufCur += 4;

        if (ar3.m_lpBufCur + 4 > ar3.m_lpBufMax)
            ar3.FillBuffer(4 - (UINT)(ar3.m_lpBufMax - ar3.m_lpBufCur));
        m_value43 = *(int*)ar3.m_lpBufCur;
        ar3.m_lpBufCur += 4;

        CArchive& ar4 = (ar3 >> m_value1e);
        ar4 >> m_soundId;
        // No sound is actually playing after a load; UpdateSound restarts the looping one when it is in view.
        m_soundHandle = -1;
        m_soundLooping = (m_soundId != 0);

        int* var = m_objectVars;
        int n = 3;
        do
        {
            ar >> (LONG&)*var;
            n--;
            var++;
        } while (n != 0);

        Macro::LoadScripts(ar);
        return;
    }

    DWORD classifier = m_classifier;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(DWORD*)ar.m_lpBufCur = classifier;
    ar.m_lpBufCur += 4;

    BYTE movementStatus = m_movementStatus;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.Flush();
    *(BYTE*)ar.m_lpBufCur = movementStatus;
    ar.m_lpBufCur += 1;

    BYTE attributes = m_attributes;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.Flush();
    *(BYTE*)ar.m_lpBufCur = attributes;
    ar.m_lpBufCur += 1;

    ar.Write(&m_limits, sizeof(RECT));
    ar << (const CObject*)m_carrier;

    BYTE value22 = m_value22;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.Flush();
    *(BYTE*)ar.m_lpBufCur = value22;
    ar.m_lpBufCur += 1;

    ar << (const CObject*)m_gallery;

    int value3f = m_value3f;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(int*)ar.m_lpBufCur = value3f;
    ar.m_lpBufCur += 4;

    int value43 = m_value43;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(int*)ar.m_lpBufCur = value43;
    ar.m_lpBufCur += 4;

    ar << (const CObject*)m_value1e;

    DWORD soundId;
    // Only a looping sound is worth saving: a one-shot sound is over by the time the world is reloaded.
    if (m_soundLooping == 0 || (soundId = m_soundId) == 0)
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = 0;
    }
    else
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = soundId;
    }

    int* var = m_objectVars;
    int n = 3;
    // The 4-byte sound id slot is skipped here, after either branch wrote it.
    ar.m_lpBufCur += 4;
    do
    {
        int value = *var;
        var++;
        ar << (LONG)value;
        n--;
    } while (n != 0);

    Macro::WriteScripts(ar, m_classifier);
}

// Sets every member to its default (shared by both constructors) and adds the object to g_objects.
// Default limits: the whole world (8352 x 1200).
// 0x0040bf90
void Object::Init()
{
    AddToList();
    m_limits.right = 0x20a0;
    m_limits.bottom = 0x4b0;
    m_classifier = 0;
    m_movementStatus = 0;
    m_attributes = 0;
    m_limits.top = 0;
    m_limits.left = 0;
    m_carrier = NULL;
    m_value22 = 0;
    m_gallery = NULL;
    m_objectVars[0] = 0;
    m_objectVars[1] = 0;
    m_objectVars[2] = 0;
    m_value3f = 0;
    m_value43 = 0;
    m_soundId = 0;
    m_soundLooping = FALSE;
    m_alive = 1;
    m_soundHandle = -1;
    m_value1e = NULL;
}

// Creates an empty object (used when loading from a save file).
// 0x0040c020
Object::Object()
{
    Init();
}

// Creates an object whose pictures come from sprite file fileId: count images starting at index; locked
// (TRUE) gives the object its own private copy of the pictures instead of sharing them, so it can draw on them.
// 0x0040c190
Object::Object(int fileId, int index, int count, BOOL locked)
{
    Init();
    m_gallery = CGallery::Get(fileId, index, count, locked);
}

// Stops the object's sound, releases its sprite gallery and removes it from the object list.
// 0x0040c210
Object::~Object()
{
    // REVIEW-QUIRK R-GC-38: the sound handle is passed as StopSound's "fade" flag, so the sound fades out if its
    // handle is not 0 and stops abruptly if it is 0. Harmless, but clearly not what was meant.
    if (m_soundHandle >= 0) {
        StopSound(m_soundHandle);
    }
    if (m_gallery != NULL) {
        m_gallery->Release();
    }
    RemoveFromList();
}

// Adds the object to the global list of objects in the world.
// 0x0040c290
void Object::AddToList()
{
    g_objects.Add(this);
}

// Called once the object has been set up (after its creation script): works out its limits and posts the
// "initialise" message (8) to itself, which will run its initialisation script.
// 0x0040c2b0
void Object::Initialise()
{
    // REVIEW-QUIRK R-GC-39: initialising ANY object clears the object held for editing (g_freeObject), even
    // when the two are unrelated.
    g_freeObject = NULL;
    RecalcLimits();
    PostObjectMessage(this, this, 8, 0, 0, 0);
}

// Removes the object from the global object list.
// 0x0040c320
void Object::RemoveFromList()
{
    for (int i = 0; i < g_objects.GetSize(); i++) {
        if (g_objects[i] == this) {
            g_objects.RemoveAt(i, 1);
            return;
        }
    }
}

// Delivers a queued message to the matching handler (see the message types in object.h).
// 0x0040c360
void Object::HandleMessage(Message* message)
{
    switch (message->m_type) {
    case 0:
        HandleActivate1(message);
        return;
    case 1:
        HandleActivate2(message);
        return;
    case 2:
        HandleDeactivate(message);
        return;
    case 3:
        HandleHit(message);
        return;
    case 4:
        HandlePickup(message);
        return;
    case 5:
        HandleDrop(message);
        return;
    case 6:
        HandleMessage6(message);
        return;
    case 7:
        HandleMessage7(message);
        return;
    case 8:
        HandleInitialise();
        return;
    case 9:
        HandleMessage9();
    }
}

// Default reactions to being activated, deactivated, hit or picked up: tell the creature that did it
// (message->m_from) that something happened (stimulus 0). Subclasses replace these with their scripts.
// 0x0040c400
void Object::HandleActivate1(Message* message)
{
    StimulateCreature(this, message->m_from, 0);
}

// 0x0040c420
void Object::HandleActivate2(Message* message)
{
    StimulateCreature(this, message->m_from, 0);
}

// 0x0040c440
void Object::HandleDeactivate(Message* message)
{
    StimulateCreature(this, message->m_from, 0);
}

// 0x0040c460
void Object::HandleHit(Message* message)
{
    StimulateCreature(this, message->m_from, 0);
}

// 0x0040c480
void Object::HandlePickup(Message* message)
{
    StimulateCreature(this, message->m_from, 0);
}

// Default reactions to being dropped and to messages 6 and 7: nothing.
// 0x0040c4a0
void Object::HandleDrop(Message* message)
{
}

// 0x0040c4b0
void Object::HandleMessage6(Message* message)
{
}

// 0x0040c4c0
void Object::HandleMessage7(Message* message)
{
}

// Message 8 (initialise): recompute the limits and run the object's event script 7.
// 0x0040c4d0
void Object::HandleInitialise()
{
    RecalcLimits();
    FireScript(7, this, FALSE);
}

// Message 9: run the object's event script 8.
// 0x0040c4f0
void Object::HandleMessage9()
{
    FireScript(8, this, FALSE);
}

// TRUE when the object is below the bottom of the world (y > 1200), which is where killed objects are put.
// 0x0040c640
BOOL Object::IsBelowWorld()
{
    return GetY() > 0x4b0;
}

// Default: no active pose.
// 0x0040ca10
int Object::GetActivePose(int part, int unused)
{
    return 0;
}

// The object's "category" as creatures see it, for their brain's attention lobe: simple objects (family 2)
// are categories 0-24 by genus, vehicles (family 3) 25-34 and creatures (family 4) 35 and up.
// 0x0040ca20
int Object::GetCategory()
{
    DWORD family = m_classifier & 0xff000000;
    if (family == 0x02000000) {
        return (m_classifier & 0xff0000) >> 16;
    }
    if (family == 0x03000000) {
        return ((m_classifier & 0xff0000) >> 16) + 25;
    }
    if (family == 0x04000000) {
        return ((m_classifier & 0xff0000) >> 16) + 35;
    }
    return 0;
}

// Works out the rectangle the object may move in, from its movement status:
// 0 free: the whole world, or only the room under it if attribute 0x40 is set; 1 / 2 (held by the mouse,
// floating or moved by a script): no limit at all (32767); 3 in a vehicle: the vehicle's cabin;
// 4 carried: the same as its carrier. The object held for editing may go anywhere in the world.
// 0x0040ca70
void Object::RecalcLimits()
{
    switch (m_movementStatus) {
    case 0:
        if ((m_attributes & 0x40) == 0) {
            m_limits.bottom = 0x4b0;
            m_limits.right = 0x20a0;
            m_limits.top = 0;
            m_limits.left = 0;
        } else {
            RECT rect;
            GetRect(&rect);
            g_mapData->FindRoomUnder(rect.left, rect.bottom, &m_limits);
        }
        break;
    case 1:
    case 2:
        m_limits.top = 0;
        m_limits.left = 0;
        m_limits.right = 0x7fff;
        m_limits.bottom = 0x7fff;
        break;
    case 3:
        // REVIEW-BUG R-GC-40: statuses 3 and 4 use m_carrier without checking it; an object left in status 3 / 4
        // with no carrier (e.g. after its carrier was deleted and ForgetReferences cleared it) crashes here.
        ((Vehicle*)m_carrier)->GetCabinRect(&m_limits);
        break;
    case 4:
        m_limits.left = m_carrier->m_limits.left;
        m_limits.top = m_carrier->m_limits.top;
        m_limits.right = m_carrier->m_limits.right;
        m_limits.bottom = m_carrier->m_limits.bottom;
        break;
    }
    if (g_freeObject == this) {
        m_limits.left = 0;
        m_limits.top = 0;
        m_limits.right = 0x20a0;
        m_limits.bottom = 0x4b0;
    }
}

// Runs one of this object's event scripts: the event number goes in the classifier's low byte.
// 0x0040cc40
BOOL Object::FireScript(DWORD event, Object* from, BOOL force)
{
    return Macro::Fire(this, from, m_classifier | event, force);
}

// Default animation handler: does not animate; just skips the animation string "[...]" and the separator
// after it, and returns where the script continues.
// 0x0040cc70
char* Object::SetAnimation(char* text, int part)
{
    char* p;
    do {
        p = text;
        text = p + 1;
    } while (*p != ']');
    return p + 2;
}

// Default: there is never an animation in progress.
// 0x0040cc90
BOOL Object::IsAnimationDone(int part)
{
    return TRUE;
}

// Default: there are no poses; always succeeds.
// 0x0040cca0
BOOL Object::SetPose(BYTE pose, int part)
{
    return TRUE;
}

// Default: pose 0.
// 0x0040ccb0
int Object::GetPose(int part)
{
    return 0;
}

// Default: the same as SetAnimation (skip the string).
// 0x0040ccc0
char* Object::TouchAnimation(char* text, int part)
{
    return SetAnimation(text, part);
}

// Default: no base pose to set.
// 0x0040cce0
void Object::SetBasePose(BYTE pose, int part)
{
}

// Default movement functions: an abstract Object cannot move.
// 0x0040c090
void Object::MoveBy(int dx, int dy)
{
}

// 0x0040c0a0
void Object::MoveTo(int x, int y)
{
}

// 0x0040c0b0
void Object::MoveByAndRedraw(int dx, int dy)
{
}

// 0x0040c0c0
void Object::MoveToAndRedraw(int x, int y)
{
}

// Default geometry: an empty rectangle at 0, 0 on plane 0. Real objects take this from their sprite.
// 0x0040c0d0
void Object::GetRect(RECT* rect)
{
    SetRectEmpty(rect);
}

// 0x0040c0e0
int Object::GetPlane()
{
    return 0;
}

// 0x0040c0f0
void Object::GetCenter(int* x, int* y, int part)
{
}

// 0x0040c100
int Object::GetX()
{
    return 0;
}

// 0x0040c110
int Object::GetY()
{
    return 0;
}

// 0x0040c120
int Object::GetWidth()
{
    return 0;
}

// 0x0040c130
int Object::GetHeight()
{
    return 0;
}

// Default: nothing to do each tick, no text, nothing to say.
// 0x0040c140
void Object::Update()
{
}

// 0x0040c150
void Object::SetText(char* text)
{
}

// 0x0040c160
void Object::Say(char* text)
{
}

// TRUE when no other object (as carrier or OBJP) and no running script refers to this object any more,
// meaning a killed object can now really be deleted.
// 0x00410bb0
BOOL Object::IsUnreferenced()
{
    int i = 0;
    if (0 < g_objects.GetSize()) {
        do {
            if (((Object*)g_objects[i])->References(this) != 0)
                return FALSE;
            i++;
        } while (i < g_objects.GetSize());
    }
    i = 0;
    if (0 < g_macroCount) {
        do {
            if (g_macros[i]->UsesObject(this) != 0)
                return FALSE;
            i++;
        } while (i < g_macroCount);
    }
    return TRUE;
}

// TRUE if this object refers to the given object (it is our carrier or our OBJP).
// 0x00410c30
BOOL Object::References(Object* object)
{
    if (m_carrier == object || m_value1e == object) {
        return TRUE;
    }
    return FALSE;
}

// Removes the object from the game: forgets it as the edit object, takes it off the event bar, stops its
// scripts, moves it far below the world (y 4000) and adds it to g_deadObjects, to be deleted once nothing
// refers to it any more.
// 0x00410c50
void Object::Kill()
{
    if (this == g_freeObject) {
        g_freeObject = NULL;
    }
    g_eventBar->RemoveObject(this, TRUE);
    Macro::KillOwnedBy(this);
    // Temporary limits big enough (16704 x 2400) to allow the move below the world.
    RECT limits = {0, 0, 0x4140, 0x960};
    m_limits = limits;
    MoveToAndRedraw(1000, 4000);
    m_alive = 0;
    if (g_pointer == this) {
        g_doc->SelectCreature(NULL, TRUE);
    }
    // Creatures override Kill; reaching this base version for a creature is a programming error.
    if ((m_classifier & 0xff000000) == 0x04000000) {
        AfxMessageBox("Alert: Creature base function called. This should never happen. Not ever.\n", 0, 0);
        g_mainFrame->UpdateCreatureMenu();
    }
    g_deadObjects.Add(this);
}

// Clears our references to an object that is being deleted.
// 0x00410d30
void Object::ForgetReferences(Object* object)
{
    if (m_carrier == object) {
        m_carrier = NULL;
    }
    if (m_value1e == object) {
        m_value1e = NULL;
    }
}

// The object has been put down: no carrier, free movement.
// 0x00410ec0
void Object::Dropped()
{
    m_carrier = NULL;
    m_movementStatus = 0;
}

// Finds the object in the highest plane (the one drawn in front) that overlaps this object and whose
// attributes match (attributes & mask == value). For the hand (pointer tool) only its 1-pixel hotspot counts.
// When looking for containers (attribute bit 8), vehicles (family 3 genus 1) and lifts (genus 2) are
// tested with their cabin rather than their whole picture.
// 0x0040c500
Object* Object::FindObjectUnder(BYTE mask, BYTE value)
{
    int bestPlane = -1;
    Object* best = NULL;
    RECT rect;
    RECT other;

    if (this == g_pointerTool) {
        rect.left = g_pointerTool->m_hotspotX + g_pointerTool->m_entity->m_x;
        rect.top = g_pointerTool->m_hotspotY + g_pointerTool->m_entity->m_y;
        rect.right = rect.left + 1;
        rect.bottom = rect.top + 1;
    } else {
        GetRect(&rect);
    }

    int i = 0;
    if (0 < g_objects.GetSize()) {
        do {
            Object* object = (Object*)g_objects[i];
            if (object != this && (object->m_attributes & mask) == value) {
                if (bestPlane < object->GetPlane()) {
                    DWORD cls = object->m_classifier & 0xffff0000;
                    if ((value & 8) == 0 || (cls != 0x03010000 && cls != 0x03020000)) {
                        object->GetRect(&other);
                    } else {
                        ((Vehicle*)object)->GetCabinRect(&other);
                    }
                    if (WorldRectsOverlap(&rect, &other) != 0) {
                        bestPlane = object->GetPlane();
                        best = object;
                    }
                }
            }
            i++;
        } while (i < g_objects.GetSize());
    }
    return best;
}

// 0x0040c660
// Works out the volume and stereo pan for a sound made by this object, from its distance to the middle of
// the view. Values are DirectSound units: volume -10000 (silent) .. 0 (full), pan -10000 (left) .. 10000.
void Object::GetSoundLevels(int* volume, int* pan)
{
    int x = GetX();
    int y = GetY();

    RECT* view = &g_view->m_worldWnd->m_viewRect;
    int left = view->left;
    int top = view->top;
    int right = view->right;
    int bottom = view->bottom;

    // The world wraps around: take the shorter way round (0x1050 = half the world width of 8352).
    int dx = x - (left + right) / 2;
    if (dx < 0x1050) {
        if (dx < -0x104f) {
            dx = dx + 0x20a0;
        }
    } else {
        dx = dx - 0x20a0;
    }

    int dy = y - (bottom + top) / 2;
    int width = right - left;

    // Pan grows with the distance: a whole view width away from the middle gives half pan (5000); clamped.
    int p = (dx * 5000) / width;
    *pan = p;
    if (p < -10000) {
        *pan = -10000;
    } else if (10000 < p) {
        *pan = 10000;
    }

    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }

    // Inside the view there is no attenuation; outside it, the volume falls with the distance from the view's
    // edge (a whole view width / height away means -10000, silent).
    if (dx < width / 2) {
        dx = 0;
    } else {
        dx = dx + (left - right) / 2;
    }

    if (dy < (bottom - top) / 2) {
        dy = 0;
    } else {
        dy = dy + (top - bottom) / 2;
    }

    int v = (dy * -10000) / (bottom - top) - (dx * 10000) / width;
    *volume = v;
    if (v < -10000) {
        *volume = -10000;
    }
}

// How visible the object is: 1 if it overlaps the view, 2 if it is within half a view size around it
// ("near", so its sounds still play), 0 if far away.
// 0x0040c7c0
int Object::GetVisibility()
{
    RECT view = g_view->m_worldWnd->m_viewRect;
    RECT rect;
    GetRect(&rect);
    if (WorldRectsOverlap(&rect, &view))
        return 1;

    RECT nearRect = view;
    nearRect.left -= (view.right - view.left) / 2;
    nearRect.right += (view.right - view.left) / 2;
    nearRect.top -= (view.bottom - view.top) / 2;
    nearRect.bottom += (view.bottom - view.top) / 2;
    // The world wraps horizontally; WorldRectsOverlap understands rectangles that cross the right edge.
    if (nearRect.left < 0) {
        nearRect.left += 0x20a0;
        nearRect.right += 0x20a0;
    }
    if (nearRect.top < 0)
        nearRect.top = 0;
    if (nearRect.bottom > 0x4b0)
        nearRect.bottom = 0x4b0;
    return WorldRectsOverlap(&rect, &nearRect) ? 2 : 0;
}

// Called every tick for objects with a controlled sound: starts it when the object comes into range, keeps its
// volume and pan up to date, and stops it when it has finished or the object went out of range (a looping
// sound is remembered so it can restart later).
// 0x0040c900
void Object::UpdateSound()
{
    int volume;
    int pan;
    int handle;

    if (m_soundId == 0)
        return;

    if (m_soundHandle < 0) {
        if (GetVisibility() != 0) {
            GetSoundLevels(&volume, &pan);
            if (g_soundManager->Play(m_soundId, &handle, volume, pan, m_soundLooping) == 0 && handle != -1)
                m_soundHandle = handle;
        }
    } else {
        if (g_soundManager->IsFinished(m_soundHandle) != 0) {
            g_soundManager->Stop(m_soundHandle, FALSE);
            m_soundHandle = -1;
            m_soundId = 0;
            return;
        }
        if (GetVisibility() != 0) {
            GetSoundLevels(&volume, &pan);
            g_soundManager->SetLevels(m_soundHandle, volume, pan);
            return;
        }
        g_soundManager->Stop(m_soundHandle, FALSE);
        m_soundHandle = -1;
        if (m_soundLooping == 0) {
            m_soundId = 0;
            return;
        }
    }
}

// Shows a speech bubble next to the object, on the side facing the middle of the view so it stays on screen.
// 0x0040cb80
Bubble* Object::ShowBubble(char* text, int arg2, int style)
{
    int left = g_view->m_worldWnd->m_viewRect.left;
    int right = g_view->m_worldWnd->m_viewRect.right;
    return new Bubble(this, arg2, text, style, GetX() <= left + (right - left) / 2);
}

// Plays a one-off sound from this object, if the object is near enough to be heard.
// 0x00410d60
void Object::PlaySound(DWORD id, int mode)
{
    int volume;
    int pan;

    if (GetVisibility() != 0) {
        GetSoundLevels(&volume, &pan);
        g_soundManager->PlayOrQueue(id, mode, volume, pan);
    }
}

// Plays a controlled sound (one the object keeps track of, optionally looping), replacing the previous one.
// Out of range, a looping sound is only remembered, to start when the object comes into view.
// 0x00410db0
void Object::PlayControlledSound(DWORD id, BOOL looping)
{
    int volume;
    int pan;
    int handle;

    if (GetVisibility() == 0) {
        if (looping != 0) {
            if (m_soundHandle >= 0) {
                g_soundManager->Stop(m_soundHandle, TRUE);
            }
            m_soundLooping = looping;
            m_soundHandle = -1;
            m_soundId = id;
        }
    } else {
        GetSoundLevels(&volume, &pan);
        if (g_soundManager->Play(id, &handle, volume, pan, looping) == 0) {
            if (m_soundHandle >= 0) {
                g_soundManager->Stop(m_soundHandle, TRUE);
            }
            m_soundId = id;
            m_soundHandle = handle;
            m_soundLooping = looping;
            return;
        }
    }
}

// Stops the object's controlled sound (fading it out if fade is set) and forgets it.
// 0x00410e60
void Object::StopSound(int fade)
{
    if (m_soundHandle >= 0) {
        g_soundManager->Stop(m_soundHandle, fade);
    }
    m_soundHandle = -1;
    m_soundId = 0;
    m_soundLooping = FALSE;
}

// Stops the controlled sound playing now, but remembers a looping one so it can restart later.
// 0x00410e90
void Object::StopControlledSound()
{
    if (m_soundHandle >= 0) {
        g_soundManager->Stop(m_soundHandle, FALSE);
        m_soundHandle = -1;
        if (!m_soundLooping) {
            m_soundId = 0;
        }
    }
}

// Creates the hand (the player's mouse pointer in the world) using sprite file "syst" (0x74737973).
// 0x0040bf20
void CreatePointerTool()
{
    new PointerTool(0x74737973, 0, 9);
}
