// ---- Overview (plain English) ----
// Disease logic: how a bacterium is created, copied with mutation, saved, how it poisons its host each tick, and
// how it spreads to other creatures or back into the world's pool of strains. See bacterium.h for the fields.
// Creatures.exe (Creatures 1) bacterium (reconstruction). Class declaration: src/bacterium.h.
// Expanded from IMPLEMENT_SERIAL(CBacterium, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040a2f0 scalar deleting destructor, 0x0040a230 the
// AFX_CLASSINIT initializer (static object below).
#include <windows.h>
#include <stdlib.h>
#include "bacterium.h"
#include "biochemistry.h"
#include "creature.h"
#include "mapdata.h"

// RE_CLASS(CBacterium)
// RE_HOOK(CreateObject, 0x0040a1a0)
// RE_HOOK(GetRuntimeClass, 0x0040a240)
// RE_HOOK(CBacterium, 0x0040a250)
// RE_HOOK(operator=, 0x0040a360)
// RE_HOOK(Serialize, 0x0040a3a0)
// RE_HOOK(Infect, 0x0040a530)
// RE_HOOK(MutateInto, 0x0040a550)
// RE_HOOK(Affect, 0x0040a620)
// RE_HOOK(Spread, 0x0040a6b0)

// MFC run-time type plumbing (IMPLEMENT_SERIAL written out by hand).
static CRuntimeClass* __stdcall CBacterium_GetBaseClass()  // 0x0040a210
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CBacterium::classCBacterium = {
    "CBacterium", sizeof(CBacterium), 1, &CBacterium::CreateObject, &CBacterium_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CBacterium(RUNTIME_CLASS(CBacterium));

// Factory used by MFC when loading.
// 0x0040a1a0
CObject* __stdcall CBacterium::CreateObject()
{
    return new CBacterium;
}

// Returns the class description for MFC.
// 0x0040a240
CRuntimeClass* CBacterium::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCBacterium;
}

// A new, inactive (state 0) random strain: a random antigen and four random toxins, default thresholds.
// 0x0040a250
CBacterium::CBacterium()
{
    m_value4 = 0;
    m_value6 = 0xb4;
    m_value7 = 0x50;
    m_value5 = (BYTE)(rand() % 8 - 8);
    for (int i = 0; i < 4; i++) {
        m_values[i] = (BYTE)(rand() % 4 - 24);
    }
}

// Plain field-by-field copy.
// 0x0040a360
CBacterium& CBacterium::operator=(const CBacterium& source)
{
    m_value4 = source.m_value4;
    m_value6 = source.m_value6;
    m_value7 = source.m_value7;
    m_value5 = source.m_value5;
    for (int i = 0; i < 4; i++)
        m_values[i] = source.m_values[i];
    return *this;
}

// Saves / loads the 8 bytes: state, antigen, cure level, spread level, then the four toxins.
// 0x0040a3a0
void CBacterium::Serialize(CArchive& ar)
{
    if (!ar.IsStoring()) {
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value4 = *ar.m_lpBufCur++;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value5 = *ar.m_lpBufCur++;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value6 = *ar.m_lpBufCur++;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
        }
        m_value7 = *ar.m_lpBufCur++;
        int i = 0;
        do {
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
                ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + 1);
            }
            m_values[i] = *ar.m_lpBufCur++;
            i++;
        } while (i < 4);
        return;
    }

    BYTE value = m_value4;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
        ar.Flush();
    }
    *ar.m_lpBufCur++ = value;
    value = m_value5;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
        ar.Flush();
    }
    *ar.m_lpBufCur++ = value;
    value = m_value6;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
        ar.Flush();
    }
    *ar.m_lpBufCur++ = value;
    value = m_value7;
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
        ar.Flush();
    }
    *ar.m_lpBufCur++ = value;
    int i = 0;
    do {
        value = m_values[i];
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) {
            ar.Flush();
        }
        i++;
        *ar.m_lpBufCur++ = value;
    } while (i < 4);
}

// Passes this disease on to a creature, unless it already has an established infection (state 2).
// 0x0040a530
void CBacterium::Infect(Creature* creature)
{
    if (creature->m_bacterium.m_value4 < 2) {
        MutateInto(&creature->m_bacterium);
    }
}

