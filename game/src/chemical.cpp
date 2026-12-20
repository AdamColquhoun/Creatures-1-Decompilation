// ---- Overview (plain English) ----
// A norn's body holds 256 numbered chemicals (hunger, pain, sex hormones, toxins, ...). Each one is just a
// concentration byte (0..255) plus a decay rate. This file is only the tiny constructor of that element; the
// chemistry itself runs in biochemistry.cpp.
// Creatures.exe (Creatures 1) biochemistry: the Chemical element of CBiochemistry (reconstruction). Declaration: src/biochemistry.h.
#include <windows.h>
#include "biochemistry.h"

// RE_CLASS(Chemical)
// RE_HOOK(Chemical, 0x00415360)

// Starts a chemical empty: no concentration and decay rate 0.
// 0x00415360
Chemical::Chemical()
{
    m_concentration = 0;
    m_halfLife = 0;
}
