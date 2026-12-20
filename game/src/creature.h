// ---- Overview (plain English) ----
// The declaration of the Creature (a norn or grendel) and its small helper records: the attention slot it keeps for
// each kind of object, a vocabulary word, a stimulus (an event with its effect on brain and chemistry) and an
// involuntary-action locus. See creature.cpp for how they are used.
// Creatures.exe (Creatures 1) creature (reconstruction, class 31): a Skeleton with a brain, a biochemistry, a voice,
// a vocabulary, attention slots per object category, stimuli and the biochemistry loci (LocusOwner). Members are in
// src/creature.cpp (stage A: identity, construction, the small virtuals and helpers; later stages: perception,
// language, the behaviour loop, persistence). Layout and member list: refs/creature/survey.md.
#pragma once
#include "skeleton.h"
#include "brain.h"
#include "biochemistry.h"
#include "bacterium.h"
#include "voice.h"
#include "creatureregister.h"

class CInstinct;
class SimpleObject;
class CGenome;
class Creature;

#pragma pack(push, 1)
// What the creature remembers about one kind (category) of object: the last one it noticed, where it was, and
// the perception it caused.
struct AttentionSlot {  // 0x10 bytes, Creature +0x836 [40] by Object::GetCategory
    Object* m_object;   // +0x00 the last object of the category (NULL when the stimulus came from itself)
    BYTE m_input;       // +0x04 the stimulus' input neuron (0xff none)
    BYTE m_intensity;   // +0x05
    int m_x;            // +0x06 where the object was (-1 unknown)
    int m_y;            // +0x0a
    // 1 while an object of this category is (or was last) within hearing
    BYTE m_inEarshot;   // +0x0e
    BYTE m_met;         // +0x0f set by the first contact
    AttentionSlot();    // 0x00424e40
};

// One word of the creature's vocabulary (see vocabword.cpp).
struct VocabWord {      // 0x36 bytes, Creature +0xab6 [80]: 0..15 verbs, 16..55 nouns (16 + category), 56..71 drives
    char m_word[25];    // +0x00 the word as taught / heard
    char m_spoken[25];  // +0x19 the creature's own pronunciation
    int m_strength;     // +0x32 0..255
    VocabWord();                  // 0x00421350
    void Set(const char* text);   // 0x00421360 word = spoken = text, strength 30..50
};

// "Something happened to me": an event sent to a creature, with the brain inputs it excites and up to four
// chemicals it injects (see stimulus.cpp and Creature::ApplyStimulus).
struct Stimulus {        // 0x14 bytes (the stimulus module 0x00407330..0x00407680, not reconstructed yet)
    Object* m_from;      // +0x00
    Creature* m_to;      // +0x04
    BYTE m_significance; // +0x08 attention (lobe 2) boost
    BYTE m_input;        // +0x09 perception (lobe 5) neuron, 0xff none
    // how strongly the perception neuron is excited
    BYTE m_intensity;    // +0x0a
    BYTE m_features;     // +0x0b 1 modulated, 2 input += modifier, 4 works while asleep
    // chemical ids to inject (0 = none) and how much of each
    BYTE m_chemicals[4]; // +0x0c
    BYTE m_amounts[4];   // +0x10
    Stimulus();                                   // 0x00407330 (empty)
    Stimulus(Object* from, Creature* to, BYTE significance, BYTE input, BYTE intensity, BYTE features, BYTE chemical0,
             BYTE amount0, BYTE chemical1, BYTE amount1, BYTE chemical2, BYTE amount2, BYTE chemical3,
             BYTE amount3);                       // 0x00407340
    Stimulus& operator=(const Stimulus& other);   // 0x00407590
    void Post(Object* from, Object* to);          // 0x004073b0 queues a copy from -> to (creatures only; skipped when the queue is full)
    void SendToCreaturesThatSee(Object* from);    // 0x00407410 Post to each creature (not from) that CanSee(from)
    void SendToCreaturesThatHear(Object* from);   // 0x00407470 the same with CanHear
    void SendToCreaturesTouching(Object* from);   // 0x004074d0 each creature from carries (attribute 8) or whose rect meets its rect
};

