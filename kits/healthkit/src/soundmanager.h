// ---- Overview (plain English) ----
// The kits' shared DirectSound player. Sounds are .wav files "Sounds\<4-letter id>.wav" in the game
// folder; they are loaded into DirectSound buffers and kept in a small cache (the Health Kit asks for
// 64 KB). Up to 32 sounds play at once, each in a "slot". Sounds can be one-off, delayed (a queue),
// looping with a handle the caller keeps (the kit's music), stopped at once or faded out. Fading, the
// delayed queue and freeing finished one-off sounds need Update() to be called regularly.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") sound manager (queues 4 / 5, Sound A / Sound B; queue groups 3-5 prep 2026-12-12):
// Creatures 1's DirectSound wrapper, the same source as Owner's Kit's / Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's /
// Hatchery's copies, + five members the other applets' copies lack. Ported from applets/ownerskit src/soundmanager.h (read-only, its
// FINAL version), every address re-keyed (Owner's Kit 0x00407630..0x0040793f -> 0x00408bc0, 0x00407940..0x0040822f -> 0x00408f00,
// OwnersKit.exe 0x00408230..OwnersKit.exe 0x004082cf -> 0x00409810, 0x004082d0..OwnersKit.exe 0x004087af -> 0x00409900, 0x004087b0..OwnersKit.exe 0x0040883f -> 0x00409eb0; vtables
// OwnersKit.exe 0x0040eee0 / OwnersKit.exe 0x0040eef8 / 0x0040ef10 -> 0x00412cc0 / 0x00412cd8 / 0x00412cf0, s_soundPath 0x004124c0 -> 0x00416478) and checked
// against this exe's bytes by archive/match/verify_ported_g3_5.py (archive/logs/verify-ported-g3-5.log: all 24 members and the 23
// library functions of those segments identical, masked). The file sits mid-program (right after CToolOLE's file, queue 1, before
// 0x00409f40); its CObject inline copies (~CObject 0x00401390, Serialize 0x004013a0, operator delete 0x004013b0, AssertValid
// 0x004013c0, Dump 0x004013d0) are at the end of CDIBPal's file (queue 7). No speech voice. NEW in Health Kit (unreferenced):
// IsEnabled 0x004097f0 (invented name), Mute 0x004098b0, Unmute 0x004098e0, SetLevels 0x00409de0, IsFinished 0x00409e40
// (Creatures.exe's members of those names, ../../creatures1 0x0041cac0 / 0x0041cb00 / 0x0041d080 / 0x0041d0e0: the same logic,
// compiled differently, m_muted at +0x2ac). 0x00408ed0, between ~Sample's and the SoundManager constructor's code, is MSVC's
// `vector constructor iterator' (compiler code, unreferenced: the constructor inlines the same loop over m_slots[32]): library.
// It plays sounds in 32 slots (handles); volume -10000..0 and pan -10000..10000 (DirectSound). Sounds are 4-character ids
// (the bytes of the DWORD in memory order, e.g. 0x6874696b = "kith") read from Sounds\<id>.wav and kept in a cache of
// DirectSound buffers (Sample) up to m_cacheSize bytes, the least recently used sample that is not playing being dropped
// first. PlayOrQueue can delay a sound by a number of Update calls (QueuedSound). The app's InitInstance 0x004068a0 creates it;
// StopMusic 0x00406a60 / PlayMusic 0x00406a90 / ExitInstance 0x00406c30 use it; CPropSheet::OnTimer 0x00407670 calls Update.
// g_soundManager is 0x00416274 (11 users, verify-ported-g3-5.log). Members: src/soundmanager.cpp (SoundManager), src/sample.cpp
// (Sample), src/soundslot.cpp (SoundSlot).
// ORIGINAL BUG: StartSlot searches `while (m_slots[i].id != 0 && i < 32)`, reading m_slots[32].id (= m_initialised, +0x294) before the bound test when
// every slot is busy (unreachable while m_playing counts the slots correctly); RemoveSample tests `index > GetSize()`, so index ==
// GetSize() reads the element past the end (no caller passes it).
// ORIGINAL QUIRK: ~Sample frees m_buffer with a plain operator delete, not Release (DeleteSample has released and cleared it before);
// LoadSample leaks the new buffer when Lock fails and copies its CreateSoundBuffer error text into an unused local; StartSlot reads
// sample->m_buffer before its m_initialised test, and marks the slot (controlled / fadeStep) and returns its index even when Play fails;
// PlayOrQueue's new QueuedSound is not NULL-tested; DeleteSample only stops the finished duplicates of the sample; MakeRoom's final
// `if (full) return 2;` is dead code; Stop does not test whether the slot is in use.
// ORIGINAL QUIRK (Health Kit's NEW members): SetLevels tests neither m_initialised nor whether the slot is in use (a free slot's NULL
// buffer is called); IsFinished does not test GetStatus's HRESULT (status stays uninitialised when it fails); Mute answers 6 when
// already muted or not initialised, Unmute always 0.
#pragma once
#include "mfc_app.h"
#include "mfc_min.h"
#include "layout_check.h"
#include <dsound.h>

// One loaded .wav file in a DirectSound buffer, with cache book-keeping.
class Sample : public CObject {  // 0x18 bytes, vtable 0x00412cc0 (not DYNAMIC): a sound loaded into a DirectSound buffer
public:
    DWORD m_id;                    // +0x04 the file's 4-character id
    int m_lastUsed;                // +0x08 the cache clock when it was last asked for
    int m_size;                    // +0x0c the size of the sound data (bytes)
    int m_useCount;                // +0x10 the slots playing a duplicate of its buffer
    IDirectSoundBuffer* m_buffer;  // +0x14
    Sample();           // 0x00408bc0
    virtual ~Sample();  // 0x00408c50 (scalar deleting destructor 0x00408c30, vtable +0x04)
};
VALIDATE_SIZE(Sample, 0x18);

