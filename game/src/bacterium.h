// ---- Overview (plain English) ----
// Disease. Each creature carries one CBacterium slot (Creature::m_bacterium); the world also keeps a pool of 100
// strains (g_mapData->m_bacteria). An active bacterium pumps its antigen and up to four toxins into the creature's
// blood every biochemistry tick, until the creature's immune system makes enough of the matching antibody (antigen
// id - 8). Bacteria jump to creatures within earshot (Spread) and mutate as they go (MutateInto).
// Creatures.exe (Creatures 1) bacterium (reconstruction): a 12 byte saved object (a disease of a creature): a state
// byte, an antigen chemical id, two thresholds and four toxin chemical ids. Members are in src/bacterium.cpp; the
// DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class Creature;
class CBiochemistry;

// One disease strain or one creature's current infection (state 0 = none).
class CBacterium : public CObject {  // vtable 0x004333e0, CRuntimeClass 0x00438f58
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0040a1a0
    static const CRuntimeClass classCBacterium;      // 0x00438f58 (its _GetBaseClass, 0x0040a210, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0040a240

    BYTE m_value4;      // +0x04 state: 0 when constructed, 1 after MutateInto, 2 once the antibody is below m_value7
    // (rand() % 8 - 8 wraps to 248..255 in a BYTE; the matching antibody is chemical id - 8, i.e. 240..247)
    BYTE m_value5;      // +0x05 antigen chemical id: rand() % 8 - 8 when constructed
    BYTE m_value6;      // +0x06 0xb4 when constructed (antibody level that ends the infection)
    // antibody level: while the antibody is below it, a new infection (state 1) becomes established (state 2);
    // an established infection can no longer be replaced by another strain (see Infect)
    BYTE m_value7;      // +0x07 0x50 when constructed
    // (rand() % 4 - 24 wraps to 232..235 in a BYTE; 0 = no toxin)
    BYTE m_values[4];   // +0x08 toxin chemical ids: rand() % 4 - 24 each when constructed

    CBacterium();                                     // 0x0040a250
    CBacterium& operator=(const CBacterium& source);  // 0x0040a360
    virtual void Serialize(CArchive& ar);             // 0x0040a3a0, vtable +0x08
    void Infect(Creature* creature);                  // 0x0040a530
    void MutateInto(CBacterium* dest);                // 0x0040a550
    void Affect(CBiochemistry* biochemistry);         // 0x0040a620
    void Spread(Creature* creature);                  // 0x0040a6b0 to the first creature that can hear the host (1 in 5), else mutate (1 in 11)
};
VALIDATE_SIZE(CBacterium, 0xc);
VALIDATE_OFFSET(CBacterium, m_value4, 0x04);
VALIDATE_OFFSET(CBacterium, m_values, 0x08);
