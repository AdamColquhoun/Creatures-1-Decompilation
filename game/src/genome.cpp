// ---- Overview (plain English) ----
// Reading and breeding genomes. Gene layout in the byte stream (offsets from the "gene" marker):
//   +0 'g','e','n','e'  +4 type  +5 subtype  +6 id  +7 generation  +8 switch-on age  +9 flags  +10.. data
// flags: 1 may mutate, 2 may be duplicated, 4 may be deleted, 8 male only, 0x10 female only.
// Readers call Rewind, then FindNextGene(type, subtype, ...) to jump to the data of each matching gene and
// ReadClamped to pull out the values one byte at a time. Crossover / Cross / CopyGene / CopyCodon build a child's
// genome from its parents with crossover, rare mutations, duplications and deletions.
// Creatures.exe (Creatures 1) genome (reconstruction). Class declaration: src/genome.h.
// Expanded from IMPLEMENT_SERIAL(CGenome, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405360 scalar deleting destructor, 0x00405290 the
// AFX_CLASSINIT initializer (static object below), EH funclets. Not reconstructed yet (stage B): the file constructor
// 0x004052b0.
#include <windows.h>
#include <string.h>
#include "genome.h"
#include "skeleton.h"
#include "mapdata.h"

// RE_CLASS(CGenome)
// RE_HOOK(CreateObject, 0x00405200)
// RE_HOOK(GetRuntimeClass, 0x004052a0)
// RE_HOOK(Init, 0x004052d0)
// RE_HOOK(CGenome, 0x004052f0)
// RE_HOOK(~CGenome, 0x00405380)
// RE_HOOK(Serialize, 0x00405510)
// RE_HOOK(WriteEnd, 0x00405a00)
// RE_HOOK(NextGene, 0x00405a20)
// RE_HOOK(GeneKey, 0x00405a50)
// RE_HOOK(FindGene, 0x00405a70)
// RE_HOOK(CopyGene, 0x00405ab0)
// RE_HOOK(CopyCodon, 0x00405b30)
// RE_HOOK(GenerateMoniker, 0x00405bb0)
// RE_HOOK(Rewind, 0x00405ca0)
// RE_HOOK(ReadClamped, 0x00405cb0)
// RE_HOOK(SkipToGene, 0x00405d00)
// RE_HOOK(IsGext, 0x00405d30)
// RE_HOOK(CountGenes, 0x00405d50)
// RE_HOOK(FindNextGene, 0x00405da0)
// RE_HOOK(Expresses, 0x00405e50)
// RE_HOOK(GeneGeneration, 0x00405ea0)
// RE_HOOK(Cross, 0x004058a0)
// RE_HOOK(IsMonikerInUse, 0x00405c20)
// RE_HOOK(CGenome, 0x004053f0)
// RE_HOOK(Crossover, 0x004056e0)
// RE_HOOK(SaveToFile, 0x00405810)

// MFC run-time type plumbing (IMPLEMENT_SERIAL written out by hand).
static CRuntimeClass* __stdcall CGenome_GetBaseClass()  // 0x00405270
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CGenome::classCGenome = {
    "CGenome", sizeof(CGenome), 1, &CGenome::CreateObject, &CGenome_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGenome(RUNTIME_CLASS(CGenome));

// Reads a CGenome pointer from a save file, creating the object when needed.
// 0x004052b0 (IMPLEMENT_SERIAL; data audit D08: declared only until 2026-12-19)
CArchive& AFXAPI operator>>(CArchive& ar, CGenome*& pOb)
{
    pOb = (CGenome*)ar.ReadObject(RUNTIME_CLASS(CGenome));
    return ar;
}

// Factory used by MFC when loading: makes an empty genome.
// 0x00405200
CObject* __stdcall CGenome::CreateObject()
{
    return static_cast<CObject*>(new CGenome);
}

// Returns the class description for MFC.
// 0x004052a0
CRuntimeClass* CGenome::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCGenome;
}