// One involuntary action (e.g. coughing or sneezing), driven by the chemistry through a receptor.
struct InvoluntaryLocus {  // 2 bytes, Creature +0x2ae5 [8]
    BYTE m_level;          // receptor (tissue 4, loci 0..7): the chance per tick / 256
    BYTE m_refractory;     // ticks left before it can fire again
};

// A living creature: body (Skeleton) + brain + chemistry + language + life cycle. LocusOwner lets the chemistry
// find the creature's receptor / emitter bytes (GetLocus).
class Creature : public Skeleton, public LocusOwner {  // 0x2b85 bytes, vtables 0x00434208 / 0x00434204 (LocusOwner)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00420980
    static const CRuntimeClass classCreature;        // 0x00439c68 (its _GetBaseClass, 0x004209f0, returns RUNTIME_CLASS(Skeleton))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00420a20

    CCreatureRegister m_register;     // +0x07fb the register entry (name, monikers, birth time, birthplace, ...)
    int m_ageTicks;                   // +0x082b ticks alive
    int m_menuId;                     // +0x082f the creature menu command id 0x8014+ (CMainFrame::UpdateCreatureMenu), 0 after Init
    signed char m_action;             // +0x0833 the current decision (lobe 6 neuron)
    BYTE m_actionBoost;               // +0x0834 added twice to the decision neuron each brain tick (guess)
    signed char m_involuntary;        // +0x0835 the current involuntary action 0..7, -1 none
    AttentionSlot m_slots[40];        // +0x0836 by object category
    VocabWord m_words[80];            // +0x0ab6
    int m_cmdNoun;                    // +0x1b96 a spoken command's noun (category) waiting for the attention, -1 none
    int m_cmdVerb;                    // +0x1b9a
    // strength of the queued command's verb, and how many attention changes it stays queued
    BYTE m_cmdVerbLevel;              // +0x1b9e
    BYTE m_cmdTimer;                  // +0x1b9f
    UINT m_chemMemory[40][16];        // +0x1ba0 per category: what chemicals 33..48 its objects gave
    Stimulus m_stimuli[36];           // +0x25a0 the stimulus genes
    Voice m_voice;                    // +0x2870
    SimpleObject* m_sleepZ;           // +0x2ac4 the 'zzzz' shown while asleep
    CBrain* m_brain;                  // +0x2ac8
    CBiochemistry* m_biochemistry;    // +0x2acc
    // the creature's own tick counter (brain / chemistry / dream steps), drives the Decay timing
    DWORD m_tick;                     // +0x2ad0
    BYTE m_sensoryEmitters[6];        // +0x2ad4 tissue 4 emitters: constant, asleep, cold, hot, light, crowding
    BYTE m_fertileEmitter;            // +0x2ada tissue 2 emitter 0
    BYTE m_pregnantEmitter;           // +0x2adb tissue 2 emitter 1
    BYTE m_ovulateReceptor;           // +0x2adc tissue 2 receptor 0
    BYTE m_receptiveReceptor;         // +0x2add tissue 2 receptor 1
    BYTE m_ageReceptors[7];           // +0x2ade tissue 0 receptors 0..6
    InvoluntaryLocus m_involuntaryLoci[8];  // +0x2ae5
    BYTE m_dieReceptor;               // +0x2af5 tissue 3 receptor 0
    BYTE m_floatingLoci[8];           // +0x2af6 tissue 1
    BYTE m_gaitReceptors[8];          // +0x2afe tissue 4 receptors 8..15
    BYTE m_drives[16];                // +0x2b06 tissue 5
    // instincts still to be dreamed (removed once learnt)
    CInstinct* m_instincts[20];       // +0x2b16
    int m_instinctCount;              // +0x2b66
    int m_instinctsToProcess;         // +0x2b6a (dreaming: instincts run instead of thinking)
    BYTE m_age;                       // +0x2b6e life stage 0..7
    BYTE m_sex;                       // +0x2b6f 1 male, 2 female
    DWORD m_gamete;                   // +0x2b70 own moniker while fertile, 0 none
    DWORD m_child;                    // +0x2b74 the conceived genome's moniker, 0 none
    BYTE m_dead;                      // +0x2b78 0 / 0xff (tissue 3 emitter 0)
    // its current disease, if any (state 0 = healthy); not saved by Serialize
    CBacterium m_bacterium;           // +0x2b79

