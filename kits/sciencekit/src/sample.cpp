// ---- Overview (plain English) ----
// Sample: one sound file loaded into a DirectSound buffer, as kept in the
// sound manager's cache (see soundmanager.h).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit"), queues 3 / 4 (Sound A / Sound B; queue 3 in the queue groups 1-3 prep,
// 2026-12-13): ported from applets/healthkit refs/sound/sample_ref.cpp (read-only; there from applets/ownerskit's), every address
// re-keyed by Health Kit -> Science Kit segment deltas and data map of archive/match/verify_ported_g1_3.py (Health Kit
// HealthKit.exe 0x00408bc0..0x00408ecf -> 0x00401ec0, HealthKit.exe 0x00408f00..0x0040966f -> 0x004021d0, 0x00409670..0x004097ef -> 0x00402940,
// 0x00409810..HealthKit.exe 0x004098af -> 0x00402ac0, 0x00409900..HealthKit.exe 0x00409ddf -> 0x00402b60, 0x00409eb0..0x00409f3f -> 0x00403040; vtables
// 0x00412cc0 / 0x00412cd8 / 0x00412cf0 -> 0x00412310 / 0x00412328 / 0x00412340, CObject's 0x00412070 -> 0x004122c8, s_soundPath
// 0x00416478 -> 0x004160c8, g_soundManager 0x00416274 -> 0x00416450, DSOUND #1 0x004107e0 -> 0x004109a4, CObject inline copies ->
// 0x00401d10 (CWeightFont's file) / 0x00401aa0..0x00401ad0 (CScannerPage's file)), checked against this exe's bytes
// (archive/logs/verify-ported-g1-3.log: all members identical, masked). Health Kit's extra members are not in this program; none was in this file. Owner's Kit's header follows (its addresses re-keyed).
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") reference bodies (queues 3 / 4 prep, 2026-12-06): copied from applets/breederskit
// refs/sound/sample_ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00401f30, the inline CObject constructor
// (CObject vtable 0x004122c8 store) and destructor (0x00401d10 through the EH funclets 0x00401f23 (constructor) / 0x00401fae
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x00401ec0)
// RE_HOOK(~Sample, 0x00401f50)

// Constructor: empty sample with no buffer.
// 0x00401ec0
Sample::Sample()
{
    m_id = 0;
    m_size = 0;
    m_lastUsed = 0;
    m_useCount = 0;
    m_buffer = NULL;
}

// Destructor: frees the buffer object if still present. (A COM object should
// be Released, not deleted; the header's ORIGINAL QUIRK note covers this.
// DeleteSample always releases and clears it first, so this never runs with a
// buffer.)
// 0x00401f50
Sample::~Sample()
{
    if (m_buffer != NULL)
        delete m_buffer;
}
