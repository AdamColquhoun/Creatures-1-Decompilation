// ---- Overview (plain English) ----
// CItem: one object of a .cob object file, as far as its picture and text go (CShopItem adds the rest).
// Injector.exe (Creatures 1 applet "Object Injector") object item CItem (reconstruction; members in src/item.cpp; tick 12 = queue 13).
// CItem is the base of the objects an object file (.cob, "Object Files (*.cob)|*.cob||") holds: a picture (a CSprite, drawn into the
// dialog's preview CDIB) and two strings. App-specific: no Score Kit / Hatchery counterpart. The only derived class is CShopItem
// (src/shopitem.h), whose Serialize ends with CItem::Serialize; CObjectInjectorDlg loads CShopItems from the file (0x00403460) and
// writes them back (0x004036e0).
// IMPLEMENT_SERIAL(CItem, CObject, 1) is written out in src/item.cpp: 0x14 bytes, vtable 0x0040b000 (5 slots: GetRuntimeClass 0x004010a0,
// scalar deleting destructor 0x00401150, Serialize 0x00401220, CObject's AssertValid / Dump 0x00401370 / 0x00401380), CRuntimeClass
// 0x0040e058 ("CItem" 0x0040e050, schema 1, CreateObject 0x00401000, _GetBaseClass 0x00401070 returns RUNTIME_CLASS(CObject)).
// Names: CItem is the runtime-class name; Draw and every member variable name are INVENTED (from what the code does with them).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CSprite;  // src/sprite.h

// Picture + name + description of an injectable object.
class CItem : public CObject {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCItem;             // 0x0040e058 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x00401000
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004010a0

    CItem();                                           // 0x004010b0 m_pCanvas = m_pSprite = NULL
    virtual ~CItem();                                  // 0x00401170 (scalar deleting destructor 0x00401150, vtable +0x04): deletes
                                                       // the sprite (whatever m_pCanvas), empties both strings
    // vtable +0x08, 0x00401220: store: m_pSprite->SerializeBits(ar, NULL) (no NULL test), ar << m_name << m_description; load: the old
    // sprite is deleted only while m_pCanvas is set, then a new CSprite, and only if the allocation succeeded SerializeBits /
    // ar >> m_name >> m_description
    virtual void Serialize(CArchive& ar);
    // 0x00401300 (invented name; CObjectInjectorDlg 0x00403170 draws the selected item into its preview DIB with (m_pCanvas-like DIB,
    // &pos, TRUE)): m_pSprite->Draw(pDst, transparent, pPos, NULL)
    void Draw(CDIB* pDst, POINT* pPos, BOOL transparent);

    CString m_name;          // +0x04 the object's name ("There are no more <name> objects in this file", CObjectInjectorDlg 0x00402550)
    CString m_description;   // +0x08 the second archived string (not read by any other code of Injector.exe)
    CSprite* m_pSprite;      // +0x0c the picture (Serialize's load creates it; the destructor deletes it)
    CDIB* m_pCanvas;         // +0x10 set by CObjectInjectorDlg 0x00403a50 (adding the item) to its first picture's CDIB (CDIBStatic
                             //       +0x324 -> m_pDIB +0x48); only Serialize's load reads it
};
VALIDATE_SIZE(CItem, 0x14);
VALIDATE_OFFSET(CItem, m_name, 0x04);
VALIDATE_OFFSET(CItem, m_description, 0x08);
VALIDATE_OFFSET(CItem, m_pSprite, 0x0c);
VALIDATE_OFFSET(CItem, m_pCanvas, 0x10);
