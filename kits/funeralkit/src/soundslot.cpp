// ---- Overview (plain English) ----
// One of the sound manager's 32 playing positions; this file only holds its constructor.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") sound manager: SoundSlot, one of SoundManager's 32 playing slots (reconstruction).
// Declarations: src/soundmanager.h (the 32 constructor calls of SoundManager::SoundManager are compiler-generated).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(SoundSlot)
// RE_HOOK(SoundSlot, 0x0040b6e0)

// Constructor: an empty, unused slot.
// 0x0040b6e0
SoundSlot::SoundSlot()
{
    buffer = NULL;
    id = 0;
    sample = NULL;
    fadeStep = 0;
    controlled = FALSE;
}
