// ---- Overview (plain English) ----
// The CBrain class: the norn's whole neural network. Build() creates the lobes from the genome's brain lobe genes
// when a creature is born, Update() runs one "thought" per game tick, Serialize() saves and loads the complete
// network (every neuron and every dendrite weight) inside the creature's save data, and a handful of helpers let
// the rest of the game stimulate input neurons, let the biochemistry read and write lobe values (GetLocus), and
// let the external brain-viewer tools query activity over DDE (Query, GetNeuronInfo).
// Creatures.exe (Creatures 1) brain (reconstruction). Class declarations: src/brain.h.
// Expanded from IMPLEMENT_SERIAL(CBrain, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00427e60 scalar deleting destructor, 0x00427560 / 0x00427570 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x00427545 / 0x00427e32 / 0x00427e52 /
// 0x00427ed1 (the m_lobes destructor iterator) / 0x00427ef4.
// Library code: 0x00429340 and 0x00416400 out-of-line CArchive::operator<<(DWORD) / operator<<(BYTE), 0x0040c2e0
// out-of-line CArchive::operator>>(LONG&), 0x00416430 out-of-line CArchive::operator>>(BYTE&).
#include <windows.h>
#include <stdio.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(CBrain)
// RE_HOOK(CreateObject, 0x004274e0)
// RE_HOOK(GetRuntimeClass, 0x00427580)
// RE_HOOK(CBrain, 0x00427db0)
// RE_HOOK(~CBrain, 0x00427e80)
// RE_HOOK(Serialize, 0x00427f00)
// RE_HOOK(GetLocus, 0x00428f50)
// RE_HOOK(AddNeuronState, 0x00429530)
// RE_HOOK(SetNeuronState, 0x00429580)
// RE_HOOK(SetNeuronOutput, 0x004295d0)
// RE_HOOK(SetNeuronStateAt, 0x00429610)
// RE_HOOK(ClearActivity, 0x0042aa80)
// RE_HOOK(LearnFromInstinct, 0x0042ab20)
// RE_HOOK(Build, 0x00429130)
// RE_HOOK(ConnectLobes, 0x004292d0)
// RE_HOOK(Query, 0x004296e0)
// RE_HOOK(GetNeuronInfo, 0x00429930)
// RE_HOOK(Update, 0x004299e0)

// MFC run-time type information boilerplate (what IMPLEMENT_SERIAL would generate): lets a saved CBrain be re-created by class name.
static CRuntimeClass* __stdcall CBrain_GetBaseClass()  // 0x00427550
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBrain::classCBrain = {
    "CBrain", sizeof(CBrain), 1, &CBrain::CreateObject, &CBrain_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBrain(RUNTIME_CLASS(CBrain));

// Factory used by MFC when loading a CBrain from a save file.
// 0x004274e0
CObject* __stdcall CBrain::CreateObject()
{
    return new CBrain;
}

// Returns CBrain's class descriptor (MFC run-time type information).
// 0x00427580
CRuntimeClass* CBrain::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCBrain;
}

// Reads a CBrain object (or a reference to one already read) from an archive.
// 0x00427590 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, CBrain*& pOb)
{
    pOb = (CBrain*)ar.ReadObject(RUNTIME_CLASS(CBrain));
    return ar;
}

// An empty brain: no lobes until Build or Serialize fills it.
// 0x00427db0
CBrain::CBrain()
{
    m_lobeCount = 0;
}

// Nothing to do: each Lobe's destructor frees its own arrays.
// 0x00427e80
CBrain::~CBrain()
{
}

