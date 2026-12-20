// ---- Overview (plain English) ----
// The message and stimulus queues. Objects never call each other's reactions directly: they post a Message
// ("creature X activated you") into a queue, and once per tick the game pops every message and hands it to
// its target's HandleMessage. Immediate messages go into a 40-slot ring buffer; messages with a delay wait
// in a separate 40-slot table until their due tick. Stimuli (the sensations that teach creatures and change
// their chemistry) have their own 40-slot ring. When an object is deleted, Purge... removes every queued
// entry that mentions it. The helper functions at the end send a message or stimulus to all creatures that
// can see, hear or touch an object.
//
// Creatures.exe (Creatures 1) message and stimulus queues (reconstruction): the message ring and the delayed messages,
// the stimulus ring, and the functions that queue, pop and purge them. Declarations: src/object.h, src/creature.h.
// Free functions only (Message::operator= is in src/message.cpp, the Stimulus members in src/stimulus.cpp).
// Compiler-generated, not source: 0x00407300 / 0x00407310 the construction of g_stimulusQueue (a vector constructor
// loop calling Stimulus() 40 times).
#include <windows.h>
#include "object.h"
#include "creature.h"
#include "mapdata.h"

extern unsigned int g_tickCount;  // 0x004391b4 (src/sfcdoc.cpp)

// RE_HOOK(PostObjectMessage, 0x00406f20)
// RE_HOOK(PopMessage, 0x00407020)
// RE_HOOK(PurgeMessages, 0x004070d0)
// RE_HOOK(PostMessageToCreatures, 0x004071a0)
// RE_HOOK(PostMessageToCreaturesInEarshot, 0x00407200)
// RE_HOOK(PostMessageToTouchingCreatures, 0x00407260)
// RE_HOOK(PopStimulus, 0x00407560)
// RE_HOOK(PurgeStimuli, 0x00407600)
// RE_HOOK(StimulateCreature, 0x00407680)
// RE_HOOK(StimulateCreaturesThatSee, 0x004076c0)
// RE_HOOK(StimulateCreaturesThatHear, 0x00407720)
// RE_HOOK(StimulateCreaturesTouching, 0x00407780)

// Queue state: head = where the next message is written, tail = the oldest unread one; head == tail means the
// ring is empty, so it holds at most 39 messages. A delayed slot with m_delay 0 is free.
int g_delayedMessageCount = 0;                // 0x00438de8
Message* g_messageHead = g_messages;          // 0x00438dec
Message* g_messageTail = g_messages;          // 0x00438df0
Stimulus* g_stimulusHead = g_stimulusQueue;   // 0x00438df4
Stimulus* g_stimulusTail = g_stimulusQueue;   // 0x00438df8
Message g_messages[40];                       // 0x0043b3c8
Message g_delayedMessages[40];                // 0x0043b788
Stimulus g_stimulusQueue[40];                 // 0x0043bb48

// Queues a message from one object to another. With no delay it goes into the ring (dropped silently if the
// ring is full); otherwise into a free delayed slot, due at tick g_tickCount + delay (dropped if all 40 are
// in use). The ring entries' m_delay field is not set (it is never read for them).
// 0x00406f20
void PostObjectMessage(Object* from, Object* to, int type, int param1, int param2, int delay)
{
    if (to == NULL)
        return;
    if (delay == 0) {
        Message* next = g_messageHead + 1;
        if (next >= g_messages + 40)
            next = g_messages;
        if (next == g_messageTail)
            return;
        g_messageHead->m_from = from;
        g_messageHead->m_to = to;
        g_messageHead->m_type = type;
        g_messageHead->m_param1 = param1;
        g_messageHead->m_param2 = param2;
        g_messageHead = next;
    } else {
        if (g_delayedMessageCount == 40)
            return;
        int i;
        for (i = 0; i < 40; i++) {
            if (g_delayedMessages[i].m_delay == 0)
                break;
        }
        if (i == 40)
            return;
        g_delayedMessages[i].m_from = from;
        g_delayedMessages[i].m_to = to;
        g_delayedMessages[i].m_type = type;
        g_delayedMessages[i].m_param1 = param1;
        g_delayedMessages[i].m_param2 = param2;
        g_delayedMessages[i].m_delay = g_tickCount + delay;
        g_delayedMessageCount++;
    }
}

