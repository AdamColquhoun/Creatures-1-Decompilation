// ---- Overview (plain English) ----
// Declares Object, the base class of every thing in the world, and Message, one entry of the queue that
// objects use to tell each other things ("you were activated", "you were hit", "you were picked up").
// Also declares the global lists (all objects, objects waiting to be deleted), the selected creature and the
// helper functions that post messages and stimuli to creatures.
//
// Creatures.exe (Creatures 1) game object (reconstruction): the 0x48 byte base of every object in the world (scenery,
// simple and compound objects, vehicles, creatures). Each object is in the list g_objects; its scripts are fired
// through Macro::Fire with its classifier, and it receives queued messages (activate, hit, pickup, ...) through
// HandleMessage. Members are in src/object.cpp; the DECLARE_SERIAL members are written out. Stage A (class 20):
// construction, saving, the lists, messages, limits and the small virtuals; stage B: the sound members (through the
// SoundManager, scaled by the distance from the view), the visibility test, FindObjectUnder and ShowBubble.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CGallery;
class Entity;
class Object;
class PointerTool;  // src/simpleobject.h
class Bubble;       // src/simpleobject.h
class Vehicle;      // src/vehicle.h

#pragma pack(push, 1)
// Message: "from did something of this type to to"; delivered later by the message queue (messages.cpp).
struct Message {      // 0x18 bytes, an entry of the message queue (PostObjectMessage 0x00406f20)
    Object* m_from;   // +0x00
    Object* m_to;     // +0x04
    int m_type;       // +0x08 0 activate 1, 1 activate 2, 2 deactivate, 3 hit, 4 pickup, 5 drop, 6, 7, 8 initialise, 9
    // Extra data, used by some message types.
    int m_param1;     // +0x0c
    int m_param2;     // +0x10
    // How many ticks to wait before delivering (0 = next time the queue is processed).
    int m_delay;      // +0x14
    Message& operator=(const Message& other);  // 0x00406ee0 (src/messages.cpp)
};

// Object: see object.cpp. Subclasses: Scenery, SimpleObject (with PointerTool, Bubble, Blackboard, CallButton),
// CompoundObject (with Vehicle and Lift) and the creature classes.
class Object : public CObject {  // 0x48 bytes, vtable 0x004333f8, CRuntimeClass 0x00438fe0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040a780
    static const CRuntimeClass classObject;          // 0x00438fe0 (its _GetBaseClass, 0x0040a7f0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040a820

    DWORD m_classifier;     // +0x04 family << 24 | genus << 16 | species << 8 (the low byte selects a script event)
    BYTE m_movementStatus;  // +0x08 0 autonomous, 1 mouse driven, 2 floating, 3 in a vehicle, 4 carried
    // Attribute bits (CAOS ATTR): 0x40 means the object stays inside the room it is in; 0x08 marks a container
    // that can carry other objects (see FindObjectUnder).
    BYTE m_attributes;      // +0x09 (0x40: limited to the room under it)
    RECT m_limits;          // +0x0a the rectangle the object may move in
    Object* m_carrier;      // +0x1a the vehicle or object carrying it
    Object* m_value1e;      // +0x1e another referenced object (cleared by ForgetReferences)
    // The object's activity state (CAOS ACTV), e.g. which state a simple object is in.
    BYTE m_value22;         // +0x22 (SimpleObject indexes a pose table with it)
    int m_soundHandle;      // +0x23 the controlled sound playing (SoundManager slot), -1 when none
    DWORD m_soundId;        // +0x27 the controlled sound, 0 when none
    BOOL m_soundLooping;    // +0x2b the controlled sound repeats
    int m_objectVars[3];    // +0x2f OBV0 - OBV2
    CGallery* m_gallery;    // +0x3b
    // m_value3f / m_value43: the timer (CAOS TICK): m_value3f is the rate in ticks (0 = off), m_value43 counts down
    // to the next timer event.
    int m_value3f;          // +0x3f
    int m_value43;          // +0x43
    BYTE m_alive;           // +0x47 1 until Kill

