// ---- Overview (plain English) ----
// The DirectSound player: loads .wav files into buffers, caches them (least recently used are dropped first),
// starts them in one of 32 slots, fades / stops them, and frees finished one-shot sounds in Update.
// Return codes used by the public calls: 0 = OK, 2 = no room in the cache, 3 = could not load / play,
// 4 = bad handle, 6 = sound is off (muted or DirectSound unavailable).
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") sound manager (reconstruction; the same source as Injector's, Score Kit's and Hatchery's, ported from applets/injector, re-keyed by archive/match/rekey_g1_4.py). Declarations: src/soundmanager.h. Sample: src/sample.cpp,
// SoundSlot: src/soundslot.cpp.
// Compiler-generated, not reconstructed as source: the scalar deleting destructors 0x0040b8d0 (SoundManager) / 0x0040c670
// (QueuedSound, its implicit destructor inline: ~CObject through 0x0040c6c9), the EH funclets of the constructor (0x0040b899 /
// 0x0040b8a7 ~CObArray, 0x0040b8bf ~CObject), the destructor (0x0040b968 / 0x0040b976 ~CObArray, 0x0040b98e ~CObject, called
// directly), LoadSample (0x0040bdbf operator delete of the new Sample, 0x0040be62 ~CFile), SampleFileSize (0x0040c45e ~CFile)
// and PlayOrQueue (0x0040c5d6 ~CObject, 0x0040c61e operator delete), the inline QueuedSound constructor in PlayOrQueue, and the
// inline strcmp / strcpy of LoadSample.
#include <windows.h>
#include <string.h>
#include "soundmanager.h"

// RE_CLASS(SoundManager)
// RE_HOOK(SoundManager, 0x0040b700)
// RE_HOOK(~SoundManager, 0x0040b8f0)
// RE_HOOK(SoundPath, 0x0040b9a0)
// RE_HOOK(LoadSample, 0x0040b9c0)
// RE_HOOK(StartSlot, 0x0040be70)
// RE_HOOK(StopAll, 0x0040bf80)
// RE_HOOK(ClearQueue, 0x0040bfb0)
// RE_HOOK(UpdateQueue, 0x0040c000)
// RE_HOOK(Update, 0x0040c060)
// RE_HOOK(StopSlot, 0x0040c100)
// RE_HOOK(DeleteSample, 0x0040c160)
// RE_HOOK(SetCacheSize, 0x0040c1e0)
// RE_HOOK(FlushCache, 0x0040c210)
// RE_HOOK(RemoveSample, 0x0040c280)
// RE_HOOK(MakeRoom, 0x0040c2d0)
// RE_HOOK(SampleFileSize, 0x0040c3d0)
// RE_HOOK(GetSample, 0x0040c470)
// RE_HOOK(Preload, 0x0040c520)
// RE_HOOK(PlayOrQueue, 0x0040c550)
// RE_HOOK(Play, 0x0040c6e0)
// RE_HOOK(Stop, 0x0040c760)

SoundManager* g_soundManager;                          // 0x004113e8
char SoundManager::s_soundPath[16] = "Sounds\\####.wav";  // 0x004115d8

