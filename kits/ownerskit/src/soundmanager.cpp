// ---- Overview (plain English) ----
// The sound player's code (see soundmanager.h): set-up of DirectSound (22 kHz, 16-bit stereo
// output), reading .wav files into sound buffers, the cache, the 32 playing slots, delayed sounds
// and fades. Volumes are DirectSound's: 0 = full, -10000 = silent (hundredths of a decibel).
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") sound manager (reconstruction; queues 3 / 4 scaffold, ticks 3-4 prep 2026-12-06): ported from applets/breederskit
// src/soundmanager.cpp / refs/sound/ref.cpp (read-only), addresses re-keyed by archive/match/rekey_sound_g3.py (checked: archive/logs/verify-ported-g3.log;
// all 24 members byte-identical to Breeder's Kit's modulo relocations / call targets). Breeder's Kit's header follows. ORIGINAL BUG / QUIRK notes: src/soundmanager.h.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager (reconstruction; the same source as Injector's, Score Kit's and Hatchery's, ported from applets/injector, re-keyed by archive/match/rekey_g1_4.py). Declarations: src/soundmanager.h. Sample: src/sample.cpp,
// SoundSlot: src/soundslot.cpp.
// Compiler-generated, not reconstructed as source: the scalar deleting destructors 0x00407920 (SoundManager) / 0x004086c0
// (QueuedSound, its implicit destructor inline: ~CObject through 0x00408719), the EH funclets of the constructor (0x004078e9 /
// 0x004078f7 ~CObArray, 0x0040790f ~CObject), the destructor (0x004079b8 / 0x004079c6 ~CObArray, 0x004079de ~CObject, called
// directly), LoadSample (0x00407e0f operator delete of the new Sample, 0x00407eb2 ~CFile), SampleFileSize (0x004084ae ~CFile)
// and PlayOrQueue (0x00408626 ~CObject, 0x0040866e operator delete), the inline QueuedSound constructor in PlayOrQueue, and the
// inline strcmp / strcpy of LoadSample.
#include <windows.h>
#include <string.h>
#include "soundmanager.h"

// RE_CLASS(SoundManager)
// RE_HOOK(SoundManager, 0x00407750)
// RE_HOOK(~SoundManager, 0x00407940)
// RE_HOOK(SoundPath, 0x004079f0)
// RE_HOOK(LoadSample, 0x00407a10)
// RE_HOOK(StartSlot, 0x00407ec0)
// RE_HOOK(StopAll, 0x00407fd0)
// RE_HOOK(ClearQueue, 0x00408000)
// RE_HOOK(UpdateQueue, 0x00408050)
// RE_HOOK(Update, 0x004080b0)
// RE_HOOK(StopSlot, 0x00408150)
// RE_HOOK(DeleteSample, 0x004081b0)
// RE_HOOK(SetCacheSize, 0x00408230)
// RE_HOOK(FlushCache, 0x00408260)
// RE_HOOK(RemoveSample, 0x004082d0)
// RE_HOOK(MakeRoom, 0x00408320)
// RE_HOOK(SampleFileSize, 0x00408420)
// RE_HOOK(GetSample, 0x004084c0)
// RE_HOOK(Preload, 0x00408570)
// RE_HOOK(PlayOrQueue, 0x004085a0)
// RE_HOOK(Play, 0x00408730)
// RE_HOOK(Stop, 0x004087b0)

SoundManager* g_soundManager;                          // 0x00412614
// The file name pattern; SoundPath writes the four-letter sound name over the "####".
char SoundManager::s_soundPath[16] = "Sounds\\####.wav";  // 0x004124c0

// Opens DirectSound for the main window and sets the output format to 22050 Hz, 16-bit stereo.
// If any step fails, m_initialised stays FALSE and every other call quietly does nothing.
// 0x00407750
SoundManager::SoundManager()
{
    m_cacheSize = 0;
    m_cacheUsed = 0;
    m_clock = 0;
    m_initialised = FALSE;

    if (DirectSoundCreate(NULL, &m_directSound, NULL) != DS_OK)
        return;

    // "Priority" level is needed to change the primary buffer's format.
    if (m_directSound->SetCooperativeLevel(AfxGetApp()->m_pMainWnd->GetSafeHwnd(), DSSCL_PRIORITY) != DS_OK)
        return;

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof desc);
    desc.dwSize = sizeof desc;
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER;

    if (m_directSound->CreateSoundBuffer(&desc, &m_primary, NULL) != DS_OK)
        return;

    WAVEFORMATEX format;
    m_primary->GetFormat(&format, sizeof format, NULL);
    // 22050 samples/s x 2 channels x 2 bytes = 88200 bytes/s; 4 bytes per sample frame.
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

// Stops everything, empties the cache and closes DirectSound.
// 0x00407940
SoundManager::~SoundManager()
{
    if (m_initialised) {
        StopAll();
        FlushCache();
        m_directSound->Release();
    }
}

