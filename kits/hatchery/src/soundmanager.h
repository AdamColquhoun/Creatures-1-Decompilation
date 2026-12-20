// ---- Overview (plain English) ----
// Declares the Hatchery's sound player (a copy of the game's DirectSound wrapper): the fan, the light, the
// disk scanner and the egg sounds. Sounds are cached in memory and played in up to 32 slots at once.
// Hatchery.exe (Creatures 1 applet) sound manager: Hatchery's copy of Creatures 1's DirectSound wrapper (creatures1
// src/soundmanager.h) at g_soundManager, without the speech voice and without Mute / Unmute / SetLevels / IsFinished.
// It plays sounds in 32 slots (handles); volume -10000..0 and pan -10000..10000 (DirectSound). Sounds are 4-character ids
// (the bytes of the DWORD in memory order, e.g. 0x6e616668 = "hfan") read from Sounds\<id>.wav and kept in a cache of
// DirectSound buffers (Sample) up to m_cacheSize bytes, the least recently used sample that is not playing being dropped
// first. PlayOrQueue can delay a sound by a number of Update calls (QueuedSound). CHatcheryApp creates it (InitInstance: new,
// SetCacheSize(128)) and deletes it (ExitInstance); CHatcheryView plays the hatchery sounds and calls Update every
// animation tick. Members: src/soundmanager.cpp (SoundManager), src/sample.cpp (Sample), src/soundslot.cpp (SoundSlot).
#pragma once
#include "mfc_app.h"
#include "mfc_min.h"
#include "layout_check.h"
#include <dsound.h>

// One .wav file loaded into a DirectSound buffer (an entry of the sound cache).
class Sample : public CObject {  // 0x18 bytes, vtable 0x00408878 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x00405fc0
    virtual ~Sample();  // 0x00406050 (scalar deleting destructor 0x00406030, vtable +0x04)
};
VALIDATE_SIZE(Sample, 0x18);

// A sound waiting to be played after a delay (counted in Update calls).
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x004088a8: a sound PlayOrQueue delays (constructor inline in
public:                               // PlayOrQueue; the destructor is implicit: scalar deleting destructor 0x00407050)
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
    SoundSlot();  // 0x004060c0
};
VALIDATE_SIZE(SoundSlot, 0x14);

// The sound player (one global instance, g_soundManager).
class SoundManager : public CObject {  // 0x2d0 bytes, vtable 0x00408890 (not DYNAMIC: GetRuntimeClass is CObject's)
public:
    IDirectSound* m_directSound;    // +0x004
    IDirectSoundBuffer* m_primary;  // +0x008
    int m_playing;                  // +0x00c the slots in use
    SoundSlot m_slots[32];          // +0x010
    int m_nextId;                   // +0x290
    BOOL m_initialised;             // +0x294 DirectSound is set up (else every call does nothing)
    CObArray m_queue;               // +0x298 QueuedSound*
    BOOL m_muted;                   // +0x2ac (only cleared: Hatchery has no Mute)
    int m_cacheSize;                // +0x2b0 bytes
    int m_cacheUsed;                // +0x2b4 bytes
    int m_clock;                    // +0x2b8 the cache clock
    CObArray m_samples;             // +0x2bc Sample*
    static char s_soundPath[16];    // 0x0040a640 "Sounds\####.wav": SoundPath writes the id over the ####

    SoundManager();                                                      // 0x004060e0 DirectSoundCreate, the primary buffer
    virtual ~SoundManager();                                             // 0x004062d0 (scalar deleting destructor 0x004062b0, vtable +0x04)
    char* SoundPath(DWORD id);                                           // 0x00406380 s_soundPath with the id (this unused)
    Sample* LoadSample(DWORD id);                                        // 0x004063a0 Sounds\<id>.wav into a new buffer (NULL on failure)
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);       // 0x00406850 the slot, or -1
    void StopAll();                                                      // 0x00406960 clears the queue, stops every slot
    void ClearQueue();                                                   // 0x00406990
    void UpdateQueue();                                                  // 0x004069e0
    void Update();                                                       // 0x00406a40 every animation tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                             // 0x00406ae0
    void DeleteSample(Sample* sample);                                   // 0x00406b40
    void SetCacheSize(int kilobytes);                                    // 0x00406bc0 flushes the sample cache, then kilobytes * 1024
    int FlushCache();                                                    // 0x00406bf0
    int RemoveSample(int index);                                         // 0x00406c60
    int MakeRoom(int bytes);                                             // 0x00406cb0 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                        // 0x00406db0 the size of Sounds\<id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                         // 0x00406e50 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                               // 0x00406f00
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);           // 0x00406f30 a one-off sound (now when delay is 0)
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);  // 0x004070c0 0 when it plays (*handle = its slot)
    int Stop(int handle, BOOL fade);                                     // 0x00407140
};
VALIDATE_SIZE(SoundManager, 0x2d0);
VALIDATE_OFFSET(SoundManager, m_nextId, 0x290);
VALIDATE_OFFSET(SoundManager, m_queue, 0x298);
VALIDATE_OFFSET(SoundManager, m_muted, 0x2ac);
VALIDATE_OFFSET(SoundManager, m_samples, 0x2bc);
extern SoundManager* g_soundManager;  // 0x0040a040 (created by CHatcheryApp::InitInstance, deleted by ExitInstance)
