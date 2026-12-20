// ---- Overview (plain English) ----
// The AppWizard "About" box, kept from the project template. Only the unused CObservationDlg shows
// it, so the program never displays it (the Options page uses CVersionDlg instead).
// observation.exe (Creatures 1 applet "Observation Kit") About box (reconstruction; tick 4 scaffold (queue 4), the reference bodies are
// refs/aboutdlg/ref.cpp). Class declaration: src/aboutdlg.h. Pattern: applets/hatchery src/aboutdlg.cpp.
// AppWizard's CAboutDlg, its (empty) message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not
// reconstructed as source: 0x00402490 _GetBaseMessageMap (the static function below), the scalar deleting destructor 0x004023f0
// (0x0040244c / 0x00402461: ~CString m_version, CDialog::~CDialog), the implicit ~CAboutDlg 0x00402540 (emitted for
// CObservationDlg::OnSysCommand's local; 0x00402584 / 0x00402599) and the constructor's EH funclets 0x004023d3 (~CString m_version) /
// 0x004023e8 (CDialog::~CDialog).
#include <windows.h>
#include "aboutdlg.h"

// RE_CLASS(CAboutDlg)
// RE_HOOK(CAboutDlg, 0x00402350)
// RE_HOOK(DoDataExchange, 0x00402470)
// RE_HOOK(GetMessageMap, 0x004024a0)

// MFC plumbing: the (empty) message map.
static const AFX_MSGMAP* __stdcall CAboutDlg_GetBaseMessageMap()  // 0x00402490
{
    return &CDialog::messageMap;
}

// 0x004084c0 (no entries)
static const AFX_MSGMAP_ENTRY CAboutDlg_messageEntries[] = {
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CAboutDlg::messageMap = {&CAboutDlg_GetBaseMessageMap, CAboutDlg_messageEntries};

// Constructor: sets the version line.
// 0x00402350
CAboutDlg::CAboutDlg() : CDialog(100, NULL)
{
    m_version.operator=("");
    m_version.operator=("Observation Kit - version 1.2.0");
    // (The version number is appended a second time: "Observation Kit - version 1.2.01.2.0". Never seen,
    // as the box is never shown.)
    m_version.operator+=("1.2.0");
}

// Moves the version line into the dialog.
// 0x00402470
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Text(pDX, 0x3eb, m_version);
}

// Returns the message table.
// 0x004024a0
const AFX_MSGMAP* CAboutDlg::GetMessageMap() const
{
    return &CAboutDlg::messageMap;
}
