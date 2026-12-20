// ---- Overview (plain English) ----
// The DirectSound sound manager (see soundmanager.h for the big picture). It sets
// DirectSound up (22 kHz 16-bit stereo output), reads WAV files into sound buffers,
// keeps them in a size-limited cache, plays them in 32 slots (making a duplicate
// buffer when the same sound is already playing), runs delayed sounds and fades,
// and frees slots whose sound has ended. Called every world tick through Update().
// Creatures.exe (Creatures 1) sound manager (reconstruction). Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructors 0x0041be50 / 0x0041c0d0 / 0x0041cf80, the
// EH funclets (0x0041bece, 0x0041c09f-0x0041c0c5, 0x0041c16b-0x0041c191, 0x0041c5c0, 0x0041c663, 0x0041cd48, 0x0041cee5,
// 0x0041cf2d, 0x0041cfda) and the inline QueuedSound constructor in PlayOrQueue.
#include <windows.h>
#include <string.h>
#include "soundmanager.h"
#include "skeleton.h"  // MakeFilePath, IsFileLocal

// RE_CLASS(SoundManager)
// RE_HOOK(StopAll, 0x0041c7a0)
// RE_HOOK(ClearQueue, 0x0041c7d0)
// RE_HOOK(UpdateQueue, 0x0041c820)
// RE_HOOK(Update, 0x0041c880)
// RE_HOOK(StopSlot, 0x0041c930)
// RE_HOOK(DeleteSample, 0x0041c990)
// RE_HOOK(SetCacheSize, 0x0041ca20)
// RE_HOOK(FlushCache, 0x0041ca50)
// RE_HOOK(Mute, 0x0041cac0)
// RE_HOOK(Unmute, 0x0041cb00)
// RE_HOOK(RemoveSample, 0x0041cb30)
// RE_HOOK(MakeRoom, 0x0041cb90)
// RE_HOOK(GetSample, 0x0041cd50)
// RE_HOOK(Preload, 0x0041ce10)
// RE_HOOK(PlayOrQueue, 0x0041ce50)
// RE_HOOK(Play, 0x0041cff0)
// RE_HOOK(SetLevels, 0x0041d080)
// RE_HOOK(IsFinished, 0x0041d0e0)
// RE_HOOK(Stop, 0x0041d150)
// RE_HOOK(Sample, 0x0041bde0)
// RE_HOOK(~Sample, 0x0041be70)
// RE_HOOK(SoundSlot, 0x0041bee0)
// RE_HOOK(SoundManager, 0x0041bf00)
// RE_HOOK(~SoundManager, 0x0041c0f0)
// RE_HOOK(LoadSample, 0x0041c1a0)
// RE_HOOK(StartSlot, 0x0041c670)
// RE_HOOK(SampleFileSize, 0x0041cca0)

// An empty cache entry.
// 0x0041bde0
Sample::Sample()
{
    m_id = 0;
    m_size = 0;
    m_lastUsed = 0;
    m_useCount = 0;
    m_buffer = NULL;
}

// Frees the entry. Normally DeleteSample has already released the buffer and set it
// to NULL, so the plain delete below never runs.
// 0x0041be70
Sample::~Sample()
{
    if (m_buffer != NULL)
        delete m_buffer;  // (sic: a plain delete; DeleteSample has already released and cleared it)
}

// A free slot.
// 0x0041bee0
SoundSlot::SoundSlot()
{
    buffer = NULL;
    id = 0;
    sample = NULL;
    fadeStep = 0;
    controlled = FALSE;
}

