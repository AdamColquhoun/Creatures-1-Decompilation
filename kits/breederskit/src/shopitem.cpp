// ---- Overview (plain English) ----
// Shop product class (see shopitem.h): construction and loading/saving from the shop data file.
//
// Queue 9 batch (2026-12-05, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") shop item CShopItem (reconstruction; queue 9 Items, tick 9). Class declaration:
// src/shopitem.h. Breeder's Kit's own 0x24-byte class (Injector's CShopItem is 0x78): CreateObject / GetRuntimeClass equal Injector's
// Injector.exe 0x00407950 / Injector.exe 0x004079f0 except the size pushed (0x24); the constructor, destructor and Serialize were read from the disassembly.
// Expanded from IMPLEMENT_SERIAL(CShopItem, CItem, 1) (MFC 4.0, _AFXDLL; no operator>>(CArchive&, CShopItem*&) in the program).
// Compiler-generated, not reconstructed as source: 0x0040b7f0 _GetBaseClass (the static function below), 0x0040b800 / 0x0040b810 the
// AFX_CLASSINIT initializer (static object 0x004128c0), 0x0040b8d0 the scalar deleting destructor, the EH funclets 0x0040b7e2
// (CreateObject: CObject::operator delete copy 0x00402250), 0x0040b89a / 0x0040b8a5 / 0x0040b8ba (constructor: ~CString m_script /
// m_unknown1c, ~CItem 0x0040b5d0), 0x0040b94a / 0x0040b955 / 0x0040b96a (destructor: the same). Serialize has no EH frame; its WORD
// transfer is the inline CArchive::operator<<(WORD) / operator>>(WORD&) (Flush Ordinal_2456 / FillBuffer Ordinal_2403).
// ORIGINAL QUIRKs (reproduced): the constructor leaves m_unknown18 unset (it is never read: the suite's object bytes are 0x5a on both
// sides and the state reports them unchanged); m_unknown1c is never archived. No ORIGINAL BUG.
#include <windows.h>
#include "shopitem.h"

// RE_CLASS(CShopItem)
// RE_HOOK(CreateObject, 0x0040b780)
// RE_HOOK(GetRuntimeClass, 0x0040b820)
// RE_HOOK(CShopItem, 0x0040b830)
// RE_HOOK(~CShopItem, 0x0040b8f0)
// RE_HOOK(Serialize, 0x0040b980)

// Runtime-type plumbing: the parent class is CItem.
static CRuntimeClass* __stdcall CShopItem_GetBaseClass()  // 0x0040b7f0
{
    return RUNTIME_CLASS(CItem);  // 0x004126a0
}

const CRuntimeClass CShopItem::classCShopItem = {"CShopItem", sizeof(CShopItem), 1, &CShopItem::CreateObject, &CShopItem_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CShopItem(RUNTIME_CLASS(CShopItem));  // 0x004128c0

// Builds an empty shop item (MFC dynamic creation).
// 0x0040b780
CObject* __stdcall CShopItem::CreateObject()
{
    return new CShopItem;
}

// MFC boilerplate: runtime type record.
// 0x0040b820
CRuntimeClass* CShopItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CShopItem::classCShopItem;
}

// Constructor: none in stock.
// 0x0040b830
CShopItem::CShopItem()
{
    m_quantity = 0;
}

// Destructor: nothing by hand.
// 0x0040b8f0
CShopItem::~CShopItem()
{
}

// Archive layout of a shop item: quantity (2 bytes), the injection script (MFC string), then the
// CItem part (picture, name, description). The WORD is moved straight through the archive buffer,
// which is what MFC's "ar << w" / "ar >> w" expand to.
// 0x0040b980
void CShopItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        WORD quantity = (WORD)m_quantity;
        if (ar.m_lpBufCur + sizeof(WORD) > ar.m_lpBufMax)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = quantity;
        ar.m_lpBufCur += sizeof(WORD);
        ar << m_script;
    }
    else
    {
        if (ar.m_lpBufCur + sizeof(WORD) > ar.m_lpBufMax)
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(WORD));
        WORD quantity = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += sizeof(WORD);
        m_quantity = quantity;
        ar >> m_script;
    }
    CItem::Serialize(ar);
}
