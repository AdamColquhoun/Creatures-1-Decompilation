// ---- Overview (plain English) ----
// The norn (or grendel) itself. A Creature is a Skeleton (the animated body made of limbs) plus everything that
// makes it alive: a brain (CBrain), a body chemistry (CBiochemistry), a disease slot (CBacterium), a voice and an
// 80-word vocabulary, instincts to dream, an attention slot for each kind of object, and the stimulus genes that say
// what each kind of event does to it. This file covers its whole life: being built from its genome (Express,
// ReadGenes), the per-tick loop (sense -> think -> decide -> act: UpdateSenses, BrainTick, Decide, StartAction),
// language (hearing, learning and saying words), the body loci the chemistry reads and writes (GetLocus,
// UpdateLoci), mating and conception, ageing and death, and saving / loading / exporting (Serialize, Import /
// ExportGenomes).
// Creatures.exe (Creatures 1) creature (reconstruction). Class declaration: src/creature.h.
// Expanded from IMPLEMENT_SERIAL(Creature, Skeleton, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00422740 scalar deleting destructor, the AFX_CLASSINIT
// initializer 0x00420a00 / 0x00420a10 (static object below), the 36 dynamic initializers 0x00420a50..0x00421330 of the
// default stimuli (the static objects below), the inline ~Voice copy 0x00422760 and the EH unwind funclets.
// compiler-generated stimulus initializers: 0x00420a60 0x00420aa0 0x00420ae0 0x00420b20 0x00420b60 0x00420ba0 0x00420be0 0x00420c20
// compiler-generated stimulus initializers: 0x00420c60 0x00420ca0 0x00420ce0 0x00420d20 0x00420d60 0x00420da0 0x00420de0 0x00420e20
// compiler-generated stimulus initializers: 0x00420e60 0x00420ea0 0x00420ee0 0x00420f20 0x00420f60 0x00420fa0 0x00420fe0 0x00421020
// compiler-generated stimulus initializers: 0x00421060 0x004210a0 0x004210e0 0x00421120 0x00421160 0x004211a0 0x004211e0 0x00421220
// compiler-generated stimulus initializers: 0x00421260 0x004212a0 0x004212e0 0x00421320
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "creature.h"
#include "simpleobject.h"
#include "body.h"
#include "limb.h"
#include "display.h"
#include "mapdata.h"
#include "instinct.h"
#include "macro.h"
#include "genome.h"
#include "blackboard.h"
#include "vehicle.h"
#include "compoundobject.h"
#include "score.h"
#include "sfcdoc.h"

// RE_CLASS(Creature)
// RE_HOOK(CreateObject, 0x00420980)
// RE_HOOK(GetRuntimeClass, 0x00420a20)
// RE_HOOK(operator>>, 0x00420a30)
// RE_HOOK(AddToCreatureList, 0x004220b0)
// RE_HOOK(RemoveFromCreatureList, 0x004220d0)
// RE_HOOK(StartGait, 0x00422220)
// RE_HOOK(ClearAction, 0x00422270)
// RE_HOOK(Init, 0x004222f0)
// RE_HOOK(Creature, 0x00422570)
// RE_HOOK(ReachForTarget, 0x00422710)
// RE_HOOK(~Creature, 0x004227d0)
// RE_HOOK(Update, 0x00422eb0)
// RE_HOOK(Blink, 0x00423060)
// RE_HOOK(UpdateExpression, 0x004230a0)
// RE_HOOK(GetActivePose, 0x00423100)
// RE_HOOK(GetCenter, 0x00423170)
// RE_HOOK(CanSee, 0x00423210)
// RE_HOOK(HandleActivate1, 0x00423530)
// RE_HOOK(HandleActivate2, 0x00423550)
// RE_HOOK(HandleDeactivate, 0x00423570)
// RE_HOOK(HandleHit, 0x00423590)
// RE_HOOK(AppendName, 0x00424660)
// RE_HOOK(FirstContactLevel, 0x00425790)
// RE_HOOK(Initialise, 0x00426370)
// RE_HOOK(References, 0x00426b70)
// RE_HOOK(ForgetReferences, 0x004274b0)
// RE_HOOK(DropCarried, 0x00422290)
// RE_HOOK(GetLocus, 0x00422c00)
// RE_HOOK(UpdateSound, 0x00422e20)
// RE_HOOK(BiochemTick, 0x00422ef0)
// RE_HOOK(BrainTick, 0x00422f20)
// RE_HOOK(InstinctTick, 0x00422fa0)
// RE_HOOK(AttachToMouse, 0x00423780)
// RE_HOOK(FollowMouse, 0x00423870)
// RE_HOOK(SayWord, 0x00424c00)
// RE_HOOK(SpeakTimed, 0x00424c40)
// RE_HOOK(Speak, 0x00424ce0)
// RE_HOOK(Stimulate, 0x00424e60)
// RE_HOOK(ClearSensoryLobes, 0x00425080)
// RE_HOOK(ForgetUnreachable, 0x00425270)
// RE_HOOK(ForgetObject, 0x004252d0)
// RE_HOOK(Mate, 0x00425b00)
// RE_HOOK(Conceive, 0x00425b40)
// RE_HOOK(Die, 0x004264c0)
// RE_HOOK(StopActivities, 0x00426540)
// RE_HOOK(AgeUp, 0x00426920)
// RE_HOOK(GetCarryPosition, 0x0042dc60)
// RE_HOOK(CanHear, 0x00423280)
// RE_HOOK(GetReachLevel, 0x004233d0)
// RE_HOOK(IsTouchingCreature, 0x00423490)
// RE_HOOK(HandlePickup, 0x004235a0)
// RE_HOOK(HandleDrop, 0x004236c0)
// RE_HOOK(DropFromHand, 0x004237b0)
// RE_HOOK(HandleMessage6, 0x004238e0)
// RE_HOOK(HandleMessage7, 0x00423940)
// RE_HOOK(HandleCommand, 0x00424400)
// RE_HOOK(StartAction, 0x00424d70)
// RE_HOOK(ApplyStimulus, 0x00424ea0)
// RE_HOOK(ChooseAttention, 0x004250d0)
// RE_HOOK(UpdateSenses, 0x00425340)
// RE_HOOK(UpdateLoci, 0x00425990)
// RE_HOOK(SetAsleep, 0x004263a0)
// RE_HOOK(SetRegisterText, 0x00422110)
// RE_HOOK(NotifyApplet, 0x00426950)
// RE_HOOK(GetGeneCounts, 0x004269d0)
// RE_HOOK(ReadGenes, 0x004228e0)
// RE_HOOK(Express, 0x00426280)
// RE_HOOK(Creature, 0x00425f70)
// RE_HOOK(Dropped, 0x00426760)
// RE_HOOK(Kill, 0x00427360)
// RE_HOOK(InitVocabulary, 0x004239c0)
// RE_HOOK(HearWord, 0x00423b00)
// RE_HOOK(Babyfy, 0x00423c50)
// RE_HOOK(Simplify, 0x00423e10)
// RE_HOOK(LearnAllWords, 0x00423f80)
// RE_HOOK(HearSentence, 0x00424030)
// RE_HOOK(FindCreatureNearHand, 0x004244c0)
// RE_HOOK(SpeakAction, 0x004246d0)
// RE_HOOK(ExpressNeed, 0x004248b0)
// RE_HOOK(UpdateHearing, 0x00425400)
// RE_HOOK(Decide, 0x004257d0)
// RE_HOOK(GetStatusText, 0x00426bc0)
// RE_HOOK(Navigate, 0x00425ba0)
// RE_HOOK(ImportGenomes, 0x00426590)
// RE_HOOK(ExportGenomes, 0x00426810)
// RE_HOOK(Serialize, 0x004217f0)

