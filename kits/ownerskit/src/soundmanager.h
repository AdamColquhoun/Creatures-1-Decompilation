// ---- Overview (plain English) ----
// The kit's sound player, a thin layer over DirectSound shared by all the Creatures 1 kits. Sounds
// are named by four letters (the Owner's Kit only uses "kito", its looping background music) and
// loaded from "Sounds\<name>.wav" in the Creatures folder. Loaded sounds are kept in a cache of a
// fixed size (64 KB here), dropping the least recently used ones that are not playing. Up to 32
// sounds can play at once, each in a "slot"; playing a sound that is already playing makes a
// duplicate buffer. Update(), meant to be called regularly, starts delayed sounds, applies fade-outs
// and frees slots whose sound has finished.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sound manager (queues 3 / 4, ticks 3-4 prep 2026-12-06): Creatures 1's DirectSound
// wrapper, the same source as Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Hatchery's copies. Ported from applets/breederskit
// src/soundmanager.h (read-only, its FINAL version), every address re-keyed by archive/match/rekey_sound_g3.py and checked against this
// exe's bytes by archive/match/verify_ported_g3.py (archive/logs/verify-ported-g3.log: all 24 members and the 17 library functions of
// the span 0x00407630..0x0040883f byte-identical to Breeder's Kit's 0x00401000..0x0040220f modulo relocations / call targets, one delta
// +0x6630; archive/logs/pair-sound-a-g3.log, pair-sound-b-g4.log). Unlike Breeder's Kit's, the file sits mid-program (after CWeightFont,
// before CItem) and its CObject inline copies (Serialize 0x00402290, operator delete 0x004022a0, AssertValid 0x004022b0, Dump 0x004022c0,
// ~CObject 0x00402320) are at the end of COwnerSheet's file (queue 15). No speech voice, no Mute / Unmute / SetLevels / IsFinished.
// It plays sounds in 32 slots (handles); volume -10000..0 and pan -10000..10000 (DirectSound). Sounds are 4-character ids
// (the bytes of the DWORD in memory order, e.g. 0x6f74696b = "kito") read from Sounds\<id>.wav and kept in a cache of
// DirectSound buffers (Sample) up to m_cacheSize bytes, the least recently used sample that is not playing being dropped
// first. PlayOrQueue can delay a sound by a number of Update calls (QueuedSound). The app (vt_0040f150) creates it (InitInstance
// 0x0040a0d0: if (g_soundManager == NULL) new SoundManager; SetCacheSize(64); Play("kito" 0x6f74696b, &m_music (+0xd0), -1000, 0, TRUE)),
// plays "kito" again (PlayMusic 0x0040a2c0), stops it (StopMusic 0x0040a290) and stops / deletes it (ExitInstance 0x0040a460);
// CPropSheet::OnTimer 0x00406130 calls Update. g_soundManager is 0x00412614 (11 users, verify-ported-g3.log; Breeder's Kit's header said
// 0x0041204c, a stale Injector-era address with no user in BreedersKit.exe, whose real one is 0x004122f8). Members:
// src/soundmanager.cpp (SoundManager), src/sample.cpp (Sample), src/soundslot.cpp (SoundSlot).
// ORIGINAL BUG: StartSlot searches `while (m_slots[i].id != 0 && i < 32)`, reading m_slots[32].id (= m_initialised, +0x294) before the bound test when
// every slot is busy (unreachable while m_playing counts the slots correctly); RemoveSample tests `index > GetSize()`, so index ==
// GetSize() reads the element past the end (no caller passes it).
// ORIGINAL QUIRK: ~Sample frees m_buffer with a plain operator delete, not Release (DeleteSample has released and cleared it before);
// LoadSample leaks the new buffer when Lock fails and copies its CreateSoundBuffer error text into an unused local; StartSlot reads
// sample->m_buffer before its m_initialised test, and marks the slot (controlled / fadeStep) and returns its index even when Play fails;
// PlayOrQueue's new QueuedSound is not NULL-tested; DeleteSample only stops the finished duplicates of the sample; MakeRoom's final
// `if (full) return 2;` is dead code; Stop does not test whether the slot is in use.
#pragma once
#include "mfc_app.h"
#include "mfc_min.h"
#include "layout_check.h"
#include <dsound.h>

// One loaded sound (a .wav file in a DirectSound buffer) in the cache.
class Sample : public CObject {  // 0x18 bytes, vtable 0x0040eee0 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x00407630
    virtual ~Sample();  // 0x004076c0 (scalar deleting destructor 0x004076a0, vtable +0x04)
};
VALIDATE_SIZE(Sample, 0x18);

