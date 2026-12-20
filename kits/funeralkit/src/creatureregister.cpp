// ---- Overview (plain English) ----
// The birth-register record: a constructor that stamps the current time into field 4, and Serialize, which
// reads or writes the ten strings in order (MFC CString archive format: a length prefix, then the characters).
//
// SCAFFOLD (ticks 13-14 prep, queue 13): every hooked member is the placeholder body; the reference bodies are refs/photoitem/creatureregister_ref.cpp.
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") register record CCreatureRegister (reconstruction; ticks 13-14, queue 13). Class
// declaration: src/creatureregister.h. NEW class, written from FuneralKit.exe's own bytes (Creatures.exe's COwner is the pattern only).
// Expanded from IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed as source:
// 0x004086d0 _GetBaseClass (the static function below), 0x004086e0 / 0x004086f0 the AFX_CLASSINIT initializer (static object
// 0x004117f8), 0x004087e0 the scalar deleting destructor, the EH funclets 0x004086c2 (CreateObject: CObject::operator delete
// 0x00401670), 0x004087aa (constructor: ~CString of the Format temporary), 0x004087b2 / 0x004087d2 (constructor unwind: the eh vector
// destructor iterator over m_strings, ~CObject 0x00401650), 0x00408866 / 0x00408886 (destructor: the same); the CRT's eh vector
// constructor / destructor iterators 0x0040ced0 / 0x0040cda0 (the m_strings array construction / destruction).
#include <windows.h>
#include "creatureregister.h"

// RE_CLASS(CCreatureRegister)
// RE_HOOK(CreateObject, 0x00408660)
// RE_HOOK(GetRuntimeClass, 0x00408700)
// RE_HOOK(CCreatureRegister, 0x00408710)
// RE_HOOK(~CCreatureRegister, 0x00408800)
// RE_HOOK(Serialize, 0x00408890)

// MFC run-time type information (serialisable, schema 1).
static CRuntimeClass* __stdcall CCreatureRegister_GetBaseClass()  // 0x004086d0
{
    return RUNTIME_CLASS(CObject);  // MFC40 data ordinal 1627
}

const CRuntimeClass CCreatureRegister::classCCreatureRegister = {
    "CCreatureRegister", sizeof(CCreatureRegister), 1, &CCreatureRegister::CreateObject, &CCreatureRegister_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCreatureRegister(RUNTIME_CLASS(CCreatureRegister));  // 0x004117f8

// MFC factory function: makes an empty record.
// 0x00408660
CObject* __stdcall CCreatureRegister::CreateObject()
{
    return new CCreatureRegister;
}

// Returns the run-time class record ("CCreatureRegister").
// 0x00408700
CRuntimeClass* CCreatureRegister::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCreatureRegister::classCCreatureRegister;
}

// Constructor: field 4 = the current time, e.g. "14:30 Jan 12 1997" (overwritten when a record is read).
// 0x00408710
CCreatureRegister::CCreatureRegister()
{
    m_strings[4] = CTime::GetCurrentTime().Format("%H:%M %b %d %Y");
}

// Destructor: empties the ten strings.
// 0x00408800
CCreatureRegister::~CCreatureRegister()
{
    for (int i = 0; i < 10; i++)
        m_strings[i].Empty();
}

// Writes or reads the ten strings, one after the other.
// 0x00408890
void CCreatureRegister::Serialize(CArchive& ar)
{
    int count = 10;
    CString* pString = m_strings;
    if (ar.IsStoring()) {
        do {
            ar << *pString;
            count--;
            pString++;
        } while (count != 0);
        return;
    }
    do {
        ar >> *pString;
        count--;
        pString++;
    } while (count != 0);
    return;
}
