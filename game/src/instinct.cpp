// ---- Overview (plain English) ----
// Building, saving and dreaming one instinct. Creature::ReadGenes creates the instincts from instinct genes; when the
// creature falls asleep Creature::InstinctTick calls Process for each one, once per tick, until it returns TRUE.
// Creatures.exe (Creatures 1) instinct (reconstruction). Class declaration: src/instinct.h.
// Expanded from IMPLEMENT_SERIAL(CInstinct, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004208b0 scalar deleting destructor (implicit destructor),
// 0x00420940 the AFX_CLASSINIT initializer (static object below), EH funclets. Library code: 0x00402960 out-of-line
// CArchive::operator>>(LONG&).
#include <windows.h>
#include "instinct.h"
#include "genome.h"
#include "brain.h"
#include "biochemistry.h"

// RE_CLASS(CInstinct)
// RE_HOOK(CreateObject, 0x00420830)
// RE_HOOK(GetRuntimeClass, 0x00420950)
// RE_HOOK(CInstinct, 0x004213d0)
// RE_HOOK(Serialize, 0x004214c0)
// RE_HOOK(Process, 0x004216c0)
// RE_HOOK(Fire, 0x00421740)

// MFC run-time type plumbing (IMPLEMENT_SERIAL written out by hand).
static CRuntimeClass* __stdcall CInstinct_GetBaseClass()  // 0x00420920
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CInstinct::classCInstinct = {
    "CInstinct", sizeof(CInstinct), 1, &CInstinct::CreateObject, &CInstinct_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CInstinct(RUNTIME_CLASS(CInstinct));

// Reads a CInstinct pointer from a save file, creating the object when needed.
// 0x00420960 (IMPLEMENT_SERIAL; data audit D08: declared only until 2026-12-19)
CArchive& AFXAPI operator>>(CArchive& ar, CInstinct*& pOb)
{
    pOb = (CInstinct*)ar.ReadObject(RUNTIME_CLASS(CInstinct));
    return ar;
}

// Factory used by MFC when loading.
// 0x00420830
CObject* __stdcall CInstinct::CreateObject()
{
    return new CInstinct;
}

// Returns the class description for MFC.
// 0x00420950
CRuntimeClass* CInstinct::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCInstinct;
}

// Reads an instinct gene at the genome cursor: three (lobe, neuron) inputs, the action, the reward chemical and its
// level. The neuron number is wrapped into the size of the chosen lobe.
// 0x004213d0
CInstinct::CInstinct(CGenome* genome, CBrain* brain)
{
    for (int i = 0; i < 3; i++) {
        m_lobes[i] = genome->ReadClamped(0, 7);
        // REVIEW-BUG R-GA-13: if the gene names a lobe the brain does not have (a genome with fewer than 8 lobes, or
        // a lobe gene that switches on later), that Lobe still has m_neuronCount 0, so the range is 0..-1 and
        // ReadClamped divides by zero (crash).
        m_neurons[i] = genome->ReadClamped(0, brain->m_lobes[m_lobes[i]].m_neuronCount - 1);
    }
    m_action = genome->ReadClamped(0, 15);
    m_drive = genome->ReadClamped(0, 255);
    m_level = genome->ReadClamped(0, 255);
    m_value28 = 0;
}

// Saves / loads the instinct: 3 x (lobe, neuron), action, chemical, level, step counter, each a 4-byte number.
// 0x004214c0
void CInstinct::Serialize(CArchive& ar)
{
    if (ar.IsLoading()) {
        int i = 0;
        do {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 4));
            m_lobes[i] = *(LONG*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer((UINT)((ar.m_lpBufCur - ar.m_lpBufMax) + 4));
            m_neurons[i] = *(LONG*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            i++;
        } while (i < 3);
        CArchive& a = ar >> (LONG&)m_action;
        if (a.m_lpBufCur + 4 > a.m_lpBufMax)
            a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 4));
        m_drive = *(LONG*)a.m_lpBufCur;
        a.m_lpBufCur += 4;
        if (a.m_lpBufCur + 4 > a.m_lpBufMax)
            a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 4));
        m_level = *(LONG*)a.m_lpBufCur;
        a.m_lpBufCur += 4;
        if (a.m_lpBufCur + 4 > a.m_lpBufMax)
            a.FillBuffer((UINT)((a.m_lpBufCur - a.m_lpBufMax) + 4));
        m_value28 = *(LONG*)a.m_lpBufCur;
        a.m_lpBufCur += 4;
        return;
    }
    int i = 0;
    do {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_lobes[i];
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_neurons[i];
        ar.m_lpBufCur += 4;
        i++;
    } while (i < 3);
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(LONG*)ar.m_lpBufCur = m_action;
    ar.m_lpBufCur += 4;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(LONG*)ar.m_lpBufCur = m_drive;
    ar.m_lpBufCur += 4;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(LONG*)ar.m_lpBufCur = m_level;
    ar.m_lpBufCur += 4;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.Flush();
    *(LONG*)ar.m_lpBufCur = m_value28;
    ar.m_lpBufCur += 4;
}

// One dream step. Step 0 clears the brain. Steps 1..34 replay the situation and action (Fire). Steps 35..39 also
// force the reward / punishment chemical to the gene's level, so the brain links the situation and action to it.
// After that the brain learns from the dream, is cleared again, and TRUE says this instinct is done.
// 0x004216c0
BOOL CInstinct::Process(CBrain* brain, CBiochemistry* biochemistry, DWORD tick)
{
    if (m_value28 == 0) {
        brain->ClearActivity();
    } else {
        if (m_value28 > 0x22) {
            if (m_value28 > 0x27) {
                brain->LearnFromInstinct();
                brain->ClearActivity();
                return TRUE;
            }
            biochemistry->m_chemicals[m_drive].m_concentration = (BYTE)m_level;
        }
        Fire(brain, biochemistry, tick);
    }
    m_value28++;
    return FALSE;
}

// Replays the instinct for one tick: runs the chemistry, silences every neuron output of lobes 0..7, fully excites
// the input neurons and the action neuron (lobe 6), then runs the brain once.
// 0x00421740
void CInstinct::Fire(CBrain* brain, CBiochemistry* biochemistry, DWORD tick)
{
    int lobe = 0;
    biochemistry->Update(tick);
    do {
        int neuron = 0;
        if (0 < brain->m_lobes[lobe].m_neuronCount) {
            do {
                int next = neuron + 1;
                brain->SetNeuronOutput(lobe, neuron, 0);
                neuron = next;
            } while (neuron < brain->m_lobes[lobe].m_neuronCount);
        }
        lobe++;
    } while (lobe < 8);
    int i = 0;
    do {
        // lobe 0 is used as "no input", so an instinct can never use a lobe-0 neuron as an input
        if (m_lobes[i] != 0) {
            brain->SetNeuronState(m_lobes[i], m_neurons[i], 0xff);
        }
        i++;
    } while (i < 3);
    // REVIEW-QUIRK R-GA-14: always true; m_action is 0..15 from the gene (and only a saved value could be negative)
    if (m_action >= 0) {
        brain->SetNeuronOutput(6, m_action, 0xff);
    }
    brain->Update(tick);
}
