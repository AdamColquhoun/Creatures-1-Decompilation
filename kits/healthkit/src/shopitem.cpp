// ---- Overview (plain English) ----
// The shop entry class (see shopitem.h). Its archive layout is the record format of the "Health" item
// file: WORD quantity, CString script, then the CItem part (sprite, name, description).
//
// HealthKit.exe (Creatures 1 applet "Health Kit") shop item CShopItem (reconstruction; queue 12 Items, queue groups 11-12 prep
// 2026-12-12). Class declaration: src/shopitem.h. Generated with refs/items/shopitem_ref.cpp from one table by
// archive/match/gen_coverpage_items_g11_12.py. Breeder's Kit's 5 members (applets/breederskit refs/items/shopitem_ref.cpp, read-only, its
// FINAL version) copied verbatim, identical (masked) to this program's bytes (archive/logs/verify-ported-g11-12.log). NEW (from the
// disassembly, same log section 3): operator>> 0x004105d0 and SetSprite 0x004107d0 (invented name).
// Expanded from IMPLEMENT_SERIAL(CShopItem, CItem, 1) (MFC 4.0, _AFXDLL; its operator>>(CArchive&, CShopItem*&) 0x004105d0 is in the
// program, unreferenced, and written out below). Compiler-generated, not reconstructed as source: 0x00410590 _GetBaseClass (the static
// function below), 0x004105a0 / 0x004105b0 the AFX_CLASSINIT initializer (static object 0x0041699c), 0x00410690 the scalar deleting
// destructor, the EH funclets 0x00410582 (CreateObject: CObject::operator delete copy 0x004013b0), 0x0041065a / 0x00410665 / 0x0041067a
// (constructor: ~CString m_script / m_unknown1c, ~CItem 0x004086a0), 0x0041070a / 0x00410715 / 0x0041072a (destructor: the same).
// Serialize has no EH frame; its WORD transfer is the inline CArchive::operator<<(WORD) / operator>>(WORD&) (Flush / FillBuffer).
// ORIGINAL QUIRKs (reproduced): the constructor leaves m_unknown18 unset (it is never read: the suite's object bytes are 0x5a on both
// sides and the state reports them unchanged); m_unknown1c is never archived; SetSprite neither deletes nor tests the previous sprite and
// always returns TRUE. No ORIGINAL BUG.
#include <windows.h>
#include "shopitem.h"

// RE_CLASS(CShopItem)
// RE_HOOK(CreateObject, 0x00410520)
// RE_HOOK(GetRuntimeClass, 0x004105c0)
// RE_HOOK(operator>>, 0x004105d0)
// RE_HOOK(CShopItem, 0x004105f0)
// RE_HOOK(~CShopItem, 0x004106b0)
// RE_HOOK(Serialize, 0x00410740)
// RE_HOOK(SetSprite, 0x004107d0)

static CRuntimeClass* __stdcall CShopItem_GetBaseClass()  // 0x00410590
{
    return RUNTIME_CLASS(CItem);  // 0x00416420
}

const CRuntimeClass CShopItem::classCShopItem = {"CShopItem", sizeof(CShopItem), 1, &CShopItem::CreateObject, &CShopItem_GetBaseClass, NULL};  // 0x004167f8
static const AFX_CLASSINIT _init_CShopItem(RUNTIME_CLASS(CShopItem));  // 0x0041699c

// MFC plumbing: creates an object for the run-time class system.
// 0x00410520
CObject* __stdcall CShopItem::CreateObject()
{
    return new CShopItem;
}

// MFC plumbing: run-time type information.
// 0x004105c0
CRuntimeClass* CShopItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CShopItem::classCShopItem;
}

// MFC plumbing: reads a CShopItem pointer from an archive.
// 0x004105d0
CArchive& AFXAPI operator>>(CArchive& ar, CShopItem*& pOb)
{
    pOb = (CShopItem*)ar.ReadObject(RUNTIME_CLASS(CShopItem));
    return ar;
}

// Constructor: an empty entry.
// 0x004105f0
CShopItem::CShopItem()
{
    m_quantity = 0;
}

// Destructor: the strings and the CItem part clean up after themselves.
// 0x004106b0
CShopItem::~CShopItem()
{
}

// Reads / writes one entry: WORD quantity, the CAOS script string, then the CItem data.
// 0x00410740
void CShopItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        WORD quantity = (WORD)m_quantity;
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = quantity;
        ar.m_lpBufCur += sizeof(WORD);
        ar << m_script;
    }
    else
    {
        if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
            ar.FillBuffer((UINT)(ar.m_lpBufCur - ar.m_lpBufMax) + sizeof(WORD));
        WORD quantity = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += sizeof(WORD);
        m_quantity = quantity;
        ar >> m_script;
    }
    CItem::Serialize(ar);
}

// Uses the given sprite as the picture (only from the dead AddSpriteItem tool).
// 0x004107d0
BOOL CShopItem::SetSprite(CSprite* pSprite)
{
    m_pSprite = pSprite;
    return TRUE;
}
