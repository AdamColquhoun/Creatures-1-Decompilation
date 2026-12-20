// ---- Overview (plain English) ----
// An emitter is the opposite of a receptor: it reads a byte of the brain or the body (a "locus", such as "is asleep"
// or "is too hot") and releases a chemical into the bloodstream in proportion. This file only holds its constructor;
// CBiochemistry::Update does the work.
// Creatures.exe (Creatures 1) biochemistry: the Emitter element of CBiochemistry (reconstruction). Declaration: src/biochemistry.h.
#include <windows.h>
#include "biochemistry.h"

// RE_CLASS(Emitter)
// RE_HOOK(Emitter, 0x00415340)

// Starts an emitter that emits no chemical (0) and points at no locus yet.
// 0x00415340
Emitter::Emitter()
{
    m_flags = 0;
    m_rate = 0;
    m_threshold = 0;
    m_chemical = 0;
    m_gain = 0;
    m_address = NULL;
}