// Resets to an empty male genome at life stage 0 with no data.
// 0x004052d0
void CGenome::Init()
{
    m_sex = 1;
    m_data = NULL;
    m_length = 0;
    m_moniker = 0;
    m_cursor = NULL;
    m_age = 0;
}

// Empty genome (see Init).
// 0x004052f0
CGenome::CGenome()
{
    Init();
}

// Frees the gene data.
// 0x00405380
CGenome::~CGenome()
{
    operator delete(m_data);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
}

// Saves / loads the genome inside a save file: length, moniker, sex, age (4+4+4+1 bytes), then the raw gene bytes.
// 0x00405510
void CGenome::Serialize(CArchive& ar)
{
    int i;

    if (ar.IsStoring())
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(int*)ar.m_lpBufCur = m_length;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_moniker;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(int*)ar.m_lpBufCur = m_sex;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur = m_age;
        ar.m_lpBufCur += 1;

        i = 0;
        if (0 < m_length)
        {
            do
            {
                BYTE value = m_data[i];
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.Flush();
                i++;
                *ar.m_lpBufCur = value;
                ar.m_lpBufCur += 1;
            } while (i < m_length);
            return;
        }
    }
    else
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_length = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_moniker = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_sex = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_age = *ar.m_lpBufCur;
        ar.m_lpBufCur += 1;

        i = 0;
        // the length comes straight from the file and is trusted as is
        m_data = new BYTE[m_length];
        m_cursor = m_data;
        if (0 < m_length)
        {
            do
            {
                BYTE* dest = m_data + i;
                if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                    ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
                i++;
                *dest = *ar.m_lpBufCur;
                ar.m_lpBufCur += 1;
            } while (i < m_length);
        }
    }
    return;
}

// Writes the "gend" end marker at the cursor and sets the length to everything written so far.
// 0x00405a00
void CGenome::WriteEnd()
{
    BYTE* cursor = m_cursor;
    *(DWORD*)cursor = 0x646e6567;  // 'gend'
    m_cursor = cursor + 4;
    m_length = (int)((cursor + 4) - m_data);
}

// Moves the cursor from the current gene to the start of the next one. Returns 0 at the end marker "gend".
// The marker is searched byte by byte, so the cursor may sit at any offset.
// REVIEW-BUG R-GA-06: there is no check against m_length here or in SkipToGene: a genome file without "gend"
// (damaged or hand-made) makes the scan run off the end of the buffer. Also, gene data that happens to contain
// the bytes "gene" would be taken as the start of a new gene.
// 0x00405a20
int CGenome::NextGene()
{
    DWORD marker;

    m_cursor++;
    do {
        marker = *(DWORD*)m_cursor;
        m_cursor++;
        if (marker == GENOME_GEND) {
            return 0;
        }
    } while (marker != GENOME_GENE);
    m_cursor--;
    return 1;
}

// Identity of the gene at the cursor: type, subtype and id packed into one number (generation not included).
// 0x00405a50
UINT CGenome::GeneKey()
{
    return m_cursor[4] << 16 | m_cursor[5] << 8 | m_cursor[6];
}

// Puts the cursor on the first gene with this key, searching from the start. Returns 0 if there is none.
// 0x00405a70
int CGenome::FindGene(int key)
{
    Rewind();
    do {
        if (GeneKey() == (UINT)key) {
            return 1;
        }
    } while (NextGene() != 0);
    return 0;
}

// Copies one whole gene from src's cursor to ours, advancing both. The 8 bytes of marker, type, subtype, id and
// generation are copied exactly; the switch-on age and the data bytes may mutate if the gene's flag 1 allows it;
// the flags byte itself is copied exactly.
// 0x00405ab0
void CGenome::CopyGene(CGenome* src)
{
    int count = 8;
    BYTE mutate = src->m_cursor[9] & 1;  // flags byte, bit 0: this gene may mutate
    do {
        *m_cursor = *src->m_cursor;
        src->m_cursor++;
        count--;
        m_cursor++;
    } while (count != 0);
    CopyCodon(src, mutate);  // the switch-on age
    *m_cursor = *src->m_cursor;  // the flags byte, never mutated
    src->m_cursor++;
    m_cursor++;
    while (*(DWORD*)src->m_cursor != GENOME_GENE && *(DWORD*)src->m_cursor != GENOME_GEND) {
        CopyCodon(src, mutate);
    }
}

