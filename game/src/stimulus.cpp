// ---- Overview (plain English) ----
// A stimulus is "something happened to me" for a creature: it was patted, ate food, heard a word, got hit... Each
// carries the perception neuron it lights up, how much attention it draws, and up to four chemicals to inject (e.g.
// reward, pain, nutrients). Objects send them to nearby creatures, and they wait in a small ring-buffer queue
// (40 slots) until the creature handles them. This file holds the constructors, copying and the send helpers.
// Creatures.exe (Creatures 1) stimulus (reconstruction): a stimulus gene of a creature (Creature::m_stimuli) or a
// queued stimulus. Declaration: src/creature.h. The queue and the free functions are in src/messages.cpp.
#include <windows.h>
#include "object.h"
#include "creature.h"
#include "mapdata.h"

// RE_CLASS(Stimulus)
// RE_HOOK(Stimulus, 0x00407330)
// RE_HOOK(Stimulus, 0x00407340)
// RE_HOOK(Post, 0x004073b0)
// RE_HOOK(SendToCreaturesThatSee, 0x00407410)
// RE_HOOK(SendToCreaturesThatHear, 0x00407470)
// RE_HOOK(SendToCreaturesTouching, 0x004074d0)
// RE_HOOK(operator=, 0x00407590)

// Leaves all fields unset (used for arrays that are filled in later).
// 0x00407330
Stimulus::Stimulus()
{
}

// Fills in every field; used for the built-in default stimuli.
// 0x00407340
Stimulus::Stimulus(Object* from, Creature* to, BYTE significance, BYTE input, BYTE intensity, BYTE features,
                   BYTE chemical0, BYTE amount0, BYTE chemical1, BYTE amount1, BYTE chemical2, BYTE amount2,
                   BYTE chemical3, BYTE amount3)
{
    m_from = from;
    m_to = to;
    m_significance = significance;
    m_input = input;
    m_intensity = intensity;
    m_features = features;
    m_chemicals[0] = chemical0;
    m_chemicals[1] = chemical1;
    m_chemicals[2] = chemical2;
    m_chemicals[3] = chemical3;
    m_amounts[0] = amount0;
    m_amounts[1] = amount1;
    m_amounts[2] = amount2;
    m_amounts[3] = amount3;
}

// Queues a copy of this stimulus from 'from' to 'to'. Only creatures (class 4) receive stimuli. One slot is always
// left empty to tell a full queue from an empty one; when the queue is full the stimulus is silently dropped.
// Note that it also overwrites this object's own m_from / m_to.
// 0x004073b0
void Stimulus::Post(Object* from, Object* to)
{
    if (to == NULL || (to->m_classifier & 0xff000000) != 0x04000000)
        return;

    Stimulus* next = g_stimulusHead + 1;
    if (next >= g_stimulusQueue + 40)
        next = g_stimulusQueue;

    if (next == g_stimulusTail)
        return;

    m_from = from;
    m_to = (Creature*)to;
    *g_stimulusHead = *this;
    g_stimulusHead = next;
}

// Sends this stimulus to every other creature that can see 'from'.
// 0x00407410
void Stimulus::SendToCreaturesThatSee(Object* from)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (from != creature && creature->CanSee(from))
            Post(from, creature);
    }
}

// Sends this stimulus to every other creature that can hear 'from'.
// 0x00407470
void Stimulus::SendToCreaturesThatHear(Object* from)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (from != creature && creature->CanHear(from))
            Post(from, creature);
    }
}

// Sends this stimulus to every other creature touching 'from': its bounding rectangle overlaps from's, or (when
// from has attribute bit 8) the creature is being carried by from.
// 0x004074d0
void Stimulus::SendToCreaturesTouching(Object* from)
{
    RECT rect, other, overlap;
    from->GetRect(&rect);
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (from == creature)
            continue;
        if (!(from->m_attributes & 8) || creature->m_carrier != from) {
            creature->GetRect(&other);
            if (!IntersectRect(&overlap, &rect, &other))
                continue;
        }
        Post(from, creature);
    }
}

// Field-by-field copy (skipped for self-assignment).
// 0x00407590
Stimulus& Stimulus::operator=(const Stimulus& other)
{
    if (this != &other) {
        m_from = other.m_from;
        m_to = other.m_to;
        m_significance = other.m_significance;
        m_input = other.m_input;
        m_intensity = other.m_intensity;
        m_features = other.m_features;
        m_chemicals[0] = other.m_chemicals[0];
        m_chemicals[1] = other.m_chemicals[1];
        m_chemicals[2] = other.m_chemicals[2];
        m_chemicals[3] = other.m_chemicals[3];
        m_amounts[0] = other.m_amounts[0];
        m_amounts[1] = other.m_amounts[1];
        m_amounts[2] = other.m_amounts[2];
        m_amounts[3] = other.m_amounts[3];
    }
    return *this;
}
