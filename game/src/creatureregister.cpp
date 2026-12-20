// ---- Overview (plain English) ----
// The creature's "register" (see creatureregister.h): ten strings such as name,
// moniker, parents and birth time. This file only contains what MFC's
// IMPLEMENT_SERIAL macro would generate (so the object can be saved in a world
// file), plus a constructor that stamps the creation time and a Serialize that
// writes or reads the ten strings in order.
// Creatures.exe (Creatures 1) creature register (reconstruction). Class declaration: src/creatureregister.h.
// Expanded from IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0042ad40 scalar deleting destructor, 0x0042ac50 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x0042ac22/0x0042ad0a-0x0042ad32/0x0042adc6/0x0042ade6,
// and the eh vector constructor / destructor iterators 0x00431650 / 0x00431520 (member array construction).
#include <windows.h>
#include "creatureregister.h"

// RE_CLASS(CCreatureRegister)
// RE_HOOK(CreateObject, 0x0042abc0)
// RE_HOOK(GetRuntimeClass, 0x0042ac60)
// RE_HOOK(CCreatureRegister, 0x0042ac70)
// RE_HOOK(~CCreatureRegister, 0x0042ad60)
// RE_HOOK(Serialize, 0x0042adf0)

// MFC run-time type info: the base class of CCreatureRegister is CObject.
static CRuntimeClass* __stdcall CCreatureRegister_GetBaseClass()  // 0x0042ac30
{
    return RUNTIME_CLASS(CObject);
}

// The class descriptor MFC uses to recreate the object by name when loading a file
// (schema version 1).
const CRuntimeClass CCreatureRegister::classCCreatureRegister = {
    "CCreatureRegister", sizeof(CCreatureRegister), 1, &CCreatureRegister::CreateObject, &CCreatureRegister_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCreatureRegister(RUNTIME_CLASS(CCreatureRegister));

// Factory used by MFC when loading: makes a blank register.
// 0x0042abc0
CObject* __stdcall CCreatureRegister::CreateObject()
{
    return new CCreatureRegister;
}

// Returns the class descriptor above (MFC run-time type information).
// 0x0042ac60
CRuntimeClass* CCreatureRegister::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCCreatureRegister;
}

// New register: stamps slot 4 with the current time, e.g. "14:05 Dec 20 1996".
// 0x0042ac70
CCreatureRegister::CCreatureRegister()
{
    m_strings[4] = CTime::GetCurrentTime().Format("%H:%M %b %d %Y");
}

// Empties all ten strings (the CString members free their memory anyway).
// 0x0042ad60
CCreatureRegister::~CCreatureRegister()
{
    for (int i = 0; i < 10; i++)
        m_strings[i].Empty();
}

// Save/load: the ten strings are written (or read) one after another, slot 0 first.
// File layout: 10 x MFC CString (length prefix + characters). The m_unknown04 word is not saved.
// 0x0042adf0
void CCreatureRegister::Serialize(CArchive& ar)
{
    int count = 10;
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