    // stage A: identity, construction, the small virtuals and helpers
    Creature();                                         // 0x00422570
    virtual ~Creature();                                // 0x004227d0 (scalar deleting destructor 0x00422740, vtable +0x04)
    void Init(BOOL fromGenome);                         // 0x004222f0 (the argument is not read)
    void AddToCreatureList();                           // 0x004220b0 g_creatures.Add(this)
    void RemoveFromCreatureList();                      // 0x004220d0
    virtual void HandleActivate1(Message* message);     // +0x14 0x00423530
    virtual void HandleActivate2(Message* message);     // +0x18 0x00423550
    virtual void HandleDeactivate(Message* message);    // +0x1c 0x00423570
    virtual void HandleHit(Message* message);           // +0x28 0x00423590 (empty)
    virtual void Initialise();                          // +0x34 0x00426370
    virtual BOOL References(Object* object);            // +0x48 0x00426b70
    virtual void ForgetReferences(Object* object);      // +0x4c 0x004274b0
    virtual int GetActivePose(int x, int y);            // +0x70 0x00423100 0 head, 2 body, -1 elsewhere
    virtual void GetCenter(int* x, int* y, int part);   // +0x74 0x00423170
    virtual void UpdateSound();                         // +0xa0 0x00422e20
    virtual void Update();                              // +0xa4 0x00422eb0
    virtual int ReachForTarget(BOOL headDown);          // +0xb0 0x00422710
    virtual BYTE* GetLocus(int emitter, BYTE tissue, BYTE locus);  // LocusOwner +0x00 0x00422c00
    BOOL CanSee(Object* object);                        // 0x00423210
    void ForgetObject(Object* object);                  // 0x004252d0 clears it from the attention slot of its category
    void StartGait();                                   // 0x00422220
    void ClearAction();                                 // 0x00422270
    void DropCarried();                                 // 0x00422290
    void BiochemTick();                                 // 0x00422ef0
    void BrainTick();                                   // 0x00422f20
    void InstinctTick();                                // 0x00422fa0
    void Blink();                                       // 0x00423060
    void UpdateExpression();                            // 0x004230a0
    void AttachToMouse();                               // 0x00423780
    void FollowMouse();                                 // 0x00423870
    void AppendName(char* buffer);                      // 0x00424660
    void SayWord(int word);                             // 0x00424c00
    void SpeakTimed(char* text, int* time);             // 0x00424c40
    void Speak(char* text);                             // 0x00424ce0
    void Stimulate(Object* from, int stimulus, int modifier);  // 0x00424e60
    void ClearSensoryLobes();                           // 0x00425080
    void ForgetUnreachable();                           // 0x00425270
    int FirstContactLevel(Object* object);              // 0x00425790
    void Mate();                                        // 0x00425b00
    void Conceive(DWORD father);                        // 0x00425b40
    void StopActivities();                              // 0x00426540
    void Die();                                         // 0x004264c0
    void AgeUp();                                       // 0x00426920
    void GetCarryPosition(int* x, int* y, int* plane);  // 0x0042dc60 where a carried object goes (the hand position)

    // stage B: messages, perception, life cycle, genome (declared only so far)
    virtual void HandlePickup(Message* message);        // +0x20 0x004235a0
    virtual void HandleDrop(Message* message);          // +0x24 0x004236c0
    virtual void HandleMessage6(Message* message);      // +0x2c 0x004238e0 a sentence heard
    virtual void HandleMessage7(Message* message);      // +0x30 0x00423940 a word heard
    virtual void Kill();                                // +0x40 0x00427360
    virtual void Dropped();                             // +0x60 0x00426760 (removed from the world)
    void DropFromHand(Object* from);                    // 0x004237b0
    BOOL CanHear(Object* object);                       // 0x00423280
    int GetReachLevel(Object* object);                  // 0x004233d0
    BOOL IsTouchingCreature(Object* object);            // 0x00423490 (thiscall; does not read this)
    void HandleCommand(int noun, int verb, BYTE nounLevel, BYTE verbLevel);  // 0x00424400
    void StartAction(int action);                       // 0x00424d70
    void ApplyStimulus(Stimulus stimulus, int modifier);  // 0x00424ea0
    void ChooseAttention();                             // 0x004250d0
    void UpdateSenses();                                // 0x00425340
    void UpdateLoci();                                  // 0x00425990
    void SetAsleep(BOOL asleep);                        // 0x004263a0
    void SetRegisterText(char* text);                   // 0x00422110
    void NotifyApplet();                                // 0x00426950
    void GetGeneCounts(int* counts);                    // 0x004269d0
    void ReadGenes(CGenome* genome);                    // 0x004228e0
    void Express();                                     // 0x00426280
    Creature(DWORD moniker, int sex);                   // 0x00425f70

