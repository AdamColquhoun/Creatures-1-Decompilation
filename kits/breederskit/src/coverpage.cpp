// ---- Overview (plain English) ----
// The kit's cover page: one tab containing a picture loaded from a .bmp file in the game folder.
// Almost everything here is pass-through MFC plumbing; the interesting bits are Setup (title, icon,
// font, file name) and OnInitDialog (creates the picture control inside a placeholder frame).
//
// Queue 8 batch (2026-12-05, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") property-sheet cover page CCoverPage (reconstruction; queue 8, tick 8). Class
// declaration: src/coverpage.h. All 17 members are identical to Funeral Kit's 0x004058f0..0x00405d80 (-0x1d60) byte for byte modulo
// relocated dwords and call / jmp targets (archive/logs/pair-coverpage-g8.log: 34 / 34 functions, problems 0;
// archive/logs/verify-coverpage-bytes-g8.log: raw bytes, 39 rel32 operands all resolving to the same imports / mapped CDIBStatic members).
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00403c00 _GetBaseClass and 0x00403c40 _GetBaseMessageMap (the static functions below),
// 0x00403c10 / 0x00403c20 the AFX_CLASSINIT initializer (static object 0x00412764), 0x00403d60 the scalar deleting destructor, the EH
// funclets 0x00403bf5 (CreateObject: CObject::operator delete copy 0x00402250), 0x00403d07 / 0x00403d15 / 0x00403d23 / 0x00403d31 /
// 0x00403d3f / 0x00403d57 (constructor: ~CWnd, ~CStatic, ~CDIBStatic, ~CString x2, ~CPropertyPage), 0x00403dec / 0x00403dfa /
// 0x00403e08 / 0x00403e16 / 0x00403e2e (destructor: ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
// ~CPropertyPage); m_frame's inline CStatic scalar deleting destructor (vtable 0x0040f2e0, slot 1) is 0x00403a60 in the
// CPregnancyPage file. The base handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default();
// CWnd::GetClientRect = ::GetClientRect.
// No ORIGINAL BUG in this class. ORIGINAL QUIRKs (reproduced, tested as such): OnSetFont ignores its argument and forwards m_pFont;
// OnInitDialog ignores the results of CDialog::OnInitDialog, ::GetClientRect and m_picture.Create. Uninitialised data: the constructor
// leaves m_unknown98 and m_psp.hIcon / pszTitle unset, but no member reads them; OnInitDialog's RECT is read uninitialised only if
// ::GetClientRect fails (it is not checked): the suite's GetClientRect fakes (emulator and driver) always write it, {0, 0, 0, 0} for any
// window but hwnd.frame (scenario fw=0x777), so that case is modelled as a zero RECT.
#include <windows.h>
#include "coverpage.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00403b90)
// RE_HOOK(GetRuntimeClass, 0x00403c30)
// RE_HOOK(GetMessageMap, 0x00403c50)
// RE_HOOK(CCoverPage, 0x00403c60)
// RE_HOOK(~CCoverPage, 0x00403d80)
// RE_HOOK(DoDataExchange, 0x00403e40)
// RE_HOOK(OnCreate, 0x00403e60)
// RE_HOOK(OnDestroy, 0x00403eb0)
// RE_HOOK(OnSetFont, 0x00403ee0)
// RE_HOOK(OnInitDialog, 0x00403ef0)
// RE_HOOK(OnPaint, 0x00403f50)
// RE_HOOK(OnPaletteChanged, 0x00403f60)
// RE_HOOK(OnQueryNewPalette, 0x00403f70)
// RE_HOOK(Setup, 0x00403f80)
// RE_HOOK(OnKillActive, 0x00404000)
// RE_HOOK(OnSetActive, 0x00404010)
// RE_HOOK(OnTimer, 0x00404020)

// Runtime-type plumbing: the parent class is CPropertyPage.
static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x00403c00
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x0041386c)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};  // 0x00412238 ("CCoverPage" 0x0041222c)
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x00412764

static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x00403c40
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x00413864)
}

// message map 0x0040f3e0 (entries 0x0040f3e8): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
// The Windows messages this page handles itself.
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CCoverPage::OnTimer},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCoverPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCoverPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// Builds a new cover page (MFC dynamic creation).
// 0x00403b90
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC boilerplate: runtime type record.
// 0x00403c30
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// MFC boilerplate: message routing table.
// 0x00403c50
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Constructor: uses dialog template 140; no sheet and no font yet.
// 0x00403c60
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Destructor: members clean up themselves.
// 0x00403d80
CCoverPage::~CCoverPage()
{
}

// Links the dialog's placeholder control 0x474 to m_frame.
// 0x00403e40
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x474, m_frame);
}

// Page window created: refuses to exist without a sheet (Setup not called), then applies the font.
// 0x00403e60
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if ((int)Default() == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// Page being destroyed: free the strings.
// 0x00403eb0
void CCoverPage::OnDestroy()
{
    m_title.Empty();
    m_text.Empty();
    CPropertyPage::OnDestroy();
}

// Always uses the kit's own font, whatever font Windows suggests.
// 0x00403ee0
void CCoverPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Page ready: create the picture control exactly over the placeholder frame, loading the .bmp named
// in m_text. 0x474 is the control id; 1 is passed as CDIBStatic's mode/flag argument.
// 0x00403ef0
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    RECT rect;
    m_frame.GetClientRect(&rect);
    m_picture.Create(&m_frame, rect, m_text, 0x474, 1, NULL);
    return TRUE;
}

// Paint: standard handling (the picture control paints itself).
// 0x00403f50
void CCoverPage::OnPaint()
{
    CPropertyPage::OnPaint();
}

// Another window changed the screen palette: re-apply ours (unless the change came from this page).
// 0x00403f60
void CCoverPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// We may set the screen palette: let the picture realise its palette.
// 0x00403f70
BOOL CCoverPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Prepares the page before it is added: remembers sheet, tab title, picture file and font, and tells
// Windows to use our title and our icon (resource 128) on the tab.
// 0x00403f80
BOOL CCoverPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    // m_pSheet +0x8c, m_title +0x90, m_text +0x94, m_psp.dwFlags +0x64,
    // m_psp.hIcon +0x70, m_psp.pszTitle +0x74, m_pFont +0xa0
    m_pSheet = sheet;
    m_title = title;
    m_text = text;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= (PSP_USETITLE | PSP_USEHICON);
    AfxGetModuleState();
    HINSTANCE hInstance = AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON);
    m_psp.hIcon = ::LoadIcon(hInstance, MAKEINTRESOURCE(128));
    m_pFont = font;
    return TRUE;
}

// Leaving the tab: standard behaviour.
// 0x00404000
BOOL CCoverPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: standard behaviour.
// 0x00404010
BOOL CCoverPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Timer messages: standard handling.
// 0x00404020
void CCoverPage::OnTimer(UINT nIDEvent)
{
    CPropertyPage::OnTimer(nIDEvent);
}
