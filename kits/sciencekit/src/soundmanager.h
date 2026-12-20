// ---- Overview (plain English) ----
// The kit's sound system, a wrapper around DirectSound (the Windows 95 sound
// API). Sounds are named by four letters, like the game's ("kits" is the
// Science Kit's theme tune) and loaded from Sounds\<name>.wav in the game
// folder. Loaded sounds are cached up to a size limit; when the cache is full
// the least recently used sound that is not playing is thrown out. Up to 32
// sounds can play at once ("slots"). A sound can loop, fade out, or be
// queued to start a few ticks later. Update must be called regularly (the
// main window's 90 ms timer does it) to clean up finished sounds and do fades.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") sound manager (queues 3 / 4, Sound A / Sound B; queue 3 prepared in the queue
// groups 1-3 prep 2026-12-13, queue 4 by its own prep): Creatures 1's DirectSound wrapper, the same source as Health Kit's / Owner's
// Kit's / Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Hatchery's copies, with exactly Owner's Kit's 24 members (none of
// Health Kit's five extras IsEnabled / Mute / Unmute / SetLevels / IsFinished). Ported from applets/healthkit src/soundmanager.h
// (read-only, there from applets/ownerskit's FINAL version), every address re-keyed (Health Kit 0x00408bc0..0x00408ecf -> 0x00401ec0,
// HealthKit.exe 0x00408f00..0x0040966f -> 0x004021d0, 0x00409670..0x004097ef -> 0x00402940, 0x00409810..HealthKit.exe 0x004098af -> 0x00402ac0,
// 0x00409900..HealthKit.exe 0x00409ddf -> 0x00402b60, 0x00409eb0..0x00409f3f -> 0x00403040; vtables 0x00412cc0 / 0x00412cd8 / 0x00412cf0 ->
// 0x00412310 / 0x00412328 / 0x00412340, s_soundPath 0x00416478 -> 0x004160c8, g_soundManager 0x00416274 -> 0x00416450) and checked
// against this exe's bytes by archive/match/verify_ported_g1_3.py (archive/logs/verify-ported-g1-3.log: Sound A's 11 members and 12
// library functions identical, masked; its segments also cover Sound B's 13 members, identical too). The file 0x00401ec0..0x004030cf
// sits right after CWeightFont's file (queue 7) and before ParseNumber's (0x004030d0); its CObject inline copies are ~CObject
// 0x00401d10 (end of CWeightFont's file) and Serialize 0x00401aa0 / operator delete 0x00401ab0 / AssertValid 0x00401ac0 / Dump
// 0x00401ad0 (end of CScannerPage's file, queue 16). No speech voice. Health Kit's `vector constructor iterator' (its 0x00408ed0)
// is not in this program.
// It plays sounds in 32 slots (handles); volume -10000..0 and pan -10000..10000 (DirectSound). Sounds are 4-character ids
// (the bytes of the DWORD in memory order, e.g. 0x6874696b = "kith") read from Sounds\<id>.wav and kept in a cache of
// DirectSound buffers (Sample) up to m_cacheSize bytes, the least recently used sample that is not playing being dropped
// first. PlayOrQueue can delay a sound by a number of Update calls (QueuedSound). The app's InitInstance 0x00409450 creates it;
// StopMusic 0x00409610 / PlayMusic 0x00409640 / ExitInstance 0x004097f0 use it; CPropSheet::OnTimer 0x0040b840 calls Update.
// g_soundManager is 0x00416450 (11 users, verify-ported-g1-3.log). Members: src/soundmanager.cpp (SoundManager), src/sample.cpp
// (Sample), src/soundslot.cpp (SoundSlot).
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

// One .wav file loaded into a DirectSound buffer, kept in the cache.
class Sample : public CObject {  // 0x18 bytes, vtable 0x00412310 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x00401ec0
    virtual ~Sample();  // 0x00401f50 (scalar deleting destructor 0x00401f30, vtable +0x04)
};
VALIDATE_SIZE(Sample, 0x18);

// A one-off sound waiting to be played after a delay (in Update calls).
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x00412340: a sound PlayOrQueue delays (constructor inline in
public:                               // PlayOrQueue; the destructor is implicit: scalar deleting destructor 0x00402f50)
    DWORD m_id;    // +0x04
    int m_delay;   // +0x08 Update calls left
    int m_volume;  // +0x0c
    int m_pan;     // +0x10
};
VALIDATE_SIZE(QueuedSound, 0x14);

