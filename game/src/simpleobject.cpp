// ---- Overview (plain English) ----
// SimpleObject is the ordinary one-picture object: toys, food, plants, balls, and (through subclasses) the
// hand, call buttons, speech bubbles and blackboards. It has a single Entity (sprite) on screen, an
// activation state (0 off, 1 / 2 activated), and handles being activated, hit, picked up and dropped,
// both by creatures and by the player's hand. Each tick it animates, follows whoever is carrying it, and
// fires its timer script.
//
// Creatures.exe (Creatures 1) simple object (reconstruction). Class declaration: src/simpleobject.h.
// Expanded from IMPLEMENT_SERIAL(SimpleObject, Object, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040d1c0 scalar deleting destructor, 0x0040a980 / 0x0040a990 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets.
#include <windows.h>
#include "simpleobject.h"
#include "vehicle.h"
#include "entity.h"
#include "gallery.h"
#include "display.h"
#include "creature.h"
#include "sfcdoc.h"

// RE_CLASS(SimpleObject)
// RE_HOOK(CreateObject, 0x0040a900)
// RE_HOOK(GetRuntimeClass, 0x0040a9a0)
// RE_HOOK(Serialize, 0x0040b220)
// RE_HOOK(Init, 0x0040d0b0)
// RE_HOOK(SimpleObject, 0x0040d0e0)
// RE_HOOK(SimpleObject, 0x0040d1e0)
// RE_HOOK(~SimpleObject, 0x0040d2d0)
// RE_HOOK(ForgetReferences, 0x0040d150)
// RE_HOOK(GetX, 0x0040d160)
// RE_HOOK(GetY, 0x0040d170)
// RE_HOOK(GetWidth, 0x0040d180)
// RE_HOOK(GetHeight, 0x0040d1a0)
// RE_HOOK(Initialise, 0x0040d340)
// RE_HOOK(MoveTo, 0x0040d3c0)
// RE_HOOK(MoveBy, 0x0040d3e0)
// RE_HOOK(MoveToAndRedraw, 0x0040d400)
// RE_HOOK(MoveByAndRedraw, 0x0040d560)
// RE_HOOK(Update, 0x0040d700)
// RE_HOOK(HandleActivate1, 0x0040d710)
// RE_HOOK(HandleActivate2, 0x0040d760)
// RE_HOOK(HandleDeactivate, 0x0040d7b0)
// RE_HOOK(HandleHit, 0x0040d800)
// RE_HOOK(GetActivePose, 0x0040d9e0)
// RE_HOOK(GetRect, 0x0040d9f0)
// RE_HOOK(GetPlane, 0x0040da00)
// RE_HOOK(AttachToPointer, 0x0040dd90)
// RE_HOOK(GetCenter, 0x0040dee0)
// RE_HOOK(SetAnimation, 0x0040e130)
// RE_HOOK(IsAnimationDone, 0x0040e140)
// RE_HOOK(SetPose, 0x0040e150)
// RE_HOOK(GetPose, 0x0040e170)
// RE_HOOK(TouchAnimation, 0x0040e190)
// RE_HOOK(SetBasePose, 0x0040e1a0)
// RE_HOOK(SetStatePoses, 0x0040e1b0)
// RE_HOOK(UpdateSound, 0x0040d6a0)
// RE_HOOK(HandlePickup, 0x0040d830)
// RE_HOOK(HandleDrop, 0x0040d980)
// RE_HOOK(FollowPointer, 0x0040da10)
// RE_HOOK(HandlePointerClicks, 0x0040dc60)
// RE_HOOK(Drop, 0x0040dde0)
// RE_HOOK(FollowCarrier, 0x0040df50)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall SimpleObject_GetBaseClass()  // 0x0040a970
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass SimpleObject::classSimpleObject = {
    "SimpleObject", sizeof(SimpleObject), 1, &SimpleObject::CreateObject, &SimpleObject_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_SimpleObject(RUNTIME_CLASS(SimpleObject));

// Reads a SimpleObject pointer from a save file.
// 0x0040a9b0 (IMPLEMENT_SERIAL; data audit D08: declared only until 2026-12-19)
CArchive& AFXAPI operator>>(CArchive& ar, SimpleObject*& pOb)
{
    pOb = (SimpleObject*)ar.ReadObject(RUNTIME_CLASS(SimpleObject));
    return ar;
}

// The click behaviour sets selectable with the CAOS command BHVR. For each activation state (0, 1, 2) the entry
// is the message a click on the object sends next: 0 activate 1, 1 activate 2, 2 deactivate, 0xff nothing.
// Set 0: not clickable; 1: click activates once; 2: activate 1 from states 0 and 1; 3: activate 1, then a
// click deactivates; 4: activate 1, activate 2, deactivate in turn.
#ifdef _MSC_VER  // data audit D05: defined for the MSVC build (the gate's drivers define their own)
BYTE g_statePoseSets[5][3] = {  // 0x004390d8 (bytes ff ff ff 00 ff ff 00 00 ff 00 02 ff 00 01 02, then a pad byte; g_lastLift 0x004390e8)
    {0xff, 0xff, 0xff}, {0x00, 0xff, 0xff}, {0x00, 0x00, 0xff}, {0x00, 0x02, 0xff}, {0x00, 0x01, 0x02}};
#endif

// Factory used by MFC when loading a SimpleObject from a save file.
// 0x0040a900
CObject* __stdcall SimpleObject::CreateObject()
{
    return new SimpleObject;
}

// Returns the MFC run-time type information for SimpleObject.
// 0x0040a9a0
CRuntimeClass* SimpleObject::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classSimpleObject;
}

