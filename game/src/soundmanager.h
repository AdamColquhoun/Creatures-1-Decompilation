// ---- Overview (plain English) ----
// The game's sound system, built on DirectSound. Sounds are WAV files in the Sounds
// folder named by a 4-character id ("<id>.wav"). Loaded sounds are kept in a
// cache (512 KB, set by SFCApp::InitSound); when it is full, the least recently used
// sound that is not playing is dropped. Up to 32 sounds play at once, each in a
// "slot"; the slot number is the handle callers get back. Two kinds of playing:
//   - one-off sounds (PlayOrQueue), optionally delayed by some world ticks, which
//     free their slot by themselves when they end;
//   - "controlled" sounds (Play), e.g. an object's looping engine noise, whose owner
//     keeps the handle to change volume/pan or stop (with a fade-out) later.
// Volume runs from -10000 (silent) to 0 (full) and pan from -10000 (left) to 10000
// (right), in DirectSound's hundredths of a decibel. Most functions return 0 for
// success, 2 = no room in the cache, 3 = could not load or play, 4 = bad handle,
// 6 = sound is off (muted or DirectSound unavailable).
// Hidden joke: the registry value "Sonic" can set m_voice, and then EVERY sound
// is replaced by one sample ("brny", "blib" or "nlnl").
// Creatures.exe (Creatures 1) sound manager (reconstruction in progress): the DirectSound wrapper at g_soundManager.
// It plays sounds in 32 slots (handles); volume -10000..0 and pan -10000..10000 (DirectSound). Sounds are <id>.wav files
// (4-character ids) kept in a cache of DirectSound buffers (Sample) up to m_cacheSize bytes, the least recently used
// sample that is not playing being dropped first. PlayOrQueue can delay a sound by a number of world ticks (QueuedSound).
#pragma once
#include "mfc_app.h"
#include "mfc_min.h"
#include <dsound.h>

// One cached sound: its id, size, the DirectSound buffer holding the audio, and
// how many slots are playing copies of it.
class Sample : public CObject {  // 0x18 bytes, vtable 0x00433d28 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x0041bde0
    virtual ~Sample();  // 0x0041be70 (scalar deleting destructor 0x0041be50)
};

// A one-off sound waiting for its delay (in world ticks) to run out.
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x00433d58: a sound PlayOrQueue delays (the destructor is implicit:
public:                               // scalar deleting destructor 0x0041cf80)
    DWORD m_id;    // +0x04
    int m_delay;   // +0x08 world ticks left
    int m_volume;  // +0x0c
    int m_pan;     // +0x10
};

// One of the 32 playing positions. The slot number is the "handle".
struct SoundSlot {  // 0x14 bytes
    IDirectSoundBuffer* buffer;  // +0x00 the sample's buffer, or a duplicate of it (sample set)
    int id;                      // +0x04 nonzero while the slot is in use (SoundManager::m_nextId)
    BOOL controlled;             // +0x08 started by Play (the caller keeps the handle)
    int fadeStep;                // +0x0c added to the volume every Update (Stop with fade)
    Sample* sample;              // +0x10 the sample whose buffer was duplicated (NULL: the slot plays the sample's own buffer)
    SoundSlot();  // 0x0041bee0
};

// The sound manager: DirectSound objects, the 32 slots, the delayed-sound queue and
// the sample cache. One instance, g_soundManager.
class SoundManager : public CObject {  // 0x2d4 bytes, vtable 0x00433d40 (not DYNAMIC: GetRuntimeClass is CObject's)
public:
    IDirectSound* m_directSound;   // +0x004
    IDirectSoundBuffer* m_primary; // +0x008
    int m_playing;                 // +0x00c the slots in use
    SoundSlot m_slots[32];         // +0x010
    int m_nextId;                  // +0x290
    BOOL m_initialised;            // +0x294 DirectSound is set up (else every call does nothing)
    CObArray m_queue;              // +0x298 QueuedSound*
    DWORD m_voice;                 // +0x2ac the creatures' speech voice: the bytes "brny" / "blib" / "nlnl" (registry "Sonic"); replaces every id
    BOOL m_muted;                  // +0x2b0
    int m_cacheSize;               // +0x2b4 bytes
    int m_cacheUsed;               // +0x2b8 bytes
    int m_clock;                   // +0x2bc the cache clock
    CObArray m_samples;            // +0x2c0 Sample*

    SoundManager();            // 0x0041bf00 (DirectSoundCreate, the primary buffer)
    virtual ~SoundManager();   // 0x0041c0f0 (scalar deleting destructor 0x0041c0d0, vtable +0x04)
    Sample* LoadSample(DWORD id);                                         // 0x0041c1a0 <id>.wav into a new buffer
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);        // 0x0041c670 the slot, or -1
    void StopAll();                                                       // 0x0041c7a0 stops every slot (the world is paused)
    void ClearQueue();                                                    // 0x0041c7d0
    void UpdateQueue();                                                   // 0x0041c820
    void Update();                                                        // 0x0041c880 every world tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                              // 0x0041c930
    void DeleteSample(Sample* sample);                                    // 0x0041c990
    void SetCacheSize(int kilobytes);                                     // 0x0041ca20
    int FlushCache();                                                     // 0x0041ca50
    int Mute();                                                           // 0x0041cac0 stops every slot and plays nothing until Unmute (0, or 6 when already muted / no sound)
    int Unmute();                                                         // 0x0041cb00
    int RemoveSample(int index);                                          // 0x0041cb30
    int MakeRoom(int bytes);                                              // 0x0041cb90 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                         // 0x0041cca0 the size of <id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                          // 0x0041cd50 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                                // 0x0041ce10
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);            // 0x0041ce50 a one-off sound, now (delay 0) or after delay ticks
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);   // 0x0041cff0 0 when it plays (handle set)
    int SetLevels(int handle, int volume, int pan);                       // 0x0041d080
    BOOL IsFinished(int handle);                                          // 0x0041d0e0
    int Stop(int handle, BOOL fade);                                      // 0x0041d150
};
extern SoundManager* g_soundManager;  // 0x0043a150
