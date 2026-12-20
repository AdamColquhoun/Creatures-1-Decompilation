// ---- Overview (plain English) ----
// The DirectSound wrapper (see soundmanager.h): setting up DirectSound,
// reading .wav files into sound buffers, starting / stopping / fading sounds
// in the 32 slots, the delayed-sound queue, and the size-limited sound cache.
// Most functions return 0 on success and small error codes otherwise
// (2 = no room in the cache, 3 = could not load / play, 4 = bad handle,
// 6 = sound switched off or not available).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit"), queues 3 / 4 (Sound A / Sound B; queue 3 in the queue groups 1-3 prep,
// 2026-12-13): ported from applets/healthkit refs/sound/ref.cpp (read-only; there from applets/ownerskit's), every address
// re-keyed by Health Kit -> Science Kit segment deltas and data map of archive/match/verify_ported_g1_3.py (Health Kit
// HealthKit.exe 0x00408bc0..0x00408ecf -> 0x00401ec0, HealthKit.exe 0x00408f00..0x0040966f -> 0x004021d0, 0x00409670..0x004097ef -> 0x00402940,
// 0x00409810..HealthKit.exe 0x004098af -> 0x00402ac0, 0x00409900..HealthKit.exe 0x00409ddf -> 0x00402b60, 0x00409eb0..0x00409f3f -> 0x00403040; vtables
// 0x00412cc0 / 0x00412cd8 / 0x00412cf0 -> 0x00412310 / 0x00412328 / 0x00412340, CObject's 0x00412070 -> 0x004122c8, s_soundPath
// 0x00416478 -> 0x004160c8, g_soundManager 0x00416274 -> 0x00416450, DSOUND #1 0x004107e0 -> 0x004109a4, CObject inline copies ->
// 0x00401d10 (CWeightFont's file) / 0x00401aa0..0x00401ad0 (CScannerPage's file)), checked against this exe's bytes
// (archive/logs/verify-ported-g1-3.log: all members identical, masked). Queue 3 (Sound A) holds SoundManager's constructor .. UpdateQueue; queue 4 (Sound B: Update .. Stop) appends its RE_HOOK lines and bodies at the marked places (its own prep); Health Kit's five extras are not in this program. Owner's Kit's header follows (its addresses re-keyed).
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") reference bodies (queues 3 / 4 prep, 2026-12-06): copied from applets/breederskit
// refs/sound/ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager (reconstruction; the same source as Injector's, Score Kit's and Hatchery's, ported from applets/injector, re-keyed by archive/match/rekey_g1_4.py). Declarations: src/soundmanager.h. Sample: src/sample.cpp,
// SoundSlot: src/soundslot.cpp.
// Compiler-generated, not reconstructed as source (queue 3's): the scalar deleting destructor 0x004021b0 (SoundManager), the EH
// funclets of the constructor (0x00402179 / 0x00402187 ~CObArray, 0x0040219f ~CObject), the destructor (0x00402248 / 0x00402256
// ~CObArray, 0x0040226e ~CObject, called directly), LoadSample (0x0040269f operator delete of the new Sample, 0x00402742 ~CFile), and
// the inline strcmp / strcpy of LoadSample. Queue 4's: the scalar deleting destructor 0x00402f50 (QueuedSound, its implicit
// destructor inline: ~CObject through 0x00402fa9), the EH funclets of SampleFileSize (0x00402d3e ~CFile) and PlayOrQueue (0x00402eb6
// ~CObject, 0x00402efe operator delete), the inline QueuedSound constructor in PlayOrQueue.
#include <windows.h>
#include <string.h>
#include "soundmanager.h"

