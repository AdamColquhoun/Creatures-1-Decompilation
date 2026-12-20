// ---- Overview (plain English) ----
// A generic "picture item" shared by several kits: a picture (CSprite) and two strings, which can
// be saved to and loaded from an MFC archive and drawn onto a page's bitmap (CDIB). In the Owner's
// Kit the only kind of item is a photo (CPhotoItem, photoitem.h).
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") item CItem (reconstruction; members in src/item.cpp; queue 9 "Items +
// CCreatureRegister", tick 9 prep 2026-12-06). Ported from applets/funeralkit src/item.h (read-only, its FINAL version; = Injector's
// CItem), every address re-keyed by archive/match/rekey_items_g9.py and checked against this program's bytes by
// archive/match/verify_ported_g9.py (archive/logs/verify-ported-g9.log, archive/logs/pair-item-g9.log: the 6 ported members
// byte-identical to Funeral Kit's 0x0040a6f0..0x0040aa0f modulo relocations / call targets). NEW here: LoadFile 0x00408b40 (written
// from the bytes; between Serialize's funclet and Draw). A picture (a CSprite, drawn into a page's CDIB) and two archived strings.
// The derived class is CPhotoItem (0x18 bytes, vtable 0x0040e8d0, record "CPhotoItem"; src/photoitem.h): its constructor 0x00404d00
// calls CItem's and formats the current time into its CString +0x14, its Serialize 0x00404e60 ends with CItem::Serialize.
// IMPLEMENT_SERIAL(CItem, CObject, 1) is written out in src/item.cpp: 0x14 bytes, vtable 0x0040ef28 (5 slots: GetRuntimeClass 0x004088e0,
// scalar deleting destructor 0x00408990, Serialize 0x00408a60, CObject's AssertValid / Dump 0x004022b0 / 0x004022c0), CRuntimeClass
// 0x00412578 ("CItem" 0x00412570, schema 1, CreateObject 0x00408840, _GetBaseClass 0x004088b0 returns RUNTIME_CLASS(CObject)).
// Names: CItem is the runtime-class name; Draw, LoadFile and every member variable name are INVENTED (Injector's / Funeral Kit's
// names; LoadFile after its one callee CSprite::LoadFile 0x00405420). Users here: CPhotoPage 0x00403840 (new CPhotoItem, LoadFile of
// the captured file, then 0x00403720 adds the item and sets its m_pCanvas to the page's DIB +0xfc), CPhotoPage 0x00403760 (Draw).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CSprite;  // src/sprite.h

// A picture with a name and a description; see the overview above.
class CItem : public CObject {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCItem;             // 0x00412578 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x00408840
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004088e0

    CItem();                                           // 0x004088f0 m_pCanvas = m_pSprite = NULL
    virtual ~CItem();                                  // 0x004089b0 (scalar deleting destructor 0x00408990, vtable +0x04): deletes
                                                       // the sprite (whatever m_pCanvas), empties both strings
    // vtable +0x08, 0x00408a60: store: m_pSprite->SerializeBits(ar, NULL) (no NULL test), ar << m_name << m_description; load: the old
    // sprite is deleted only while m_pCanvas is set, then a new CSprite, and only if the allocation succeeded SerializeBits /
    // ar >> m_name >> m_description
    virtual void Serialize(CArchive& ar);
    // 0x00408b40 NEW (invented name; caller CPhotoPage 0x00403840 with the sheet's +0x230 file name): deletes the old sprite (always),
    // m_pSprite = new CSprite (NULL: return FALSE), then m_pSprite->LoadFile(pszFileName): TRUE on success; on failure the new sprite
    // is deleted, m_pSprite = NULL, FALSE
    BOOL LoadFile(LPCSTR pszFileName);
    // 0x00408c00 (invented name; caller CPhotoPage 0x00403760): m_pSprite->Draw(pDst, transparent, pPos, NULL)
    void Draw(CDIB* pDst, POINT* pPos, BOOL transparent);

// ---- data ----
    CString m_name;          // +0x04 the first archived string
    CString m_description;   // +0x08 the second archived string
    CSprite* m_pSprite;      // +0x0c the picture (Serialize's load / LoadFile create it; the destructor deletes it)
    CDIB* m_pCanvas;         // +0x10 a CDIB pointer (set by CPhotoPage 0x00403720 to the page's DIB); Serialize's load and
                             // CPhotoItem::Save read it
};
VALIDATE_SIZE(CItem, 0x14);
VALIDATE_OFFSET(CItem, m_name, 0x04);
VALIDATE_OFFSET(CItem, m_description, 0x08);
VALIDATE_OFFSET(CItem, m_pSprite, 0x0c);
VALIDATE_OFFSET(CItem, m_pCanvas, 0x10);
