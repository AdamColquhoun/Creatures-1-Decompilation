// ---- Overview (plain English) ----
// The Hatchery's sound player, a copy of the game's DirectSound code. Sounds are named by 4-character ids
// and loaded from Sounds\<id>.wav into DirectSound buffers, cached (128 KB for the Hatchery) and dropped
// least-recently-used first when space is needed. Up to 32 sounds play at once, each in a "slot"; a
// sound that is already playing is played again through a duplicate buffer. Play returns a slot handle
// for looping sounds (fan "hfan", scanner "hdsk", egg "hmle" / "hfml") that are stopped with Stop;
// PlayOrQueue fires and forgets ("hlgt", "hegg", "hslt"). Update, called on every view timer tick, frees
// finished slots, runs the delay queue and moves fading sounds towards silence.
// Hatchery.exe (Creatures 1 applet) sound manager (reconstruction). Declarations: src/soundmanager.h. Sample: src/sample.cpp,
// SoundSlot: src/soundslot.cpp.
// Compiler-generated, not reconstructed as source: the scalar deleting destructors 0x004062b0 (SoundManager) / 0x00407050
// (QueuedSound, its implicit destructor inline: ~CObject through 0x004070a9), the EH funclets of the constructor (0x00406279 /
// 0x00406287 ~CObArray, 0x0040629f ~CObject), the destructor (0x00406348 / 0x00406356 ~CObArray, 0x0040636e ~CObject, called
// directly), LoadSample (0x0040679f operator delete of the new Sample, 0x00406842 ~CFile), SampleFileSize (0x00406e3e ~CFile)
// and PlayOrQueue (0x00406fb6 ~CObject, 0x00406ffe operator delete), the inline QueuedSound constructor in PlayOrQueue, and the
// inline strcmp / strcpy of LoadSample.
#include <windows.h>
#include <string.h>
#include "soundmanager.h"

// RE_CLASS(SoundManager)
// RE_HOOK(SoundManager, 0x004060e0)
// RE_HOOK(~SoundManager, 0x004062d0)
// RE_HOOK(SoundPath, 0x00406380)
// RE_HOOK(LoadSample, 0x004063a0)
// RE_HOOK(StartSlot, 0x00406850)
// RE_HOOK(StopAll, 0x00406960)
// RE_HOOK(ClearQueue, 0x00406990)
// RE_HOOK(UpdateQueue, 0x004069e0)
// RE_HOOK(Update, 0x00406a40)
// RE_HOOK(StopSlot, 0x00406ae0)
// RE_HOOK(DeleteSample, 0x00406b40)
// RE_HOOK(SetCacheSize, 0x00406bc0)
// RE_HOOK(FlushCache, 0x00406bf0)
// RE_HOOK(RemoveSample, 0x00406c60)
// RE_HOOK(MakeRoom, 0x00406cb0)
// RE_HOOK(SampleFileSize, 0x00406db0)
// RE_HOOK(GetSample, 0x00406e50)
// RE_HOOK(Preload, 0x00406f00)
// RE_HOOK(PlayOrQueue, 0x00406f30)
// RE_HOOK(Play, 0x004070c0)
// RE_HOOK(Stop, 0x00407140)

SoundManager* g_soundManager;                          // 0x0040a040
char SoundManager::s_soundPath[16] = "Sounds\\####.wav";  // 0x0040a640

// Constructor: opens DirectSound, sets "priority" cooperation with the main window and switches the
// primary buffer to 22050 Hz, 16-bit stereo. If a step fails m_initialised stays FALSE and every other
// call quietly does nothing.
// 0x004060e0
SoundManager::SoundManager()
{
    m_cacheSize = 0;
    m_cacheUsed = 0;
    m_clock = 0;
    m_initialised = FALSE;

    if (DirectSoundCreate(NULL, &m_directSound, NULL) != DS_OK) {
        return;
    }

    if (m_directSound->SetCooperativeLevel(AfxGetApp()->m_pMainWnd->GetSafeHwnd(), DSSCL_PRIORITY) != DS_OK) {
        return;
    }

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof desc);
    desc.dwSize = sizeof desc;
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER;

    if (m_directSound->CreateSoundBuffer(&desc, &m_primary, NULL) != DS_OK) {
        return;
    }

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
        for (int i = 0; i < 32; i++) {
            m_slots[i].id = 0;
        }
        m_initialised = TRUE;
        m_muted = FALSE;
    } else {
        m_primary->GetFormat(&format, sizeof format, NULL);
    }
}

// Destructor: stops everything, empties the cache and closes DirectSound.
// REVIEW-QUIRK R-HAT-25: the primary buffer is never released (DirectSound frees it with the device), and
// if the constructor failed half way, the DirectSound object it did create is never released.
// 0x004062d0
SoundManager::~SoundManager()
{
    if (m_initialised) {
        StopAll();
        FlushCache();
        m_directSound->Release();
    }
}

