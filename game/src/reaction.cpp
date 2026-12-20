// ---- Overview (plain English) ----
// A reaction is one line of the norn's chemistry set, built from a gene, e.g. "1 glucose + 1 oxygen -> 1 energy".
// This file only holds its (empty) constructor; CBiochemistry::Update in biochemistry.cpp runs the reactions.
// Creatures.exe (Creatures 1) biochemistry: the Reaction element of CBiochemistry (reconstruction). Declaration: src/biochemistry.h.
#include <windows.h>
#include "biochemistry.h"

// RE_CLASS(Reaction)
// RE_HOOK(Reaction, 0x004154c0)

// Does nothing: the fields stay uninitialised until ReadGenes or Serialize fills them in.
// 0x004154c0
Reaction::Reaction()
{
}
