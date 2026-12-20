// ---- Overview (plain English) ----
// The voice engine: Load reads a .vce table file, SetText prepares a sentence, then GetNextSound is called
// repeatedly to get each syllable to play and when to play it. See voice.h for the idea.
// Creatures.exe (Creatures 1) creature voice (reconstruction). Class declaration: src/voice.h.
// Expanded from IMPLEMENT_SERIAL(Voice, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00408420 scalar deleting destructor (with the implicit
// destructor inlined), 0x00408310 / 0x00408320 the AFX_CLASSINIT initializer (static object below), EH unwind
// funclets 0x004082f5 / 0x004083f2 / 0x0040840a / 0x0040847d / 0x00408495 / 0x00408745 / 0x00408757 / 0x00408904.
#include <windows.h>
#include "voice.h"

// RE_CLASS(Voice)
// RE_HOOK(CreateObject, 0x00408290)
// RE_HOOK(GetRuntimeClass, 0x00408330)
// RE_HOOK(Voice, 0x00408340)
// RE_HOOK(ChooseSound, 0x004084a0)
// RE_HOOK(GetSound, 0x00408550)
// RE_HOOK(SetText, 0x00408640)
// RE_HOOK(GetNextSound, 0x00408760)
// RE_HOOK(GetTime, 0x00408850)
// RE_HOOK(Load, 0x00408860)
// RE_HOOK(Serialize, 0x00408910)

// MFC run-time type plumbing (IMPLEMENT_SERIAL written out by hand).
static CRuntimeClass* __stdcall Voice_GetBaseClass()  // 0x00408300
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Voice::classVoice = {
    "Voice", sizeof(Voice), 1, &Voice::CreateObject, &Voice_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Voice(RUNTIME_CLASS(Voice));

// Factory used by MFC when loading.
// 0x00408290
CObject* __stdcall Voice::CreateObject()
{
    return new Voice;
}

// Returns the class description for MFC.
// 0x00408330
CRuntimeClass* Voice::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classVoice;
}

// A silent voice: no masks, no sounds, every delay 1, empty text.
// 0x00408340
Voice::Voice()
{
    m_text = "";
    m_time = 0;
    m_pos = 1;
    int i = 0;
    do {
        for (int j = 0; j < 27; j++) {
            m_masks[i][j] = 0;
        }
        i++;
    } while (i < 3);
    int n = 0;
    do {
        m_sounds[n] = 0;
        m_delays[n] = 1;
        n++;
    } while (n < 32);
}

// Picks a sound slot for a letter given its neighbours (0..25 = a..z, 26 = space / end). A slot qualifies if its
// masks accept all three letters and it is in the right group for the position: slots 0..3 for a gap, 4..10 for a
// word's first letter, 11..17 for its last letter, 18..31 for letters inside a word. Among the candidates the choice
// is not random but depends on the letters, so the same spelling always sounds the same. Returns 32 if none fits.
// 0x004084a0
int Voice::ChooseSound(int prev, int cur, int next)
{
    int found[32];
    DWORD mask = m_masks[0][prev] & m_masks[1][cur] & m_masks[2][next];
    if (cur == 26) {
        mask &= 0xf;
    }
    // REVIEW-QUIRK R-GA-16: a one-letter word (space before and after) needs a slot that is both a word start
    // (0x7f0) and a word end (0x3f800); the groups do not overlap, so it always falls back to GetSound's default.
    if (prev == 26) {
        mask &= 0x7f0;
    }
    if (next == 26) {
        mask &= 0x3f800;
    }
    if (prev < 26 && cur < 26 && next < 26) {
        mask &= 0xfffc0000;
    }
    if (mask == 0) {
        return 32;
    }
    int count = 0;
    int* p = found;
    int k = 0;
    do {
        if (mask & 1) {
            *p = k;
            p++;
            count++;
        }
        mask >>= 1;
        k++;
    } while (k < 32);
    return found[(cur + next + prev) % count];  // deterministic pick among the candidates
}

// Converts the three characters to letter numbers, asks ChooseSound for a slot and returns that slot's sound and
// delay. If no slot fits, a default slot from the right group is chosen from the letter values.
// 0x00408550
void Voice::GetSound(char prev, char cur, char next, DWORD* sound, int* delay)
{
    char c[3];
    c[0] = prev;
    c[1] = cur;
    c[2] = next;

    int i = 0;
    do {
        char ch = c[i];
        if (ch == ' ' || ch == '.') {
            c[i] = 26;
        } else {
            c[i] = ch - 0x61;
        }
        i++;
    } while (i < 3);

    int k = ChooseSound(c[0], c[1], c[2]);
    if (k > 31 || k < 0) {
        int sum = c[0] + c[1] + c[2];
        if (c[1] == 26) {
            k = sum % 4;
        } else if (c[0] == 26) {
            k = sum % 7 + 4;
        } else if (c[2] == 26) {
            // REVIEW-BUG R-GA-17: the word-end group is slots 11..17 (mask 0x3f800 in ChooseSound), but this
            // fallback gives 10..16, so it can pick slot 10, a word-start sound, and never picks slot 17.
            k = sum % 7 + 10;
        } else {
            k = sum % 14 + 18;
        }
    }
    *sound = m_sounds[k];
    *delay = m_delays[k];
}

