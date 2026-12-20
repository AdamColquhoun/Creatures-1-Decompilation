// ---- Overview (plain English) ----
// CPhasedSprite is a simple animation: a list of CSprite frames. Draw(..., -1) shows the current
// frame and moves on to the next one (wrapping round), so calling it on a timer plays the animation;
// Draw with a frame number shows that frame. Frames are loaded from numbered files "name_0.bmp",
// "name_1.bmp", ... or read from an archive where all frames share one pixel block.
//
// BreedersKit.exe CPhasedSprite, an array of CSprite frames sharing one pixel block. It derives directly from CObject, not CSprite.
// Methods are reconstructed from this executable; LoadFrames is a target-specific addition.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "sprite.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A cycle of animation frames (CSprite objects).
class CPhasedSprite : public CObject {  // 0x28 bytes; target vtable 0x0040fb18 and runtime-class symbol 0x004124a8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhasedSprite;     // 0x004124a8 (schema 0; its _GetBaseClass, 0x00407340, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x004072d0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00407370

    CObArray m_frames;    // +0x04 (0x14 bytes: m_pData +0x08, m_nSize +0x0c) one CSprite* per frame (CSprite frames own no bits)
    BYTE* m_pBits;        // +0x18 the block the frames' rows live in (own allocation, or the caller's)
    BOOL m_bMyBits;       // +0x1c TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_phase;          // +0x20 the frame Draw(..., -1) shows next (constructor: 0)
    DWORD m_bitsSize;     // +0x24 size of the block in bytes (archived as a DWORD); not set by the constructor

    CPhasedSprite();                                                               // 0x00407380
    virtual ~CPhasedSprite();                                                      // 0x00407430
    void SerializeFrames(CArchive& ar, BYTE* pBits);                               // 0x00407500 (invented name)
    BOOL LoadFrames(LPCSTR pszBase, int count);                                     // 0x004076e0 loads base_0.bmp ... base_(count-1).bmp
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip, int frame);  // 0x004077d0 frame -1: the next phase
};
#pragma pack(pop)
VALIDATE_SIZE(CPhasedSprite, 0x28);
VALIDATE_OFFSET(CPhasedSprite, m_frames, 0x04);
VALIDATE_OFFSET(CPhasedSprite, m_pBits, 0x18);
VALIDATE_OFFSET(CPhasedSprite, m_bMyBits, 0x1c);
VALIDATE_OFFSET(CPhasedSprite, m_phase, 0x20);
VALIDATE_OFFSET(CPhasedSprite, m_bitsSize, 0x24);
