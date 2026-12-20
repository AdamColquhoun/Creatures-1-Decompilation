// ---- Overview (plain English) ----
// A creature's DNA. The genome is a byte string of genes. Each gene starts with the 4 letters "gene" followed by a
// header: type, subtype, id, generation, switch-on age and flags (mutable, duplicable, deletable, male-only,
// female-only), then its data bytes. The last gene is followed by "gend". Brain, biochemistry, stimulus, instinct,
// pose and gait genes are all read through FindNextGene + ReadClamped. Genomes live in files named after the
// creature's 4-character moniker; Crossover breeds two parents into a child file, with random mutations.
// Creatures.exe (Creatures 1) genome (reconstruction): a 25 byte saved object holding a creature's gene data, a byte
// stream of genes, each starting with a 'gene' marker, ended by 'gend'. Members are in src/genome.cpp; the
// DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#define GENOME_GENE 0x656e6567  // 'gene' as a little-endian DWORD
#define GENOME_GEND 0x646e6567  // 'gend': end of the gene data
#define GENOME_GEXT 0x74786567  // 'gext'

#pragma pack(push, 1)
// One genome plus a read cursor, filtered by sex and life stage (only matching genes are "expressed").
class CGenome : public CObject {  // vtable 0x00432ae8, CRuntimeClass 0x00438cd8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00405200
    static const CRuntimeClass classCGenome;         // 0x00438cd8 (its _GetBaseClass, 0x00405270, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x004052a0

    BYTE* m_data;      // +0x04 gene data (operator new'd)
    BYTE* m_cursor;    // +0x08 read / write cursor into m_data
    int m_length;      // +0x0c bytes of gene data
    DWORD m_moniker;   // +0x10 four character moniker
    int m_sex;         // +0x14 1 male (the default), 2 female
    BYTE m_age;        // +0x18 life stage whose genes are expressed

    CGenome();                             // 0x004052f0
    CGenome(DWORD moniker, int sex, BYTE age);  // 0x004053f0: loads the moniker's genome file (none for moniker 0)
    virtual ~CGenome();                    // 0x00405380 (scalar deleting destructor 0x00405360, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x00405510, vtable +0x08
    void Init();                           // 0x004052d0
    void WriteEnd();                       // 0x00405a00
    int NextGene();                        // 0x00405a20
    UINT GeneKey();                        // 0x00405a50
    int FindGene(int key);                 // 0x00405a70
    void CopyGene(CGenome* src);           // 0x00405ab0
    void CopyCodon(CGenome* src, int mutate);  // 0x00405b30
    void GenerateMoniker();                // 0x00405bb0
    void SaveToFile();                     // 0x00405810: writes the genome file of m_moniker (CFile create | write, m_data, m_length)
    int IsMonikerInUse();                  // 0x00405c20: a live creature (g_creatures) or a dead one (g_deadObjects) has m_moniker
    void Cross(CGenome* mum, CGenome* dad);  // 0x004058a0: writes a crossover of the two (runs of 10..100 genes, 1/81 duplication or deletion)
    static DWORD Crossover(DWORD mother, DWORD father);  // 0x004056e0: makes and saves a child genome, returns its moniker
    void Rewind();                         // 0x00405ca0
    int ReadClamped(int min, int max);     // 0x00405cb0
    DWORD ReadDword();                     // 0x00405cf0 the DWORD at m_cursor, which moves on 4
    int SkipToGene();                      // 0x00405d00
    int IsGext();                          // 0x00405d30
    int CountGenes(int type, int subtype, int numSubtypes);               // 0x00405d50
    int FindNextGene(int type, int subtype, int numSubtypes, int mode);   // 0x00405da0
    BOOL Expresses(BYTE age, int mode);    // 0x00405e50
    int GeneGeneration();                  // 0x00405ea0: the generation byte of the gene header FindNextGene just read
};
#pragma pack(pop)
VALIDATE_SIZE(CGenome, 0x19);
CArchive& AFXAPI operator>>(CArchive& ar, CGenome*& pOb);  // 0x004052b0 (IMPLEMENT_SERIAL)
VALIDATE_OFFSET(CGenome, m_moniker, 0x10);
VALIDATE_OFFSET(CGenome, m_age, 0x18);
