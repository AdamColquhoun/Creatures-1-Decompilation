// ---- Overview (plain English) ----
// One photo of a creature (taken in the Owner's Kit) plus its texts: the picture and two strings from CItem
// (here used as the creature's name and the epitaph / description) and a date string. The same record is used
// in the photo albums and in "The Graveyard", where the date becomes the "<birth> to <death>" line.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") photo-album item CPhotoItem (reconstruction; members in src/photoitem.cpp;
// ticks 13-14 = queue 13 "Items B"). NEW class (no byte-identical counterpart; Injector's CShopItem is the pattern: a CItem with
// IMPLEMENT_SERIAL): a CItem (picture + two archived strings, src/item.h) plus the date it was made, formatted from the current time.
// Users: CPhotoPage 0x00402a70, CFuneralSheet 0x00407d10 and CGravePage 0x0040a000 construct it (new 0x18), as does CreateObject.
// IMPLEMENT_SERIAL(CPhotoItem, CItem, 1) is written out in src/photoitem.cpp: 0x18 bytes, vtable 0x0040e590 (5 slots: GetRuntimeClass
// 0x00403aa0, scalar deleting destructor 0x00403b70, Serialize 0x00403c10, CObject's AssertValid / Dump 0x00401680 / 0x00401690; Draw
// is not virtual), CRuntimeClass 0x004111c0 ("CPhotoItem" 0x004111b4, schema 1, CreateObject 0x00403a00, _GetBaseClass 0x00403a70
// returns RUNTIME_CLASS(CItem) 0x00411578).
// Names: CPhotoItem is the runtime-class name; m_date is INVENTED.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "item.h"

// A photo with name, description and date (see the overview above).
class CPhotoItem : public CItem {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhotoItem;        // 0x004111c0 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x00403a00
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00403aa0

    CPhotoItem();                                      // 0x00403ab0 CItem(), then m_date = the current time ("%H:%M %d %B %Y")
    virtual ~CPhotoItem();                             // 0x00403b90 (scalar deleting destructor 0x00403b70, vtable +0x04): m_date.Empty()
    virtual void Serialize(CArchive& ar);              // vtable +0x08, 0x00403c10: ar << / >> m_date, then CItem::Serialize(ar)

    // m_date: when the photo was taken; on a gravestone, the life dates.
    CString m_date;          // +0x14 the time the item was made, CTime::Format("%H:%M %d %B %Y") (format string 0x004111d8)
};
VALIDATE_SIZE(CPhotoItem, 0x18);
VALIDATE_OFFSET(CPhotoItem, m_date, 0x14);
