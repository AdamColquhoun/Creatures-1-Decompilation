// ---- Overview (plain English) ----
// Declares CPhasedSprite, a set of sprite frames loaded from one .spr file (for example the ten digits,
// or the two states of the blinking clock). A frame is drawn by number, or the frames in turn.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) animated sprite: a list of CSprite frames sharing one pixel block, drawn one
// after the other (reconstruction; members in src/phasedsprite.cpp). NOT derived from CSprite: its _GetBaseClass 0x00404450 returns
// RUNTIME_CLASS(CObject). Users: CScorePage (members built by its constructor 0x004073a0, destroyed by its funclets; SerializeFrames from
// 0x00408db0 / 0x004090c0 with a block the page allocated itself or NULL; Draw from 0x00408130 / 0x004084e0 / 0x00408980, e.g. the digit
// frames frame = n % 10 with transparent = TRUE and pClip = NULL).
// IMPLEMENT_SERIAL(CPhasedSprite, CObject, 0) is written out in src/phasedsprite.cpp. SerializeFrames is NOT the virtual
// CObject::Serialize (vtable slot +0x08 stays CObject's 0x00401310; invented name).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "sprite.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A numbered set of sprite frames sharing one block of pixels.
class CPhasedSprite : public CObject {  // 0x28 bytes, vtable 0x0040a8c8 (5 slots: GetRuntimeClass, scalar deleting destructor 0x00404520,
                                        // CObject's three), CRuntimeClass 0x0040c328
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhasedSprite;     // 0x0040c328 (schema 0; its _GetBaseClass, 0x00404450, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x004043e0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00404480

    CObArray m_frames;    // +0x04 (0x14 bytes: m_pData +0x08, m_nSize +0x0c) one CSprite* per frame (CSprite frames own no bits)
    BYTE* m_pBits;        // +0x18 the block the frames' rows live in (own allocation, or the caller's)
    BOOL m_bMyBits;       // +0x1c TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_phase;          // +0x20 the frame Draw(..., -1) shows next (constructor: 0)
    DWORD m_bitsSize;     // +0x24 size of the block in bytes (archived as a DWORD); not set by the constructor

    CPhasedSprite();                                                               // 0x00404490
    virtual ~CPhasedSprite();                                                      // 0x00404540 (scalar deleting destructor 0x00404520)
    void SerializeFrames(CArchive& ar, BYTE* pBits);                               // 0x00404610 (invented name)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame);  // 0x004047f0 frame -1: the next phase
};
#pragma pack(pop)
VALIDATE_SIZE(CPhasedSprite, 0x28);
VALIDATE_OFFSET(CPhasedSprite, m_frames, 0x04);
VALIDATE_OFFSET(CPhasedSprite, m_pBits, 0x18);
VALIDATE_OFFSET(CPhasedSprite, m_bMyBits, 0x1c);
VALIDATE_OFFSET(CPhasedSprite, m_phase, 0x20);
VALIDATE_OFFSET(CPhasedSprite, m_bitsSize, 0x24);
