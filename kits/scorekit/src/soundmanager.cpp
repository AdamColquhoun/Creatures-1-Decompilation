// ---- Overview (plain English) ----
// The kit's sound player, a copy of the game's DirectSound code. Sounds are named by 4-character ids and
// loaded from Sounds\<id>.wav into DirectSound buffers, which are kept in a cache (64 KB for Score Kit)
// and dropped least-recently-used first when space is needed. Up to 32 sounds play at once, each in a
// "slot"; a sound that is already playing is played again through a duplicate buffer. Play returns a
// slot handle the caller keeps (for looping sounds such as the kit's music) and stops with Stop;
// PlayOrQueue fires and forgets, optionally after a delay. Update (meant to run on a timer) frees
// finished slots, runs the delay queue and fades. Score Kit only plays its looping tune "kitp".
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) sound manager (reconstruction; the same source as Hatchery's). Declarations: src/soundmanager.h. Sample: src/sample.cpp,
// SoundSlot: src/soundslot.cpp.
// Compiler-generated, not reconstructed as source: the scalar deleting destructors 0x00405d40 (SoundManager) / 0x00406ae0
// (QueuedSound, its implicit destructor inline: ~CObject through 0x00406b39), the EH funclets of the constructor (0x00405d09 /
// 0x00405d17 ~CObArray, 0x00405d2f ~CObject), the destructor (0x00405dd8 / 0x00405de6 ~CObArray, 0x00405dfe ~CObject, called
// directly), LoadSample (0x0040622f operator delete of the new Sample, 0x004062d2 ~CFile), SampleFileSize (0x004068ce ~CFile)
// and PlayOrQueue (0x00406a46 ~CObject, 0x00406a8e operator delete), the inline QueuedSound constructor in PlayOrQueue, and the
// inline strcmp / strcpy of LoadSample.
#include <windows.h>
#include <string.h>
#include "soundmanager.h"

// RE_CLASS(SoundManager)
// RE_HOOK(SoundManager, 0x00405b70)
// RE_HOOK(~SoundManager, 0x00405d60)
// RE_HOOK(SoundPath, 0x00405e10)
// RE_HOOK(LoadSample, 0x00405e30)
// RE_HOOK(StartSlot, 0x004062e0)
// RE_HOOK(StopAll, 0x004063f0)
// RE_HOOK(ClearQueue, 0x00406420)
// RE_HOOK(UpdateQueue, 0x00406470)
// RE_HOOK(Update, 0x004064d0)
// RE_HOOK(StopSlot, 0x00406570)
// RE_HOOK(DeleteSample, 0x004065d0)
// RE_HOOK(SetCacheSize, 0x00406650)
// RE_HOOK(FlushCache, 0x00406680)
// RE_HOOK(RemoveSample, 0x004066f0)
// RE_HOOK(MakeRoom, 0x00406740)
// RE_HOOK(SampleFileSize, 0x00406840)
// RE_HOOK(GetSample, 0x004068e0)
// RE_HOOK(Preload, 0x00406990)
// RE_HOOK(PlayOrQueue, 0x004069c0)
// RE_HOOK(Play, 0x00406b50)
// RE_HOOK(Stop, 0x00406bd0)

SoundManager* g_soundManager;                          // 0x0040c340
char SoundManager::s_soundPath[16] = "Sounds\\####.wav";  // 0x0040c3d0

// Constructor: opens DirectSound, sets "priority" cooperation with the main window and switches the
// primary buffer to 22050 Hz, 16-bit stereo. If any step fails, m_initialised stays FALSE and every other
// call quietly does nothing.
// 0x00405b70
SoundManager::SoundManager()
{
    m_cacheSize = 0;
    m_cacheUsed = 0;
    m_clock = 0;
    m_initialised = FALSE;

    if (DirectSoundCreate(NULL, &m_directSound, NULL) != DS_OK)
        return;

    HWND hwnd = NULL;
    CWnd* mainWnd = AfxGetApp()->m_pMainWnd;
    if (mainWnd != NULL)
        hwnd = mainWnd->m_hWnd;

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

// Destructor: stops everything, empties the cache and closes DirectSound.
// REVIEW-QUIRK R-SCO-33: the primary buffer is never released (DirectSound frees it with the device), and
// if the constructor failed half way, the DirectSound object it did create is never released.
// 0x00405d60
SoundManager::~SoundManager()
{
    if (m_initialised) {
        StopAll();
        FlushCache();
        m_directSound->Release();
    }
}

// Returns "Sounds\<id>.wav": the id's 4 bytes are written over the "####". Uses one shared static
// buffer, so each call overwrites the previous result.
// 0x00405e10
char* SoundManager::SoundPath(DWORD id)
{
    int i = 0;
    do {
        s_soundPath[7 + i] = ((const char*)&id)[i];
        i++;
    } while (i < 4);
    return s_soundPath;
}

// Loads Sounds\<id>.wav into a new static DirectSound buffer and wraps it in a Sample. Reads the RIFF /
// WAVE header, the "fmt " chunk (skipping any extra format bytes), an optional "fact" chunk (assumed to be
// 4 bytes long), then the "data" chunk, which is copied into the buffer.
// 0x00405e30
Sample* SoundManager::LoadSample(DWORD id)
{
    if (!m_initialised) {
        return NULL;
    }

    CFile file;
    // The open mode combines two sharing flags (exclusive and deny-write) and no access flag; the result is
    // a read-only open.
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL)) {
        return NULL;
    }

    char tag[5] = "xxxx";
    PCMWAVEFORMAT format;
    memset(&format, 0, sizeof format);

    DWORD riffSize;
    DWORD formatSize;
    DWORD dataSize;

    file.Read(tag, 4);
    if (strcmp(tag, "RIFF") != 0) {
        return NULL;
    }

    file.Read(&riffSize, 4);
    file.Read(tag, 4);
    if (strcmp(tag, "WAVE") != 0) {
        return NULL;
    }

    file.Read(tag, 4);
    if (strcmp(tag, "fmt ") != 0) {
        return NULL;
    }

    file.Read(&formatSize, 4);
    file.Read(&format.wf.wFormatTag, 2);
    file.Read(&format.wf.nChannels, 2);
    file.Read(&format.wf.nSamplesPerSec, 4);
    file.Read(&format.wf.nAvgBytesPerSec, 4);
    file.Read(&format.wf.nBlockAlign, 2);
    file.Read(&format.wBitsPerSample, 2);

    if (formatSize > 16) {
        file.Seek(formatSize - 16, CFile::current);
    }

    file.Read(tag, 4);
    if (strcmp(tag, "fact") == 0) {
        file.Seek(8, CFile::current);
        file.Read(tag, 4);
    }

    if (strcmp(tag, "data") != 0) {
        return NULL;
    }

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
        // REVIEW-QUIRK R-SCO-34: the error text chosen here is never shown or logged (dead code); the function
        // just returns NULL. The buffer is not created, so nothing leaks here.
        char text[76];
        switch (result) {
        case DSERR_OUTOFMEMORY:
            strcpy(text, "Not enough memory");
            break;
        case DSERR_NOAGGREGATION:
            strcpy(text, "NO aggregation?");
            break;
        case DSERR_INVALIDPARAM:
            strcpy(text, "Invalid parameter");
            break;
        case DSERR_BADFORMAT:
            strcpy(text, "Wave format not supported");
            break;
        case DSERR_ALLOCATED:
            strcpy(text, "Resources already in use?");
            break;
        }
        return NULL;
    }

    void* part1;
    void* part2;
    DWORD size1;
    DWORD size2;

    result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    if (result == DSERR_BUFFERLOST) {
        buffer->Restore();
        result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    }
    // REVIEW-BUG R-SCO-35: if Lock fails, the DirectSound buffer created above is never released (leaks sound
    // memory). The file read results are not checked either, so a truncated .wav plays garbage at the end.
    if (result != DS_OK) {
        return NULL;
    }

    file.Read(part1, size1);
    if (part2 != NULL) {
        file.Read(part2, size2);
    }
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
// 0x004062e0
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

    // REVIEW-BUG R-SCO-36: when DuplicateSoundBuffer or Play fails, the slot number is still returned as if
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
// 0x004063f0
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