// Returns the next message to deliver: the oldest in the ring, or else the first delayed message whose time has
// come (scanning the slots in order, not by due time). NULL when there is nothing to deliver now.
// 0x00407020
Message* PopMessage()
{
    if (g_messageHead != g_messageTail) {
        Message* message = g_messageTail;
        g_messageTail++;
        if (g_messageTail >= g_messages + 40)
            g_messageTail = g_messages;
        return message;
    }
    if (g_delayedMessageCount == 0)
        return NULL;
    int left = g_delayedMessageCount;
    BOOL found = FALSE;
    int i = 0;
    // "left" stops the scan once every occupied slot has been seen.
    while (i < 40 && left > 0 && !found) {
        if (g_delayedMessages[i].m_delay != 0) {
            left--;
            if ((unsigned int)g_delayedMessages[i].m_delay <= g_tickCount) {
                found = TRUE;
                continue;
            }
        }
        i++;
    }
    if (!found)
        return NULL;
    // REVIEW-QUIRK R-GC-59: the slot is marked free before the caller has handled the message it returns, so a
    // delayed message posted while handling it (creatures post delayed speech messages) can reuse the same slot
    // and overwrite the message still being processed.
    g_delayedMessageCount--;
    g_delayedMessages[i].m_delay = 0;
    return &g_delayedMessages[i];
}

// Removes every queued message sent by or to the given object, so no message is delivered to, or names, it
// after it is gone. Its only caller is Creature::Kill: other objects, and the world switch (SFCDoc::
// DeleteContents), leave their messages queued (QUIRK-7). The ring is compacted in place, walking from the
// newest message back to the oldest and sliding the kept ones towards the head.
// 0x004070d0
void PurgeMessages(Object* object)
{
    if (g_messageHead != g_messageTail) {
        Message* from = g_messageHead - 1;
        if (from < g_messages)
            from = g_messages + 39;
        Message* to = from;
        BOOL more = TRUE;
        do {
            if (from == g_messageTail)
                more = FALSE;
            if (from->m_to != object && from->m_from != object) {
                if (to < g_messages)
                    to = g_messages + 39;
                *to-- = *from;
            }
            from--;
            if (from < g_messages)
                from = g_messages + 39;
        } while (more);
        // REVIEW-BUG R-GC-60: when the head is at slot 0 (it has just wrapped round) and every queued message is
        // removed, "to" is still slot 39, so the tail becomes one past the end of the ring (g_messages + 40, which
        // is g_delayedMessages[0]). The next PopMessage then delivers that bogus entry as a message, with whatever
        // target it holds (possibly NULL or a deleted object), before wrapping. PurgeStimuli has the same flaw.
        g_messageTail = to + 1;
    }
    if (g_delayedMessageCount > 0) {
        for (int i = 0; i < 40; i++) {
            if (g_delayedMessages[i].m_delay != 0 &&
                (g_delayedMessages[i].m_to == object || g_delayedMessages[i].m_from == object)) {
                g_delayedMessages[i].m_delay = 0;
                g_delayedMessageCount--;
            }
        }
    }
}

// Sends a message to every creature (other than the sender) that can see the sender.
// 0x004071a0
void PostMessageToCreatures(Object* from, int type, int param1, int param2, int delay)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (from != creature && creature->CanSee(from))
            PostObjectMessage(from, creature, type, param1, param2, delay);
    }
}

// Sends a message to every creature (other than the sender) that can hear the sender.
// 0x00407200
void PostMessageToCreaturesInEarshot(Object* from, int type, int param1, int param2, int delay)
{
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (from != creature && creature->CanHear(from))
            PostObjectMessage(from, creature, type, param1, param2, delay);
    }
}

