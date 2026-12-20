// ---- Overview (plain English) ----
// SoundSlot: one of the sound manager's 32 "currently playing" channels (see soundmanager.h).
// This file holds only its constructor, which marks the slot as free.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sound manager (reconstruction; queues 3 / 4 scaffold, ticks 3-4 prep 2026-12-06): ported from applets/breederskit
// src/soundslot.cpp / refs/sound/soundslot_ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: SoundSlot, one of SoundManager's 32 playing slots (reconstruction).
// Declarations: src/soundmanager.h (the 32 constructor calls of SoundManager::SoundManager are compiler-generated).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(SoundSlot)
// RE_HOOK(SoundSlot, 0x00407730)

// A free slot: nothing playing, no fade, not under a caller's control.
// 0x00407730
SoundSlot::SoundSlot()
{
    buffer = NULL;      // +0x00
    id = 0;             // +0x04
    sample = NULL;      // +0x10
    fadeStep = 0;       // +0x0c
    controlled = FALSE; // +0x08 (BOOL, 4 bytes)
}
