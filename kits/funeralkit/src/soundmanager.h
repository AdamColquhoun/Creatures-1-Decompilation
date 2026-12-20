// ---- Overview (plain English) ----
// A small DirectSound player shared by the game and the kits. Sounds are .wav files named by four letters
// ("Sounds\kitf.wav"); each loaded file becomes a DirectSound buffer (Sample) kept in a size-limited cache.
// Up to 32 sounds play at once, each in a "slot"; a sound already playing is duplicated so it can overlap
// itself. The Funeral Kit only uses it for its looping background music.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") sound manager: the same source as Injector's, Score Kit's and Hatchery's copies of
// Creatures 1's DirectSound wrapper (ported from applets/injector src/soundmanager.h, re-keyed by archive/match/rekey_g1_4.py; applets/
// scorekit / applets/hatchery src/soundmanager.h, creatures1 src/soundmanager.h; identical layout, all 24 members byte-identical to
// Injector's modulo addresses, archive/logs/pair-sound.log) at g_soundManager, without the
// speech voice and without Mute / Unmute / SetLevels / IsFinished.
// It plays sounds in 32 slots (handles); volume -10000..0 and pan -10000..10000 (DirectSound). Sounds are 4-character ids
// (the bytes of the DWORD in memory order, e.g. 0x6674696b = "kitf") read from Sounds\<id>.wav and kept in a cache of
// DirectSound buffers (Sample) up to m_cacheSize bytes, the least recently used sample that is not playing being dropped
// first. PlayOrQueue can delay a sound by a number of Update calls (QueuedSound). The app (vt_0040ec10) creates it (InitInstance
// 0x00406c10: new, SetCacheSize(64), Play("kitf" 0x6674696b, &handle, -1000, 0, looping)), plays "kitf" again (0x00406e10; Injector
// played "kito" at start-up and "kith" there),
// stops it (0x00406de0) and deletes it (ExitInstance 0x00406fb0); CPropSheet::OnTimer 0x00404410 calls Update. Members:
// src/soundmanager.cpp (SoundManager), src/sample.cpp (Sample), src/soundslot.cpp (SoundSlot).
#pragma once
#include "mfc_app.h"
#include "mfc_min.h"
#include "layout_check.h"
#include <dsound.h>

// One .wav file loaded into a DirectSound buffer and kept in the cache.
class Sample : public CObject {  // 0x18 bytes, vtable 0x0040f1b0 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x0040b5e0
    virtual ~Sample();  // 0x0040b670 (scalar deleting destructor 0x0040b650, vtable +0x04)
};
VALIDATE_SIZE(Sample, 0x18);

// A sound waiting to be played after a delay (counted in Update calls).
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x0040f1e0: a sound PlayOrQueue delays (constructor inline in
public:                               // PlayOrQueue; the destructor is implicit: scalar deleting destructor 0x0040c670)
    DWORD m_id;    // +0x04
    int m_delay;   // +0x08 Update calls left
    int m_volume;  // +0x0c
    int m_pan;     // +0x10
};
VALIDATE_SIZE(QueuedSound, 0x14);

// One of the 32 playing positions.
struct SoundSlot {  // 0x14 bytes
    IDirectSoundBuffer* buffer;  // +0x00 the sample's buffer, or a duplicate of it (sample set)
    int id;                      // +0x04 nonzero while the slot is in use (SoundManager::m_nextId)
    BOOL controlled;             // +0x08 started by Play (the caller keeps the handle and frees it with Stop)
    int fadeStep;                // +0x0c added to the volume every Update (Stop with fade)
    Sample* sample;              // +0x10 the sample whose buffer was duplicated (NULL: the slot plays the sample's own buffer)
    SoundSlot();  // 0x0040b6e0
};
VALIDATE_SIZE(SoundSlot, 0x14);

// The player itself (one global instance, g_soundManager).
class SoundManager : public CObject {  // 0x2d0 bytes, vtable 0x0040f1c8 (not DYNAMIC: GetRuntimeClass is CObject's)
public:
    // m_directSound / m_primary: the DirectSound device and its primary (mixing) buffer.
    IDirectSound* m_directSound;    // +0x004
    IDirectSoundBuffer* m_primary;  // +0x008
    // m_playing: number of slots in use; m_slots: the 32 playing positions.
    int m_playing;                  // +0x00c the slots in use
    SoundSlot m_slots[32];          // +0x010
    // m_nextId: counter that gives each started sound a nonzero id.
    int m_nextId;                   // +0x290
    // m_initialised: DirectSound works; m_queue: delayed sounds.
    BOOL m_initialised;             // +0x294 DirectSound is set up (else every call does nothing)
    CObArray m_queue;               // +0x298 QueuedSound*
    // m_muted, m_cacheSize / m_cacheUsed (bytes), m_clock (for least-recently-used), m_samples (the cache).
    BOOL m_muted;                   // +0x2ac (only cleared: no Mute in the applets' copy)
    int m_cacheSize;                // +0x2b0 bytes
    int m_cacheUsed;                // +0x2b4 bytes
    int m_clock;                    // +0x2b8 the cache clock
    CObArray m_samples;             // +0x2bc Sample*
    static char s_soundPath[16];    // 0x004115d8 "Sounds\####.wav": SoundPath writes the id over the ####

    SoundManager();                                                      // 0x0040b700 DirectSoundCreate, the primary buffer
    virtual ~SoundManager();                                             // 0x0040b8f0 (scalar deleting destructor 0x0040b8d0, vtable +0x04)
    char* SoundPath(DWORD id);                                           // 0x0040b9a0 s_soundPath with the id (this unused)
    Sample* LoadSample(DWORD id);                                        // 0x0040b9c0 Sounds\<id>.wav into a new buffer (NULL on failure)
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);       // 0x0040be70 the slot, or -1
    void StopAll();                                                      // 0x0040bf80 clears the queue, stops every slot
    void ClearQueue();                                                   // 0x0040bfb0
    void UpdateQueue();                                                  // 0x0040c000
    void Update();                                                       // 0x0040c060 every animation tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                             // 0x0040c100
    void DeleteSample(Sample* sample);                                   // 0x0040c160
    void SetCacheSize(int kilobytes);                                    // 0x0040c1e0 flushes the sample cache, then kilobytes * 1024
    int FlushCache();                                                    // 0x0040c210
    int RemoveSample(int index);                                         // 0x0040c280
    int MakeRoom(int bytes);                                             // 0x0040c2d0 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                        // 0x0040c3d0 the size of Sounds\<id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                         // 0x0040c470 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                               // 0x0040c520
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);           // 0x0040c550 a one-off sound (now when delay is 0)
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);  // 0x0040c6e0 0 when it plays (*handle = its slot)
    int Stop(int handle, BOOL fade);                                     // 0x0040c760
};
VALIDATE_SIZE(SoundManager, 0x2d0);
VALIDATE_OFFSET(SoundManager, m_nextId, 0x290);
VALIDATE_OFFSET(SoundManager, m_queue, 0x298);
VALIDATE_OFFSET(SoundManager, m_muted, 0x2ac);
VALIDATE_OFFSET(SoundManager, m_samples, 0x2bc);
extern SoundManager* g_soundManager;  // 0x004113e8 (created by the app's InitInstance 0x00406c10, deleted by ExitInstance 0x00406fb0)
