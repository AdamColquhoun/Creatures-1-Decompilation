// ---- Overview (plain English) ----
// Instincts are inborn lessons. An instinct gene says "when these senses are active and I do this action, I get this
// reward / punishment chemical". Norns learn them while asleep: during dreaming the creature replays each instinct
// in its brain (Process / Fire) step by step, as if it had really happened, so the brain's normal learning wires it in.
// Creatures.exe (Creatures 1) instinct (reconstruction): a 44 byte saved object built from an instinct gene: three
// (lobe, neuron) inputs, an action, a drive and a level. Members are in src/instinct.cpp; the DECLARE_SERIAL members
// are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CGenome;
class CBrain;
class CBiochemistry;

// One instinct from a gene, waiting to be dreamed.
class CInstinct : public CObject {  // vtable 0x004341f0, CRuntimeClass 0x00439c50
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00420830 (the default constructor is inline and empty)
    static const CRuntimeClass classCInstinct;       // 0x00439c50 (its _GetBaseClass, 0x00420920, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00420950

    int m_lobes[3];    // +0x04 input lobe ids (gene: 0..7)
    int m_neurons[3];  // +0x10 input neuron in each lobe (gene: 0..neuron count - 1)
    // the decision (lobe 6 neuron) to pretend was taken
    int m_action;      // +0x1c gene: 0..15
    // the chemical used as the reward or punishment (indexes the 256 chemicals)
    int m_drive;       // +0x20 gene: 0..255
    // the concentration that chemical is set to during the dream
    int m_level;       // +0x24 gene: 0..255
    // dream step counter used by Process (0 = not started yet)
    int m_value28;     // +0x28 0 when built from a gene

    CInstinct() {}
    CInstinct(CGenome* genome, CBrain* brain);  // 0x004213d0
    virtual void Serialize(CArchive& ar);       // 0x004214c0, vtable +0x08
    BOOL Process(CBrain* brain, CBiochemistry* biochemistry, DWORD tick);  // 0x004216c0 one step while dreaming; TRUE when done
    void Fire(CBrain* brain, CBiochemistry* biochemistry, DWORD tick);     // 0x00421740
};
VALIDATE_SIZE(CInstinct, 0x2c);
CArchive& AFXAPI operator>>(CArchive& ar, CInstinct*& pOb);  // 0x00420960 (IMPLEMENT_SERIAL)
VALIDATE_OFFSET(CInstinct, m_neurons, 0x10);
VALIDATE_OFFSET(CInstinct, m_value28, 0x28);