// Saves / loads a simple object: the Object part, then its entity (sprite, object ref), its resting plane (4),
// the three per-state click actions (1 each) and the creature permission flags (1).
// 0x0040b220
void SimpleObject::Serialize(CArchive& ar)
{
    Object::Serialize(ar);
    if (ar.IsStoring())
    {
        ar << m_entity;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_restPlane;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur++ = m_statePoses[0];

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur++ = m_statePoses[1];

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur++ = m_statePoses[2];

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur++ = m_creatureFlags;
        return;
    }

    ar >> m_entity;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_restPlane = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_statePoses[0] = *ar.m_lpBufCur++;

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_statePoses[1] = *ar.m_lpBufCur++;

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_statePoses[2] = *ar.m_lpBufCur++;

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_creatureFlags = *ar.m_lpBufCur++;

    // An object that was in the hand when the world was saved goes back into the hand.
    if (m_movementStatus == 1)
        AttachToPointer();
}

// Default members: no sprite yet, every state "does nothing", classifier family 2 (simple objects).
// 0x0040d0b0
void SimpleObject::Init()
{
    m_entity = NULL;
    m_restPlane = 0;
    m_statePoses[2] = 0xff;
    m_statePoses[1] = 0xff;
    m_statePoses[0] = 0xff;
    m_creatureFlags = 0;
    m_classifier = 0x02000000;
    RecalcLimits();
}

// Creates an empty simple object (used when loading a save file).
// 0x0040d0e0
SimpleObject::SimpleObject()
{
    Init();
}

// Creates a simple object at x, y on the given plane (drawing depth), with its sprite gallery, classifier,
// attributes, the three per-state click actions and the creature permission flags.
// 0x0040d1e0
SimpleObject::SimpleObject(int fileId, int index, int count, BOOL locked, int x, int y, int plane, BYTE attributes,
                           DWORD classifier, BYTE pose0, BYTE pose1, BYTE pose2, BYTE creatureFlags)
    : Object(fileId, index, count, locked)
{
    Init();
    m_classifier = classifier;
    m_entity = new Entity(plane, x, y, m_gallery, 0);
    m_restPlane = plane;
    m_statePoses[0] = pose0;
    m_attributes = attributes;
    m_statePoses[1] = pose1;
    m_statePoses[2] = pose2;
    m_creatureFlags = creatureFlags;
}

// Deletes the object's sprite.
// 0x0040d2d0
SimpleObject::~SimpleObject()
{
    if (m_entity != NULL)
        delete m_entity;
    m_entity = NULL;
}

// Nothing extra to forget beyond Object's references.
// 0x0040d150
void SimpleObject::ForgetReferences(Object* object)
{
    Object::ForgetReferences(object);
}

// Position and size come from the sprite (entity) and its current image.
// 0x0040d160
int SimpleObject::GetX()
{
    return m_entity->m_x;
}

