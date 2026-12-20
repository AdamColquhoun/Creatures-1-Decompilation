// ---- Overview (plain English) ----
// One entry of the birth register "The Register", which the Owner's Kit keeps for every creature the player
// registered: ten text fields. The Funeral Kit only reads it, to find a dead creature's name and birth time.
// Fields used here: [0] the moniker (the creature's unique id as 8 lowercase hex digits), [1] the name,
// [4] the birth (registration) time "HH:MM Mon DD YYYY". The game keeps the same ten strings per creature
// (the "getb data" / "putb [..] data" CAOS commands), and the Owner's Kit copies them into this file.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") register record CCreatureRegister (reconstruction; members in
// src/creatureregister.cpp; ticks 13-14 = queue 13 "Items B"). NEW class in the applets (no byte-identical counterpart); the same
// pattern as Creatures.exe's COwner (creatures1 src/owner.h: a CObject with an untouched DWORD +0x04 and an array of archived CStrings,
// one set to the construction time; its destructor empties each, its Serialize archives each without a base call): ten strings here.
// Users: CGravePage 0x00409b20 reads "The Register" (the Creatures main directory + "The Register" 0x00411540): a WORD count, then
// count records through the virtual Serialize, stopping at the record whose m_strings[0] equals its name argument.
// IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) is written out in src/creatureregister.cpp: 0x30 bytes, vtable 0x0040ee48 (5 slots:
// GetRuntimeClass 0x00408700, scalar deleting destructor 0x004087e0, Serialize 0x00408890, CObject's AssertValid / Dump), CRuntimeClass
// 0x004114b8 ("CCreatureRegister" 0x004114a0, schema 1, CreateObject 0x00408660, _GetBaseClass 0x004086d0 returns RUNTIME_CLASS(CObject)).
// Names: CCreatureRegister is the runtime-class name; m_unknown04 / m_strings are INVENTED.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A birth-register record: ten archived strings (see the overview above).
class CCreatureRegister : public CObject {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCreatureRegister;  // 0x004114b8 (schema 1)
    static CObject* __stdcall CreateObject();           // 0x00408660
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00408700

    CCreatureRegister();                                // 0x00408710 m_strings[4] = the current time ("%H:%M %b %d %Y")
    virtual ~CCreatureRegister();                       // 0x00408800 (scalar deleting destructor 0x004087e0, vtable +0x04): empties
                                                        // the ten strings
    virtual void Serialize(CArchive& ar);               // vtable +0x08, 0x00408890: ar << / >> m_strings[0..9] (no base call)

    // m_unknown04: unused.
    DWORD m_unknown04;       // +0x04 not touched by any CCreatureRegister member (nor by CGravePage's reader)
    // m_strings: the ten fields ([0] moniker, [1] name, [4] birth time; the others are not used by this kit).
    CString m_strings[10];   // +0x08 [0] = the name CGravePage 0x00409b20 compares; [4] = the construction time, CTime::Format("%H:%M %b
                             // %d %Y") (format string 0x004114d0)
};
VALIDATE_SIZE(CCreatureRegister, 0x30);
VALIDATE_OFFSET(CCreatureRegister, m_unknown04, 0x04);
VALIDATE_OFFSET(CCreatureRegister, m_strings, 0x08);
