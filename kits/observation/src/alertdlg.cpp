// ---- Overview (plain English) ----
// CAlertDlg is the small always-on-top alert box the creature list shows: a text ("<name>" + the
// alert string) and a picture for the kind of alert (0 pregnancy: bitmap 0x93, 1 birth: 0x95,
// 2 near death: 0x94), painted with the picture's own palette.
// observation.exe (Creatures 1 applet "Observation Kit") alert box CAlertDlg (reconstruction; tick 7-9 scaffold (queue 8): every hooked
// member starts as the placeholder body, the reference bodies are in refs/dialogs/alertdlg_ref.cpp). Class declaration:
// src/alertdlg.h; its picture: src/palettebitmap.h (CPaletteBitmap, whose inline destructor the destructor expands).
// Its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x00404dd0
// _GetBaseMessageMap (the static function below), 0x00404cb0 the scalar deleting destructor, the EH funclets 0x00404c75 / 0x00404c80 /
// 0x00404c8b (constructor: ~CString m_unknown6C / m_text, CDialog::~CDialog) and 0x00404c9d (the by-value text's ~CString, every path),
// 0x00404d75 / 0x00404d7d / 0x00404d88 / 0x00404d9d (destructor: ~CBitmap 0x00402ae0 of the deleted bitmap's member, ~CString x2,
// CDialog::~CDialog), 0x00404e47 / 0x00404e7a / 0x00404f43 (OnInitDialog: the global operator delete of the new CPaletteBitmap block,
// one per branch), 0x0040504a / 0x0040505c (OnPaint: ~CDC of the memory DC, ~CPaintDC). The inline MFC used: CWnd::GetDC / ReleaseDC,
// CDC::RealizePalette / CreateCompatibleDC / SelectObject(CBitmap*) / BitBlt.
#include <windows.h>
#include "alertdlg.h"
#include "palettebitmap.h"

// RE_CLASS(CAlertDlg)
// RE_HOOK(CAlertDlg, 0x00404be0)
// RE_HOOK(~CAlertDlg, 0x00404cd0)
// RE_HOOK(DoDataExchange, 0x00404db0)
// RE_HOOK(GetMessageMap, 0x00404de0)
// RE_HOOK(OnInitDialog, 0x00404df0)
// RE_HOOK(OnPaint, 0x00404f50)

// MFC plumbing: the message map (WM_PAINT only).
static const AFX_MSGMAP* __stdcall CAlertDlg_GetBaseMessageMap()  // 0x00404dd0
{
    return &CDialog::messageMap;
}

// 0x00408a38: ON_WM_PAINT
static const AFX_MSGMAP_ENTRY CAlertDlg_messageEntries[] = {
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CAlertDlg::OnPaint},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CAlertDlg::messageMap = {&CAlertDlg_GetBaseMessageMap, CAlertDlg_messageEntries};

// Constructor: stores the text and the alert kind.
// 0x00404be0
CAlertDlg::CAlertDlg(CString text, int kind, CWnd* pParent) : CDialog(0x90, pParent)
{
    m_text = text;
    // REVIEW-QUIRK R-OBS-22: m_bitmap is not initialised here but always deleted by the destructor. Only
    // OnInitDialog sets it, so a box whose window could not be created (DoModal failing) would delete a
    // garbage pointer. In practice the dialog resource is always there.
    m_kind = kind;
}

// Destructor: frees the picture.
// 0x00404cd0
CAlertDlg::~CAlertDlg()
{
    delete m_bitmap;
}

// Moves the text into the dialog's static control.
// 0x00404db0
void CAlertDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Text(pDX, 0x3fa, m_text);
}

// Returns the message table.
// 0x00404de0
const AFX_MSGMAP* CAlertDlg::GetMessageMap() const
{
    return &CAlertDlg::messageMap;
}

// Box start-up: loads the picture for the alert kind, realises its palette once, and puts the box
// above all other windows.
// 0x00404df0
BOOL CAlertDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    if (m_kind == 0)
        m_bitmap = new CPaletteBitmap(0x93);
    else if (m_kind == 1)
        m_bitmap = new CPaletteBitmap(0x95);
    else
        m_bitmap = new CPaletteBitmap(0x94);

    CDC* pDC = GetDC();
    CPalette* pOld = pDC->SelectPalette(m_bitmap->m_palette, TRUE);
    pDC->RealizePalette();
    pDC->SelectPalette(pOld, TRUE);
    pDC->RealizePalette();
    ReleaseDC(pDC);

    SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    return TRUE;
}

// WM_PAINT: copies the picture to (7, 7) using its palette.
// 0x00404f50
void CAlertDlg::OnPaint()
{
    CPaintDC dc(this);
    CPaletteBitmap* bitmap = m_bitmap;
    int h = bitmap->m_height;
    int w = bitmap->m_width;
    CDC memDC;
    CPalette* pOld = dc.SelectPalette(bitmap->m_palette, TRUE);
    ::RealizePalette(dc.m_hDC);
    memDC.Attach(::CreateCompatibleDC(dc.m_hDC));
    HGDIOBJ hBitmap = NULL;
    // (This NULL test comes after bitmap was already used above, so it protects nothing.)
    if (bitmap != NULL)
        hBitmap = bitmap->m_bitmap.m_hObject;
    CGdiObject* pOldBitmap = CDC::SelectGdiObject(memDC.m_hDC, hBitmap);
    ::BitBlt(dc.m_hDC, 7, 7, w, h, memDC.m_hDC, 0, 0, SRCCOPY);
    HGDIOBJ hOldBitmap = NULL;
    if (pOldBitmap != NULL)
        hOldBitmap = pOldBitmap->m_hObject;
    CDC::SelectGdiObject(memDC.m_hDC, hOldBitmap);
    dc.SelectPalette(pOld, TRUE);
    ::RealizePalette(dc.m_hDC);
}