    // stage C: language
    void InitVocabulary();                              // 0x004239c0
    void HearWord(char* text, int word, Object* from);  // 0x00423b00
    void Babyfy(int word);                              // 0x00423c50
    void Simplify(int word);                            // 0x00423e10
    void LearnAllWords();                               // 0x00423f80
    void HearSentence(Object* from, char* text);        // 0x00424030
    int FindCreatureNearHand();                         // 0x004244c0
    void SpeakAction();                                 // 0x004246d0
    void ExpressNeed();                                 // 0x004248b0

    // stage D: the behaviour loop, persistence, reports
    virtual void Serialize(CArchive& ar);               // vtable +0x08 0x004217f0
    int GetStatusText(char* out);                       // 0x00426bc0
    void UpdateHearing();                               // 0x00425400
    void Decide();                                      // 0x004257d0
    void Navigate();                                    // 0x00425ba0
    void ImportGenomes(CArchive& ar);                   // 0x00426590
    void ExportGenomes(CArchive& ar);                   // 0x00426810
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, Creature*& pOb);  // 0x00420a30 (IMPLEMENT_SERIAL)
extern Stimulus* g_defaultStimuli[36];
Stimulus* PopStimulus();      // 0x00407560 the next queued stimulus (ring buffer g_stimulusQueue; NULL when empty)
void PurgeMessages(Object* object);  // 0x004070d0 drops the queued and delayed messages from / to it
void PurgeStimuli(Object* object);   // 0x00407600 drops the queued stimuli from / to it
extern Stimulus* g_stimulusHead;     // 0x00438df4 where the next stimulus goes
extern Stimulus* g_stimulusTail;     // 0x00438df8 the oldest queued stimulus (head == tail: empty)
extern Stimulus g_stimulusQueue[40]; // 0x0043bb48 ring buffer (its construction 0x00407300 / 0x00407310 is compiler-generated)
void PurgeMacros(Object* object);    // 0x0041bd10 (src/macro.cpp): every running macro forgets the object (Macro::ForgetObject)  // 0x00439c80 the default stimuli (static objects in creature.cpp)
VALIDATE_SIZE(AttentionSlot, 0x10);
VALIDATE_SIZE(VocabWord, 0x36);
VALIDATE_SIZE(Stimulus, 0x14);
VALIDATE_OFFSET(Creature, m_target, 0x7e6);
VALIDATE_OFFSET(Creature, m_register, 0x7fb);
VALIDATE_OFFSET(Creature, m_slots, 0x836);
VALIDATE_OFFSET(Creature, m_words, 0xab6);
VALIDATE_OFFSET(Creature, m_chemMemory, 0x1ba0);
VALIDATE_OFFSET(Creature, m_stimuli, 0x25a0);
VALIDATE_OFFSET(Creature, m_voice, 0x2870);
VALIDATE_OFFSET(Creature, m_brain, 0x2ac8);
VALIDATE_OFFSET(Creature, m_biochemistry, 0x2acc);
VALIDATE_OFFSET(Creature, m_involuntaryLoci, 0x2ae5);
VALIDATE_OFFSET(Creature, m_drives, 0x2b06);
VALIDATE_OFFSET(Creature, m_instincts, 0x2b16);
VALIDATE_OFFSET(Creature, m_dead, 0x2b78);
VALIDATE_OFFSET(Creature, m_bacterium, 0x2b79);
VALIDATE_SIZE(Creature, 0x2b85);