// RE_CLASS(SoundManager)
// RE_HOOK(SoundManager, 0x00401fe0)
// RE_HOOK(~SoundManager, 0x004021d0)
// RE_HOOK(SoundPath, 0x00402280)
// RE_HOOK(LoadSample, 0x004022a0)
// RE_HOOK(StartSlot, 0x00402750)
// RE_HOOK(StopAll, 0x00402860)
// RE_HOOK(ClearQueue, 0x00402890)
// RE_HOOK(UpdateQueue, 0x004028e0)
// (queue 4's RE_HOOK lines follow here)
// RE_HOOK(Update, 0x00402940)
// RE_HOOK(StopSlot, 0x004029e0)
// RE_HOOK(DeleteSample, 0x00402a40)
// RE_HOOK(SetCacheSize, 0x00402ac0)
// RE_HOOK(FlushCache, 0x00402af0)
// RE_HOOK(RemoveSample, 0x00402b60)
// RE_HOOK(MakeRoom, 0x00402bb0)
// RE_HOOK(SampleFileSize, 0x00402cb0)
// RE_HOOK(GetSample, 0x00402d50)
// RE_HOOK(Preload, 0x00402e00)
// RE_HOOK(PlayOrQueue, 0x00402e30)
// RE_HOOK(Play, 0x00402fc0)
// RE_HOOK(Stop, 0x00403040)

// The one sound manager (created in CScienceKitApp::InitInstance).
SoundManager* g_soundManager;                          // 0x00416450
// File name template; SoundPath writes the 4-letter id over the "####".
char SoundManager::s_soundPath[16] = "Sounds\\####.wav";  // 0x004160c8

// Sets up DirectSound: creates the device, asks for "priority" access (so the
// output format can be chosen), and sets the output to 22050 Hz, 16-bit
// stereo. If any step fails the manager stays switched off (m_initialised
// FALSE) and every later call quietly does nothing: the kit just has no sound.
// 0x00401fe0
SoundManager::SoundManager()
{
    m_cacheSize = 0;
    m_cacheUsed = 0;
    m_clock = 0;
    m_initialised = FALSE;

    if (DirectSoundCreate(NULL, &m_directSound, NULL) != DS_OK)
        return;

    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    HWND hwnd = NULL;
    if (wnd != NULL)
        hwnd = wnd->m_hWnd;

    if (m_directSound->SetCooperativeLevel(hwnd, DSSCL_PRIORITY) != DS_OK)
        return;

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof desc);
    desc.dwSize = sizeof desc;
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER;

    if (m_directSound->CreateSoundBuffer(&desc, &m_primary, NULL) != DS_OK)
        return;

    WAVEFORMATEX format;
    m_primary->GetFormat(&format, sizeof format, NULL);
    format.nChannels = 2;
    format.nSamplesPerSec = 22050;
    // 22050 samples/s * 2 channels * 2 bytes = 88200 bytes per second; 4 bytes per sample frame.
    format.nAvgBytesPerSec = 88200;
    format.nBlockAlign = 4;
    format.wBitsPerSample = 16;

    if (m_primary->SetFormat(&format) == DS_OK)
    {
        m_playing = 0;
        m_nextId = 1;
        for (int i = 0; i < 32; i++)
            m_slots[i].id = 0;
        m_initialised = TRUE;
        m_muted = FALSE;
    }
    else
    {
        m_primary->GetFormat(&format, sizeof format, NULL);
    }
}

// Destructor: stops everything and frees the cache and DirectSound.
// REVIEW-QUIRK R-SCI-11: the primary buffer (m_primary) is never released,
// and if set-up failed halfway the DirectSound object is not released either.
// Harmless at program exit, which is the only time this runs.
// 0x004021d0
SoundManager::~SoundManager()
{
    if (m_initialised) {
        StopAll();
        FlushCache();
        m_directSound->Release();
    }
}

// Returns "Sounds\<id>.wav" for a sound id. The id's four bytes, in memory
// order, are the four letters of the name. Uses one shared static buffer.
// 0x00402280
char* SoundManager::SoundPath(DWORD id)
{
    const char* bytes = (const char*)&id;
    int i = 0;
    do {
        // Position 7 is just after "Sounds\".
        s_soundPath[i + 7] = bytes[i];
        i++;
    } while (i < 4);
    return s_soundPath;
}