// Starts DirectSound on the default sound card with "priority" access (so the game
// may set the output format), then switches the primary (output) buffer to 22050 Hz,
// 16-bit, stereo. Only if all of that works is the manager marked initialised;
// otherwise every later call does nothing and the game is silent.
// If a step fails, the objects already created are not released (a small leak in
// a case where the game runs silent anyway).
// 0x0041bf00
SoundManager::SoundManager()
{
    m_voice = 0;
    m_cacheSize = 0;
    m_cacheUsed = 0;
    m_clock = 0;
    m_initialised = FALSE;
    if (DirectSoundCreate(NULL, &m_directSound, NULL) != DS_OK)
        return;
    if (m_directSound->SetCooperativeLevel(AfxGetApp()->m_pMainWnd->GetSafeHwnd(), DSSCL_PRIORITY) != DS_OK)
        return;
    // the primary buffer plays 22 kHz 16-bit stereo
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
// 88200 = 22050 samples * 4 bytes (2 channels x 2 bytes); nBlockAlign 4 = one stereo sample.
    format.nAvgBytesPerSec = 88200;
    format.nBlockAlign = 4;
    format.wBitsPerSample = 16;
    if (m_primary->SetFormat(&format) == DS_OK) {
        m_playing = 0;
        m_nextId = 1;
        for (int i = 0; i < 32; i++)
            m_slots[i].id = 0;
        m_initialised = TRUE;
        m_muted = FALSE;
    } else {
        m_primary->GetFormat(&format, sizeof format, NULL);
    }
}

// Stops everything, empties the cache and releases DirectSound.
// 0x0041c0f0
SoundManager::~SoundManager()
{
    if (m_initialised) {
        StopAll();
        FlushCache();
        m_directSound->Release();
    }
}

