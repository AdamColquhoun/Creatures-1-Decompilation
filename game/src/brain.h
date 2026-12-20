// ---- Overview (plain English) ----
// The norn's brain: a simple artificial neural network built from the genome when the creature is born. It is made
// of up to 16 "lobes", rectangles of neurons laid out on a 64 x 64 map. The first lobes are inputs: lobe 0 the
// perception lobe (a copy of the outputs of the lobes marked "perceptible"), 1 drives (hunger, pain...), 2 the
// attention / stimulus source, 3 verbs heard, 4 nouns heard, 5 general senses. Lobe 6 is the decision lobe (one
// neuron per action; the strongest wins), lobe 7 the attention lobe, and later lobes (usually the large "concept"
// lobe) do the associative learning. Each neuron has two sets of dendrites (input connections) reaching into a
// source lobe; the dendrites learn by changing their weights under the control of small genome programs (SV rules)
// and chemicals (reward / punishment) coming from the biochemistry, which can read and write some lobe values
// through LocusOwner::GetLocus. Creature (creature.cpp) feeds the input neurons, calls CBrain::Update every tick
// and reads the winning decision neuron.
// Creatures.exe (Creatures 1) brain (reconstruction): up to 16 lobes of neurons, each neuron with dendrites of two
// types reaching into source lobes; everything is built from the genome's brain-lobe genes. Members are in
// src/brain.cpp (CBrain), src/lobe.cpp, src/neuron.cpp, src/dendrite.cpp, src/svrule.cpp, src/neurongene.cpp and
// src/dendritegene.cpp (one class per file); the DECLARE_SERIAL members of CBrain are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include <new>

class CGenome;
class CBrain;
struct Neuron;
struct Lobe;

// Plain English: RelaxToward moves a value a little towards a rest value, Decay shrinks it towards zero; the
// 'rate' byte makes the step both rarer and smaller as it grows. Used for neuron leakage and dendrite relaxation.
// Helpers of another unit (0x0041d1f0 .. 0x0041d2a0, src/decay.cpp). rate >> 3 picks a
// tick mask (the step happens only when (tick & mask) == mask) and a 16.16 factor from two tables.
BYTE RelaxToward(BYTE* value, BYTE rate, BYTE rest, DWORD tick);  // 0x0041d240: *value moved toward rest (returned, not stored)
BYTE Decay(BYTE* value, BYTE rate, DWORD tick);                   // 0x0041d1f0: *value scaled toward 0 (stored and returned)

// MSVC 4 accepts the array of an abstract class (CBrain::m_lobes); GCC / clang need a body for Lobe's
// inherited pure virtual. The original's vtables (0x004342bc LocusOwner, 0x004342c0 Lobe) hold _purecall.
#if defined(_MSC_VER) && _MSC_VER < 1100
#define LOCUS_PURE = 0
#else
#define LOCUS_PURE { return NULL; }
#endif

#pragma pack(push, 1)
// Plain English: anything the biochemistry can wire a chemical receptor or emitter to. Given (receptor/emitter,
// organ number, locus number) it returns the address of the byte to read or write.
class LocusOwner {  // vtable 0x004342bc: the address of a biochemistry locus (receptor / emitter) of an organ
public:
    virtual BYTE* GetLocus(int emitter, BYTE lobe, BYTE index) LOCUS_PURE;
};

// Plain English: a tiny genome program (see svrule.cpp). 0 ends; 1..21 load operand v[code]; 22 stop if zero;
// 23 add / 24 subtract / 25 multiply-by-(n/256) the operand named by the next byte; 26 +1; 27 -1; 28, 29 do nothing.
// The operand table v[] is filled in Lobe::Update.
struct SVRule {        // 10 bytes: a state-variable rule (8 opcodes 0..29)
    BYTE m_ops[8];     // +0x00
    // m_unknown8 / m_unknown9 are always zero: they work as two terminator bytes so the interpreter stops safely
    // even if the 8 opcodes contain no 0 (see SVRule::Read).
    BYTE m_unknown8;   // +0x08 0 after the gene is read
    BYTE m_unknown9;   // +0x09 0 after the gene is read
    void Read(CGenome* genome);  // 0x004275b0
};

// Plain English: the neuron settings shared by every neuron of a lobe.
struct NeuronGene {     // 0x0f bytes, Lobe +0x14
    // a neuron fires (output = state - threshold) only when its state is above this
    BYTE m_threshold;   // +0x00
    // how quickly the state relaxes back to m_restState
    BYTE m_leakage;     // +0x01
    // the value the state drifts back to
    BYTE m_restState;   // +0x02
    // scales the summed dendrite input (n/256)
    BYTE m_inputGain;   // +0x03
    // computes the neuron's new state each tick (higher lobes only)
    SVRule m_rule;      // +0x04
    // bit 0: winner takes all (only the strongest neuron keeps its output)
    BYTE m_flags;       // +0x0e
    void Read(CGenome* genome);  // 0x004275e0
};

