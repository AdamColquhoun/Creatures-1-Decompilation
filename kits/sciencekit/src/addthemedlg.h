// ---- Overview (plain English) ----
// The small "Add Theme" box of the Biochemistry page: one text field where
// the user types a name (up to 32 characters) for the current set of four
// chemicals. Enter confirms (MFC's default OK), Cancel aborts.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Add Theme" dialog (reconstruction; queue 23, queue groups 23-24 prep 2026-12-18;
// members in src/addthemedlg.cpp; checked against the exe's bytes: archive/match/verify_ported_g23_24.py ->
// archive/logs/verify-ported-g23-24.log). The class name CAddThemeDlg is INVENTED (the program has no runtime-class record for it); the
// member names are invented. CMonitorPage::OnAdd 0x00405b10 builds one on its stack with string 0x6e ("Add Theme") as the caption and
// the page as the parent, runs DoModal and reads m_name. Dialog template IDD 185 (0xb9; languages 1031 / 1033 / 1036 / 1041): the EDIT
// 0x45a and the Cancel button 2 only (no OK button: Enter is the default IDOK -> CDialog::OnOK -> UpdateData).
// Its code is a separate translation unit of the exe (between CDIBPal's and CChromosonePage's files: 0x0040e170..0x0040e3af), with its
// own _GetBaseMessageMap 0x0040e170 (CDialog::messageMap, MFC40 data 3724), message map 0x00413530 (no entries; entries 0x00413538),
// vtable 0x00413550 (53 slots: slot 0 = CDialog::GetRuntimeClass MFC40 3134; overrides +0x04 the scalar deleting destructor 0x0040e290
// (the implicit destructor inlined: ~CString m_name, ~CEdit m_edit, ~CDialog, then operator delete), +0x30 GetMessageMap, +0x88
// DoDataExchange, +0xc0 OnInitDialog; the CObject inline copies 0x00401aa0 / 0x00401ac0 / 0x00401ad0 / 0x00401b00 / 0x00401b10 as
// Hatchery's CAboutDlg vtable 0x00408138 has them) and the CEdit vtable copy 0x00413628 (MFC's own CEdit: GetRuntimeClass MFC40 3145,
// 47 slots as Funeral Kit's copy; its scalar deleting destructor copy 0x0040e390). The implicit ~CAddThemeDlg is also emitted out of line
// in CMonitorPage's file at 0x00405c90 (OnAdd's local).
// ORIGINAL QUIRK: the constructor copies the caption into m_caption[32] with strcpy (no bound; the caption is string 0x6e).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Modal dialog asking for a new theme's name.
class CAddThemeDlg : public CDialog {  // 0xc4 bytes, vtable 0x00413550 (no DECLARE_DYNAMIC: slot 0 is CDialog's GetRuntimeClass)
public:
    enum { IDD = 185 };                                // the dialog template (0xb9)
    CAddThemeDlg(LPCSTR caption, CWnd* pParent = NULL);  // 0x0040e190 (ret 8): CDialog(185, pParent), m_edit, m_name; m_caption
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040e180 (first virtual: owns the vtable)
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x0040e330: DDX_Control / DDX_Text / DDV_MaxChars(32) on 0x45a
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x0040e370: CDialog::OnInitDialog, the caption, TRUE

    static const AFX_MSGMAP messageMap;                // 0x00413530 (no entries)

    // Window title to show.
    char m_caption[32];            // +0x60 the window text (the constructor's caption; OnInitDialog: SetWindowText)
    // The text field.
    CEdit m_edit;                  // +0x80 control 0x45a (DDX_Control)
    // The typed name, filled in when the user presses Enter (OK).
    CString m_name;                // +0xc0 the new theme's name (DDX_Text on 0x45a, at most 32 characters; "" from the constructor)
};
VALIDATE_SIZE(CAddThemeDlg, 0xc4);
VALIDATE_OFFSET(CAddThemeDlg, m_caption, 0x60);
VALIDATE_OFFSET(CAddThemeDlg, m_edit, 0x80);
VALIDATE_OFFSET(CAddThemeDlg, m_name, 0xc0);
