// ---- Overview (plain English) ----
// Constructor and destructor of Sample, one cached .wav file of the sound player (soundmanager.h).
//
// HealthKit.exe (Creatures 1 applet "Health Kit"), queues 4 / 5 (Sound A / Sound B; queue groups 3-5 prep, 2026-12-12): ported from
// applets/ownerskit src/sample.cpp (its queues 3 / 4 scaffold, archive/refinstall-g3/src-scaffold) (read-only), every address
// re-keyed by the five segment deltas (Owner's Kit 0x00407630..0x0040793f -> 0x00408bc0 (+0x1590), 0x00407940..0x0040822f ->
// 0x00408f00 (+0x15c0), OwnersKit.exe 0x00408230..OwnersKit.exe 0x004082cf -> 0x00409810 (+0x15e0), 0x004082d0..OwnersKit.exe 0x004087af -> 0x00409900 (+0x1630),
// 0x004087b0..OwnersKit.exe 0x0040883f -> 0x00409eb0 (+0x1700)) and the data map (vtables OwnersKit.exe 0x0040eee0 / OwnersKit.exe 0x0040eef8 / 0x0040ef10 -> 0x00412cc0 /
// 0x00412cd8 / 0x00412cf0, CObject's 0x0040e1c0 -> 0x00412070, s_soundPath 0x004124c0 -> 0x00416478, g_soundManager 0x00412614 ->
// 0x00416274, DSOUND #1 0x0040cf5c -> 0x004107e0, CObject inline copies -> CDIBPal's file's 0x00401390..0x004013d0), checked against
// both programs' bytes by archive/match/verify_ported_g3_5.py (archive/logs/verify-ported-g3-5.log: all 24 members identical,
// masked). Health Kit adds the NEW members IsEnabled 0x004097f0, Mute 0x004098b0, Unmute 0x004098e0, SetLevels 0x00409de0, IsFinished
// 0x00409e40 (queue 5); none in this file. Owner's Kit's header follows (its addresses re-keyed).
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sound manager (reconstruction; queues 3 / 4 scaffold, ticks 3-4 prep 2026-12-06): ported from applets/breederskit
// src/sample.cpp / refs/sound/sample_ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00408c30, the inline CObject constructor
// (CObject vtable 0x00412070 store) and destructor (0x00401390 through the EH funclets 0x00408c23 (constructor) / 0x00408cae
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x00408bc0)
// RE_HOOK(~Sample, 0x00408c50)

// Constructor: an empty sample.
// 0x00408bc0
Sample::Sample()
{
    m_id = 0;
    m_size = 0;
    m_lastUsed = 0;
    m_useCount = 0;
    m_buffer = NULL;
}

// Destructor: frees the buffer pointer (see the ORIGINAL QUIRK note in soundmanager.h).
// 0x00408c50
Sample::~Sample()
{
    if (m_buffer != NULL)
        delete m_buffer;
}
