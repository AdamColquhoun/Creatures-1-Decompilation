// ---- Overview (plain English) ----
// SoundSlot: one of SoundManager's 32 playing channels. The constructor just marks it empty.
// Injector.exe (Creatures 1 applet "Object Injector") sound manager: SoundSlot, one of SoundManager's 32 playing slots (reconstruction).
// Declarations: src/soundmanager.h (the 32 constructor calls of SoundManager::SoundManager are compiler-generated).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(SoundSlot)
// RE_HOOK(SoundSlot, 0x00406840)

// Constructor: empty slot (no buffer, not in use, no fade, no sample).
// 0x00406840
SoundSlot::SoundSlot()
{
    buffer = NULL;      // +0x00
    id = 0;             // +0x04
    sample = NULL;      // +0x10
    fadeStep = 0;       // +0x0c
    controlled = FALSE; // +0x08
}
