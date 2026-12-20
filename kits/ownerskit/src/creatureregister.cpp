// ---- Overview (plain English) ----
// The register record's few functions: create it (stamping the current date and time into slot 4),
// empty it, save / load its ten strings to an MFC archive, and copy all ten strings from another
// record. In the register file each record is simply its ten strings in order, each written in
// MFC's CString archive format (a length prefix followed by the characters).
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit")
// register record CCreatureRegister (reconstruction; queue 9 "Items + CCreatureRegister", tick 9 prep 2026-12-06). Class declaration:
// src/creatureregister.h. Ported from applets/funeralkit refs/photoitem/creatureregister_ref.cpp (read-only), every address re-keyed by
// archive/match/rekey_items_g9.py: the 5 ported members byte-identical to Funeral Kit's (archive/logs/verify-ported-g9.log). NEW: Copy
// 0x00407220, written from this program's bytes (refs).
// Expanded from IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed as source:
// 0x00407020 _GetBaseClass (the static function below), 0x00407030 / 0x00407040 the AFX_CLASSINIT initializer (static object
// 0x0041283c), 0x00407130 the scalar deleting destructor, the EH funclets 0x00407012 (CreateObject: CObject::operator delete
// 0x004022a0), 0x004070fa (constructor: ~CString of the Format temporary), 0x00407102 / 0x00407122 (constructor unwind: the eh vector
// destructor iterator over m_strings, ~CObject 0x00402320), 0x004071b6 / 0x004071d6 (destructor: the same); the CRT's eh vector
// constructor / destructor iterators 0x0040d6a0 / 0x0040d570 (the m_strings array construction / destruction).
// ORIGINAL QUIRK of Copy (reproduced, tested as such): m_unknown04 is not copied, pSrc is not NULL-tested, the result is always TRUE.
#include <windows.h>
#include "creatureregister.h"

// RE_CLASS(CCreatureRegister)
// RE_HOOK(CreateObject, 0x00406fb0)
// RE_HOOK(GetRuntimeClass, 0x00407050)
// RE_HOOK(CCreatureRegister, 0x00407060)
// RE_HOOK(~CCreatureRegister, 0x00407150)
// RE_HOOK(Serialize, 0x004071e0)
// RE_HOOK(Copy, 0x00407220)

// MFC helper: tells the runtime-class system that the record derives from CObject.
static CRuntimeClass* __stdcall CCreatureRegister_GetBaseClass()  // 0x00407020
{
    return RUNTIME_CLASS(CObject);  // MFC40 data ordinal 1627
}

const CRuntimeClass CCreatureRegister::classCCreatureRegister = {
    "CCreatureRegister", sizeof(CCreatureRegister), 1, &CCreatureRegister::CreateObject, &CCreatureRegister_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCreatureRegister(RUNTIME_CLASS(CCreatureRegister));  // 0x0041283c

// MFC factory function used when a record is read back from an archive.
// 0x00406fb0
CObject* __stdcall CCreatureRegister::CreateObject()
{
    return new CCreatureRegister;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x00407050
CRuntimeClass* CCreatureRegister::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCreatureRegister::classCCreatureRegister;
}

// New record: every string empty except slot 4, which gets the current time, e.g. "14:05 Dec 20 1996".
// 0x00407060
CCreatureRegister::CCreatureRegister()
{
    m_strings[4] = CTime::GetCurrentTime().Format("%H:%M %b %d %Y");
}

// Destroys a record: empties the ten strings first (MFC then frees them anyway).
// 0x00407150
CCreatureRegister::~CCreatureRegister()
{
    // Only the Empty() loop is source-level. The vftable store, SEH frame and
    // unwind states (1 -> 0 -> -1), the m_strings array destruction
    // (_dtor_strings 0x004071b6) and the CObject base destruction
    // (_dtor_CObject 0x004071d6) are compiler-generated from the class declaration.
    for (int i = 0; i < 10; i++)
        m_strings[i].Empty();
}

// Saves or loads the record: the ten strings one after the other, in slot order. Bit 0 of the
// archive's mode is set when loading (CArchive::load), clear when saving.
// 0x004071e0
void CCreatureRegister::Serialize(CArchive& ar)
{
    int count = 10;
    CString* p = &m_strings[0];

    if ((ar.m_nMode & 1) == 0)
    {
        do
        {
            ar << *p;
            count--;
            p++;
        } while (count != 0);
        return;
    }

    do
    {
        ar >> *p;
        count--;
        p++;
    } while (count != 0);
    return;
}

// Copies the ten strings of another record into this one. Always returns TRUE.
// 0x00407220
BOOL CCreatureRegister::Copy(const CCreatureRegister* pSrc)
{
    for (int i = 0; i < 10; i++)
        m_strings[i] = pSrc->m_strings[i];
    return TRUE;
}