// Returns "Sounds\<id>.wav": the id's 4 bytes are written over the "####" of one shared static buffer.
// 0x00406380
char* SoundManager::SoundPath(DWORD id)
{
    int i = 0;
    do {
        s_soundPath[i + 7] = ((const char*)&id)[i];
        i++;
    } while (i < 4);
    return s_soundPath;
}

// Loads Sounds\<id>.wav into a new static DirectSound buffer and wraps it in a Sample (see the chunk list
// below). The file read results are not checked.
// 0x004063a0
Sample* SoundManager::LoadSample(DWORD id)
{
    if (!m_initialised)
        return NULL;
    CFile file;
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

// Starts a sample in the first free slot with the given volume (-10000 silent .. 0 full) and pan; loop
// makes it repeat. If the sample's own buffer is already playing, a duplicate buffer is used and the
// sample's use count goes up. Returns the slot number, or -1 if DirectSound is off or all 32 are busy.
// 0x00406850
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
    // The i < 32 test comes after the slot is read, but m_playing < 32 guarantees a free slot before that.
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

    // REVIEW-BUG R-HAT-26: when DuplicateSoundBuffer or Play fails, the slot number is still returned as if
    // the sound were playing, although the slot stays free (id 0); Play then marks that free slot as
    // "controlled". After a failed duplicate the sample's use count stays raised, so the sample can never
    // be dropped from the cache.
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

// Stops every slot and empties the delay queue.
// 0x00406960
void SoundManager::StopAll()
{
    if (m_initialised) {
        ClearQueue();
        if (m_playing != 0) {
            for (int i = 0; i < 32; i++)
                StopSlot(i);
        }
    }
}

// Deletes every delayed sound waiting in the queue.
// 0x00406990
void SoundManager::ClearQueue()
{
    int i = 0;
    if (0 < m_queue.GetSize()) {
        do {
            QueuedSound* p = (QueuedSound*)m_queue.GetAt(i);
            if (p != NULL) {
                delete p;
            }
            i++;
        } while (i < m_queue.GetSize());
    }
    m_queue.SetSize(0, -1);
}

// Counts down the delayed sounds (walking the queue from the end) and starts those whose delay has run
// out, removing them from the queue.
// 0x004069e0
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
        q->m_delay = q->m_delay - 1;
    } while (true);
}

// Housekeeping on every timer tick: plays due queued sounds, frees slots whose sound has finished (unless
// the caller still holds the handle) and moves fading sounds towards silence, stopping them below -9999.
// 0x00406a40
void SoundManager::Update()
{
    if (m_initialised) {
        UpdateQueue();
        if (m_playing != 0) {
            int i = 0;
            do {
                SoundSlot* slot = &m_slots[i];
                if (slot->id != 0) {
                    DWORD status;
                    slot->buffer->GetStatus(&status);
                    if (!(status & DSBSTATUS_PLAYING)) {
                        if (!slot->controlled) {
                            StopSlot(i);
                        }
                    } else if (slot->fadeStep != 0) {
                        long volume;
                        slot->buffer->GetVolume(&volume);
                        volume += slot->fadeStep;
                        if (volume < -9999) {
                            StopSlot(i);
                        } else {
                            slot->buffer->SetVolume(volume);
                        }
                    }
                }
                i++;
            } while (i < 32);
        }
    }
}

// Stops the sound in one slot and frees the slot; a duplicate buffer is released and the sample's use
// count lowered.
// 0x00406ae0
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

// Removes a sample from memory: frees finished slots that still use a duplicate of it, then releases its
// DirectSound buffer and deletes it.
// 0x00406b40
void SoundManager::DeleteSample(Sample* sample)
{
    if (sample != NULL) {
        if (0 < sample->m_useCount) {
            for (int i = 0; i < 32; i++) {
                if (m_slots[i].id != 0 && m_slots[i].sample == sample) {
                    DWORD status;
                    m_slots[i].buffer->GetStatus(&status);
                    if (!(status & DSBSTATUS_PLAYING)) {
                        StopSlot(i);
                    }
                }
            }
        }
        // REVIEW-QUIRK R-HAT-27: duplicates of this sample that are still playing keep a pointer to it; when they
        // are stopped later, StopSlot lowers the use count in freed memory. FlushCache stops everything first
        // and MakeRoom skips samples in use, so it does not happen in practice.
        if (sample->m_buffer != NULL) {
            sample->m_buffer->Release();
            sample->m_buffer = NULL;
        }
        if (sample != NULL) {
            delete sample;
        }
    }
}

