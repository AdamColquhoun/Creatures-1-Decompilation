// ---- Overview (plain English) ----
// A neuron is one cell of a brain lobe. Its state and output are computed in Lobe::UpdateInput / Lobe::Update; this
// file holds the neuron's own helpers for "dendrite migration", the way the Creatures brain grows new connections
// while the norn lives: a dead dendrite (strength 0) can be re-attached to a source neuron that is firing right now
// (GrowDendrite), or all dendrites of a neuron can be moved at once to a new set of firing neurons (Rewire). This
// is how the big concept lobe comes to have neurons that stand for combinations of things the norn has experienced.
// Creatures.exe (Creatures 1) brain: neurons (reconstruction). Declaration: src/brain.h.
#include <windows.h>
#include "brain.h"

// RE_CLASS(Neuron)
// RE_HOOK(Neuron, 0x00427cf0)
// RE_HOOK(GrowDendrite, 0x0042a6b0)
// RE_HOOK(Rewire, 0x0042a7a0)
// RE_HOOK(DendriteKey, 0x0042aa40)

// Starts a neuron with no dendrites and both flags clear.
// REVIEW-BUG R-GB-03: m_state and m_output are not set here (and the array is allocated as raw memory in
// Lobe::CreateNeurons), so a newly built brain starts with heap garbage as neuron activity until
// CBrain::ClearActivity runs, which only instinct processing does. The first brain ticks of a newborn can fire
// random neurons. (Loading a saved creature is fine: both values are read from the file.)
// 0x00427cf0
Neuron::Neuron()
{
    m_dendrites[1] = NULL;
    m_dendrites[0] = NULL;
    m_dendriteCount[1] = 0;
    m_dendriteCount[0] = 0;
    m_unknownF = 0;
    m_unknownE = 0;
}

// Dendrite migration type 1, called for a neuron that is firing: if one of its dendrites of this type is dead
// (strength 0), pick a random firing neuron of the source lobe and re-attach the dead dendrite to it, unless this
// neuron is already connected to that one. Each successful re-growth lowers the lobe's dead-dendrite level
// (m_loci[type + 1]) by one.
// 0x0042a6b0
void Neuron::GrowDendrite(CBrain* brain, Lobe* lobe, int type)
{
    Lobe* sourceLobe = &brain->m_lobes[lobe->m_dendriteGenes[type].m_sourceLobe];
    if (m_output != 0)
    {
        int firingCount = sourceLobe->m_firingCount;
        if (firingCount != 0)
        {
            // find the first dead dendrite; i == count afterwards means none is dead
            int i = 0;
            Dendrite* dead = m_dendrites[type];
            BYTE count = m_dendriteCount[type];
            if (count != 0)
            {
                do
                {
                    if (dead->m_strength == 0)
                        break;
                    i++;
                    dead++;
                } while (i < (int)(UINT)count);
            }
            if (i < (int)(UINT)count)
            {
                // r % firingCount picks one firing source neuron; give up if any dendrite already listens to it
                int r = rand();
                Dendrite* d = m_dendrites[type];
                int j = 0;
                if (m_dendriteCount[type] != 0)
                {
                    do
                    {
                        if (d->m_source == sourceLobe->m_firing[r % firingCount])
                            return;
                        j++;
                        d++;
                    } while (j < (int)(UINT)m_dendriteCount[type]);
                }
                dead->Init(sourceLobe->m_firing[r % firingCount], sourceLobe, lobe, type);
                if (lobe->m_loci[type + 1] != 0)
                    lobe->m_loci[type + 1] = lobe->m_loci[type + 1] - 1;
            }
        }
    }
}