// Reads <id>.wav (user's Sounds folder first, then the main one) into a new
// DirectSound buffer and wraps it in a Sample. Returns NULL if the file is missing,
// is not a plain RIFF/WAVE file, or DirectSound refuses it.
// WAV layout read here: "RIFF" size "WAVE", "fmt " chunk (format tag, channels,
// sample rate, bytes/sec, block align, bits/sample; any extra format bytes are
// skipped), an optional 12-byte "fact" chunk, then "data" size and the audio bytes.
// No other chunk may come in between.
// 0x0041c1a0
Sample* SoundManager::LoadSample(DWORD id)
{
    if (!m_initialised)
        return NULL;
    CFile file;
    if (!file.Open(MakeFilePath(id, "wav", 1, IsFileLocal(id, "wav", 1, TRUE)), CFile::shareExclusive | CFile::shareDenyWrite))
        return NULL;
    // <id>.wav: RIFF, WAVE, "fmt " (PCMWAVEFORMAT, longer chunks skipped), an optional "fact", then "data"
    char tag[5] = "xxxx";
    DWORD riffSize;
    PCMWAVEFORMAT format;
    DWORD formatSize;
    memset(&format, 0, sizeof format);
    file.Read(tag, 4);
    if (strcmp(tag, "RIFF") != 0)
        return NULL;
    file.Read(&riffSize, 4);
    file.Read(tag, 4);
    if (strcmp(tag, "WAVE") != 0)
        return NULL;
    file.Read(tag, 4);
    if (strcmp(tag, "fmt ") != 0)
        return NULL;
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
// A static buffer (loaded once, played many times) with volume/pan/frequency control.
    desc.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_STATIC;
    desc.dwBufferBytes = dataSize;
    desc.lpwfxFormat = (LPWAVEFORMATEX)&format;
    IDirectSoundBuffer* buffer;
    HRESULT result = m_directSound->CreateSoundBuffer(&desc, &buffer, NULL);
    if (result != DS_OK) {
// The error text is filled in but never shown or logged (dead code).
        char error[76];
        switch (result) {
        case DSERR_OUTOFMEMORY: strcpy(error, "Not enough memory"); break;
        case DSERR_NOAGGREGATION: strcpy(error, "NO aggregation?"); break;
        case DSERR_INVALIDPARAM: strcpy(error, "Invalid parameter"); break;
        case DSERR_ALLOCATED: strcpy(error, "Resources already in use?"); break;
        case DSERR_BADFORMAT: strcpy(error, "Wave format not supported"); break;
        }
        return NULL;  // (the text is never shown)
    }
    void* part1;
    DWORD size1;
    void* part2;
    DWORD size2;
// Locking gives a pointer to the buffer's memory (possibly in two parts); copy the
// audio straight from the file into it.
    result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    if (result == DSERR_BUFFERLOST) {
        buffer->Restore();
        result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    }
// REVIEW-BUG R-GE-28: here (and on the Lock retry) the failure path returns without
// releasing the sound buffer created above, leaking it (sound card memory).
    if (result != DS_OK)
        return NULL;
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

// Starts playing a sample in the first free slot, at the given volume and pan,
// optionally looping. If the sample's buffer is already playing, a duplicate
// buffer (sharing the same audio data) is made for this slot so both can play.
// Returns the slot number (the handle), or -1 if there is no free slot or no sound.
// The slot's id is set from m_nextId, a counter that only marks "in use".
// REVIEW-BUG R-GE-29: if DuplicateSoundBuffer or Play fails, the slot number is still
// returned as if the sound played, although the slot stays free (id 0). Play then
// marks that free slot as controlled. After a failed duplicate, the sample's
// m_useCount was already raised and is never lowered again, so the sample can
// never be dropped from the cache.
// 0x0041c670
int SoundManager::StartSlot(Sample* sample, int volume, int pan, BOOL loop)
{
    IDirectSoundBuffer* buffer = sample->m_buffer;
    HRESULT result = DS_OK;
    DWORD flags = 0;
    if (!m_initialised || m_playing == 32)
        return -1;
    if (m_playing > 32)
        return -1;
    // the first free slot
    int i = 0;
// (The loop reads m_slots[i].id before checking i < 32; safe only because
// m_playing < 32 guarantees a free slot.)
    while (m_slots[i].id != 0 && i < 32)
        i++;
    SoundSlot* slot = &m_slots[i];
    DWORD status;
    buffer->GetStatus(&status);
    if (status & DSBSTATUS_PLAYING) {
        // the sample is already playing: play a duplicate of its buffer
        result = m_directSound->DuplicateSoundBuffer(buffer, &slot->buffer);
        slot->sample = sample;
        sample->m_useCount++;
    } else {
        slot->buffer = buffer;
        slot->sample = NULL;
    }
    if (result == DS_OK) {
        if (loop)
            flags = DSBPLAY_LOOPING;
        slot->buffer->SetVolume(volume);
        slot->buffer->SetPan(pan);
        if (slot->buffer->Play(0, 0, flags) == DS_OK) {
            slot->id = ++m_nextId;
            m_playing++;
        }
    }
    slot->controlled = FALSE;
    slot->fadeStep = 0;
    return i;
}

// Size of <id>.wav in bytes (whole file, header included), 0 if it can't be opened.
// Used to make room in the cache before loading; slightly more than the audio size
// that the cache later counts.
// 0x0041cca0
int SoundManager::SampleFileSize(DWORD id)
{
    CFile file;
    if (!file.Open(MakeFilePath(id, "wav", 1, IsFileLocal(id, "wav", 1, TRUE)), CFile::shareExclusive | CFile::shareDenyWrite))
        return 0;
    return file.GetLength();
}

// Stops every sound and drops all delayed ones (used when the world pauses or the
// window loses focus).
// 0x0041c7a0
void SoundManager::StopAll()
{
    if (m_initialised) {
        ClearQueue();
        if (m_playing != 0) {
            int slot = 0;
            do {
                StopSlot(slot);
                slot++;
            } while (slot < 32);
        }
    }
}

// Deletes every delayed sound waiting in the queue.
// 0x0041c7d0
void SoundManager::ClearQueue()
{
    int i = 0;
    if (0 < m_queue.GetSize()) {
        do {
            QueuedSound* queued = (QueuedSound*)m_queue.GetAt(i);
            if (queued != NULL) {
                delete queued;
            }
            i++;
        } while (i < m_queue.GetSize());
    }
    m_queue.SetSize(0, -1);
}

// Once per world tick: plays every queued sound whose delay has run out and removes
// it from the queue; counts the others down by one. Walks the queue backwards so
// removing entries does not skip any.
// 0x0041c820
void SoundManager::UpdateQueue()
{
    QueuedSound* queued;
    int i = m_queue.GetSize();
    do {
        i--;
        if (i < 0) {
            return;
        }
        while (true) {
            queued = (QueuedSound*)m_queue.GetAt(i);
            if (0 < queued->m_delay) {
                break;
            }
            PlayOrQueue(queued->m_id, 0, queued->m_volume, queued->m_pan);
            if (queued != NULL) {
                delete queued;
            }
            m_queue.RemoveAt(i, 1);
            i--;
            if (i < 0) {
                return;
            }
        }
        queued->m_delay = queued->m_delay - 1;
    } while (true);
}

// Once per world tick: runs the delayed-sound queue, then checks every busy slot.
// A one-off sound that has finished frees its slot (controlled sounds keep theirs
// until their owner stops them). A fading sound gets quieter by fadeStep and is
// stopped once it is practically silent (below -9999).
// 0x0041c880
void SoundManager::Update()
{
    if (m_initialised != 0) {
        UpdateQueue();
        if (m_playing != 0) {
            int slot = 0;
            do {
                if (m_slots[slot].id != 0) {
                    IDirectSoundBuffer* buffer = m_slots[slot].buffer;
                    DWORD status;
                    long volume;
                    buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0) {
                        if (m_slots[slot].controlled == 0) {
                            StopSlot(slot);
                        }
                    }
                    else if (m_slots[slot].fadeStep != 0) {
                        buffer->GetVolume(&volume);
                        volume = volume + m_slots[slot].fadeStep;
                        if (volume < -9999) {
                            StopSlot(slot);
                        }
                        else {
                            buffer->SetVolume(volume);
                        }
                    }
                }
                slot++;
            } while (slot < 0x20);
        }
    }
}

