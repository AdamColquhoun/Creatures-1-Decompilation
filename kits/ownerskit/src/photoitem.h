// ---- Overview (plain English) ----
// One photo in a norn's photo album: a CItem (the picture plus two strings) with the date and
// time the photo was taken added. Photos are saved in the album file with MFC's archive system.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") photo-album item CPhotoItem (reconstruction; members in src/photoitem.cpp; queue 9
// "Items + CCreatureRegister", tick 9 prep 2026-12-06). Ported from applets/funeralkit src/photoitem.h (read-only, its FINAL version),
// every address re-keyed by archive/match/rekey_items_g9.py and checked by archive/match/verify_ported_g9.py
// (archive/logs/verify-ported-g9.log, archive/logs/pair-photoitem-g9.log: the 5 ported members byte-identical to Funeral Kit's
// 0x00403a00..0x00403c3f, +0x1250). NEW here: Save 0x00404e90 (written from the bytes; the DIB prep's reading, NOTES "### tick 5 DIB:
// prep completed"). A CItem (picture + two archived strings, src/item.h) plus the date it was made, formatted from the current time.
// Users: CPhotoPage 0x004031a0 and 0x00403840 construct it (new 0x18), as does CreateObject; CPhotoPage's "Save as" handler 0x00403c70
// calls Save on the shown item (page +0xa8) with the chosen file name and the rect {0x3e, 0x20, 0xb6, 0xac}.
// IMPLEMENT_SERIAL(CPhotoItem, CItem, 1) is written out in src/photoitem.cpp: 0x18 bytes, vtable 0x0040e8d0 (5 slots: GetRuntimeClass
// 0x00404cf0, scalar deleting destructor 0x00404dc0, Serialize 0x00404e60, CObject's AssertValid / Dump 0x004022b0 / 0x004022c0; Draw
// and Save are not virtual), CRuntimeClass 0x00412238 ("CPhotoItem" 0x0041222c, schema 1, CreateObject 0x00404c50, _GetBaseClass
// 0x00404cc0 returns RUNTIME_CLASS(CItem) 0x00412578).
// Names: CPhotoItem is the runtime-class name; m_date and Save are INVENTED (Save after its one callee CDIB::Save 0x0040b610).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "item.h"

// A photo: picture, name (unused here), description, and the time it was taken.
class CPhotoItem : public CItem {
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhotoItem;        // 0x00412238 (schema 1)
    static CObject* __stdcall CreateObject();          // 0x00404c50
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00404cf0

    CPhotoItem();                                      // 0x00404d00 CItem(), then m_date = the current time ("%H:%M %d %B %Y")
    virtual ~CPhotoItem();                             // 0x00404de0 (scalar deleting destructor 0x00404dc0, vtable +0x04): m_date.Empty()
    virtual void Serialize(CArchive& ar);              // vtable +0x08, 0x00404e60: ar << / >> m_date, then CItem::Serialize(ar)
    // 0x00404e90 NEW: m_pCanvas == NULL: FALSE; else m_pCanvas->Save(pszFileName, pRect) (CDIB::Save 0x0040b610), its result returned
    // (the page's DIB, not the item's sprite, is written: the rect is where the page draws the photo)
    BOOL Save(LPCSTR pszFileName, RECT* pRect);

// When the photo was taken, e.g. "14:05 20 December 1996".
    CString m_date;          // +0x14 the time the item was made, CTime::Format("%H:%M %d %B %Y") (format string 0x00412250)
};
VALIDATE_SIZE(CPhotoItem, 0x18);
VALIDATE_OFFSET(CPhotoItem, m_date, 0x14);