// Returns "Sounds\<id>.wav": the four bytes of the id, in memory order, are the file name.
// (One shared buffer: the result is only valid until the next call.)
// 0x004079f0
char* SoundManager::SoundPath(DWORD id)
{
    int i = 0;
    do {
        s_soundPath[7 + i] = ((const char*)&id)[i];
        i++;
    } while (i < 4);
    return s_soundPath;
}

// Reads "Sounds\<id>.wav" into a new DirectSound buffer and returns it wrapped in a Sample, or NULL
// if the file is missing, not a plain RIFF/WAVE file, or DirectSound refuses.
// File layout read: "RIFF" size "WAVE", "fmt " size + format fields, an optional "fact" chunk
// (skipped), then "data" size and the sound bytes.
// 0x00407a10
Sample* SoundManager::LoadSample(DWORD id)
{
    if (!m_initialised) {
        return NULL;
    }

    CFile file;
    // (The open-mode flags combine to an odd value, effectively "read, deny others reading"; harmless.)
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL)) {
        return NULL;
    }

    char tag[5] = { 'x', 'x', 'x', 'x', 0 };
    PCMWAVEFORMAT format;
    memset(&format, 0, sizeof format);

    DWORD riffSize;
    DWORD formatSize;
    DWORD dataSize;
    int diff;
    BYTE c;
    const BYTE* p;
    const BYTE* q;
    bool lt;

    file.Read(tag, 4);
    p = (const BYTE*)tag;
    q = (const BYTE*)"RIFF";
    // The compiler's inline strcmp of the 4-byte tag with "RIFF" (tag[4] is a fixed zero),
    // two bytes per pass. The same loop is repeated for each tag below.
    for (;;) {
        c = p[0];
        lt = c < q[0];
        if (c != q[0]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        if (c == 0) { diff = 0; break; }
        c = p[1];
        lt = c < q[1];
        if (c != q[1]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        p = p + 2;
        q = q + 2;
        if (c == 0) { diff = 0; break; }
    }
    if (diff != 0) {
        return NULL;
    }

    file.Read(&riffSize, 4);
    file.Read(tag, 4);
    p = (const BYTE*)tag;
    q = (const BYTE*)"WAVE";
    for (;;) {
        c = p[0];
        lt = c < q[0];
        if (c != q[0]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        if (c == 0) { diff = 0; break; }
        c = p[1];
        lt = c < q[1];
        if (c != q[1]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        p = p + 2;
        q = q + 2;
        if (c == 0) { diff = 0; break; }
    }
    if (diff != 0) {
        return NULL;
    }

    file.Read(tag, 4);
    p = (const BYTE*)tag;
    q = (const BYTE*)"fmt ";
    for (;;) {
        c = p[0];
        lt = c < q[0];
        if (c != q[0]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        if (c == 0) { diff = 0; break; }
        c = p[1];
        lt = c < q[1];
        if (c != q[1]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        p = p + 2;
        q = q + 2;
        if (c == 0) { diff = 0; break; }
    }
    if (diff != 0) {
        return NULL;
    }

    file.Read(&formatSize, 4);
    file.Read(&format.wf.wFormatTag, 2);
    file.Read(&format.wf.nChannels, 2);
    file.Read(&format.wf.nSamplesPerSec, 4);
    file.Read(&format.wf.nAvgBytesPerSec, 4);
    file.Read(&format.wf.nBlockAlign, 2);
    file.Read(&format.wBitsPerSample, 2);
    // Skip any extra format bytes beyond the 16 standard ones.
    if (formatSize > 16) {
        file.Seek(formatSize - 16, CFile::current);
    }

    file.Read(tag, 4);
    p = (const BYTE*)tag;
    q = (const BYTE*)"fact";
    for (;;) {
        c = p[0];
        lt = c < q[0];
        if (c != q[0]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        if (c == 0) { diff = 0; break; }
        c = p[1];
        lt = c < q[1];
        if (c != q[1]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        p = p + 2;
        q = q + 2;
        if (c == 0) { diff = 0; break; }
    }
    // A "fact" chunk (8 bytes: size + sample count) is skipped; then the next tag must be "data".
    if (diff == 0) {
        file.Seek(8, CFile::current);
        file.Read(tag, 4);
    }

    p = (const BYTE*)tag;
    q = (const BYTE*)"data";
    for (;;) {
        c = p[0];
        lt = c < q[0];
        if (c != q[0]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        if (c == 0) { diff = 0; break; }
        c = p[1];
        lt = c < q[1];
        if (c != q[1]) { diff = (1 - (int)lt) - (int)(lt != 0); break; }
        p = p + 2;
        q = q + 2;
        if (c == 0) { diff = 0; break; }
    }
    if (diff != 0) {
        return NULL;
    }

    file.Read(&dataSize, 4);

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof desc);
    desc.dwSize = sizeof desc;
    // A static buffer with volume, pan and frequency controls.
    desc.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_STATIC;
    desc.dwBufferBytes = dataSize;
    desc.lpwfxFormat = (LPWAVEFORMATEX)&format;

    IDirectSoundBuffer* buffer;
    HRESULT result = m_directSound->CreateSoundBuffer(&desc, &buffer, NULL);
        // The error text is chosen and copied into a local buffer that is then never used (an
        // ORIGINAL QUIRK noted in the header); the copy is an inlined strcpy.
    if (result != DS_OK) {
        char errorText[76];
        const char* text = NULL;
        if (result == DSERR_OUTOFMEMORY) {
            text = "Not enough memory";
        } else if (result == DSERR_NOAGGREGATION) {
            text = "NO aggregation?";
        } else if (result == DSERR_INVALIDPARAM) {
            text = "Invalid parameter";
        } else if (result == DSERR_BADFORMAT) {
            text = "Wave format not supported";
        } else if (result == DSERR_ALLOCATED) {
            text = "Resources already in use?";
        }
        if (text != NULL) {
            unsigned int count = 0xffffffff;
            const char* scan = text;
            const char* next;
            char ch;
            do {
                next = scan;
                if (count == 0) break;
                count = count - 1;
                next = scan + 1;
                ch = *scan;
                scan = next;
            } while (ch != '\0');
            count = ~count;
            const char* src = next - count;
            char* dst = errorText;
            for (unsigned int n = count >> 2; n != 0; n = n - 1) {
                *(DWORD*)dst = *(const DWORD*)src;
                src = src + 4;
                dst = dst + 4;
            }
            for (unsigned int n = count & 3; n != 0; n = n - 1) {
                *dst = *src;
                src = src + 1;
                dst = dst + 1;
            }
        }
        return NULL;
    }

    void* part1;
    DWORD size1;
    void* part2;
    DWORD size2;

    // Lock the whole buffer to copy the sound in (restoring it once if Windows took it away).
    result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    if (result == DSERR_BUFFERLOST) {
        buffer->Restore();
        result = buffer->Lock(0, dataSize, &part1, &size1, &part2, &size2, 0);
    }
    if (result != DS_OK) {
        return NULL;
    }

    // A DirectSound buffer may be handed out in two parts; fill both.
    file.Read(part1, size1);
    if (part2 != NULL) {
        file.Read(part2, size2);
    }
    buffer->Unlock(part1, size1, part2, size2);

    Sample* sample = new Sample;
    sample->m_id = id;
    sample->m_lastUsed = m_clock;
    m_clock++;
    sample->m_size = dataSize;
    sample->m_useCount = 0;
    sample->m_buffer = buffer;
    return sample;
}

// Starts a sample playing in a free slot at the given volume and pan, looping if asked.
// Returns the slot number, or -1 if DirectSound is off or all 32 slots are busy.
// 0x00407ec0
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
    // If the sample's own buffer is already playing, play a duplicate of it in this slot.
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

// Empties the delayed-sound queue and stops every slot.
// 0x00407fd0
void SoundManager::StopAll()
{
    if (m_initialised) {
        ClearQueue();
        if (m_playing != 0) {
            int slot = 0;
            do {
                int next = slot + 1;
                StopSlot(slot);
                slot = next;
            } while (slot < 32);
        }
    }
}

// Throws away every delayed sound that has not started yet.
// 0x00408000
void SoundManager::ClearQueue()
{
    int i = 0;
    if (0 < m_queue.m_nSize) {
        do {
            CObject* queued = m_queue.m_pData[i];
            if (queued != NULL) {
                delete queued;
            }
            i++;
        } while (i < m_queue.m_nSize);
    }
    m_queue.SetSize(0, -1);
}

// Counts down the delayed sounds and plays those whose delay has run out. Works from the end of
// the queue so removing an entry does not upset the loop.
// 0x00408050
void SoundManager::UpdateQueue()
{
    int i = m_queue.GetSize();
    do {
        i = i - 1;
        if (i < 0) {
            return;
        }
        QueuedSound* q;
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
            i = i - 1;
            if (i < 0) {
                return;
            }
        }
        q->m_delay = q->m_delay - 1;
    } while (true);
}

// The periodic housekeeping: delayed sounds, then for every busy slot either free it (its sound
// finished and nobody holds its handle) or move its fade-out one step (and stop it once silent).
// 0x004080b0
void SoundManager::Update()
{
    if (m_initialised != 0) {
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
                        if (!slot->controlled) {
                            StopSlot(i);
                        }
                    } else if (slot->fadeStep != 0) {
                        long volume;
                        buffer->GetVolume(&volume);
                        volume = volume + slot->fadeStep;
                        if (volume < -9999) {
                            StopSlot(i);
                        } else {
                            buffer->SetVolume(volume);
                        }
                    }
                }
                i++;
            } while (i < 32);
        }
    }
}

// Stops the sound in one slot and frees the slot (and the duplicate buffer, if it was one).
// 0x00408150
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

// Deletes a cached sample: first frees finished slots that were playing duplicates of it, then
// releases its DirectSound buffer.
// 0x004081b0
void SoundManager::DeleteSample(Sample* sample)
{
    if (sample != NULL) {
        if (0 < sample->m_useCount) {
            for (int i = 0; i < 32; i++) {
                if (m_slots[i].id != 0 && m_slots[i].sample == sample) {
                    DWORD status;
                    m_slots[i].buffer->GetStatus(&status);
                    if ((status & DSBSTATUS_PLAYING) == 0) {
                        StopSlot(i);
                    }
                }
            }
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

// Empties the cache and sets its size to the given number of kilobytes.
// 0x00408230
void SoundManager::SetCacheSize(int kilobytes)
{
    FlushCache();
    m_cacheSize = kilobytes << 10;
    m_cacheUsed = 0;
    m_clock = 0;
}

// Stops all sounds and deletes every cached sample.
// 0x00408260
int SoundManager::FlushCache()
{
    int i = 0;
    if (m_initialised != 0) {
        StopAll();
        if (0 < m_cacheSize) {
            if (0 < m_samples.m_nSize) {
                do {
                    DeleteSample((Sample*)m_samples.m_pData[i]);
                    i++;
                } while (i < m_samples.m_nSize);
            }
            m_samples.SetSize(0, -1);
        }
    }
    m_cacheUsed = 0;
    return 0;
}

// Removes cache entry number "index" and frees it. Returns 0, or 3 if the index is too large.
// 0x004082d0
int SoundManager::RemoveSample(int index)
{
    if (m_samples.m_nSize < index) {
        return 3;
    }
    Sample* sample = (Sample*)m_samples.m_pData[index];
    m_cacheUsed = m_cacheUsed - sample->m_size;
    DeleteSample(sample);
    m_samples.RemoveAt(index, 1);
    return 0;
}

// Makes room in the cache for a sound of "bytes" bytes by deleting the least recently used
// samples that are not playing. Returns 0 on success, 2 if it cannot make enough room.
// 0x00408320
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
                if ((status & DSBSTATUS_PLAYING) == 0 && s->m_useCount == 0) {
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

// Returns the size of the sound's .wav file in bytes (0 if missing), used to make room in advance.
// 0x00408420
int SoundManager::SampleFileSize(DWORD id)
{
    CFile file;
    if (!file.Open(SoundPath(id), CFile::shareExclusive | CFile::shareDenyWrite, NULL)) {
        return 0;
    }
    return file.GetLength();
}

// Returns the sample for this id from the cache, loading it (after making room) if needed.
// 0x004084c0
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

// Makes sure a sound is in the cache. Returns 0 if it is, 3 if it could not be loaded, 6 if sound
// is off.
// 0x00408570
int SoundManager::Preload(DWORD id)
{
    if (!m_muted && m_initialised) {
        return GetSample(id) == NULL ? 3 : 0;
    }
    return 6;
}

// Plays a one-off sound now (delay 0) or after "delay" Update calls. Returns 0 on success, 3 if the
// sound could not be loaded or started, 6 if sound is off.
// 0x004085a0
int SoundManager::PlayOrQueue(DWORD id, int delay, int volume, int pan)
{
    if (m_muted != 0 || m_initialised == 0) {
        return 6;
    }
    if (delay == 0) {
        Sample* sample = GetSample(id);
        if (sample == NULL) {
            return 3;
        }
        return StartSlot(sample, volume, pan, 0) == -1 ? 3 : 0;
    }
    int result = Preload(id);
    if (result == 0) {
        QueuedSound* queued = new QueuedSound;
        queued->m_id = id;
        queued->m_delay = delay;
        queued->m_volume = volume;
        queued->m_pan = pan;
        m_queue.Add(queued);
    }
    return result;
}

// Plays a sound whose slot the caller keeps (in *handle) so it can stop it later; used for the
// looping music. Returns 0 on success, 3 or 6 on failure.
// 0x00408730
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
    // "Controlled" slots are not freed by Update when they finish; the caller must call Stop.
    m_slots[*handle].controlled = TRUE;
    return 0;
}

// Stops the sound in slot "handle", at once or (fade) by fading it out over about 15 Update calls.
// Returns 0, 4 for a bad handle, or 6 if sound is muted.
// 0x004087b0
int SoundManager::Stop(int handle, BOOL fade)
{
    if (m_muted != 0) {
        return 6;
    }
    if (handle < 0 || handle >= 32) {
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
