// ---- Overview (plain English) ----
// CSprite: an 8-bit picture drawn into a CDIB (opaque, or with colour 0 transparent). Holds the
// objects' pictures from the .cob files and the canvas background.
// Injector.exe (Creatures 1 applet "Object Injector") sprite: one 8-bit image with its own row stride, drawn into a CDIB (reconstruction;
// members in src/sprite.cpp). The pixel rows are stored bottom-up like a DIB's; index 0 is the transparent colour of the transparent
// Draw. The pixels are either the sprite's own allocation (m_bMyBits) or part of a block shared by the frames of a CPhasedSprite
// (src/phasedsprite.h). The same source as Score Kit's CSprite (applets/scorekit src/sprite.h; its 7 members identical modulo
// addresses) plus ONE new member, Load (an 8-bit .bmp file read through a CFile, CDIB::Load's pattern). Users in Injector: CItem
// (0x00401220 SerializeBits, 0x00401300 Draw), CObjectInjectorDlg (constructor 0x00401460 builds its +0x7a4 member, 0x00403ab0 Draw,
// 0x00403bf0 Load("Alima.bmp")); CPhasedSprite has no user here.
// IMPLEMENT_SERIAL(CSprite, CObject, 0) is written out in src/sprite.cpp. SerializeBits is NOT the virtual CObject::Serialize (vtable
// slot +0x08 stays CObject's 0x00401350): it is a separate non-virtual member with a second argument (invented name).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A 256-colour picture, rows bottom-up, padded to a 4-byte stride.
class CSprite : public CObject {  // 0x18 bytes, vtable 0x0040b660 (5 slots: GetRuntimeClass, scalar deleting destructor 0x00404670,
                                  // CObject's Serialize / AssertValid / Dump 0x00401350 / 0x00401370 / 0x00401380), CRuntimeClass 0x0040e230
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSprite;           // 0x0040e230 (schema 0; its _GetBaseClass, 0x004045c0, returns RUNTIME_CLASS(CObject))
    static CObject* __stdcall CreateObject();          // 0x00404550
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004045f0

    BYTE* m_pBits;    // +0x04 the rows, bottom-up (own allocation, or a part of the caller's block)
    BOOL m_bMyBits;   // +0x08 TRUE: m_pBits is this object's own allocation (constructor: TRUE)
    int m_stride;     // +0x0c bytes per row (archived together with m_height as 8 raw bytes); not set by the constructor
    int m_height;     // +0x10 rows; not set by the constructor
    int m_width;      // +0x14 pixels per row (archived as a WORD; Load: biWidth); not set by the constructor

    CSprite();                                                          // 0x00404600
    virtual ~CSprite();                                                 // 0x00404690 (scalar deleting destructor 0x00404670, vtable +0x04)
    void SerializeBits(CArchive& ar, BYTE* pBits);                      // 0x00404710 (invented name) pBits: the caller's pixel block (load)
    BOOL Load(LPCSTR pszFileName);                                      // 0x00404810 NEW (no Score Kit counterpart): an 8-bit .bmp file
    BYTE* GetPixelAddress(int x, int y);                                // 0x00404a10 NULL when x >= m_width or y >= m_height (signed)
    void Draw(CDIB* pDst, BOOL transparent, POINT* pPos, RECT* pClip);  // 0x00404a40 pPos / pClip in pDst coordinates (pClip may be NULL)
};
#pragma pack(pop)
VALIDATE_SIZE(CSprite, 0x18);
VALIDATE_OFFSET(CSprite, m_pBits, 0x04);
VALIDATE_OFFSET(CSprite, m_bMyBits, 0x08);
VALIDATE_OFFSET(CSprite, m_stride, 0x0c);
VALIDATE_OFFSET(CSprite, m_height, 0x10);
VALIDATE_OFFSET(CSprite, m_width, 0x14);
