// ---- Overview (plain English) ----
// A favourite place is a bookmark in the world: a name plus the scroll position
// of the view. The Favourite Places menu lists them; choosing one scrolls the
// view there (SFCDoc calls CWorldWnd::ScrollTo(m_x, m_y)). The document keeps a
// fixed array of 6; entry 0 is a built-in default that cannot be removed. They are
// saved in the world file.
// Creatures.exe (Creatures 1) favourite place (reconstruction): a 12 byte saved object, a named place (SFCApp keeps 6
// of them at +0x98): the name and two WORDs (probably the position). Members are in src/favouriteplace.cpp; the
// DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// One saved bookmark: name and view position.
class CFavouritePlace : public CObject {  // vtable 0x00433c60, CRuntimeClass 0x00439230
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00412340
    static const CRuntimeClass classCFavouritePlace; // 0x00439230 (its _GetBaseClass, 0x004123b0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x004123e0

// The menu text of the bookmark.
    CString m_name;  // +0x04 "" when constructed
// World x of the view position passed to ScrollTo.
    WORD m_x;        // +0x08 0 when constructed
// World y of the view position passed to ScrollTo.
    WORD m_y;        // +0x0a 0 when constructed

    CFavouritePlace();                     // 0x004123f0 (the destructor is implicit: scalar deleting destructor 0x00412490)
    virtual void Serialize(CArchive& ar);  // 0x00412510, vtable +0x08
};
VALIDATE_SIZE(CFavouritePlace, 0xc);
VALIDATE_OFFSET(CFavouritePlace, m_name, 0x04);
VALIDATE_OFFSET(CFavouritePlace, m_x, 0x08);
VALIDATE_OFFSET(CFavouritePlace, m_y, 0x0a);
