// ---- Overview (plain English) ----
// Each brain lobe gene holds two dendrite descriptions, one per dendrite "type" (a neuron can have two kinds of
// input connections, e.g. one kind from the perception lobe and another from a different lobe). Each description
// says which lobe the dendrites connect to, how many dendrites each neuron gets, how spread out they are, the
// starting weight and strength ranges, how the dendrites migrate (re-grow) when they die, the rates at which the
// weights relax and strengthen, and four SV rules (tiny programs) for strength gain, strength loss, susceptibility
// and reinforcement. This file reads one such description from the genome; Lobe::Read calls it twice.
// Creatures.exe (Creatures 1) brain: the dendrite parts of a lobe gene (reconstruction). Declaration: src/brain.h.
#include <windows.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(DendriteGene)
// RE_HOOK(Read, 0x00427650)
// RE_HOOK(DendriteGene, 0x00427830)

// Reads one dendrite description from the genome in gene byte order. Each "max" value is clamped so it can never be
// below its "min", which keeps the random ranges used later (Dendrite::Init, Lobe::CreateNeurons) valid.
// 0x00427650
void DendriteGene::Read(CGenome* genome)
{
    m_sourceLobe = genome->ReadClamped(0, 255);  // later reduced modulo the number of lobes (CBrain::Build)
    m_minCount = (BYTE)genome->ReadClamped(0, 255);
    m_maxCount = (BYTE)genome->ReadClamped(m_minCount, 255);
    m_spread = (BYTE)genome->ReadClamped(0, 3);   // count per neuron: 0 flat, 1 bunched mid-range, 2 mostly near min, 3 mostly near max (see CreateNeurons)
    m_fanout = (BYTE)genome->ReadClamped(0, 8);   // how far (in source neurons) the extra dendrites may stray from the first
    m_minLTW = (BYTE)genome->ReadClamped(0, 255);
    m_maxLTW = (BYTE)genome->ReadClamped(m_minLTW, 255);
    m_minStrength = (BYTE)genome->ReadClamped(0, 255);
    m_maxStrength = (BYTE)genome->ReadClamped(m_minStrength, 255);
    m_migration = (BYTE)genome->ReadClamped(0, 2);  // 0 none, 1 dead dendrites re-grow towards firing neurons, 2 whole neuron rewired
    m_relaxSusceptibility = (BYTE)genome->ReadClamped(0, 255);
    m_relaxSTW = (BYTE)genome->ReadClamped(0, 255);
    m_LTWGainRate = (BYTE)genome->ReadClamped(0, 255);  // LTW steps 1 towards STW every this many ticks (0: never)
    m_strengthGain = (BYTE)genome->ReadClamped(0, 255);  // the strength gain rule runs every this many ticks (0: never)
    m_strengthGainRule.Read(genome);
    m_strengthLoss = (BYTE)genome->ReadClamped(0, 255);  // the strength loss rule runs every this many ticks (0: never)
    m_strengthLossRule.Read(genome);
    m_susceptibilityRule.Read(genome);
    m_reinforcementRule.Read(genome);
}

// Empty constructor (the members are filled by Read or by the save-file loader).
// 0x00427830
DendriteGene::DendriteGene()
{
}