// Sets the cache size in kilobytes, emptying the cache first.
// 0x00406bc0
void SoundManager::SetCacheSize(int kilobytes)
{
    FlushCache();
    m_cacheSize = kilobytes << 10;
    m_cacheUsed = 0;
    m_clock = 0;
}

// Stops all sounds and deletes every cached sample.
// 0x00406bf0
int SoundManager::FlushCache()
{
    int i = 0;
    if (m_initialised) {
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

// Removes cache entry `index`, giving its bytes back to the cache.
// 0x00406c60
int SoundManager::RemoveSample(int index)
{
    // REVIEW-QUIRK R-HAT-28: the test should be index >= size; index == size would read one past the end.
    // The only caller (MakeRoom) always passes a valid index.
    if (index > m_samples.GetSize()) {
        return 3;
    }
    Sample* sample = (Sample*)m_samples.GetAt(index);
    m_cacheUsed -= sample->m_size;
    DeleteSample(sample);
    m_samples.RemoveAt(index, 1);
    return 0;
}

// Makes room for `bytes` more in the cache by dropping the least recently used samples that are not
// playing. Returns 0 on success, 2 if the sound is bigger than the whole cache or nothing more can go.
// 0x00406cb0
int SoundManager::MakeRoom(int bytes)
{
    if (m_cacheSize < bytes) {
        return 2;
    }
    BOOL full = FALSE;
    while (m_cacheSize - m_cacheUsed < bytes) {
        if (full) {
            return 2;
        }
        int oldest = 0x7fffffff;
        int index = -1;
        for (int i = 0; i < m_samples.GetSize(); i++) {
            Sample* s = (Sample*)m_samples.GetAt(i);
            if (s->m_lastUsed < oldest) {
                DWORD status;
                s->m_buffer->GetStatus(&status);
                if (!(status & DSBSTATUS_PLAYING) && s->m_useCount == 0) {
                    oldest = s->m_lastUsed;
                    index = i;
                }
            }
        }
        if (index == -1) {
            full = TRUE;
        } else {
            RemoveSample(index);
        }
    }
    if (full) {
        return 2;
    }
    m_directSound->Compact();
    return 0;
}

// Size of Sounds\<id>.wav in bytes (0 if missing): the cache cost charged before loading.
// 0x00406db0
int SoundManager::SampleFileSize(DWORD id)
{
    CFile file;
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL)) {
        return 0;
    }
    return file.GetLength();
}

// Returns the cached sample for `id` (marking it as just used), or makes room and loads it.
// 0x00406e50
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
    Sample* loaded = LoadSample(id);
    if (loaded != NULL) {
        m_samples.Add(loaded);
        m_cacheUsed = m_cacheUsed + loaded->m_size;
    }
    return loaded;
}

// Loads a sound into the cache without playing it. 0 = ok, 3 = could not load, 6 = sound off.
// 0x00406f00
int SoundManager::Preload(DWORD id)
{
    if (!m_muted && m_initialised) {
        return GetSample(id) == NULL ? 3 : 0;
    }
    return 6;
}

// Plays a sound once without giving out a handle: now if delay is 0, otherwise after `delay` Update calls.
// 0 = ok / queued, 3 = could not play, 6 = sound off.
// 0x00406f30
int SoundManager::PlayOrQueue(DWORD id, int delay, int volume, int pan)
{
    if (m_muted || !m_initialised) {
        return 6;
    }

    if (delay == 0) {
        Sample* sample = GetSample(id);
        if (sample == NULL) {
            return 3;
        }
        return StartSlot(sample, volume, pan, FALSE) == -1 ? 3 : 0;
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

// Plays a sound and gives the caller its slot handle (looping if asked), so it can be stopped later.
// 0 = playing, 3 = could not play, 6 = sound off.
// 0x004070c0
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

// Stops the sound in slot `handle`, either at once or by fading it out over about 15 Update calls.
// REVIEW-BUG R-HAT-29: the slot is not checked to still hold the caller's sound (the slot ids are never
// compared), so a stale handle can stop or fade someone else's sound. The Hatchery stops its egg sound
// with a fade and immediately reuses the handle variable for the next one, which is fine, but a sound
// already within 14 units of silence gets a fade step of 0 and never ends.
// 0x00407140
int SoundManager::Stop(int handle, BOOL fade)
{
    if (m_muted) {
        return 6;
    }
    if (handle < 0 || handle >= 32) {
        return 4;
    }
    m_slots[handle].controlled = FALSE;
    if (!fade) {
        StopSlot(handle);
        return 0;
    }
    long volume;
    m_slots[handle].buffer->GetVolume(&volume);
    m_slots[handle].fadeStep = (-10000 - volume) / 15;
    return 0;
}
