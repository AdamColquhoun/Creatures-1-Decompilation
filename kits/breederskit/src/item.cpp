// ---- Overview (plain English) ----
// Catalogue entry base class (see item.h): construction, archive loading/saving, drawing its picture.
//
// Queue 9 batch (2026-12-05, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") item CItem (reconstruction; queue 9 Items, tick 9). Class declaration: src/item.h.
// All 6 members are identical to Funeral Kit's 0x0040a6f0..0x0040a9f0 (+0xd70) byte for byte modulo relocated dwords and call / jmp
// targets (archive/logs/verify-items-bytes-g9.log: 28 rel32 operands, all resolving to the same imports / mapped functions, 0 bad).
// Expanded from IMPLEMENT_SERIAL(CItem, CObject, 1) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CItem*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x0040b4d0 _GetBaseClass (the static function
// below), 0x0040b4e0 / 0x0040b4f0 the AFX_CLASSINIT initializer (static object 0x004128bc), 0x0040b5b0 the scalar deleting destructor,
// the EH funclets 0x0040b4c2 (CreateObject: CObject::operator delete copy 0x00402250), 0x0040b582 / 0x0040b58d / 0x0040b5a2
// (constructor: ~CString m_description / m_name, ~CObject copy 0x00402230), 0x0040b64a / 0x0040b655 / 0x0040b66a (destructor: the
// same), 0x0040b74c (Serialize: CObject::operator delete copy of the new CSprite block). The inline MFC CObject copies
// 0x00402210..0x00402270 end the sound file (indexed with Sound B).
// No ORIGINAL BUG / QUIRK beyond what the semantics state (Serialize's store path does not test m_pSprite; its load path deletes the old
// sprite only while m_pCanvas is set). No uninitialised read.
#include <windows.h>
#include "item.h"
#include "sprite.h"

// RE_CLASS(CItem)
// RE_HOOK(CreateObject, 0x0040b460)
// RE_HOOK(GetRuntimeClass, 0x0040b500)
// RE_HOOK(CItem, 0x0040b510)
// RE_HOOK(~CItem, 0x0040b5d0)
// RE_HOOK(Serialize, 0x0040b680)
// RE_HOOK(Draw, 0x0040b760)

// Runtime-type plumbing: the parent class is CObject.
static CRuntimeClass* __stdcall CItem_GetBaseClass()  // 0x0040b4d0
{
    return RUNTIME_CLASS(CObject);  // MFC40 data ordinal 1627 (IAT 0x004136cc)
}

const CRuntimeClass CItem::classCItem = {"CItem", sizeof(CItem), 1, &CItem::CreateObject, &CItem_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CItem(RUNTIME_CLASS(CItem));  // 0x004128bc

// Builds an empty item (MFC dynamic creation, used when reading the catalogue file).
// 0x0040b460
CObject* __stdcall CItem::CreateObject()
{
    return new CItem;
}

// MFC boilerplate: runtime type record.
// 0x0040b500
CRuntimeClass* CItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CItem::classCItem;
}

// Constructor: no picture yet.
// 0x0040b510
CItem::CItem()
{
    m_pCanvas = NULL;
    m_pSprite = NULL;
}

// Destructor: deletes the picture and empties the texts.
// 0x0040b5d0
CItem::~CItem()
{
    delete m_pSprite;
    m_description.Empty();
    m_name.Empty();
}

// Archive layout of an item: the picture (CSprite: stride, height, width, pixels), then the name and
// the description as MFC strings (length-prefixed). Loading always makes a new picture.
// 0x0040b680
void CItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        m_pSprite->SerializeBits(ar, NULL);
        ar << m_name;
        ar << m_description;
    } else {
        // (As noted at the top of item.cpp: with m_pCanvas unset, an existing picture is simply forgotten,
        // i.e. leaked, when an item is loaded twice. Each item is loaded once here, so it does not happen.)
        if (m_pCanvas != NULL && m_pSprite != NULL)
            delete m_pSprite;
        CSprite* pSprite = new CSprite;
        m_pSprite = pSprite;
        if (pSprite != NULL) {
            pSprite->SerializeBits(ar, NULL);
            ar >> m_name;
            ar >> m_description;
        }
    }
}

// Draws the item's picture into a page's bitmap at *pPos (transparent = skip colour-0 pixels).
// 0x0040b760
void CItem::Draw(CDIB* pDst, POINT* pPos, BOOL transparent)
{
    m_pSprite->Draw(pDst, transparent, pPos, NULL);
}