// 0x0040d170
int SimpleObject::GetY()
{
    return m_entity->m_y;
}

// 0x0040d180
int SimpleObject::GetWidth()
{
    return m_entity->m_gallery->m_images[m_entity->m_pose].m_width;
}

// 0x0040d1a0
int SimpleObject::GetHeight()
{
    return m_entity->m_gallery->m_images[m_entity->m_pose].m_height;
}

// Called after the object's creation script: in normal play (no special privileges) the object is put
// back into free movement and dropped onto the floor of the room it is in; then the initialise message is
// posted. Like Object::Initialise it clears the edit object (see R-GC-39).
// 0x0040d340
void SimpleObject::Initialise()
{
    g_freeObject = NULL;
    if (g_app->m_privileges == 0) {
        m_movementStatus = 0;
    }
    RecalcLimits();
    PostObjectMessage(this, this, 8, 0, 0, 0);
    if (g_app->m_privileges == 0) {
        MoveToAndRedraw(m_entity->m_x,
                        m_limits.bottom - m_entity->m_gallery->m_images[m_entity->m_pose].m_height);
    }
}

// Move the sprite without redrawing (the caller redraws).
// 0x0040d3c0
void SimpleObject::MoveTo(int x, int y)
{
    m_entity->SetPosition(x, y);
}

// 0x0040d3e0
void SimpleObject::MoveBy(int dx, int dy)
{
    m_entity->MoveBy(dx, dy);
}

// Moves the object and asks the view to repaint where it was and where it is now (one rectangle if the two
// overlap, else two).
// 0x0040d400
void SimpleObject::MoveToAndRedraw(int x, int y)
{
    RECT before;
    RECT after;
    RECT both;

    GetRect(&before);
    MoveTo(x, y);
    GetRect(&after);
    if (WorldRectsOverlap(&before, &after)) {
        both = *UnionWorldRect(&both, &after, &before);
        g_view->m_worldWnd->RedrawRect(both.left, both.top, both.right, both.bottom);
        return;
    }
    g_view->m_worldWnd->RedrawRect(before.left, before.top, before.right, before.bottom);
    g_view->m_worldWnd->RedrawRect(after.left, after.top, after.right, after.bottom);
}

// Moves the object by an offset and repaints, like MoveToAndRedraw.
// 0x0040d560
void SimpleObject::MoveByAndRedraw(int dx, int dy)
{
    RECT before, after;
    GetRect(&before);
    MoveBy(dx, dy);
    GetRect(&after);
    if (WorldRectsOverlap(&before, &after)) {
        RECT tmp;
        RECT* both = UnionWorldRect(&tmp, &after, &before);
        g_view->m_worldWnd->RedrawRect(both->left, both->top, both->right, both->bottom);
        return;
    }
    g_view->m_worldWnd->RedrawRect(before.left, before.top, before.right, before.bottom);
    g_view->m_worldWnd->RedrawRect(after.left, after.top, after.right, after.bottom);
}

// Nothing to do: the per-tick work is in UpdateSound.
// 0x0040d700
void SimpleObject::Update()
{
}

// Activate 1 message. A creature may only do it if the object allows it (creature flag bit 0) and the object is
// not already in state 1; otherwise the creature just gets a neutral stimulus (it tried, nothing happened).
// The hand may always do it. The object goes to state 1 and runs its event script 1.
// 0x0040d710
void SimpleObject::HandleActivate1(Message* message)
{
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 &&
        (m_value22 == 1 || !(m_creatureFlags & 1))) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    m_value22 = 1;
    FireScript(1, message->m_from, FALSE);
}

// Activate 2 message: the same with state 2, creature flag bit 1 and event script 2.
// 0x0040d760
void SimpleObject::HandleActivate2(Message* message)
{
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 &&
        (m_value22 == 2 || !(m_creatureFlags & 2))) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    m_value22 = 2;
    FireScript(2, message->m_from, FALSE);
}

// Deactivate message: the same with state 0, creature flag bit 2 and event script 0.
// 0x0040d7b0
void SimpleObject::HandleDeactivate(Message* message)
{
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 &&
        (m_value22 == 0 || (m_creatureFlags & 4) == 0)) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    m_value22 = 0;
    FireScript(0, message->m_from, FALSE);
}