// The 36 built-in stimuli a creature starts with, before its stimulus genes override them (Init copies them in).
// the default stimuli (from, to, significance, input, intensity, features, then 4 x (chemical, amount))
static Stimulus s_stimulus0(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus1(NULL, NULL, 0x20, 0, 0xff, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus2(NULL, NULL, 0x50, 0, 0xff, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus3(NULL, NULL, 0x20, 1, 0xff, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus4(NULL, NULL, 0x78, 1, 0xff, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus5(NULL, NULL, 0x5a, 10, 0xff, 1, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus6(NULL, NULL, 0x1e, 11, 0xff, 1, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus7(NULL, NULL, 0, 2, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus8(NULL, NULL, 0xff, 0xff, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus9(NULL, NULL, 0, 8, 0x80, 4, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus10(NULL, NULL, 0, 0xff, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus11(NULL, NULL, 0, 0xff, 0xb4, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus12(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus13(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus14(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus15(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus16(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus17(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus18(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus19(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus20(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus21(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus22(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus23(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus24(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus25(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus26(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus27(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus28(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus29(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus30(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus31(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus32(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus33(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus34(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
static Stimulus s_stimulus35(NULL, NULL, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
Stimulus* g_defaultStimuli[36] = {  // 0x00439c80
    &s_stimulus0, &s_stimulus1, &s_stimulus2, &s_stimulus3, &s_stimulus4, &s_stimulus5, &s_stimulus6, &s_stimulus7,
    &s_stimulus8, &s_stimulus9, &s_stimulus10, &s_stimulus11, &s_stimulus12, &s_stimulus13, &s_stimulus14,
    &s_stimulus15, &s_stimulus16, &s_stimulus17, &s_stimulus18, &s_stimulus19, &s_stimulus20, &s_stimulus21,
    &s_stimulus22, &s_stimulus23, &s_stimulus24, &s_stimulus25, &s_stimulus26, &s_stimulus27, &s_stimulus28,
    &s_stimulus29, &s_stimulus30, &s_stimulus31, &s_stimulus32, &s_stimulus33, &s_stimulus34, &s_stimulus35};
// Facial expression thresholds per drive (see UpdateExpression); 255 means that drive never changes the face.
static const int s_expressionLow[16] = {  // 0x00439d28 a drive above it: no smile
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 255, 128, 255, 255, 255, 255};
// Per decision (lobe 6 neuron): 0 always blocked, 1 always allowed, 2 only without a target, 3 only with a target
// (see ChooseAttention, which writes the resulting "blocked" flag into each decision neuron).
static const char s_actionTargetRule[16] = {1, 3, 3, 3, 3, 3, 3, 1, 1, 2, 1, 1, 0, 0, 0, 0};  // 0x00439d10
static BYTE s_dummyLocus;                    // 0x00439d20 the target of an invalid locus
static const int s_carryPlaneOffsets[4] = {-1, 1, 1, -1};  // 0x0043a568 a carried object's plane offset by direction
// stage D2: Navigate's tables
// How strongly each drive counts when Navigate decides whether to move towards a better room (255 = full weight).
static const int s_driveWeights[16] = {255, 120, 255, 255, 255, 220, 200, 180, 200, 255, 100, 180, 255, 255, 255, 255};  // 0x00439fe8
// the six moves: 0 / 1 lift (category 27) verb 1 / 2, 2 / 3 vehicle (category 2) verb 1 / 4, 4 / 5 walk left / right
static const signed char s_liftScores[2][6] = {{-9, -9, 0, 0, 0, 0}, {0, 0, -9, 0, 0, 0}};  // 0x00439f90 by a lift in view
static const signed char s_vehicleScores[3][6] = {{0, 0, -9, -9, 1, 1}, {0, 0, 0, 0, 0, 0}, {0, 0, -9, 8, -1, -1}};  // 0x00439f9c none / m_value22 0 / other
static const signed char s_sideScores[2][6] = {{0, 0, 0, 0, 5, -5}, {0, 0, 0, 0, -5, 5}};  // 0x00439fae by the goal to the right
static const signed char s_aboveScores[6] = {0, 9, 5, 0, 1, 1};  // 0x00439fba the goal above m_limits.top
static const signed char s_belowScores[6] = {9, 0, 5, 0, 1, 1};  // 0x00439fc0 the goal below m_limits.bottom
static const signed char s_outsideScores[2][6] = {{0, 2, 1, 0, 0, 0}, {0, 0, 0, 0, 2, 2}};  // 0x00439fc6 by no room / an outdoor room
static const signed char s_moveNouns[8] = {27, 27, 2, 2, -1, -1, 0, 0};  // 0x00439fd8
static const signed char s_moveVerbs[8] = {1, 2, 1, 4, 10, 11, 0, 0};    // 0x00439fe0
static const int s_expressionHigh[16] = {  // 0x00439d68 a drive above it: a frown
    192, 192, 192, 192, 192, 192, 192, 192, 192, 192, 255, 192, 255, 255, 255, 255};

// Factory used by MFC when loading a creature from a save file.
// 0x00420980
CObject* __stdcall Creature::CreateObject()
{
    return new Creature;
}

// MFC run-time type plumbing (IMPLEMENT_SERIAL written out by hand); a Creature's base class is Skeleton.
static CRuntimeClass* __stdcall Creature_GetBaseClass()  // 0x004209f0
{
    return RUNTIME_CLASS(Skeleton);
}

const CRuntimeClass Creature::classCreature = {
    "Creature", sizeof(Creature), 1, &Creature::CreateObject, &Creature_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Creature(RUNTIME_CLASS(Creature));

// Returns the class description for MFC.
// 0x00420a20
CRuntimeClass* Creature::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCreature;
}

// Reads a Creature pointer from a save file, creating the creature when needed.
// 0x00420a30
CArchive& AFXAPI operator>>(CArchive& ar, Creature*& pOb)
{
    pOb = (Creature*)ar.ReadObject(RUNTIME_CLASS(Creature));
    return ar;
}

// Registers the creature in the global list of creatures (g_creatures).
// 0x004220b0
void Creature::AddToCreatureList()
{
    // Ordinal_5191 (0x0043113a) = CObArray/CPtrArray::SetAtGrow(int, void*), ECX = &g_creatures (0x0043b088).
    // DAT_0043b090 is g_creatures.m_nSize, so the inline Add(this) is SetAtGrow(m_nSize, this).
    g_creatures.Add(this);
}

// Takes the creature out of the global list and refreshes the Creatures menu.
// 0x004220d0
void Creature::RemoveFromCreatureList()
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        if (g_creatures[i] == this) {
            g_creatures.RemoveAt(i, 1);
            g_mainFrame->UpdateCreatureMenu();
            return;
        }
    }
}

// Starts the walking animation chosen by the gait receptors: the gait whose receptor is highest wins (gait 0 by
// default).
// 0x00422220
void Creature::StartGait()
{
    int g = 0;
    int best = 0;
    BYTE level = 0;
    do {
        // REVIEW-BUG R-GA-18: off by one. It checks that gait g + 1 exists but then picks gait g, so an empty gait
        // can be started (an empty animation) and a defined one can be skipped. For g = 7 it reads m_gaits[8], one
        // past the end of the 8-entry array (the first byte of the next member, m_target).
        if (m_gaits[g + 1][0] != '\0' && level < m_gaitReceptors[g]) {
            best = g;
            level = m_gaitReceptors[g];
        }
        g++;
    } while (g < 8);
    StartAnimation(m_gaits[best]);
}

// Switches off the brain's neuron for the current decision.
// 0x00422270
void Creature::ClearAction()
{
    m_brain->SetNeuronOutput(6, (int)(char)m_action, 0);
}

// Common set-up of a new creature: default stimuli, all loci and drives at rest, no instincts, age 0, not dead,
// default register strings, then adds it to the creature list.
// 0x004222f0
void Creature::Init(BOOL fromGenome)
{
    m_sleepZ = NULL;
    m_actionBoost = 0;
    m_action = 0;
    m_attributes |= 2;
    m_involuntary = -1;
    m_classifier = 0x4000000;  // family 4: creatures (the genus / species bytes are filled in later)
    m_cmdNoun = -1;

    for (int s = 0; s < 36; s++) {
        m_stimuli[s] = *g_defaultStimuli[s];
    }

    m_sensoryEmitters[0] = 0xff;  // the "constant" emitter is always full
    m_sensoryEmitters[4] = 0x80;  // light: medium
    m_sensoryEmitters[1] = 0;
    m_sensoryEmitters[2] = 0;
    m_sensoryEmitters[3] = 0;
    m_sensoryEmitters[5] = 0;
    m_fertileEmitter = 0;
    m_ovulateReceptor = 0;
    m_receptiveReceptor = 0;
    m_dieReceptor = 0;
    for (int i = 0; i < 7; i++) {
        m_ageReceptors[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        m_involuntaryLoci[i].m_level = 0;
        m_involuntaryLoci[i].m_refractory = 0;
    }
    for (int i = 0; i < 8; i++) {
        m_gaitReceptors[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        m_floatingLoci[i] = 0;
    }
    for (int i = 0; i < 16; i++) {
        m_drives[i] = 0;
    }

    m_instinctCount = 0;
    m_instinctsToProcess = 0;
    m_age = 0;
    m_child = 0;
    m_gamete = 0;
    m_tick = 0;
    m_dead = 0;
    m_ageTicks = 0;

    for (int c = 0; c < 40; c++) {
        for (int d = 0; d < 16; d++) {
            m_chemMemory[c][d] = 0;
        }
    }

    char text[256] = "";

    m_register.m_unknown04 = (DWORD)(long)this;

    CString name;
    name.LoadString(0xef1f);
    m_register.m_strings[1] = (LPCSTR)name;

    wsprintf(text, "%lx", m_moniker);
    m_register.m_strings[0] = text;
    wsprintf(text, "%lx", m_value50);
    m_register.m_strings[2] = text;
    wsprintf(text, "%lx", m_value4c);
    m_register.m_strings[3] = text;
    wsprintf(text, "The birthplace");
    m_register.m_strings[5] = text;

    m_menuId = 0;
    AddToCreatureList();
}

// Default constructor, used when loading from a save file (Serialize fills in the rest).
// 0x00422570
Creature::Creature()
{
    Init(FALSE);
}

// Reaches for the target only if it is within 55 pixels horizontally; otherwise returns -1 (out of reach).
// 0x00422710
int Creature::ReachForTarget(BOOL headDown)
{
    int dx = m_footX - m_targetX;
    if (abs(dx) < 0x37) {
        return Skeleton::ReachForTarget(headDown);
    }
    return -1;
}

// Frees the brain, the chemistry and any instincts not yet dreamed, and leaves the creature list.
// 0x004227d0
Creature::~Creature()
{
    if (m_brain != NULL) {
        delete m_brain;
    }
    if (m_biochemistry != NULL) {
        delete m_biochemistry;
    }
    int i = 0;
    if (0 < m_instinctCount) {
        CInstinct** instinct = m_instincts;
        do {
            if (*instinct != NULL) {
                delete *instinct;
            }
            instinct++;
            i++;
        } while (i < m_instinctCount);
    }
    RemoveFromCreatureList();
}

// Per-tick housekeeping while alive: updates the face, keeps the constant emitter full, resets the pose-step
// counter and sets the "asleep" emitter (0xff while asleep, m_value115 is the asleep flag).
// 0x00422eb0
void Creature::Update()
{
    if (m_dead == 0) {
        UpdateExpression();
        m_sensoryEmitters[0] = 0xff;
        m_poseSteps = 0;
        m_sensoryEmitters[1] = (m_value115 == 0) - 1;
    }
}

// Eyes are open while awake and alive, except for a random blink 1 tick in 21.
// 0x00423060
void Creature::Blink()
{
    if (m_value115 == 0 && m_dead == 0 && rand() % 21 != 0) {
        m_eyesOpen = 1;
        return;
    }
    m_eyesOpen = 0;
}

// Picks the face from the drives: 1 = happy by default, 0 = neutral if any drive is above its low threshold, 2 =
// unhappy if any drive is above its high threshold.
// 0x004230a0
void Creature::UpdateExpression()
{
    m_expression = 1;
    for (int i = 0; i < 16; i++) {
        if (m_expression == 1 && s_expressionLow[i] < m_drives[i]) {
            m_expression = 0;
        }
        if (s_expressionHigh[i] < m_drives[i]) {
            m_expression = 2;
        }
    }
}

// Which part of the creature is at a screen point: 0 the head (limb 0), 2 the body, -1 neither. Used for clicks
// (e.g. tickling the head or slapping the body).
// 0x00423100
int Creature::GetActivePose(int x, int y)
{
    RECT rect;
    POINT pt;

    m_limbs[0]->GetRect(&rect);
    pt.x = x;
    pt.y = y;
    if (PtInRect(&rect, pt)) {
        return 0;
    }
    m_body->GetRect(&rect);
    pt.x = x;
    pt.y = y;
    return PtInRect(&rect, pt) ? 2 : -1;
}

// The point other objects aim at: part 1 is the middle of the body, anything else the end of limb 0 (the head).
// 0x00423170
void Creature::GetCenter(int* x, int* y, int part)
{
    if (part == 0) {
        *x = m_limbEndX[0];
        *y = m_limbEndY[0];
        return;
    }
    if (part == 1) {
        RECT rect;
        m_body->GetRect(&rect);
        *x = rect.left + (rect.right - rect.left) / 2;
        *y = (rect.bottom - rect.top) / 2 + rect.top;
        return;
    }
    *x = m_limbEndX[0];
    *y = m_limbEndY[0];
}

// Simple sight test: the object is within 500 pixels left or right, and between 200 pixels above and 32 below the
// feet. Walls are not taken into account.
// 0x00423210
BOOL Creature::CanSee(Object* object)
{
    int x = object->GetX();
    int y = object->GetY();
    if (object == this) {
        return FALSE;
    }
    int dx = x - m_footX;
    if (abs(dx) < 500 && y > m_footY - 200 && y < m_footY + 0x20) {
        return TRUE;
    }
    return FALSE;
}

// "Activate 1" message (e.g. the hand tickling the creature): runs its script 1 unless it is dead.
// 0x00423530
void Creature::HandleActivate1(Message* message)
{
    if (!m_dead) {
        FireScript(1, message->m_from, TRUE);
    }
}

// "Activate 2" message (e.g. the hand slapping): runs its script 2 unless it is dead.
// 0x00423550
void Creature::HandleActivate2(Message* message)
{
    if (m_dead == 0) {
        FireScript(2, message->m_from, TRUE);
    }
}

// "Deactivate" message: runs its script 0 unless it is dead.
// 0x00423570
void Creature::HandleDeactivate(Message* message)
{
    if (m_dead == 0) {
        Object::FireScript(0, message->m_from, TRUE);
    }
}

// Creatures ignore "hit" messages.
// 0x00423590
void Creature::HandleHit(Message* message)
{
}

// Appends the creature's own pronunciation of its name (word 16), plus a space, to a sentence being built.
// 0x00424660
void Creature::AppendName(char* buffer)
{
    strcat(buffer, m_words[16].m_spoken);
    strcat(buffer, " ");
}

// Attention boost for an object: 0xb4 the first time the creature ever meets something of that category, 0x50
// afterwards (novelty is more interesting).
// 0x00425790
int Creature::FirstContactLevel(Object* object)
{
    int category = object->GetCategory();
    if (m_slots[category].m_met == 0) {
        m_slots[category].m_met = 1;
        return 0xb4;
    }
    return 0x50;
}

// Called once the creature is placed in the world: works out its room limits, lays out its limbs and posts itself
// message 8.
// 0x00426370
void Creature::Initialise()
{
    RecalcLimits();
    Arrange();
    PostObjectMessage(this, this, 8, 0, 0, 0);
}

// Does this creature hold a pointer to the object (its sleep 'zzz', anything the Skeleton refers to, or an
// attention slot)? Used before an object is deleted.
// 0x00426b70
BOOL Creature::References(Object* object)
{
    if (m_sleepZ != object) {
        if (!Skeleton::References(object)) {
            for (int i = 0; i < 40; i++) {
                if (m_slots[i].m_object == object) {
                    return TRUE;
                }
            }
            return FALSE;
        }
    }
    return TRUE;
}

// Drops every pointer this creature holds to an object that is about to be deleted.
// 0x004274b0
void Creature::ForgetReferences(Object* object)
{
    Skeleton::ForgetReferences(object);
    for (int i = 0; i < 40; i++) {
        if (m_slots[i].m_object == object) {
            m_slots[i].m_object = NULL;
        }
    }
}

// ---- stage A2 ---------------------------------------------------------------------------------------------------

// Drops whatever the creature is carrying: tells each object it carries to drop (message 5); if it carried nothing,
// it stimulates itself with stimulus 0.
// 0x00422290
void Creature::DropCarried()
{
    int count = 0;
    int i = 0;
    if (0 < g_objects.GetSize()) {
        do {
            Object* object = (Object*)g_objects[i];
            if (object->m_carrier == this) {
                count++;
                PostObjectMessage(this, object, 5, 0, 0, 0);
            }
            i++;
        } while (i < g_objects.GetSize());
    }
    if (count == 0) {
        this->Stimulate(this, 0, 0);
    }
}

// The creature's side of the chemistry wiring: maps (tissue, locus) numbers from biochemistry genes to the byte in
// this object that a receptor writes (emitter == 0) or an emitter reads (emitter != 0). Tissues: 0 ageing /
// movement, 1 floating (free) loci, 2 reproduction, 3 death, 4 sensory / involuntary actions / gaits, 5 drives.
// Unknown numbers return a dummy byte, so genes for loci that do not exist are harmless here.
// 0x00422c00
BYTE* Creature::GetLocus(int emitter, BYTE tissue, BYTE locus)
{
    if (emitter == 0) {
        switch (tissue) {
        case 0:
            if (locus < 7) {
                return &m_ageReceptors[locus];
            }
            break;
        case 1:
            if (locus < 8) {
                return &m_floatingLoci[locus];
            }
            break;
        case 2:
            if (locus == 0) {
                return &m_ovulateReceptor;
            }
            if (locus == 1) {
                return &m_receptiveReceptor;
            }
            break;
        case 3:
            if (locus == 0) {
                return &m_dieReceptor;
            }
            break;
        case 4:
            switch (locus) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                return &m_involuntaryLoci[locus].m_level;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                return &m_gaitReceptors[locus - 8];
            }
            break;
        case 5:
            if (locus < 16) {
                return &m_drives[locus];
            }
        }
    } else {
        switch (tissue) {
        case 0:
            if (locus == 0) {
                return &m_poseSteps;
            }
            break;
        case 1:
            if (locus < 8) {
                return &m_floatingLoci[locus];
            }
            break;
        case 2:
            if (locus == 0) {
                return &m_fertileEmitter;
            }
            if (locus == 1) {
                return &m_pregnantEmitter;
            }
            return &s_dummyLocus;
        case 3:
            if (locus == 0) {
                return &m_dead;
            }
            break;
        case 4:
            switch (locus) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                return &m_sensoryEmitters[locus];
            }
            break;
        case 5:
            if (locus < 16) {
                return &m_drives[locus];
            }
        }
    }
    return &s_dummyLocus;
}

// Called every tick: follows the mouse if being held, animates, blinks, moves towards its target and counts its age
// in ticks while alive; once dead it removes the 'zzz' sprite. The 'zzz' follows the head.
// 0x00422e20
void Creature::UpdateSound()
{
    Object::UpdateSound();
    if (m_movementStatus == 1) {
        FollowMouse();
    }
    Animate();
    if (m_dead == 0) {
        Blink();
        UpdateTargetPosition();
        m_ageTicks++;
    } else {
        if (m_sleepZ != NULL) {
            m_sleepZ->FireScript(0, m_sleepZ, FALSE);
            m_sleepZ->Kill();
            m_sleepZ = NULL;
        }
    }
    if (m_sleepZ != NULL) {
        int y = GetY() - 0x14;
        m_sleepZ->MoveToAndRedraw(GetX(), y);
    }
}

// Chemistry-related tick: the disease adds its toxins (even when dead), and a living creature updates its body
// loci and its navigation drives.
// 0x00422ef0
void Creature::BiochemTick()
{
    m_bacterium.Affect(m_biochemistry);
    if (m_dead == 0) {
        UpdateLoci();
        Navigate();
    }
}

// The thinking tick (skipped while dreaming instincts): boosts the current decision, runs the brain, runs the
// chemistry, then decides what to do next.
// 0x00422f20
void Creature::BrainTick()
{
    if (m_instinctsToProcess == 0) {
        if (m_dead == 0) {
            m_brain->AddNeuronState(6, m_action, m_actionBoost * 2);
            m_brain->Update(m_tick);
        }
        m_biochemistry->Update(m_tick);
        if (m_dead == 0) {
            Decide();
        }
        m_tick = m_tick + 1;
    }
}

// Dreaming: while asleep with instincts to process, runs one step of the first instinct; when it is done it is
// deleted and the rest move up. A baby (age 0) dreams all its instincts in one go; older creatures only dream
// m_instinctsToProcess of them per sleep.
// 0x00422fa0
void Creature::InstinctTick()
{
    if (m_instinctsToProcess != 0) {
        if (m_instinctCount == 0) {
            m_instinctsToProcess = 0;
            return;
        }
        // the first instinct finished its dream: delete it and move the others up
        if (m_instincts[0]->Process(m_brain, m_biochemistry, m_tick) == 1) {
            if (m_instincts[0] != NULL) {
                delete m_instincts[0];
            }
            int i = 1;
            CInstinct** p = m_instincts;
            if (1 < m_instinctCount) {
                do {
                    i++;
                    *p = p[1];
                    p++;
                } while (i < m_instinctCount);
            }
            m_instinctCount = m_instinctCount - 1;
            if (m_instinctCount == 0) {
                m_instinctsToProcess = 0;
            } else if (m_age != 0) {
                m_instinctsToProcess = m_instinctsToProcess - 1;
            }
        }
        m_tick = m_tick + 1;
    }
}

// The player picked the creature up with the hand: it follows the mouse in front of everything (plane 9999).
// 0x00423780
void Creature::AttachToMouse()
{
    m_movementStatus = 1;
    m_carrier = NULL;
    m_body->m_plane = 9999;
    RecalcLimits();
    SetLimbPlanes();
    FollowMouse();
}

// While held: moves with the mouse pointer; a click drops it (message 5).
// 0x00423870
void Creature::FollowMouse()
{
    int x;
    int y;

    if (g_view->m_clicks != 0) {
        g_view->m_clicks = 0;
        PostObjectMessage(this, this, 5, 0, 0, 0);
    }
    g_view->GetMouseWorldPos(&x, &y);
    MoveToAndRedraw(x, y + GetHeight());
    g_pointerTool->FollowPointer();
}

// Says one of its words out loud and lets other creatures hear it (message 6 with the word number) once spoken.
// 0x00424c00
void Creature::SayWord(int word)
{
    int time;
    SpeakTimed(m_words[word].m_spoken, &time);
    PostMessageToCreatures(this, 6, word, 0, time);
}

// Speaks a text: plays the voice syllables (if speech sounds are on) and shows a speech bubble for as long as it
// takes. Returns the duration in *time.
// 0x00424c40
void Creature::SpeakTimed(char* text, int* time)
{
    DWORD sound;

    *time = 0;
    if (g_app->m_speechSounds != 0) {
        if (m_voice.SetText(text) != 0) {
            while (m_voice.GetNextSound(&sound, time) != 0) {
                PlaySound(sound, *time);
            }
        }
    }
    *time = m_voice.GetTime();
    ShowBubble(text, *time + 5, 0);
}

// Like SpeakTimed, but the bubble always stays up for 20 ticks.
// 0x00424ce0
void Creature::Speak(char* text)
{
    int time;
    DWORD sound;

    if (g_app->m_speechSounds) {
        if (m_voice.SetText(text)) {
            while (m_voice.GetNextSound(&sound, &time)) {
                PlaySound(sound, time);
            }
        }
    }
    ShowBubble(text, 0x14, 0);
}

// Applies one of the creature's own stimulus genes (0..35), as if 'from' caused it.
// 0x00424e60
void Creature::Stimulate(Object* from, int stimulus, int modifier)
{
    m_stimuli[stimulus].m_from = from;
    m_stimuli[stimulus].m_to = this;
    ApplyStimulus(m_stimuli[stimulus], modifier);
}

// Silences the decision lobe (6), the perception lobe (5) and the attention lobe (2), e.g. when attention moves to a
// new object.
// 0x00425080
void Creature::ClearSensoryLobes()
{
    int i = 0;
    do {
        m_brain->SetNeuronOutput(6, i, 0);
        i++;
    } while (i < 0x10);
    i = 0;
    do {
        m_brain->SetNeuronOutput(5, i, 0);
        i++;
    } while (i < 0x20);
    i = 0;
    do {
        m_brain->SetNeuronOutput(2, i, 0);
        i++;
    } while (i < 0x28);
}

// Forgets attention slots (1..39) whose object is no longer in the same room / reachable area.
// 0x00425270
void Creature::ForgetUnreachable()
{
    if (m_dead == 0) {
        int neuron = 1;
        AttentionSlot* slot = m_slots;
        do {
            slot = slot + 1;
            if (slot->m_object != NULL) {
                int reach = GetReachLevel(slot->m_object);
                if (reach == 0) {
                    slot->m_object = NULL;
                    slot->m_inEarshot = 0;
                    m_brain->SetNeuronOutput(7, neuron, 0);
                }
            }
            neuron = neuron + 1;
        } while (neuron < 0x28);
    }
}

// Forgets an object (e.g. it was eaten or removed): clears its category's slot and picks something else to look at.
// 0x004252d0
void Creature::ForgetObject(Object* object)
{
    int cat = object->GetCategory();
    m_slots[cat].m_x = -1;
    m_slots[cat].m_y = -1;
    if (m_slots[cat].m_object == object) {
        m_slots[cat].m_object = NULL;
        m_brain->SetNeuronOutput(7, cat, 0);
        m_brain->SetNeuronState(2, cat, 0);
    }
    ChooseAttention();
}

// Called by a mating script: if the target is a creature of the same genus with species bit 0x200 set (a female),
// offers it this creature's sperm (m_gamete), which is used up.
// 0x00425b00
void Creature::Mate()
{
    Creature* target = (Creature*)m_target;
    if (target != NULL &&
        target->m_classifier == ((m_classifier & 0xffff0200) | 0x200)) {
        target->Conceive(m_gamete);
        m_gamete = 0;
    }
}

// A female becomes pregnant if she is fertile, has no child yet, and wins a roll against her "receptive" receptor;
// the child's genome is bred and saved immediately.
// 0x00425b40
void Creature::Conceive(DWORD father)
{
    if (m_gamete != 0 && father != 0 && m_child == 0) {
        if (rand() % 256 < m_receptiveReceptor) {
            m_child = CGenome::Crossover(m_gamete, father);
        }
    }
}

// Death: stops everything, runs the death script, marks the creature dead (which also feeds the 'dead' emitter) and
// closes its dialogs if it was the selected creature.
// 0x004264c0
void Creature::Die()
{
    if (m_dead == 0) {
        StopActivities();
        FireScript(0x48, this, FALSE);
        m_dead = 0xff;
        m_eyesOpen = 0;
        g_mainFrame->UpdateCreatureMenu();
        if (this == g_pointer) {
            if (g_creatureDialog != NULL) {
                g_creatureDialog->Close();
                delete g_creatureDialog;
                g_creatureDialog = NULL;
            }
            NotifyApplets(2, 8, 0, 0);
        }
    }
}

// Stops sleeping (removes 'zzz'), drops what it carries, stops dreaming and kills the scripts it is running.
// 0x00426540
void Creature::StopActivities()
{
    if (m_sleepZ != NULL) {
        m_sleepZ->FireScript(0, m_sleepZ, FALSE);
        m_sleepZ->Kill();
        m_sleepZ = NULL;
    }
    DropCarried();
    m_instinctsToProcess = 0;
    Macro::KillOwnedBy(this);
}

// Moves to the next life stage and expresses the genes of that age; reaching stage 7 means dying of old age.
// 0x00426920
void Creature::AgeUp()
{
    if (6 < m_age) {
        return;
    }
    m_age = m_age + 1;
    if (m_age < 7) {
        Express();
        return;
    }
    Die();
    return;
}

// Where a carried object goes: at the end of limb 4 (the hand), just in front of or behind the creature depending on
// which way it faces.
// 0x0042dc60
void Creature::GetCarryPosition(int* x, int* y, int* plane)
{
    *x = m_limbEndX[4];
    *y = m_limbEndY[4];
    *plane = s_carryPlaneOffsets[m_direction] + GetPlane();
}

// ---- stage B1 ---------------------------------------------------------------------------------------------------

// Hearing test: not itself, not silent objects (attribute 0x10), not behind its back, overlapping the same room
// (or the whole world when carried outside a room), within 500 pixels, and not while inside a class 0x0302 carrier.
// 0x00423280
BOOL Creature::CanHear(Object* object)
{
    if (this == (Creature*)object) {
        return FALSE;
    }
    if (object->m_attributes & 0x10) {
        return FALSE;
    }

    RECT rect;
    object->GetRect(&rect);

    if ((m_direction == 3 && m_footX < rect.left) ||
        (m_direction == 2 && rect.right < m_footX)) {
        return FALSE;
    }

    RECT room;
    room.left = m_limits.left;
    room.top = m_limits.top;
    room.right = m_limits.right;
    room.bottom = m_limits.bottom;

    if (m_carrier != NULL) {
        if ((m_carrier->m_classifier & 0xffff0000) == 0x03020000) {
            return FALSE;
        }
        g_mapData->FindRoomUnder(m_footX, m_footY, &room);
        POINT pt;
        pt.x = m_footX;
        pt.y = m_footY;
        if (!PtInRect(&room, pt)) {
            SetRect(&room, 0, 0, 0x20a0, 0x4b0);
        }
    }

    if (!IntersectRect(&room, &room, &rect) ||
        abs(((rect.right - rect.left) / 2 - m_footX) + rect.left) > 499) {
        return FALSE;
    }
    return TRUE;
}

// 0 = the object is outside the creature's area (room, or its carrier's area), 1 = in the area but far, 2 = within
// 54 pixels.
// 0x004233d0
int Creature::GetReachLevel(Object* object)
{
    int x;
    int y;
    object->GetCenter(&x, &y, 0);

    RECT limits = m_limits;
    if (m_carrier != NULL && (m_carrier->m_classifier & 0xffff0000) != 0x03020000) {
        limits = m_carrier->m_limits;
    }

    POINT pt;
    pt.x = x;
    pt.y = y;
    if (!PtInRect(&limits, pt)) {
        return 0;
    }

    return (abs(x - m_footX) < 0x36) + 1;
}

// Is any creature (other than the object) touching the object, or being carried by it? 'this' is not used.
// 0x00423490
BOOL Creature::IsTouchingCreature(Object* object)
{
    RECT rect;
    RECT other;
    RECT overlap;

    object->GetRect(&rect);
    int i = 0;
    if (0 < g_creatures.GetSize()) {
        do {
            Creature* creature = (Creature*)g_creatures[i];
            if (object != (Object*)creature) {
                if ((object->m_attributes & 8) != 0 && creature->m_carrier == object) {
                    return TRUE;
                }
                creature->GetRect(&other);
                if (IntersectRect(&overlap, &rect, &other)) {
                    return TRUE;
                }
            }
            i++;
        } while (i < g_creatures.GetSize());
    }
    return FALSE;
}

// Being picked up: by a vehicle (attribute 8) it climbs aboard and is kept inside the vehicle's area; by the hand
// (only with enough privileges) it gets attached to the mouse.
// 0x004235a0
void Creature::HandlePickup(Message* message)
{
    if (message->m_from->m_attributes & 8) {
        if (m_movementStatus == 1) {
            PostObjectMessage(g_pointerTool, g_pointerTool, 4, 0, 0, 0);
        }
        m_oldRect = m_rect;
        m_body->m_plane = ((Vehicle*)message->m_from)->GetDropPlane();
        m_movementStatus = 3;
        m_carrier = message->m_from;
        RecalcLimits();
        m_footY = m_limits.bottom;
        if (m_footX < m_limits.left) {
            m_footX = m_limits.left;
        }
        if (m_limits.right < m_footX) {
            m_footX = m_limits.right;
        }
        Arrange();
        SetLimbPlanes();
        RedrawChanged();
        m_atLimit = 0;
    }
    if (message->m_from == g_pointerTool && g_app->m_privileges != 0) {
        AttachToMouse();
        PostObjectMessage(this, g_pointerTool, 5, 0, 0, 0);
        FireScript(4, message->m_from, FALSE);
    }
}

// Being dropped: out of a vehicle it goes back to its own plane on the floor; from the hand see DropFromHand.
// 0x004236c0
void Creature::HandleDrop(Message* message)
{
    if (message->m_from->m_attributes & 8) {
        m_oldRect = m_rect;
        m_body->m_plane = m_value7a;
        m_movementStatus = 0;
        m_carrier = NULL;
        RecalcLimits();
        m_footY = m_limits.bottom;
        Arrange();
        SetLimbPlanes();
        RedrawChanged();
        return;
    }
    if (m_movementStatus == 1) {
        DropFromHand(message->m_from);
        PostObjectMessage(g_pointerTool, g_pointerTool, 4, 0, 0, 0);
    }
}

// Released by the hand: lands in a vehicle if there is one under it, otherwise drops to the floor of its room.
// 0x004237b0
void Creature::DropFromHand(Object* from)
{
    GetX();
    m_carrier = NULL;
    Object* vehicle = FindObjectUnder(8, 8);
    if (vehicle == NULL) {
        m_movementStatus = 0;
        m_body->m_plane = m_value7a;
        RecalcLimits();
        m_oldRect = m_rect;
        m_footY = m_limits.bottom;
        Arrange();
        SetLimbPlanes();
        RedrawChanged();
    } else {
        PostObjectMessage(vehicle, this, 4, 0, 0, 0);
    }
    FireScript(5, from, FALSE);
}

// A sentence was spoken: typed by the player (the hand's text) or said by another creature (one of its words).
// 0x004238e0
void Creature::HandleMessage6(Message* message)
{
    if (m_dead == 0) {
        Object* from = message->m_from;
        if (g_pointerTool == from) {
            HearSentence(from, g_pointerTool->m_text);
        } else if ((from->m_classifier & 0xff000000) == 0x04000000) {
            HearSentence(from, ((Creature*)from)->m_words[message->m_param1].m_word);
            return;
        }
    }
}

// A single word was presented: by a learning blackboard (class 0x0303) or by another creature.
// 0x00423940
void Creature::HandleMessage7(Message* message)
{
    if (m_dead == 0) {
        Object* from = message->m_from;
        DWORD classifier = from->m_classifier;
        if ((classifier & 0xffff0000) == 0x03030000) {
            Blackboard* board = (Blackboard*)from;
            int wordId = board->GetWordId();
            HearWord(board->m_words[board->m_objectVars[0]], wordId, from);
        } else if ((classifier & 0xff000000) == 0x04000000) {
            HearWord(((Creature*)from)->m_words[message->m_param1].m_word, message->m_param1, from);
            return;
        }
    }
    return;
}

// Acts on a heard command such as "Alice push ball": the noun draws attention to that kind of object, and the verb
// nudges the matching verb neuron (lobe 3). If the creature is looking at something else, the verb is remembered for
// 5 attention changes until the right kind of object is in view.
// 0x00424400
void Creature::HandleCommand(int noun, int verb, BYTE nounLevel, BYTE verbLevel)
{
    Object* target;
    int category;

    if (m_dead != 0) {
        return;
    }
    if ((noun != -1) && (m_slots[noun].m_object != NULL)) {
        m_brain->AddNeuronState(2, noun, nounLevel);
    }
    if (verb == -1) {
        return;
    }
    if (noun != -1) {
        target = m_target;
        if (target != NULL) {
            category = target->GetCategory();
            if (category == noun) goto fire;
            if (m_target != NULL) goto queue;
        }
        if (noun != 0) {
queue:
            m_cmdNoun = noun;
            m_cmdVerb = verb;
            m_cmdTimer = 5;
            m_cmdVerbLevel = verbLevel;
            return;
        }
    }
fire:
    m_brain->AddNeuronState(3, verb, verbLevel);
    m_cmdNoun = -1;
}

// Carries out a decision by running the script for it: first the target object's script for that action (creature
// targets use the generic classifier 0), else the creature's own. If neither exists it falls back to action 0.
// 0x00424d70
void Creature::StartAction(int action)
{
    for (;;) {
        if (m_carrier != NULL && m_target != m_carrier &&
            ((CompoundObject*)m_carrier)->m_hotspotFunctions[2] != -1 &&
            m_target != NULL && action > 0) {
            PostObjectMessage(this, m_carrier, 2, 0, 0, 0);
        }
        m_action = (char)action;
        m_involuntary = -1;
        action = action + (m_target == NULL ? 0x20 : 0x10);
        if (m_target != NULL) {
            DWORD classifier = m_target->m_classifier;
            if ((classifier & 0xff000000) == 0x04000000) {
                classifier = 0;
            }
            if (Macro::Fire(this, this, classifier + action, FALSE)) {
                return;
            }
        }
        if (Macro::Fire(this, this, m_classifier + action, FALSE)) {
            return;
        }
        // REVIEW-BUG R-GA-19: if there is no script for action 0 either, this loop never ends and the game hangs. The
        // standard scripts always define it, so only broken or replaced script files trigger it.
        action = 0;
        m_brain->SetNeuronOutput(6, m_action, 0);
    }
}

// Feels a stimulus: scales it by the modifier if it is modulated, halves it (or ignores it) while asleep, points the
// attention slot of the source's category at the source, excites the attention and perception neurons, injects the
// chemicals, and remembers how much reward / punishment (chemicals 33..48) that kind of object gave.
// 0x00424ea0
void Creature::ApplyStimulus(Stimulus stimulus, int modifier)
{
    // Stimulus layout inferred from the decompile (0x14 bytes):
    //   +0x00 m_from, +0x04 m_to,
    //   +0x08 m_significance, +0x09 m_input, +0x0a m_intensity, +0x0b m_features,
    //   +0x0c m_chemicals[4], +0x10 m_amounts[4].
    // These member names are not confirmed by the supplied evidence; only the offsets are.
    DWORD features = stimulus.m_features;

    if (m_dead != 0)
    {
        return;
    }

    if (features & 1)
    {
        int scale;
        if (modifier < 0x100)
        {
            scale = modifier;
            if (modifier < 0)
            {
                scale = 0;
            }
        }
        else
        {
            scale = 0xff;
        }
        scale = scale & 0xff;
        stimulus.m_significance = (BYTE)(stimulus.m_significance * scale >> 8);
        stimulus.m_intensity = (BYTE)(stimulus.m_intensity * scale >> 8);
        int i = 0;
        do
        {
            stimulus.m_amounts[i] = (BYTE)(stimulus.m_amounts[i] * scale >> 8);
            i++;
        } while (i < 4);
    }
    else if (features & 2)
    {
        stimulus.m_input = stimulus.m_input + (BYTE)modifier;
    }

    if (m_value115 != 0)
    {
        if (!(features & 4))
        {
            return;
        }
        stimulus.m_intensity = stimulus.m_intensity >> 1;
        stimulus.m_significance = stimulus.m_significance >> 1;
    }

    Object* from = stimulus.m_from;
    int cat = from->GetCategory();
    AttentionSlot* slot = &m_slots[cat];
    if (this == (Creature*)from)
    {
        slot->m_object = NULL;
    }
    else
    {
        slot->m_object = from;
    }
    slot->m_inEarshot = 1;
    slot->m_x = from->GetX();
    slot->m_y = from->GetY();
    slot->m_input = stimulus.m_input;
    slot->m_intensity = stimulus.m_intensity;
    m_brain->AddNeuronState(2, cat, stimulus.m_significance);

    // only if the creature is attending to the source; input 0xff means "no perception neuron"
    // REVIEW-QUIRK R-GA-20: inputs 0..32 are accepted here and in ChooseAttention, but ClearSensoryLobes only clears
    // perception neurons 0..31, so neuron 32 is never reset by it.
    if (m_target == slot->m_object && stimulus.m_input < 0x21)
    {
        m_brain->AddNeuronState(5, stimulus.m_input, stimulus.m_intensity);
    }

    int i = 0;
    do
    {
        if (stimulus.m_chemicals[i] != 0)
        {
            Chemical* chemical = &m_biochemistry->m_chemicals[stimulus.m_chemicals[i]];
            UINT sum = (UINT)stimulus.m_amounts[i] + (UINT)chemical->m_concentration;
            if (0xfe < sum)
            {
                sum = 0xff;
            }
            chemical->m_concentration = (BYTE)sum;
        }
        i++;
    } while (i < 4);

    if (this != (Creature*)from)
    {
        i = 0;
        do
        {
            UINT c = stimulus.m_chemicals[i];
            if ((int)(c - 0x21) >= 0 && (int)(c - 0x21) < 0x10)
            {
                // running average: 4/5 of the old memory + 1/5 of the new amount
                m_chemMemory[cat][c - 0x21] =
                    ((UINT)stimulus.m_amounts[i] + m_chemMemory[cat][c - 0x21] * 4) / 5;
            }
            i++;
        } while (i < 4);
    }
}

// Decides what to look at: the attention slot whose lobe 7 neuron fires most (slot 0 is the fallback). On a change
// of target it clears the senses, replays the stored perception of that object, blocks the decisions that do not fit
// (with / without a target), and carries out a queued spoken command if this is the object it was about.
// 0x004250d0
void Creature::ChooseAttention()
{
    if (m_dead == 0) {
        if (m_cmdTimer != 0) {
            m_cmdTimer = m_cmdTimer - 1;
        }

        int best = 0;
        Neuron* neurons = m_brain->m_lobes[7].m_neurons;
        AttentionSlot* slot = m_slots;
        int i = 1;
        BYTE level = neurons[0].m_output;
        do {
            slot = slot + 1;
            if (slot->m_object != NULL && level < neurons[i].m_output) {
                best = i;
                level = neurons[i].m_output;
            }
            i = i + 1;
        } while (i < 40);

        Object* chosen = m_slots[best].m_object;
        if (m_target != chosen) {
            SetTarget(chosen);
            ClearSensoryLobes();

            BYTE input = m_slots[best].m_input;
            if (input < 0x21) {
                // REVIEW-BUG R-GA-21: the intensity (0..255) is passed through a signed char, so 128..255 become
                // negative and SetNeuronState clamps them to 0. Strong stimuli (most default ones use 0xff) are
                // therefore replayed as no perception at all when attention moves to their source.
                m_brain->SetNeuronState(5, input, (signed char)m_slots[best].m_intensity);
            }
            m_brain->AddNeuronState(2, best, 0x1e);
            StartAction(0);

            // fill the "blocked" flag of each decision neuron from s_actionTargetRule
            int ruleIndex = 0;
            int a = 0;
            do {
                char rule = s_actionTargetRule[ruleIndex];
                BYTE value;
                if (rule == 1) {
                LAB_004251de:
                    value = 0;
                } else {
                    Object* target = m_target;
                    if (target == NULL) {
                    LAB_004251d2:
                        if (rule == 2) goto LAB_004251de;
                    } else {
                        if (rule == 3) goto LAB_004251de;
                        if (target == NULL) goto LAB_004251d2;
                    }
                    value = 1;
                }
                ruleIndex = ruleIndex + 1;
                // Neuron +0xe: Ghidra's m_dendriteCount[idx + 2] is m_unknownE, not m_output (+2)
                m_brain->m_lobes[6].m_neurons[a].m_unknownE = value;
                a = a + 1;
            } while (a < 16);

            int noun = m_cmdNoun;
            if (noun != -1 && m_cmdTimer != 0 && m_target != NULL) {
                if (m_target->GetCategory() == noun) {
                    m_brain->AddNeuronState(3, m_cmdVerb, m_cmdVerbLevel);
                    m_cmdNoun = -1;
                }
            }
        }

        // the stored perceptions are used up: mark every slot as "no input"
        AttentionSlot* clear = m_slots;
        int count = 40;
        do {
            clear->m_input = 0xff;
            clear = clear + 1;
            count = count - 1;
        } while (count != 0);
    }
}

// Feeds the senses into the brain: perception 13 = the target is "on" (m_value22), perception 12 = how close the
// target is, a bump against a wall (stimulus 7), and the 16 drives into the drive lobe (1).
// 0x00425340
void Creature::UpdateSenses()
{
    if (m_dead != 0) {
        return;
    }

    if (m_target != NULL) {
        m_brain->SetNeuronState(5, 13, m_target->m_value22 != 0 ? 0xff : 0);
        int dist = abs(GetX() - m_targetX);
        if (dist < 0x80) {
            m_brain->SetNeuronState(5, 12, 0xff - dist * 2);
        }
    }

    if (m_atLimit != 0) {
        m_atLimit = 0;
        if (m_carrier == NULL) {
            Stimulate(this, 7, 0);
        }
    }

    int i = 0;
    do {
        m_brain->SetNeuronState(1, i, m_drives[i]);
        i++;
    } while (i < 16);
}

// ---- stage B2 ---------------------------------------------------------------------------------------------------

// Light level per season / climate, fed to the light emitter.
static int s_climateLight[4] = {150, 200, 255, 64};  // 0x00439f78 the light emitter by MapData::m_climate

// Updates the body bytes the chemistry reads: hot / cold from the air at its position, light from the climate,
// crowding from the nearest creature of its own kind (250 - distance, at least 50), fertility (with hysteresis:
// fertile above 0xa0, not below 0x50), pregnancy; then acts on the age receptors (grow up) and the death receptor.
// 0x00425990
void Creature::UpdateLoci()
{
    if (m_dead != 0) {
        return;
    }

    int y = GetY();
    int x = GetX();
    int air = g_mapData->GetAirValue(x, y);

    m_sensoryEmitters[3] = 0;
    m_sensoryEmitters[2] = 0;
    air = (air * 0xff) / 3;  // the air value is -3 (cold) .. +3 (hot); scale to -255 .. +255
    if (air < 1) {
        if (air < 0) {
            m_sensoryEmitters[2] = (BYTE)-air;
        }
    } else {
        m_sensoryEmitters[3] = (BYTE)air;
    }

    m_sensoryEmitters[4] = (BYTE)s_climateLight[g_mapData->m_climate];

    Object* object = m_slots[GetCategory()].m_object;
    if (object == NULL) {
        m_sensoryEmitters[5] = 0;
    } else {
        int objectX = object->GetX();
        int selfX = GetX();
        int diff = objectX - selfX;
        int sign = diff >> 31;
        int distance = (diff ^ sign) - sign;
        if (distance < 0xc9) {
            m_sensoryEmitters[5] = (BYTE)(-(char)distance - 6);
        } else {
            m_sensoryEmitters[5] = 0x32;
        }
    }

    // fertility: the ovulation receptor switches it on above 0xa0 and off again below 0x50
    if (m_gamete != 0) {
        if (m_ovulateReceptor < 0x50) {
            m_gamete = 0;
            goto LAB_00425a8d;
        }
        if (m_gamete != 0) goto LAB_00425a8d;
    }
    if (0xa0 < m_ovulateReceptor) {
        m_gamete = m_moniker;
    }
LAB_00425a8d:
    m_fertileEmitter = (BYTE)((m_gamete == 0) - 1);
    m_pregnantEmitter = (BYTE)((m_child == 0) - 1);

    // growing up: the age receptor of the current stage being set by the chemistry moves it to the next stage
    BYTE age = m_age;
    if (age < 7 && m_ageReceptors[age] != 0) {
        m_age = age + 1;
        if ((BYTE)(age + 1) < 7) {
            Express();
        } else {
            Die();
        }
    }

    if (m_dieReceptor != 0) {
        Die();
    }
}

// Falls asleep or wakes up. Asleep, a 'zzzz' sprite (sprite name 0x7a7a7a7a = "zzzz") floats above the head, with a
// norn or grendel script.
// 0x004263a0
void Creature::SetAsleep(BOOL asleep)
{
    if (m_value115 != asleep) {
        m_value115 = (BYTE)asleep;
        if (asleep == 0) {
            if (m_sleepZ != NULL) {
                m_sleepZ->FireScript(0, m_sleepZ, FALSE);
                m_sleepZ->Kill();
                m_sleepZ = NULL;
            }
        } else {
            m_sleepZ = new SimpleObject(0x7a7a7a7a, 0, 10, FALSE, GetX(), GetY() - 20, m_value7a + 10, 0x10, 0x02030d00, 0xff, 0xff, 0xff, 0);
            if ((m_classifier & 0xffff0000) == 0x04010000) {
                m_sleepZ->FireScript(1, m_sleepZ, FALSE);
            } else {
                m_sleepZ->FireScript(2, m_sleepZ, FALSE);
            }
        }
    }
}

// Sets the creature's register strings from "a|b|c|..." (up to 10; text after the last '|' is ignored), then
// renames it: string 1 is its name, which also becomes word 16 (its own name) with full strength.
// 0x00422110
void Creature::SetRegisterText(char* text)
{
    int i = 0;
    do {
        char* bar = strchr(text, '|');
        if (bar == NULL) {
            break;
        }
        i++;
        *bar = '\0';
        m_register.m_strings[i - 1] = text;  // CString::operator=(LPCSTR), ordinal 762
        text = bar + 1;
    } while (i < 10);

    CString name((LPCSTR)m_register.m_strings[1]);  // CString(LPCSTR), ordinal 483
    g_mainFrame->UpdateCreatureMenu();
    // GetBuffer(25) only guarantees room for 25 characters, it does not cut a longer name; see R-GA-15 in Set
    m_words[16].Set(name.GetBuffer(25));  // GetBuffer, ordinal 2557
    m_words[16].m_strength = 0xff;
    if (g_pointer == this) {
        NotifyApplets(2, 7, 0, 0);
        if (g_creatureDialog != NULL) {
            g_creatureDialog->Refresh();
        }
        g_mainFrame->UpdateTitle();
    }
}

// Tells the applet in slot 9 (connecting it first if needed) about an event concerning this creature (by moniker).
// 0x00426950
void Creature::NotifyApplet()
{
    if (g_mainFrame->m_applets[9].m_dispatch.m_lpDispatch == 0) {
        ConnectApplet(0, 0, 9);
    }
    if (g_mainFrame->m_applets[9].m_dispatch.m_lpDispatch != 0) {
        AppletArg event;
        AppletArg creature;
        event.m_value = GetAppletEvent(1, 4, 0, 0);
        creature.m_value = m_moniker;
        event.m_type = 3;
        creature.m_type = 3;
        g_mainFrame->m_applets[9].m_dispatch.Notify(&event, &creature);
    }
}

// Counts the creature's genes of each kind, for the Science Kit style reports: brain lobes, the five biochemistry
// kinds, the seven creature kinds, plus in counts[13] a sum read from the subtype-6 creature genes.
// 0x004269d0
void Creature::GetGeneCounts(int* counts)
{
    int total = 0;
    CGenome genome(m_moniker, m_sex, m_age);

    counts[0] = genome.CountGenes(0, 0, 1);
    counts[1] = genome.CountGenes(1, 0, 5);
    counts[2] = genome.CountGenes(1, 1, 5);
    counts[3] = genome.CountGenes(1, 2, 5);
    counts[4] = genome.CountGenes(1, 3, 5);
    counts[5] = genome.CountGenes(1, 4, 5);
    counts[6] = genome.CountGenes(2, 0, 7);
    counts[7] = genome.CountGenes(2, 1, 7);
    counts[8] = genome.CountGenes(2, 2, 7);
    counts[9] = genome.CountGenes(2, 3, 7);
    counts[10] = genome.CountGenes(2, 4, 7);
    counts[11] = genome.CountGenes(2, 5, 7);
    counts[12] = genome.CountGenes(2, 6, 7);

    genome.Rewind();
    while (genome.FindNextGene(2, 6, 7, 1)) {
        genome.ReadClamped(0, 2);
        total += genome.ReadClamped(0, 255);
    }
    counts[13] = total;
}

// Reads the creature-level genes (type 2) that switch on at the current life stage: stimulus genes (subtype 0,
// which stimulus and what it does), pose genes (3: a 15-character pose string), gait genes (4: a walking animation
// made of up to 8 pose numbers) and instinct genes (5: queued for dreaming, at most 20).
// 0x004228e0
void Creature::ReadGenes(CGenome* genome)
{
    genome->Rewind();
    int found = genome->FindNextGene(2, 0, 7, 0);
    while (found != 0) {
        int s = genome->ReadClamped(0, 0x23);
        m_stimuli[s].m_significance = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_input = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_intensity = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_features = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_chemicals[0] = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_amounts[0] = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_chemicals[1] = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_amounts[1] = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_chemicals[2] = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_amounts[2] = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_chemicals[3] = (BYTE)genome->ReadClamped(0, 0xff);
        m_stimuli[s].m_amounts[3] = (BYTE)genome->ReadClamped(0, 0xff);
        found = genome->FindNextGene(2, 0, 7, 0);
    }

    genome->Rewind();
    found = genome->FindNextGene(2, 3, 7, 0);
    while (found != 0) {
        // pose strings may only contain '?', '!', 'X' and digits (one character per body part); anything else
        // becomes 'X' (= leave that part as it is)
        int pose = genome->ReadClamped(0, 99);
        int i = 0;
        int next;
        do {
            int v = genome->ReadClamped(0x20, 0x5a);
            char c = (char)v;
            if (strchr("?!X0123456789", (int)c) == NULL) {
                c = 'X';
            }
            next = i + 1;
            m_poses[pose][i] = c;
            i = next;
        } while (next < 0xf);
        m_poses[pose][0xf] = '\0';
        found = genome->FindNextGene(2, 3, 7, 0);
    }

    // gait genes; when they run out, the loop reads the instinct genes and returns
    genome->Rewind();
    found = genome->FindNextGene(2, 4, 7, 0);
    do {
        if (found == 0) {
            genome->Rewind();
            found = genome->FindNextGene(2, 5, 7, 0);
            while (found != 0) {
                if (m_instinctCount < 0x14) {
                    CInstinct* mem = (CInstinct*)::operator new(0x2c);
                    CInstinct* instinct = NULL;
                    if (mem != NULL) {
                        instinct = new (mem) CInstinct(genome, m_brain);
                    }
                    m_instincts[m_instinctCount] = instinct;
                    m_instinctCount = m_instinctCount + 1;
                }
                found = genome->FindNextGene(2, 5, 7, 0);
            }
            return;
        }
        int n = 0;
        int gait = genome->ReadClamped(0, 7);
        char* p = m_gaits[gait];
        do {
            int v = genome->ReadClamped(0, 99);
            char c = (char)v;
            if (c == '\0') {
                break;
            }
            n++;
            // the pose number 1..99 as two decimal digits
            p[0] = c / '\n' + '0';
            p[1] = c % '\n' + '0';
            p += 2;
        } while (n < 8);
        m_gaits[gait][n * 2] = 'R';  // 'R' = repeat the animation from the start
        m_gaits[gait][n * 2 + 1] = '\0';
        found = genome->FindNextGene(2, 4, 7, 0);
    } while (true);
}

// Turns on the genes for the current life stage: at birth the brain is built; every stage adds body parts
// (BuildFromGenome), chemistry (CBiochemistry::ReadGenes) and creature genes (ReadGenes), and reloads the voice.
// 0x00426280
void Creature::Express()
{
    CGenome genome(m_moniker, m_sex, m_age);

    if (m_age == 0) {
        m_brain->Build(&genome);
    }
    BuildFromGenome(&genome, m_age);
    m_biochemistry->ReadGenes(&genome);
    ReadGenes(&genome);

    const char* fileName;
    if ((m_classifier & 0xffff0000) == 0x04010000) {
        if (m_sex == 1) {
            fileName = "male.vce";
        } else {
            fileName = "female.vce";
        }
    } else {
        fileName = "grendel.vce";
    }
    m_voice.Load(fileName);
}

// Hatches a new creature from a genome file. With sex 0 the sex is picked to balance the living population: the
// more males there are, the more likely a female. Then everything is built from the genes, the creature is placed
// off-screen, given its baby vocabulary, and set to dream its instincts once.
// 0x00425f70
Creature::Creature(DWORD moniker, int sex) : Skeleton(moniker)
{
    if (sex == 0) {
        // counts[0] is intentionally left untouched, as in the binary (m_sex is 1 or 2)
        int counts[3];
        counts[1] = 0;
        counts[2] = 0;
        for (int i = 0; i < g_population.GetSize(); i++) {
            Creature* creature = (Creature*)g_population[i];
            if (creature->m_dead == 0) {
                counts[creature->m_sex]++;
            }
        }
        int total = counts[2] + counts[1];
        if (total == 0) {
            sex = rand() % 2 + 1;
        } else {
            sex = (rand() % total + 1 <= counts[1]) + 1;  // chance of female = share of males
        }
    }
    m_sex = (BYTE)sex;
    Init(TRUE);
    m_brain = new CBrain;
    m_biochemistry = new CBiochemistry;
    m_biochemistry->m_owner = this;
    Express();

    char text[256] = {0};
    wsprintf(text, "%lx", m_moniker);
    m_register.m_strings[0] = text;
    wsprintf(text, "%lx", m_value50);
    m_register.m_strings[2] = text;
    wsprintf(text, "%lx", m_value4c);
    m_register.m_strings[3] = text;

    m_movementStatus = 2;
    RecalcLimits();
    MoveTo(1000, 2000);
    ApplyPose("211111111111111");
    InitVocabulary();
    m_biochemistry->Update(m_tick);
    UpdateLoci();
    m_instinctsToProcess = 1;
    g_mainFrame->UpdateCreatureMenu();
}

// Removed from the world (e.g. exported or picked into an egg): drops everything it carries, leaves the population
// list, is deselected and stops all activity; the score is updated.
// 0x00426760
void Creature::Dropped()
{
    int i = 0;
    if (0 < g_objects.GetSize()) {
        do {
            SimpleObject* object = (SimpleObject*)g_objects[i];
            if (object->m_carrier == this) {
                object->Drop(this);
            }
            i++;
        } while (i < g_objects.GetSize());
    }
    int j = 0;
    if (0 < g_population.GetSize()) {
        do {
            if (g_population[j] == this) {
                g_population.RemoveAt(j, 1);
            }
            j++;
        } while (j < g_population.GetSize());
    }
    if (this == g_pointer) {
        g_doc->SelectCreature(NULL, TRUE);
    }
    m_carrier = NULL;
    m_movementStatus = 0;
    StopActivities();
    theScore->Add(3, -1);
    theScore->Notify();
}

// Deletes the creature for good: removes it from the event bar, scripts, message and stimulus queues and every
// object's references, takes it out of all lists, then deletes the object itself (delete this).
// 0x00427360
void Creature::Kill()
{
    int i;

    if (g_freeObject == this) {
        g_freeObject = NULL;
    }
    i = 0;
    g_eventBar->RemoveObject(this, TRUE);
    Macro::KillOwnedBy(this);
    RECT limits = { 0, 0, 0x4140, 0x960 };
    m_limits = limits;
    MoveToAndRedraw(1000, 4000);
    m_alive = 0;
    g_doc->SelectCreature(NULL, TRUE);
    PurgeMessages(this);
    PurgeStimuli(this);
    PurgeMacros(this);

    if (0 < g_objects.GetSize()) {
        do {
            Object* object = (Object*)g_objects[i];
            if (this != object) {
                object->ForgetReferences(this);
            }
            i++;
        } while (i < g_objects.GetSize());
    }

    i = 0;
    if (0 < g_population.GetSize()) {
        do {
            if (g_population[i] == this) {
                g_population.RemoveAt(i, 1);
                break;
            }
            i++;
        } while (i < g_population.GetSize());
    }

    RemoveFromCreatureList();

    i = 0;
    if (0 < g_objects.GetSize()) {
        do {
            if (g_objects[i] == this) {
                g_objects.RemoveAt(i, 1);
                break;
            }
            i++;
        } while (i < g_objects.GetSize());
    }

    if (this != NULL) {
        delete this;
    }
}

// ---- stage C: language ------------------------------------------------------------------------------------------

// Baby-talk words a newborn starts with, for every vocabulary slot. Norns use rows 0..3, grendels rows 4..7.
// 0x00439da8 the starting baby words: [variant (rand() % 4, + 4 for a grendel)][verb, noun, drive, word 72..79, name]
static const char* s_babyWords[8][5] = {{"goo", "dis", "gaa", "ba", "em"},         {"foo", "dat", "oogh", "coo", "me"},
                                        {"flib", "bab", "bibble", "flub", "eem"}, {"doo", "daa", "boop", "na", "bub"},
                                        {"grah", "narg", "graaaah", "grish", "grndl"}, {"beh", "buh", "bleh", "bih", "beh"},
                                        {"urg", "arg", "oogle", "nug", "ung"},    {"urrh", "bilp", "narg", "flabber", "fig"}};
// Pronunciation shortcuts for a word the creature knows fairly well (see Simplify): e.g. "ph" -> "f", "r" -> "w".
struct SimplifyRule {  // 0x00439e88 [18]: the first sound pattern found in a word is replaced
    char m_from[4];
    char m_to[4];
};
static const SimplifyRule s_simplifications[18] = {{"ph", "f"},  {"ss", "s"},  {"sh", "th"}, {"s", "th"},  {"th", "d"},  {"j", "d"},
                                                   {"r", "w"},   {"ion", "un"}, {"in", "im"}, {"nn", "n"},  {"rr", "r"},  {"ea", "ee"},
                                                   {"ai", "ay"}, {"v", "w"},   {"ck", "k"},  {"ng", "nk"}, {"oa", "ow"}, {"or", "aw"}};
// 0x00439f18 the verbs LearnAllWords teaches
static const char* s_verbs[16] = {"stay", "push", "pull", "stop", "come", "run", "get", "drop",
                                  "why", "rest", "west", "east", "aaa", "bbb", "ccc", "ddd"};
// Which vocabulary word names each action (SpeakAction); -1 = none.
static const signed char s_actionWords[16] = {74, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, -1, -1, -1, -1};  // 0x00439f58 by m_action
// Whether the action is done to an object, so the object's name may be added ("push ball").
static const BYTE s_actionTakesObject[16] = {1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0};          // 0x00439f68


// Fills the vocabulary with random baby words: one kind of word for verbs (0..15), nouns (16..55), drives (56..71)
// and the extra words (72..79), plus a baby word for its own name (16).
// 0x004239c0
void Creature::InitVocabulary()
{
    int grendel = 0;
    if ((m_classifier & 0xffff0000) != 0x04010000) {
        grendel = 4;
    }
    for (int i = 0; i < 16; i++) {
        m_words[i].Set(s_babyWords[rand() % 4 + grendel][0]);
    }
    for (int i = 16; i < 56; i++) {
        m_words[i].Set(s_babyWords[rand() % 4 + grendel][1]);
    }
    for (int i = 56; i < 72; i++) {
        m_words[i].Set(s_babyWords[rand() % 4 + grendel][2]);
    }
    for (int i = 72; i < 80; i++) {
        m_words[i].Set(s_babyWords[rand() % 4 + grendel][3]);
    }
    m_words[16].Set(s_babyWords[rand() % 4 + grendel][4]);
}

// Learning a word. If what it hears matches what it thinks word number 'word' is, the word gets stronger: above 79
// it says a simplified version, above 159 it pronounces it properly. A mismatch weakens it; at 0 the creature
// replaces the word with the new text and starts again with baby talk. Then it repeats the word (only 1 time in 4
// when another creature said it). Ignored while asleep.
// 0x00423b00
void Creature::HearWord(char* text, int word, Object* from)
{
    UINT len;
    UINT count;
    char* src;
    char* dst;
    char* cur;
    char* next;
    char ch;
    UINT strength;

    if (m_value115 == 0) {
        if (_mbsicmp((const unsigned char*)text, (const unsigned char*)m_words[word].m_word) == 0) {
            strength = (BYTE)m_words[word].m_strength + 0x3c;
            if (strength > 0xfe) {
                strength = 0xff;
            }
            m_words[word].m_strength = strength & 0xff;
            if ((strength & 0xff) > 0x4f) {
                Simplify(word);
            }
            if (m_words[word].m_strength > 0x9f) {
                // inline strlen(m_word) + 1, then inline strcpy into m_spoken
                len = 0xffffffff;
                cur = m_words[word].m_word;
                do {
                    next = cur;
                    if (len == 0) {
                        break;
                    }
                    len = len - 1;
                    next = cur + 1;
                    ch = *cur;
                    cur = next;
                } while (ch != '\0');
                len = ~len;
                src = next - len;
                dst = m_words[word].m_spoken;
                for (count = len >> 2; count != 0; count = count - 1) {
                    *(DWORD*)dst = *(DWORD*)src;
                    src = src + 4;
                    dst = dst + 4;
                }
                for (len = len & 3; len != 0; len = len - 1) {
                    *dst = *src;
                    src = src + 1;
                    dst = dst + 1;
                }
            }
        } else {
            strength = (BYTE)m_words[word].m_strength - 0x2d;
            if ((int)strength < 1) {
                strength = 0;
            }
            m_words[word].m_strength = strength & 0xff;
        }
        if (m_words[word].m_strength < 1) {
            // REVIEW-BUG R-GA-22: unbounded copy into the 25-byte m_word (same problem as VocabWord::Set). The text
            // can be any word the player typed, so a word of 25+ characters overruns into m_spoken and beyond.
            // inline strlen(text) + 1, then inline strcpy into m_word
            len = 0xffffffff;
            cur = text;
            do {
                next = cur;
                if (len == 0) {
                    break;
                }
                len = len - 1;
                next = cur + 1;
                ch = *cur;
                cur = next;
            } while (ch != '\0');
            len = ~len;
            src = next - len;
            dst = m_words[word].m_word;
            for (count = len >> 2; count != 0; count = count - 1) {
                *(DWORD*)dst = *(DWORD*)src;
                src = src + 4;
                dst = dst + 4;
            }
            for (len = len & 3; len != 0; len = len - 1) {
                *dst = *src;
                src = src + 1;
                dst = dst + 1;
            }
            Babyfy(word);
            m_words[word].m_strength = 0x3c;
        }
        if ((from->m_classifier & 0xff000000) == 0x04000000) {
            if (rand() % 4 != 0) {
                return;
            }
        }
        Speak(m_words[word].m_spoken);
    }
}

// Makes a baby pronunciation of a new word: keeps the start of the word up to just past its first vowel group (e.g.
// "ball" -> "ba"), and if that is very short says it twice ("baba"). If nothing is left it uses Simplify.
// 0x00423c50
void Creature::Babyfy(int word)
{
    char* wordText = m_words[word].m_word;
    char* spoken = m_words[word].m_spoken;
    char* p = wordText;
    unsigned char* found;
    unsigned char twice[12];
    unsigned int n;
    unsigned int k;
    int i;
    char c;
    unsigned char uc;
    char* q;
    char* q2;
    char* src;
    char* out;
    unsigned char* dst;
    unsigned char* e;
    unsigned char* src2;

    found = _mbschr((const unsigned char*)"aeiouAEIOU", (int)wordText[0]);
    if (found == NULL) {
        // starts with a consonant: skip to the first vowel
        found = _mbschr((const unsigned char*)"aeiouAEIOU", (int)*p);
        while (found == NULL) {
            p = (char*)_mbsinc((const unsigned char*)p);
            found = _mbschr((const unsigned char*)"aeiouAEIOU", (int)*p);
        }
        found = _mbschr((const unsigned char*)"aeiouAEIOU", (int)*p);
    } else {
        // REVIEW-BUG R-GA-23: _mbschr also "finds" the terminating zero of the word (like strchr), so for a word made
        // only of vowels ("a", "oui") the loop below does not stop at the end of the word and walks on through
        // m_spoken and the following memory until it meets a byte that is not a vowel.
        // starts with a vowel: skip the vowels, then check for a consonant
        found = _mbschr((const unsigned char*)"aeiouAEIOU", (int)*p);
        while (found != NULL) {
            p = (char*)_mbsinc((const unsigned char*)p);
            found = _mbschr((const unsigned char*)"aeiouAEIOU", (int)*p);
        }
        found = _mbschr((const unsigned char*)"bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ", (int)*p);
    }
    if (found != NULL) {
        p = (char*)_mbsinc((const unsigned char*)p);
    }

    // copy the kept start of the word into m_spoken
    // REVIEW-BUG R-GA-24: both pointers are advanced BEFORE each byte is copied, so m_spoken[0] is never written: the
    // baby word keeps the first letter of the OLD pronunciation, followed by letters 2..n of the new word (e.g. old
    // "goo", new "ball" -> "ga", doubled to "gaga"). If this matches the binary it is original behaviour.
    char* d = spoken;
    char* s = wordText;
    while (s < p) {
        d = (char*)_mbsinc((const unsigned char*)d);
        s = (char*)_mbsinc((const unsigned char*)s);
        *d = *s;
    }
    *d = '\0';

    // inline strlen(m_word)
    n = 0xffffffff;
    q = wordText;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *q;
        q = q + 1;
    } while (c != '\0');

    // Doubling rule: for a word under 6 letters double the baby form if it is at most 2 letters long, for a longer word
    // if it is at most 4 letters long (the 12-byte 'twice' buffer is enough for that).
    if (~n - 1 < 6) {
LAB_spokenLen:
        n = 0xffffffff;
        q = spoken;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *q;
            q = q + 1;
        } while (c != '\0');
        if (2 < ~n - 1) goto LAB_done;
    } else {
        n = 0xffffffff;
        q = spoken;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *q;
            q = q + 1;
        } while (c != '\0');
        if (4 < ~n - 1) goto LAB_spokenLen;
    }

    // inline strcpy(twice, m_spoken)
    n = 0xffffffff;
    q = spoken;
    do {
        q2 = q;
        if (n == 0) break;
        n = n - 1;
        q2 = q + 1;
        c = *q;
        q = q2;
    } while (c != '\0');
    n = ~n;
    src = q2 - n;
    dst = twice;
    for (k = n >> 2; k != 0; k = k - 1) {
        *(unsigned int*)dst = *(unsigned int*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (k = n & 3; k != 0; k = k - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    // inline strcat(m_spoken, twice)
    n = 0xffffffff;
    dst = twice;
    do {
        e = dst;
        if (n == 0) break;
        n = n - 1;
        e = dst + 1;
        uc = *dst;
        dst = e;
    } while (uc != '\0');
    n = ~n;
    i = -1;
    q = spoken;
    do {
        q2 = q;
        if (i == 0) break;
        i = i - 1;
        q2 = q + 1;
        c = *q;
        q = q2;
    } while (c != '\0');
    src2 = e - n;
    out = q2 - 1;
    for (k = n >> 2; k != 0; k = k - 1) {
        *(unsigned int*)out = *(unsigned int*)src2;
        src2 = src2 + 4;
        out = out + 4;
    }
    for (k = n & 3; k != 0; k = k - 1) {
        *out = *src2;
        src2 = src2 + 1;
        out = out + 1;
    }

LAB_done:
    if (*spoken == '\0') {
        Simplify(word);
    }
}

// Medium-strength pronunciation: the real word with the first matching shortcut from s_simplifications applied
// (only one), e.g. "phone" -> "fone".
// 0x00423e10
void Creature::Simplify(int word)
{
    char* spoken = m_words[word].m_spoken;
    BOOL found = FALSE;
    unsigned char text[32];
    unsigned int count;
    unsigned int length;
    unsigned int n;
    unsigned char c;
    const unsigned char* s;
    unsigned char* d;

    // inline strcpy(spoken, m_word)
    s = (const unsigned char*)m_words[word].m_word;
    count = 0xffffffff;
    do {
        if (count == 0) {
            break;
        }
        count--;
        c = *s++;
    } while (c != '\0');
    length = ~count;
    s = s - length;
    d = (unsigned char*)spoken;
    for (n = length >> 2; n != 0; n--) {
        *(unsigned int*)d = *(const unsigned int*)s;
        s += 4;
        d += 4;
    }
    for (n = length & 3; n != 0; n--) {
        *d++ = *s++;
    }

    const SimplifyRule* rule = s_simplifications;
    do {
        if (found) {
            return;
        }

        unsigned char* match = _mbsstr((unsigned char*)spoken, (const unsigned char*)rule->m_from);
        if (match != NULL) {
            // copy the part before the match
            unsigned char* dst = text;
            for (char* src = spoken; src < (char*)match; src = (char*)_mbsinc((unsigned char*)src)) {
                *dst = (unsigned char)*src;
                dst = _mbsinc(dst);
            }
            *dst = '\0';

            // inline strcat(text, rule->m_to)
            s = (const unsigned char*)rule->m_to;
            count = 0xffffffff;
            do {
                if (count == 0) {
                    break;
                }
                count--;
                c = *s++;
            } while (c != '\0');
            length = ~count;
            s = s - length;
            count = 0xffffffff;
            d = text;
            do {
                if (count == 0) {
                    break;
                }
                count--;
                c = *d++;
            } while (c != '\0');
            d = d - 1;
            for (n = length >> 2; n != 0; n--) {
                *(unsigned int*)d = *(const unsigned int*)s;
                s += 4;
                d += 4;
            }
            for (n = length & 3; n != 0; n--) {
                *d++ = *s++;
            }

            // inline strlen(rule->m_from)
            count = 0xffffffff;
            s = (const unsigned char*)rule->m_from;
            do {
                if (count == 0) {
                    break;
                }
                count--;
                c = *s++;
            } while (c != '\0');
            const unsigned char* rest = match + (~count - 1);

            // inline strcat(text, rest)
            s = rest;
            count = 0xffffffff;
            do {
                if (count == 0) {
                    break;
                }
                count--;
                c = *s++;
            } while (c != '\0');
            length = ~count;
            s = s - length;
            count = 0xffffffff;
            d = text;
            do {
                if (count == 0) {
                    break;
                }
                count--;
                c = *d++;
            } while (c != '\0');
            d = d - 1;
            for (n = length >> 2; n != 0; n--) {
                *(unsigned int*)d = *(const unsigned int*)s;
                s += 4;
                d += 4;
            }
            for (n = length & 3; n != 0; n--) {
                *d++ = *s++;
            }

            // inline strcpy(spoken, text)
            s = text;
            count = 0xffffffff;
            do {
                if (count == 0) {
                    break;
                }
                count--;
                c = *s++;
            } while (c != '\0');
            length = ~count;
            s = s - length;
            d = (unsigned char*)spoken;
            for (n = length >> 2; n != 0; n--) {
                *(unsigned int*)d = *(const unsigned int*)s;
                s += 4;
                d += 4;
            }
            for (n = length & 3; n != 0; n--) {
                *d++ = *s++;
            }

            found = TRUE;
        }

        rule++;
        if (s_simplifications + 18 <= rule) {
            return;
        }
    } while (true);
}

// Cheat / debug command: teaches all verbs at full strength, makes a newborn grow to stage 1, and queues 8 instincts
// to dream.
// 0x00423f80
void Creature::LearnAllWords()
{
    for (int i = 0; i < 16; i++) {
        m_words[i].Set(s_verbs[i]);
        m_words[i].m_strength = 0xff;
    }
    // REVIEW-QUIRK R-GA-25: a developer leftover: the creature's own name word is overwritten with "Ron", whatever it
    // is really called; the speech bubble "WAIT FOR 40 SECS!" below is another debug message.
    m_words[16].Set("Ron");
    m_words[16].m_strength = 0xff;
    m_words[74].Set("look");
    m_words[74].m_strength = 0xff;
    m_words[75].Set("what");
    BYTE age = m_age;
    m_words[75].m_strength = 0xff;
    if (age == 0) {
        m_age = 1;
        Express();
    }
    m_instinctsToProcess = 8;
    Speak("WAIT FOR 40 SECS!");
}

// Understanding a sentence: splits it into words and looks each up in the vocabulary (real or own pronunciation).
// Unknown words are learnt as the name of what it is looking at (or as its own name if it looks at nothing). Its
// name, a noun and a verb are picked out, the speaker gets a stimulus (9 not understood, 10 player, 11 creature),
// some special words act at once (72 / 73 praise / scold, 74 "look", 75 "what"), and the rest becomes a command
// whose strength depends on how well it knows the words.
// 0x00424030
void Creature::HearSentence(Object* from, char* text)
{
    int name = -1;
    int noun = -1;
    int verb = -1;
    UINT nounLevel = 180;
    UINT verbLevel = 180;
    int category = -1;
    int command = -1;
    int w;
    unsigned char* space;
    VocabWord* word;
    UINT r;
    UINT sign;
    int stimulus;

    if (*text == '\0') {
        return;
    }
    do {
        space = (unsigned char*)text;
        if (*text == '\0') {
LAB_nospace:
            space = NULL;
        } else {
            // REVIEW-BUG R-GA-26: the sentence is cut into words in place (each space becomes a zero), so the caller's
            // text is changed. The player's sentence is the hand's single m_text buffer, sent to every creature
            // (message 6): the first creature to handle it hears the whole sentence, all others only its first word.
            do {
                if (*space == ' ') {
                    break;
                }
                space = _mbsinc(space);
            } while (*space != '\0');
            if (*space == '\0') {
                goto LAB_nospace;
            }
            *space = '\0';
        }

        w = 0;
        word = m_words;
        do {
            if ((_mbsicmp((unsigned char*)text, (unsigned char*)word) == 0) ||
                (_mbsicmp((unsigned char*)text, (unsigned char*)word->m_spoken) == 0)) {
                break;
            }
            word = word + 1;
            w = w + 1;
        } while (w < 0x50);

        if (w == 0x50) {
            if (m_target == NULL) {
                HearWord(text, 0x10, from);
            } else {
                HearWord(text, m_target->GetCategory() + 0x10, from);
            }
        // word 16 is its name; 0..15 and 56..79 count as verbs / special words, 17..55 as nouns (16 + category)
        } else if (w == 0x10) {
            name = 0x10;
        } else if ((w < 0x11) || (0x37 < w)) {
            verb = w;
        } else {
            noun = w;
        }

        if (space == NULL) {
            break;
        }
        text = (char*)_mbsinc(space);
    } while (true);

    if ((name == -1) && (noun == -1) && (verb == -1)) {
        stimulus = 9;
LAB_00424196:
        Stimulate(from, stimulus, 0);
    } else {
        if (from == g_pointerTool) {
            stimulus = 10;
            goto LAB_00424196;
        }
        if ((from->m_classifier & 0xff000000) == 0x4000000) {
            stimulus = 0xb;
            goto LAB_00424196;
        }
    }

    if ((m_target != NULL) && (m_target->GetCategory() - noun == -0x10)) {
        HearWord(m_words[noun].m_word, noun, from);
    }

    if (name == -1) {
LAB_00424209:
        if (noun == -1) goto LAB_00424219;
    } else if (noun == -1) {
        if (verb == -1) {
            category = from->GetCategory();
        }
        goto LAB_00424209;
    }
    category = noun - 0x10;
LAB_00424219:

    switch (verb) {
    case 8:
        // "why" (express need): half the time look at the speaker (the sign juggling is just rand() % 2 == 0)
        r = rand();
        sign = (int)r >> 0x1f;
        if ((((r ^ sign) - sign) & 1 ^ sign) == sign) {
            category = from->GetCategory();
        }
        break;
    case 9:
        category = 0;
        break;
    case 0x48:
        if (from == g_pointerTool) {
            Stimulate(from, 1, 0);
        } else {
            Stimulate(from, 2, 0);
        }
        break;
    case 0x49:
        if (from == g_pointerTool) {
            Stimulate(from, 3, 0);
        } else {
            Stimulate(from, 4, 0);
        }
        break;
    case 0x4a:
        category = FindCreatureNearHand();
        verbLevel = 0xff;
        break;
    case 0x4b:
        SpeakAction();
    }

    if ((-1 < verb) && (verb < 0x10)) {
        command = verb;
    }
    if ((m_target == from) || (name != -1)) {
        nounLevel = 0xff;
        verbLevel = 0xff;
    }
    if (-1 < noun) {
        nounLevel = (BYTE)m_words[noun].m_strength * nounLevel >> 8;
    }
    if (-1 < verb) {
        verbLevel = (BYTE)m_words[verb].m_strength * verbLevel >> 8;
    }
    HandleCommand(category, command, nounLevel, verbLevel);
}

// For the word "look": finds the object nearest to the hand (within 150 pixels) on the hand's side of the creature,
// in the same area and within 500 pixels, and returns its category; otherwise the hand's own category. Despite the
// name, any kind of object counts.
// 0x004244c0
int Creature::FindCreatureNearHand()
{
    int best = 9999;
    int bestIndex;
    RECT rect;
    RECT room;

    int x = GetX();
    int handX = g_pointerTool->GetX();

    room = m_limits;
    if (m_carrier != NULL) {
        room = m_carrier->m_limits;
    }

    for (int i = 0; i < g_objects.GetSize(); i++) {
        Object* object = (Object*)g_objects[i];
        if (g_pointerTool != object && this != object) {
            object->GetRect(&rect);
            int cx = (rect.right - rect.left) / 2 + rect.left;
            if ((object->m_attributes & 0x10) == 0 &&
                ((handX < x && cx < x) || (x < handX && x < cx)) &&
                abs(cx - x) < 500) {
                POINT pt;
                pt.x = cx;
                pt.y = rect.top + (rect.bottom - rect.top) / 2;
                if (PtInRect(&room, pt)) {
                    int distance = abs(handX - cx);
                    if (distance < best) {
                        best = distance;
                        bestIndex = i;
                    }
                }
            }
        }
    }

    if (best < 150) {
        int category = g_pointerTool->GetCategory();
        m_brain->SetNeuronOutput(7, category, 0);
        return ((Object*)g_objects[bestIndex])->GetCategory();
    }
    return g_pointerTool->GetCategory();
}

// Says what it is doing: sometimes its name first, then the word for its action, and sometimes the name of the
// object it acts on ("Alice push ball"). Other creatures hear the words (message 7). Not while asleep.
// 0x004246d0
void Creature::SpeakAction()
{
    char cVar1;
    signed char word;
    UINT uVar4;
    UINT uVar5;
    int iVar3;
    char* pcVar6;
    char* pcVar7;
    char* pcVar8;
    char text[80];
    int time;

    if (m_value115 != 0) {
        return;
    }
    text[0] = '\0';
    if (rand() % 3 == 0) {
        AppendName(text);
        PostMessageToCreatures(this, 7, GetCategory() + 16, 0, 0);
    }
    word = s_actionWords[m_action];
    if (word == -1) {
        return;
    }

    // strcat(text, m_words[word].m_spoken)
    uVar4 = 0xffffffff;
    pcVar6 = m_words[word].m_spoken;
    do {
        pcVar8 = pcVar6;
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        pcVar8 = pcVar6 + 1;
        cVar1 = *pcVar6;
        pcVar6 = pcVar8;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    iVar3 = -1;
    pcVar6 = text;
    do {
        pcVar7 = pcVar6;
        if (iVar3 == 0) break;
        iVar3 = iVar3 + -1;
        pcVar7 = pcVar6 + 1;
        cVar1 = *pcVar6;
        pcVar6 = pcVar7;
    } while (cVar1 != '\0');
    pcVar6 = pcVar8 - uVar4;
    pcVar8 = pcVar7 - 1;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *(DWORD*)pcVar8 = *(DWORD*)pcVar6;
        pcVar6 = pcVar6 + 4;
        pcVar8 = pcVar8 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *pcVar8 = *pcVar6;
        pcVar6 = pcVar6 + 1;
        pcVar8 = pcVar8 + 1;
    }

    time = 0;
    if (m_target == NULL || s_actionTakesObject[m_action] == 0 || rand() % 3 != 0) {
        text[24] = '\0';
        SpeakTimed(text, &time);
    } else {
        // strcat(text, " ")
        uVar4 = 0xffffffff;
        pcVar6 = " ";
        do {
            pcVar8 = pcVar6;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar8 = pcVar6 + 1;
            cVar1 = *pcVar6;
            pcVar6 = pcVar8;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        iVar3 = -1;
        pcVar6 = text;
        do {
            pcVar7 = pcVar6;
            if (iVar3 == 0) break;
            iVar3 = iVar3 + -1;
            pcVar7 = pcVar6 + 1;
            cVar1 = *pcVar6;
            pcVar6 = pcVar7;
        } while (cVar1 != '\0');
        pcVar6 = pcVar8 - uVar4;
        pcVar8 = pcVar7 - 1;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(DWORD*)pcVar8 = *(DWORD*)pcVar6;
            pcVar6 = pcVar6 + 4;
            pcVar8 = pcVar8 + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcVar8 = *pcVar6;
            pcVar6 = pcVar6 + 1;
            pcVar8 = pcVar8 + 1;
        }

        // strcat(text, m_words[m_target->GetCategory() + 16].m_spoken)
        iVar3 = m_target->GetCategory();
        uVar4 = 0xffffffff;
        pcVar6 = m_words[iVar3 + 16].m_spoken;
        do {
            pcVar8 = pcVar6;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar8 = pcVar6 + 1;
            cVar1 = *pcVar6;
            pcVar6 = pcVar8;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        iVar3 = -1;
        pcVar6 = text;
        do {
            pcVar7 = pcVar6;
            if (iVar3 == 0) break;
            iVar3 = iVar3 + -1;
            pcVar7 = pcVar6 + 1;
            cVar1 = *pcVar6;
            pcVar6 = pcVar7;
        } while (cVar1 != '\0');
        pcVar6 = pcVar8 - uVar4;
        pcVar8 = pcVar7 - 1;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(DWORD*)pcVar8 = *(DWORD*)pcVar6;
            pcVar6 = pcVar6 + 4;
            pcVar8 = pcVar8 + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcVar8 = *pcVar6;
            pcVar6 = pcVar6 + 1;
            pcVar8 = pcVar8 + 1;
        }

        text[24] = '\0';
        SpeakTimed(text, &time);
        PostMessageToCreatures(this, 7, m_target->GetCategory() + 16, 0, time);
    }
    PostMessageToCreatures(this, 7, (int)word, 0, time);
    // REVIEW-QUIRK R-GA-27: the sentence was already spoken by SpeakTimed above; this speaks it a second time
    // (sounds played again and the bubble replaced by a 20-tick one).
    Speak(text);
}

// Says what it needs most: picks its strongest drive and says a fitting phrase built from its own words (e.g. its
// name and the word for that drive). If no drive is above 0x40 it says its name and word 72 (it is content).
// 0x004248b0
void Creature::ExpressNeed()
{
    if (m_value115 != 0) {
        return;
    }
    if (m_dead != 0) {
        return;
    }

    unsigned int textBuf[20];
    char* text = (char*)textBuf;

    unsigned int index = 0;
    textBuf[0] = textBuf[0] & 0xffffff00;
    // drive starts as leftover stack bytes; it is only used when some drive is above 0, so this is harmless
    unsigned int drive = textBuf[0];
    BYTE best = 0;
    do {
        if (best < m_drives[index]) {
            drive = index;
            best = m_drives[index];
        }
        index = index + 1;
    } while ((int)index < 0x10);

    if (best < 0x40) {
        AppendName(text);
        {
            const char* p = m_words[72].m_spoken;
            unsigned int n = 0xffffffff;
            char c;
            do { if (n == 0) break; n--; c = *p++; } while (c != 0);
            n = ~n;
            char* q = text;
            int k = -1;
            do { if (k == 0) break; k--; c = *q++; } while (c != 0);
            char* d = q - 1;
            const char* r = p - n;
            for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
            for (n = n & 3; n != 0; n--) { *d++ = *r++; }
        }
        Speak(text);
        return;
    }

    const char* word;
    switch (drive) {
    case 0:
        word = m_words[0x38].m_spoken;
        AppendName(text);
        break;
    case 1:
        {
            const char* p = m_words[6].m_spoken;
            unsigned int n = 0xffffffff;
            char c;
            do { if (n == 0) break; n--; c = *p++; } while (c != 0);
            n = ~n;
            char* q = text;
            int k = -1;
            do { if (k == 0) break; k--; c = *q++; } while (c != 0);
            char* d = q - 1;
            const char* r = p - n;
            for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
            for (n = n & 3; n != 0; n--) { *d++ = *r++; }
        }
        {
            const char* p = " ";
            unsigned int n = 0xffffffff;
            char c;
            do { if (n == 0) break; n--; c = *p++; } while (c != 0);
            n = ~n;
            char* q = text;
            int k = -1;
            do { if (k == 0) break; k--; c = *q++; } while (c != 0);
            char* d = q - 1;
            const char* r = p - n;
            for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
            for (n = n & 3; n != 0; n--) { *d++ = *r++; }
        }
        {
            const char* p = m_words[0x48].m_spoken;
            unsigned int n = 0xffffffff;
            char c;
            do { if (n == 0) break; n--; c = *p++; } while (c != 0);
            n = ~n;
            char* q = text;
            int k = -1;
            do { if (k == 0) break; k--; c = *q++; } while (c != 0);
            char* d = q - 1;
            const char* r = p - n;
            for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
            for (n = n & 3; n != 0; n--) { *d++ = *r++; }
        }
        {
            const char* p = " ";
            unsigned int n = 0xffffffff;
            char c;
            do { if (n == 0) break; n--; c = *p++; } while (c != 0);
            n = ~n;
            char* q = text;
            int k = -1;
            do { if (k == 0) break; k--; c = *q++; } while (c != 0);
            char* d = q - 1;
            const char* r = p - n;
            for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
            for (n = n & 3; n != 0; n--) { *d++ = *r++; }
        }
        word = m_words[0x10].m_spoken;
        break;
    case 2:
        word = m_words[0x16].m_spoken;
        AppendName(text);
        break;
    case 3:
        word = m_words[0x3b].m_spoken;
        AppendName(text);
        break;
    case 4:
        word = m_words[0x3c].m_spoken;
        AppendName(text);
        break;
    case 5:
        word = m_words[0x3d].m_spoken;
        AppendName(text);
        break;
    case 6:
        word = m_words[0x3e].m_spoken;
        AppendName(text);
        break;
    case 7:
        {
            const char* p = m_words[4].m_spoken;
            unsigned int n = 0xffffffff;
            char c;
            do { if (n == 0) break; n--; c = *p++; } while (c != 0);
            n = ~n;
            char* q = text;
            int k = -1;
            do { if (k == 0) break; k--; c = *q++; } while (c != 0);
            char* d = q - 1;
            const char* r = p - n;
            for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
            for (n = n & 3; n != 0; n--) { *d++ = *r++; }
        }
        word = m_words[GetCategory() + 0x10].m_spoken;
        break;
    case 8:
        {
            const char* p = m_words[5].m_spoken;
            unsigned int n = 0xffffffff;
            char c;
            do { if (n == 0) break; n--; c = *p++; } while (c != 0);
            n = ~n;
            char* q = text;
            int k = -1;
            do { if (k == 0) break; k--; c = *q++; } while (c != 0);
            char* d = q - 1;
            const char* r = p - n;
            for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
            for (n = n & 3; n != 0; n--) { *d++ = *r++; }
        }
        word = m_words[GetCategory() + 0x10].m_spoken;
        break;
    case 9:
        word = m_words[5].m_spoken;
        AppendName(text);
        break;
    case 10:
        word = m_words[0x42].m_spoken;
        AppendName(text);
        break;
    case 11:
        word = m_words[0x43].m_spoken;
        AppendName(text);
        break;
    default:
        // REVIEW-QUIRK R-GA-28: drives 12..15 have no phrase; the creature then "says" the empty text, which shows an
        // empty speech bubble.
        goto switchD_00424957_default;
    }

    {
        const char* p = word;
        unsigned int n = 0xffffffff;
        char c;
        do { if (n == 0) break; n--; c = *p++; } while (c != 0);
        n = ~n;
        char* q = text;
        int k = -1;
        do { if (k == 0) break; k--; c = *q++; } while (c != 0);
        char* d = q - 1;
        const char* r = p - n;
        for (unsigned int u = n >> 2; u != 0; u--) { *(DWORD*)d = *(const DWORD*)r; r += 4; d += 4; }
        for (n = n & 3; n != 0; n--) { *d++ = *r++; }
    }
switchD_00424957_default:
    Speak(text);
}

// Hearing-based senses, while awake: objects it knows that moved more than 32 pixels give an "approaching" (5) or
// "moving away" (6) stimulus; newly heard objects give a "noticed" stimulus (8, stronger the first time ever).
// Then, when looking at a creature, perception neurons tell it whether that creature is a parent, child, sibling or
// possible mate; plus a sense for being near a wall and for being carried.
// 0x00425400
void Creature::UpdateHearing()
{
    if (m_dead != 0) {
        return;
    }

    if (m_value115 == 0) {
        AttentionSlot* slot = m_slots;
        int remaining = 0x27;
        do {
            slot = slot + 1;
            if (slot->m_object != NULL) {
                int x = slot->m_object->GetX();
                int last = slot->m_x;
                int diff = last - x;
                // REVIEW-QUIRK R-GA-29: 0 is treated as "position unknown", but ForgetObject marks unknown positions as
                // -1; a slot whose position was reset to -1 while it still holds an object gets one bogus, maximal
                // approach / move-away stimulus.
                if (last != 0 && (diff > 0x20 || diff < -0x20) && CanHear(slot->m_object) != 0) {
                    int a = last - GetX();
                    int before = a < 0 ? -a : a;
                    int b = x - GetX();
                    int now = b < 0 ? -b : b;
                    int stimulus;
                    int amount;
                    if (now < before) {
                        amount = diff < 0 ? -diff : diff;
                        stimulus = 5;
                    } else {
                        amount = diff < 0 ? -diff : diff;
                        stimulus = 6;
                    }
                    Stimulate(slot->m_object, stimulus, amount);
                }
                slot->m_x = x;
                slot->m_y = slot->m_object->GetY();
            }
            remaining = remaining - 1;
        } while (remaining != 0);

        int i = 0;
        if (0 < g_objects.GetSize()) {
            do {
                Object* object = (Object*)g_objects[i];
                int category = object->GetCategory();
                Object* held = m_slots[category].m_object;
                if (held == NULL) {
                    if (CanHear(object) != 0) {
                        int level = FirstContactLevel(object);
                        Stimulate(object, 8, level);
                        m_slots[category].m_inEarshot = 1;
                    }
                } else if (held != object && m_slots[category].m_inEarshot == 0 &&
                           m_target != held && CanHear(object) != 0) {
                    int level = FirstContactLevel(object);
                    Stimulate(object, 8, level);
                    m_slots[category].m_inEarshot = 1;
                    m_brain->SetNeuronOutput(7, category, 0);
                }
                i = i + 1;
            } while (i < g_objects.GetSize());
        }

        AttentionSlot* earSlot = &m_slots[1];
        remaining = 0x27;
        do {
            Object* object = earSlot->m_object;
            if (object != NULL) {
                if (earSlot->m_inEarshot == 0 && CanHear(object) != 0) {
                    int level = FirstContactLevel(object);
                    Stimulate(object, 8, level / 3);
                    earSlot->m_inEarshot = 1;
                } else if (earSlot->m_inEarshot != 0 && CanHear(object) == 0) {
                    earSlot->m_inEarshot = 0;
                }
            }
            earSlot = earSlot + 1;
            remaining = remaining - 1;
        } while (remaining != 0);
    }

    // family senses when looking at another creature: 15 creature, 17 my parent, 18 my child, 16 sibling, 19 mate
    if (m_target != NULL && (m_target->m_classifier & 0xff000000) == 0x04000000) {
        Creature* other = (Creature*)m_target;
        m_brain->SetNeuronState(5, 15, 255);
        if (m_value4c == (int)other->m_moniker || m_value50 == (int)other->m_moniker) {
            m_brain->SetNeuronState(5, 17, 255);
        }
        if (m_moniker == (DWORD)other->m_value4c || (DWORD)other->m_value50 == m_moniker) {
            m_brain->SetNeuronState(5, 18, 255);
        }
        // sibling: same mother or same father (m_value4c / m_value50 hold the parents' monikers)
        // REVIEW-QUIRK R-GA-30: creatures with no recorded parents (0, e.g. hatched from the starting eggs) all match
        // here, so they see each other as brothers and sisters.
        if (m_value4c == other->m_value4c || other->m_value50 == m_value50) {
            m_brain->SetNeuronState(5, 16, 255);
        }
        if (((m_classifier ^ other->m_classifier) & 0xffff0000) == 0 && m_sex != other->m_sex) {
            m_brain->SetNeuronState(5, 19, 255);
        }
    }

    int left = m_limits.left;
    int right = m_limits.right;
    int x = m_limbEndX[0];
    int value;
    if (m_direction == 3 && x - left < 0x50) {
        value = left - x;
    } else if (m_direction == 2 && right - x < 0x50) {
        value = x - right;
    } else {
        goto afterEdge;
    }
    m_brain->SetNeuronState(5, 3, value * 2 + 200);
afterEdge:
    if (m_carrier != NULL) {
        m_brain->SetNeuronState(5, 4, 0x7f);
    }
}

// Chooses what to do, unless dreaming or busy with an involuntary action. First involuntary actions (cough, sneeze,
// ...): each locus fires with chance level / 256 and the strongest firing one runs its script. Otherwise the
// strongest allowed decision neuron wins; a new decision wakes the creature, starts the action and 1 time in 6 makes
// it say its need or what it is doing.
// 0x004257d0
void Creature::Decide()
{
    BYTE bestOutput = 0;
    int action = 0;
    char rule;
    Object* target;
    BYTE output;

    if (m_instinctsToProcess == 0 && (BYTE)m_involuntary > 0x7f) {
        int i = 0;
        int involuntary = -1;
        UINT strongest = 0;

        do {
            if (m_involuntaryLoci[i].m_refractory == 0) {
                if (m_involuntaryLoci[i].m_level != 0) {
                    if (rand() % 256 < (int)m_involuntaryLoci[i].m_level &&
                        strongest < m_involuntaryLoci[i].m_level) {
                        involuntary = i;
                        strongest = m_involuntaryLoci[i].m_level;
                    }
                }
            } else {
                m_involuntaryLoci[i].m_refractory--;
            }
            i++;
        } while (i < 8);

        if (strongest != 0 && m_value115 == 0 && m_involuntary != involuntary) {
            m_involuntary = (char)involuntary;
            m_actionBoost = 0;
            m_action = 0;
            // REVIEW-QUIRK R-GA-31: if there is no script for this involuntary action, m_involuntary stays set; unless
            // the normal decision below changes action (StartAction resets it), Decide does nothing on later ticks
            // until something else (e.g. a change of attention) calls StartAction.
            if (Macro::Fire(this, this, m_classifier + involuntary + 0x40, FALSE) != 0) {
                return;
            }
        }

        // pick the strongest decision neuron that is allowed with / without a target (see s_actionTargetRule)
        i = 0;
        do {
            rule = s_actionTargetRule[i];
            if (rule == 1) {
            take:
                output = m_brain->m_lobes[6].m_neurons[i].m_output;
                if (bestOutput < output) {
                    action = i;
                    bestOutput = output;
                }
            } else {
                target = m_target;
                if (target == NULL) {
                check2:
                    if (rule == 2) goto take;
                } else {
                    if (rule == 3) goto take;
                    if (target == NULL) goto check2;
                }
            }
            i++;
        } while (i < 16);

        if (action != m_action) {
            m_brain->SetNeuronOutput(6, m_action, 0);
            SetAsleep(FALSE);
            m_involuntary = -1;
            StartAction(action);
            if (rand() % 6 == 0) {
                if (rand() % 2 == 0) {
                    ExpressNeed();
                } else {
                    SpeakAction();
                }
            }
            m_brain->AddNeuronState(6, action, 10);
        }
    }
}

// Builds the '|'-separated status line used by the creature information display / applets: name, moniker, sex,
// age (hours:minutes at 10 ticks a second), pregnancy stage (chemical 66) or a sex label, health (chemical 59 as a
// percentage), an illness flag (antigens or toxins above 50), room number and position.
// 0x00426bc0
int Creature::GetStatusText(char* text)
{
    char number[36];
    CString string;
    const char* src;
    int hours;
    int minutes;
    int i;

    // REVIEW-BUG R-GA-32: the name is copied unchecked into the 36-byte 'number' buffer; a name of 36+ characters
    // overruns the stack.
    strcpy(number, m_register.m_strings[1]);
    strcat(text, number);
    strcat(text, "|");

    string = (LPCSTR)m_register.m_strings[0];  // xpvalidate F10: the original pushes m_pchData ([eax+0x803]) and calls operator=(LPCSTR) (MFC40 #762, 0x426c86), not operator=(const CString&) #760
    strcat(text, string);
    strcat(text, "|");

    if (m_sex == 1) {
        src = "1";
    } else {
        src = "2";
    }
    strcat(text, src);
    strcat(text, "|");

    hours = m_ageTicks / 36000;
    minutes = m_ageTicks / 600 + hours * -0x3c;

    _itoa(hours, number, 10);
    strcat(text, number);
    _itoa(minutes, number, 10);
    strcat(text, ":");
    if (minutes < 10) {
        strcat(text, "0");
    }
    strcat(text, number);
    strcat(text, "|");

    if (m_sex == 1) {
        string.LoadString(0xef30);
        src = string;
    } else if (m_child == 0) {
        string.LoadString(0xef2f);
        src = string;
    } else {
        // stage = how many 32-unit steps of the pregnancy chemical have been passed (1..8)
        // REVIEW-BUG R-GA-33: if the chemical is still 0, 'number' is never written and still holds the name copied at
        // the top, so the creature's name is shown as the pregnancy stage.
        int stage = 1;
        int level = 0;
        BYTE progress = m_biochemistry->m_chemicals[66].m_concentration;
        do {
            if (level < (int)progress) {
                _itoa(stage, number, 10);
            }
            level += 0x20;
            stage++;
        } while (level < 0x100);
        src = number;
    }
    strcat(text, src);
    strcat(text, "|");

    UINT percent = ((UINT)m_biochemistry->m_chemicals[59].m_concentration * 100) / 0xff;
    _itoa(percent, number, 10);
    if (percent == 0 || m_dead != 0) {
        string.LoadString(0xef2d);
        src = string;
    } else {
        strcat(text, number);
        src = "%";
    }
    strcat(text, src);
    strcat(text, "|");

    string.LoadString(0xef2c);
    strcpy(number, string);

    for (i = 248; i < 256; i++) {
        if (m_biochemistry->m_chemicals[i].m_concentration > 0x32) {
            string.LoadString(0xef2b);
            strcpy(number, string);
        }
    }
    // REVIEW-BUG R-GA-34: toxins are chemicals 232..235 (see CBacterium), but this loop stops before 235, so a
    // disease whose only toxin is 235 is not reported as an illness.
    for (i = 232; i < 235; i++) {
        if (m_biochemistry->m_chemicals[i].m_concentration > 0x32) {
            string.LoadString(0xef2b);
            strcpy(number, string);
        }
    }
    if (m_dead != 0) {
        string.LoadString(0xef2d);
        strcpy(number, string);
    }
    strcat(text, number);
    strcat(text, "|");

    int x = m_footX;
    int y = m_footY;
    int room = g_mapData->FindRoomIndexUnder(x, y);
    _itoa(room, number, 10);
    strcat(text, number);
    strcat(text, "|");

    _itoa(x, number, 10);
    strcat(text, number);
    strcat(text, "|");

    _itoa(y, number, 10);
    strcat(text, number);

    return (int)strlen(text);
}

// Long-range wandering towards what it needs: rates each remembered kind of object by how much it reduced the
// current drives before (m_chemMemory), and heads for the best one: attends to it if it is in view, forgets a
// remembered place that turned out empty, or else picks a move (lift up / down, vehicle, walk left / right) from the
// score tables and issues it to itself as a command.
// 0x00425ba0
void Creature::Navigate()
{
    int weights[16];
    int desires[39];
    int moves[6];
    int d;
    int c;
    int k;
    int boost;
    int most;
    int goal;
    int top;
    int move;

    if (m_dead != 0 || m_carrier != NULL || m_value115 != 0 || m_instinctsToProcess != 0) {
        return;
    }

    d = 0;
    do {
        weights[d] = m_drives[d] * s_driveWeights[d] / 256;
        d++;
    } while (d < 16);

    // REVIEW-BUG R-GA-35: probably meant "boost = a quarter of the strongest weighted drive, at least 10", but it
    // compares against the running boost and then stores weight / 4, so the result is a quarter of whichever weight
    // happened to exceed the previous value last (it depends on drive order, and can be well below max / 4).
    boost = 10;
    d = 0;
    do {
        if (boost < weights[d]) {
            boost = weights[d] / 4;
        }
        d++;
    } while (d < 16);

    c = 1;
    do {
        desires[c - 1] = 0;
        if (m_slots[c].m_x != -1) {
            d = 0;
            do {
                desires[c - 1] += ((unsigned int)(m_chemMemory[c][d] * weights[d])) >> 8;
                d++;
            } while (d < 16);
        }
        c++;
    } while (c < 40);

    most = -0x7fff;
    goal = 0;
    c = 1;
    do {
        if (most < desires[c - 1] && m_slots[c].m_x > -1) {
            most = desires[c - 1];
            goal = c;
        }
        c++;
    } while (c < 40);

    if (most <= 0) {
        return;
    }

    AttentionSlot* place = &m_slots[goal];

    if (place->m_object == NULL) {
        int x = place->m_x;
        int y = place->m_y;
        Room* here = g_mapData->RoomAt(m_footX, m_footY);
        Room* there = g_mapData->RoomAt(x, y);
        if (here == there &&
            ((m_direction == 3 && x < m_footX) || (m_direction == 2 && m_footX < x)) &&
            abs(x - m_footX) < 500) {
            place->m_x = -1;
            place->m_y = -1;
            return;
        }
    }

    if (place->m_object != NULL) {
        if (m_target != place->m_object) {
            m_brain->AddNeuronState(2, goal, (BYTE)boost);
        }
        return;
    }

    memset(moves, 0, sizeof(moves));

    int lift = (m_slots[27].m_object != NULL) ? 1 : 0;
    int vehicle = 0;
    if (m_slots[2].m_object != NULL) {
        vehicle = 2 - (m_slots[2].m_object->m_value22 == 0 ? 1 : 0);
    }
    int right = (m_footX < place->m_x) ? 1 : 0;
    int placeY = place->m_y;
    int bottom = m_limits.bottom;
    int topLimit = m_limits.top;
    int roomY = GetY();
    int roomX = GetX();
    Room* room = g_mapData->RoomAt(roomX, roomY);
    int outside = 0;
    if (room == NULL || room->m_type == 1) {
        outside = 1;
    }

    k = 0;
    do {
        moves[k] += s_liftScores[lift][k];
        moves[k] += s_vehicleScores[vehicle][k];
        moves[k] += s_sideScores[right][k];
        if (placeY < topLimit) {
            moves[k] += s_aboveScores[k];
        }
        if (bottom < placeY) {
            moves[k] += s_belowScores[k];
        }
        moves[k] += s_outsideScores[outside][k];
        k++;
    } while (k < 6);

    top = -9999;
    move = 0;
    k = 0;
    do {
        if (top < moves[k]) {
            top = moves[k];
            move = k;
        }
        k++;
    } while (k < 6);

    if (top <= 0) {
        return;
    }

    HandleCommand(s_moveNouns[move], s_moveVerbs[move], boost, boost);
}

// Importing a creature (from an exported .exp file): reads its genome (and its unborn child's), gives them new
// monikers if a creature in the world already uses theirs, writes the genome files, rebuilds the body and places it
// in the world.
// 0x00426590
void Creature::ImportGenomes(CArchive& ar)
{
    CGenome* genome;
    CGenome* childGenome;
    int clashes = 0;
    int n;
    int i;

    n = g_creatures.GetSize();
    if (0 < n) {
        i = 0;
        do {
            Creature* creature = (Creature*)g_creatures[i];
            if (this != creature && m_moniker == creature->m_moniker) {
                clashes++;
            }
            i++;
        } while (i < n);
    }
    n = g_deadObjects.GetSize();
    if (0 < n) {
        i = 0;
        do {
            Object* object = (Object*)g_deadObjects[i];
            if ((object->m_classifier & 0xff000000) == 0x04000000 &&
                m_moniker == ((Skeleton*)object)->m_moniker) {
                clashes++;
            }
            i++;
        } while (i < n);
    }

    ar >> genome;
    // REVIEW-QUIRK R-GA-36: after a rename the register string 0 (the moniker as text) still shows the old moniker.
    if (clashes != 0) {
        genome->GenerateMoniker();
        m_moniker = genome->m_moniker;
    }
    genome->SaveToFile();
    BuildFromGenome(genome, m_age);
    if (genome != NULL) {
        delete genome;
    }

    DWORD child = m_child;
    if (child != 0) {
        int count = 0;
        n = g_creatures.GetSize();
        if (0 < n) {
            i = 0;
            do {
                if (((Skeleton*)g_creatures[i])->m_moniker == child) {
                    count++;
                }
                i++;
            } while (i < n);
        }
        n = g_deadObjects.GetSize();
        if (0 < n) {
            i = 0;
            do {
                Object* object = (Object*)g_deadObjects[i];
                if ((object->m_classifier & 0xff000000) == 0x04000000 &&
                    ((Skeleton*)object)->m_moniker == child) {
                    count++;
                }
                i++;
            } while (i < n);
        }

        ar >> childGenome;
        if (count != 0) {
            childGenome->GenerateMoniker();
            m_child = childGenome->m_moniker;
        }
        childGenome->SaveToFile();
        if (childGenome != NULL) {
            delete childGenome;
        }
    }

    m_movementStatus = 2;
    RecalcLimits();
    MoveToAndRedraw(0xa1f, 0x39f);
    m_movementStatus = 0;
    RecalcLimits();
    g_doc->SelectCreature(this, TRUE);
    g_mainFrame->UpdateCreatureMenu();
    theScore->Add(3, 1);
    theScore->Notify();
}

// Exporting a creature: writes its genome and, if pregnant, the unborn child's genome into the archive.
// 0x00426810
void Creature::ExportGenomes(CArchive& ar)
{
    CGenome* genome = (CGenome*)::operator new(sizeof(CGenome));
    if (genome != NULL) {
        genome = new (genome) CGenome(m_moniker, m_sex, m_age);
    }
    ar.WriteObject(genome);
    if (genome != NULL) {
        genome->~CGenome();
        ::operator delete(genome);
    }

    if (m_child != 0) {
        CGenome* unborn = (CGenome*)::operator new(sizeof(CGenome));
        if (unborn != NULL) {
            unborn = new (unborn) CGenome(m_child, 1, 0);
        }
        ar.WriteObject(unborn);
        if (unborn != NULL) {
            unborn->~CGenome();
            ::operator delete(unborn);
        }
    }
}

// Saves / loads the creature (after its Skeleton part): vocabulary, remembered positions of each object category,
// stimulus genes, brain and chemistry (as objects), life state, instincts still to dream, chemical memories, the
// 'zzz' sprite, the voice tables and the register entry.
// 0x004217f0
void Creature::Serialize(CArchive& ar)
{
    CString string;

    Skeleton::Serialize(ar);

    if (ar.IsStoring())
    {
        for (int w = 0; w < 80; w++)
        {
            ar << CString(m_words[w].m_word) << CString(m_words[w].m_spoken) << m_words[w].m_strength;
        }

        for (int s = 0; s < 40; s++)
        {
            ar << m_slots[s].m_x;
            ar << m_slots[s].m_y;
        }

        for (int t = 0; t < 36; t++)
        {
            ar << m_stimuli[t].m_significance;
            ar << m_stimuli[t].m_input;
            ar << m_stimuli[t].m_intensity;
            ar << m_stimuli[t].m_features;
            for (int j = 0; j < 4; j++)
            {
                ar << m_stimuli[t].m_chemicals[j];
                ar << m_stimuli[t].m_amounts[j];
            }
        }

        ar << m_brain;
        ar << m_biochemistry;

        ar << m_sex;
        ar << m_age;
        ar << m_tick;
        ar << m_gamete;
        ar << m_child;
        ar << m_dead;
        ar << m_ageTicks;
        ar << m_instinctCount;
        ar << m_instinctsToProcess;

        for (int n = 0; n < m_instinctCount; n++)
        {
            ar << m_instincts[n];
        }

        for (int c = 0; c < 40; c++)
        {
            for (int d = 0; d < 16; d++)
            {
                ar << m_chemMemory[c][d];
            }
        }

        ar << m_sleepZ;
        // REVIEW-BUG R-GA-37: m_bacterium is not saved (neither here nor elsewhere), so an infection simply
        // disappears when the world is saved and loaded again (the loaded creature gets a fresh, inactive one).
    }
    else
    {
        for (int w = 0; w < 80; w++)
        {
            // the word lengths come from the file and are copied without a size check
            ar >> string;
            strcpy(m_words[w].m_word, string);
            ar >> string;
            strcpy(m_words[w].m_spoken, string);
            ar >> m_words[w].m_strength;
        }

        for (int s = 0; s < 40; s++)
        {
            ar >> m_slots[s].m_x;
            ar >> m_slots[s].m_y;
        }

        for (int t = 0; t < 36; t++)
        {
            ar >> m_stimuli[t].m_significance;
            ar >> m_stimuli[t].m_input;
            ar >> m_stimuli[t].m_intensity;
            ar >> m_stimuli[t].m_features;
            for (int j = 0; j < 4; j++)
            {
                ar >> m_stimuli[t].m_chemicals[j];
                ar >> m_stimuli[t].m_amounts[j];
            }
        }

        ar >> m_brain;
        ar >> m_biochemistry;

        ar >> m_sex;
        ar >> m_age;
        ar >> m_tick;
        ar >> m_gamete;
        ar >> m_child;
        ar >> m_dead;
        ar >> m_ageTicks;
        ar >> m_instinctCount;
        ar >> m_instinctsToProcess;

        for (int n = 0; n < m_instinctCount; n++)
        {
            ar >> m_instincts[n];
        }

        for (int c = 0; c < 40; c++)
        {
            for (int d = 0; d < 16; d++)
            {
                ar >> m_chemMemory[c][d];
            }
        }

        ar >> m_sleepZ;
    }

    static_cast<CObject&>(m_voice).Serialize(ar);
    static_cast<CObject&>(m_register).Serialize(ar);
}
