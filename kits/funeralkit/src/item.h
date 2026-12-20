// ---- Overview (plain English) ----
// Base record for "a picture with two texts", stored in files with MFC archiving. In the Funeral Kit it is the
// base of CPhotoItem: the picture is a creature's photo, the two texts its name and description / epitaph.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") item CItem (reconstruction; members in src/item.cpp; ticks 1-4 = queue 1).
// The same source as Injector's CItem (applets/injector src/item.h, re-keyed by archive/match/rekey_g1_4.py; all 6 members and their
// 12 compiler-generated helpers identical modulo addresses, archive/logs/pair-item.log): a picture (a CSprite, drawn into a page's
// CDIB) and two archived strings. Funeral Kit's derived class is CPhotoItem (0x18 bytes, vtable 0x0040e590, record "CPhotoItem"; queue
// 13): its constructor 0x00403ab0 calls CItem's and formats the current time into its CString +0x14 ("%H:%M %d %B %Y"), its Serialize
// 0x00403c10 archives that string and ends with CItem::Serialize. (Injector's derived class was CShopItem; it does not exist here.)
// IMPLEMENT_SERIAL(CItem, CObject, 1) is written out in src/item.cpp: 0x14 bytes, vtable 0x0040f180 (5 slots: GetRuntimeClass 0x0040a790,
// scalar deleting destructor 0x0040a840, Serialize 0x0040a910, CObject's AssertValid / Dump 0x00401680 / 0x00401690), CRuntimeClass
// 0x00411578 ("CItem" 0x00411570, schema 1, CreateObject 0x0040a6f0, _GetBaseClass 0x0040a760 returns RUNTIME_CLASS(CObject)).
// Names: CItem is the runtime-class name; Draw and every member variable name are INVENTED (Injector's names, from what its code
// did with them; Funeral Kit's users are the photo / grave pages, traced in their own groups).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CSprite;  // src/sprite.h

// A picture plus two strings (see the overview above).
class CItem : public CObject {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCItem;             // 0x00411578 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x0040a6f0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040a790

    CItem();                                           // 0x0040a7a0 m_pCanvas = m_pSprite = NULL
    virtual ~CItem();                                  // 0x0040a860 (scalar deleting destructor 0x0040a840, vtable +0x04): deletes
                                                       // the sprite (whatever m_pCanvas), empties both strings
    // vtable +0x08, 0x0040a910: store: m_pSprite->SerializeBits(ar, NULL) (no NULL test), ar << m_name << m_description; load: the old
    // sprite is deleted only while m_pCanvas is set, then a new CSprite, and only if the allocation succeeded SerializeBits /
    // ar >> m_name >> m_description
    virtual void Serialize(CArchive& ar);
    // 0x0040a9f0 (invented name; callers CPhotoPage 0x00403110 (item +0xa4, the page's DIB +0xf8, pos {0x3b, 0x1d}, FALSE) and
    // CGravePage 0x0040a2b0 (item +0xbc, DIB +0x10c, pos {0x3b, 0x1c}, FALSE)): m_pSprite->Draw(pDst, transparent, pPos, NULL)
    void Draw(CDIB* pDst, POINT* pPos, BOOL transparent);

    // m_name: first text (the creature's name).
    CString m_name;          // +0x04 the first archived string
    // m_description: second text (the photo caption or the epitaph).
    CString m_description;   // +0x08 the second archived string
    // m_pSprite: the picture (owned).
    CSprite* m_pSprite;      // +0x0c the picture (Serialize's load creates it; the destructor deletes it)
    // m_pCanvas: the bitmap the album page draws into; here only used as an odd flag by Serialize (R-FUN-25).
    CDIB* m_pCanvas;         // +0x10 a CDIB pointer (Injector: its dialog's first picture's DIB); only Serialize's load reads it
};
VALIDATE_SIZE(CItem, 0x14);
VALIDATE_OFFSET(CItem, m_name, 0x04);
VALIDATE_OFFSET(CItem, m_description, 0x08);
VALIDATE_OFFSET(CItem, m_pSprite, 0x0c);
VALIDATE_OFFSET(CItem, m_pCanvas, 0x10);