// Copies this strain into dest, marks it active (state 1) and maybe mutates one property. With r = 0..100:
// 81..100 change a toxin, 71..80 nudge the establish level m_value7 (max 0x82), 61..70 nudge the cure level m_value6 (min 0x82),
// 51..60 pick a new antigen, 0..50 no change.
// 0x0040a550
void CBacterium::MutateInto(CBacterium* dest)
{
    *dest = *this;

    int r = rand() % 101;
    if (r > 80) {
        int index = rand() % 4;
        // REVIEW-BUG R-GA-10: the new toxin id is rand() % 4, i.e. chemical 0..3, not a toxin (232..235 as in the
        // constructor, rand() % 4 - 24). So this "mutation" removes a toxin (0) or swaps it for one of the
        // low-numbered ordinary chemicals 1..3; it looks like the "- 24" was forgotten.
        dest->m_values[index] = (BYTE)(rand() % 4);
        dest->m_value4 = 1;
        return;
    }
    if (r < 71) {
        if (r < 61) {
            if (r > 50) {
                dest->m_value4 = 1;
                dest->m_value5 = (BYTE)(rand() % 8 - 8);
                return;
            }
        } else {
            // +-10 in BYTE arithmetic: a cure level near 255 can wrap round to a small number, which is then raised to
            // the floor 0x82 (REVIEW-QUIRK R-GA-11: the same wrap can happen to the establish level below if it falls
            // under 10; it then wraps to about 250 and is cut back to 0x82)
            dest->m_value6 = (BYTE)(dest->m_value6 + rand() % 21 - 10);
            if (dest->m_value6 < 0x82) {
                dest->m_value6 = 0x82;
                dest->m_value4 = 1;
                return;
            }
        }
    } else {
        dest->m_value7 = (BYTE)(dest->m_value7 + rand() % 21 - 10);
        if (dest->m_value7 > 0x82) {
            dest->m_value7 = 0x82;
        }
    }
    dest->m_value4 = 1;
    return;
}

// Called every biochemistry tick for the host (also when it is dead). While infected: if the antibody (antigen id -
// 8) is above the cure level the infection ends; otherwise add 0x50 of the antigen and 0x1e of each toxin.
// 0x0040a620
void CBacterium::Affect(CBiochemistry* biochemistry)
{
    if (m_value4 != 0) {
        int id = m_value5;
        BYTE antibody = biochemistry->m_chemicals[id - 8].m_concentration;
        if (m_value4 == 1 && antibody < m_value7) {
            m_value4 = 2;
        }
        if (m_value6 < antibody) {
            m_value4 = 0;
            return;
        }
        // REVIEW-QUIRK R-GA-12: this "no antigen" check comes after m_chemicals[id - 8] has already been read; with
        // id 0 that would be index -8. Antigen ids are always 248..255 here, so the check is dead code in practice.
        if (id != 0) {
            UINT sum = biochemistry->m_chemicals[id].m_concentration + 0x50;
            if (sum > 0xfe) {
                sum = 0xff;
            }
            biochemistry->m_chemicals[id].m_concentration = (BYTE)sum;
        }
        int i = 0;
        do {
            id = m_values[i];
            if (id != 0) {
                UINT sum = biochemistry->m_chemicals[id].m_concentration + 0x1e;
                if (sum > 0xfe) {
                    sum = 0xff;
                }
                biochemistry->m_chemicals[id].m_concentration = (BYTE)sum;
            }
            i++;
        } while (i < 4);
    }
}

// Contagion step for an infected host: tries to infect the first other creature that can hear it (1 chance in 5).
// If nobody is in earshot, now and then (1 in 11) the strain goes back into the world's pool: the oldest pool entry
// is dropped and a mutated copy of this one is added at the end.
// 0x0040a6b0
void CBacterium::Spread(Creature* creature)
{
    if (m_value4 == 0)
        return;
    // only the first creature in earshot of the host is tried
    for (int i = 0; i < g_creatures.GetSize(); i++) {
        Creature* other = (Creature*)g_creatures.GetAt(i);
        if (creature != other && creature->CanHear(other)) {
            if (rand() % 5 == 0)
                Infect(other);
            return;
        }
    }
    // nobody to infect: now and then the oldest strain is dropped and this one mutates into the last slot
    if (rand() % 11 == 0) {
        for (int i = 0; i < 99; i++)
            g_mapData->m_bacteria[i] = g_mapData->m_bacteria[i + 1];
        MutateInto(&g_mapData->m_bacteria[99]);
    }
}
