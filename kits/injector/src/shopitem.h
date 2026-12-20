// ---- Overview (plain English) ----
// CShopItem: one injectable object of a .cob object file: count left, "use by" date, the CAOS object
// scripts and install scripts, plus CItem's picture and name.
// Injector.exe (Creatures 1 applet "Object Injector") injectable object CShopItem (reconstruction; members in src/shopitem.cpp; tick
// 12 = queue 13). One object of an object file (.cob): how many may still be injected, a "use by" date, the object scripts (all sent
// with every injection) and the install scripts (one per injection, or all at once), then CItem's picture and strings. App-specific: no
// Score Kit / Hatchery counterpart. CObjectInjectorDlg reads the file as a WORD count followed by that many CShopItem::Serialize
// records (0x00403460; "This file is past it's 'use by' date" from the date check 0x00403990), injects through
// CPropSheet::SendMacro (0x00402550: GetObjectScript / GetInstallScript, then m_quantity / m_used updated) and writes the records back
// (0x004036e0).
// IMPLEMENT_SERIAL(CShopItem, CItem, 1) is written out in src/shopitem.cpp: 0x78 bytes, vtable 0x0040b978 (5 slots: GetRuntimeClass
// 0x004079f0, scalar deleting destructor 0x00407b30, Serialize 0x00407c40, CObject's AssertValid / Dump), CRuntimeClass 0x0040e4e8
// ("CShopItem" 0x0040e4d8, schema 1, CreateObject 0x00407950, _GetBaseClass 0x004079c0 returns RUNTIME_CLASS(CItem)).
// Archive record (Serialize): WORD quantity, DWORD expiry month, day, year, WORD object-script count, WORD install-script count,
// WORD used, WORD inject-all flag, the object scripts, the install scripts (CStrings), then CItem::Serialize.
// Names: CShopItem is the runtime-class name; GetObjectScript / GetInstallScript (header-inline in the original: emitted in the
// CObjectInjectorDlg file, 0x00402990 / 0x00402a20) and every member variable name are INVENTED (from the dialog's use of them).
#pragma once
#include "item.h"

// An object the Injector can put into the world a limited number of times.
class CShopItem : public CItem {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCShopItem;         // 0x0040e4e8 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x00407950
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004079f0

    CShopItem();                                       // 0x00407a00 m_quantity = 0; both arrays SetSize(0, 4)
    virtual ~CShopItem();                              // 0x00407b50 (scalar deleting destructor 0x00407b30, vtable +0x04): empty body
    virtual void Serialize(CArchive& ar);              // vtable +0x08, 0x00407c40 (321 instructions; the record above)
    CString GetObjectScript(int nIndex);               // 0x00402990 m_objectScripts.GetAt(nIndex) (by value)
    CString GetInstallScript(int nIndex);              // 0x00402a20 m_installScripts.GetAt(nIndex) (by value)

    int m_quantity;              // +0x14 injections left (archived as a WORD; 0x00402550: 0 -> "There are no more <name> objects in
                                 //       this file", decremented per injection, 0 after an inject-all; shown through DDX_Text 0x310)
    DWORD m_expiryMonth;         // +0x18 the "use by" date (0x00403990: month 0 = no date; compared year, month, day with
    DWORD m_expiryDay;           // +0x1c CTime::GetCurrentTime's local time)
    DWORD m_expiryYear;          // +0x20
    DWORD m_unknown24;           // +0x24 not used
    CString m_objectScript;      // +0x28 Serialize's load buffer for the object scripts (Empty after each)
    // (three spare strings, never used)
    CString m_unknown2c;         // +0x2c constructed / destroyed only
    CString m_unknown30;         // +0x30 constructed / destroyed only
    CString m_unknown34;         // +0x34 constructed / destroyed only
    CStringArray m_objectScripts;   // +0x38 sent in order with every injection
    CStringArray m_installScripts;  // +0x4c one per injection: index max(count - used, 1) - 1; all of them when m_injectAll
    int m_numObjectScripts;      // +0x60 (archived as a WORD) the loop bound of the object scripts (Serialize, 0x00402550)
    DWORD m_unknown64;           // +0x64 not used
    int m_used;                  // +0x68 (WORD) injections done (0x00402550 increments it; the install count after an inject-all)
    int m_numInstallScripts;     // +0x6c (WORD) the loop bound of the install scripts
    BOOL m_injectAll;            // +0x70 (WORD) 0x00402550: nonzero -> every install script in one go, m_quantity = 0
    CString m_installScript;     // +0x74 Serialize's load buffer for the install scripts (Empty after each)
};
VALIDATE_SIZE(CShopItem, 0x78);
VALIDATE_OFFSET(CShopItem, m_quantity, 0x14);
VALIDATE_OFFSET(CShopItem, m_expiryMonth, 0x18);
VALIDATE_OFFSET(CShopItem, m_objectScript, 0x28);
VALIDATE_OFFSET(CShopItem, m_objectScripts, 0x38);
VALIDATE_OFFSET(CShopItem, m_installScripts, 0x4c);
VALIDATE_OFFSET(CShopItem, m_numObjectScripts, 0x60);
VALIDATE_OFFSET(CShopItem, m_used, 0x68);
VALIDATE_OFFSET(CShopItem, m_numInstallScripts, 0x6c);
VALIDATE_OFFSET(CShopItem, m_injectAll, 0x70);
VALIDATE_OFFSET(CShopItem, m_installScript, 0x74);
