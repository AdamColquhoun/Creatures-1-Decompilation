// ---- Overview (plain English) ----
// The norn's body chemistry. Every creature owns one CBiochemistry. Each tick it:
//   1. lets emitters turn body / brain states into chemicals (e.g. "I am hot" -> release a heat chemical),
//   2. lets receptors turn chemical levels into body / brain settings (e.g. lots of "sleepy" -> sleep drive up),
//   3. runs the chemical reactions (e.g. starch -> glucose),
//   4. lets every chemical decay at its own half-life.
// All of these are read from the creature's genome (biochemistry genes, type 1) by ReadGenes. A "locus" is just a
// byte somewhere in the brain (organ 0) or in the Creature object (organ 1) that receptors write and emitters read.
// Creatures.exe (Creatures 1) biochemistry (reconstruction): a creature's 256 chemicals, up to 128 receptors (a
// chemical drives a locus of an organ), 128 emitters (a locus emits a chemical) and 128 reactions, read from the
// biochemistry genes (type 1). Members are in src/biochemistry.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class Creature;
class CGenome;

#pragma pack(push, 1)
// One of the 256 chemicals in the bloodstream.
struct Chemical {           // 2 bytes
    // how much of it there is, 0..255
    BYTE m_concentration;   // +0
    BYTE m_halfLife;        // +1 the rate passed to Decay each tick
    Chemical();             // 0x00415360
};

// Chemical -> locus link: writes nominal +/- gain * (level - threshold) / 256 into a brain or body byte.
struct Receptor {           // 12 bytes: chemical m_chemical sets the locus *m_address
    BYTE m_organ;           // +0 0 brain, 1 creature
    // brain: lobe number; creature: a group of loci (see Creature::GetLocus)
    BYTE m_tissue;          // +1
    // which byte inside that lobe / group
    BYTE m_locus;           // +2
    BYTE m_chemical;        // +3 0 = none
    // the chemical level below which there is no signal
    BYTE m_threshold;       // +4
    BYTE m_nominal;         // +5 the locus value with no signal
    // signal strength: output change = gain * (level - threshold) / 256
    BYTE m_gain;            // +6
    BYTE m_flags;           // +7 1 inverted (subtract from m_nominal), 2 digital (full gain above the threshold)
    BYTE* m_address;        // +8 the locus byte (GetLocusAddress)
    Receptor();             // 0x00415320
};

// Locus -> chemical link: adds gain * (locus - threshold) / 256 of a chemical every m_rate ticks.
struct Emitter {            // 12 bytes: the locus *m_address emits chemical m_chemical
    BYTE m_organ;           // +0 0 brain, 1 creature
    // brain lobe or creature locus group
    BYTE m_tissue;          // +1
    // which byte inside it
    BYTE m_locus;           // +2
    BYTE m_chemical;        // +3 0 = none
    // locus value that must be exceeded before anything is emitted
    BYTE m_threshold;       // +4
    BYTE m_rate;            // +5 emits on ticks that are a multiple of m_rate
    // how much is emitted (digital: exactly this much)
    BYTE m_gain;            // +6
    BYTE m_flags;           // +7 1 clear the locus after emitting, 2 digital, 4 inverted input (0xff - locus)
    BYTE* m_address;        // +8 the locus byte (GetLocusAddress)
    Emitter();              // 0x00415340
};

// One chemical reaction from a gene. The counts are like the numbers in a chemical equation (1..16 from genes).
struct Reaction {           // 9 bytes: m_count1 * m_reactant1 + m_count2 * m_reactant2 -> m_count3 * m_product1 + m_count4 * m_product2
    BYTE m_count1;          // +0
    BYTE m_reactant1;       // +1 0 = none
    BYTE m_count2;          // +2
    BYTE m_reactant2;       // +3
    BYTE m_rate;            // +4 the Decay rate of the reacting amount
    BYTE m_count3;          // +5
    BYTE m_product1;        // +6
    BYTE m_count4;          // +7
    BYTE m_product2;        // +8
    Reaction();             // 0x004154c0 (empty)
};

// The whole chemistry of one creature (see the overview at the top of this file).
class CBiochemistry : public CObject {  // 0x1294 bytes, vtable 0x00433cf8, CRuntimeClass 0x00439468
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00415250
    static const CRuntimeClass classCBiochemistry;   // 0x00439468 (its _GetBaseClass, 0x004152c0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x004152f0

    // the creature whose body this is (used to find the loci)
    Creature* m_owner;              // +0x0004
    Chemical m_chemicals[256];      // +0x0008, indexed by chemical id
    Receptor m_receptors[128];      // +0x0208
    Emitter m_emitters[128];        // +0x0808
    Reaction m_reactions[128];      // +0x0e08
    // used entries of m_receptors
    int m_receptorCount;            // +0x1288
    // used entries of m_emitters
    int m_emitterCount;             // +0x128c
    // used entries of m_reactions
    int m_reactionCount;            // +0x1290

    CBiochemistry();                                                     // 0x00415370
    virtual void Serialize(CArchive& ar);                                // 0x004154d0, vtable +0x08
    void ReadGenes(CGenome* genome);                                     // 0x00415c00
    BYTE* GetLocusAddress(int emitter, BYTE organ, BYTE tissue, BYTE locus);  // 0x00416060
    void Update(DWORD tick);                                             // 0x004160c0
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, CBiochemistry*& pOb);  // 0x00415300 (IMPLEMENT_SERIAL)
VALIDATE_SIZE(Chemical, 2);
VALIDATE_SIZE(Reaction, 9);
VALIDATE_OFFSET(CBiochemistry, m_owner, 0x04);
VALIDATE_OFFSET(CBiochemistry, m_chemicals, 0x08);
VALIDATE_OFFSET(CBiochemistry, m_receptors, 0x208);
VALIDATE_OFFSET(CBiochemistry, m_emitters, 0x808);
VALIDATE_OFFSET(CBiochemistry, m_reactions, 0xe08);
VALIDATE_OFFSET(CBiochemistry, m_receptorCount, 0x1288);
VALIDATE_OFFSET(CBiochemistry, m_reactionCount, 0x1290);
VALIDATE_SIZE(CBiochemistry, 0x1294);