    Object();                                                        // 0x0040c020
    Object(int fileId, int index, int count, BOOL locked);          // 0x0040c190 (the gallery: CGallery::Get)
    virtual ~Object();                                              // 0x0040c210 (scalar deleting destructor 0x0040c170, vtable +0x04)
    virtual void Serialize(CArchive& ar);                           // 0x0040af00, vtable +0x08
    // vtable +0x0c / +0x10: CObject's AssertValid / Dump
    // One handler per message type; the base versions stimulate the creature that sent the message.
    virtual void HandleActivate1(Message* message);                 // +0x14 0x0040c400
    virtual void HandleActivate2(Message* message);                 // +0x18 0x0040c420
    virtual void HandleDeactivate(Message* message);                // +0x1c 0x0040c440
    virtual void HandlePickup(Message* message);                    // +0x20 0x0040c480
    virtual void HandleDrop(Message* message);                      // +0x24 0x0040c4a0
    virtual void HandleHit(Message* message);                       // +0x28 0x0040c460
    virtual void HandleMessage6(Message* message);                  // +0x2c 0x0040c4b0
    virtual void HandleMessage7(Message* message);                  // +0x30 0x0040c4c0
    virtual void Initialise();                                      // +0x34 0x0040c2b0 posts message 8 to itself
    virtual void HandleInitialise();                                // +0x38 0x0040c4d0 (message 8) fires script event 7
    virtual void HandleMessage9();                                  // +0x3c 0x0040c4f0 (message 9) fires script event 8
    virtual void Kill();                                            // +0x40 0x00410c50 moves the object to g_deadObjects
    virtual BOOL IsUnreferenced();                                  // +0x44 0x00410bb0 no object or macro refers to it
    virtual BOOL References(Object* object);                        // +0x48 0x00410c30
    virtual void ForgetReferences(Object* object);                  // +0x4c 0x00410d30
    // MoveBy / MoveTo only change the position; the AndRedraw versions also mark the screen for repainting.
    virtual void MoveBy(int dx, int dy);                            // +0x50 0x0040c090
    virtual void MoveTo(int x, int y);                              // +0x54 0x0040c0a0
    virtual void MoveByAndRedraw(int dx, int dy);                   // +0x58 0x0040c0b0
    virtual void MoveToAndRedraw(int x, int y);                     // +0x5c 0x0040c0c0
    virtual void Dropped();                                         // +0x60 0x00410ec0 no carrier, autonomous
    virtual BOOL IsBelowWorld();                                    // +0x64 0x0040c640 GetY() > 1200
    virtual void GetRect(RECT* rect);                               // +0x68 0x0040c0d0
    virtual int GetPlane();                                         // +0x6c 0x0040c0e0
    virtual int GetActivePose(int part, int unused);                // +0x70 0x0040ca10
    virtual void GetCenter(int* x, int* y, int part);               // +0x74 0x0040c0f0
    virtual int GetX();                                             // +0x78 0x0040c100
    virtual int GetY();                                             // +0x7c 0x0040c110
    virtual int GetWidth();                                         // +0x80 0x0040c120
    virtual int GetHeight();                                        // +0x84 0x0040c130
    // Animation and pose functions, used by the CAOS commands ANIM, OVER, POSE, BASE and PRLD.
    virtual char* SetAnimation(char* text, int part);               // +0x88 0x0040cc70 returns the text after its ']'
    virtual BOOL IsAnimationDone(int part);                         // +0x8c 0x0040cc90
    virtual BOOL SetPose(BYTE pose, int part);                      // +0x90 0x0040cca0
    virtual int GetPose(int part);                                  // +0x94 0x0040ccb0
    virtual char* TouchAnimation(char* text, int part);             // +0x98 0x0040ccc0 (SetAnimation)
    virtual void SetBasePose(BYTE pose, int part);                  // +0x9c 0x0040cce0
    virtual void UpdateSound();                                     // +0xa0 0x0040c900 keeps the controlled sound going
    virtual void Update();                                          // +0xa4 0x0040c140
    virtual void SetText(char* text);                               // +0xa8 0x0040c150
    virtual void Say(char* text);                                   // +0xac 0x0040c160

