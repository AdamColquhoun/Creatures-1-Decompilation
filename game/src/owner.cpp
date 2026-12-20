// ---- Overview (plain English) ----
// Implementation of the COwner record (see owner.h): MFC save/load boilerplate,
// a constructor that stamps the current time into slot 1, and a Serialize that
// writes or reads the six strings in order. No other code in the game names it.
// Creatures.exe (Creatures 1) owner record (reconstruction). Class declaration: src/owner.h.
// Expanded from IMPLEMENT_SERIAL(COwner, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004092c0 scalar deleting destructor, 0x004091d0 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x004091a2/0x0040928a-0x004092b2/0x00409346/0x00409366,
// and the eh vector constructor / destructor iterators 0x00431650 / 0x00431520 (member array construction).
#include <windows.h>
#include "owner.h"

// RE_CLASS(COwner)
// RE_HOOK(CreateObject, 0x00409140)
// RE_HOOK(GetRuntimeClass, 0x004091e0)
// RE_HOOK(COwner, 0x004091f0)
// RE_HOOK(~COwner, 0x004092e0)
// RE_HOOK(Serialize, 0x00409370)

// MFC run-time type info: the base class of COwner is CObject.
static CRuntimeClass* __stdcall COwner_GetBaseClass()  // 0x004091b0
{
    return RUNTIME_CLASS(CObject);
}

// Class descriptor MFC uses to recreate a COwner by name when loading (schema 1).
const CRuntimeClass COwner::classCOwner = {
    "COwner", sizeof(COwner), 1, &COwner::CreateObject, &COwner_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_COwner(RUNTIME_CLASS(COwner));

// Factory used by MFC when loading: makes a blank owner record.
// 0x00409140
CObject* __stdcall COwner::CreateObject()
{
    return new COwner;
}

// Returns the class descriptor above (MFC run-time type information).
// 0x004091e0
CRuntimeClass* COwner::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCOwner;
}

// New owner record: stamps slot 1 with the current time.
// REVIEW-QUIRK R-GE-01: the format "%H:%S" is hours:SECONDS, not hours:minutes
// (%M), so the time reads e.g. "14:37" when it is really 14:05:37. The creature
// register uses "%H:%M"; this looks like a typo. Harmless: no code reads it.
// 0x004091f0
COwner::COwner()
{
    m_strings[1] = CTime::GetCurrentTime().Format("%H:%S, %#x");
}

// Empties all six strings.
// 0x004092e0
COwner::~COwner()
{
    for (int i = 0; i < 6; i++)
        m_strings[i].Empty();
}

// Save/load: the six strings, slot 0 first, each as an MFC CString. m_unknown04 is not saved.
// 0x00409370
void COwner::Serialize(CArchive& ar)
{
    int count = 6;
    CString* p = m_strings;
    if (ar.IsStoring()) {
        do {
            ar << *p;
            count--;
            p++;
        } while (count != 0);
        return;
    }
    do {
        ar >> *p;
        count--;
        p++;
    } while (count != 0);
    return;
}
