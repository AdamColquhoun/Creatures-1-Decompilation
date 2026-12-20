// ---- Overview (plain English) ----
// A dendrite is one input connection of a neuron: it links the neuron to a "source" neuron in another lobe (or the
// same lobe). It carries a short-term weight (STW, what is learnt right now), a long-term weight (LTW, what the STW
// slowly relaxes back to), a "strength" (how alive the connection is: 0 means dead and ready to be reconnected) and
// a "susceptibility" (how ready it is to be reinforced by reward/punishment). This file only holds the set-up code;
// the per-tick learning maths is in Lobe::Update (lobe.cpp).
// Creatures.exe (Creatures 1) brain: dendrites (reconstruction). Declaration: src/brain.h.
#include <windows.h>
#include "brain.h"

// RE_CLASS(Dendrite)
// RE_HOOK(Dendrite, 0x00427d10)
// RE_HOOK(Init, 0x00427d20)

// Does nothing: dendrites are created in bulk as raw memory and filled in later by Init / the save-file loader.
// REVIEW-BUG R-GB-01: nothing here (nor in Init) sets m_susceptibility, so a freshly built brain starts with
// leftover heap values in every dendrite's susceptibility until CBrain::ClearActivity runs (only instinct
// processing calls it). Those random values can trigger early learning in the first ticks of a new norn's life.
// 0x00427d10
Dendrite::Dendrite()
{
}

// (Re)connects this dendrite to the neuron `source` and gives it fresh random weights: STW = LTW = a random value
// in the gene's LTW range, strength = a random value in the gene's strength range. Used when the brain is first
// wired and when a dead dendrite is re-grown or a neuron is rewired.
// REVIEW-QUIRK R-GB-02: m_x / m_y (the source neuron's column / row) are not updated here, so after a dendrite is
// re-grown or rewired (Neuron::GrowDendrite / Rewire) they still name the old source. They are only saved and
// loaded, never used for the brain's maths, so the stale values are harmless apart from any tool that displays them.
// 0x00427d20
void Dendrite::Init(Neuron* source, Lobe* sourceLobe, Lobe* lobe, int type)
{
    m_source = source;
    // rand() % (max - min + 1) picks uniformly in min..max (the gene reader guarantees max >= min)
    BYTE w = lobe->m_dendriteGenes[type].m_minLTW + rand() % (lobe->m_dendriteGenes[type].m_maxLTW - lobe->m_dendriteGenes[type].m_minLTW + 1);
    m_LTW = w;
    m_STW = w;
    m_strength = lobe->m_dendriteGenes[type].m_minStrength + rand() % (lobe->m_dendriteGenes[type].m_maxStrength - lobe->m_dendriteGenes[type].m_minStrength + 1);
}