// Saves or loads the whole brain. Layout (all integers little-endian):
//   lobe count (int)
//   per lobe: x, y, width, height, perceptible flag (5 ints); loci 0, 3, 4, 5, 6 (bytes); neuron gene: threshold,
//     leakage, rest, gain (bytes), the rule (10 bytes), flags (byte); per dendrite type: source lobe (int), 14
//     bytes of settings (min/max count, spread, fanout, LTW range, strength range, migration, relax rates, LTW
//     gain, strength gain, strength loss), then the four rules (10 bytes each); neuron count, dendrite count (ints)
//   then per lobe, per neuron: x, y, output, state, flag E, flag F (bytes); per dendrite type: dendrite count
//     (byte), index of its first dendrite in the lobe's array (int); per dendrite: index of the source neuron in
//     the source lobe (int), x, y, susceptibility, STW, LTW, strength (bytes)
// Pointers are stored as array indices and turned back into pointers on loading. Loci 1 and 2, the firing list
// and m_lastRewired are not saved (they are rebuilt by the next update / constructor).
// The many "if (ar.m_lpBufCur + n > ar.m_lpBufMax) ... " blocks are MFC's inline CArchive operator<< / >> expanded.
// 0x00427f00
void CBrain::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.operator<<(m_lobeCount);
        Lobe* lobe = m_lobes;
        int l = 0;
        if (0 < m_lobeCount) {
            do {
                ar.operator<<(lobe->m_x);
                ar.operator<<(lobe->m_y);
                ar.operator<<(lobe->m_width);
                ar.operator<<(lobe->m_height);
                ar.operator<<(lobe->m_unknownAF);
                ar.operator<<(lobe->m_loci[0]);
                ar.operator<<(lobe->m_loci[3]);
                ar.operator<<(lobe->m_loci[4]);
                ar.operator<<(lobe->m_loci[5]);
                ar.operator<<(lobe->m_loci[6]);

                ar.operator<<(lobe->m_neuronGene.m_threshold);
                ar.operator<<(lobe->m_neuronGene.m_leakage);
                ar.operator<<(lobe->m_neuronGene.m_restState);
                ar.operator<<(lobe->m_neuronGene.m_inputGain);
                int i = 0;
                do {
                    ar.operator<<(((BYTE*)&lobe->m_neuronGene.m_rule)[i]);
                    i++;
                } while (i < 10);
                ar.operator<<(lobe->m_neuronGene.m_flags);

                DendriteGene* gene = lobe->m_dendriteGenes;
                int t = 0;
                do {
                    ar.operator<<(gene->m_sourceLobe);
                    ar.operator<<(gene->m_minCount);
                    ar.operator<<(gene->m_maxCount);
                    ar.operator<<(gene->m_spread);
                    ar.operator<<(gene->m_fanout);
                    ar.operator<<(gene->m_minLTW);
                    ar.operator<<(gene->m_maxLTW);
                    ar.operator<<(gene->m_minStrength);
                    ar.operator<<(gene->m_maxStrength);
                    ar.operator<<(gene->m_migration);
                    ar.operator<<(gene->m_relaxSusceptibility);
                    ar.operator<<(gene->m_relaxSTW);
                    ar.operator<<(gene->m_LTWGainRate);
                    ar.operator<<(gene->m_strengthGain);
                    ar.operator<<(gene->m_strengthLoss);
                    i = 0;
                    do {
                        BYTE value = ((BYTE*)&gene->m_strengthGainRule)[i];
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    i = 0;
                    do {
                        BYTE value = ((BYTE*)&gene->m_strengthLossRule)[i];
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    i = 0;
                    do {
                        BYTE value = ((BYTE*)&gene->m_susceptibilityRule)[i];
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    i = 0;
                    do {
                        BYTE value = ((BYTE*)&gene->m_reinforcementRule)[i];
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    gene++;
                    t++;
                } while (t < 2);

                ar.operator<<(lobe->m_neuronCount);
                ar.operator<<(lobe->m_dendriteCount);
                l++;
                lobe++;
            } while (l < m_lobeCount);
        }

        l = 0;
        lobe = m_lobes;
        if (0 < m_lobeCount) {
            do {
                int n = 0;
                Neuron* neuron = lobe->m_neurons;
                if (0 < lobe->m_neuronCount) {
                    do {
                        BYTE value = neuron->m_x;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        ar.m_lpBufCur += 1;
                        value = neuron->m_y;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        ar.m_lpBufCur += 1;
                        value = neuron->m_output;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        ar.m_lpBufCur += 1;
                        value = neuron->m_state;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        ar.m_lpBufCur += 1;
                        value = neuron->m_unknownE;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        ar.m_lpBufCur += 1;
                        value = neuron->m_unknownF;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.Flush();
                        *ar.m_lpBufCur = value;
                        ar.m_lpBufCur += 1;

                        DendriteGene* gene = lobe->m_dendriteGenes;
                        int t = 0;
                        do {
                            ar.operator<<(neuron->m_dendriteCount[t]);
                            ar.operator<<((int)(neuron->m_dendrites[t] - lobe->m_dendrites));
                            Dendrite* dendrite = neuron->m_dendrites[t];
                            int d = 0;
                            if (neuron->m_dendriteCount[t] != 0) {
                                do {
                                    ar.operator<<((int)(dendrite->m_source - m_lobes[gene->m_sourceLobe].m_neurons));
                                    value = dendrite->m_x;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.Flush();
                                    *ar.m_lpBufCur = value;
                                    ar.m_lpBufCur += 1;
                                    value = dendrite->m_y;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.Flush();
                                    *ar.m_lpBufCur = value;
                                    ar.m_lpBufCur += 1;
                                    value = dendrite->m_susceptibility;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.Flush();
                                    *ar.m_lpBufCur = value;
                                    ar.m_lpBufCur += 1;
                                    value = dendrite->m_STW;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.Flush();
                                    *ar.m_lpBufCur = value;
                                    ar.m_lpBufCur += 1;
                                    value = dendrite->m_LTW;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.Flush();
                                    *ar.m_lpBufCur = value;
                                    ar.m_lpBufCur += 1;
                                    ar.operator<<(dendrite->m_strength);
                                    d++;
                                    dendrite++;
                                } while (d < (int)neuron->m_dendriteCount[t]);
                            }
                            gene++;
                            t++;
                        } while (t < 2);
                        n++;
                        neuron++;
                    } while (n < lobe->m_neuronCount);
                }
                l++;
                lobe++;
            } while (l < m_lobeCount);
        }
    } else {
        // REVIEW-BUG R-GB-15: the lobe count (and below, every neuron / source index) is trusted as read; a damaged save
        // file with more than 16 lobes overruns m_lobes, and bad indices make dangling neuron pointers.
        ar.operator>>((LONG&)m_lobeCount);
        int l = 0;
        Lobe* lobe = m_lobes;
        if (0 < m_lobeCount) {
            do {
                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_x = *(int*)ar.m_lpBufCur;
                ar.m_lpBufCur += 4;
                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_y = *(int*)ar.m_lpBufCur;
                ar.m_lpBufCur += 4;
                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_width = *(int*)ar.m_lpBufCur;
                ar.m_lpBufCur += 4;
                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_height = *(int*)ar.m_lpBufCur;
                ar.m_lpBufCur += 4;
                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_unknownAF = *(int*)ar.m_lpBufCur;
                ar.m_lpBufCur += 4;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_loci[0] = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_loci[3] = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_loci[4] = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_loci[5] = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                ar.operator>>(lobe->m_loci[6]);

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_neuronGene.m_threshold = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_neuronGene.m_leakage = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_neuronGene.m_restState = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_neuronGene.m_inputGain = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
                int i = 0;
                do {
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    ((BYTE*)&lobe->m_neuronGene.m_rule)[i] = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    i++;
                } while (i < 10);
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                lobe->m_neuronGene.m_flags = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                DendriteGene* gene = lobe->m_dendriteGenes;
                int t = 0;
                do {
                    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_sourceLobe = *(int*)ar.m_lpBufCur;
                    ar.m_lpBufCur += 4;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_minCount = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_maxCount = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_spread = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_fanout = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_minLTW = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_maxLTW = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_minStrength = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_maxStrength = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_migration = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_relaxSusceptibility = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_relaxSTW = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_LTWGainRate = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_strengthGain = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                    gene->m_strengthLoss = *ar.m_lpBufCur;
                    ar.m_lpBufCur += 1;
                    i = 0;
                    do {
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        ((BYTE*)&gene->m_strengthGainRule)[i] = *ar.m_lpBufCur;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    i = 0;
                    do {
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        ((BYTE*)&gene->m_strengthLossRule)[i] = *ar.m_lpBufCur;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    i = 0;
                    do {
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        ((BYTE*)&gene->m_susceptibilityRule)[i] = *ar.m_lpBufCur;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    i = 0;
                    do {
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        ((BYTE*)&gene->m_reinforcementRule)[i] = *ar.m_lpBufCur;
                        i++;
                        ar.m_lpBufCur += 1;
                    } while (i < 10);
                    gene++;
                    t++;
                } while (t < 2);

                ar.operator>>((LONG&)lobe->m_neuronCount);
                ar.operator>>((LONG&)lobe->m_dendriteCount);

                // allocate the neuron and dendrite arrays now; their contents are read in the second pass below
                int count = lobe->m_neuronCount;
                Neuron* neurons = (Neuron*)::operator new(count * sizeof(Neuron));
                if (neurons != NULL) {
                    for (int k = 0; k < count; k++)
                        new (&neurons[k]) Neuron();
                }
                lobe->m_neurons = neurons;

                count = lobe->m_dendriteCount;
                if (count != 0) {
                    Dendrite* dendrites = (Dendrite*)::operator new(count * sizeof(Dendrite));
                    if (dendrites != NULL) {
                        for (int k = 0; k < count; k++)
                            new (&dendrites[k]) Dendrite();
                    }
                    lobe->m_dendrites = dendrites;
                }
                l++;
                lobe++;
            } while (l < m_lobeCount);
        }

        l = 0;
        lobe = m_lobes;
        if (0 < m_lobeCount) {
            do {
                int n = 0;
                Neuron* neuron = lobe->m_neurons;
                if (0 < lobe->m_neuronCount) {
                    do {
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        neuron->m_x = *ar.m_lpBufCur;
                        ar.m_lpBufCur += 1;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        neuron->m_y = *ar.m_lpBufCur;
                        ar.m_lpBufCur += 1;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        neuron->m_output = *ar.m_lpBufCur;
                        ar.m_lpBufCur += 1;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        neuron->m_state = *ar.m_lpBufCur;
                        ar.m_lpBufCur += 1;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        neuron->m_unknownE = *ar.m_lpBufCur;
                        ar.m_lpBufCur += 1;
                        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                        neuron->m_unknownF = *ar.m_lpBufCur;
                        ar.m_lpBufCur += 1;

                        DendriteGene* gene = lobe->m_dendriteGenes;
                        int t = 0;
                        do {
                            int index;
                            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                            neuron->m_dendriteCount[t] = *ar.m_lpBufCur;
                            ar.m_lpBufCur += 1;
                            ar.operator>>((LONG&)index);
                            Dendrite* dendrite = &lobe->m_dendrites[index];
                            neuron->m_dendrites[t] = dendrite;
                            int d = 0;
                            if (neuron->m_dendriteCount[t] != 0) {
                                do {
                                    ar.operator>>((LONG&)index);
                                    dendrite->m_source = &m_lobes[gene->m_sourceLobe].m_neurons[index];
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                                    dendrite->m_x = *ar.m_lpBufCur;
                                    ar.m_lpBufCur += 1;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                                    dendrite->m_y = *ar.m_lpBufCur;
                                    ar.m_lpBufCur += 1;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                                    dendrite->m_susceptibility = *ar.m_lpBufCur;
                                    ar.m_lpBufCur += 1;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                                    dendrite->m_STW = *ar.m_lpBufCur;
                                    ar.m_lpBufCur += 1;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                                    dendrite->m_LTW = *ar.m_lpBufCur;
                                    ar.m_lpBufCur += 1;
                                    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                                        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                                    d++;
                                    dendrite->m_strength = *ar.m_lpBufCur;
                                    ar.m_lpBufCur += 1;
                                    dendrite++;
                                } while (d < (int)neuron->m_dendriteCount[t]);
                            }
                            gene++;
                            t++;
                        } while (t < 2);
                        n++;
                        neuron++;
                    } while (n < lobe->m_neuronCount);
                }
                // room for the firing list (filled by the next update)
                lobe->m_firing = new Neuron*[lobe->m_neuronCount];
                l++;
                lobe++;
            } while (l < m_lobeCount);
        }
    }
}

// The biochemistry's window into the brain. `lobeNumber` picks a lobe (wrapped to the lobe count) and `index` a
// value. As a receptor (emitter == 0) a chemical can set: 0..2 the neuron threshold / leakage / rest state,
// 3..7 and 8..12 the relax / gain / loss rates of dendrite type 0 and type 1, 13..16 the loci 3..6 that the SV
// rules read (typically reward and punishment), 17..32 the state of neurons 0..15. As an emitter a chemical
// can be released according to: 0 the share of neurons firing, 1 / 2 the dead-dendrite levels, 3..18 the
// output of neurons 0..15. Returns NULL for an unknown index.
// 0x00428f50
BYTE* CBrain::GetLocus(int emitter, BYTE lobeNumber, BYTE index)
{
    // REVIEW-BUG R-GB-16: divides by m_lobeCount, so a creature whose genome has no brain lobe genes (possible after
    // mutation) crashes here as soon as a receptor or emitter gene names the brain.
    Lobe* lobe = &m_lobes[(lobeNumber % m_lobeCount) & 0xff];

    if (emitter == 0) {
        switch (index) {
        case 0:
            return &lobe->m_neuronGene.m_threshold;
        case 1:
            return &lobe->m_neuronGene.m_leakage;
        case 2:
            return &lobe->m_neuronGene.m_restState;
        case 3:
            return &lobe->m_dendriteGenes[0].m_relaxSusceptibility;
        case 4:
            return &lobe->m_dendriteGenes[0].m_relaxSTW;
        case 5:
            return &lobe->m_dendriteGenes[0].m_LTWGainRate;
        case 6:
            return &lobe->m_dendriteGenes[0].m_strengthGain;
        case 7:
            return &lobe->m_dendriteGenes[0].m_strengthLoss;
        case 8:
            return &lobe->m_dendriteGenes[1].m_relaxSusceptibility;
        case 9:
            return &lobe->m_dendriteGenes[1].m_relaxSTW;
        case 10:
            return &lobe->m_dendriteGenes[1].m_LTWGainRate;
        case 11:
            return &lobe->m_dendriteGenes[1].m_strengthGain;
        case 12:
            return &lobe->m_dendriteGenes[1].m_strengthLoss;
        case 13:
            return &lobe->m_loci[3];
        case 14:
            return &lobe->m_loci[4];
        case 15:
            return &lobe->m_loci[5];
        case 16:
            return &lobe->m_loci[6];
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            // REVIEW-BUG R-GB-17: neurons 0..15 are addressed without checking the lobe's size; a lobe smaller than 16
            // neurons (the genome can make any lobe as small as 1 x 1, and lobes 0 and 8+ have no minimum) gives a pointer
            // past the end of its neuron array, and the chemistry then reads / writes someone else's heap memory.
            return &lobe->m_neurons[index - 17].m_state;
        }
    } else {
        switch (index) {
        case 0:
            return &lobe->m_loci[0];
        case 1:
            return &lobe->m_loci[1];
        case 2:
            return &lobe->m_loci[2];
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            // same unchecked neuron index as above (R-GB-17)
            return &lobe->m_neurons[index - 3].m_output;
        }
    }
    return NULL;
}

// Builds the brain from the genome, only for a creature that has just been born (age 0). Reads all brain lobe
// genes, original (generation 0) ones first so the standard lobes keep their numbers, then duplicated copies,
// wraps every dendrite's source lobe number into range, creates the neurons, wires the dendrites, and finally
// lays out the perception lobe: each perceptible lobe's neurons map onto consecutive perception neurons, which are
// tagged with that lobe's number when the lobe is marked 2.
// 0x00429130
void CBrain::Build(CGenome* genome)
{
    if (genome->m_age == 0) {
        genome->Rewind();
        // (0, 0, 1, 2): brain lobe genes (type 0, subtype 0, 1 subtype) that are switched on from birth (mode 2)
        // REVIEW-BUG R-GB-18: no limit on the number of lobes. m_lobes has room for 16, but a genome with more brain lobe
        // genes (mutation can duplicate genes) writes past the end of m_lobes into m_lobeCount and the rest of the
        // creature's memory.
        while (genome->FindNextGene(0, 0, 1, 2)) {
            if (genome->GeneGeneration() == 0) {
                m_lobes[m_lobeCount].Read(genome, m_lobeCount);
                m_lobeCount++;
            }
        }

        genome->Rewind();
        while (genome->FindNextGene(0, 0, 1, 2)) {
            if (genome->GeneGeneration() != 0) {
                m_lobes[m_lobeCount].Read(genome, m_lobeCount);
                m_lobeCount++;
            }
        }

        int l = 0;
        if (0 < m_lobeCount) {
            do {
                int t = 0;
                do {
                    m_lobes[l].m_dendriteGenes[t].m_sourceLobe =
                        m_lobes[l].m_dendriteGenes[t].m_sourceLobe % m_lobeCount;
                    t++;
                } while (t < 2);
                l++;
            } while (l < m_lobeCount);
        }

        l = 0;
        if (0 < m_lobeCount) {
            do {
                m_lobes[l].CreateNeurons();
                l++;
            } while (l < m_lobeCount);
        }

        ConnectLobes();

        // n walks through the perception lobe (lobe 0); stop when it is full
        int n = 0;
        l = 1;
        if (1 < m_lobeCount) {
            do {
                Lobe* lobe = &m_lobes[l];
                if (lobe->m_unknownAF != 0 && 0 < lobe->m_neuronCount) {
                    int i = 0;
                    do {
                        if (lobe->m_unknownAF == 2) {
                            m_lobes[0].m_neurons[n].m_unknownF = (BYTE)l;
                        }
                        n++;
                        if (m_lobes[0].m_neuronCount <= n) {
                            return;
                        }
                        i++;
                    } while (i < lobe->m_neuronCount);
                }
                if (m_lobes[0].m_neuronCount <= n) {
                    return;
                }
                l++;
            } while (l < m_lobeCount);
        }
    }
}

// Wires both dendrite types of every lobe to their source lobes (see Lobe::Connect).
// 0x004292d0
void CBrain::ConnectLobes()
{
    int l = 0;
    if (0 < m_lobeCount) {
        Lobe* lobe = m_lobes;
        do {
            DendriteGene* gene = lobe->m_dendriteGenes;
            int t = 0;
            int next;
            do {
                int* sourceLobe = &gene->m_sourceLobe;
                gene++;
                next = t + 1;
                lobe->Connect(t, m_lobes + *sourceLobe);
                t = next;
            } while (next < 2);
            lobe++;
            l++;
        } while (l < m_lobeCount);
    }
}

// Adds stimulation to an input neuron's state, capped at 255 (e.g. hearing a word, seeing an object).
// 0x00429530
void CBrain::AddNeuronState(int lobe, int neuron, BYTE amount)
{
    BYTE* state = &m_lobes[lobe].m_neurons[neuron].m_state;
    UINT sum = (UINT)*state + (UINT)amount;
    if (sum > 254) {
        sum = 255;
    }
    *state = (BYTE)sum;
}

// Sets a neuron's state, clamped to 0..255 (e.g. drive levels into the drive lobe).
// 0x00429580
void CBrain::SetNeuronState(int lobe, int neuron, int value)
{
    if (value > 0xff) {
        value = 0xff;
    }
    if (value < 0) {
        value = 0;
    }
    m_lobes[lobe].m_neurons[neuron].m_state = (BYTE)value;
}

// Sets a neuron's output and state at once (Creature uses it to reset decision / attention neurons).
// 0x004295d0
void CBrain::SetNeuronOutput(int lobe, int neuron, BYTE value)
{
    m_lobes[lobe].m_neurons[neuron].m_output = value;
    m_lobes[lobe].m_neurons[neuron].m_state = m_lobes[lobe].m_neurons[neuron].m_output;
}

// Sets the state of the neuron found at brain map position (x, y), whichever lobe it is in (used by the brain
// tools' "stimulate a neuron" command). Only the first matching neuron is set.
// 0x00429610
void CBrain::SetNeuronStateAt(int x, int y, int value)
{
    int l = 0;
    if (m_lobeCount < 1) {
        return;
    }
    do {
        Lobe* lobe = &m_lobes[l];
        int i = 0;
        if (0 < lobe->m_neuronCount) {
            Neuron* neuron = lobe->m_neurons;
            do {
                if (((UINT)neuron->m_x + lobe->m_x == (UINT)x) &&
                    ((UINT)neuron->m_y + lobe->m_y == (UINT)y)) {
                    // (redundant: SetNeuronState clamps anyway)
                    if (value < 0x100) {
                        SetNeuronState(l, i, value);
                        return;
                    }
                    SetNeuronState(l, i, 0xff);
                    return;
                }
                neuron++;
                i++;
            } while (i < lobe->m_neuronCount);
        }
        l++;
    } while (l < m_lobeCount);
}

// Wipes all brain activity: every neuron's state and output to 0, every dendrite's susceptibility to 0 and its
// short-term weight back to its long-term weight. Done around instinct "dreams" so they start from a clean slate.
// 0x0042aa80
void CBrain::ClearActivity()
{
    int l = 0;
    if (0 < m_lobeCount) {
        do {
            Lobe* lobe = &m_lobes[l];
            int i = 0;
            Neuron* neuron = lobe->m_neurons;
            if (0 < lobe->m_neuronCount) {
                do {
                    neuron->m_state = 0;
                    neuron->m_output = 0;
                    int t = 0;
                    do {
                        int d = 0;
                        Dendrite* dendrite = neuron->m_dendrites[t];
                        if (neuron->m_dendriteCount[t] != 0) {
                            do {
                                dendrite->m_susceptibility = 0;
                                d++;
                                dendrite->m_STW = dendrite->m_LTW;
                                dendrite++;
                            } while (d < (int)(UINT)neuron->m_dendriteCount[t]);
                        }
                        t++;
                    } while (t < 2);
                    i++;
                    neuron++;
                } while (i < lobe->m_neuronCount);
            }
            l++;
        } while (l < m_lobeCount);
    }
}

// After an instinct has been dreamt: makes the dreamt learning permanent by raising each long-term weight to the
// short-term weight where that is higher.
// 0x0042ab20
void CBrain::LearnFromInstinct()
{
    // what was learnt while dreaming an instinct is kept: a long-term weight never stays below its short-term weight
    for (int i = 0; i < m_lobeCount; i++) {
        Lobe* lobe = &m_lobes[i];
        Neuron* neuron = lobe->m_neurons;
        for (int n = 0; n < lobe->m_neuronCount; n++, neuron++) {
            for (int type = 0; type < 2; type++) {
                Dendrite* dendrite = neuron->m_dendrites[type];
                for (int k = 0; k < neuron->m_dendriteCount[type]; k++, dendrite++) {
                    if (dendrite->m_LTW < dendrite->m_STW)
                        dendrite->m_LTW = dendrite->m_STW;
                }
            }
        }
    }
}

// Encodes the brain's activity as text for the brain-viewer tools (DDE "BrainActivity"): 3 characters per active
// neuron: map x + '0', map y + '0', and the value / 16 + '0'. `what` picks the value: 0 output, 1 state, 2 the
// largest dendrite susceptibility, 3 the average STW, 4 the average strength (2..4 for dendrite type `type`).
// Neurons whose value is 0 are skipped. Returns the text length + 1 (with the terminating zero).
// REVIEW-BUG R-GB-19: there is no buffer size. The DDE caller (DdeTopic::BrainActivity) passes a 9000-byte stack
// buffer, room for 2999 neurons; a mutated brain with more active neurons (lobes can be up to 63 x 63) overflows
// the stack.
// 0x004296e0
int CBrain::Query(char* text, int what, int type)
{
    int l = 0;
    char* out = text;

    if (0 < m_lobeCount) {
        Lobe* lobe = m_lobes;
        do {
            int i = 0;
            if (0 < lobe->m_neuronCount) {
                Neuron* neuron = lobe->m_neurons;
                do {
                    int value;
                    BYTE hi;
                    BYTE count;
                    UINT n;
                    UINT largest;
                    Dendrite* d;

                    switch (what) {
                    // coordinates and values are offset from '0', so they become printable characters ('0'..'o' for 0..63)
                    case 0:
                        if (neuron->m_output != 0) {
                            out[0] = (char)lobe->m_x + (char)neuron->m_x + '0';
                            out[1] = (char)lobe->m_y + (char)neuron->m_y + '0';
                            hi = (BYTE)neuron->m_output >> 4;
                            goto store_hi;
                        }
                        break;
                    case 1:
                        if (neuron->m_state != 0) {
                            out[0] = (char)lobe->m_x + (char)neuron->m_x + '0';
                            out[1] = (char)lobe->m_y + (char)neuron->m_y + '0';
                            hi = (BYTE)neuron->m_state >> 4;
                            goto store_hi;
                        }
                        break;
                    case 2:
                        if (neuron->m_dendriteCount[type] != 0) {
                            d = neuron->m_dendrites[type];
                            largest = 0;
                            n = neuron->m_dendriteCount[type];
                            do {
                                if (largest < d->m_susceptibility)
                                    largest = d->m_susceptibility;
                                d++;
                                n--;
                            } while (n != 0);
                            if (largest != 0) {
                                out[0] = (char)lobe->m_x + (char)neuron->m_x + '0';
                                out[1] = (char)lobe->m_y + (char)neuron->m_y + '0';
                                out[2] = (char)((int)largest >> 4) + '0';
                                goto advance;
                            }
                        }
                        break;
                    case 3:
                        count = neuron->m_dendriteCount[type];
                        if (count != 0) {
                            n = count;
                            d = neuron->m_dendrites[type];
                            value = 0;
                            do {
                                value = value + (UINT)d->m_STW;
                                d++;
                                n--;
                            } while (n != 0);
                            value = value / (int)(UINT)count;
                        joined:
                            if (value != 0) {
                                hi = (BYTE)(value >> 4);
                                out[0] = (char)lobe->m_x + (char)neuron->m_x + '0';
                                out[1] = (char)lobe->m_y + (char)neuron->m_y + '0';
                                goto store_hi;
                            }
                        }
                        break;
                    case 4:
                        count = neuron->m_dendriteCount[type];
                        if (count != 0) {
                            n = count;
                            d = neuron->m_dendrites[type];
                            value = 0;
                            do {
                                value = value + (UINT)d->m_strength;
                                d++;
                                n--;
                            } while (n != 0);
                            value = value / (int)(UINT)count;
                            goto joined;
                        }
                    }
                    goto next;
                store_hi:
                    out[2] = hi + 0x30;
                advance:
                    out = out + 3;
                next:
                    neuron++;
                    i++;
                } while (i < lobe->m_neuronCount);
            }
            lobe++;
            l++;
        } while (l < m_lobeCount);
    }

    *out = '\0';
    return (int)(out - text) + 1;
}

// Fills text with "output|state|dendrite count|sum of susceptibility|sum of STW|sum of LTW|sum of strength|"
// for one neuron and dendrite type (the brain tools' neuron inspector). No range checks on lobe / neuron.
// 0x00429930
void CBrain::GetNeuronInfo(int lobe, int neuron, int type, char* text)
{
    int susceptibility = 0;
    int stw = 0;
    int ltw = 0;
    int strength = 0;
    Neuron* neurons = m_lobes[lobe].m_neurons;
    Dendrite* d = neurons[neuron].m_dendrites[type];
    for (UINT n = neurons[neuron].m_dendriteCount[type]; n != 0; n--) {
        susceptibility += d->m_susceptibility;
        stw += d->m_STW;
        ltw += d->m_LTW;
        strength += d->m_strength;
        d++;
    }
    sprintf(text, "%d|%d|%d|%d|%d|%d|%d|",
            (UINT)neurons[neuron].m_output,
            (UINT)neurons[neuron].m_state,
            (UINT)neurons[neuron].m_dendriteCount[type],
            susceptibility, stw, ltw, strength);
}

// One brain tick: run input lobes 1..5, copy the outputs of the perceptible lobes into the perception lobe (each
// perception neuron keeps the larger of its own state and the copied output), run the perception lobe, then run
// every higher lobe (6 and up) with dendrites and learning.
// 0x004299e0
void CBrain::Update(DWORD tick)
{
    // lobes 1..5 always: assumes the genome made at least 6 lobes (see R-GB-09 in lobe.cpp for what happens if not)
    int count = 5;
    int index = 1;
    do {
        m_lobes[index].UpdateInput(this, tick);
        index++;
        count--;
    } while (count != 0);

    int n = 0;
    int l = 1;
    if (1 < m_lobeCount) {
        do {
            if (m_lobes[l].m_unknownAF != 0 && 0 < m_lobes[l].m_neuronCount) {
                int i = 0;
                do {
                    BYTE out = m_lobes[l].m_neurons[i].m_output;
                    if (m_lobes[0].m_neurons[n].m_state < out) {
                        m_lobes[0].m_neurons[n].m_state = out;
                    }
                    n++;
                    if (m_lobes[0].m_neuronCount <= n) {
                        goto done;
                    }
                    i++;
                } while (i < m_lobes[l].m_neuronCount);
            }
            if (m_lobes[0].m_neuronCount <= n) {
                break;
            }
            l++;
        } while (l < m_lobeCount);
    }
done:
    m_lobes[0].UpdateInput(this, tick);

    int k = 6;
    if (6 < m_lobeCount) {
        do {
            m_lobes[k].Update(this, tick);
            k++;
        } while (k < m_lobeCount);
    }
}