// Stops the sound in a slot and frees the slot. A duplicate buffer is released
// (the original stays in the cache) and its sample's use count goes down.
// The slot's buffer pointer is left as it was (stale after the Release).
// 0x0041c930
void SoundManager::StopSlot(int slot)
{
    if (m_playing != 0 && m_initialised != 0) {
        SoundSlot* pSlot = &m_slots[slot];
        if (m_slots[slot].id != 0) {
            pSlot->id = 0;
            pSlot->buffer->Stop();
            if (pSlot->sample != NULL) {
                pSlot->buffer->Release();
                pSlot->sample->m_useCount--;
            }
            m_playing--;
        }
    }
}

// Removes a sample from memory: stops every slot playing it (copies first, then the
// original buffer), releases its buffer and deletes the Sample.
// 0x0041c990
void SoundManager::DeleteSample(Sample* sample)
{
    int i;

    if (sample != NULL) {
        if (0 < sample->m_useCount) {
            i = 0;
            do {
                if (m_slots[i].id != 0 && m_slots[i].sample == sample) {
                    StopSlot(i);
                }
                i++;
            } while (i < 32);
        }
        if (sample->m_buffer != NULL) {
            i = 0;
            do {
                if (m_slots[i].id != 0 && m_slots[i].buffer == sample->m_buffer) {
                    StopSlot(i);
                }
                i++;
            } while (i < 32);
            sample->m_buffer->Release();
            sample->m_buffer = NULL;
        }
        if (sample != NULL) {
            delete sample;
        }
    }
}

// Empties the cache and sets its size (in kilobytes; the game uses 512).
// 0x0041ca20
void SoundManager::SetCacheSize(int kilobytes)
{
    FlushCache();
    m_cacheSize = kilobytes << 10;
    m_cacheUsed = 0;
    m_clock = 0;
}

// Stops everything and deletes all cached samples.
// 0x0041ca50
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
            m_samples.RemoveAll();
        }
    }
    m_cacheUsed = 0;
    return 0;
}

// Turns sound off (the game window lost focus, ...): stops everything, and further
// play requests are refused with 6 until Unmute.
// 0x0041cac0
int SoundManager::Mute()
{
    if (m_muted == 0 && m_initialised != 0) {
        StopAll();
        m_muted = 1;
        return 0;
    }
    return 6;
}