// Copies one byte. If mutation is allowed, there is a 1 in 1601 chance to flip one bit; bit 0 is picked half the
// time, bit 1 a quarter of the time and so on, so small changes are much more likely than big ones.
// 0x00405b30
void CGenome::CopyCodon(CGenome* src, int mutate)
{
    BYTE codon = *src->m_cursor;
    src->m_cursor++;
    if (mutate != 0) {
        if (rand() % 1601 == 0) {
            BYTE bit = 1;
            for (int i = 0; i < 8; i++) {
                if (rand() % 2 != 0)
                    break;
                bit *= 2;
            }
            // REVIEW-QUIRK R-GA-07: if all 8 coin tosses come up 0 (1 in 256), 'bit' has been doubled past 128 and
            // wrapped to 0 in the BYTE, so the "mutation" changes nothing.
            codon ^= bit;
        }
    }
    *m_cursor = codon;
    m_cursor++;
}

// Picks a fresh random moniker (the creature's 4-character id, used as its genome file name) that no creature in the
// world uses. In memory the bytes are: a digit, then three capital letters (b, c, a below).
// REVIEW-BUG R-GA-08: only creatures currently in the world (alive or dead) are checked, not genome files already on
// disk (e.g. exported creatures or genomes kept for the family tree). A clash, about 1 in 175760 per birth, makes
// SaveToFile overwrite the other creature's genome file.
// 0x00405bb0
void CGenome::GenerateMoniker()
{
    do {
        if (m_moniker != 0) {
            int inUse = IsMonikerInUse();
            if (inUse == 0) {
                return;
            }
        }
        int a = rand();
        int b = rand();
        int c = rand();
        int d = rand();
        m_moniker = (((a % 26 + 65) << 16 | (b % 26 + 65)) << 8) | ((c % 26 + 65) << 16) | (d % 10 + 48);
    } while (true);
}

// Goes back to the start of the gene data.
// 0x00405ca0
void CGenome::Rewind()
{
    m_cursor = m_data;
}

// Reads the next byte as a value in [min, max]. Out-of-range values are not cut off but wrapped round (min + value
// modulo the range size), so a mutation still produces a legal, if different, value.
// Note: if max < min (e.g. a lobe with no neurons gives max = -1) the range size is 0 and this divides by zero.
// 0x00405cb0
int CGenome::ReadClamped(int min, int max)
{
    int value = *m_cursor;
    m_cursor++;
    if (value < min || max < value) {
        return min + value % ((max - min) + 1);
    }
    return value;
}

// Reads a raw 4-byte value at the cursor.
// 0x00405cf0 (data audit D08: declared only until 2026-12-19): `mov edx, [ecx+8]; mov eax, [edx]; add edx, 4;
// mov [ecx+8], edx; ret`
DWORD CGenome::ReadDword()
{
    DWORD value = *(DWORD*)m_cursor;
    m_cursor += 4;
    return value;
}

// Scans forward to the next "gene" marker and leaves the cursor just after it (on the type byte). Returns 0 at
// "gend".
// 0x00405d00
int CGenome::SkipToGene()
{
    DWORD marker;
    do {
        marker = *(DWORD*)m_cursor;
        m_cursor++;
        if (marker == GENOME_GEND)
            return 0;
    } while (marker != GENOME_GENE);
    m_cursor += 3;  // the loop moved 1 past the marker start; skip the remaining 3 marker bytes
    return 1;
}