// Hit message: simple objects do not react, but a creature that hits one gets a stimulus.
// 0x0040d800
void SimpleObject::HandleHit(Message* message)
{
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
        StimulateCreature(this, message->m_from, 0);
    }
}

// The message a click on the object sends in its current state (see g_statePoseSets above). The parameters
// are unused here (compound objects use them as the click position to pick a button).
// 0x0040d9e0
int SimpleObject::GetActivePose(int part, int unused)
{
    // REVIEW-BUG R-GC-41: m_value22 can be set to any byte by CAOS (ACTV), but only states 0-2 exist: a larger
    // value reads past the three entries (into m_creatureFlags and the next object in memory).
    return (char)m_statePoses[m_value22];
}

// The sprite's rectangle and drawing plane.
// 0x0040d9f0
void SimpleObject::GetRect(RECT* rect)
{
    m_entity->GetRect(rect);
}

// 0x0040da00
int SimpleObject::GetPlane()
{
    return m_entity->m_plane;
}

// Puts the object into the hand: movement status 1 (driven by the mouse), no carrier, drawn above everything
// (plane 9999), moved to the mouse position.
// 0x0040dd90
void SimpleObject::AttachToPointer()
{
    int x, y;

    m_movementStatus = 1;
    m_carrier = NULL;
    m_entity->m_plane = 9999;
    g_view->GetMouseWorldPos(&x, &y);
    MoveToAndRedraw(x, y);
}

// The middle of the current image, wrapped around the world's width.
// 0x0040dee0
void SimpleObject::GetCenter(int* x, int* y, int part)
{
    *x = m_entity->m_x + m_entity->m_gallery->m_images[m_entity->m_pose].m_width / 2;
    WrapX(x);
    *y = m_entity->m_y + m_entity->m_gallery->m_images[m_entity->m_pose].m_height / 2;
}

// Animation and pose functions: passed on to the sprite (entity). Poses are relative to the base pose.
// 0x0040e130
char* SimpleObject::SetAnimation(char* text, int part)
{
    return m_entity->SetAnimation(text);
}

// 0x0040e140
BOOL SimpleObject::IsAnimationDone(int part)
{
    return m_entity->IsAnimationDone();
}

// 0x0040e150
BOOL SimpleObject::SetPose(BYTE pose, int part)
{
    m_entity->SetPoseAndRedraw(pose);
    return TRUE;
}

// 0x0040e170
int SimpleObject::GetPose(int part)
{
    return m_entity->m_pose - m_entity->m_basePose;
}

// 0x0040e190
char* SimpleObject::TouchAnimation(char* text, int part)
{
    return m_entity->TouchAnimation(text);
}

// 0x0040e1a0
void SimpleObject::SetBasePose(BYTE pose, int part)
{
    m_entity->SetBasePose(pose);
}

// BHVR: chooses one of the click behaviour sets and the creature permission flags.
// 0x0040e1b0
void SimpleObject::SetStatePoses(int set, BYTE creatureFlags)
{
    // REVIEW-BUG R-GC-42: set is not range-checked; there are only 5 sets, so a larger value from a script copies
    // whatever bytes follow the table.
    for (int i = 0; i < 3; i++) {
        m_statePoses[i] = g_statePoseSets[set][i];
    }
    m_creatureFlags = creatureFlags;
}

// Called every tick (despite the name, it does more than sound): updates the sound, then follows the hand
// (status 1) or the carrier (status 4), or else plays the next animation frame; finally counts down the
// timer and runs event script 9 (the timer script) when it reaches 0.
// 0x0040d6a0
void SimpleObject::UpdateSound()
{
    Object::UpdateSound();
    if (m_movementStatus == 1) {
        FollowPointer();
    } else if (m_movementStatus == 4) {
        FollowCarrier();
    } else {
        m_entity->AnimateAndRedraw();
    }
    if (m_value3f > 0 && --m_value43 < 1) {
        FireScript(9, this, FALSE);
        m_value43 = m_value3f;
    }
}