// One of the 32 "currently playing" places. If the sample's buffer is already
// playing, a duplicate buffer is made so the same sound can overlap itself.
struct SoundSlot {  // 0x14 bytes
    IDirectSoundBuffer* buffer;  // +0x00 the sample's buffer, or a duplicate of it (sample set)
    int id;                      // +0x04 nonzero while the slot is in use (SoundManager::m_nextId)
    BOOL controlled;             // +0x08 started by Play (the caller keeps the handle and frees it with Stop)
    int fadeStep;                // +0x0c added to the volume every Update (Stop with fade)
    Sample* sample;              // +0x10 the sample whose buffer was duplicated (NULL: the slot plays the sample's own buffer)
    SoundSlot();  // 0x00401fc0
};
VALIDATE_SIZE(SoundSlot, 0x14);

// The sound system; one global instance, g_soundManager.
class SoundManager : public CObject {  // 0x2d0 bytes, vtable 0x00412328 (not DYNAMIC: GetRuntimeClass is CObject's)
public:
    // The DirectSound object.
    IDirectSound* m_directSound;    // +0x004
    // The primary (mixing) buffer, used only to set the output format.
    IDirectSoundBuffer* m_primary;  // +0x008
    int m_playing;                  // +0x00c the slots in use
    SoundSlot m_slots[32];          // +0x010
    // Counter for slot ids (so a slot in use always has a nonzero id).
    int m_nextId;                   // +0x290
    BOOL m_initialised;             // +0x294 DirectSound is set up (else every call does nothing)
    CObArray m_queue;               // +0x298 QueuedSound*
    BOOL m_muted;                   // +0x2ac (only cleared: no Mute in this copy, as in Owner's Kit's)
    int m_cacheSize;                // +0x2b0 bytes
    // Size of the sound cache limit in bytes.
    int m_cacheUsed;                // +0x2b4 bytes
    // Bytes of sound data currently in the cache.
    int m_clock;                    // +0x2b8 the cache clock
    // All cached samples.
    CObArray m_samples;             // +0x2bc Sample*
    static char s_soundPath[16];    // 0x004160c8 "Sounds\####.wav": SoundPath writes the id over the ####

    SoundManager();                                                      // 0x00401fe0 DirectSoundCreate, the primary buffer
    virtual ~SoundManager();                                             // 0x004021d0 (scalar deleting destructor 0x004021b0, vtable +0x04)
    char* SoundPath(DWORD id);                                           // 0x00402280 s_soundPath with the id (this unused)
    Sample* LoadSample(DWORD id);                                        // 0x004022a0 Sounds\<id>.wav into a new buffer (NULL on failure)
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);       // 0x00402750 the slot, or -1
    void StopAll();                                                      // 0x00402860 clears the queue, stops every slot
    void ClearQueue();                                                   // 0x00402890
    void UpdateQueue();                                                  // 0x004028e0
    void Update();                                                       // 0x00402940 every animation tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                             // 0x004029e0
    void DeleteSample(Sample* sample);                                   // 0x00402a40
    void SetCacheSize(int kilobytes);                                    // 0x00402ac0 flushes the sample cache, then kilobytes * 1024
    int FlushCache();                                                    // 0x00402af0
    int RemoveSample(int index);                                         // 0x00402b60
    int MakeRoom(int bytes);                                             // 0x00402bb0 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                        // 0x00402cb0 the size of Sounds\<id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                         // 0x00402d50 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                               // 0x00402e00
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);           // 0x00402e30 a one-off sound (now when delay is 0)
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);  // 0x00402fc0 0 when it plays (*handle = its slot)
    int Stop(int handle, BOOL fade);                                     // 0x00403040
};
VALIDATE_SIZE(SoundManager, 0x2d0);
VALIDATE_OFFSET(SoundManager, m_nextId, 0x290);
VALIDATE_OFFSET(SoundManager, m_queue, 0x298);
VALIDATE_OFFSET(SoundManager, m_muted, 0x2ac);
VALIDATE_OFFSET(SoundManager, m_samples, 0x2bc);
extern SoundManager* g_soundManager;  // 0x00416450 (created by the app's InitInstance 0x00409450, deleted by ExitInstance 0x004097f0)
