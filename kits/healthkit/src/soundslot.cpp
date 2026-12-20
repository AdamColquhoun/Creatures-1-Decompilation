// ---- Overview (plain English) ----
// Constructor of SoundSlot, one of the sound player's 32 play slots (soundmanager.h).
//
// HealthKit.exe (Creatures 1 applet "Health Kit"), queues 4 / 5 (Sound A / Sound B; queue groups 3-5 prep, 2026-12-12): ported from
// applets/ownerskit src/soundslot.cpp (its queues 3 / 4 scaffold, archive/refinstall-g3/src-scaffold) (read-only), every address
// re-keyed by the five segment deltas (Owner's Kit 0x00407630..0x0040793f -> 0x00408bc0 (+0x1590), 0x00407940..0x0040822f ->
// 0x00408f00 (+0x15c0), OwnersKit.exe 0x00408230..OwnersKit.exe 0x004082cf -> 0x00409810 (+0x15e0), 0x004082d0..OwnersKit.exe 0x004087af -> 0x00409900 (+0x1630),
// 0x004087b0..OwnersKit.exe 0x0040883f -> 0x00409eb0 (+0x1700)) and the data map (vtables OwnersKit.exe 0x0040eee0 / OwnersKit.exe 0x0040eef8 / 0x0040ef10 -> 0x00412cc0 /
// 0x00412cd8 / 0x00412cf0, CObject's 0x0040e1c0 -> 0x00412070, s_soundPath 0x004124c0 -> 0x00416478, g_soundManager 0x00412614 ->
// 0x00416274, DSOUND #1 0x0040cf5c -> 0x004107e0, CObject inline copies -> CDIBPal's file's 0x00401390..0x004013d0), checked against
// both programs' bytes by archive/match/verify_ported_g3_5.py (archive/logs/verify-ported-g3-5.log: all 24 members identical,
// masked). Health Kit adds the NEW members IsEnabled 0x004097f0, Mute 0x004098b0, Unmute 0x004098e0, SetLevels 0x00409de0, IsFinished
// 0x00409e40 (queue 5); none in this file. Owner's Kit's header follows (its addresses re-keyed).
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sound manager (reconstruction; queues 3 / 4 scaffold, ticks 3-4 prep 2026-12-06): ported from applets/breederskit
// src/soundslot.cpp / refs/sound/soundslot_ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: SoundSlot, one of SoundManager's 32 playing slots (reconstruction).
// Declarations: src/soundmanager.h (the 32 constructor calls of SoundManager::SoundManager are compiler-generated).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(SoundSlot)
// RE_HOOK(SoundSlot, 0x00408cc0)

// Constructor: the slot starts empty.
// 0x00408cc0
SoundSlot::SoundSlot()
{
    buffer = NULL;      // +0x00
    id = 0;             // +0x04
    sample = NULL;      // +0x10
    fadeStep = 0;       // +0x0c
    controlled = FALSE; // +0x08
}
