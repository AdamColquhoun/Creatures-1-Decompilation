// ---- Overview (plain English) ----
// The "remove a favourite place" dialog. It lists the player's bookmarks (all but
// the built-in first one) in alphabetical order; picking one and pressing Remove,
// or double-clicking it, deletes that bookmark through SFCDoc::RemoveFavourite.
// Because the list box sorts its lines, m_listIndex remembers which line each
// bookmark ended up on.
// Creatures.exe (Creatures 1) the dialog that removes a favourite place (reconstruction). Members are in
// src/remfavdlg.cpp. SFCDoc's "remove favourite place" command runs it. The list box shows favourites 1..count-1
// (favourite 0 cannot be removed) sorted by name; m_listIndex maps each favourite to its list box line.
#pragma once
#include "mfc_app.h"

#pragma pack(push, 1)
// The remove-favourite dialog: a sorted list box plus a line-number lookup table.
class RemoveFavouriteDialog : public CDialog {  // 0xb8 bytes, template 0x8f, vtable 0x00432938 (scalar deleting destructor 0x00404f60)
public:
    int m_listIndex[5];  // +0x60 the list box line of favourite i + 1
    int m_count;         // +0x74 the favourites in the list box
    CListBox m_list;     // +0x78 the list box 0x3f5

    RemoveFavouriteDialog(CWnd* parent = NULL);       // 0x00404ec0 (the destructor is implicit: 0x00404d20, in sfcdoc.cpp's unit)
    virtual void DoDataExchange(CDataExchange* pDX);  // 0x00404fe0
    virtual BOOL OnInitDialog();                      // 0x004050e0
    void OnRemove();                                  // 0x00405020 ON_BN_CLICKED(0x3f7)
    void OnDblclkList();                              // 0x00405080 ON_LBN_DBLCLK(0x3f5)

    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00405010
    static const AFX_MSGMAP messageMap;               // 0x004328e8
};
#pragma pack(pop)
