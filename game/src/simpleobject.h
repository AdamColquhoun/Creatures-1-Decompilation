// ---- Overview (plain English) ----
// Declares SimpleObject (a one-sprite object such as a toy or food) and three special kinds of it:
// PointerTool (the player's hand, which also speaks typed text in a bubble), CallButton (the button that calls
// a lift to its floor) and Bubble (a speech bubble that follows its speaker and disappears after a while).
//
// Creatures.exe (Creatures 1) simple object (reconstruction): an Object drawn by one Entity, with a pose for each
// activation state, that creatures and the hand can activate, hit, pick up and drop (toys, food, the hand itself).
// Members are in src/simpleobject.cpp; the DECLARE_SERIAL members are written out. Stage A (class 22): construction,
// saving, the activation messages, moving and the entity wrappers; stage B: picking up, dropping and following the
// hand or the carrier.
#pragma once
#include "object.h"

class Lift;  // src/lift.h
#pragma pack(push, 1)
// SimpleObject: see simpleobject.cpp.
class SimpleObject : public Object {  // 0x54 bytes, vtable 0x00433558, CRuntimeClass 0x00439010
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040a900
    static const CRuntimeClass classSimpleObject;    // 0x00439010 (its _GetBaseClass, 0x0040a970, returns RUNTIME_CLASS(Object))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040a9a0

    Entity* m_entity;        // +0x48 the image, plane and position
    int m_restPlane;         // +0x4c the entity's plane when the hand does not hold it (9999 while it does)
    // NOTE (plain English): in practice these three bytes are used as the click ACTION for each state (the
    // message a click sends: 0 activate 1, 1 activate 2, 2 deactivate, 0xff none), see GetActivePose and
    // g_statePoseSets in simpleobject.cpp, rather than as picture poses.
    BYTE m_statePoses[3];    // +0x50 the pose for each activation state m_value22 (0 deactivated, 1 / 2 activated)
    BYTE m_creatureFlags;    // +0x53 bit 0 / 1 / 2: a creature may activate 1 / activate 2 / deactivate it

    SimpleObject();  // 0x0040d0e0
    SimpleObject(int fileId, int index, int count, BOOL locked, int x, int y, int plane, BYTE attributes,
                 DWORD classifier, BYTE pose0, BYTE pose1, BYTE pose2, BYTE creatureFlags);  // 0x0040d1e0
    virtual ~SimpleObject();                       // 0x0040d2d0 (scalar deleting destructor 0x0040d1c0, vtable +0x04)
    virtual void Serialize(CArchive& ar);          // 0x0040b220, vtable +0x08
    virtual void HandleActivate1(Message* message);   // +0x14 0x0040d710
    virtual void HandleActivate2(Message* message);   // +0x18 0x0040d760
    virtual void HandleDeactivate(Message* message);  // +0x1c 0x0040d7b0
    virtual void HandlePickup(Message* message);      // +0x20 0x0040d830 (stage B)
    virtual void HandleDrop(Message* message);        // +0x24 0x0040d980 (stage B)
    virtual void HandleHit(Message* message);         // +0x28 0x0040d800
    virtual void Initialise();                        // +0x34 0x0040d340 also drops it onto the floor of its limits
    virtual void ForgetReferences(Object* object);    // +0x4c 0x0040d150
    virtual void MoveBy(int dx, int dy);              // +0x50 0x0040d3e0
    virtual void MoveTo(int x, int y);                // +0x54 0x0040d3c0
    virtual void MoveByAndRedraw(int dx, int dy);     // +0x58 0x0040d560
    virtual void MoveToAndRedraw(int x, int y);       // +0x5c 0x0040d400 redraws the old and the new rectangle
    virtual void GetRect(RECT* rect);                 // +0x68 0x0040d9f0
    virtual int GetPlane();                           // +0x6c 0x0040da00
    virtual int GetActivePose(int part, int unused);  // +0x70 0x0040d9e0
    virtual void GetCenter(int* x, int* y, int part); // +0x74 0x0040dee0
    virtual int GetX();                               // +0x78 0x0040d160
    virtual int GetY();                               // +0x7c 0x0040d170
    virtual int GetWidth();                           // +0x80 0x0040d180 the current image's width
    virtual int GetHeight();                          // +0x84 0x0040d1a0
    virtual char* SetAnimation(char* text, int part); // +0x88 0x0040e130
    virtual BOOL IsAnimationDone(int part);           // +0x8c 0x0040e140
    virtual BOOL SetPose(BYTE pose, int part);        // +0x90 0x0040e150
    virtual int GetPose(int part);                    // +0x94 0x0040e170 relative to the entity's base pose
    virtual char* TouchAnimation(char* text, int part); // +0x98 0x0040e190
    virtual void SetBasePose(BYTE pose, int part);    // +0x9c 0x0040e1a0
    virtual void UpdateSound();                       // +0xa0 0x0040d6a0 (stage B) also moves and animates it
    virtual void Update();                            // +0xa4 0x0040d700

