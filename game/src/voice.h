// ---- Overview (plain English) ----
// How norns "talk" out loud. Creatures do not play recorded words; each creature has a voice (male.vce,
// female.vce or grendel.vce) holding 32 short syllable sounds. To say a sentence, each letter is looked at together
// with the letters before and after it, a fitting syllable is picked, and the syllables are played one after another
// with the right delays. The result is the familiar babbling that roughly follows the rhythm of the text.
// Creatures.exe (Creatures 1) creature voice (reconstruction): turns text into a sequence of sounds. Each letter is
// looked up with its neighbours (a..z = 0..25, space or '.' = 26) in three tables of sound masks; one of the matching
// sounds is picked, with its delay. Members are in src/voice.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// One creature's voice tables plus the sentence currently being spoken.
class Voice : public CObject {  // 0x254 bytes, vtable 0x00432ee8, CRuntimeClass 0x00438e50
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00408290
    static const CRuntimeClass classVoice;           // 0x00438e50 (its _GetBaseClass, 0x00408300, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00408330

    DWORD m_masks[3][27];  // +0x004 bit k: sound k fits [0] the previous letter, [1] this letter, [2] the next letter
    // (slot groups, see ChooseSound: 0..3 pauses, 4..10 word starts, 11..17 word ends, 18..31 mid-word)
    // a sound is a 4-character name packed in a DWORD; 0 = silent slot, skipped
    DWORD m_sounds[32];    // +0x148 sound of each of the 32 slots
    DWORD m_delays[32];    // +0x1c8 its length
    CString m_text;        // +0x248 "." + the filtered text + "."
    int m_pos;             // +0x24c current letter of m_text
    int m_time;            // +0x250 start time of the next sound

    Voice();                                // 0x00408340 (the implicit destructor is inlined into the scalar deleting one, 0x00408420)
    int ChooseSound(int prev, int cur, int next);  // 0x004084a0
    void GetSound(char prev, char cur, char next, DWORD* sound, int* delay);  // 0x00408550
    BOOL SetText(LPCSTR text);              // 0x00408640
    BOOL GetNextSound(DWORD* sound, int* time);  // 0x00408760
    int GetTime();                          // 0x00408850
    void Load(LPCSTR fileName);             // 0x00408860 reads the tables from a file (CFile)
    virtual void Serialize(CArchive& ar);   // 0x00408910, vtable +0x08
};
#pragma pack(pop)
VALIDATE_SIZE(Voice, 0x254);
VALIDATE_OFFSET(Voice, m_sounds, 0x148);
VALIDATE_OFFSET(Voice, m_text, 0x248);
VALIDATE_OFFSET(Voice, m_time, 0x250);
