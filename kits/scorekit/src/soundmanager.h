// ---- Overview (plain English) ----
// Declares the kit's sound player (a copy of the game's DirectSound wrapper). Score Kit only uses it for
// its looping background tune "kitp" (Sounds\kitp.wav). Sounds are cached in memory and played in up to
// 32 simultaneous slots.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) sound manager: the same source as Hatchery's copy of Creatures 1's DirectSound
// wrapper (applets/hatchery src/soundmanager.h, creatures1 src/soundmanager.h; identical layout, checked against the ctor) at g_soundManager, without the speech voice and without Mute / Unmute / SetLevels / IsFinished.
// It plays sounds in 32 slots (handles); volume -10000..0 and pan -10000..10000 (DirectSound). Sounds are 4-character ids
// (the bytes of the DWORD in memory order, e.g. 0x7074696b = "kitp") read from Sounds\<id>.wav and kept in a cache of
// DirectSound buffers (Sample) up to m_cacheSize bytes, the least recently used sample that is not playing being dropped
// first. PlayOrQueue can delay a sound by a number of Update calls (QueuedSound). The app (vt_0040a918) creates it (InitInstance
// 0x00404ac0: new, SetCacheSize(64), Play("kitp", &handle, -1000, 0, looping)), replays "kitp" (0x00404e20), stops it
// (0x00404df0) and deletes it (ExitInstance 0x00404e50); CPropSheet 0x00401f70 calls Update. Members: src/soundmanager.cpp (SoundManager), src/sample.cpp (Sample), src/soundslot.cpp (SoundSlot).
#pragma once
#include "mfc_app.h"
#include "mfc_min.h"
#include "layout_check.h"
#include <dsound.h>

// One .wav file loaded into a DirectSound buffer (an entry of the sound cache).
class Sample : public CObject {  // 0x18 bytes, vtable 0x0040aa00 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x00405a50
    virtual ~Sample();  // 0x00405ae0 (scalar deleting destructor 0x00405ac0, vtable +0x04)
};
VALIDATE_SIZE(Sample, 0x18);

// A sound waiting to be played after a delay (counted in Update calls).
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x0040aa30: a sound PlayOrQueue delays (constructor inline in
public:                               // PlayOrQueue; the destructor is implicit: scalar deleting destructor 0x00406ae0)
    DWORD m_id;    // +0x04
    int m_delay;   // +0x08 Update calls left
    int m_volume;  // +0x0c
    int m_pan;     // +0x10
};
VALIDATE_SIZE(QueuedSound, 0x14);

// One playing channel.
struct SoundSlot {  // 0x14 bytes
    IDirectSoundBuffer* buffer;  // +0x00 the sample's buffer, or a duplicate of it (sample set)
    int id;                      // +0x04 nonzero while the slot is in use (SoundManager::m_nextId)
    BOOL controlled;             // +0x08 started by Play (the caller keeps the handle and frees it with Stop)
    int fadeStep;                // +0x0c added to the volume every Update (Stop with fade)
    Sample* sample;              // +0x10 the sample whose buffer was duplicated (NULL: the slot plays the sample's own buffer)
    SoundSlot();  // 0x00405b50
};
VALIDATE_SIZE(SoundSlot, 0x14);

// The sound player (one global instance, g_soundManager).
class SoundManager : public CObject {  // 0x2d0 bytes, vtable 0x0040aa18 (not DYNAMIC: GetRuntimeClass is CObject's)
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
    static char s_soundPath[16];    // 0x0040c3d0 "Sounds\####.wav": SoundPath writes the id over the ####

    SoundManager();                                                      // 0x00405b70 DirectSoundCreate, the primary buffer
    virtual ~SoundManager();                                             // 0x00405d60 (scalar deleting destructor 0x00405d40, vtable +0x04)
    char* SoundPath(DWORD id);                                           // 0x00405e10 s_soundPath with the id (this unused)
    Sample* LoadSample(DWORD id);                                        // 0x00405e30 Sounds\<id>.wav into a new buffer (NULL on failure)
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);       // 0x004062e0 the slot, or -1
    void StopAll();                                                      // 0x004063f0 clears the queue, stops every slot
    void ClearQueue();                                                   // 0x00406420
    void UpdateQueue();                                                  // 0x00406470
    void Update();                                                       // 0x004064d0 every animation tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                             // 0x00406570
    void DeleteSample(Sample* sample);                                   // 0x004065d0
    void SetCacheSize(int kilobytes);                                    // 0x00406650 flushes the sample cache, then kilobytes * 1024
    int FlushCache();                                                    // 0x00406680
    int RemoveSample(int index);                                         // 0x004066f0
    int MakeRoom(int bytes);                                             // 0x00406740 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                        // 0x00406840 the size of Sounds\<id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                         // 0x004068e0 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                               // 0x00406990
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);           // 0x004069c0 a one-off sound (now when delay is 0)
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);  // 0x00406b50 0 when it plays (*handle = its slot)
    int Stop(int handle, BOOL fade);                                     // 0x00406bd0
};
VALIDATE_SIZE(SoundManager, 0x2d0);
VALIDATE_OFFSET(SoundManager, m_nextId, 0x290);
VALIDATE_OFFSET(SoundManager, m_queue, 0x298);
VALIDATE_OFFSET(SoundManager, m_muted, 0x2ac);
VALIDATE_OFFSET(SoundManager, m_samples, 0x2bc);
extern SoundManager* g_soundManager;  // 0x0040c340 (created by the app's InitInstance 0x00404ac0, deleted by ExitInstance 0x00404e50)
