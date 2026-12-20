// ---- Overview (plain English) ----
// The AppWizard About box (unused in practice: nothing that runs shows it).
// observation.exe (Creatures 1 applet "Observation Kit") About box (reconstruction; members in src/aboutdlg.cpp): AppWizard's CAboutDlg
// (dialog template IDD_ABOUTBOX = 100) with one ClassWizard member, the version text m_version (DDX_Text control 0x3eb), set by the
// constructor to "Observation Kit - version 1.2.0" + "1.2.0". Shown by CObservationDlg::OnSysCommand (src/observationdlg.h). Lives in
// the app file (0x00402350..0x004025af, between the app's members and the dialog's handlers); no counterpart in Funeral Kit / Injector /
// Score Kit; the pattern is Hatchery's CAboutDlg (applets/hatchery src/aboutdlg.h: no data member there). No DECLARE_DYNAMIC; an
// empty message map.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// About box. m_version: the version line it shows.
class CAboutDlg : public CDialog {  // 0x64 bytes, vtable 0x00408540
public:
    CAboutDlg();                                      // 0x00402350 (the destructor is implicit: 0x00402540, emitted out of line for
                                                      // OnSysCommand's local; scalar deleting destructor 0x004023f0)
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x004024a0 (first virtual: owns the vtable)
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x88, 0x00402470

    CString m_version;  // +0x60 the version line (DDX_Text, control 0x3eb)

    static const AFX_MSGMAP messageMap;               // 0x004084b8 (no entries)
};
VALIDATE_SIZE(CAboutDlg, 0x64);
VALIDATE_OFFSET(CAboutDlg, m_version, 0x60);
