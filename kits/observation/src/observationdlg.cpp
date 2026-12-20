// ---- Overview (plain English) ----
// Left-overs of AppWizard's dialog-based project: the main dialog's message handlers. The program
// never creates this dialog (its main window is COverviewSheet), so none of this code ever runs; the
// linker only kept it because the message map refers to it.
// observation.exe (Creatures 1 applet "Observation Kit") AppWizard main dialog (reconstruction; tick 4 scaffold (queue 4), the reference
// bodies are refs/aboutdlg/observationdlg_ref.cpp). Class declaration: src/observationdlg.h (invented class name CObservationDlg).
// Only the message map and its three handlers are in the program; the map is written out (MFC 4.0, _AFXDLL; unreferenced in the
// program). Compiler-generated, not reconstructed as source: 0x004024b0 _GetBaseMessageMap (the static function below), the EH funclets
// 0x00402517 (OnSysCommand: the local CAboutDlg's implicit destructor 0x00402540) and 0x0040266c (OnPaint: ~CPaintDC).
#include <windows.h>
#include "observationdlg.h"
#include "aboutdlg.h"

// RE_CLASS(CObservationDlg)
// RE_HOOK(OnSysCommand, 0x004024c0)
// RE_HOOK(OnPaint, 0x004025b0)
// RE_HOOK(OnQueryDragIcon, 0x00402690)

// MFC plumbing: the message map (system menu, paint, drag icon).
static const AFX_MSGMAP* __stdcall CObservationDlg_GetBaseMessageMap()  // 0x004024b0
{
    return &CDialog::messageMap;
}

// 0x004084e0: ON_WM_SYSCOMMAND (AfxSig_vwl), ON_WM_PAINT, ON_WM_QUERYDRAGICON (AfxSig_hv, the same value as AfxSig_bv in MFC 4.0)
static const AFX_MSGMAP_ENTRY CObservationDlg_messageEntries[] = {
    {WM_SYSCOMMAND, 0, 0, 0, AfxSig_vwl, (AFX_PMSG)(void (CCmdTarget::*)(UINT, LPARAM))&CObservationDlg::OnSysCommand},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CObservationDlg::OnPaint},
    {WM_QUERYDRAGICON, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(HCURSOR (CCmdTarget::*)())&CObservationDlg::OnQueryDragIcon},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CObservationDlg::messageMap = {&CObservationDlg_GetBaseMessageMap, CObservationDlg_messageEntries};  // 0x004084d8

// System menu: "About..." shows the About box, anything else goes to the default handler.
// 0x004024c0
void CObservationDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX) {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    } else {
        CDialog::OnSysCommand(nID, lParam);
    }
}

// WM_PAINT: when minimised, draws the icon centred; otherwise default painting.
// 0x004025b0
void CObservationDlg::OnPaint()
{
    if (IsIconic()) {
        CPaintDC dc(this);

        SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);

        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        dc.DrawIcon(x, y, m_hIcon);
    } else {
        Default();
    }
}

// Returns the icon Windows shows while the minimised window is dragged.
// 0x00402690
HCURSOR CObservationDlg::OnQueryDragIcon()
{
    return (HCURSOR)m_hIcon;
}