// Plain English: how one of the two dendrite types of a lobe's neurons is wired and how it learns.
struct DendriteGene {   // 0x3a bytes, Lobe +0x23 and +0x5d
    int m_sourceLobe;   // +0x00 (taken modulo the lobe count after all lobes are read)
    BYTE m_minCount;    // +0x04 dendrites per neuron
    BYTE m_maxCount;    // +0x05
    BYTE m_spread;      // +0x06 0..3: how the count is distributed
    BYTE m_fanout;      // +0x07 0..8
    BYTE m_minLTW;      // +0x08 long-term weight range
    BYTE m_maxLTW;      // +0x09
    BYTE m_minStrength; // +0x0a
    BYTE m_maxStrength; // +0x0b
    BYTE m_migration;   // +0x0c 0..2
    // decay rate of the susceptibility
    BYTE m_relaxSusceptibility;  // +0x0d
    // how fast the short-term weight relaxes back to the long-term weight
    BYTE m_relaxSTW;    // +0x0e
    // LTW steps 1 towards STW every this many ticks (0 never)
    BYTE m_LTWGainRate; // +0x0f
    // the strength gain rule runs every this many ticks (0 never)
    BYTE m_strengthGain;// +0x10
    SVRule m_strengthGainRule;   // +0x11
    // the strength loss rule runs every this many ticks (0 never)
    BYTE m_strengthLoss;// +0x1b
    SVRule m_strengthLossRule;   // +0x1c
    SVRule m_susceptibilityRule; // +0x26
    SVRule m_reinforcementRule;  // +0x30
    DendriteGene();              // 0x00427830 (empty)
    void Read(CGenome* genome);  // 0x00427650
};

// Plain English: one input connection of a neuron (see dendrite.cpp).
struct Dendrite {       // 10 bytes
    // the neuron this connection listens to
    Neuron* m_source;   // +0x00
    BYTE m_x;           // +0x04 source neuron column
    BYTE m_y;           // +0x05 source neuron row
    // readiness to be reinforced (raised by the susceptibility rule, then decays)
    BYTE m_susceptibility;  // +0x06
    BYTE m_STW;         // +0x07 short-term weight
    BYTE m_LTW;         // +0x08 long-term weight
    // how alive the connection is; 0 = dead, may be re-grown elsewhere
    BYTE m_strength;    // +0x09
    Dendrite();         // 0x00427d10 (empty)
    void Init(Neuron* source, struct Lobe* sourceLobe, struct Lobe* lobe, int type);  // 0x00427d20 (random weights from the gene)
};

// Plain English: one neuron. Its state is its internal activation; its output is what other neurons see.
struct Neuron {         // 0x10 bytes
    // column inside its lobe
    BYTE m_x;           // +0x00
    // row inside its lobe
    BYTE m_y;           // +0x01
    // state - threshold when positive, else 0 ("firing" when non-zero)
    BYTE m_output;      // +0x02
    // activation 0..255
    BYTE m_state;       // +0x03
    Dendrite* m_dendrites[2];  // +0x04 of each type
    BYTE m_dendriteCount[2];   // +0x0c
    // non-zero: excluded from winner-takes-all (Creature sets it on decision neurons whose action is impossible right now)
    BYTE m_unknownE;    // +0x0e
    // perception lobe only: number of the lobe this neuron copies when that lobe is marked 2 (Rewire avoids two dendrites from the same such lobe), else 0
    BYTE m_unknownF;    // +0x0f
    Neuron();           // 0x00427cf0
    void GrowDendrite(CBrain* brain, Lobe* lobe, int type);  // 0x0042a6b0 (a dead dendrite reconnects to a firing source neuron)
    void Rewire(CBrain* brain, Lobe* lobe, int type);        // 0x0042a7a0 (all dendrites of the type move to firing source neurons)
    DWORD DendriteKey(int type);                             // 0x0042aa40 (sum << 16 | product of the source addresses)
};