// Reads Sounds\<id>.wav into a new DirectSound buffer and wraps it in a new
// Sample. Understands the plain RIFF/WAVE layout: a "fmt " chunk (the sound
// format), an optional "fact" chunk, then the "data" chunk with the samples.
// Returns NULL if the file is missing or not in that layout, or DirectSound
// refuses (the error text is built but never shown).
// 0x004022a0
Sample* SoundManager::LoadSample(DWORD id)
{
    if (!m_initialised)
        return NULL;

    CFile file;
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL))
        return NULL;

    char tag[5];
    strcpy(tag, "xxxx");

    PCMWAVEFORMAT format;
    memset(&format, 0, sizeof format);

    file.Read(tag, 4);
    if (strcmp(tag, "RIFF") != 0)
        return NULL;

    DWORD riffSize;
    file.Read(&riffSize, 4);
    file.Read(tag, 4);
    if (strcmp(tag, "WAVE") != 0)
        return NULL;

    file.Read(tag, 4);
    if (strcmp(tag, "fmt ") != 0)
        return NULL;

    DWORD formatSize;
    file.Read(&formatSize, 4);
    file.Read(&format.wf.wFormatTag, 2);
    file.Read(&format.wf.nChannels, 2);
    file.Read(&format.wf.nSamplesPerSec, 4);
    file.Read(&format.wf.nAvgBytesPerSec, 4);
    file.Read(&format.wf.nBlockAlign, 2);
    file.Read(&format.wBitsPerSample, 2);
    if (formatSize > 16)
        file.Seek(formatSize - 16, CFile::current);

    file.Read(tag, 4);
    if (strcmp(tag, "fact") == 0) {
        file.Seek(8, CFile::current);
        file.Read(tag, 4);
    }
    if (strcmp(tag, "data") != 0)
        return NULL;

    DWORD dataSize;
    file.Read(&dataSize, 4);

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof desc);
    desc.dwSize = sizeof desc;
    // Default controls (volume, pan, frequency) and a static (fully loaded) buffer.
    desc.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_STATIC;
    desc.dwBufferBytes = dataSize;
    desc.lpwfxFormat = (LPWAVEFORMATEX)&format;

    IDirectSoundBuffer* buffer;
    HRESULT result = m_directSound->CreateSoundBuffer(&desc, &buffer, NULL);
    if (result != DS_OK) {
        char text[76];
        if (result == DSERR_OUTOFMEMORY)
            strcpy(text, "Not enough memory");
        else if (result == DSERR_NOAGGREGATION)
            strcpy(text, "NO aggregation?");
        else if (result == DSERR_INVALIDPARAM)
            strcpy(text, "Invalid parameter");
        else if (result == DSERR_ALLOCATED)
            strcpy(text, "Resources already in use?");
        else if (result == DSERR_BADFORMAT)
            strcpy(text, "Wave format not supported");
        return NULL;
    }

    void* part1;
    DWORD size1;
    void* part2;
    DWORD size2;
    // Get a pointer to the buffer's memory to copy the samples into. A "lost"
    // buffer (sound memory taken by another program) is restored and retried.
    result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    if (result == DSERR_BUFFERLOST) {
        buffer->Restore();
        result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    }
    if (result != DS_OK)
        return NULL;

    // The buffer may be returned in two parts (ring buffer); fill both.
    file.Read(part1, size1);
    if (part2 != NULL)
        file.Read(part2, size2);
    buffer->Unlock(part1, size1, part2, size2);

    Sample* sample = new Sample;
    sample->m_id = id;
    sample->m_lastUsed = m_clock++;
    sample->m_size = dataSize;
    sample->m_useCount = 0;
    sample->m_buffer = buffer;
    return sample;
}