// Sends a message to every creature touching the sender (rectangles overlap), and, if the sender is a container
// (attribute 8), to every creature it is carrying.
// 0x00407260
void PostMessageToTouchingCreatures(Object* from, int type, int param1, int param2, int delay)
{
    RECT rect, other, overlap;
    from->GetRect(&rect);
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (from == creature)
            continue;
        if (!(from->m_attributes & 8) || creature->m_carrier != from) {
            creature->GetRect(&other);
            // REVIEW-QUIRK R-GC-61: plain IntersectRect does not know that the world wraps round, unlike
            // WorldRectsOverlap used elsewhere, so creatures on the other side of the left / right seam are missed.
            if (!IntersectRect(&overlap, &rect, &other))
                continue;
        }
        PostObjectMessage(from, creature, type, param1, param2, delay);
    }
}

// Returns the oldest queued stimulus, or NULL if there is none.
// 0x00407560
Stimulus* PopStimulus()
{
    if (g_stimulusHead == g_stimulusTail) {
        return NULL;
    }
    Stimulus* stimulus = g_stimulusTail;
    g_stimulusTail++;
    if (g_stimulusTail >= g_stimulusQueue + 40) {
        g_stimulusTail = g_stimulusQueue;
    }
    return stimulus;
}

// Removes every queued stimulus sent by or to the given object (same compaction as PurgeMessages, and the same
// flaw, R-GC-60).
// 0x00407600
void PurgeStimuli(Object* object)
{
    if (g_stimulusHead == g_stimulusTail)
        return;
    Stimulus* from = g_stimulusHead - 1;
    if (from < g_stimulusQueue)
        from = g_stimulusQueue + 39;
    Stimulus* to = from;
    BOOL more = TRUE;
    do {
        if (from == g_stimulusTail)
            more = FALSE;
        if ((Object*)from->m_to != object && from->m_from != object) {
            if (to < g_stimulusQueue)
                to = g_stimulusQueue + 39;
            *to-- = *from;
        }
        from--;
        if (from < g_stimulusQueue)
            from = g_stimulusQueue + 39;
    } while (more);
    g_stimulusTail = to + 1;
}

// Gives one creature stimulus number `stimulus` (from its genome's list of 36 stimulus reactions) caused by the
// object. Ignored if the target is not a creature.
// 0x00407680
void StimulateCreature(Object* object, Object* creature, int stimulus)
{
    // REVIEW-BUG R-GC-62: only the upper bound is checked (a negative number from a script indexes before
    // m_stimuli), and creature is used without a NULL check (e.g. SND# WRIT with a 0 object, or a message whose
    // sender is NULL).
    if (stimulus < 36 && (creature->m_classifier & 0xff000000) == 0x04000000) {
        ((Creature*)creature)->m_stimuli[stimulus].Post(object, creature);
    }
}

// Gives the stimulus to every creature that can see the object.
// 0x004076c0
void StimulateCreaturesThatSee(Object* object, int stimulus)
{
    if (stimulus >= 36)
        return;
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (creature->CanSee(object))
            creature->m_stimuli[stimulus].Post(object, creature);
    }
}

// Gives the stimulus to every creature that can hear the object.
// 0x00407720
void StimulateCreaturesThatHear(Object* object, int stimulus)
{
    if (stimulus >= 36)
        return;
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (creature->CanHear(object))
            creature->m_stimuli[stimulus].Post(object, creature);
    }
}

// Gives the stimulus to every creature touching the object.
// 0x00407780
void StimulateCreaturesTouching(Object* object, int stimulus)
{
    if (stimulus >= 36)
        return;
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* creature = (Creature*)g_creatures[i];
        if (creature->IsTouchingCreature(object))
            creature->m_stimuli[stimulus].Post(object, creature);
    }
}
