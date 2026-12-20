// ---- Overview (plain English) ----
// The photo record: the date is stamped at creation and archived before the CItem part (picture, name,
// description). Archive layout of one item: CString date, sprite (8 bytes stride + height, WORD width, pixels),
// CString name, CString description.
//
// SCAFFOLD (ticks 13-14 prep, queue 13): every hooked member is the placeholder body; the reference bodies are refs/photoitem/photoitem_ref.cpp.
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") photo-album item CPhotoItem (reconstruction; ticks 13-14, queue 13). Class
// declaration: src/photoitem.h. NEW class, written from FuneralKit.exe's own bytes (Injector's CShopItem is the pattern only).
// Expanded from IMPLEMENT_SERIAL(CPhotoItem, CItem, 1) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CPhotoItem*&) is not in
// the program). Compiler-generated, not reconstructed as source: 0x00403a70 _GetBaseClass (the static function below), 0x00403a80 /
// 0x00403a90 the AFX_CLASSINIT initializer (static object 0x004116b0), 0x00403b70 the scalar deleting destructor, the EH funclets
// 0x00403a62 (CreateObject: CObject::operator delete 0x00401670), 0x00403b3d (constructor: ~CString of the Format temporary),
// 0x00403b45 / 0x00403b5a (constructor unwind: ~CString m_date, ~CItem 0x0040a860), 0x00403be5 / 0x00403bfa (destructor: ~CString
// m_date, ~CItem).
#include <windows.h>
#include "photoitem.h"

// RE_CLASS(CPhotoItem)
// RE_HOOK(CreateObject, 0x00403a00)
// RE_HOOK(GetRuntimeClass, 0x00403aa0)
// RE_HOOK(CPhotoItem, 0x00403ab0)
// RE_HOOK(~CPhotoItem, 0x00403b90)
// RE_HOOK(Serialize, 0x00403c10)

// MFC run-time type information: CPhotoItem derives from CItem (serialisable, schema 1).
static CRuntimeClass* __stdcall CPhotoItem_GetBaseClass()  // 0x00403a70
{
    return RUNTIME_CLASS(CItem);  // 0x00411578
}

const CRuntimeClass CPhotoItem::classCPhotoItem = {
    "CPhotoItem", sizeof(CPhotoItem), 1, &CPhotoItem::CreateObject, &CPhotoItem_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhotoItem(RUNTIME_CLASS(CPhotoItem));  // 0x004116b0

// MFC factory function: makes an empty photo item.
// 0x00403a00
CObject* __stdcall CPhotoItem::CreateObject()
{
    return new CPhotoItem;
}

// Returns the run-time class record ("CPhotoItem").
// 0x00403aa0
CRuntimeClass* CPhotoItem::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhotoItem::classCPhotoItem;
}

// Constructor: date = now, e.g. "14:30 12 January 1997" (replaced when an item is read from a file).
// 0x00403ab0
CPhotoItem::CPhotoItem()
{
    m_date = CTime::GetCurrentTime().Format("%H:%M %d %B %Y");
}

// Destructor: empties the date (CItem's destructor frees the picture).
// 0x00403b90
CPhotoItem::~CPhotoItem()
{
    m_date.Empty();
}

// Writes or reads the date, then the CItem part (picture, name, description).
// 0x00403c10
void CPhotoItem::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
        ar << m_date;
    else
        ar >> m_date;
    CItem::Serialize(ar);
}