// Starts a sample in a free slot at the given volume and pan, optionally
// looping. If the sample's own buffer is already playing, a duplicate buffer
// is made so both can play at once. Returns the slot number, or -1 if sound
// is off or all 32 slots are busy.
// 0x00402750
int SoundManager::StartSlot(Sample* sample, int volume, int pan, BOOL loop)
{
    IDirectSoundBuffer* buffer = sample->m_buffer;
    HRESULT result = DS_OK;
    DWORD flags = 0;
    DWORD status;

    if (!m_initialised || m_playing == 32)
        return -1;

    int i = 0;
    while (m_slots[i].id != 0 && i < 32)
        i++;

    SoundSlot* slot = &m_slots[i];

    buffer->GetStatus(&status);
    if (status & DSBSTATUS_PLAYING)
    {
        result = m_directSound->DuplicateSoundBuffer(buffer, &slot->buffer);
        slot->sample = sample;
        sample->m_useCount++;
    }
    else
    {
        slot->buffer = buffer;
        slot->sample = NULL;
    }

    if (result == DS_OK)
    {
        if (loop)
            flags = DSBPLAY_LOOPING;
        slot->buffer->SetVolume(volume);
        slot->buffer->SetPan(pan);
        if (slot->buffer->Play(0, 0, flags) == DS_OK)
        {
            slot->id = ++m_nextId;
            m_playing++;
        }
    }

    slot->controlled = FALSE;
    slot->fadeStep = 0;
    return i;
}

// Stops every playing sound and forgets any queued ones.
// 0x00402860
void SoundManager::StopAll()
{
    // m_initialised is the BOOL (4-byte int) at +0x294, tested against 0 as a 32-bit value.
    if (m_initialised) {
        ClearQueue();
        // m_playing is the int (4 bytes) at +0x00c, tested against 0 as a 32-bit value.
        if (m_playing != 0) {
            int i = 0;
            do {
                int next = i + 1;
                // FUN_004029e0 at 0x004029e0: identified as SoundManager::StopSlot(int) by inference
                // (called once per slot index, matches the project's StopSlot semantics).
                StopSlot(i);
                i = next;
            } while (i < 32); // 32 == 0x20 in the binary: the number of entries in m_slots[]
        }
    }
}

// Deletes all queued (delayed) sounds.
// 0x00402890
void SoundManager::ClearQueue()
{
    int i = 0;
    if (0 < m_queue.GetSize()) {
        do {
            QueuedSound* q = (QueuedSound*)m_queue.GetAt(i);
            if (q != NULL)
                delete q;
            i++;
        } while (i < m_queue.GetSize());
    }
    m_queue.SetSize(0, -1);
}

// Called from Update: counts down each queued sound's delay, and plays and
// removes those whose delay has run out. Walks the list backwards so removing
// an entry does not disturb the ones still to visit.
// 0x004028e0
void SoundManager::UpdateQueue()
{
    QueuedSound* q;
    int i = m_queue.GetSize();
    do {
        i--;
        if (i < 0) {
            return;
        }
        while (true) {
            q = (QueuedSound*)m_queue.GetAt(i);
            if (0 < q->m_delay)
                break;
            // With delay 0 this plays at once (it does not re-queue).
            PlayOrQueue(q->m_id, 0, q->m_volume, q->m_pan);
            if (q != NULL)
                delete q;
            m_queue.RemoveAt(i, 1);
            i--;
            if (i < 0) {
                return;
            }
        }
        q->m_delay = q->m_delay - 1;
    } while (true);
}

// ---- queue 4 (Sound B) members follow here ----
// Housekeeping, called every 90 ms: plays queued sounds that are due, frees
// slots whose sound has finished (unless the owner holds the handle, as for
// the looping music), and lowers the volume of fading sounds, stopping them
// when they are nearly silent (below -99.99 dB).
// 0x00402940
void SoundManager::Update()
{
    if (m_initialised) {
        UpdateQueue();
        if (m_playing != 0) {
            int i = 0;
            do {
                SoundSlot* slot = &m_slots[i];
                if (slot->id != 0) {
                    IDirectSoundBuffer* buffer = slot->buffer;
                    DWORD status;
                    buffer->GetStatus(&status);
                    if (!(status & DSBSTATUS_PLAYING)) {
                        if (!slot->controlled)
                            StopSlot(i);
                    } else if (slot->fadeStep != 0) {
                        long volume;
                        buffer->GetVolume(&volume);
                        volume += slot->fadeStep;
                        if (volume < -9999)
                            StopSlot(i);
                        else
                            buffer->SetVolume(volume);
                    }
                }
                i++;
            } while (i < 32);
        }
    }
}

