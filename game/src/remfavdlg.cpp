// ---- Overview (plain English) ----
// The "remove a favourite place" dialog. On opening it fills a sorted list box with
// the bookmark names and records where each one landed. Remove (or a double click)
// looks up which bookmark the selected line belongs to, asks the document to delete
// it, and closes the dialog.
// Creatures.exe (Creatures 1) the remove favourite place dialog (reconstruction). Class declaration: src/remfavdlg.h.
// A ClassWizard dialog: a list box (0x3f5) of the favourite places and a Remove button (0x3f7); Remove or a double
// click removes the chosen favourite and closes the dialog. The original compiled it in sfcdoc.cpp's unit (its code
// follows SFCDoc's). Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00404f60, the
// implicit ~RemoveFavouriteDialog 0x00404d20, the CListBox member construction and its EH funclets, the CListBox
// scalar deleting destructor 0x004051e0, and the MFC inlines CWnd::DoDataExchange 0x004051b0 (empty),
// BeginModalState 0x004051c0 / EndModalState 0x004051d0.
#include <windows.h>
#include "sfcdoc.h"

// RE_CLASS(RemoveFavouriteDialog)
// RE_HOOK(RemoveFavouriteDialog, 0x00404ec0)
// RE_HOOK(DoDataExchange, 0x00404fe0)
// RE_HOOK(GetMessageMap, 0x00405010)
// RE_HOOK(OnRemove, 0x00405020)
// RE_HOOK(OnDblclkList, 0x00405080)
// RE_HOOK(OnInitDialog, 0x004050e0)

// MFC plumbing: unhandled messages go on to the plain CDialog handlers.
static const AFX_MSGMAP* __stdcall RemoveFavouriteDialog_GetBaseMessageMap()  // 0x00405000
{
    return &CDialog::messageMap;
}

// Message table: the Remove button and a double click in the list.
// 0x004328f0
static const AFX_MSGMAP_ENTRY RemoveFavouriteDialog_messageEntries[] = {
    {WM_COMMAND, BN_CLICKED, 0x3f7, 0x3f7, AfxSig_vv, (AFX_PMSG)&RemoveFavouriteDialog::OnRemove},     // ON_BN_CLICKED
    {WM_COMMAND, LBN_DBLCLK, 0x3f5, 0x3f5, AfxSig_vv, (AFX_PMSG)&RemoveFavouriteDialog::OnDblclkList}, // ON_LBN_DBLCLK
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP RemoveFavouriteDialog::messageMap = {&RemoveFavouriteDialog_GetBaseMessageMap, RemoveFavouriteDialog_messageEntries};

// Creates the dialog from resource template 0x8f with an empty list.
// 0x00404ec0
RemoveFavouriteDialog::RemoveFavouriteDialog(CWnd* parent) : CDialog(0x8f, parent)
{
    m_count = 0;
}

// Connects the m_list member to the real list box control.
// 0x00404fe0
void RemoveFavouriteDialog::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x3f5, m_list);
}

// MFC plumbing: returns this class's message table.
// 0x00405010
const AFX_MSGMAP* RemoveFavouriteDialog::GetMessageMap() const
{
    return &RemoveFavouriteDialog::messageMap;
}

// Remove button: finds the bookmark shown on the selected line and deletes it.
// Bookmark numbers start at 1 because entry 0 is never listed.
// If nothing is selected (line = -1) nothing matches and the dialog stays open.
// 0x00405020
void RemoveFavouriteDialog::OnRemove()
{
    UpdateData(FALSE);  // FALSE = members -> controls; has no real effect here (no DDX_Text fields)
    int line = m_list.GetCurSel();
    for (int i = 0; i < m_count; i++) {
        if (m_listIndex[i] == line) {
            g_doc->RemoveFavourite(i + 1);
            OnOK();
            return;
        }
    }
}

// Double click in the list: does exactly the same as the Remove button.
// 0x00405080
void RemoveFavouriteDialog::OnDblclkList()
{
    UpdateData(FALSE);
    int line = m_list.GetCurSel();
    for (int i = 0; i < m_count; i++) {
        if (m_listIndex[i] == line) {
            g_doc->RemoveFavourite(i + 1);
            OnOK();
            return;
        }
    }
}

// Fills the list. Each name is inserted in sorted position, so the bookmarks
// already listed whose line is at or after the new line move down by one.
// m_listIndex[i - 1] ends up holding the line of bookmark i.
// 0x004050e0
BOOL RemoveFavouriteDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
    for (int i = 1; i < g_doc->m_favouriteCount; i++)
    {
        int line = m_list.AddString(g_doc->m_favourites[i].m_name);
        for (int j = 0; j < i - 1; j++)  // a sorted list box: the lines after the new one move down
        {
            if (m_listIndex[j] >= line)
                m_listIndex[j]++;
        }
        m_listIndex[i - 1] = line;
        m_count++;
    }
    m_list.SetCurSel(0);
    UpdateData(TRUE);
    return TRUE;
}