// Pick-up message. From the hand: allowed if the object can be picked up by the hand (attribute 2) and the
// hand is not already holding something; the object then follows the mouse. From a creature: allowed if the
// object can be carried (attribute 1); the hand lets go of it first, and anything else the creature was
// carrying is dropped. Either way the object's event script 4 (pick up) runs. A creature that tries to
// pick up something it cannot gets a stimulus.
// 0x0040d830
void SimpleObject::HandlePickup(Message* message)
{
    if (g_pointerTool != message->m_from || (m_attributes & 2) == 0) {
        if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
            if ((m_attributes & 1) != 0) {
                if (m_movementStatus == 1) {
                    // Message 4 to the hand: it no longer holds this object.
                    PostObjectMessage(this, g_pointerTool, 4, 0, 0, 0);
                }
                int i = 0;
                if (0 < g_objects.GetSize()) {
                    do {
                        Object* object = (Object*)g_objects[i];
                        if (object->m_movementStatus == 4 && object->m_carrier == message->m_from && this != object) {
                            // Message 5 (drop) for whatever else this creature was carrying: it can carry only one thing.
                            PostObjectMessage(message->m_from, object, 5, 0, 0, 0);
                        }
                        i++;
                    } while (i < g_objects.GetSize());
                }
                m_movementStatus = 4;
                m_carrier = message->m_from;
                FireScript(4, message->m_from, FALSE);
                return;
            }
            StimulateCreature(this, message->m_from, 0);
        }
        return;
    }
    int j = 0;
    // Is the hand already holding another object? Then ignore the request.
    if (0 < g_objects.GetSize()) {
        do {
            Object* object = (Object*)g_objects[j];
            if (object->m_movementStatus == 1 && g_pointerTool != object) {
                return;
            }
            j++;
        } while (j < g_objects.GetSize());
    }
    AttachToPointer();
    PostObjectMessage(this, g_pointerTool, 5, 0, 0, 0);
    FireScript(4, message->m_from, FALSE);
}

// Drop message: let go if we are in the hand (and tell the hand), or if we are carried by the sender.
// 0x0040d980
void SimpleObject::HandleDrop(Message* message)
{
    if (m_movementStatus == 1) {
        Drop(message->m_from);
        PostObjectMessage(this, g_pointerTool, 4, 0, 0, 0);
        return;
    }
    if (m_movementStatus == 4 && m_carrier == message->m_from) {
        Drop(message->m_from);
    }
}

// Called every tick while the object is in the hand: handles mouse clicks, then moves the object to the mouse,
// with the hand drawn just above it (16 pixels), and repaints the area both covered and now cover.
// 0x0040da10
void SimpleObject::FollowPointer()
{
    RECT before, after, pointer, both;
    int x, y;

    if (g_view->m_clicks != 0) {
        HandlePointerClicks();
    }
    m_entity->GetRect(&before);
    g_view->GetMouseWorldPos(&x, &y);
    m_entity->Animate();

    if (g_pointerTool == this) {
        MoveToAndRedraw(x, y);
        return;
    }

    g_pointerTool->GetRect(&pointer);
    before = *UnionWorldRect(&both, &before, &pointer);

    MoveTo(x, y);
    g_pointerTool->MoveTo(x, y - 16);

    GetRect(&after);
    g_pointerTool->GetRect(&pointer);
    after = *UnionWorldRect(&both, &after, &pointer);

    if (WorldRectsOverlap(&before, &after)) {
        both = *UnionWorldRect(&both, &after, &before);
        g_view->m_worldWnd->RedrawRect(both.left, both.top, both.right, both.bottom);
        return;
    }
    g_view->m_worldWnd->RedrawRect(before.left, before.top, before.right, before.bottom);
    g_view->m_worldWnd->RedrawRect(after.left, after.top, after.right, after.bottom);
}

