// ---- Overview (plain English) ----
// CShopItem is one product of the kit's "shop" page (the aphrodisiac / object page): a catalogue item
// (picture, name, description) plus how many the player may still add and the CAOS script that creates
// the object in the game world when the player clicks to add one.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") shop item CShopItem (reconstruction; members in src/shopitem.cpp; queue 9 Items,
// tick 9). One object of the aphrodisiac / object shop page (CAddObjectPage): its LoadItems-shaped member 0x0040d000 reads a WORD count
// followed by that many CShopItem::Serialize records (new(0x24) + this constructor + the virtual Serialize), 0x0040d470 draws the
// current item's picture (CItem::Draw), 0x0040d640 sends m_script through CPropSheet::SendMacro 0x004067d0 while m_quantity is nonzero
// and decrements it on success, 0x0040d360 shows m_quantity (page +0x420, DDX), the item's description / name (CItem +0x08 / +0x04).
// Breeder's Kit's own class: NOT Injector's CShopItem (0x78 bytes: quantity, a "use by" date, CStringArrays of object / install
// scripts). Here 0x24 bytes = CItem (0x14) + a WORD-archived quantity, one unused DWORD, an unused CString and the one script CString.
// Only CreateObject / _GetBaseClass / _init / GetRuntimeClass are Injector's code (0x00407950..0x004079ff; CreateObject differs only in the
// size pushed to operator new, 0x24 instead of 0x78; archive/logs/verify-items-bytes-g9.log). The constructor, destructor and Serialize
// were read from Breeder's Kit's disassembly.
// IMPLEMENT_SERIAL(CShopItem, CItem, 1) is written out in src/shopitem.cpp: 0x24 bytes, vtable 0x0040ffb8 (5 slots: GetRuntimeClass
// 0x0040b820, scalar deleting destructor 0x0040b8d0, Serialize 0x0040b980, CObject's AssertValid / Dump copies 0x00402260 / 0x00402270),
// CRuntimeClass 0x004126c8 ("CShopItem" 0x004126b8, schema 1, CreateObject 0x0040b780, _GetBaseClass 0x0040b7f0 returns
// RUNTIME_CLASS(CItem) 0x004126a0).
// Archive record (Serialize): WORD quantity, the script (CString), then CItem::Serialize (the sprite, name, description).
// Names: CShopItem is the runtime-class name; every member variable name is INVENTED (from CAddObjectPage's use of them).
// ORIGINAL QUIRKs: the constructor leaves m_unknown18 (+0x18) unset (no member of either class reads it); m_unknown1c (+0x1c) is
// constructed and destroyed only, never archived.
#pragma once
#include "item.h"

// A shop product: CItem + quantity + the CAOS script that injects it into the world.
class CShopItem : public CItem {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCShopItem;         // 0x004126c8 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x0040b780
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040b820

    CShopItem();                                       // 0x0040b830 m_quantity = 0 (nothing else)
    virtual ~CShopItem();                              // 0x0040b8f0 (scalar deleting destructor 0x0040b8d0, vtable +0x04): empty body
    // vtable +0x08, 0x0040b980: store: ar << (WORD)m_quantity; ar << m_script; load: WORD; m_quantity = it (zero-extended);
    // ar >> m_script; then CItem::Serialize(ar) on both paths
    virtual void Serialize(CArchive& ar);

    int m_quantity;          // +0x14 objects left (archived as a WORD; 0x0040d640: 0 -> nothing sent, decremented per injection)
    DWORD m_unknown18;       // +0x18 never written or read by the class (the constructor leaves it unset)
    CString m_unknown1c;     // +0x1c constructed / destroyed only
    CString m_script;        // +0x20 the macro sent per injection (0x0040d640 -> CPropSheet::SendMacro)
};
VALIDATE_SIZE(CShopItem, 0x24);
VALIDATE_OFFSET(CShopItem, m_quantity, 0x14);
VALIDATE_OFFSET(CShopItem, m_unknown18, 0x18);
VALIDATE_OFFSET(CShopItem, m_unknown1c, 0x1c);
VALIDATE_OFFSET(CShopItem, m_script, 0x20);
