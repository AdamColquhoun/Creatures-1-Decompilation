// ---- Overview (plain English) ----
// A receptor lets a chemical control a body or brain setting: e.g. a high level of a "tiredness" chemical pushes up
// the creature's drive to sleep. It watches one chemical and writes a byte (a "locus") somewhere in the brain or the
// creature. This file only holds its constructor; CBiochemistry::Update does the work.
// Creatures.exe (Creatures 1) biochemistry: the Receptor element of CBiochemistry (reconstruction). Declaration: src/biochemistry.h.
#include <windows.h>
#include "biochemistry.h"

// RE_CLASS(Receptor)
// RE_HOOK(Receptor, 0x00415320)

// Starts a receptor that watches no chemical (0) and points at no locus yet.
// 0x00415320
Receptor::Receptor()
{
    m_flags = 0;
    m_nominal = 0;
    m_threshold = 0;
    m_chemical = 0;
    m_gain = 0;
    m_address = NULL;
}
