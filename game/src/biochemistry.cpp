// ---- Overview (plain English) ----
// The norn's body chemistry: 256 chemical levels, plus the receptors, emitters and reactions that link them to the
// brain and body. Creature::Express calls ReadGenes at birth and again at each new life stage (only the genes that
// switch on at that age are read, and they add to or override what is already there). Creature::BrainTick calls
// Update once per biochemistry tick. Serialize saves and loads it all with the creature.
// Creatures.exe (Creatures 1) biochemistry (reconstruction). Class declaration: src/biochemistry.h.
// Expanded from IMPLEMENT_SERIAL(CBiochemistry, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00415450 scalar deleting destructor (destructor 0x004154aa is
// CObject's inline one), 0x004152e0 the AFX_CLASSINIT initializer (static object below; 0x004152d0 is its thunk).
#include <windows.h>
#include "biochemistry.h"
#include "brain.h"
#include "creature.h"
#include "genome.h"

// RE_CLASS(CBiochemistry)
// RE_HOOK(CreateObject, 0x00415250)
// RE_HOOK(GetRuntimeClass, 0x004152f0)
// RE_HOOK(CBiochemistry, 0x00415370)
// RE_HOOK(Serialize, 0x004154d0)
// RE_HOOK(ReadGenes, 0x00415c00)
// RE_HOOK(GetLocusAddress, 0x00416060)
// RE_HOOK(Update, 0x004160c0)

// MFC run-time type plumbing (IMPLEMENT_SERIAL written out by hand): lets the archive create a CBiochemistry by name
// when a saved world is loaded.
static CRuntimeClass* __stdcall CBiochemistry_GetBaseClass()  // 0x004152c0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBiochemistry::classCBiochemistry = {
    "CBiochemistry", sizeof(CBiochemistry), 1, &CBiochemistry::CreateObject, &CBiochemistry_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBiochemistry(RUNTIME_CLASS(CBiochemistry));

// Factory used by MFC when loading: makes an empty CBiochemistry.
// 0x00415250
CObject* __stdcall CBiochemistry::CreateObject()
{
    return new CBiochemistry;
}

// Returns the class description, so MFC knows what type this object is.
// 0x004152f0
CRuntimeClass* CBiochemistry::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCBiochemistry;
}

// Reads a CBiochemistry pointer from a save file (creating the object if it has not been read yet).
// 0x00415300 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, CBiochemistry*& pOb)
{
    pOb = (CBiochemistry*)ar.ReadObject(RUNTIME_CLASS(CBiochemistry));
    return ar;
}

// Empty chemistry: no owner and no receptors, emitters or reactions (each Chemical starts at 0 by its constructor).
// 0x00415370
CBiochemistry::CBiochemistry()
{
    m_owner = NULL;
    m_receptorCount = 0;
    m_emitterCount = 0;
    m_reactionCount = 0;
}

