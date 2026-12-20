// ---- Overview (plain English) ----
// The "Add Theme" dialog (see addthemedlg.h).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Add Theme" dialog
// CAddThemeDlg (reconstruction; queue 23, queue groups 23-24 prep 2026-12-18), written from ScienceKit.exe's own bytes
// (archive/match/verify_ported_g23_24.py -> archive/logs/verify-ported-g23-24.log). All four members NEW (no sibling kit has the
// dialog; its frame is Hatchery's CAboutDlg: message map / vtable / scalar deleting destructor in the same places). Class declaration:
// src/addthemedlg.h.
// The message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x0040e170
// _GetBaseMessageMap (the static function below), the scalar deleting destructor 0x0040e290 (the implicit destructor inlined), the
// constructor's EH funclets 0x0040e249 / 0x0040e257 / 0x0040e265 / 0x0040e27d, the destructor's 0x0040e2f4 / 0x0040e302 / 0x0040e31a, the
// CEdit scalar deleting destructor copy 0x0040e390; the out-of-line implicit ~CAddThemeDlg 0x00405c90 is in CMonitorPage's file.
// ORIGINAL QUIRK: the constructor copies the caption into m_caption[32] with strcpy (no bound).
#include <windows.h>
#include <string.h>
#include "addthemedlg.h"

// RE_CLASS(CAddThemeDlg)
// RE_HOOK(GetMessageMap, 0x0040e180)
// RE_HOOK(CAddThemeDlg, 0x0040e190)
// RE_HOOK(DoDataExchange, 0x0040e330)
// RE_HOOK(OnInitDialog, 0x0040e370)

// Messages not handled here go on to CDialog's table.
static const AFX_MSGMAP* __stdcall CAddThemeDlg_GetBaseMessageMap()  // 0x0040e170
{
    return &CDialog::messageMap;  // MFC40 data ordinal 3724
}

// No messages of its own.
// message map 0x00413530 (entries 0x00413538: none)
static const AFX_MSGMAP_ENTRY CAddThemeDlg_messageEntries[] = {
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CAddThemeDlg::messageMap = {&CAddThemeDlg_GetBaseMessageMap, CAddThemeDlg_messageEntries};

// Returns the (empty) message table.
// 0x0040e180
const AFX_MSGMAP* CAddThemeDlg::GetMessageMap() const
{
    return &CAddThemeDlg::messageMap;
}

// Constructor: dialog template 185; remembers the title; empty name.
// 0x0040e190
CAddThemeDlg::CAddThemeDlg(LPCSTR caption, CWnd* pParent) : CDialog(CAddThemeDlg::IDD, pParent)
{
    strcpy(m_caption, caption);
    m_name = "";
}

// Moves the name between the text field and m_name (MFC does this when the
// dialog opens and when OK is pressed) and limits it to 32 characters.
// 0x0040e330
void CAddThemeDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x45a, m_edit);
    DDX_Text(pDX, 0x45a, m_name);
    DDV_MaxChars(pDX, m_name, 32);
}

// Dialog ready: sets the window title.
// 0x0040e370
BOOL CAddThemeDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetWindowText(m_caption);
    return TRUE;
}
