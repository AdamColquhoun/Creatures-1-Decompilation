// ---- Overview (plain English) ----
// AppWizard's main dialog class, unused: only its message handlers survive in the program.
// observation.exe (Creatures 1 applet "Observation Kit") AppWizard main dialog (reconstruction; members in src/observationdlg.cpp;
// invented class name CObservationDlg): the dialog class of AppWizard's dialog-based project template. Only its message map 0x004084d8
// (ON_WM_SYSCOMMAND, ON_WM_PAINT, ON_WM_QUERYDRAGICON; _GetBaseMessageMap 0x004024b0 returns &CDialog::messageMap) and the three handlers
// it names are in the program: nothing references the map (no vtable, constructor, GetMessageMap or OnInitDialog of the class is linked;
// the program's main window is the COverviewSheet), but the linker kept the static map and with it the handlers. Lives in the app file
// (0x004024b0..0x0040269f). m_hIcon (+0x60) is AppWizard's IDR_MAINFRAME icon member (set by the missing constructor). Declared without
// virtuals of its own (none is linked); the handlers are the AppWizard bodies.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifndef IDM_ABOUTBOX
#define IDM_ABOUTBOX 0x0010  // the system-menu command AppWizard adds ("About ..."), (nID & 0xFFF0) == IDM_ABOUTBOX
#endif

// Unused AppWizard dialog. m_hIcon: the program icon.
class CObservationDlg : public CDialog {  // >= 0x64 bytes (m_hIcon +0x60; the size is not in the program)
public:
    void OnSysCommand(UINT nID, LPARAM lParam);  // 0x004024c0 ON_WM_SYSCOMMAND (AfxSig_vwl): the About box or the base handler
    void OnPaint();                              // 0x004025b0 ON_WM_PAINT: the icon when minimised, else the base handler
    HCURSOR OnQueryDragIcon();                   // 0x00402690 ON_WM_QUERYDRAGICON (AfxSig_bv / hv): (HCURSOR)m_hIcon

    HICON m_hIcon;  // +0x60

    static const AFX_MSGMAP messageMap;          // 0x004084d8 (entries 0x004084e0; unreferenced)
};
VALIDATE_OFFSET(CObservationDlg, m_hIcon, 0x60);
