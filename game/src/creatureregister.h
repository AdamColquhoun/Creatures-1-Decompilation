// ---- Overview (plain English) ----
// The "register" record carried by every creature: ten text fields like an entry
// in a birth register. Creature (creature.h) holds one as its m_register member and
// saves it with the creature. Known uses of the slots, from creature.cpp/macro.cpp:
//   [0] the creature's moniker (genetic ID) in hex, [1] its name,
//   [2] and [3] its parents' monikers in hex, [4] the time it was created,
//   [5] the birthplace text. [6]..[9] are free text the kits can set.
// The applet kits read and write all ten through the CAOS/DDE "data" request as a
// '|' separated list.
// Creatures.exe (Creatures 1) creature register (reconstruction): a 48 byte saved object holding ten strings, the
// fifth set to the construction time. Members are in src/creatureregister.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// One creature's register entry: ten strings, saved and loaded as a block.
class CCreatureRegister : public CObject {  // vtable 0x004342e0, CRuntimeClass 0x0043a108
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0042abc0
    static const CRuntimeClass classCCreatureRegister;          // 0x0043a108 (its _GetBaseClass, 0x0042ac30, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0042ac60

// In practice Creature's constructor stores the creature's own address in
// m_unknown04; it is never saved or read back.
    DWORD m_unknown04;     // +0x04 not touched by any CCreatureRegister member
// The ten register strings (see the overview above for what each slot holds).
    CString m_strings[10];  // +0x08 [4] = the construction time, CTime::Format("%H:%M %b %d %Y")

    CCreatureRegister();                              // 0x0042ac70
    virtual ~CCreatureRegister();                     // 0x0042ad60 (scalar deleting destructor 0x0042ad40, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x0042adf0, vtable +0x08
};
VALIDATE_SIZE(CCreatureRegister, 0x30);
VALIDATE_OFFSET(CCreatureRegister, m_strings, 0x08);