// Turns sound back on (sounds that were stopped are not restarted).
// 0x0041cb00
int SoundManager::Unmute()
{
    if (m_muted != 0 && m_initialised != 0) {
        m_muted = 0;
    }
    return 0;
}

// Drops cached sample number index and takes its size off the cache total.
// Returns 3 for a bad index.
// REVIEW-QUIRK R-GE-30: the check should be index >= size; index == size slips
// through and reads one past the end of the list. The only caller (MakeRoom) always
// passes a valid index, so it never happens.
// 0x0041cb30
int SoundManager::RemoveSample(int index)
{
    // Guard kept as in the Ghidra C: the early return is the fall-through at
    // 0x41cb42 (P-code CBRANCH orientation is flipped by block structuring).
    if (m_samples.GetSize() < index) {
        return 3;
    }
    Sample* sample = (Sample*)m_samples.GetAt(index);
    m_cacheUsed = m_cacheUsed - sample->m_size;
    DeleteSample(sample);
    m_samples.RemoveAt(index, 1);
    return 0;
}

// Makes room in the cache for a sound of `bytes` bytes by dropping the least
// recently used samples that are not playing. Returns 0 on success, 2 if the sound
// is bigger than the whole cache or not enough can be dropped (everything left is
// playing). On success, asks DirectSound to tidy its memory (Compact).
// 0x0041cb90
int SoundManager::MakeRoom(int bytes)
{
    if (m_cacheSize < bytes) {
        return 2;
    }
    BOOL full = FALSE;
    int freeBytes = m_cacheSize - m_cacheUsed;
    while (freeBytes < bytes) {
        if (full) {
            return 2;
        }
        int oldest = 0x7fffffff;
        int i = 0;
        int index = -1;
        if (0 < m_samples.GetSize()) {
            do {
                Sample* sample = (Sample*)m_samples.GetAt(i);
                DWORD status;
                if (sample->m_lastUsed < oldest &&
                    (sample->m_buffer->GetStatus(&status), (status & DSBSTATUS_PLAYING) == 0) &&
                    sample->m_useCount == 0) {
                    oldest = sample->m_lastUsed;
                    index = i;
                }
                i++;
            } while (i < m_samples.GetSize());
        }
        if (index == -1) {
            full = TRUE;
        } else {
            RemoveSample(index);
        }
        freeBytes = m_cacheSize - m_cacheUsed;
    }
    if (full) {
        return 2;
    }
    m_directSound->Compact();
    return 0;
}

// Returns the cached sample for id (marking it as just used), or loads it, making
// room in the cache first. NULL if it can't be loaded or there is no room.
// 0x0041cd50
Sample* SoundManager::GetSample(DWORD id)
{
    int i = 0;
    BOOL found = FALSE;
    Sample* sample;

    do {
        if (m_samples.GetSize() <= i) {
            break;
        }
        sample = (Sample*)m_samples.GetAt(i);
        if (sample->m_id == id) {
            found = TRUE;
        } else {
            i++;
        }
    } while (!found);

    if (found) {
        sample->m_lastUsed = m_clock;
        m_clock = m_clock + 1;
        return sample;
    }

    int size = SampleFileSize(id);
    if (MakeRoom(size) != 0) {
        return NULL;
    }

    sample = LoadSample(id);
    if (sample != NULL) {
        m_samples.Add(sample);
        m_cacheUsed = m_cacheUsed + sample->m_size;
    }
    return sample;
}

// Loads a sound into the cache ahead of time (CAOS), so it starts without delay later.
// 0 = loaded, 3 = failed, 6 = sound off.
// 0x0041ce10
int SoundManager::Preload(DWORD id)
{
    if (!m_muted && m_initialised) {
        return GetSample(id) == NULL ? 3 : 0;
    }
    return 6;
}

