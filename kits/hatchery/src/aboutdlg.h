// ---- Overview (plain English) ----
// Declares the standard "About Hatchery" dialog box.
// Hatchery.exe (Creatures 1 applet) About box (reconstruction; members in src/aboutdlg.cpp): AppWizard's CAboutDlg with
// no controls of its own (the dialog template IDD_ABOUTBOX = 100 holds the static text), shown by
// CHatcheryApp::OnAppAbout (ID_APP_ABOUT). No DECLARE_DYNAMIC, no data members, an empty message map.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The About box (all its text is in the dialog resource).
class CAboutDlg : public CDialog {  // 0x60 bytes, vtable 0x00408138
public:
    CAboutDlg();                                      // 0x00401520 (the destructor is implicit: 0x00401690, scalar deleting
                                                      // destructor 0x00401590)
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x00401620 (first virtual: owns the vtable)
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x88, 0x00401600

    static const AFX_MSGMAP messageMap;               // 0x00408078 (no entries)
};
VALIDATE_SIZE(CAboutDlg, 0x60);
