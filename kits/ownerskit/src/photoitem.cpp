// ---- Overview (plain English) ----
// The photo item's functions. A photo's record in the album file is: its date string, then the
// CItem data (the picture's pixels, then the name and description strings).
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") photo-album
// item CPhotoItem (reconstruction; queue 9 "Items + CCreatureRegister", tick 9 prep 2026-12-06). Class declaration: src/photoitem.h.
// Ported from applets/funeralkit refs/photoitem/photoitem_ref.cpp (read-only), every address re-keyed by
// archive/match/rekey_items_g9.py: the 5 ported members byte-identical to Funeral Kit's (archive/logs/verify-ported-g9.log). NEW: Save
// 0x00404e90, written from this program's bytes (below; the DIB prep's reading).
// Expanded from IMPLEMENT_SERIAL(CPhotoItem, CItem, 1) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CPhotoItem*&) is not in
// the program). Compiler-generated, not reconstructed as source: 0x00404cc0 _GetBaseClass (the static function below), 0x00404cd0 /
// 0x00404ce0 the AFX_CLASSINIT initializer (static object 0x004127d4), 0x00404dc0 the scalar deleting destructor, the EH funclets
// 0x00404cb2 (CreateObject: CObject::operator delete 0x004022a0), 0x00404d8d (constructor: ~CString of the Format temporary),
// 0x00404d95 / 0x00404daa (constructor unwind: ~CString m_date, ~CItem 0x004089b0), 0x00404e35 / 0x00404e4a (destructor: ~CString
// m_date, ~CItem).
// ORIGINAL QUIRK of Save (reproduced, tested as such): it writes m_pCanvas (the page's DIB), not the item's sprite; no canvas: FALSE.
#include <windows.h>
#include "photoitem.h"
#include "dib.h"

// RE_CLASS(CPhotoItem)
// RE_HOOK(CreateObject, 0x00404c50)
// RE_HOOK(GetRuntimeClass, 0x00404cf0)
// RE_HOOK(CPhotoItem, 0x00404d00)
// RE_HOOK(~CPhotoItem, 0x00404de0)
// RE_HOOK(Serialize, 0x00404e60)
// RE_HOOK(Save, 0x00404e90)

// MFC helper: tells the runtime-class system that CPhotoItem derives from CItem.
static CRuntimeClass* __stdcall CPhotoItem_GetBaseClass()  // 0x00404cc0
{
    return RUNTIME_CLASS(CItem);  // 0x00412578
}

const CRuntimeClass CPhotoItem::classCPhotoItem = {
    "CPhotoItem", sizeof(CPhotoItem), 1, &CPhotoItem::CreateObject, &CPhotoItem_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhotoItem(RUNTIME_CLASS(CPhotoItem));  // 0x004127d4

// MFC factory function, used when photos are read back from the album file.
// 0x00404c50
CObject* __stdcall CPhotoItem::CreateObject()
{
    return new CPhotoItem;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x00404cf0
CRuntimeClass* CPhotoItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhotoItem::classCPhotoItem;
}

// New photo: stamped with the current date and time (overwritten when loading from a file).
// 0x00404d00
CPhotoItem::CPhotoItem()
{
    m_date = CTime::GetCurrentTime().Format("%H:%M %d %B %Y");
}

// Destroys a photo (CItem's destructor frees the picture).
// 0x00404de0
CPhotoItem::~CPhotoItem()
{
    m_date.Empty();
}

// Saves or loads the photo: the date first, then the picture and strings (CItem::Serialize).
// 0x00404e60
void CPhotoItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
        ar << m_date;
    else
        ar >> m_date;
    CItem::Serialize(ar);
}

// Exports the photo as a .bmp file. It actually saves the given rectangle of the page's frame
// picture, which is where this photo was drawn, so it only works for the photo on screen.
// 0x00404e90
BOOL CPhotoItem::Save(LPCSTR pszFileName, RECT* pRect)
{
    if (m_pCanvas == NULL) {
        return FALSE;
    }
    return m_pCanvas->Save(pszFileName, pRect);
}