// Plays a one-off sound now (delay 0), or queues it to play after `delay` world ticks
// (loading it now). The slot frees itself when the sound ends.
// 0x0041ce50
int SoundManager::PlayOrQueue(DWORD id, int delay, int volume, int pan)
{
    // m_voice +0x2ac, m_muted +0x2b0, m_initialised +0x294, m_queue +0x298
// The "Sonic" joke voice, if set, replaces every sound id.
    DWORD sound = m_voice;
    if (m_voice == 0) {
        sound = id;
    }
    if (m_muted == 0 && m_initialised != 0) {
        if (delay == 0) {
            Sample* sample = GetSample(sound);
            if (sample == NULL) {
                return 3;
            }
            return StartSlot(sample, volume, pan, FALSE) == -1 ? 3 : 0;
        }
        int result = Preload(sound);
        if (result == 0) {
            // QueuedSound : CObject, 0x14 bytes: id +4, delay +8, volume +0xc, pan +0x10
            QueuedSound* queued = new QueuedSound;
            queued->m_id = sound;
            queued->m_delay = delay;
            queued->m_volume = volume;
            queued->m_pan = pan;
            // inline CObArray::Add: SetAtGrow(m_nSize, queued) (ordinal 5191)
            m_queue.Add(queued);
        }
        return result;
    }
    return 6;
}

// Starts a controlled sound (optionally looping) and gives its slot number back in
// *handle (-1 on failure). The caller must stop it with Stop; the slot is not freed
// automatically when the sound ends.
// 0x0041cff0
int SoundManager::Play(DWORD id, int* handle, int volume, int pan, BOOL looping)
{
    DWORD sound = m_voice;
    if (m_voice == 0) {
        sound = id;
    }
    if (m_muted != 0 || m_initialised == 0) {
        return 6;
    }
    Sample* sample = GetSample(sound);
    if (sample == NULL) {
        return 3;
    }
    int slot = StartSlot(sample, volume, pan, looping);
    *handle = slot;
    if (slot == -1) {
        return 3;
    }
    m_slots[slot].controlled = TRUE;
    return 0;
}

// Changes the volume and pan of a playing sound (e.g. as an object moves on screen).
// REVIEW-BUG R-GE-31: SetLevels, IsFinished and Stop take a bare slot number and never
// check that the slot still holds the caller's sound (the unique id kept in each slot
// is never compared). After StopAll / Mute (window loses focus, pause) an object's
// handle is stale: the slot may be empty, with a buffer pointer that was already
// released, or reused by another sound, which the object will then adjust or stop.
// 0x0041d080
int SoundManager::SetLevels(int handle, int volume, int pan)
{
    if (m_muted != 0) {
        return 6;
    }
    if (handle < 0 || handle > 31) {
        return 4;
    }
    m_slots[handle].buffer->SetVolume(volume);
    m_slots[handle].buffer->SetPan(pan);
    return 0;
}

// TRUE if the sound in this slot is no longer playing (or the slot is free, the
// handle is bad, or sound is off).
// 0x0041d0e0
BOOL SoundManager::IsFinished(int handle)
{
    DWORD status;

    if (m_muted != 0) {
        return TRUE;
    }
    if (handle < 0 || handle > 31) {
        return TRUE;
    }
    if (m_slots[handle].id != 0) {
        m_slots[handle].buffer->GetStatus(&status);
        if (status & DSBSTATUS_PLAYING) {
            return FALSE;
        }
    }
    return TRUE;
}

// Stops a controlled sound, at once or with a fade: the fade lowers the volume a
// fixed step each tick so it reaches silence in about 15 ticks, then Update frees
// the slot.
// 0x0041d150
int SoundManager::Stop(int handle, BOOL fade)
{
    long volume;

    if (m_muted != 0) {
        return 6;
    }
    if (handle < 0 || 31 < handle) {
        return 4;
    }
    m_slots[handle].controlled = 0;
    if (fade == 0) {
        StopSlot(handle);
        return 0;
    }
    m_slots[handle].buffer->GetVolume(&volume);
// REVIEW-BUG R-GE-32: if the sound is already within 14 units of silence
// (volume -9986 .. -10000), this division gives 0, so the volume never changes.
// The sound is then never stopped: a looping sound keeps its slot (inaudible) until
// the next StopAll.
    m_slots[handle].fadeStep = (-10000 - volume) / 15;
    return 0;
}
