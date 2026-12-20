// ---- Overview (plain English) ----
// The kit's sound system, a cut-down copy of the game's own DirectSound wrapper. Sounds are named by
// four letters (e.g. "kitb", the Breeder's Kit theme) and loaded from "Sounds\<name>.wav" in the game
// folder. Loaded sounds are kept in a size-limited cache (oldest unused dropped first). Up to 32 sounds
// can play at once, each in a "slot"; if a sound is already playing, a duplicate buffer is made so it can
// overlap itself. Breeder's Kit itself only uses it to loop its background music.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: the same source as Injector's, Score Kit's and Hatchery's copies of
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
// stops it (0x00406de0) and deletes it (ExitInstance FuneralKit.exe 0x00406fb0); CPropSheet::OnTimer FuneralKit.exe 0x00404410 calls Update. Members:
// src/soundmanager.cpp (SoundManager), src/sample.cpp (Sample), src/soundslot.cpp (SoundSlot).
#pragma once
#include "mfc_app.h"
#include "mfc_min.h"
#include "layout_check.h"
#include <dsound.h>

// One .wav file loaded into a DirectSound buffer, plus cache bookkeeping.
class Sample : public CObject {  // 0x18 bytes, vtable 0x0040f000 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x00401000
    virtual ~Sample();  // 0x00401090 (scalar deleting destructor 0x00401070, vtable +0x04)
};
VALIDATE_SIZE(Sample, 0x18);

// A sound waiting to be played after a delay (counted in Update calls).
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x0040f048: a sound PlayOrQueue delays (constructor inline in
public:                               // PlayOrQueue; the destructor is implicit: scalar deleting destructor 0x00402090)
    DWORD m_id;    // +0x04
    int m_delay;   // +0x08 Update calls left
    int m_volume;  // +0x0c
    int m_pan;     // +0x10
};
VALIDATE_SIZE(QueuedSound, 0x14);

// One of the 32 "now playing" channels.
struct SoundSlot {  // 0x14 bytes
    IDirectSoundBuffer* buffer;  // +0x00 the sample's buffer, or a duplicate of it (sample set)
    int id;                      // +0x04 nonzero while the slot is in use (SoundManager::m_nextId)
    BOOL controlled;             // +0x08 started by Play (the caller keeps the handle and frees it with Stop)
    int fadeStep;                // +0x0c added to the volume every Update (Stop with fade)
    Sample* sample;              // +0x10 the sample whose buffer was duplicated (NULL: the slot plays the sample's own buffer)
    SoundSlot();  // 0x00401100
};
VALIDATE_SIZE(SoundSlot, 0x14);

// Owns DirectSound, the sample cache, the 32 play slots and the delay queue.
class SoundManager : public CObject {  // 0x2d0 bytes, vtable 0x0040f030 (not DYNAMIC: GetRuntimeClass is CObject's)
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
    static char s_soundPath[16];    // 0x00412060 "Sounds\####.wav": SoundPath writes the id over the ####

    // Members (see soundmanager.cpp). Return codes used below: 0 = OK, 2 = cache too small, 3 = could not
    // load / no free slot, 4 = bad handle, 6 = muted or no sound hardware.
    SoundManager();                                                      // 0x00401120 DirectSoundCreate, the primary buffer
    virtual ~SoundManager();                                             // 0x00401310 (scalar deleting destructor 0x004012f0, vtable +0x04)
    char* SoundPath(DWORD id);                                           // 0x004013c0 s_soundPath with the id (this unused)
    Sample* LoadSample(DWORD id);                                        // 0x004013e0 Sounds\<id>.wav into a new buffer (NULL on failure)
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);       // 0x00401890 the slot, or -1
    void StopAll();                                                      // 0x004019a0 clears the queue, stops every slot
    void ClearQueue();                                                   // 0x004019d0
    void UpdateQueue();                                                  // 0x00401a20
    void Update();                                                       // 0x00401a80 every animation tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                             // 0x00401b20
    void DeleteSample(Sample* sample);                                   // 0x00401b80
    void SetCacheSize(int kilobytes);                                    // 0x00401c00 flushes the sample cache, then kilobytes * 1024
    int FlushCache();                                                    // 0x00401c30
    int RemoveSample(int index);                                         // 0x00401ca0
    int MakeRoom(int bytes);                                             // 0x00401cf0 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                        // 0x00401df0 the size of Sounds\<id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                         // 0x00401e90 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                               // 0x00401f40
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);           // 0x00401f70 a one-off sound (now when delay is 0)
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);  // 0x00402100 0 when it plays (*handle = its slot)
    int Stop(int handle, BOOL fade);                                     // 0x00402180
};
VALIDATE_SIZE(SoundManager, 0x2d0);
VALIDATE_OFFSET(SoundManager, m_nextId, 0x290);
VALIDATE_OFFSET(SoundManager, m_queue, 0x298);
VALIDATE_OFFSET(SoundManager, m_muted, 0x2ac);
VALIDATE_OFFSET(SoundManager, m_samples, 0x2bc);
extern SoundManager* g_soundManager;  // 0x004122f8 (created by the app's InitInstance 0x00405610, deleted by ExitInstance 0x004059a0; xpvalidate KF12: was 0x0041204c / FuneralKit.exe 0x00406c10 / 0x00406fb0)