// Deletes every delayed sound waiting in the queue.
// 0x00406420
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

// Counts down the delayed sounds (walking the queue from the end) and starts those whose delay has run
// out, removing them from the queue.
// 0x00406470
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

// Housekeeping, meant to be called on a timer: plays due queued sounds, frees slots whose sound has
// finished (unless the caller still holds the handle) and moves fading sounds towards silence, stopping
// them below -9999. (In Score Kit this is never actually reached, see R-SCO-14 in propsheet.cpp.)
// 0x004064d0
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
                    buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0) {
                        if (m_slots[slot].controlled == 0) {
                            StopSlot(slot);
                        }
                    }
                    else if (m_slots[slot].fadeStep != 0) {
                        long volume;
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
            } while (slot < 32);
        }
    }
}

// Stops the sound in one slot and frees the slot; a duplicate buffer is released and the sample's use
// count lowered.
// 0x00406570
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

// Removes a sample from memory: first frees any finished slots that still use a duplicate of it, then
// releases its DirectSound buffer and deletes it.
// 0x004065d0
void SoundManager::DeleteSample(Sample* sample)
{
    if (sample != NULL) {
        if (0 < sample->m_useCount) {
            int i = 0;
            do {
                if (m_slots[i].id != 0 && m_slots[i].sample == sample) {
                    DWORD status;
                    m_slots[i].buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0) {
                        StopSlot(i);
                    }
                }
                i++;
            } while (i < 32);
        }
        // REVIEW-QUIRK R-SCO-37: duplicates of this sample that are still playing keep a pointer to it; when they
        // are stopped later, StopSlot lowers the use count in freed memory. FlushCache stops everything first and
        // MakeRoom skips samples in use, so it does not happen in practice.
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
// 0x00406650
void SoundManager::SetCacheSize(int kilobytes)
{
    FlushCache();
    m_cacheSize = kilobytes << 10;
    m_cacheUsed = 0;
    m_clock = 0;
}

// Stops all sounds and deletes every cached sample.
// 0x00406680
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

// Removes cache entry `index`, giving its bytes back to the cache.
// 0x004066f0
int SoundManager::RemoveSample(int index)
{
    // REVIEW-QUIRK R-SCO-38: the test should be index >= size; index == size would read one past the end.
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
// 0x00406740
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
        int i = 0;
        int index = -1;
        if (0 < m_samples.GetSize()) {
            do {
                Sample* sample = (Sample*)m_samples.GetAt(i);
                if (sample->m_lastUsed < oldest) {
                    DWORD status;
                    sample->m_buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0 && sample->m_useCount == 0) {
                        oldest = sample->m_lastUsed;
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
    }
    if (full) {
        return 2;
    }
    m_directSound->Compact();
    return 0;
}

// Size of Sounds\<id>.wav in bytes (0 if missing); used as the cache cost before loading (a little more
// than the sound data itself, because of the header).
// 0x00406840
int SoundManager::SampleFileSize(DWORD id)
{
    CFile file;
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite))
        return 0;
    return file.GetLength();
}

// Returns the cached sample for `id` (marking it as just used), or makes room and loads it.
// 0x004068e0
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
        m_clock++;
        return sample;
    }

    if (MakeRoom(SampleFileSize(id)) != 0) {
        return NULL;
    }

    sample = LoadSample(id);
    if (sample != NULL) {
        m_samples.Add(sample);
        m_cacheUsed += sample->m_size;
    }
    return sample;
}

