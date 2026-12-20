// ---- Overview (plain English) ----
// CPhasedSprite: a multi-frame animated sprite. Unused in the Injector (left over from the Score Kit).
// Injector.exe (Creatures 1 applet "Object Injector") animated sprite: a list of CSprite frames sharing one pixel block, drawn one
// after the other (reconstruction; members in src/phasedsprite.cpp). NOT derived from CSprite: its _GetBaseClass 0x00406580 returns
// RUNTIME_CLASS(CObject). The same source as Score Kit's CPhasedSprite (applets/scorekit src/phasedsprite.h): in Injector.exe nothing
// uses the class except its own CreateObject (IMPLEMENT_SERIAL), so /OPT:REF dropped SerializeFrames and Draw (Score Kit's invented
// names, used there by its CScorePage only); the 4 remaining members are identical modulo addresses. The data layout is kept whole.
// IMPLEMENT_SERIAL(CPhasedSprite, CObject, 0) is written out in src/phasedsprite.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "sprite.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// Frames of an animation sharing one pixel block (dead code here).
class CPhasedSprite : public CObject {  // 0x28 bytes, vtable 0x0040b918 (5 slots: GetRuntimeClass, scalar deleting destructor 0x00406650,
                                        // CObject's three), CRuntimeClass 0x0040e410
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhasedSprite;     // 0x0040e410 (schema 0; its _GetBaseClass, 0x00406580, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x00406510
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004065b0

    CObArray m_frames;    // +0x04 (0x14 bytes: m_pData +0x08, m_nSize +0x0c) one CSprite* per frame (CSprite frames own no bits)
    BYTE* m_pBits;        // +0x18 the block the frames' rows live in (own allocation, or the caller's)
    BOOL m_bMyBits;       // +0x1c TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_phase;          // +0x20 the next frame to draw (Score Kit's Draw(..., -1); constructor: 0)
    DWORD m_bitsSize;     // +0x24 size of the block in bytes (archived as a DWORD); not set by the constructor

    CPhasedSprite();                                                               // 0x004065c0
    virtual ~CPhasedSprite();                                                      // 0x00406670 (scalar deleting destructor 0x00406650)
    // SerializeFrames / Draw: absent from Injector.exe (/OPT:REF), not declared
};
#pragma pack(pop)
VALIDATE_SIZE(CPhasedSprite, 0x28);
VALIDATE_OFFSET(CPhasedSprite, m_frames, 0x04);
VALIDATE_OFFSET(CPhasedSprite, m_pBits, 0x18);
VALIDATE_OFFSET(CPhasedSprite, m_bMyBits, 0x1c);
VALIDATE_OFFSET(CPhasedSprite, m_phase, 0x20);
VALIDATE_OFFSET(CPhasedSprite, m_bitsSize, 0x24);
