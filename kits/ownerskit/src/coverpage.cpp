// ---- Overview (plain English) ----
// The cover page's code: remember the picture's file name at set-up, create the picture inside
// the dialog's frame when the page is first shown, and pass palette messages on to the picture
// so its colours stay right on 256-colour screens.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") property-sheet cover page CCoverPage (reconstruction; queue 8, tick 8 prep
// 2026-12-06). Class declaration: src/coverpage.h. Ported from applets/breederskit refs/coverpage/ref.cpp (read-only, its FINAL version;
// = Funeral Kit's / Injector's / Score Kit's bodies), every address re-keyed by archive/match/rekey_coverpage_g8.py (checked:
// archive/logs/verify-ported-g8.log, archive/logs/pair-coverpage-g8.log: the 16 hooked members byte-identical to Breeder's Kit's
// another exe: one of BreedersKit.exe / FuneralKit.exe / HealthKit.exe 0x00403b90..0x00404010 (+0x2f90) modulo relocations / call targets; problems 0).
// OnTimer is NOT a hook of this file: CCoverPage's message map (0x0040ebc8, entry 3 WM_TIMER) points at 0x00404c40, the one copy, at the
// end of CPedigreePage's span (queue 16), of the identical body CPedigreePage's message map 0x0040e740 also uses (CWnd::Default; ret 4,
// byte-identical to Breeder's Kit's CCoverPage::OnTimer 0x00404020). Its definition below keeps the message map whole; it has no RE_HOOK,
// no address line, no test row and no mutants here (Breeder's Kit's 'timer none' / 'timer palette' mutants and cp.OnTimer scenarios
// are dropped).
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00406b90 _GetBaseClass and 0x00406bd0 _GetBaseMessageMap (the static functions below),
// 0x00406ba0 / 0x00406bb0 the AFX_CLASSINIT initializer (static object 0x00412838), 0x00406cf0 the scalar deleting destructor, the EH
// funclets 0x00406b85 (CreateObject: CObject::operator delete copy 0x004022a0), 0x00406c97 / 0x00406ca5 / 0x00406cb3 / 0x00406cc1 /
// 0x00406ccf / 0x00406ce7 (constructor: ~CWnd, ~CStatic, ~CDIBStatic, ~CString x2, ~CPropertyPage), 0x00406d7c / 0x00406d8a /
// 0x00406d98 / 0x00406da6 / 0x00406dbe (destructor: ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
// ~CPropertyPage); m_frame's inline CStatic scalar deleting destructor (vtable 0x0040e590, slot 1) is 0x004043f0 in CPhotoPage's file
// (queue 20). The base handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default();
// CWnd::GetClientRect = ::GetClientRect.
// No ORIGINAL BUG in this class. ORIGINAL QUIRKs (reproduced, tested as such): OnSetFont ignores its argument and forwards m_pFont;
// OnInitDialog ignores the results of CDialog::OnInitDialog, ::GetClientRect and m_picture.Create. Uninitialised data: the constructor
// leaves m_unknown98 and m_psp.hIcon / pszTitle unset, but no member reads them; OnInitDialog's RECT is read uninitialised only if
// ::GetClientRect fails (it is not checked): the suite's GetClientRect fakes (emulator and driver) always write it, {0, 0, 0, 0} for any
// window but hwnd.frame (scenario fw=0x777), so that case is modelled as a zero RECT.
#include <windows.h>
#include "coverpage.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00406b20)
// RE_HOOK(GetRuntimeClass, 0x00406bc0)
// RE_HOOK(GetMessageMap, 0x00406be0)
// RE_HOOK(CCoverPage, 0x00406bf0)
// RE_HOOK(~CCoverPage, 0x00406d10)
// RE_HOOK(DoDataExchange, 0x00406dd0)
// RE_HOOK(OnCreate, 0x00406df0)
// RE_HOOK(OnDestroy, 0x00406e40)
// RE_HOOK(OnSetFont, 0x00406e70)
// RE_HOOK(OnInitDialog, 0x00406e80)
// RE_HOOK(OnPaint, 0x00406ee0)
// RE_HOOK(OnPaletteChanged, 0x00406ef0)
// RE_HOOK(OnQueryNewPalette, 0x00406f00)
// RE_HOOK(Setup, 0x00406f10)
// RE_HOOK(OnKillActive, 0x00406f90)
// RE_HOOK(OnSetActive, 0x00406fa0)