// Stops the sound in one slot and frees the slot (and its duplicate buffer, if any).
// 0x004029e0
void SoundManager::StopSlot(int slot)
{
    if (m_playing != 0 && m_initialised) {
        SoundSlot* s = &m_slots[slot];
        if (s->id != 0) {
            s->id = 0;
            s->buffer->Stop();
            if (s->sample != NULL) {
                s->buffer->Release();
                s->sample->m_useCount--;
            }
            m_playing--;
        }
    }
}

// Removes a sample from memory: first stops the slots playing duplicates of
// it that have already finished, then releases its buffer and deletes it.
// (Duplicates still playing keep a pointer to the deleted sample; the existing
// QUIRK note in the header mentions this. The callers make sure no duplicate is
// playing: FlushCache stops everything first and MakeRoom only picks unused
// samples, so it does no harm in this program.)
// 0x00402a40
void SoundManager::DeleteSample(Sample* sample)
{
    if (sample != NULL) {
        if (0 < sample->m_useCount) {
            for (int i = 0; i < 32; i++) {
                if (m_slots[i].id != 0 && m_slots[i].sample == sample) {
                    DWORD status = 0;
                    m_slots[i].buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0)
                        StopSlot(i);
                }
            }
        }
        if (sample->m_buffer != NULL) {
            sample->m_buffer->Release();
            sample->m_buffer = NULL;
        }
        if (sample != NULL)
            delete sample;
    }
}

// Empties the cache and sets its size limit (in KB; the app uses 64 KB).
// 0x00402ac0
void SoundManager::SetCacheSize(int kilobytes)
{
    FlushCache();
    m_cacheSize = kilobytes << 10;
    m_cacheUsed = 0;
    m_clock = 0;
}

// Stops all sounds and deletes every cached sample.
// 0x00402af0
int SoundManager::FlushCache()
{
    int i = 0;
    if (m_initialised != 0) {
        StopAll();
        if (0 < m_cacheSize) {
            if (0 < m_samples.GetSize()) {
                do {
                    DeleteSample((Sample*)m_samples.GetAt(i));
                    i++;
                } while (i < m_samples.GetSize());
            }
            m_samples.SetSize(0, -1);
        }
    }
    m_cacheUsed = 0;
    return 0;
}

// Removes cached sample number "index" and deducts its size from the cache total.
// 0x00402b60
int SoundManager::RemoveSample(int index)
{
    if (m_samples.GetSize() < index) {
        return 3;
    }
    Sample* sample = (Sample*)m_samples.GetAt(index);
    m_cacheUsed = m_cacheUsed - sample->m_size;
    DeleteSample(sample);
    m_samples.RemoveAt(index, 1);
    return 0;
}

// Makes room in the cache for "bytes" more bytes by evicting the least recently
// used samples that are not playing. Returns 2 if the sound can never fit, or
// if nothing more can be evicted; 0 when there is room.
// 0x00402bb0
int SoundManager::MakeRoom(int bytes)
{
    if (m_cacheSize < bytes)
        return 2;

    BOOL full = FALSE;
    int room = m_cacheSize - m_cacheUsed;
    while (room < bytes) {
        if (full)
            return 2;

        int oldest = 0x7fffffff;
        int i = 0;
        int index = -1;
        if (0 < m_samples.GetSize()) {
            do {
                Sample* s = (Sample*)m_samples.GetAt(i);
                if (s->m_lastUsed < oldest) {
                    BYTE status[4];
                    // Bit 0 of the status is DSBSTATUS_PLAYING.
                    s->m_buffer->GetStatus((DWORD*)status);
                    if ((status[0] & 1) == 0 && s->m_useCount == 0) {
                        oldest = s->m_lastUsed;
                        index = i;
                    }
                }
                i++;
            } while (i < m_samples.GetSize());
        }
        if (index == -1)
            full = TRUE;
        else
            RemoveSample(index);

        room = m_cacheSize - m_cacheUsed;
    }
    if (full)
        return 2;

    // Ask DirectSound to defragment its sound memory.
    m_directSound->Compact();
    return 0;
}

