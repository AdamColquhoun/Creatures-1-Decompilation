// ---- Overview (plain English) ----
// CPhasedSprite is an animation: a list of CSprite frames that share one pixel block. It can draw a
// chosen frame, or the "current" one and then step to the next (looping). The heart, the eye, the
// thermometer, the six brain lobes and the gauge needles are all phased sprites.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") CPhasedSprite, an array of CSprite frames sharing one pixel block (queue 9 Sprite B,
// queue groups 8-9 prep 2026-12-12; members in src/phasedsprite.cpp). It derives directly from CObject, not CSprite. Ported from
// applets/breederskit src/phasedsprite.h (read-only, its FINAL version), every address re-keyed and checked against this program's
// bytes by archive/match/verify_ported_g8_9.py (archive/logs/verify-ported-g8-9.log: the seven members identical modulo relocations /
// call targets). NEW here: operator>> 0x004061a0 (IMPLEMENT_SERIAL's extraction operator, unreferenced). Users here: CScannerPage
// 0x0040bb40 and CGauge 0x0040e040 (LoadFrames).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "sprite.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A list of animation frames (CSprite) plus the shared pixel block and the current frame number.
class CPhasedSprite : public CObject {  // 0x28 bytes; target vtable 0x004128c0 and runtime-class symbol 0x00416250
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhasedSprite;     // 0x00416250 (schema 0; its _GetBaseClass, 0x00406160, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x004060f0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00406190

    CObArray m_frames;    // +0x04 (0x14 bytes: m_pData +0x08, m_nSize +0x0c) one CSprite* per frame (CSprite frames own no bits)
    BYTE* m_pBits;        // +0x18 the block the frames' rows live in (own allocation, or the caller's)
    BOOL m_bMyBits;       // +0x1c TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_phase;          // +0x20 the frame Draw(..., -1) shows next (constructor: 0)
    DWORD m_bitsSize;     // +0x24 size of the block in bytes (archived as a DWORD); not set by the constructor

    CPhasedSprite();                                                               // 0x004061c0
    virtual ~CPhasedSprite();                                                      // 0x00406270
    void SerializeFrames(CArchive& ar, BYTE* pBits);                               // 0x00406340 (invented name)
    BOOL LoadFrames(LPCSTR pszBase, int count);                                     // 0x00406520 loads base_0.bmp ... base_(count-1).bmp
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame);  // 0x00406610 frame -1: the next phase
};
#pragma pack(pop)
VALIDATE_SIZE(CPhasedSprite, 0x28);
VALIDATE_OFFSET(CPhasedSprite, m_frames, 0x04);
VALIDATE_OFFSET(CPhasedSprite, m_pBits, 0x18);
VALIDATE_OFFSET(CPhasedSprite, m_bMyBits, 0x1c);
VALIDATE_OFFSET(CPhasedSprite, m_phase, 0x20);
VALIDATE_OFFSET(CPhasedSprite, m_bitsSize, 0x24);

CArchive& AFXAPI operator>>(CArchive& ar, CPhasedSprite*& pOb);  // 0x004061a0 (IMPLEMENT_SERIAL; NEW, unreferenced)