// Handles the mouse clicks recorded by the view while this object is in the hand (or is the hand itself).
// Bit 4: (hand only) take the object under the hotspot as the edit object. Bit 2 (pick up / drop): the empty
// hand picks up the object under it (selecting it if it is a creature), and a held object is dropped.
// Bit 1 (click): the empty hand activates the object under it with whatever action that object's click
// behaviour gives, and runs the hand's click script; a held object is used to "hit" (message 3) the object
// under it.
// 0x0040dc60
void SimpleObject::HandlePointerClicks()
{
    DWORD clicks = g_view->m_clicks;
    Object* object;
    int type;

    if ((clicks & 4) != 0) {
        if (g_pointerTool == (PointerTool*)this) {
            g_freeObject = g_pointerTool->FindObjectAtHotspot();
            if (g_freeObject != NULL) {
                g_freeObject->RecalcLimits();
            }
        }
        goto done;
    }
    if ((clicks & 2) == 0) {
        if ((clicks & 1) == 0) goto done;
        // 0x02010100 is the hand's classifier (family 2, genus 1, species 1).
        if (m_classifier == 0x02010100) {
            // Attribute 4 = can be activated.
            object = FindObjectUnder(4, 4);
            if (object != NULL) {
                PointerTool* hand = (PointerTool*)this;
                int action = object->GetActivePose(hand->m_hotspotX + m_entity->m_x,
                                                   hand->m_hotspotY + m_entity->m_y);
                if (action != -1) {
                    PostObjectMessage(this, object, action, 0, 0, 0);
                    g_pointerTool->FireClickScript(object, action);
                }
            }
            goto done;
        }
        object = FindObjectUnder(0, 0);
        if (object == NULL) goto done;
        type = 3;
    } else if (g_pointerTool == (PointerTool*)this) {
        // Attribute 2 = can be picked up by the hand.
        object = FindObjectUnder(2, 2);
        if (object == NULL) goto done;
        // Family 4 genus 1: a norn.
        if ((object->m_classifier & 0xffff0000) == 0x04010000) {
            g_doc->SelectCreature(object, TRUE);
        }
        type = 4;
    } else {
        type = 5;
        object = this;
    }
    PostObjectMessage(this, object, type, 0, 0, 0);
done:
    g_view->m_clicks = 0;
}

// Lets go of the object: a floating object (attribute 0x20) just stays where it is; otherwise, if a vehicle
// (a container, attribute 8) is underneath, the object goes into its cabin, else it falls to the floor of its
// room. Runs event script 5 (drop), then moves it to the bottom of its new limits in one step.
// 0x0040dde0
void SimpleObject::Drop(Object* from)
{
    int x = m_entity->m_x;
    m_carrier = NULL;

    if (m_attributes & 0x20) {
        m_movementStatus = 2;
        RecalcLimits();
        m_entity->m_plane = m_restPlane;
        MoveByAndRedraw(0, 0);
        return;
    }

    Vehicle* vehicle = (Vehicle*)FindObjectUnder(8, 8);
    if (vehicle == NULL) {
        int plane = m_restPlane;
        Entity* entity = m_entity;
        m_movementStatus = 0;
        entity->m_plane = plane;
        RecalcLimits();
    } else {
        m_carrier = vehicle;
        m_movementStatus = 3;
        m_entity->m_plane = vehicle->GetDropPlane();
        RecalcLimits();
        if (x < m_limits.left) {
            x = m_limits.left;
        } else {
            int width = m_entity->m_gallery->m_images[m_entity->m_pose].m_width;
            if (m_limits.right < x + width) {
                x = m_limits.right - width;
            }
        }
    }

    FireScript(5, from, 0);
    MoveToAndRedraw(x, m_limits.bottom - m_entity->m_gallery->m_images[m_entity->m_pose].m_height);
}

// Called every tick while a creature carries the object: centres it on the creature's carry point (its hand)
// and repaints.
// 0x0040df50
void SimpleObject::FollowCarrier()
{
    RECT before, after, both;
    int x, y, plane;

    m_entity->GetRect(&before);
    m_entity->Animate();
    // The carrier is assumed to be a creature: status 4 is only set by a creature's pick-up.
    ((Creature*)m_carrier)->GetCarryPosition(&x, &y, &plane);
    x -= m_entity->m_gallery->m_images[m_entity->m_pose].m_width / 2;
    WrapX(&x);
    y -= m_entity->m_gallery->m_images[m_entity->m_pose].m_height / 2;
    m_entity->SetPosition(x, y);
    m_entity->m_plane = plane;
    m_entity->GetRect(&after);

    if (WorldRectsOverlap(&before, &after)) {
        both = *UnionWorldRect(&both, &after, &before);
        after = both;
        g_view->m_worldWnd->RedrawRect(both.left, both.top, both.right, both.bottom);
        return;
    }

    g_view->m_worldWnd->RedrawRect(before.left, before.top, before.right, before.bottom);
    g_view->m_worldWnd->RedrawRect(after.left, after.top, after.right, after.bottom);
}
