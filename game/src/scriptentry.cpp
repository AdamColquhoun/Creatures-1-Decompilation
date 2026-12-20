// ---- Overview (plain English) ----
// The global script dictionary: up to 600 event scripts (see macro.cpp), each with its classifier and text.
//
// Creatures.exe (Creatures 1) CAOS macro: the script dictionary entries (reconstruction). Declaration: src/macro.h.
// Compiler-generated, not reconstructed as source: 0x00416530 / 0x00416540 the construction of g_scripts.
#include <windows.h>
#include "macro.h"

// RE_CLASS(ScriptEntry)
// RE_HOOK(ScriptEntry, 0x00416560)

ScriptEntry g_scripts[600];  // 0x0043c8a8

// An empty dictionary slot: no text, id 0.
// 0x00416560
ScriptEntry::ScriptEntry()
{
    text = NULL;
    id = 0;
}