    void Init();                                      // 0x0040d0b0 the members (both constructors)
    void AttachToPointer();                           // 0x0040dd90 the hand holds it (status 1, plane 9999)
    void SetStatePoses(int set, BYTE creatureFlags);  // 0x0040e1b0 the poses from g_statePoseSets[set]
    // stage B
    void FollowPointer();                             // 0x0040da10
    void HandlePointerClicks();                       // 0x0040dc60
    void Drop(Object* from);                          // 0x0040dde0
    void FollowCarrier();                             // 0x0040df50
};

// PointerTool: the hand. It is a simple object that follows the mouse, picks things up, activates them, and says
// what the player types (the creatures hear it and can learn words from it).
class PointerTool : public SimpleObject {  // 0x79 bytes, vtable 0x00433608, CRuntimeClass 0x00439028 (src/pointertool.cpp)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040a9d0
    static const CRuntimeClass classPointerTool;     // 0x00439028 (its _GetBaseClass, 0x0040aa40, returns RUNTIME_CLASS(SimpleObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040aa70

    int m_hotspotX;          // +0x54 the hotspot, relative to the entity's position
    int m_hotspotY;          // +0x58
    Bubble* m_bubble;        // +0x5c the speech bubble Say keeps changing, or NULL
    char m_text[0x19];       // +0x60 the last text SetText said

    PointerTool();                                  // 0x0040e2c0
    PointerTool(int fileId, int index, int count);  // 0x0040e1e0
    virtual ~PointerTool();                         // 0x0040e330 (scalar deleting destructor 0x0040e2a0, vtable +0x04)
    virtual void Serialize(CArchive& ar);           // 0x0040b3c0, vtable +0x08
    virtual void HandlePickup(Message* message);    // +0x20 0x0040e3b0
    virtual void HandleDrop(Message* message);      // +0x24 0x0040e400
    virtual void SetText(char* text);               // +0xa8 0x0040e450 says it to the creatures and keeps it in the speech history
    virtual void Say(char* text);                   // +0xac 0x0040e570 the text of the current bubble
    virtual void SetTextNoHistory(char* text);      // +0xb0 0x0040e5c0
    void FireClickScript(Object* target, int action);  // 0x0040e630 the click script (event 0x32..0x36) of target or the hand
    Object* FindObjectAtHotspot();                   // 0x0040e6b0 the first object, then scenery, whose rect holds the hotspot
};
void CreatePointerTool();  // 0x0040bf20 new PointerTool(0x74737973 'syst', 0, 9): the hand of a new world (not reconstructed yet)

// CallButton: a button on a lift's floor; activating it calls the lift to this floor.
class CallButton : public SimpleObject {  // 0x59 bytes, vtable 0x004336c0, CRuntimeClass 0x00439040 (src/callbutton.cpp)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040aa80
    static const CRuntimeClass classCallButton;      // 0x00439040 (its _GetBaseClass, 0x0040aaf0, returns RUNTIME_CLASS(SimpleObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040ab20

    Lift* m_lift;            // +0x54 the lift it calls (the last lift built when the button is built)
    BYTE m_floor;            // +0x58 the lift floor it calls to; 0xff until Initialise asks the lift

