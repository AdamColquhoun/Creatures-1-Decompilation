// ---- Overview (plain English) ----
// The "name this favourite place" dialog. It opens with "<Place Name>" in the edit
// box, keeps m_name in step with every keystroke, and limits the name to 20
// characters. SFCDoc::AddFavourite uses the result.
// Creatures.exe (Creatures 1) the favourite place name dialog (reconstruction). Class declaration: src/favnamedlg.h.
// A ClassWizard dialog: an edit box (0x3f4) for the name, "<Place Name>" at first. Compiler-generated, not
// reconstructed as source: the scalar deleting destructor 0x00430aa0, the implicit ~FavouriteNameDialog 0x00403e10
// (emitted in sfcdoc.cpp's unit), the CString member construction and the EH funclets 0x00430a82 / 0x00430a97,
// 0x00430afd / 0x00430b12.
#include <windows.h>
#include "favnamedlg.h"

// RE_CLASS(FavouriteNameDialog)
// RE_HOOK(FavouriteNameDialog, 0x00430a10)
// RE_HOOK(DoDataExchange, 0x00430b20)
// RE_HOOK(GetMessageMap, 0x00430b60)
// RE_HOOK(OnChangeName, 0x00430b70)
// RE_HOOK(OnInitDialog, 0x00430b80)

// MFC plumbing: unhandled messages go on to the plain CDialog handlers.
static const AFX_MSGMAP* __stdcall FavouriteNameDialog_GetBaseMessageMap()  // 0x00430b50
{
    return &CDialog::messageMap;
}

// Message table: one entry, "the edit box text changed" -> OnChangeName.
// 0x00434870
static const AFX_MSGMAP_ENTRY FavouriteNameDialog_messageEntries[] = {
    {WM_COMMAND, EN_CHANGE, 0x3f4, 0x3f4, AfxSig_vv, (AFX_PMSG)&FavouriteNameDialog::OnChangeName},  // ON_EN_CHANGE
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP FavouriteNameDialog::messageMap = {&FavouriteNameDialog_GetBaseMessageMap, FavouriteNameDialog_messageEntries};

// Creates the dialog from resource template 0x8e with an empty name.
// 0x00430a10
FavouriteNameDialog::FavouriteNameDialog(CWnd* parent) : CDialog(0x8e, parent)
{
    m_name = "";
}

// Copies the name between the member and the edit box, max 20 characters.
// 0x00430b20
void FavouriteNameDialog::DoDataExchange(CDataExchange* pDX)
{
    DDX_Text(pDX, 0x3f4, m_name);
    DDV_MaxChars(pDX, m_name, 0x14);
}

// MFC plumbing: returns this class's message table.
// 0x00430b60
const AFX_MSGMAP* FavouriteNameDialog::GetMessageMap() const
{
    return &messageMap;
}

// Called on every change in the edit box: copies the text into m_name at once.
// (TRUE = controls -> members; this also runs the 20-character check each time.)
// 0x00430b70
void FavouriteNameDialog::OnChangeName()
{
    UpdateData(TRUE);
}

// Runs when the dialog opens: puts the placeholder "<Place Name>" in the edit box.
// 0x00430b80
BOOL FavouriteNameDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
    m_name = "<Place Name>";
    UpdateData(FALSE);
    return TRUE;
}
