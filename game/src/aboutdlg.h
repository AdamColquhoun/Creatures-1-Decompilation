// ---- Overview (plain English) ----
// The "About Creatures" box from the Help menu. It is the stock dialog that
// Microsoft's AppWizard generates for every MFC program; the only custom part is
// that it writes the version text ("Version 1.0.4   (Release)") into a label.
// Creatures.exe (Creatures 1) About box (reconstruction): AppWizard's CAboutDlg with a version line filled in by
// OnInitDialog. Members are in src/aboutdlg.cpp.
#pragma once
#include "mfc_app.h"

#pragma pack(push, 1)
// The About dialog: one text field showing the version line.
class CAboutDlg : public CDialog {  // 0x64 bytes, template 0x8a (IDD_ABOUTBOX), vtable 0x00432f20 (scalar deleting destructor 0x00408b30)
public:
    CString m_text;  // +0x60 the version line (IDC 0x3f2, at most 0x40 characters)

    CAboutDlg(CWnd* pParent = NULL);                  // 0x00408aa0 (the destructor is implicit: 0x0042bb30)
    virtual void DoDataExchange(CDataExchange* pDX);  // 0x00408bb0
    virtual BOOL OnInitDialog();                      // 0x00408c00

    virtual const AFX_MSGMAP* GetMessageMap() const;  // 0x00408bf0
    static const AFX_MSGMAP messageMap;               // 0x00432f00 (no entries)
};
#pragma pack(pop)