// Plain English: a rectangle of neurons sharing one gene, plus all their dendrites in one array.
struct Lobe : public LocusOwner {  // 0xc2 bytes, vtable 0x004342c0
    int m_x;            // +0x04 position on the 64 x 64 brain map
    int m_y;            // +0x08
    int m_width;        // +0x0c
    int m_height;       // +0x10
    // the genome's settings for this lobe's neurons and for its two dendrite types
    NeuronGene m_neuronGene;        // +0x14
    DendriteGene m_dendriteGenes[2];// +0x23
    Neuron* m_neurons;  // +0x97 m_neuronCount neurons
    Dendrite* m_dendrites;          // +0x9b all dendrites of the lobe
    int m_neuronCount;  // +0x9f
    int m_dendriteCount;// +0xa3
    Neuron** m_firing;  // +0xa7 the neurons that fired in the last update (room for every neuron)
    // how many entries of m_firing are valid
    int m_firingCount;  // +0xab
    // "perceptible": non-zero copies this lobe's outputs into the perception lobe 0; 2 also tags those
    // perception neurons with this lobe's number (see CBrain::Build / Update and Neuron::Rewire)
    int m_unknownAF;    // +0xaf 0..2 from the gene
    int m_lastRewired[2];  // +0xb3 per dendrite type: the neuron Update last rewired (99999: none)
    // [0] share of neurons firing (0..255), [1] [2] per dendrite type: a dead-dendrite level that chemistry can
    // read, [3]..[6] values set by chemical receptors that the SV rules read (operands 5..8)
    BYTE m_loci[7];     // +0xbb receptor / emitter loci (see CBrain::GetLocus)
    Lobe();             // 0x00427790
    ~Lobe();            // 0x00427840
    void Read(CGenome* genome, int index);  // 0x004278c0
    static void FitSize(int* width, int* height, int area);  // 0x00427880
    void CreateNeurons();                   // 0x00427a00 (neurons and dendrite counts from the genes)
    void Connect(int type, Lobe* source);   // 0x00429370 (wires the type-th dendrites to source's neurons)
    void UpdateInput(CBrain* brain, DWORD tick);  // 0x00429af0 (lobes 0 .. 5: threshold, leakage, no dendrites)
    void Update(CBrain* brain, DWORD tick);       // 0x00429c20 (lobes 6 ..: dendrite input and the SV rules)
};

// Plain English: the whole brain: the lobes, their construction from the genome, saving / loading, the tick
// update, and small helpers Creature uses to poke input neurons and the DDE tools use to inspect activity.
class CBrain : public CObject, public LocusOwner {  // 0xc2c bytes, vtable 0x004342c8 (LocusOwner: 0x004342c4), CRuntimeClass 0x0043a0c0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x004274e0
    static const CRuntimeClass classCBrain;          // 0x0043a0c0 (its _GetBaseClass, 0x00427550, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00427580

    // the lobes in genome order: original (generation 0) lobe genes first, then duplicated copies (see Build)
    Lobe m_lobes[16];   // +0x008
    // how many of m_lobes are in use
    int m_lobeCount;    // +0xc28

    CBrain();                              // 0x00427db0
    virtual ~CBrain();                     // 0x00427e80 (scalar deleting destructor 0x00427e60, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x00427f00, vtable +0x08
    virtual BYTE* GetLocus(int emitter, BYTE lobe, BYTE index);  // 0x00428f50 (LocusOwner, this = brain + 4)
    void AddNeuronState(int lobe, int neuron, BYTE amount);   // 0x00429530 (saturates at 255)
    void SetNeuronState(int lobe, int neuron, int value);     // 0x00429580 (clamped to 0..255)
    void SetNeuronOutput(int lobe, int neuron, BYTE value);   // 0x004295d0 (output and state)
    void SetNeuronStateAt(int x, int y, int value);           // 0x00429610 (the neuron at brain map x, y)
    void ClearActivity();                                     // 0x0042aa80
    void LearnFromInstinct();                                 // 0x0042ab20 (declared only)
    void Build(CGenome* genome);                              // 0x00429130 (lobes from the genome, then wiring)
    void ConnectLobes();                                      // 0x004292d0
    int Query(char* text, int what, int type);  // 0x004296e0 (3 characters per active neuron; returns the length + 1)
    void GetNeuronInfo(int lobe, int neuron, int type, char* text);  // 0x00429930
    void Update(DWORD tick);                    // 0x004299e0 (one brain tick)
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, CBrain*& pOb);  // 0x00427590 (IMPLEMENT_SERIAL)
VALIDATE_SIZE(SVRule, 10);
VALIDATE_SIZE(NeuronGene, 0xf);
VALIDATE_SIZE(DendriteGene, 0x3a);
VALIDATE_SIZE(Dendrite, 10);
VALIDATE_SIZE(Neuron, 0x10);
VALIDATE_SIZE(Lobe, 0xc2);
VALIDATE_OFFSET(Lobe, m_dendriteGenes, 0x23);
VALIDATE_OFFSET(Lobe, m_neurons, 0x97);
VALIDATE_OFFSET(Lobe, m_neuronCount, 0x9f);
VALIDATE_OFFSET(Lobe, m_loci, 0xbb);
VALIDATE_SIZE(CBrain, 0xc2c);
VALIDATE_OFFSET(CBrain, m_lobes, 8);
VALIDATE_OFFSET(CBrain, m_lobeCount, 0xc28);