// A one-off sound waiting for its delay to run out.
class QueuedSound : public CObject {  // 0x14 bytes, vtable 0x00412cf0: a sound PlayOrQueue delays (constructor inline in
public:                               // PlayOrQueue; the destructor is implicit: scalar deleting destructor 0x00409cf0)
    DWORD m_id;    // +0x04
    int m_delay;   // +0x08 Update calls left
    int m_volume;  // +0x0c
    int m_pan;     // +0x10
};
VALIDATE_SIZE(QueuedSound, 0x14);

// One playing sound (a buffer, possibly a duplicate of a cached sample's buffer).
struct SoundSlot {  // 0x14 bytes
    IDirectSoundBuffer* buffer;  // +0x00 the sample's buffer, or a duplicate of it (sample set)
    int id;                      // +0x04 nonzero while the slot is in use (SoundManager::m_nextId)
    BOOL controlled;             // +0x08 started by Play (the caller keeps the handle and frees it with Stop)
    int fadeStep;                // +0x0c added to the volume every Update (Stop with fade)
    Sample* sample;              // +0x10 the sample whose buffer was duplicated (NULL: the slot plays the sample's own buffer)
    SoundSlot();  // 0x00408cc0
};
VALIDATE_SIZE(SoundSlot, 0x14);

// The player: DirectSound objects, 32 play slots, the delayed-sound queue and the sample cache.
class SoundManager : public CObject {  // 0x2d0 bytes, vtable 0x00412cd8 (not DYNAMIC: GetRuntimeClass is CObject's)
public:
    IDirectSound* m_directSound;    // +0x004
    IDirectSoundBuffer* m_primary;  // +0x008
    int m_playing;                  // +0x00c the slots in use
    SoundSlot m_slots[32];          // +0x010
    int m_nextId;                   // +0x290
    BOOL m_initialised;             // +0x294 DirectSound is set up (else every call does nothing)
    CObArray m_queue;               // +0x298 QueuedSound*
    BOOL m_muted;                   // +0x2ac set by Mute (Health Kit; the other applets' copies only clear it)
    int m_cacheSize;                // +0x2b0 bytes
    int m_cacheUsed;                // +0x2b4 bytes
    int m_clock;                    // +0x2b8 the cache clock
    CObArray m_samples;             // +0x2bc Sample*
    static char s_soundPath[16];    // 0x00416478 "Sounds\####.wav": SoundPath writes the id over the ####

    SoundManager();                                                      // 0x00408ce0 DirectSoundCreate, the primary buffer
    virtual ~SoundManager();                                             // 0x00408f00 (scalar deleting destructor 0x00408eb0, vtable +0x04)
    char* SoundPath(DWORD id);                                           // 0x00408fb0 s_soundPath with the id (this unused)
    Sample* LoadSample(DWORD id);                                        // 0x00408fd0 Sounds\<id>.wav into a new buffer (NULL on failure)
    int StartSlot(Sample* sample, int volume, int pan, BOOL loop);       // 0x00409480 the slot, or -1
    void StopAll();                                                      // 0x00409590 clears the queue, stops every slot
    void ClearQueue();                                                   // 0x004095c0
    void UpdateQueue();                                                  // 0x00409610
    void Update();                                                       // 0x00409670 every animation tick: the queue, fades, frees finished slots
    void StopSlot(int slot);                                             // 0x00409710
    void DeleteSample(Sample* sample);                                   // 0x00409770
    BOOL IsEnabled();                                                    // 0x004097f0 NEW: m_initialised && !m_muted (invented name)
    void SetCacheSize(int kilobytes);                                    // 0x00409810 flushes the sample cache, then kilobytes * 1024
    int FlushCache();                                                    // 0x00409840
    int Mute();                                                          // 0x004098b0 NEW: StopAll, m_muted (6: already muted / not set up)
    int Unmute();                                                        // 0x004098e0 NEW: 0
    int RemoveSample(int index);                                         // 0x00409900
    int MakeRoom(int bytes);                                             // 0x00409950 0, or 2 when the cache cannot hold it
    int SampleFileSize(DWORD id);                                        // 0x00409a50 the size of Sounds\<id>.wav, 0 when missing
    Sample* GetSample(DWORD id);                                         // 0x00409af0 from the cache, else loaded (NULL when it cannot be)
    int Preload(DWORD id);                                               // 0x00409ba0
    int PlayOrQueue(DWORD id, int delay, int volume, int pan);           // 0x00409bd0 a one-off sound (now when delay is 0)
    int Play(DWORD id, int* handle, int volume, int pan, BOOL looping);  // 0x00409d60 0 when it plays (*handle = its slot)
    int SetLevels(int handle, int volume, int pan);                      // 0x00409de0 NEW: the slot's volume / pan (6 muted, 4 bad handle)
    BOOL IsFinished(int handle);                                         // 0x00409e40 NEW: TRUE unless the slot's buffer is playing
    int Stop(int handle, BOOL fade);                                     // 0x00409eb0
};
VALIDATE_SIZE(SoundManager, 0x2d0);
VALIDATE_OFFSET(SoundManager, m_nextId, 0x290);
VALIDATE_OFFSET(SoundManager, m_queue, 0x298);
VALIDATE_OFFSET(SoundManager, m_muted, 0x2ac);
VALIDATE_OFFSET(SoundManager, m_samples, 0x2bc);
extern SoundManager* g_soundManager;  // 0x00416274 (created by the app's InitInstance 0x004068a0, deleted by ExitInstance 0x00406c30)