// MFC helper: tells the runtime-class system that the page derives from CPropertyPage.
static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x00406b90
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x00413698)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};  // 0x00412458 ("CCoverPage" 0x00412448)
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x00412838

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x00406bd0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x0041369c)
}

// Which Windows messages this page handles.
// message map 0x0040ebc8 (entries 0x0040ebd0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_TIMER, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
// (the WM_TIMER entry's handler is 0x00404c40, the folded OnTimer body in CPedigreePage's span: see the file header)
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCoverPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CCoverPage::OnTimer},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCoverPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCoverPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// MFC factory function (the class is DYNCREATE).
// 0x00406b20
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x00406bc0
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// MFC boilerplate: returns this class's message map.
// 0x00406be0
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Builds the page from dialog template 140.
// 0x00406bf0
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x00406d10
CCoverPage::~CCoverPage()
{
}

// Binds the frame control 0x474 (where the picture goes) to m_frame.
// 0x00406dd0
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x474, m_frame);
}

// WM_CREATE: needs its sheet; sets the kit's font. Returning -1 aborts the page.
// 0x00406df0
int CCoverPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (Default() == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// WM_DESTROY: clear the title and file name, then default handling.
// 0x00406e40
void CCoverPage::OnDestroy()
{
    m_title.Empty();
    m_text.Empty();
    Default();
}

// The dialog asked for a font: always use the kit's own font instead.
// 0x00406e70
void CCoverPage::OnSetFont(CFont* pFont)
{
    // pFont is intentionally unused: the binary ignores the incoming argument
    // and forwards the member at this+0xa0 (m_pFont) to CDialog::OnSetFont
    // (Ordinal_4450, reached through CPropertyPage).
    CPropertyPage::OnSetFont(m_pFont);
}

// The page's window is first shown: create the picture (centred, style 1) filling the frame.
// 0x00406e80
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    RECT rect;
    m_frame.GetClientRect(&rect);
    m_picture.Create(&m_frame, rect, m_text, 0x474, 1, NULL);
    return TRUE;
}

// WM_PAINT: default painting (the picture control paints itself).
// 0x00406ee0
void CCoverPage::OnPaint()
{
    CPropertyPage::OnPaint();
}

// Another window changed the palette: realize the picture's palette again.
// 0x00406ef0
void CCoverPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// The page gets focus: let the picture realize its palette.
// 0x00406f00
BOOL CCoverPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by CPropSheet::CreateSheet before the page is added: remembers the sheet, the tab title
// (NULL here, so the tab shows only the icon), the picture file and the font, and gives the tab
// the application's icon (resource 128).
// 0x00406f10
BOOL CCoverPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_text = text;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= (PSP_USETITLE | PSP_USEHICON);
    // (A leftover call whose result is unused: part of how AfxFindResourceHandle was inlined.)
    AfxGetModuleState();
    m_psp.hIcon = ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON), MAKEINTRESOURCE(128));
    m_pFont = font;
    return TRUE;
}

// The page loses focus: default handling.
// 0x00406f90
BOOL CCoverPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// The page becomes the visible tab: default handling.
// 0x00406fa0
BOOL CCoverPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: default handling.
// CCoverPage::OnTimer (WM_TIMER): no RE_HOOK in this file; its code is the folded body at 0x00404c40 (CPedigreePage's span, queue 16)
void CCoverPage::OnTimer(UINT nIDEvent)
{
    CPropertyPage::OnTimer(nIDEvent);
}
