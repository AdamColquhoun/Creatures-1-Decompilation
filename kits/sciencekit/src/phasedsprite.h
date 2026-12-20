// ---- Overview (plain English) ----
// CPhasedSprite is a little animation: a list of CSprite frames whose pixels
// all live in one memory block, read from one of the game's sprite files.
// Draw shows a given frame, or with frame -1 the next frame in turn, so
// calling it from a timer plays the animation in a loop.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") CPhasedSprite, an array of CSprite frames sharing one pixel block (queue 6 Sprite,
// queue groups 4-6 prep 2026-12-13; members in src/phasedsprite.cpp). It derives directly from CObject, not CSprite. Ported from
// applets/healthkit src/phasedsprite.h (read-only; there from Breeder's Kit's), cut to the six members this program has (Score Kit's
// set: no LoadFrames, no operator>>), every address re-keyed and checked against this program's bytes by
// archive/match/verify_ported_g4_6.py (archive/logs/verify-ported-g4-6.log: the six members identical modulo relocations / call
// targets). Users here: CInjectPage (its constructor 0x00409c00 builds arrays of them through the eh vector constructor iterator
// 0x004110a0, 0x28 bytes each, 2 and 5 elements) and CChromosonePage 0x0040e480; SerializeFrames from 0x0040a6a0 / 0x004105e0, Draw
// from the CInjectPage / CChromosonePage drawing code.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "sprite.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// An animation: several frames sharing one pixel block.
class CPhasedSprite : public CObject {  // 0x28 bytes; target vtable 0x004134e8 and runtime-class symbol 0x00416728
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhasedSprite;     // 0x00416728 (schema 0; its _GetBaseClass, 0x0040d9b0, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x0040d940
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040d9e0

    CObArray m_frames;    // +0x04 (0x14 bytes: m_pData +0x08, m_nSize +0x0c) one CSprite* per frame (CSprite frames own no bits)
    BYTE* m_pBits;        // +0x18 the block the frames' rows live in (own allocation, or the caller's)
    BOOL m_bMyBits;       // +0x1c TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_phase;          // +0x20 the frame Draw(..., -1) shows next (constructor: 0)
    DWORD m_bitsSize;     // +0x24 size of the block in bytes (archived as a DWORD); not set by the constructor

    CPhasedSprite();                                                               // 0x0040d9f0
    virtual ~CPhasedSprite();                                                      // 0x0040daa0 (scalar deleting destructor 0x0040da80)
    void SerializeFrames(CArchive& ar, BYTE* pBits);                               // 0x0040db70 (invented name)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame);  // 0x0040dd50 frame -1: the next phase
};
#pragma pack(pop)
VALIDATE_SIZE(CPhasedSprite, 0x28);
VALIDATE_OFFSET(CPhasedSprite, m_frames, 0x04);
VALIDATE_OFFSET(CPhasedSprite, m_pBits, 0x18);
VALIDATE_OFFSET(CPhasedSprite, m_bMyBits, 0x1c);
VALIDATE_OFFSET(CPhasedSprite, m_phase, 0x20);
VALIDATE_OFFSET(CPhasedSprite, m_bitsSize, 0x24);