// Saves or loads the whole chemistry. Layout in the file: owner creature (object reference), then three 4-byte
// counts (emitters, receptors, reactions - note: not the order of the members), then 256 x (concentration, rate),
// then 8 bytes per emitter, 8 bytes per receptor, 9 bytes per reaction. The locus pointers are not saved; they are
// recomputed on load from (organ, tissue, locus). The repeated "if buffer full, flush / refill" lines are MFC's
// inline CArchive << and >> operators written out.
// 0x004154d0
void CBiochemistry::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.WriteObject(m_owner);

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_emitterCount;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_receptorCount;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_reactionCount;
        ar.m_lpBufCur += 4;

        // all 256 chemicals: level and decay rate
        Chemical* chemical = m_chemicals;
        int n = 0x100;
        do {
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
            *ar.m_lpBufCur = chemical->m_concentration;
            ar.m_lpBufCur += 1;

            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
            *ar.m_lpBufCur = chemical->m_halfLife;
            ar.m_lpBufCur += 1;

            chemical++;
            n--;
        } while (n != 0);

        int i = 0;
        Emitter* emitter = m_emitters;
        if (0 < m_emitterCount) {
            do {
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_organ;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_tissue;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_locus;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_chemical;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_threshold;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_rate;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_gain;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = emitter->m_flags;
                ar.m_lpBufCur += 1;

                i++;
                emitter++;
            } while (i < m_emitterCount);
        }

        i = 0;
        Receptor* receptor = m_receptors;
        if (0 < m_receptorCount) {
            do {
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_organ;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_tissue;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_locus;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_chemical;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_threshold;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_nominal;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_gain;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = receptor->m_flags;
                ar.m_lpBufCur += 1;

                i++;
                receptor++;
            } while (i < m_receptorCount);
        }

        i = 0;
        Reaction* reaction = m_reactions;
        if (0 < m_reactionCount) {
            do {
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_count1;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_reactant1;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_count2;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_reactant2;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_rate;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_count3;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_product1;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_count4;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
                *ar.m_lpBufCur = reaction->m_product2;
                ar.m_lpBufCur += 1;

                i++;
                reaction++;
            } while (i < m_reactionCount);
            return;  // early return when storing; the final return below does the same
        }
    } else {
        // ---- loading: same order as above ----
        ar >> m_owner;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_emitterCount = *(LONG*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_receptorCount = *(LONG*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_reactionCount = *(LONG*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        int n = 0x100;
        Chemical* chemical = m_chemicals;
        do {
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            chemical->m_concentration = *ar.m_lpBufCur;
            ar.m_lpBufCur += 1;

            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            chemical->m_halfLife = *ar.m_lpBufCur;
            ar.m_lpBufCur += 1;

            n--;
            chemical++;
        } while (n != 0);

        int i = 0;
        Emitter* emitter = m_emitters;
        if (0 < m_emitterCount) {
            do {
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_organ = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_tissue = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_locus = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_chemical = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_threshold = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_rate = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_gain = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                emitter->m_flags = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                i++;
                // re-find the locus byte this emitter reads (1 = emitter side of the locus map)
                emitter->m_address = GetLocusAddress(1, emitter->m_organ, emitter->m_tissue, emitter->m_locus);
                emitter++;
            } while (i < m_emitterCount);
        }

        i = 0;
        Receptor* receptor = m_receptors;
        if (0 < m_receptorCount) {
            do {
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_organ = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_tissue = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_locus = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_chemical = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_threshold = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_nominal = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_gain = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                receptor->m_flags = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                i++;
                receptor->m_address = GetLocusAddress(0, receptor->m_organ, receptor->m_tissue, receptor->m_locus);
                // REVIEW-BUG R-GA-02: GetLocusAddress can return NULL (a brain locus number the brain does not have,
                // which only a mutated gene produces; ReadGenes keeps such receptors, unset). Loading a saved creature
                // with one then writes through a NULL pointer here and crashes.
                *receptor->m_address = receptor->m_nominal;  // start the locus at its resting value
                receptor++;
            } while (i < m_receptorCount);
        }

        i = 0;
        Reaction* reaction = m_reactions;
        if (0 < m_reactionCount) {
            do {
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_count1 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_reactant1 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_count2 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_reactant2 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_rate = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_count3 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_product1 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_count4 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                reaction->m_product2 = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;

                i++;
                reaction++;
            } while (i < m_reactionCount);
        }
    }
    return;
}

// Builds the chemistry from the genes that switch on at the genome's current life stage. Biochemistry genes are type
// 1 with 5 subtypes: 0 receptor, 1 emitter, 2 reaction, 3 half-lives of all 256 chemicals, 4 initial concentration.
// Each table holds at most 128 entries; a receptor or emitter gene for a locus that already has one updates it
// instead of adding a new entry.
// 0x00415c00
void CBiochemistry::ReadGenes(CGenome* genome)
{
    int found;

    // ---- receptor genes (type 1, subtype 0) ----
    genome->Rewind();
    found = genome->FindNextGene(1, 0, 5, 0);
    if (found != 0)
    {
        do
        {
            if (m_receptorCount == 128)
                break;

            int organ = genome->ReadClamped(0, 1);
            int tissue = genome->ReadClamped(0, 255);
            int locus = genome->ReadClamped(0, 255);
            int j = 0;
            BYTE* address = GetLocusAddress(0, (BYTE)organ, (BYTE)tissue, (BYTE)locus);
            Receptor* receptor = NULL;
            // reuse an existing receptor on the same locus, else append a new one
            // REVIEW-QUIRK R-GA-03: receptors are matched on the locus only (emitters below also compare the
            // chemical), so two receptor genes for the same locus but different chemicals do not both work: the later
            // gene silently replaces the earlier one.
            int count = m_receptorCount;
            if (count < 1)
            {
            appendReceptor:
                m_receptorCount = count + 1;
                receptor = &m_receptors[count];
            }
            else
            {
                do
                {
                    if (m_receptors[j].m_address == address)
                    {
                        receptor = &m_receptors[j];
                        break;
                    }
                    j++;
                } while (j < count);
                if (count <= j)
                    goto appendReceptor;
            }

            receptor->m_organ = (BYTE)organ;
            receptor->m_tissue = (BYTE)tissue;
            receptor->m_locus = (BYTE)locus;
            receptor->m_address = address;
            // An unknown locus (NULL) still uses up a table entry, and the rest of the gene is not read; the next
            // FindNextGene simply scans on to the next gene marker.
            if (address != NULL)
            {
                receptor->m_chemical = (BYTE)genome->ReadClamped(0, 255);
                receptor->m_threshold = (BYTE)genome->ReadClamped(0, 255);
                receptor->m_nominal = (BYTE)genome->ReadClamped(0, 255);
                receptor->m_gain = (BYTE)genome->ReadClamped(0, 255);
                receptor->m_flags = (BYTE)genome->ReadClamped(0, 255);
                *receptor->m_address = receptor->m_nominal;
            }
            found = genome->FindNextGene(1, 0, 5, 0);
        } while (found != 0);
    }

    // ---- emitter genes (type 1, subtype 1) ----
    genome->Rewind();
    found = genome->FindNextGene(1, 1, 5, 0);
    if (found != 0)
    {
        do
        {
            if (m_emitterCount == 128)
                break;

            int organ = genome->ReadClamped(0, 1);
            int tissue = genome->ReadClamped(0, 255);
            int locus = genome->ReadClamped(0, 255);
            BYTE* address = GetLocusAddress(1, (BYTE)organ, (BYTE)tissue, (BYTE)locus);
            UINT chemical = genome->ReadClamped(0, 255);
            int j = 0;
            Emitter* emitter = NULL;
            int count = m_emitterCount;
            if (count < 1)
            {
            appendEmitter:
                m_emitterCount = count + 1;
                emitter = &m_emitters[count];
            }
            else
            {
                do
                {
                    if (m_emitters[j].m_address == address && m_emitters[j].m_chemical == chemical)
                    {
                        emitter = &m_emitters[j];
                        break;
                    }
                    j++;
                } while (j < m_emitterCount);
                count = m_emitterCount;
                if (count <= j)
                    goto appendEmitter;
            }

            emitter->m_organ = (BYTE)organ;
            emitter->m_tissue = (BYTE)tissue;
            emitter->m_locus = (BYTE)locus;
            emitter->m_address = address;
            // REVIEW-BUG R-GA-04: when the locus is unknown (NULL, only possible for a mutated brain locus number),
            // the emitter is still added to the table with m_address == NULL. Update reads *m_address for every
            // emitter before anything else, so such a gene crashes the game on the next biochemistry tick.
            if (address != NULL)
            {
                emitter->m_chemical = (BYTE)chemical;
                emitter->m_threshold = (BYTE)genome->ReadClamped(0, 255);
                emitter->m_rate = (BYTE)genome->ReadClamped(1, 255);  // never 0: Update divides the tick by it
                emitter->m_gain = (BYTE)genome->ReadClamped(0, 255);
                emitter->m_flags = (BYTE)genome->ReadClamped(0, 255);
            }
            found = genome->FindNextGene(1, 1, 5, 0);
        } while (found != 0);
    }

    // ---- reaction genes (type 1, subtype 2): always appended, never merged ----
    genome->Rewind();
    found = genome->FindNextGene(1, 2, 5, 0);
    while (found != 0 && m_reactionCount != 128)
    {
        Reaction* reaction = &m_reactions[m_reactionCount++];
        reaction->m_count1 = (BYTE)genome->ReadClamped(1, 16);
        reaction->m_reactant1 = (BYTE)genome->ReadClamped(0, 255);
        reaction->m_count2 = (BYTE)genome->ReadClamped(1, 16);
        reaction->m_reactant2 = (BYTE)genome->ReadClamped(0, 255);
        reaction->m_count3 = (BYTE)genome->ReadClamped(1, 16);
        reaction->m_product1 = (BYTE)genome->ReadClamped(0, 255);
        reaction->m_count4 = (BYTE)genome->ReadClamped(1, 16);
        reaction->m_product2 = (BYTE)genome->ReadClamped(0, 255);
        reaction->m_rate = (BYTE)genome->ReadClamped(0, 255);
        found = genome->FindNextGene(1, 2, 5, 0);
    }

    // ---- half-life gene (type 1, subtype 3): 256 decay rates, one per chemical; a later gene overrides ----
    genome->Rewind();
    found = genome->FindNextGene(1, 3, 5, 0);
    while (found != 0)
    {
        int n = 256;
        int i = 0;
        do
        {
            m_chemicals[i].m_halfLife = (BYTE)genome->ReadClamped(0, 255);
            i++;
            n--;
        } while (n != 0);
        found = genome->FindNextGene(1, 3, 5, 0);
    }

    // ---- initial concentration genes (type 1, subtype 4): set one chemical to a starting level ----
    genome->Rewind();
    found = genome->FindNextGene(1, 4, 5, 0);
    while (found != 0)
    {
        int chemical = genome->ReadClamped(0, 255);
        int concentration = genome->ReadClamped(0, 255);
        m_chemicals[chemical].m_concentration = (BYTE)concentration;
        found = genome->FindNextGene(1, 4, 5, 0);
    }
}

// Finds the byte a receptor writes or an emitter reads. organ 0 asks the brain (tissue = lobe), organ 1 asks the
// creature itself (see Creature::GetLocus). Any other organ gives NULL. 'emitter' picks which locus map to use, since
// the same numbers mean different bytes for receptors and emitters.
// 0x00416060
BYTE* CBiochemistry::GetLocusAddress(int emitter, BYTE organ, BYTE tissue, BYTE locus)
{
    switch (organ) {
    case 0:
        return static_cast<LocusOwner&>(*m_owner->m_brain).GetLocus(emitter, tissue, locus);
    case 1:
        return static_cast<LocusOwner&>(*m_owner).GetLocus(emitter, tissue, locus);
    }
    return NULL;
}

// One biochemistry step: emitters, then receptors, then reactions, then decay of every chemical. All levels are
// clamped to 0..255.
// 0x004160c0
void CBiochemistry::Update(DWORD tick)
{
    int i;
    // ---- emitters: a body / brain byte above the threshold releases chemical ----
    Emitter* emitter = m_emitters;
    i = 0;
    if (0 < m_emitterCount) {
        do {
            UINT signal;
            UINT id;
            UINT sum;
            BYTE clamped;
            if ((emitter->m_flags & 4) == 0) {
                signal = (UINT)*emitter->m_address;
            } else {
                signal = 0xff - *emitter->m_address;
            }
            if (signal != 0) {
                int above;
                // only every m_rate ticks, and only by the amount the signal is above the threshold
                if ((tick % (UINT)emitter->m_rate == 0) &&
                    (above = signal - emitter->m_threshold, 0 < above)) {
                    // analogue: emit gain * excess / 256; digital (flag 2): emit the full gain
                    if ((emitter->m_flags & 2) == 0) {
                        id = (UINT)emitter->m_chemical;
                        if (id != 0) {
                            BYTE amount = (BYTE)((UINT)emitter->m_gain * above >> 8);
                            sum = (UINT)m_chemicals[id].m_concentration + (UINT)amount;
                            goto joined;
                        }
                    } else {
                        id = (UINT)emitter->m_chemical;
                        if (id != 0) {
                            sum = (UINT)m_chemicals[id].m_concentration + (UINT)emitter->m_gain;
joined:
                            clamped = (BYTE)sum;
                            if (0xfe < sum) {
                                clamped = 0xff;
                            }
                            m_chemicals[id].m_concentration = clamped;
                        }
                    }
                    // flag 1: the locus is a one-shot event, reset it once it has been turned into chemical
                    if ((emitter->m_flags & 1) != 0) {
                        *emitter->m_address = 0;
                    }
                }
            }
            i = i + 1;
            emitter = emitter + 1;
        } while (i < m_emitterCount);
    }

    // ---- receptors: chemical level above the threshold moves a locus away from its nominal value ----
    i = 0;
    Receptor* receptor = m_receptors;
    if (0 < m_receptorCount) {
        do {
            if (receptor->m_chemical != 0) {
                int above = (UINT)m_chemicals[receptor->m_chemical].m_concentration -
                            (UINT)receptor->m_threshold;
                if (above < 0) {
                    above = 0;
                }
                UINT value = 0;
                if (above != 0) {
                    if ((receptor->m_flags & 2) == 0) {
                        value = (UINT)receptor->m_gain * above >> 8;
                    } else {
                        value = (UINT)receptor->m_gain;
                    }
                }
                if ((receptor->m_flags & 1) == 0) {
                    value = (UINT)receptor->m_nominal + (value & 0xff);
                    if (0xfe < value) {
                        value = 0xff;
                    }
                } else {
                    value = (UINT)receptor->m_nominal - (value & 0xff);
                    if ((int)value < 1) {
                        value = 0;
                    }
                }
                *receptor->m_address = (BYTE)value;
            }
            i = i + 1;
            receptor = receptor + 1;
        } while (i < m_receptorCount);
    }

    // ---- reactions: count1 A + count2 B -> count3 C + count4 D ----
    i = 0;
    Reaction* reaction = m_reactions;
    if (0 < m_reactionCount) {
        do {
            // amount = how many "reaction units" the scarcer reactant allows. A missing reactant (id 0) does not
            // limit it (255), so a reaction with no reactants at all makes its products out of nothing every time.
            BYTE amount = 0xff;
            BYTE amount2 = 0xff;
            if (reaction->m_reactant1 != 0) {
                amount = m_chemicals[reaction->m_reactant1].m_concentration / reaction->m_count1;
            }
            if (reaction->m_reactant2 != 0) {
                amount2 = m_chemicals[reaction->m_reactant2].m_concentration / reaction->m_count2;
            }
            if (amount2 < amount) {
                amount = amount2;
            }
            if (amount != 0) {
                // the reaction speed works like a half-life: the part of 'amount' that Decay would remove reacts
                BYTE left = amount;
                left = Decay(&left, reaction->m_rate, tick);
                BYTE reacted = amount - left;

                UINT id = (UINT)reaction->m_reactant1;
                BYTE delta = reaction->m_count1 * reacted;
                if (id != 0) {
                    int v = (UINT)m_chemicals[id].m_concentration - (UINT)delta;
                    if (v < 1) {
                        v = 0;
                    }
                    m_chemicals[id].m_concentration = (BYTE)v;
                }

                id = (UINT)reaction->m_reactant2;
                delta = reaction->m_count2 * reacted;
                if (id != 0) {
                    int v = (UINT)m_chemicals[id].m_concentration - (UINT)delta;
                    if (v < 1) {
                        v = 0;
                    }
                    m_chemicals[id].m_concentration = (BYTE)v;
                }

                id = (UINT)reaction->m_product1;
                // REVIEW-BUG R-GA-05: delta is a BYTE, so count3 * reacted wraps past 255. For the reactants this
                // cannot happen (reacted <= level / count), but a product with a big count, e.g. 1 A -> 16 B with 20
                // units reacting, adds (320 & 255) = 64 instead of filling up to 255. The second product below has
                // the same wrap (the explicit & 0xff).
                delta = reaction->m_count3 * reacted;
                if (id != 0) {
                    UINT v = (UINT)m_chemicals[id].m_concentration + (UINT)delta;
                    if (0xfe < v) {
                        v = 0xff;
                    }
                    m_chemicals[id].m_concentration = (BYTE)v;
                }

                id = (UINT)reaction->m_product2;
                if (id != 0) {
                    UINT v = (UINT)m_chemicals[id].m_concentration +
                             ((UINT)reaction->m_count4 * (UINT)reacted & 0xff);
                    if (0xfe < v) {
                        v = 0xff;
                    }
                    m_chemicals[id].m_concentration = (BYTE)v;
                }
            }
            i = i + 1;
            reaction = reaction + 1;
        } while (i < m_reactionCount);
    }

    // ---- decay: every chemical fades at its own genetic half-life ----
    Chemical* chemical = m_chemicals;
    i = 0x100;
    do {
        if (chemical->m_concentration != 0) {
            BYTE value = Decay(&chemical->m_concentration, chemical->m_halfLife, tick);
            chemical->m_concentration = value;
        }
        chemical = chemical + 1;
        i = i - 1;
    } while (i != 0);
}
