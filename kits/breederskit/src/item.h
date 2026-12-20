// ---- Overview (plain English) ----
// CItem is one entry of the kit's object catalogue: a small picture (CSprite) with a name and a
// description, read from a data file. The shop page shows the current item's picture and text;
// CShopItem adds the quantity and the CAOS script that puts the object into the game world.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") item CItem (reconstruction; members in src/item.cpp; queue 9 Items, tick 9).
// Ported from applets/funeralkit src/item.h (= Injector's CItem): all 6 members and their 12 compiler-generated helpers are identical to
// Funeral Kit's 0x0040a6f0..0x0040aa0f at +0xd70 byte for byte, modulo relocated dwords and call / jmp targets
// (archive/logs/verify-items-bytes-g9.log). A picture (a CSprite, drawn into a page's CDIB) and two archived strings. Breeder's Kit's
// derived class is CShopItem (src/shopitem.h, 0x24 bytes: Breeder's Kit's own layout, not Injector's 0x78 class).
// IMPLEMENT_SERIAL(CItem, CObject, 1) is written out in src/item.cpp: 0x14 bytes, vtable 0x0040ffa0 (5 slots: GetRuntimeClass 0x0040b500,
// scalar deleting destructor 0x0040b5b0, Serialize 0x0040b680, CObject's AssertValid / Dump copies 0x00402260 / 0x00402270), CRuntimeClass
// 0x004126a0 ("CItem" 0x00412698, schema 1, CreateObject 0x0040b460, _GetBaseClass 0x0040b4d0 returns RUNTIME_CLASS(CObject)).
// Names: CItem is the runtime-class name; Draw and every member variable name are INVENTED (Injector's names, from what its code
// did with them; Breeder's Kit's user is CAddObjectPage, traced in its own groups).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CSprite;  // src/sprite.h

// A catalogue entry: picture + name + description, saved/loaded with MFC archives.
class CItem : public CObject {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCItem;             // 0x004126a0 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x0040b460
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040b500

    CItem();                                           // 0x0040b510 m_pCanvas = m_pSprite = NULL
    virtual ~CItem();                                  // 0x0040b5d0 (scalar deleting destructor 0x0040b5b0, vtable +0x04): deletes
                                                       // the sprite (whatever m_pCanvas), empties both strings
    // vtable +0x08, 0x0040b680: store: m_pSprite->SerializeBits(ar, NULL) (no NULL test), ar << m_name << m_description; load: the old
    // sprite is deleted only while m_pCanvas is set, then a new CSprite, and only if the allocation succeeded SerializeBits /
    // ar >> m_name >> m_description
    virtual void Serialize(CArchive& ar);
    // 0x0040b760 (invented name; caller CAddObjectPage 0x0040d470 (item +0xa4, the page's DIB +0x1b4, a centring POINT, TRUE)):
    // m_pSprite->Draw(pDst, transparent, pPos, NULL)
    void Draw(CDIB* pDst, POINT* pPos, BOOL transparent);

    CString m_name;          // +0x04 the first archived string
    CString m_description;   // +0x08 the second archived string
    CSprite* m_pSprite;      // +0x0c the picture (Serialize's load creates it; the destructor deletes it)
    CDIB* m_pCanvas;         // +0x10 a CDIB pointer (Injector: its dialog's first picture's DIB); only Serialize's load reads it
};
VALIDATE_SIZE(CItem, 0x14);
VALIDATE_OFFSET(CItem, m_name, 0x04);
VALIDATE_OFFSET(CItem, m_description, 0x08);
VALIDATE_OFFSET(CItem, m_pSprite, 0x0c);
VALIDATE_OFFSET(CItem, m_pCanvas, 0x10);
