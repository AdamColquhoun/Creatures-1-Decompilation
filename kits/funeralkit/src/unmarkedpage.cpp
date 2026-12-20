// ---- Overview (plain English) ----
// The "no record" grave tab: a picture of an unknown creature and a Close button. CFuneralSheet::AddGravePage
// uses it when the dead creature's moniker is not found in "The Register".
//
// SCAFFOLD (ticks 13-14 prep, queue 14): every hooked member is the placeholder body; the reference bodies are refs/unmarkedpage/ref.cpp.
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") "UnMarked Grave" page CUnMarkedPage (reconstruction; ticks 13-14, queue 14). Class
// declaration: src/unmarkedpage.h. NEW class, written from FuneralKit.exe's own bytes (CCoverPage / Score Kit's CScorePage are the
// patterns only). IMPLEMENT_DYNCREATE(CUnMarkedPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL).
// Compiler-generated or inline MFC code, not reconstructed as source: 0x00408940 _GetBaseClass and 0x00408b40 _GetBaseMessageMap (the
// static functions below), 0x00408950 / 0x00408960 the AFX_CLASSINIT initializer (static object 0x004117fc), 0x00408a60 the scalar
// deleting destructor, the EH funclets 0x00408935 (CreateObject: CObject::operator delete 0x00401670), 0x00408a0d / 0x00408a1b /
// 0x00408a29 / 0x00408a37 / 0x00408a4f (constructor: ~CWnd, ~CStatic, ~CString, ~CDIBStatic, ~CPropertyPage), 0x00408ae3 / 0x00408af1 /
// 0x00408aff / 0x00408b17 (destructor: ~CStatic m_frame, ~CString m_title, ~CDIBStatic m_picture, ~CPropertyPage), 0x00408c63 (Setup:
// ~CString of its local); m_frame's inline CStatic scalar deleting destructor 0x00403680 is in the CPhotoPage file. CWnd::GetClientRect
// is the MFC 4.0 inline ::GetClientRect(m_hWnd, ...).
#include <windows.h>
#include "unmarkedpage.h"
#include "propsheet.h"

// RE_CLASS(CUnMarkedPage)
// RE_HOOK(CreateObject, 0x004088d0)
// RE_HOOK(GetRuntimeClass, 0x00408970)
// RE_HOOK(CUnMarkedPage, 0x00408980)
// RE_HOOK(~CUnMarkedPage, 0x00408a80)
// RE_HOOK(DoDataExchange, 0x00408b20)
// RE_HOOK(GetMessageMap, 0x00408b50)
// RE_HOOK(OnSetFont, 0x00408b60)
// RE_HOOK(OnInitDialog, 0x00408b70)
// RE_HOOK(Setup, 0x00408bc0)
// RE_HOOK(OnKillActive, 0x00408c70)
// RE_HOOK(OnSetActive, 0x00408c80)
// RE_HOOK(OnCmdClose, 0x00408c90)

// MFC run-time type information: CUnMarkedPage derives from CPropertyPage.
static CRuntimeClass* __stdcall CUnMarkedPage_GetBaseClass()  // 0x00408940
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CUnMarkedPage::classCUnMarkedPage = {
    "CUnMarkedPage", sizeof(CUnMarkedPage), 0xFFFF, &CUnMarkedPage::CreateObject, &CUnMarkedPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CUnMarkedPage(RUNTIME_CLASS(CUnMarkedPage));  // 0x004117fc

// Only the Close button is handled.
static const AFX_MSGMAP* __stdcall CUnMarkedPage_GetBaseMessageMap()  // 0x00408b40
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x0040ee68: ON_COMMAND(0x456, OnCmdClose) (the "Close" button)
static const AFX_MSGMAP_ENTRY CUnMarkedPage_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, 0x456, 0x456, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CUnMarkedPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CUnMarkedPage::messageMap = {&CUnMarkedPage_GetBaseMessageMap, CUnMarkedPage_messageEntries};

// MFC factory function: makes a blank page.
// 0x004088d0
CObject* __stdcall CUnMarkedPage::CreateObject()
{
    return new CUnMarkedPage;
}

// Returns the run-time class record ("CUnMarkedPage").
// 0x00408970
CRuntimeClass* CUnMarkedPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CUnMarkedPage::classCUnMarkedPage;
}

// Constructor: dialog template 183. (The sheet and font pointers are filled in by Setup.)
// 0x00408980
CUnMarkedPage::CUnMarkedPage() : CPropertyPage(CUnMarkedPage::IDD)
{
}

// Destructor: nothing to do by hand.
// 0x00408a80
CUnMarkedPage::~CUnMarkedPage()
{
}

// Connects the dialog's picture frame (control 0x42f) to m_frame.
// 0x00408b20
void CUnMarkedPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x42f, m_frame);
}

// Returns this class's message map.
// 0x00408b50
const AFX_MSGMAP* CUnMarkedPage::GetMessageMap() const
{
    return &CUnMarkedPage::messageMap;
}

// Font hook: always uses the kit's font.
// 0x00408b60
void CUnMarkedPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// First display: puts the "Unknown.bmp" picture inside the frame.
// 0x00408b70
BOOL CUnMarkedPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    RECT rect;
    m_frame.GetClientRect(&rect);
    m_picture.Create(&m_frame, rect, "Unknown.bmp", 0x474, 1, NULL);
    return TRUE;
}

// Stores the owning sheet and the font and sets the tab title to string 0x68 ("No Record"). Always TRUE.
// 0x00408bc0
BOOL CUnMarkedPage::Setup(CPropSheet* sheet, CFont* font)
{
    m_pSheet = sheet;
    CString title;
    title.LoadString(0x68);
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_pFont = font;
    m_psp.hIcon = NULL;
    m_psp.dwFlags |= PSP_USEHICON;
    return TRUE;
}

// Leaving the tab: default handling.
// 0x00408c70
BOOL CUnMarkedPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: default handling.
// 0x00408c80
BOOL CUnMarkedPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// "Close" button: closes the whole kit.
// 0x00408c90
void CUnMarkedPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
