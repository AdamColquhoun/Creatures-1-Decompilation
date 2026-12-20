// ---- Overview (plain English) ----
// Constructor of SoundSlot, one of the sound manager's 32 playing channels: starts out empty.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: SoundSlot, one of SoundManager's 32 playing slots (reconstruction).
// Declarations: src/soundmanager.h (the 32 constructor calls of SoundManager::SoundManager are compiler-generated).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(SoundSlot)
// RE_HOOK(SoundSlot, 0x00401100)

// An unused slot: no buffer, id 0 (= free), no fade.
// 0x00401100
SoundSlot::SoundSlot()
{
    buffer = NULL;
    id = 0;
    sample = NULL;
    fadeStep = 0;
    controlled = FALSE;
}