// Dendrite migration type 2: tries to move all of this neuron's dendrites of one type to a fresh group of source
// neurons that are firing right now, so the neuron comes to represent "this combination of things happening
// together". It shuffles the source lobe's firing list, then slides a window of `count` neurons along it and
// accepts the first window that (a) has no two neurons copied from the same "perceptible 2" lobe and (b) gives a
// combination no other firing neuron of this lobe already has. If no window works, the old sources are restored.
// 0x0042a7a0
void Neuron::Rewire(CBrain* brain, Lobe* lobe, int type)
{
    // the old sources, so they can be put back if no new group is found (count is a BYTE, so 256 is always enough)
    Neuron* saved[256];
    Lobe* sourceLobe = &brain->m_lobes[lobe->m_dendriteGenes[type].m_sourceLobe];
    int firingCount = sourceLobe->m_firingCount;
    int count = m_dendriteCount[type];

    // not enough firing source neurons to give every dendrite a different one
    if (count > firingCount)
        return;

    Dendrite* dendrite = m_dendrites[type];
    if (count != 0)
    {
        int n = count;
        Neuron** out = saved;
        do
        {
            *out = dendrite->m_source;
            dendrite++;
            n--;
            out++;
        } while (n != 0);
    }

    // shuffle the source lobe's firing list in place (a simple swap-with-random shuffle; slightly biased, harmless).
    // Note this reorders the source lobe's own list, which other neurons of this tick will then see.
    int i = 0;
    if (0 < firingCount)
    {
        do
        {
            int r = rand() % sourceLobe->m_firingCount;
            Neuron* tmp = sourceLobe->m_firing[i];
            sourceLobe->m_firing[i] = sourceLobe->m_firing[r];
            sourceLobe->m_firing[r] = tmp;
            i++;
        } while (i < sourceLobe->m_firingCount);
    }

    // try each window firing[start .. start + count - 1] of the shuffled list
    int start = 0;
    if (-1 < sourceLobe->m_firingCount - count)
    {
        do
        {
            // reject the window if two of its neurons carry the same non-zero group tag (j = 9999 marks a rejection)
            int j = 0;
            if (count != 0)
            {
                do
                {
                    BYTE group = sourceLobe->m_firing[start + j]->m_unknownF;
                    if (group != 0)
                    {
                        int k = j + 1;
                        if (k < count)
                        {
                            do
                            {
                                if (sourceLobe->m_firing[start + k]->m_unknownF == group)
                                {
                                    j = 9999;
                                    break;
                                }
                                k++;
                            } while (k < count);
                        }
                    }
                    j++;
                } while (j < count);
            }

            if (j < 9999)
            {
                if (count != 0)
                {
                    int n = count;
                    Dendrite* d = m_dendrites[type];
                    int idx = start;
                    do
                    {
                        d->Init(sourceLobe->m_firing[idx], sourceLobe, lobe, type);
                        n--;
                        d++;
                        idx++;
                    } while (n != 0);
                }

                // is there already a firing neuron in this lobe wired to exactly the same sources? If not, accept.
                // REVIEW-BUG R-GB-04: the search runs over lobe->m_firing, which still lists this neuron itself if it fired this
                // tick (Lobe::Update adds a neuron to the list before it processes its dendrites, and does not take it out when a
                // dendrite dies). In that case the neuron always matches its own new key, every window is rejected, and the rewire
                // fails and wipes the neuron's dendrites (see below). The rewire can only succeed for a neuron that did not fire.
                int k = 0;
                DWORD key = DendriteKey(type);
                if (0 < lobe->m_firingCount)
                {
                    do
                    {
                        if (lobe->m_firing[k]->m_dendriteCount[type] == count &&
                            key == lobe->m_firing[k]->DendriteKey(type))
                            break;
                        k++;
                    } while (k < lobe->m_firingCount);
                }

                // unique: keep the new wiring and lower the lobe's dead-dendrite level
                if (lobe->m_firingCount <= k)
                {
                    if (lobe->m_loci[type + 1] == 0)
                        return;
                    lobe->m_loci[type + 1] = lobe->m_loci[type + 1] - 1;
                    return;
                }
            }
            start++;
        } while (start <= sourceLobe->m_firingCount - count);
    }

    // no acceptable window: put the old sources back
    // REVIEW-QUIRK R-GB-05: the restore also sets STW, LTW and strength to 0 for every dendrite of this type, live
    // ones included, so a failed rewire kills all of the neuron's connections of this type (and everything they had
    // learnt), not just the dead ones that triggered it. The failed windows had also already overwritten the weights.
    if (count != 0)
    {
        Neuron** in = saved;
        Dendrite* d = m_dendrites[type];
        int n = count;
        do
        {
            d->m_source = *in;
            in++;
            n--;
            d->m_STW = 0;
            d->m_LTW = 0;
            d->m_strength = 0;
            d++;
        } while (n != 0);
    }
}

// A quick fingerprint of which neurons this neuron's dendrites of one type listen to: the sum of the source
// addresses in the high 16 bits and the low 16 bits of their product. Used by Rewire to spot two neurons wired to
// the same set of sources (order does not matter).
// REVIEW-QUIRK R-GB-06: it is only a hash of memory addresses, so two different sets can share a key; Rewire then
// wrongly treats a new combination as a duplicate and tries the next window. Rare and harmless.
// 0x0042aa40
DWORD Neuron::DendriteKey(int type)
{
    int sum = 0;
    DWORD product = 1;
    Dendrite* d = m_dendrites[type];
    if (m_dendriteCount[type] != 0) {
        UINT n = (UINT)m_dendriteCount[type];
        do {
            DWORD a = (DWORD)(DWORD_PTR)d->m_source;
            d++;
            sum += a;
            product = a * product;
            n--;
        } while (n != 0);
    }
    return (sum << 16) | (product & 0xffff);
}
