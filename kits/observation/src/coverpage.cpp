// ---- Overview (plain English) ----
// CCoverPage is the first tab of the Observation Kit: the program icon on the tab and the cover
// picture (bitmap 0x88) drawn with its own palette. It is the only page while the kit connects to
// the game.
// observation.exe (Creatures 1 applet "Observation Kit") cover page CCoverPage (reconstruction; tick 7-9 scaffold (queue 9): every hooked
// member starts as the placeholder body, the reference bodies are in refs/coverpage/ref.cpp). Class declaration: src/coverpage.h; the bitmap
// it paints: src/palettebitmap.h (CPaletteBitmap, whose inline destructor the destructor expands). The frame (CreateObject /
// GetRuntimeClass / GetMessageMap, the class record, the AFX_CLASSINIT object) is shaped like applets/funeralkit src/coverpage.cpp; the
// rest is written from observation.exe's own bytes.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00402c10 _GetBaseClass and 0x00402dd0 _GetBaseMessageMap (the static functions below), 0x00402c20
// / 0x00402c30 the AFX_CLASSINIT initializer (static object 0x0040a4f8), 0x00402cf0 the scalar deleting destructor, the EH funclets
// 0x00402c05 (CreateObject: CObject::operator delete 0x00401750), 0x00402ce2 (constructor: ~CPropertyPage), 0x00402da6 / 0x00402db8
// (destructor: ~CBitmap 0x00402ae0 of the deleted bitmap's member, ~CPropertyPage), 0x00402ec0 (OnInitDialog: the global operator delete
// of the new CPaletteBitmap block), 0x00402fcd / 0x00402fdf (OnPaint: ~CDC of the memory DC, ~CPaintDC). The inline MFC used: CWinApp::
// LoadIcon (AfxFindResourceHandle + LoadIconA) with AfxGetApp (AfxGetModuleState), CWnd::GetDC / ReleaseDC, CDC::RealizePalette /
// CreateCompatibleDC / SelectObject(CBitmap*) / BitBlt.
#include <windows.h>
#include "coverpage.h"
#include "palettebitmap.h"

// RE_CLASS(CCoverPage)
// RE_HOOK(CreateObject, 0x00402ba0)
// RE_HOOK(GetRuntimeClass, 0x00402c40)
// RE_HOOK(CCoverPage, 0x00402c50)
// RE_HOOK(~CCoverPage, 0x00402d10)
// RE_HOOK(DoDataExchange, 0x00402dc0)
// RE_HOOK(GetMessageMap, 0x00402de0)
// RE_HOOK(OnInitDialog, 0x00402df0)
// RE_HOOK(OnPaint, 0x00402ed0)

// MFC plumbing: run-time class record (IMPLEMENT_DYNCREATE) and the message map (WM_PAINT).
static CRuntimeClass* __stdcall CCoverPage_GetBaseClass()  // 0x00402c10
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CCoverPage::classCCoverPage = {
    "CCoverPage", sizeof(CCoverPage), 0xFFFF, &CCoverPage::CreateObject, &CCoverPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CCoverPage(RUNTIME_CLASS(CCoverPage));  // 0x0040a4f8

static const AFX_MSGMAP* __stdcall CCoverPage_GetBaseMessageMap()  // 0x00402dd0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x00408748: ON_WM_PAINT
static const AFX_MSGMAP_ENTRY CCoverPage_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCoverPage::OnPaint},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCoverPage::messageMap = {&CCoverPage_GetBaseMessageMap, CCoverPage_messageEntries};

// Factory function used by MFC (DYNCREATE).
// 0x00402ba0
CObject* __stdcall CCoverPage::CreateObject()
{
    return new CCoverPage;
}

// MFC run-time type information: says "I am a CCoverPage".
// 0x00402c40
CRuntimeClass* CCoverPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCoverPage::classCCoverPage;
}

// Constructor: no tab title, the program icon (0x80) on the tab.
// 0x00402c50
CCoverPage::CCoverPage() : CPropertyPage(CCoverPage::IDD)
{
    m_psp.pszTitle = NULL;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= PSP_USEHICON;
    // m_bitmap is not initialised (see R-OBS-22). The destructor deletes it anyway; safe only because
    // the cover is the start page, so its window, and OnInitDialog, always exist.
    m_psp.hIcon = AfxGetApp()->LoadIcon(0x80);
}

// Destructor: frees the picture.
// 0x00402d10
CCoverPage::~CCoverPage()
{
    delete m_bitmap;
}

// No controls to exchange.
// 0x00402dc0
void CCoverPage::DoDataExchange(CDataExchange* pDX)
{
}

// Returns the message table.
// 0x00402de0
const AFX_MSGMAP* CCoverPage::GetMessageMap() const
{
    return &CCoverPage::messageMap;
}

// Page start-up: loads the cover picture and realises its palette once.
// 0x00402df0
BOOL CCoverPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_bitmap = new CPaletteBitmap(0x88);
    CDC* pDC = GetDC();
    CPalette* pOld = pDC->SelectPalette(m_bitmap->m_palette, TRUE);
    pDC->RealizePalette();
    pDC->SelectPalette(pOld, TRUE);
    pDC->RealizePalette();
    ReleaseDC(pDC);
    return TRUE;
}

// WM_PAINT: copies the picture to (7, 7) using its palette (the same code as CAlertDlg::OnPaint,
// including the NULL test that comes too late).
// 0x00402ed0
void CCoverPage::OnPaint()
{
    CPaintDC dc(this);
    CPaletteBitmap* bitmap = m_bitmap;
    int height = bitmap->m_height;
    LONG width = bitmap->m_width;
    CDC memDC;

    CPalette* pOld = dc.SelectPalette(bitmap->m_palette, TRUE);
    ::RealizePalette(dc.m_hDC);
    memDC.Attach(::CreateCompatibleDC(dc.m_hDC));

    HGDIOBJ hBitmap = NULL;
    if (bitmap != NULL)
        hBitmap = bitmap->m_bitmap.m_hObject;
    CGdiObject* pOldBitmap = CDC::SelectGdiObject(memDC.m_hDC, hBitmap);

    ::BitBlt(dc.m_hDC, 7, 7, width, height, memDC.m_hDC, 0, 0, SRCCOPY);

    hBitmap = NULL;
    if (pOldBitmap != NULL)
        hBitmap = pOldBitmap->m_hObject;
    CDC::SelectGdiObject(memDC.m_hDC, hBitmap);

    dc.SelectPalette(pOld, TRUE);
    ::RealizePalette(dc.m_hDC);
}
