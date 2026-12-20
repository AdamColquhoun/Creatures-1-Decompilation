// ---- Overview (plain English) ----
// The picture item's functions: create, destroy, save / load (picture pixels, then name, then
// description), load a picture from an image file, and draw it onto a bitmap.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") item CItem (reconstruction;
// queue 9 "Items + CCreatureRegister", tick 9 prep 2026-12-06). Class declaration: src/item.h. Ported from applets/funeralkit
// refs/items/item_ref.cpp (read-only; Injector's bodies), every address re-keyed by archive/match/rekey_items_g9.py: the 6 ported
// members byte-identical to Funeral Kit's (archive/logs/verify-ported-g9.log). NEW: LoadFile 0x00408b40, written from this program's
// bytes (refs).
// Expanded from IMPLEMENT_SERIAL(CItem, CObject, 1) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CItem*&) is not in the
// program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x004088b0 _GetBaseClass (the static function
// below), 0x004088c0 / 0x004088d0 the AFX_CLASSINIT initializer (static object 0x00412840), 0x00408990 the scalar deleting destructor,
// the EH funclets 0x004088a2 (CreateObject: CObject::operator delete 0x004022a0), 0x00408962 / 0x0040896d / 0x00408982 (constructor:
// ~CString m_description / m_name, ~CObject 0x00402320), 0x00408a2a / 0x00408a35 / 0x00408a4a (destructor: the same), 0x00408b2c
// (Serialize: CObject::operator delete of the new CSprite block), 0x00408bec (LoadFile: the same). The inline MFC CObject copies
// (0x00402330 scalar deleting destructor, 0x00402320 ~CObject, 0x00402290 Serialize, 0x004022a0 operator delete, 0x004022b0
// AssertValid, 0x004022c0 Dump) are NOT in this file: they sit in COwnerSheet's file (every CObject-derived class uses them).
// ORIGINAL QUIRKs of LoadFile (reproduced, tested as such): the old sprite is deleted unconditionally (Serialize's load deletes it
// only while m_pCanvas is set); a failed load leaves the item with no picture (m_pSprite NULL).
#include <windows.h>
#include "item.h"
#include "sprite.h"

// RE_CLASS(CItem)
// RE_HOOK(CreateObject, 0x00408840)
// RE_HOOK(GetRuntimeClass, 0x004088e0)
// RE_HOOK(CItem, 0x004088f0)
// RE_HOOK(~CItem, 0x004089b0)
// RE_HOOK(Serialize, 0x00408a60)
// RE_HOOK(LoadFile, 0x00408b40)
// RE_HOOK(Draw, 0x00408c00)

// MFC helper: tells the runtime-class system that CItem derives from CObject.
static CRuntimeClass* __stdcall CItem_GetBaseClass()  // 0x004088b0
{
    return RUNTIME_CLASS(CObject);  // MFC40 data ordinal 1627
}

const CRuntimeClass CItem::classCItem = {"CItem", sizeof(CItem), 1, &CItem::CreateObject, &CItem_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CItem(RUNTIME_CLASS(CItem));  // 0x00412840

// MFC factory function used when items are read back from an archive.
// 0x00408840
CObject* __stdcall CItem::CreateObject()
{
    return new CItem;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x004088e0
CRuntimeClass* CItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CItem::classCItem;
}

// New item: no picture and no canvas yet.
// 0x004088f0
CItem::CItem()
{
    m_pCanvas = NULL;
    m_pSprite = NULL;
}

// Destroys the item and its picture.
// 0x004089b0
CItem::~CItem()
{
    delete m_pSprite;
    m_description.Empty();
    m_name.Empty();
}

// Saves or loads the item: the picture's pixel data, then the name and the description.
// 0x00408a60
void CItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        // (Assumes the item has a picture; an item without one would crash here.)
        m_pSprite->SerializeBits(ar, NULL);
        ar << m_name;
        ar << m_description;
    }
    else
    {
        // When loading, a fresh item has no canvas, so an old picture is not deleted here (it is
        // normally NULL anyway).
        if (m_pCanvas != NULL)
            delete m_pSprite;
        m_pSprite = new CSprite;
        // If the allocation failed nothing is read, and the rest of the file would be misread.
        if (m_pSprite != NULL)
        {
            m_pSprite->SerializeBits(ar, NULL);
            ar >> m_name;
            ar >> m_description;
        }
    }
}

// Replaces the picture with one loaded from an image file (the file the game wrote for a new
// photo). Returns FALSE, leaving the item without a picture, if the file could not be loaded.
// 0x00408b40
BOOL CItem::LoadFile(LPCSTR pszFileName)
{
    if (m_pSprite != NULL)
    {
        delete m_pSprite;
    }
    CSprite* pSprite = new CSprite;
    m_pSprite = pSprite;
    if (pSprite != NULL)
    {
        if (pSprite->LoadFile(pszFileName))
        {
            return TRUE;
        }
        if (m_pSprite != NULL)
        {
            delete m_pSprite;
        }
        m_pSprite = NULL;
    }
    return FALSE;
}

// Draws the picture onto pDst at pPos (no NULL check: the item must have a picture).
// 0x00408c00
void CItem::Draw(CDIB* pDst, POINT* pPos, BOOL transparent)
{
    m_pSprite->Draw(pDst, transparent, pPos, NULL);
}
