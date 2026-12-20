// ---- Overview (plain English) ----
// CItem is one picture-with-a-name: a sprite, a name and a description, which can be stored in and
// read from an archive and drawn into a picture. CShopItem (shopitem.h) adds a quantity and a CAOS
// script to make an entry of the Doctor's page.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") item CItem (reconstruction; members in src/item.cpp; queue 12 Items, queue groups 11-12
// prep 2026-12-12). Ported from applets/ownerskit src/item.h (read-only, its FINAL version; = Funeral Kit's / Injector's CItem + Owner's
// Kit's LoadFile), every address re-keyed and checked against this program's bytes by archive/match/verify_ported_g11_12.py
// (archive/logs/verify-ported-g11-12.log: the 7 members byte-identical to Owner's Kit's 0x00408840..0x00408c1f modulo relocations / call
// targets; the 6 Breeder's Kit has too identical to its 0x0040b460..). NEW here: operator>> 0x004085c0 (IMPLEMENT_SERIAL's extraction
// operator; unreferenced; between GetRuntimeClass and the constructor). A picture (a CSprite, drawn into a page's CDIB) and two archived
// strings. The derived class is CShopItem (src/shopitem.h, 0x24 bytes: Breeder's Kit's layout).
// IMPLEMENT_SERIAL(CItem, CObject, 1) is written out in src/item.cpp: 0x14 bytes, vtable 0x00412ba8 (5 slots: GetRuntimeClass 0x004085b0,
// scalar deleting destructor 0x00408680, Serialize 0x00408750, CObject's AssertValid / Dump copies 0x004013c0 / 0x004013d0), CRuntimeClass
// 0x00416420 ("CItem" 0x00416414, schema 1, CreateObject 0x00408510, _GetBaseClass 0x00408580 returns RUNTIME_CLASS(CObject)).
// Names: CItem is the runtime-class name; Draw, LoadFile and every member variable name are INVENTED (Injector's / Funeral Kit's / Owner's
// Kit's names; LoadFile after its one callee CSprite::LoadFile 0x0040e8b0). Users here: CAddObjectPage 0x00405a60 (Draw); nothing calls
// LoadFile in Health Kit (it is compiled source, kept as a member); CShopItem's constructor / destructor / Serialize call the base members.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CSprite;  // src/sprite.h

// A named picture: sprite, name, description, and the picture it is drawn into (m_pCanvas).
class CItem : public CObject {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCItem;             // 0x00416420 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x00408510
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004085b0

    CItem();                                           // 0x004085e0 m_pCanvas = m_pSprite = NULL
    virtual ~CItem();                                  // 0x004086a0 (scalar deleting destructor 0x00408680, vtable +0x04): deletes
                                                       // the sprite (whatever m_pCanvas), empties both strings
    // vtable +0x08, 0x00408750: store: m_pSprite->SerializeBits(ar, NULL) (no NULL test), ar << m_name << m_description; load: the old
    // sprite is deleted only while m_pCanvas is set, then a new CSprite, and only if the allocation succeeded SerializeBits /
    // ar >> m_name >> m_description
    virtual void Serialize(CArchive& ar);
    // 0x00408830 (invented name; no caller here): deletes the old sprite (always), m_pSprite = new CSprite (NULL: return FALSE), then
    // m_pSprite->LoadFile(pszFileName): TRUE on success; on failure the new sprite is deleted, m_pSprite = NULL, FALSE
    BOOL LoadFile(LPCSTR pszFileName);
    // 0x004088f0 (invented name; caller CAddObjectPage 0x00405a60): m_pSprite->Draw(pDst, transparent, pPos, NULL)
    void Draw(CDIB* pDst, POINT* pPos, BOOL transparent);

    CString m_name;          // +0x04 the first archived string
    CString m_description;   // +0x08 the second archived string
    CSprite* m_pSprite;      // +0x0c the picture (Serialize's load / LoadFile create it; the destructor deletes it)
    CDIB* m_pCanvas;         // +0x10 a CDIB pointer; Serialize's load reads it
};
VALIDATE_SIZE(CItem, 0x14);
VALIDATE_OFFSET(CItem, m_name, 0x04);
VALIDATE_OFFSET(CItem, m_description, 0x08);
VALIDATE_OFFSET(CItem, m_pSprite, 0x0c);
VALIDATE_OFFSET(CItem, m_pCanvas, 0x10);

CArchive& AFXAPI operator>>(CArchive& ar, CItem*& pOb);  // 0x004085c0 (IMPLEMENT_SERIAL; NEW, unreferenced)