// Opens DirectSound for the main window (priority level, so the format can be set) and switches the primary
// buffer to 22050 Hz, 16-bit stereo. If any step fails, sound stays off (m_initialised FALSE).
// 0x0040b700
SoundManager::SoundManager()
{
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

// Destructor: stops everything, frees the cached sounds and releases DirectSound. (m_primary is not released
// separately; releasing the device frees it.)
// 0x0040b8f0
SoundManager::~SoundManager()
{
    if (m_initialised) {
        StopAll();
        FlushCache();
        m_directSound->Release();
    }
}

// Builds "Sounds\XXXX.wav" from a 4-letter id (the id's bytes in memory order) in a shared static buffer.
// 0x0040b9a0
char* SoundManager::SoundPath(DWORD id)
{
    const char* p = (const char*)&id;
    int i = 0;
    do {
        char c = *p++;
        s_soundPath[i + 7] = c;
        i++;
    } while (i < 4);
    return s_soundPath;
}

// Reads a .wav file into a new static DirectSound buffer and wraps it in a Sample. NULL on any problem.
// 0x0040b9c0
Sample* SoundManager::LoadSample(DWORD id)
{
    if (!m_initialised)
        return NULL;
    CFile file;
    // (modeRead is 0, so this opens for reading; the two share flags are combined oddly but harmlessly)
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite))
        return NULL;
    // Sounds\<id>.wav: RIFF, WAVE, "fmt " (PCMWAVEFORMAT, longer chunks skipped), an optional "fact", then "data"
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
    // volume, pan and frequency control; static = the whole sound is loaded at once
    desc.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_STATIC;
    desc.dwBufferBytes = dataSize;
    desc.lpwfxFormat = (LPWAVEFORMATEX)&format;
    IDirectSoundBuffer* buffer;
    HRESULT result = m_directSound->CreateSoundBuffer(&desc, &buffer, NULL);
    if (result != DS_OK) {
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
    result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    if (result == DSERR_BUFFERLOST) {
        buffer->Restore();
        result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    }
    if (result != DS_OK)
        return NULL;  // (the buffer is not released)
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

// Starts a sample in the first free slot at the given volume and pan, looping or not. If the sample's own
// buffer is already playing, a duplicate buffer is made so both can sound. Returns the slot, -1 if none free.
// 0x0040be70
int SoundManager::StartSlot(Sample* sample, int volume, int pan, BOOL loop)
{
    IDirectSoundBuffer* buffer = sample->m_buffer;
    HRESULT result = DS_OK;
    DWORD flags = 0;
    DWORD status;

    if (!m_initialised || m_playing == 32) {
        return -1;
    }

    int i = 0;
    // (slot i is read before i < 32 is checked; m_playing == 32 above prevents running off the end)
    while (m_slots[i].id != 0 && i < 32) {
        i++;
    }

    SoundSlot* slot = &m_slots[i];

    buffer->GetStatus(&status);
    if (status & DSBSTATUS_PLAYING) {
        result = m_directSound->DuplicateSoundBuffer(buffer, &slot->buffer);
        slot->sample = sample;
        sample->m_useCount++;
    } else {
        slot->buffer = buffer;
        slot->sample = NULL;
    }

    // REVIEW-BUG R-FUN-22: if DuplicateSoundBuffer or Play fails, the slot is still returned as if the sound
    // were playing (callers report success), and after a failed duplicate the sample's m_useCount stays
    // raised for ever (the slot never gets an id, so StopSlot never lowers it): the cache can then never
    // evict that sample.
    if (result == DS_OK) {
        if (loop) {
            flags = DSBPLAY_LOOPING;
        }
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

// Clears the delay queue and stops every slot.
// 0x0040bf80
void SoundManager::StopAll()
{
    if (m_initialised) {
        ClearQueue();
        if (m_playing != 0) {
            for (int i = 0; i < 32; i++) {
                StopSlot(i);
            }
        }
    }
}

// Deletes every queued (delayed) sound.
// 0x0040bfb0
void SoundManager::ClearQueue()
{
    int i = 0;
    if (0 < m_queue.GetSize()) {
        do {
            QueuedSound* q = (QueuedSound*)m_queue.GetAt(i);
            if (q != NULL) {
                delete q;
            }
            i++;
        } while (i < m_queue.GetSize());
    }
    m_queue.SetSize(0, -1);
}

// One tick of the delay queue: plays and removes queued sounds whose delay ran out, counts the others down.
// 0x0040c000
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
            if (0 < q->m_delay) {
                break;
            }
            PlayOrQueue(q->m_id, 0, q->m_volume, q->m_pan);
            if (q != NULL) {
                delete q;
            }
            m_queue.RemoveAt(i, 1);
            i--;
            if (i < 0) {
                return;
            }
        }
        q->m_delay--;
    } while (true);
}

// Housekeeping, meant to be called regularly (CPropSheet's 90 ms timer; but see R-FUN-09): runs the queue, frees
// slots of finished sounds unless their owner holds a handle, and applies fade-outs.
// 0x0040c060
void SoundManager::Update()
{
    if (m_initialised != 0) {
        UpdateQueue();
        if (m_playing != 0) {
            int slot = 0;
            SoundSlot* s = &m_slots[0];
            do {
                if (s->id != 0) {
                    IDirectSoundBuffer* buffer = s->buffer;
                    DWORD status;
                    buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0) {
                        if (s->controlled == 0) {
                            StopSlot(slot);
                        }
                    } else if (s->fadeStep != 0) {
                        long volume;
                        buffer->GetVolume(&volume);
                        volume = volume + s->fadeStep;
                        if (volume < -9999) {
                            StopSlot(slot);
                        } else {
                            buffer->SetVolume(volume);
                        }
                    }
                }
                s++;
                slot++;
            } while (slot < 32);
        }
    }
}