// Size of the .wav file in bytes (used as an estimate of the memory needed), 0 if missing.
// 0x00402cb0
int SoundManager::SampleFileSize(DWORD id)
{
    CFile file;
    if (!file.Open(SoundPath(id), CFile::modeRead | CFile::shareExclusive | CFile::shareDenyWrite, NULL))
        return 0;
    return (int)file.GetLength();
}

// Returns the sample for an id: from the cache if already loaded (marking it
// as just used), otherwise loads it after making room. NULL if it cannot be had.
// 0x00402d50
Sample* SoundManager::GetSample(DWORD id)
{
    int i = 0;
    BOOL found = FALSE;
    Sample* sample;
    do {
        if (m_samples.GetSize() <= i)
            break;
        sample = (Sample*)m_samples.GetAt(i);
        if (sample->m_id == id)
            found = TRUE;
        else
            i = i + 1;
    } while (!found);
    if (found) {
        sample->m_lastUsed = m_clock;
        m_clock = m_clock + 1;
        return sample;
    }
    int result = MakeRoom(SampleFileSize(id));
    if (result != 0)
        return NULL;
    sample = LoadSample(id);
    if (sample != NULL) {
        m_samples.SetAtGrow(m_samples.GetSize(), sample);
        m_cacheUsed = m_cacheUsed + sample->m_size;
    }
    return sample;
}

// Loads a sound into the cache without playing it. 0 = OK, 3 = failed, 6 = sound off.
// 0x00402e00
int SoundManager::Preload(DWORD id)
{
    if (m_muted == 0 && m_initialised != 0) {
        Sample* sample = GetSample(id);
        // Branch-free way of writing: sample == NULL ? 3 : 0.
        return -(sample == NULL) & 3;
    }
    return 6;
}

// Plays a one-off sound now (delay 0) or after "delay" Update calls. The
// caller gets no handle: the slot is freed automatically when it ends.
// 0x00402e30
int SoundManager::PlayOrQueue(DWORD id, int delay, int volume, int pan)
{
    if (m_muted != 0 || m_initialised == 0)
        return 6;

    if (delay == 0) {
        Sample* sample = GetSample(id);
        if (sample == NULL)
            return 3;
        int slot = StartSlot(sample, volume, pan, FALSE);
        return slot == -1 ? 3 : 0;
    }

    int result = Preload(id);
    if (result == 0) {
        QueuedSound* q = new QueuedSound;
        q->m_id = id;
        q->m_delay = delay;
        q->m_volume = volume;
        q->m_pan = pan;
        m_queue.Add(q);
    }
    return result;
}

// Plays a sound the caller wants to control (e.g. the looping music): the slot
// number is returned in *handle and the slot is not freed automatically; the
// caller must call Stop. Returns 0 on success.
// 0x00402fc0
int SoundManager::Play(DWORD id, int* handle, int volume, int pan, BOOL looping)
{
    if (m_muted != 0 || m_initialised == 0)
        return 6;
    Sample* sample = GetSample(id);
    if (sample == NULL)
        return 3;
    int slot = StartSlot(sample, volume, pan, looping);
    *handle = slot;
    if (slot == -1)
        return 3;
    m_slots[slot].controlled = TRUE;
    return 0;
}

// Stops a sound started with Play, immediately or (fade TRUE) by fading it out
// over 15 Update calls.
// 0x00403040
int SoundManager::Stop(int handle, BOOL fade)
{
    if (m_muted != 0)
        return 6;
    if (handle < 0 || handle >= 32)
        return 4;
    m_slots[handle].controlled = FALSE;
    if (fade == 0) {
        StopSlot(handle);
        return 0;
    }
    long volume;
    m_slots[handle].buffer->GetVolume(&volume);
    // Step that brings the volume from its current level to -10000 (silence) in 15 steps.
    // REVIEW-QUIRK R-SCI-12: integer division: if the volume is already within 15
    // units of -10000 the step is 0, so the sound never fades and, being no longer
    // "controlled", is only freed when it ends by itself; a looping sound would
    // play on forever. The kit never stops with fade, so this is never reached.
    m_slots[handle].fadeStep = (-10000 - volume) / 15;
    return 0;
}
