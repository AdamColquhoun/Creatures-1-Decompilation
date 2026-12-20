// ---- Overview (plain English) ----
// Message is one entry of the queue objects use to tell each other that something happened (activated, hit,
// picked up...). This file only holds its copy-assignment, used when messages are moved around the queues.
//
// Creatures.exe (Creatures 1) message (reconstruction): an entry of the message queues. Declaration: src/object.h.
#include <windows.h>
#include "object.h"

// RE_CLASS(Message)
// RE_HOOK(operator=, 0x00406ee0)

// Copies every field of another message (guarding against copying onto itself).
// 0x00406ee0
Message& Message::operator=(const Message& other)
{
    if (this != &other) {
        m_from = other.m_from;
        m_to = other.m_to;
        m_type = other.m_type;
        m_param1 = other.m_param1;
        m_param2 = other.m_param2;
        m_delay = other.m_delay;
    }
    return *this;
}