// If the cursor is on a "gext" marker, skips it and returns 1.
// 0x00405d30
int CGenome::IsGext()
{
    if (*(DWORD*)m_cursor == GENOME_GEXT) {
        m_cursor += 4;
        return 1;
    }
    return 0;
}

// Counts the genes of a type / subtype at any life stage (mode 1), for the sex of this genome.
// 0x00405d50
int CGenome::CountGenes(int type, int subtype, int numSubtypes)
{
    Rewind();
    int count = 0;
    while (FindNextGene(type, subtype, numSubtypes, 1) != 0) {
        count++;
    }
    return count;
}

// The main gene search: moves forward to the next gene of this type and subtype that is expressed now and leaves the
// cursor on its first data byte. 'mode' picks the age test (see Expresses). Genes marked male-only (flag 8) or
// female-only (flag 0x10) are skipped for the other sex; a gene with both flags is expressed in both.
// Note that type and subtype also go through ReadClamped, so an out-of-range (mutated) type is wrapped into range.
// 0x00405da0
int CGenome::FindNextGene(int type, int subtype, int numSubtypes, int mode)
{
    int result;
    int value;
    UINT flags;

    do {
        do {
            do {
                do {
                    result = SkipToGene();
                    if (result == 0) {
                        return 0;
                    }
                    result = ReadClamped(0, 2);
                } while (result != type);
                result = ReadClamped(0, numSubtypes - 1);
            } while (result != subtype);
            m_cursor++;  // skip the id
            m_cursor++;  // skip the generation
            value = ReadClamped(0, 255);  // switch-on age
            result = Expresses((BYTE)value, mode);
        } while (result == 0);
        flags = ReadClamped(0, 255);
        // keep looking while the gene is sex-limited and not for this sex
    } while (((flags & 0x18) != 0) && (((flags & 8) == 0) || (m_sex != 1)) &&
             (((flags & 0x10) == 0) || (m_sex != 2)));
    return 1;
}

// Age test for FindNextGene: mode 0 = only genes that switch on exactly at this genome's life stage, mode 1 = any
// age, mode 2 = only genes present from birth (age 0).
// 0x00405e50
BOOL CGenome::Expresses(BYTE age, int mode)
{
    if (mode == 0) {
        return m_age == age;
    }
    if (mode == 1) {
        return TRUE;
    }
    if (mode == 2) {
        return age == 0;
    }
    return TRUE;
}

// The generation byte of the gene just found (the cursor is 3 bytes past it, after age and flags).
// 0x00405ea0
int CGenome::GeneGeneration()
{
    return m_cursor[-3];
}

// File extension of genome files ("<moniker>.gen").
static char s_genomeExt[4] = "gen";  // 0x00438cf0

// Loads the genome file of a moniker, for the given sex and life stage. Moniker 0 gives an empty genome. A missing
// file makes CFile throw an exception.
// 0x004053f0
CGenome::CGenome(DWORD moniker, int sex, BYTE age)
{
    Init();
    m_moniker = moniker;
    m_sex = sex;
    m_age = age;
    if (moniker != 0) {
        CFile file(MakeFilePath(moniker, s_genomeExt, 5, IsFileLocal(moniker, s_genomeExt, 5, TRUE)), CFile::modeRead);
        CFileStatus status;
        file.GetStatus(status);
        m_data = new BYTE[status.m_size];
        m_length = file.Read(m_data, status.m_size);
        file.Close();
        Rewind();
    }
}

