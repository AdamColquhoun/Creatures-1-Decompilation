// ---- Overview (plain English) ----
// The named-picture class (see item.h): archiving (sprite, then name, then description), loading the
// picture from a file, and drawing it.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") item CItem (reconstruction; queue 12 Items, queue groups 11-12 prep 2026-12-12). Class
// declaration: src/item.h. Generated with refs/items/item_ref.cpp from one table by archive/match/gen_coverpage_items_g11_12.py. Owner's
// Kit's 7 members (applets/ownerskit refs/items/item_ref.cpp, read-only, its FINAL version; = Funeral Kit's / Injector's + its LoadFile)
// copied verbatim, identical (masked) to this program's bytes (archive/logs/verify-ported-g11-12.log). NEW (from the disassembly, same log
// section 3): operator>> 0x004085c0.
// Expanded from IMPLEMENT_SERIAL(CItem, CObject, 1) (MFC 4.0, _AFXDLL; its operator>>(CArchive&, CItem*&) 0x004085c0 is in the program,
// unreferenced, and written out below). Compiler-generated, not reconstructed as source: 0x00408580 _GetBaseClass (the static function
// below), 0x00408590 / 0x004085a0 the AFX_CLASSINIT initializer (static object 0x00416920), 0x00408680 the scalar deleting destructor, the
// EH funclets 0x00408572 (CreateObject: CObject::operator delete copy 0x004013b0), 0x00408652 / 0x0040865d / 0x00408672 (constructor:
// ~CString m_description / m_name, ~CObject copy 0x00401390), 0x0040871a / 0x00408725 / 0x0040873a (destructor: the same), 0x0040881c
// (Serialize: CObject::operator delete of the new CSprite block), 0x004088dc (LoadFile: the same). The inline MFC CObject copies
// (0x00401370 scalar deleting destructor, 0x00401390 ~CObject, 0x004013a0 Serialize, 0x004013b0 operator delete, 0x004013c0 AssertValid,
// 0x004013d0 Dump) are NOT in this file: they sit at CDIBPal's file end (queue 7).
// No ORIGINAL BUG. ORIGINAL QUIRKs (Owner's Kit's / Funeral Kit's, reproduced): Serialize's store does not test m_pSprite and its load
// deletes the old sprite only while m_pCanvas is set; LoadFile deletes the old sprite unconditionally and a failed load leaves m_pSprite NULL.
#include <windows.h>
#include "item.h"
#include "sprite.h"

// RE_CLASS(CItem)
// RE_HOOK(CreateObject, 0x00408510)
// RE_HOOK(GetRuntimeClass, 0x004085b0)
// RE_HOOK(operator>>, 0x004085c0)
// RE_HOOK(CItem, 0x004085e0)
// RE_HOOK(~CItem, 0x004086a0)
// RE_HOOK(Serialize, 0x00408750)
// RE_HOOK(LoadFile, 0x00408830)
// RE_HOOK(Draw, 0x004088f0)

static CRuntimeClass* __stdcall CItem_GetBaseClass()  // 0x00408580
{
    return RUNTIME_CLASS(CObject);  // MFC40 data ordinal 1627 (IAT 0x004176a4)
}

const CRuntimeClass CItem::classCItem = {"CItem", sizeof(CItem), 1, &CItem::CreateObject, &CItem_GetBaseClass, NULL};  // 0x00416420
static const AFX_CLASSINIT _init_CItem(RUNTIME_CLASS(CItem));  // 0x00416920

// MFC plumbing: creates an object for the run-time class system.
// 0x00408510
CObject* __stdcall CItem::CreateObject()
{
    return new CItem;
}

// MFC plumbing: run-time type information.
// 0x004085b0
CRuntimeClass* CItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CItem::classCItem;
}

// MFC plumbing: reads a CItem pointer from an archive.
// 0x004085c0
CArchive& AFXAPI operator>>(CArchive& ar, CItem*& pOb)
{
    pOb = (CItem*)ar.ReadObject(RUNTIME_CLASS(CItem));
    return ar;
}

// Constructor: no sprite, no canvas.
// 0x004085e0
CItem::CItem()
{
    m_pCanvas = NULL;
    m_pSprite = NULL;
}

// Destructor: deletes the sprite.
// 0x004086a0
CItem::~CItem()
{
    // vtable store (CItem_vftable 0x00412ba8) and the SEH frame are compiler-generated.
    // +0x0c m_pSprite: NULL test + virtual scalar deleting destructor (vtable +4, arg 1)
    delete m_pSprite;
    // +0x08 m_description
    m_description.Empty();
    // +0x04 m_name
    m_name.Empty();
    // implicit: ~CString(m_description) 0x0040871a, ~CString(m_name) 0x00408725, ~CObject 0x0040873a
}

// Archive layout: the sprite (CSprite::SerializeBits), then the name and the description (MFC CString
// format: a length, then the characters).
// 0x00408750
void CItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        m_pSprite->SerializeBits(ar, NULL);
        operator<<(ar, m_name);
        operator<<(ar, m_description);
    } else {
        if (m_pCanvas != NULL) {
            delete m_pSprite;
        }
        m_pSprite = new CSprite;
        if (m_pSprite != NULL) {
            m_pSprite->SerializeBits(ar, NULL);
            operator>>(ar, m_name);
            operator>>(ar, m_description);
        }
    }
}

// Loads the picture from a .bmp or .spr file. Dead code in the Health Kit.
// 0x00408830
BOOL CItem::LoadFile(LPCSTR pszFileName)
{
    if (m_pSprite != NULL) {
        delete m_pSprite;
    }
    CSprite* pSprite = new CSprite;
    m_pSprite = pSprite;
    if (pSprite != NULL) {
        BOOL result = m_pSprite->LoadFile(pszFileName);
        if (result != 0) {
            return TRUE;
        }
        if (m_pSprite != NULL) {
            delete m_pSprite;
        }
        m_pSprite = NULL;
    }
    return FALSE;
}

// Draws the picture at *pPos into pDst (colour 0 transparent when asked).
// 0x004088f0
void CItem::Draw(CDIB* pDst, POINT* pPos, BOOL transparent)
{
    m_pSprite->Draw(pDst, transparent, pPos, NULL);
}
