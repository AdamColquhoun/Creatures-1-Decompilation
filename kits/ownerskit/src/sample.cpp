// ---- Overview (plain English) ----
// Sample: one sound effect or piece of music loaded into a DirectSound buffer and kept in the
// sound manager's cache (see soundmanager.h). This file holds only its constructor and destructor.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sound manager (reconstruction; queues 3 / 4 scaffold, ticks 3-4 prep 2026-12-06): ported from applets/breederskit
// src/sample.cpp / refs/sound/sample_ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x004076a0, the inline CObject constructor
// (CObject vtable 0x0040e1c0 store) and destructor (0x00402320 through the EH funclets 0x00407693 (constructor) / 0x0040771e
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x00407630)
// RE_HOOK(~Sample, 0x004076c0)

// An empty cache entry: no sound, no buffer.
// 0x00407630
Sample::Sample()
{
    // CObject base (vptr +0x00) and the Sample vtable store are compiler-generated.
    m_id = 0;        // +0x04
    m_size = 0;      // +0x0c
    m_lastUsed = 0;  // +0x08
    m_useCount = 0;  // +0x10
    m_buffer = NULL; // +0x14
}

// Frees the sound's buffer when the cache entry is thrown away.
// 0x004076c0
Sample::~Sample()
{
    if (m_buffer != NULL) {
        delete m_buffer;
    }
}