    CallButton();  // 0x0040e7a0
    CallButton(int fileId, int index, int count, int x, int y, int plane);  // 0x0040e880
    // no destructor of its own: the scalar deleting destructor 0x0040e810 (vtable +0x04) only runs ~SimpleObject
    virtual void Serialize(CArchive& ar);              // 0x0040b510, vtable +0x08
    virtual void HandleActivate1(Message* message);    // +0x14 0x0040e950 calls the lift unless it is already there
    virtual void HandleActivate2(Message* message);    // +0x18 0x0040e9a0 the same as activate 1
    virtual void Initialise();                         // +0x34 0x0040e920 finds its floor, then Object::Initialise
    void Init();     // 0x0040e790
    void Release();  // 0x0040e9b0 the lift has come (or cannot take the call): back to state 0
};

// Bubble: a speech bubble with up to 24 characters of text; it follows its speaker and kills itself after
// m_timer updates.
class Bubble : public SimpleObject {  // 0x74 bytes, vtable 0x00433770, CRuntimeClass 0x00439058 (src/bubble.cpp)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040ab50
    static const CRuntimeClass classBubble;          // 0x00439058 (its _GetBaseClass, 0x0040abc0, returns RUNTIME_CLASS(SimpleObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040abf0

    BYTE m_timer;            // +0x54 updates left before it kills itself (0: never)
    char m_text[0x19];       // +0x55 the text shown (24 characters at most)
    Object* m_owner;         // +0x6e who speaks; the bubble follows it (NULL: it stays put)
    BYTE m_onRight;          // +0x72 drawn to the right of the owner (else to its left)
    BYTE m_style;            // +0x73 the image set (style 2: in the middle of the view)

    Bubble();  // 0x0040e9d0
    Bubble(Object* owner, int timer, char* text, int style, BOOL onRight);  // 0x0040ea60
    virtual ~Bubble();                              // 0x0040eb30 (scalar deleting destructor 0x0040ea40, vtable +0x04)
    virtual void Serialize(CArchive& ar);           // 0x0040b590, vtable +0x08
    virtual void Kill();                            // +0x40 0x0040eb80 deletes itself and redraws where it was
    virtual void ForgetReferences(Object* object);  // +0x4c 0x0040ee30
    virtual void UpdateSound();                     // +0xa0 0x0040ed70 follows its owner (or the view) and counts down
    void Init();                    // 0x0040e9c0
    void ChangeText(char* text);    // 0x0040ec00 redraws the bubble with the new text (at most 24 characters)
};
#pragma pack(pop)

CArchive& AFXAPI operator>>(CArchive& ar, SimpleObject*& pOb);  // 0x0040a9b0 (IMPLEMENT_SERIAL of SimpleObject)
CArchive& AFXAPI operator>>(CArchive& ar, Bubble*& pOb);  // 0x0040ac00 (IMPLEMENT_SERIAL of Bubble)
CArchive& AFXAPI operator>>(CArchive& ar, CallButton*& pOb);  // 0x0040ab30 (IMPLEMENT_SERIAL of CallButton)
extern BYTE g_statePoseSets[][3];  // 0x004390d8 the activation state poses of each set (SetStatePoses)
VALIDATE_SIZE(SimpleObject, 0x54);
VALIDATE_OFFSET(SimpleObject, m_entity, 0x48);
VALIDATE_OFFSET(SimpleObject, m_restPlane, 0x4c);
VALIDATE_OFFSET(SimpleObject, m_statePoses, 0x50);
VALIDATE_OFFSET(SimpleObject, m_creatureFlags, 0x53);
VALIDATE_OFFSET(PointerTool, m_hotspotX, 0x54);
VALIDATE_OFFSET(PointerTool, m_hotspotY, 0x58);
VALIDATE_OFFSET(PointerTool, m_bubble, 0x5c);
VALIDATE_OFFSET(PointerTool, m_text, 0x60);
VALIDATE_SIZE(PointerTool, 0x79);
VALIDATE_OFFSET(Bubble, m_timer, 0x54);
VALIDATE_OFFSET(Bubble, m_text, 0x55);
VALIDATE_OFFSET(Bubble, m_owner, 0x6e);
VALIDATE_OFFSET(Bubble, m_onRight, 0x72);
VALIDATE_OFFSET(Bubble, m_style, 0x73);
VALIDATE_SIZE(Bubble, 0x74);
VALIDATE_OFFSET(CallButton, m_lift, 0x54);
VALIDATE_OFFSET(CallButton, m_floor, 0x58);
VALIDATE_SIZE(CallButton, 0x59);