    void Init();                                                    // 0x0040bf90 the members (both constructors)
    void AddToList();                                               // 0x0040c290 g_objects.Add(this)
    void RemoveFromList();                                          // 0x0040c320
    void HandleMessage(Message* message);                           // 0x0040c360
    int GetCategory();                                              // 0x0040ca20 the family / genus index (0 for other families)
    void RecalcLimits();                                            // 0x0040ca70
    BOOL FireScript(DWORD event, Object* from, BOOL force);         // 0x0040cc40 Macro::Fire with the classifier | event
    // stage B
    Object* FindObjectUnder(BYTE mask, BYTE value);                 // 0x0040c500 the highest-plane object it overlaps
    void GetSoundLevels(int* volume, int* pan);                     // 0x0040c660 (-10000..0, -10000..10000)
    int GetVisibility();                                            // 0x0040c7c0 0 off screen, 1 on screen, 2 near it
    Bubble* ShowBubble(char* text, int arg2, int style);            // 0x0040cb80 a new Bubble on the side facing the view's middle (NULL if new fails)
    void PlaySound(DWORD id, int mode);                             // 0x00410d60
    void PlayControlledSound(DWORD id, BOOL looping);               // 0x00410db0
    void StopSound(int fade);                                       // 0x00410e60
    void StopControlledSound();                                     // 0x00410e90
};

#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, Object*& pOb);  // 0x0040a830 (IMPLEMENT_SERIAL)

// The message queue functions and globals. The queue is filled by the PostMessage... functions and emptied
// once per tick, which calls HandleMessage on each message's target.
Message* PopMessage();        // 0x00407020 the oldest queued message, else the first delayed one that is due (NULL when none)
extern CObArray g_objects;      // 0x0043aab8 every object in the world
extern CObArray g_deadObjects;  // 0x0043a7d8 killed objects, deleted later
extern Object* g_pointer;       // 0x0043b080 the selected creature (the default owner of scripts)
extern Object* g_freeObject;    // 0x00438238 an object given the whole world as its limits
extern PointerTool* g_pointerTool;  // 0x0043bf04 the hand
// not reconstructed yet (placeholders)
void PostObjectMessage(Object* from, Object* to, int type, int param1, int param2, int delay);  // 0x00406f20
void PostMessageToCreatures(Object* from, int type, int param1, int param2, int delay);  // 0x004071a0 to each creature (not from) that CanSee(from)
void StimulateCreature(Object* object, Object* creature, int stimulus);  // 0x00407680 (creatures only, stimulus < 36)
void PostMessageToCreaturesInEarshot(Object* from, int type, int param1, int param2, int delay);  // 0x00407200 to each creature (not from) that CanHear(from)
void PostMessageToTouchingCreatures(Object* from, int type, int param1, int param2, int delay);  // 0x00407260 to each creature
    // (not from) it carries (attribute 8) or whose GetRect intersects its own
void StimulateCreaturesThatSee(Object* object, int stimulus);       // 0x004076c0 each creature that CanSee it: its own stimulus gene
void StimulateCreaturesThatHear(Object* object, int stimulus);      // 0x00407720 the same with CanHear
void StimulateCreaturesTouching(Object* object, int stimulus);      // 0x00407780 the same with Creature::IsTouchingCreature
// the message queues (src/messages.cpp)
extern int g_delayedMessageCount;      // 0x00438de8 used slots of g_delayedMessages
extern Message* g_messageHead;         // 0x00438dec where the next message goes
extern Message* g_messageTail;         // 0x00438df0 the oldest queued message (head == tail: empty)
extern Message g_messages[40];         // 0x0043b3c8 ring buffer of undelayed messages
extern Message g_delayedMessages[40];  // 0x0043b788 delayed messages (m_delay = due tick, 0: free slot)
VALIDATE_SIZE(Message, 0x18);
VALIDATE_SIZE(Object, 0x48);
VALIDATE_OFFSET(Object, m_limits, 0x0a);
VALIDATE_OFFSET(Object, m_carrier, 0x1a);
VALIDATE_OFFSET(Object, m_soundHandle, 0x23);
VALIDATE_OFFSET(Object, m_objectVars, 0x2f);
VALIDATE_OFFSET(Object, m_gallery, 0x3b);
VALIDATE_OFFSET(Object, m_alive, 0x47);
