// ---- Overview (plain English) ----
// CVersionDlg is the box the Options page's "About" button shows: the About template with the line
// "Observation Kit - version 1.2.0".
// observation.exe (Creatures 1 applet "Observation Kit") version dialog CVersionDlg (reconstruction; tick 7-9 scaffold (queue 8): every
// hooked member starts as the placeholder body, the reference bodies are in refs/dialogs/versiondlg_ref.cpp). Class declaration:
// src/versiondlg.h. Its (empty) message map written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed as source: 0x004027e0
// _GetBaseMessageMap (the static function below), the scalar deleting destructor 0x00402740 (the implicit destructor inlined; funclets
// 0x0040279c / 0x004027b1: ~CString m_version, CDialog::~CDialog) and the constructor's EH funclets 0x0040271b (~CString m_version) /
// 0x00402730 (CDialog::~CDialog).
#include <windows.h>
#include "versiondlg.h"

// RE_CLASS(CVersionDlg)
// RE_HOOK(CVersionDlg, 0x004026a0)
// RE_HOOK(DoDataExchange, 0x004027c0)
// RE_HOOK(GetMessageMap, 0x004027f0)

// MFC plumbing: the (empty) message map.
static const AFX_MSGMAP* __stdcall CVersionDlg_GetBaseMessageMap()  // 0x004027e0
{
    return &CDialog::messageMap;
}

// 0x00408620 (no entries)
static const AFX_MSGMAP_ENTRY CVersionDlg_messageEntries[] = {
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CVersionDlg::messageMap = {&CVersionDlg_GetBaseMessageMap, CVersionDlg_messageEntries};

// Constructor: sets the version line.
// 0x004026a0
CVersionDlg::CVersionDlg(CWnd* pParent) : CDialog(100, pParent)
{
    m_version = "";
    m_version = "Observation Kit - version 1.2.0";
}

// Moves the version line into the dialog.
// 0x004027c0
void CVersionDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Text(pDX, 0x3eb, m_version);
}

// Returns the message table.
// 0x004027f0
const AFX_MSGMAP* CVersionDlg::GetMessageMap() const
{
    return &CVersionDlg::messageMap;
}
