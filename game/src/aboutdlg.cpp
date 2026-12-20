// ---- Overview (plain English) ----
// The Help > About box. Builds the version string when the dialog opens and
// shows it in a static text field. Nothing else happens here; the dialog is
// opened by the application object (sfcapp.cpp).
// Creatures.exe (Creatures 1) About box (reconstruction). Class declaration: src/aboutdlg.h.
// AppWizard's CAboutDlg; OnInitDialog writes "Version <version>.<build>   (Release)" into the version line.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00408b30, the implicit
// ~CAboutDlg 0x0042bb30 (emitted in sfcapp.cpp's unit), the CString member construction and the EH funclets
// 0x00408b12-0x00408b27, 0x00408b8d / 0x00408ba2.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "aboutdlg.h"

// RE_CLASS(CAboutDlg)
// RE_HOOK(CAboutDlg, 0x00408aa0)
// RE_HOOK(DoDataExchange, 0x00408bb0)
// RE_HOOK(GetMessageMap, 0x00408bf0)
// RE_HOOK(OnInitDialog, 0x00408c00)

// MFC plumbing: tells the message routing that unhandled messages go to the
// plain CDialog handlers.
static const AFX_MSGMAP* __stdcall CAboutDlg_GetBaseMessageMap()  // 0x00408be0
{
    return &CDialog::messageMap;
}

// The (empty) message table: the About box handles no messages of its own.
// 0x00432f08
static const AFX_MSGMAP_ENTRY CAboutDlg_messageEntries[] = {
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CAboutDlg::messageMap = {&CAboutDlg_GetBaseMessageMap, CAboutDlg_messageEntries};

// Creates the dialog from resource template 0x8a and starts with an empty version line.
// 0x00408aa0
CAboutDlg::CAboutDlg(CWnd* pParent) : CDialog(0x8a, pParent)
{
    m_text = "";
}

// Copies the version text between the member string and the dialog control
// (DDX = "dialog data exchange"), limiting it to 64 characters.
// 0x00408bb0
void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Text(pDX, 0x3f2, m_text);
    DDV_MaxChars(pDX, m_text, 0x40);
}

// MFC plumbing: returns this class's message table.
// 0x00408bf0
const AFX_MSGMAP* CAboutDlg::GetMessageMap() const
{
    return &messageMap;
}

// Runs when the box opens: builds "Version 1.0.4   (Release)" (version 1.0, build 4)
// and pushes it into the dialog's label.
// 0x00408c00
BOOL CAboutDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    char version[0x80] = "";
    strcat(version, "Version ");

    char build[0x80];
    sprintf(build, "%s.%s   (%s)", "1.0", "4", "Release");

    strcat(version, build);
    m_text = version;
    UpdateData(FALSE);  // FALSE = copy member variables into the controls
    return TRUE;
}
