// ---- Overview (plain English) ----
// Every brain lobe is described by one "brain lobe" gene in the norn's genome. Part of that gene describes the
// neurons of the lobe: how high a neuron's state must be before it fires (threshold), how fast its state drifts back
// to rest (leakage), the rest value, how strongly dendrite input is scaled (input gain), the little program
// ("SV rule") that computes the neuron's new state each tick, and some flags. This file reads that part from the
// genome. Lobe::Read (lobe.cpp) calls it; Lobe::UpdateInput / Lobe::Update use the values every brain tick.
// Creatures.exe (Creatures 1) brain: the neuron part of a lobe gene (reconstruction). Declaration: src/brain.h.
#include <windows.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(NeuronGene)
// RE_HOOK(Read, 0x004275e0)

// Reads the neuron settings of a lobe gene from the genome, one byte each (clamped to 0..255), plus the
// 8-opcode state rule. The order here is the order of the bytes in the gene.
// 0x004275e0
void NeuronGene::Read(CGenome* genome)
{
    m_threshold = (BYTE)genome->ReadClamped(0, 255);
    m_leakage = (BYTE)genome->ReadClamped(0, 255);
    m_restState = (BYTE)genome->ReadClamped(0, 255);
    m_inputGain = (BYTE)genome->ReadClamped(0, 255);
    m_rule.Read(genome);
    m_flags = (BYTE)genome->ReadClamped(0, 255);  // bit 0: winner-takes-all (only the strongest neuron keeps its output)
}
