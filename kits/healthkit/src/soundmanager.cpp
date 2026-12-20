// ---- Overview (plain English) ----
// The sound player (see soundmanager.h): setting up DirectSound (22 kHz 16-bit stereo), loading .wav
// files into buffers, the sample cache (least recently used samples are dropped to make room), the 32
// play slots, delayed sounds, fades, muting and per-sound volume / pan.
// In the Health Kit only Play / Stop (the looping "kith" tune) and SetCacheSize are used, and Update
// is never reached because of the timer id mix-up R-HLT-01 in propsheet.cpp.
//
// HealthKit.exe (Creatures 1 applet "Health Kit"), queues 4 / 5 (Sound A / Sound B; queue groups 3-5 prep, 2026-12-12): ported from
// applets/ownerskit src/soundmanager.cpp (its queues 3 / 4 scaffold, archive/refinstall-g3/src-scaffold) (read-only), every address
// re-keyed by the five segment deltas (Owner's Kit 0x00407630..0x0040793f -> 0x00408bc0 (+0x1590), 0x00407940..0x0040822f ->
// 0x00408f00 (+0x15c0), OwnersKit.exe 0x00408230..OwnersKit.exe 0x004082cf -> 0x00409810 (+0x15e0), 0x004082d0..OwnersKit.exe 0x004087af -> 0x00409900 (+0x1630),
// 0x004087b0..OwnersKit.exe 0x0040883f -> 0x00409eb0 (+0x1700)) and the data map (vtables OwnersKit.exe 0x0040eee0 / OwnersKit.exe 0x0040eef8 / 0x0040ef10 -> 0x00412cc0 /
// 0x00412cd8 / 0x00412cf0, CObject's 0x0040e1c0 -> 0x00412070, s_soundPath 0x004124c0 -> 0x00416478, g_soundManager 0x00412614 ->
// 0x00416274, DSOUND #1 0x0040cf5c -> 0x004107e0, CObject inline copies -> CDIBPal's file's 0x00401390..0x004013d0), checked against
// both programs' bytes by archive/match/verify_ported_g3_5.py (archive/logs/verify-ported-g3-5.log: all 24 members identical,
// masked). Health Kit adds the NEW members IsEnabled 0x004097f0, Mute 0x004098b0, Unmute 0x004098e0, SetLevels 0x00409de0, IsFinished
// 0x00409e40 (queue 5). Owner's Kit's header follows (its addresses re-keyed).
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sound manager (reconstruction; queues 3 / 4 scaffold, ticks 3-4 prep 2026-12-06): ported from applets/breederskit
// src/soundmanager.cpp / refs/sound/ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager (reconstruction; the same source as Injector's, Score Kit's and Hatchery's, ported from applets/injector, re-keyed by archive/match/rekey_g1_4.py). Declarations: src/soundmanager.h. Sample: src/sample.cpp,
// SoundSlot: src/soundslot.cpp.
// Compiler-generated, not reconstructed as source: the scalar deleting destructors 0x00408eb0 (SoundManager) / 0x00409cf0
// (QueuedSound, its implicit destructor inline: ~CObject through 0x00409d49), the EH funclets of the constructor (0x00408e79 /
// 0x00408e87 ~CObArray, 0x00408e9f ~CObject), the destructor (0x00408f78 / 0x00408f86 ~CObArray, 0x00408f9e ~CObject, called
// directly), LoadSample (0x004093cf operator delete of the new Sample, 0x00409472 ~CFile), SampleFileSize (0x00409ade ~CFile)
// and PlayOrQueue (0x00409c56 ~CObject, 0x00409c9e operator delete), the inline QueuedSound constructor in PlayOrQueue, and the
// inline strcmp / strcpy of LoadSample.
#include <windows.h>
#include <string.h>
#include "soundmanager.h"

// RE_CLASS(SoundManager)
// RE_HOOK(SoundManager, 0x00408ce0)
// RE_HOOK(~SoundManager, 0x00408f00)
// RE_HOOK(SoundPath, 0x00408fb0)
// RE_HOOK(LoadSample, 0x00408fd0)
// RE_HOOK(StartSlot, 0x00409480)
// RE_HOOK(StopAll, 0x00409590)
// RE_HOOK(ClearQueue, 0x004095c0)
// RE_HOOK(UpdateQueue, 0x00409610)
// RE_HOOK(Update, 0x00409670)
// RE_HOOK(StopSlot, 0x00409710)
// RE_HOOK(DeleteSample, 0x00409770)
// RE_HOOK(IsEnabled, 0x004097f0)
// RE_HOOK(SetCacheSize, 0x00409810)
// RE_HOOK(FlushCache, 0x00409840)
// RE_HOOK(Mute, 0x004098b0)
// RE_HOOK(Unmute, 0x004098e0)
// RE_HOOK(RemoveSample, 0x00409900)
// RE_HOOK(MakeRoom, 0x00409950)
// RE_HOOK(SampleFileSize, 0x00409a50)
// RE_HOOK(GetSample, 0x00409af0)
// RE_HOOK(Preload, 0x00409ba0)
// RE_HOOK(PlayOrQueue, 0x00409bd0)
// RE_HOOK(Play, 0x00409d60)
// RE_HOOK(SetLevels, 0x00409de0)
// RE_HOOK(IsFinished, 0x00409e40)
// RE_HOOK(Stop, 0x00409eb0)

