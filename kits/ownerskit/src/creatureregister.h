// ---- Overview (plain English) ----
// One entry of the Owner's Kit's "birth register": ten text fields about one norn. It is the
// kit's copy of the game's own CCreatureRegister (game/src/creatureregister.h) and uses the same
// slot meanings: [0] the creature's moniker (genetic ID, in hex), [1] its name, [2] / [3] its
// parents' monikers, [4] the birth date / time, [5] the birthplace text, and [6]..[9], which the
// game leaves free for the kits: the Owner's Kit uses them for the owner's name, address, phone
// number and e-mail address. The registration page fills a record from the game's
// "dde: getb data" reply.
// COwnerSheet keeps all entries the player has registered in m_records and saves them to the
// file "The Register" in the Creatures folder.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") register record CCreatureRegister (reconstruction; members in
// src/creatureregister.cpp; queue 9 "Items + CCreatureRegister", tick 9 prep 2026-12-06). Ported from applets/funeralkit
// src/creatureregister.h (read-only, its FINAL version), every address re-keyed by archive/match/rekey_items_g9.py and checked by
// archive/match/verify_ported_g9.py (archive/logs/verify-ported-g9.log, archive/logs/pair-creatureregister-g9.log: the 5 ported members
// byte-identical to Funeral Kit's 0x00408660..0x004088cf, -0x16b0). NEW here: Copy 0x00407220 (written from the bytes). The same pattern
// as Creatures.exe's COwner (creatures1 src/owner.h: a CObject with an untouched DWORD +0x04 and an array of archived CStrings, one set
// to the construction time; its destructor empties each, its Serialize archives each without a base call): ten strings here.
// Users: COwnerSheet's file constructs it at 0x00401090, 0x00401630 and 0x00401df0 (new 0x30; the sheet's records); 0x00401df0 makes a
// copy of its argument (new CCreatureRegister, Copy(arg), then CObArray::SetAtGrow on the sheet's +0xb44 array at index [+0xb4c]) and
// returns it (Copy's result ignored).
// IMPLEMENT_SERIAL(CCreatureRegister, CObject, 1) is written out in src/creatureregister.cpp: 0x30 bytes, vtable 0x0040ed70 (5 slots:
// GetRuntimeClass 0x00407050, scalar deleting destructor 0x00407130, Serialize 0x004071e0, CObject's AssertValid / Dump), CRuntimeClass
// 0x00412488 ("CCreatureRegister" 0x00412470, schema 1, CreateObject 0x00406fb0, _GetBaseClass 0x00407020 returns RUNTIME_CLASS(CObject)).
// Names: CCreatureRegister is the runtime-class name; m_unknown04 / m_strings / Copy are INVENTED (Copy: not operator=, it returns
// TRUE, not *this).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A register entry: a saveable MFC object (DECLARE_SERIAL style) holding ten strings.
class CCreatureRegister : public CObject {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCreatureRegister;  // 0x00412488 (schema 1)
    static CObject* __stdcall CreateObject();           // 0x00406fb0
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00407050

    CCreatureRegister();                                // 0x00407060 m_strings[4] = the current time ("%H:%M %b %d %Y")
    virtual ~CCreatureRegister();                       // 0x00407150 (scalar deleting destructor 0x00407130, vtable +0x04): empties
                                                        // the ten strings
    virtual void Serialize(CArchive& ar);               // vtable +0x08, 0x004071e0: ar << / >> m_strings[0..9] (no base call)
    // 0x00407220 NEW: m_strings[i] = pSrc->m_strings[i] for i = 0..9 (CString::operator=(const CString&)); m_unknown04 not copied;
    // returns TRUE
    BOOL Copy(const CCreatureRegister* pSrc);

// (Unused extra field kept so the record has the same 0x30-byte layout as the game's.)
    DWORD m_unknown04;       // +0x04 not touched by any CCreatureRegister member (Copy does not copy it)
// The ten text fields; see the overview above for which slot holds what.
    CString m_strings[10];   // +0x08 [4] = the construction time, CTime::Format("%H:%M %b %d %Y") (format string 0x004124a0)
};
VALIDATE_SIZE(CCreatureRegister, 0x30);
VALIDATE_OFFSET(CCreatureRegister, m_unknown04, 0x04);
VALIDATE_OFFSET(CCreatureRegister, m_strings, 0x08);