// A sound waiting to be played after a number of Update calls.
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x0040ef10: a sound PlayOrQueue delays (constructor inline in
public:                               // PlayOrQueue; the destructor is implicit: scalar deleting destructor 0x004086c0)
    DWORD m_id;    // +0x04
    int m_delay;   // +0x08 Update calls left
    int m_volume;  // +0x0c
    int m_pan;     // +0x10
};
VALIDATE_SIZE(QueuedSound, 0x14);

// One of the 32 playing channels.
struct SoundSlot {  // 0x14 bytes
    IDirectSoundBuffer* buffer;  // +0x00 the sample's buffer, or a duplicate of it (sample set)
    int id;                      // +0x04 nonzero while the slot is in use (SoundManager::m_nextId)
    BOOL controlled;             // +0x08 started by Play (the caller keeps the handle and frees it with Stop)
    int fadeStep;                // +0x0c added to the volume every Update (Stop with fade)
    Sample* sample;              // +0x10 the sample whose buffer was duplicated (NULL: the slot plays the sample's own buffer)
    SoundSlot();  // 0x00407730
};
VALIDATE_SIZE(SoundSlot, 0x14);

// The sound player; see the overview above. g_soundManager below is the single instance.
class SoundManager : public CObject {  // 0x2d0 bytes, vtable 0x0040eef8 (not DYNAMIC: GetRuntimeClass is CObject's)
public:
    IDirectSound* m_directSound;    // +0x004
    IDirectSoundBuffer* m_primary;  // +0x008
    int m_playing;                  // +0x00c the slots in use
    SoundSlot m_slots[32];          // +0x010
    int m_nextId;                   // +0x290
    BOOL m_initialised;             // +0x294 DirectSound is set up (else every call does nothing)
    CObArray m_queue;               // +0x298 QueuedSound*
    BOOL m_muted;                   // +0x2ac (only cleared: no Mute in the applets' copy)
    int m_cacheSize;                // +0x2b0 bytes
    int m_cacheUsed;                // +0x2b4 bytes
    int m_clock;                    // +0x2b8 the cache clock
    CObArray m_samples;             // +0x2bc Sample*
    static char s_soundPath[16];    // 0x004124c0 "Sounds\####.wav": SoundPath writes the id over the ####

    SoundManager();                                                      // 0x00407750 DirectSoundCreate, the primary buffer
    virtual ~SoundManager();                                             // 0x00407940 (scalar deleting destructor 0x00407920, vtable +0x04)
    char* SoundPath(DWORD id);                                           // 0x004079f0 s_soundPath with the id (this unused)
    Sample* LoadSample(DWORD id);                                        // 0x00407a10 Sounds\<id>.wav into a new buffer (NULL on failure)
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);       // 0x00407ec0 the slot, or -1
    void StopAll();                                                      // 0x00407fd0 clears the queue, stops every slot
    void ClearQueue();                                                   // 0x00408000
    void UpdateQueue();                                                  // 0x00408050
    void Update();                                                       // 0x004080b0 every animation tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                             // 0x00408150
    void DeleteSample(Sample* sample);                                   // 0x004081b0
    void SetCacheSize(int kilobytes);                                    // 0x00408230 flushes the sample cache, then kilobytes * 1024
    int FlushCache();                                                    // 0x00408260
    int RemoveSample(int index);                                         // 0x004082d0
    int MakeRoom(int bytes);                                             // 0x00408320 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                        // 0x00408420 the size of Sounds\<id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                         // 0x004084c0 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                               // 0x00408570
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);           // 0x004085a0 a one-off sound (now when delay is 0)
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);  // 0x00408730 0 when it plays (*handle = its slot)
    int Stop(int handle, BOOL fade);                                     // 0x004087b0
};
VALIDATE_SIZE(SoundManager, 0x2d0);
VALIDATE_OFFSET(SoundManager, m_nextId, 0x290);
VALIDATE_OFFSET(SoundManager, m_queue, 0x298);
VALIDATE_OFFSET(SoundManager, m_muted, 0x2ac);
VALIDATE_OFFSET(SoundManager, m_samples, 0x2bc);
extern SoundManager* g_soundManager;  // 0x00412614 (created by the app's InitInstance 0x0040a0d0, deleted by ExitInstance 0x0040a460)
