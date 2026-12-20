// ---- Overview (plain English) ----
// The small "name this place" dialog. When the player bookmarks the current view
// of the world as a favourite place (Favourite Places menu), this box asks for a
// name of up to 20 characters. SFCDoc reads m_name after the dialog closes.
// Creatures.exe (Creatures 1) the dialog that asks for a favourite place's name (reconstruction). Members are in
// src/favnamedlg.cpp. SFCDoc's "add favourite place" command runs it.
#pragma once
#include "mfc_app.h"

#pragma pack(push, 1)
// Dialog with one edit box for the new favourite place's name.
class FavouriteNameDialog : public CDialog {  // 0x64 bytes, template 0x8e, vtable 0x004348a0 (scalar deleting destructor 0x00430aa0)
public:
    CString m_name;  // +0x60 the typed name (edit 0x3f4, at most 0x14 characters)

    FavouriteNameDialog(CWnd* parent = NULL);         // 0x00430a10 (the destructor is implicit: 0x00403e10, in sfcdoc.cpp's unit)
    virtual void DoDataExchange(CDataExchange* pDX);  // 0x00430b20
    virtual BOOL OnInitDialog();                      // 0x00430b80
    void OnChangeName();                              // 0x00430b70 ON_EN_CHANGE(0x3f4)

    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00430b60
    static const AFX_MSGMAP messageMap;               // 0x00434868
};
#pragma pack(pop)
