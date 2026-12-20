// ---- Overview (plain English) ----
// One of the sound player's 32 playing channels.
// ScoreKit.exe (Creatures 1 applet) sound manager: SoundSlot, one of SoundManager's 32 playing slots (reconstruction).
// Declarations: src/soundmanager.h (the 32 constructor calls of SoundManager::SoundManager are compiler-generated).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(SoundSlot)
// RE_HOOK(SoundSlot, 0x00405b50)

// Constructor: an empty, unused channel.
// 0x00405b50
SoundSlot::SoundSlot()
{
    buffer = NULL;
    id = 0;
    sample = NULL;
    fadeStep = 0;
    controlled = FALSE;
}