SoundManager* g_soundManager;                          // 0x00416274
char SoundManager::s_soundPath[16] = "Sounds\\####.wav";  // 0x00416478

// Constructor: creates DirectSound for the main window, sets the primary buffer to 22050 Hz 16-bit
// stereo and clears the slots. Any failure leaves the manager uninitialised (every call does nothing).
// 0x00408ce0
SoundManager::SoundManager()
{
    m_cacheSize = 0;
    m_cacheUsed = 0;
    m_clock = 0;
    m_initialised = FALSE;
    // REVIEW-QUIRK R-HLT-16: m_muted is set only on the success path below. When DirectSound cannot be set
    // up (no sound card, or another program owns it), m_muted is left as whatever the heap held, and Play /
    // Stop test it before m_initialised. Harmless: with m_initialised FALSE both paths refuse anyway.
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

// Destructor: stops everything and frees the cache and the DirectSound objects.
// 0x00408f00
SoundManager::~SoundManager()
{
    if (m_initialised) {
        StopAll();
        FlushCache();
        m_directSound->Release();
    }
}

// Builds "Sounds\<id>.wav": the four id bytes are written over the "####" (id 0x6874696b = "kith").
// 0x00408fb0
char* SoundManager::SoundPath(DWORD id)
{
    int i = 0;
    do {
        s_soundPath[i + 7] = ((const char*)&id)[i];
        i++;
    } while (i < 4);
    return s_soundPath;
}

// Loads a .wav file into a new DirectSound buffer (parses the RIFF chunks, copies the sample data).
// 0x00408fd0
Sample* SoundManager::LoadSample(DWORD id)
{
    if (!m_initialised)
        return NULL;

    CFile file;
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL))
        return NULL;

    char tag[5] = "xxxx";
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
    desc.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_STATIC;
    desc.dwBufferBytes = dataSize;
    desc.lpwfxFormat = (LPWAVEFORMATEX)&format;

    IDirectSoundBuffer* buffer;
    HRESULT result = m_directSound->CreateSoundBuffer(&desc, &buffer, NULL);
    if (result != DS_OK) {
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
    DWORD size1;
    void* part2;
    DWORD size2;
    result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    if (result == DSERR_BUFFERLOST) {
        buffer->Restore();
        result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    }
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

// Starts a sample in a free slot at the given volume / pan, duplicating the buffer if the sample is
// already playing. Returns the slot number or -1.
// 0x00409480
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
    if (status & DSBSTATUS_PLAYING) {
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

// Stops every slot and empties the queue.
// 0x00409590
void SoundManager::StopAll()
{
    if (m_initialised != 0) {
        ClearQueue();
        if (m_playing != 0) {
            int slot = 0;
            int next;
            do {
                next = slot + 1;
                StopSlot(slot);
                slot = next;
            } while (next < 32);
        }
    }
}

// Empties the delayed-sound queue.
// 0x004095c0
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
    m_queue.RemoveAll();
}

// Counts down the delayed sounds and starts those whose delay ran out.
// 0x00409610
void SoundManager::UpdateQueue()
{
    int i = m_queue.GetSize();
    do {
        i--;
        if (i < 0)
            return;
        QueuedSound* q;
        while (true) {
            q = (QueuedSound*)m_queue.GetAt(i);
            if (0 < q->m_delay)
                break;
            PlayOrQueue(q->m_id, 0, q->m_volume, q->m_pan);
            if (q != NULL)
                delete q;
            m_queue.RemoveAt(i, 1);
            i--;
            if (i < 0)
                return;
        }
        q->m_delay = q->m_delay - 1;
    } while (true);
}

// Regular housekeeping: runs the queue, frees finished one-off slots, and steps fades (a fading slot
// is stopped once its volume drops below -99.99 dB).
// 0x00409670
void SoundManager::Update()
{
    if (m_initialised != 0) {
        UpdateQueue();
        if (m_playing != 0) {
            int slot = 0;
            do {
                SoundSlot* s = &m_slots[slot];
                if (s->id != 0) {
                    IDirectSoundBuffer* buffer = s->buffer;
                    DWORD status;
                    buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0) {
                        if (s->controlled == 0) {
                            StopSlot(slot);
                        }
                    }
                    else if (s->fadeStep != 0) {
                        long volume;
                        buffer->GetVolume(&volume);
                        volume = volume + s->fadeStep;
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

// Stops one slot and releases its duplicate buffer.
// 0x00409710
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

// Removes a sample from the cache, stopping its finished duplicates.
// 0x00409770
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
                slot++;
            } while (slot < 32);
        }
        if (sample->m_buffer != NULL) {
            sample->m_buffer->Release();
            sample->m_buffer = NULL;
        }
        delete sample;
    }
}

// TRUE when DirectSound works and sound is not muted.
// 0x004097f0
BOOL SoundManager::IsEnabled()
{
    if (this->m_initialised == 0 || this->m_muted != 0) {
        return 0;
    }
    return 1;
}

// Sets the sample cache size in kilobytes (flushing the cache).
// 0x00409810
void SoundManager::SetCacheSize(int kilobytes)
{
    FlushCache();
    m_cacheSize = kilobytes << 10;
    m_cacheUsed = 0;
    m_clock = 0;
}

// Empties the sample cache.
// 0x00409840
int SoundManager::FlushCache()
{
    if (m_initialised) {
        StopAll();
        if (0 < m_cacheSize) {
            int i = 0;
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

// Mutes: stops everything; further Play calls are refused.
// 0x004098b0
int SoundManager::Mute()
{
    if (!m_muted && m_initialised) {
        StopAll();
        m_muted = TRUE;
        return 0;
    }
    return 6;
}

// Unmutes.
// 0x004098e0
int SoundManager::Unmute()
{
    if (m_muted && m_initialised)
        m_muted = FALSE;
    return 0;
}

// Drops one cached sample.
// 0x00409900
int SoundManager::RemoveSample(int index)
{
    if (m_samples.GetSize() < index)
        return 3;
    Sample* sample = (Sample*)m_samples.GetAt(index);
    m_cacheUsed = m_cacheUsed - sample->m_size;
    DeleteSample(sample);
    m_samples.RemoveAt(index, 1);
    return 0;
}

// Drops least-recently-used samples until bytes more fit in the cache.
// 0x00409950
int SoundManager::MakeRoom(int bytes)
{
    if (m_cacheSize < bytes)
        return 2;

    BOOL full = FALSE;
    int available = m_cacheSize - m_cacheUsed;
    while (available < bytes) {
        if (full)
            return 2;

        int oldest = 0x7fffffff;
        int i = 0;
        int index = -1;
        if (0 < m_samples.GetSize()) {
            do {
                Sample* s = (Sample*)m_samples.GetAt(i);
                if (s->m_lastUsed < oldest) {
                    DWORD status;
                    s->m_buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0 && s->m_useCount == 0) {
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

        available = m_cacheSize - m_cacheUsed;
    }
    if (full)
        return 2;

    m_directSound->Compact();
    return 0;
}

// Size of the .wav file for an id.
// 0x00409a50
int SoundManager::SampleFileSize(DWORD id)
{
    CFile file;
    if (file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL) == 0) {
        return 0;
    }
    return (int)file.GetLength();
}

// Returns the cached sample for an id, loading it (and making room) if needed.
// 0x00409af0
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
            i++;
    } while (!found);
    if (found) {
        sample->m_lastUsed = m_clock;
        m_clock++;
        return sample;
    }
    if (MakeRoom(SampleFileSize(id)) != 0)
        return NULL;
    sample = LoadSample(id);
    if (sample != NULL) {
        m_samples.SetAtGrow(m_samples.GetSize(), sample);
        m_cacheUsed += sample->m_size;
    }
    return sample;
}

// Loads a sample into the cache without playing it.
// 0x00409ba0
int SoundManager::Preload(DWORD id)
{
    if (!m_muted && m_initialised) {
        Sample* sample = GetSample(id);
        return sample == NULL ? 3 : 0;
    }
    return 6;
}

// Plays a one-off sound now, or after delay Update ticks.
// 0x00409bd0
int SoundManager::PlayOrQueue(DWORD id, int delay, int volume, int pan)
{
    if (m_muted == 0 && m_initialised != 0) {
        if (delay == 0) {
            Sample* sample = GetSample(id);
            if (sample == NULL)
                return 3;
            return StartSlot(sample, volume, pan, 0) == -1 ? 3 : 0;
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
    return 6;
}

// Plays a sound the caller controls: the slot number goes to *handle for SetLevels / Stop. Returns 0 on
// success, 3 when the sound could not be started, 6 when muted or uninitialised.
// 0x00409d60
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

// Changes a playing sound's volume and pan.
// 0x00409de0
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

// TRUE when the sound in slot handle has stopped.
// 0x00409e40
BOOL SoundManager::IsFinished(int handle)
{
    DWORD status;

    if (m_muted != 0)
        return TRUE;
    if (handle < 0 || handle >= 32)
        return TRUE;
    if (m_slots[handle].id != 0) {
        m_slots[handle].buffer->GetStatus(&status);
        if (status & DSBSTATUS_PLAYING)
            return FALSE;
    }
    return TRUE;
}

// Stops a controlled sound, at once or with a fade over about 15 Update ticks (the fade only progresses
// if Update runs).
// 0x00409eb0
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
    m_slots[handle].fadeStep = (-10000 - volume) / 15;
    return 0;
}