// Stops the sound in one slot and frees the slot (and its duplicate buffer, if it had one).
// 0x0040c100
void SoundManager::StopSlot(int slot)
{
    if (m_playing != 0 && m_initialised != 0) {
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

// Removes a sample: stops its finished duplicates, releases its buffer and deletes it.
// 0x0040c160
void SoundManager::DeleteSample(Sample* sample)
{
    if (sample != NULL) {
        if (0 < sample->m_useCount) {
            int slot = 0;
            do {
                if (m_slots[slot].id != 0 && m_slots[slot].sample == sample) {
                    DWORD status;
                    m_slots[slot].buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0) {
                        StopSlot(slot);
                    }
                }
                slot = slot + 1;
            } while (slot < 32);
        }
        if (sample->m_buffer != NULL) {
            sample->m_buffer->Release();
            sample->m_buffer = NULL;
        }
        if (sample != NULL) {
            delete sample;
        }
    }
}

// Empties the cache and sets its size (in KB).
// 0x0040c1e0
void SoundManager::SetCacheSize(int kilobytes)
{
    FlushCache();
    m_cacheSize = kilobytes << 10;
    m_cacheUsed = 0;
    m_clock = 0;
}

// Stops all sounds and deletes every cached sample.
// 0x0040c210
int SoundManager::FlushCache()
{
    if (m_initialised) {
        StopAll();
        if (0 < m_cacheSize) {
            if (0 < m_samples.GetSize()) {
                int i = 0;
                do {
                    i++;
                    DeleteSample((Sample*)m_samples.GetAt(i - 1));
                } while (i < m_samples.GetSize());
            }
            m_samples.SetSize(0, -1);
        }
    }
    m_cacheUsed = 0;
    return 0;
}

// Removes cached sample number `index`, updating the bytes used.
// 0x0040c280
int SoundManager::RemoveSample(int index)
{
    // REVIEW-QUIRK R-FUN-23: off by one: index == size passes this test and reads one past the end of the
    // list. The only caller (MakeRoom) always passes a valid index.
    if (index > m_samples.GetSize()) {
        return 3;
    }
    Sample* sample = (Sample*)m_samples.GetAt(index);
    m_cacheUsed -= sample->m_size;
    DeleteSample(sample);
    m_samples.RemoveAt(index, 1);
    return 0;
}

// Frees cache space for `bytes`: evicts the least recently used samples that are not playing. 2 if impossible
// (the sound is bigger than the whole cache, or everything left is in use).
// 0x0040c2d0
int SoundManager::MakeRoom(int bytes)
{
    if (m_cacheSize < bytes) {
        return 2;
    }
    BOOL full = FALSE;
    int free = m_cacheSize - m_cacheUsed;
    while (free < bytes) {
        if (full) {
            return 2;
        }
        int oldest = 0x7fffffff;
        int i = 0;
        int index = -1;
        if (0 < m_samples.GetSize()) {
            do {
                Sample* s = (Sample*)m_samples.GetAt(i);
                DWORD status;
                if (s->m_lastUsed < oldest) {
                    s->m_buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0 && s->m_useCount == 0) {
                        oldest = s->m_lastUsed;
                        index = i;
                    }
                }
                i++;
            } while (i < m_samples.GetSize());
        }
        if (index == -1) {
            full = TRUE;
        } else {
            RemoveSample(index);
        }
        free = m_cacheSize - m_cacheUsed;
    }
    if (full) {
        return 2;
    }
    m_directSound->Compact();
    return 0;
}

// Size in bytes of Sounds\<id>.wav (0 if missing): used to make room before loading.
// 0x0040c3d0
int SoundManager::SampleFileSize(DWORD id)
{
    CFile file;
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL)) {
        return 0;
    }
    return file.GetLength();
}

// Finds a sample in the cache (marking it recently used) or loads it, making room first.
// 0x0040c470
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
            i = i + 1;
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
        m_samples.SetAtGrow(m_samples.GetSize(), sample);
        m_cacheUsed = m_cacheUsed + sample->m_size;
    }
    return sample;
}

// Loads a sound into the cache without playing it.
// 0x0040c520
int SoundManager::Preload(DWORD id)
{
    if (!m_muted && m_initialised) {
        return GetSample(id) == NULL ? 3 : 0;
    }
    return 6;
}

// Plays a one-off sound now (delay 0) or queues it for later. The slot is not returned: it frees itself.
// 0x0040c550
int SoundManager::PlayOrQueue(DWORD id, int delay, int volume, int pan)
{
    int result;

    if (m_muted == 0 && m_initialised != 0) {
        if (delay == 0) {
            Sample* sample = GetSample(id);
            if (sample == NULL) {
                result = 3;
            } else {
                int slot = StartSlot(sample, volume, pan, 0);
                result = (slot == -1) ? 3 : 0;
            }
        } else {
            result = Preload(id);
            if (result == 0) {
                QueuedSound* q = new QueuedSound;
                q->m_id = id;
                q->m_delay = delay;
                q->m_volume = volume;
                q->m_pan = pan;
                m_queue.Add(q);
            }
        }
    } else {
        result = 6;
    }
    return result;
}

// Plays a sound the caller keeps control of (e.g. looping music): *handle gets the slot, which stays reserved
// until Stop is called.
// 0x0040c6e0
int SoundManager::Play(DWORD id, int* handle, int volume, int pan, BOOL looping)
{
    if (m_muted != 0 || m_initialised == 0) {
        return 6;
    }
    Sample* sample = GetSample(id);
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

// Stops a controlled sound at once, or (fade) lowers its volume over the next 15 Update calls.
// 0x0040c760
int SoundManager::Stop(int handle, BOOL fade)
{
    if (m_muted != 0) {
        return 6;
    }
    if (handle < 0 || handle > 31) {
        return 4;
    }
    m_slots[handle].controlled = FALSE;
    if (fade == 0) {
        StopSlot(handle);
        return 0;
    }
    long volume;
    // (with fade, the slot is not checked to be in use: a stale handle reads a released buffer; the Funeral Kit
    // never fades)
    m_slots[handle].buffer->GetVolume(&volume);
    m_slots[handle].fadeStep = (-10000 - volume) / 15;
    return 0;
}
