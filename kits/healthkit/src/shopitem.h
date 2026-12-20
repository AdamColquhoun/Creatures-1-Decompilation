// ---- Overview (plain English) ----
// CShopItem is one entry of the Doctor's page: a CItem (picture, name, description) plus how many are
// left and the CAOS script that is sent to the game when the player uses it.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") shop item CShopItem (reconstruction; members in src/shopitem.cpp; queue 12 Items, queue
// groups 11-12 prep 2026-12-12). One object of the add-object page (CAddObjectPage, queues 20-21; the "Health" item file: Feverfew, Morning
// Glory, Cheese): its LoadItems member 0x004052b0 reads a WORD count followed by that many CShopItem::Serialize records (new(0x24) + this
// constructor + the virtual Serialize), 0x00405a60 draws the current item's picture (CItem::Draw), the page's inject handler sends
// m_script while m_quantity is nonzero. Ported from applets/breederskit src/shopitem.h (read-only, its FINAL version; Breeder's Kit's own
// 0x24-byte class, not Injector's 0x78-byte one), every address re-keyed and checked against this program's bytes by
// archive/match/verify_ported_g11_12.py (archive/logs/verify-ported-g11-12.log: the 5 members byte-identical to Breeder's Kit's
// another exe: one of BreedersKit.exe / observation.exe 0x0040b780..ScienceKit.exe 0x0040ba0f modulo relocations / call targets). NEW here (written from the bytes): operator>> 0x004105d0 (IMPLEMENT_SERIAL's
// extraction operator; unreferenced) and SetSprite 0x004107d0 (invented name; its only caller is the unreferenced CAddObjectPage
// 0x00405610, which builds a CSprite (Create, the bits, FlipVertical), a new CShopItem, then SetSprite(sprite) and the strings).
// IMPLEMENT_SERIAL(CShopItem, CItem, 1) is written out in src/shopitem.cpp: 0x24 bytes, vtable 0x004134c8 (5 slots: GetRuntimeClass
// 0x004105c0, scalar deleting destructor 0x00410690, Serialize 0x00410740, CObject's AssertValid / Dump copies 0x004013c0 / 0x004013d0),
// CRuntimeClass 0x004167f8 ("CShopItem" 0x004167e8, schema 1, CreateObject 0x00410520, _GetBaseClass 0x00410590 returns RUNTIME_CLASS(CItem)
// 0x00416420).
// Archive record (Serialize): WORD quantity, the script (CString), then CItem::Serialize (the sprite, name, description).
// Names: CShopItem is the runtime-class name; SetSprite and every member variable name are INVENTED (from CAddObjectPage's use of them).
// ORIGINAL QUIRKs: the constructor leaves m_unknown18 (+0x18) unset (no member of either class reads it); m_unknown1c (+0x1c) is
// constructed and destroyed only, never archived; SetSprite neither deletes nor tests the previous sprite and always returns TRUE.
#pragma once
#include "item.h"

// A shop entry: quantity + CAOS script on top of CItem.
class CShopItem : public CItem {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCShopItem;         // 0x004167f8 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x00410520
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004105c0

    CShopItem();                                       // 0x004105f0 m_quantity = 0 (nothing else)
    virtual ~CShopItem();                              // 0x004106b0 (scalar deleting destructor 0x00410690, vtable +0x04): empty body
    // vtable +0x08, 0x00410740: store: ar << (WORD)m_quantity; ar << m_script; load: WORD; m_quantity = it (zero-extended);
    // ar >> m_script; then CItem::Serialize(ar) on both paths
    virtual void Serialize(CArchive& ar);
    // 0x004107d0 NEW (invented name): m_pSprite = pSprite (the old one is not deleted), return TRUE
    BOOL SetSprite(CSprite* pSprite);

    int m_quantity;          // +0x14 objects left (archived as a WORD; decremented per injection by the page)
    DWORD m_unknown18;       // +0x18 never written or read by the class (the constructor leaves it unset)
    CString m_unknown1c;     // +0x1c constructed / destroyed only
    CString m_script;        // +0x20 the macro sent per injection
};
VALIDATE_SIZE(CShopItem, 0x24);
VALIDATE_OFFSET(CShopItem, m_quantity, 0x14);
VALIDATE_OFFSET(CShopItem, m_unknown18, 0x18);
VALIDATE_OFFSET(CShopItem, m_unknown1c, 0x1c);
VALIDATE_OFFSET(CShopItem, m_script, 0x20);

CArchive& AFXAPI operator>>(CArchive& ar, CShopItem*& pOb);  // 0x004105d0 (IMPLEMENT_SERIAL; NEW, unreferenced)