// Breeding: loads both parents' genomes, makes a child genome by crossover (or a straight copy if there is no
// father, i.e. father 0), records the parents' monikers in the first gene and saves it under a new moniker.
// 0x004056e0
DWORD CGenome::Crossover(DWORD mother, DWORD father)
{
    CGenome mum(mother, 1, 0);
    CGenome dad(father, 1, 0);
    CGenome child;
    child.GenerateMoniker();
    UINT length = mum.m_length;
    if (mum.m_length < dad.m_length)
        length = dad.m_length;
    // room for the longer parent plus 50000 bytes of slack for duplicated genes
    child.m_data = new BYTE[length + 50000];
    child.m_length = 0;
    if (father == 0) {
        memcpy(child.m_data, mum.m_data, mum.m_length);
        child.m_length = mum.m_length;
    } else {
        child.Cross(&mum, &dad);
    }
    child.Rewind();
    // the first gene is the header gene: +10 is its first data byte, +11 and +15 hold mother and father monikers
    *(DWORD*)(child.m_cursor + 11) = mother;
    *(DWORD*)(child.m_cursor + 15) = father;
    child.SaveToFile();
    return child.m_moniker;
}

// Writes the gene data to "<moniker>.gen", replacing any file of that name.
// 0x00405810
void CGenome::SaveToFile()
{
    CFile file(MakeFilePath(m_moniker, s_genomeExt, 5, TRUE), CFile::modeCreate | CFile::modeWrite);
    file.Write(m_data, m_length);
    file.Close();
}

// Crossover: copies runs of 10..100 genes from one parent, then switches to the same place (same gene key) in the
// other parent and carries on. At each switch there is a 1 in 81 chance of an error: half the time the gene at the
// switch point is duplicated (if its flag 2 allows; the extra copy gets its generation byte bumped), half the time
// it is skipped, i.e. deleted (if its flag 4 allows).
// REVIEW-BUG R-GA-09: nothing checks that the child still fits in its buffer (longer parent + 50000 bytes). Many
// duplications, or a switch that lands earlier in the other parent (FindGene finds the FIRST gene with the key, and
// duplicates share their key), could write past the end of the buffer.
// 0x004058a0
void CGenome::Cross(CGenome* mum, CGenome* dad)
{
    UINT lastKey = 0;
    CGenome* source;
    CGenome* other;

    mum->Rewind();
    dad->Rewind();
    Rewind();
    if (rand() % 2) {
        source = mum;
        other = dad;
    } else {
        source = dad;
        other = mum;
    }
    for (;;) {
        int count = rand() % 91 + 10;
        for (int i = 0; i < count; i++) {
            if (*(DWORD*)source->m_cursor == GENOME_GEND) {
                WriteEnd();
                return;
            }
            lastKey = source->GeneKey();
            CopyGene(source);
        }
        // only switch parents where the other parent has the same gene, and not in the middle of a run of
        // duplicates (next gene has the same key as the last one copied)
        if (!other->FindGene(source->GeneKey()))
            continue;
        if (source->GeneKey() == lastKey)
            continue;
        CGenome* previous = source;
        source = other;
        other = previous;
        int error = 0;
        if (rand() % 81 == 0)
            error = rand() % 2 + 1;
        if (error == 1 && (other->m_cursor[9] & 2)) {
            // duplication: copy the switch-point gene from the parent we are leaving too (the new source copies it
            // again next). The generation byte is bumped in the parent's in-memory copy, which is never saved.
            other->m_cursor[7]++;
            CopyGene(other);
        } else if (error == 2 && (source->m_cursor[9] & 4)) {
            // deletion: skip the switch-point gene in the new source
            if (!source->NextGene()) {
                WriteEnd();
                return;
            }
        }
    }
}

// Is this moniker used by any creature in the world, alive or dead? (Dead objects are checked for class 4, creatures.)
// 0x00405c20
int CGenome::IsMonikerInUse()
{
    int i;
    for (i = 0; i < g_creatures.GetSize(); i++) {
        if (((Skeleton*)g_creatures[i])->m_moniker == m_moniker)
            return 1;
    }
    for (i = 0; i < g_deadObjects.GetSize(); i++) {
        Object* object = (Object*)g_deadObjects[i];
        if ((object->m_classifier & 0xff000000) == 0x04000000 && ((Skeleton*)object)->m_moniker == m_moniker)
            return 1;
    }
    return 0;
}
