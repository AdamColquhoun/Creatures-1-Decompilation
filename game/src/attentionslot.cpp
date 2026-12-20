// ---- Overview (plain English) ----
// A norn keeps one "attention slot" for each of the 40 object categories (food, toys, other creatures...). The slot
// remembers the last object of that category the norn noticed, where it was, how intense the stimulus was and
// which input neuron it fed, so the brain can attend to "the ball" or "the carrot" as a category. This file only
// holds the constructor, which marks the slot as empty.
// Creatures.exe (Creatures 1) attention slot (reconstruction): what a creature knows about one object category
// (Creature +0x836 [40]). Declaration: src/creature.h. Its constructor sits in Creature's unit (0x00424e40).
#include <windows.h>
#include "creature.h"

// RE_CLASS(AttentionSlot)
// RE_HOOK(AttentionSlot, 0x00424e40)

// Starts a slot empty: no object, no intensity, position unknown (-1), never met, no input neuron (0xff),
// and assumed to be within earshot.
// 0x00424e40
AttentionSlot::AttentionSlot()
{
    m_object = NULL;
    m_intensity = 0;
    m_y = -1;
    m_x = -1;
    m_met = 0;
    m_input = 0xff;
    m_inEarshot = 1;
}

