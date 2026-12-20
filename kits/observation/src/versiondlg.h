// ---- Overview (plain English) ----
// The version box shown by the Options page's "About" button.
// observation.exe (Creatures 1 applet "Observation Kit") version dialog (reconstruction; tick 7-9 prep, queue 8; members in
// src/versiondlg.cpp): CVersionDlg (invented name), a ClassWizard CDialog of its own source file (0x004026a0..0x004027ff) on the About
// box template (IDD 100) with one member, the version line m_version (DDX_Text control 0x3eb): "Observation Kit - version 1.2.0" (the
// string CAboutDlg uses too, 0x0040a1a0; without CAboutDlg's appended "1.2.0"). COptionsPage 0x00401370 shows it modally as a local
// (constructed with pParent NULL; its implicit destructor runs there). No DECLARE_DYNAMIC; an empty message map. Pattern: CAboutDlg
// (src/aboutdlg.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Version box. m_version: the line it shows.
class CVersionDlg : public CDialog {  // 0x64 bytes, vtable 0x00408638
public:
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x004027f0 (first virtual: owns the vtable)
    enum { IDD = 100 };                               // the About box template
    CVersionDlg(CWnd* pParent = NULL);                // 0x004026a0 (the destructor is implicit: inlined into the scalar deleting
                                                      // destructor 0x00402740 and COptionsPage 0x00401370's funclet)
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x88, 0x004027c0

    CString m_version;  // +0x60 the version line (DDX_Text, control 0x3eb)

    static const AFX_MSGMAP messageMap;  // 0x00408618 (no entries)
};
VALIDATE_SIZE(CVersionDlg, 0x64);
VALIDATE_OFFSET(CVersionDlg, m_version, 0x60);
