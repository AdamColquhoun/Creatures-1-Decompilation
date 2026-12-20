// ---- Overview (plain English) ----
// An "owner" record: six strings, the second holding the time it was created.
// It is modelled on the creature register (creatureregister.h) and was probably
// meant to describe the player who owns a world or a creature. No code in the
// game refers to it by name; MFC can still create one while loading a saved file
// that names the class "COwner". It looks like a leftover of an unfinished feature.
// Creatures.exe (Creatures 1) owner record (reconstruction): a 32 byte saved object holding six strings, the second
// set to the construction time. Members are in src/owner.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Six saved strings; slot 1 = creation time stamp. No other slot has a known meaning.
class COwner : public CObject {  // vtable 0x00433140, CRuntimeClass 0x00438ed8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00409140
    static const CRuntimeClass classCOwner;          // 0x00438ed8 (its _GetBaseClass, 0x004091b0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x004091e0

    DWORD m_unknown04;     // +0x04 not touched by any COwner member
    CString m_strings[6];  // +0x08 [1] = the construction time, CTime::Format("%H:%S, %#x")

    COwner();                              // 0x004091f0
    virtual ~COwner();                     // 0x004092e0 (scalar deleting destructor 0x004092c0, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x00409370, vtable +0x08
};
VALIDATE_SIZE(COwner, 0x20);
VALIDATE_OFFSET(COwner, m_strings, 0x08);
