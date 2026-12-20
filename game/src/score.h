// ---- Overview (plain English) ----
// The game's running statistics, saved with the application settings. Five counters:
//   [0] eggs hatched, [1] eggs laid, [2] creatures died, [3] creatures alive,
//   [4] population sum: every 1200 ticks (about 2 minutes) the current population
//       size is added to it, so it grows with "creature-time" lived.
// CAOS scripts bump [0]..[3] (HATC, NEGG, DIED, LIVE); creatures entering or leaving
// the world change [3]. The status bar's score is [1] * 256 + [4], capped at 99999.
// After each change Notify() tells the applet in kit slot 8 that the score changed.
// Creatures.exe (Creatures 1) score (reconstruction): a 24 byte saved object with five counters (SFCApp holds the only
// instance at +0xe4; the global theScore points at it). Members are in src/score.cpp; the DECLARE_SERIAL members are
// written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The score counters (see the overview). theScore points at the one instance.
class CScore : public CObject {  // vtable 0x00432c38, CRuntimeClass 0x00438dc8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00406b90
    static const CRuntimeClass classCScore;          // 0x00438dc8 (its _GetBaseClass, 0x00406c00, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00406c30

    int m_values[5];  // +0x04 counters, 0 when constructed (callers: Add(0, 1), Add(2, 1), Add(3, +-1), Add(4, n); Get(1), Get(4))

    CScore();                              // 0x00406c40
    BOOL Add(int index, int amount);       // 0x00406d30
    int Get(int index);                    // 0x00406d60
    void Notify();                         // 0x00406d80
    virtual void Serialize(CArchive& ar);  // 0x00406de0, vtable +0x08
};
VALIDATE_SIZE(CScore, 0x18);
VALIDATE_OFFSET(CScore, m_values, 0x04);

extern CScore* theScore;  // 0x0043a158, set by the constructor