// Loads a sound into the cache without playing it. 0 = ok, 3 = could not load, 6 = sound off.
// 0x00406990
int SoundManager::Preload(DWORD id)
{
    if (!m_muted && m_initialised) {
        return GetSample(id) == NULL ? 3 : 0;
    }
    return 6;
}

// Plays a sound once without giving out a handle: now if delay is 0, otherwise after `delay` Update calls.
// 0 = ok / queued, 3 = could not play, 6 = sound off.
// 0x004069c0
int SoundManager::PlayOrQueue(DWORD id, int delay, int volume, int pan)
{
    int result;

    if (m_muted == 0 && m_initialised != 0) {
        if (delay == 0) {
            Sample* sample = GetSample(id);
            if (sample == NULL) {
                result = 3;
            } else {
                result = (StartSlot(sample, volume, pan, FALSE) == -1) ? 3 : 0;
            }
        } else {
            result = Preload(id);
            if (result == 0) {
                QueuedSound* queued = new QueuedSound;
                queued->m_id = id;
                queued->m_delay = delay;
                queued->m_volume = volume;
                queued->m_pan = pan;
                m_queue.Add(queued);
            }
        }
    } else {
        result = 6;
    }
    return result;
}

// Plays a sound and gives the caller its slot handle (looping if asked), so it can be stopped later.
// 0 = playing, 3 = could not play, 6 = sound off.
// 0x00406b50
int SoundManager::Play(DWORD id, int* handle, int volume, int pan, BOOL looping)
{
    if (m_muted != 0 || m_initialised == 0) {
        return 6;
    }
    Sample* sample = GetSample(id);
    if (sample == NULL) {
        return 3;
    }
    *handle = StartSlot(sample, volume, pan, looping);
    if (*handle == -1) {
        return 3;
    }
    m_slots[*handle].controlled = TRUE;
    return 0;
}

// Stops the sound in slot `handle`, either at once or with a fade over about 15 Update calls.
// REVIEW-BUG R-SCO-39: the slot is not checked to still hold the caller's sound (the slot ids are never
// compared), so a stale handle can stop someone else's sound. Also, for a sound already within 14 units of
// silence the fade step works out to 0 and it never ends. (With fade the slot is also only freed by
// Update, which Score Kit never runs; Score Kit always stops without fade.)
// 0x00406bd0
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
    m_slots[handle].buffer->GetVolume(&volume);
    m_slots[handle].fadeStep = (-10000 - volume) / 15;
    return 0;
}