// Prepares a sentence to speak: lower-cases it, keeps only letters a..z and single spaces between words (no leading
// space), and wraps it in '.' at both ends. Returns FALSE when nothing speakable is left.
// 0x00408640
BOOL Voice::SetText(LPCSTR text)
{
    CString lower(text);
    lower.MakeLower();
    CString filtered(".");
    char last = 0;
    int i = 0;
    if (0 < lower.GetLength()) {
        do {
            char c = lower[i];
            if ((c == ' ' && last != 0 && last != ' ') || (0x60 < c && c < 0x7b)) {
                filtered += c;
                last = c;
            }
            i++;
        } while (i < lower.GetLength());
    }
    filtered += ".";
    m_text = filtered;
    m_time = 0;
    m_pos = 1;
    return filtered.GetLength() > 2;
}

// Gets the next syllable of the sentence and the time (in voice ticks from the start) to play it. Silent slots are
// skipped. Returns FALSE when the sentence is finished. Inside a run of three or more letters one letter is skipped
// after each sound, so long words are spoken faster than they are spelled.
// 0x00408760
BOOL Voice::GetNextSound(DWORD* sound, int* time)
{
    *sound = 0;
    *time = 0;
    do {
        if (m_pos >= m_text.GetLength() - 1) {
            return FALSE;
        }
        int delay = 0;
        GetSound(m_text[m_pos - 1], m_text[m_pos], m_text[m_pos + 1], sound, &delay);
        *time = m_time;
        int pos = m_pos;
        m_time += delay;
        m_pos = pos + 1;
        if (m_pos < m_text.GetLength() - 1) {
            if (m_text[pos] > 0x60 && m_text[pos] < 0x7b &&
                m_text[pos + 1] > 0x60 && m_text[pos + 1] < 0x7b &&
                m_text[pos + 2] > 0x60 && m_text[pos + 2] < 0x7b) {
                m_pos = pos + 2;
            }
        }
    } while (*sound == 0);
    return TRUE;
}

// The time at which the next sound would start, i.e. the length of what has been spoken so far.
// 0x00408850
int Voice::GetTime()
{
    return m_time;
}

// Loads a .vce voice file: 32 x (sound, delay), then the 3 x 27 letter masks, 4 bytes each.
// The results of file.Read are not checked: a short file just leaves the remaining entries as they were.
// 0x00408860
void Voice::Load(LPCSTR fileName)
{
    CFile file(fileName, CFile::modeRead);
    int i = 0;
    do {
        file.Read(&m_sounds[i], 4);
        file.Read(&m_delays[i], 4);
        i++;
    } while (i < 32);
    int row = 0;
    do {
        int column = 0;
        do {
            file.Read(&m_masks[row][column], 4);
            column++;
        } while (column < 27);
        row++;
    } while (row < 3);
}

// Saves / loads the voice tables with the creature: the 81 masks first, then 32 x (sound, delay) (sound[32] is the
// matching m_delays entry, which directly follows m_sounds). The sentence being spoken is not saved.
// 0x00408910
void Voice::Serialize(CArchive& ar)
{
    DWORD* mask = &m_masks[0][0];
    if (!ar.IsStoring()) {
        int rows = 3;
        do {
            int cols = 27;
            do {
                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
                    ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                }
                *mask = *(DWORD*)ar.m_lpBufCur;
                mask++;
                ar.m_lpBufCur += 4;
                cols--;
            } while (cols != 0);
            rows--;
        } while (rows != 0);

        int count = 32;
        DWORD* sound = m_sounds;
        do {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            }
            *sound = *(DWORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            }
            sound[32] = *(DWORD*)ar.m_lpBufCur;
            count--;
            ar.m_lpBufCur += 4;
            sound++;
        } while (count != 0);
        return;
    }

    int rows = 3;
    do {
        int cols = 27;
        do {
            DWORD value = *mask;
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
                ar.Flush();
            }
            mask++;
            *(DWORD*)ar.m_lpBufCur = value;
            cols--;
            ar.m_lpBufCur += 4;
        } while (cols != 0);
        rows--;
    } while (rows != 0);

    DWORD* sound = m_sounds;
    int count = 32;
    do {
        DWORD value = *sound;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.Flush();
        }
        *(DWORD*)ar.m_lpBufCur = value;
        ar.m_lpBufCur += 4;
        value = sound[32];
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.Flush();
        }
        sound++;
        *(DWORD*)ar.m_lpBufCur = value;
        count--;
        ar.m_lpBufCur += 4;
    } while (count != 0);
    return;
}
