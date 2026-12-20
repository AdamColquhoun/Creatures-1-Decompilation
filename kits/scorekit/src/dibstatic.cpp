// ---- Overview (plain English) ----
// A picture control: a child window showing a 256-colour bitmap. When the window is created it loads the
// .bmp (or makes a blank bitmap from a colour table), builds a matching palette, and moves the pixels into
// a Windows DIB section, so the program can keep drawing into the CDIB's pixels (sprites, digits) and
// then call Draw to copy the changed picture to the screen. Score Kit uses it for the cover picture, the
// score boards, the clock and the bar graph.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) bitmap control CDIBStatic (reconstruction; tick 9 scaffold: every hooked member
// starts as the placeholder body, the reference bodies are in refs/dibstatic/ref.cpp). Class declaration: src/dibstatic.h.
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00403a50 _GetBaseClass and 0x00403a90 _GetBaseMessageMap (the static functions below),
// 0x00403a60 / 0x00403a70 the AFX_CLASSINIT initializer (static object 0x0040c658), 0x00403b50 the scalar deleting destructor,
// 0x004043d0 the vcall thunk {+0xc0} the WM_CREATE entry points at (&CDIBStatic::OnCreate of a virtual function), the EH funclets
// 0x00403a42 (CreateObject: CObject::operator delete 0x00401320), 0x00403b2b / 0x00403b36 / 0x00403b48 (constructor: ~CString,
// ~CWnd, ~CStatic), 0x00403bc5 / 0x00403bda (destructor: ~CString m_fileName, ~CStatic), 0x00403e99 / 0x00404246 / 0x004043c2 (the
// local CClientDCs of OnQueryNewPalette / MakeBitmap / Draw), 0x00404021 / 0x00404258 (LoadDIB / MakeBitmap: operator delete of a
// failed new). The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnEraseBkgnd = Default().
#include <windows.h>
#include <string.h>
#include "dibstatic.h"
#include "dib.h"
#include "dibpal.h"

// RE_CLASS(CDIBStatic)
// RE_HOOK(CreateObject, 0x004039e0)
// RE_HOOK(GetRuntimeClass, 0x00403a80)
// RE_HOOK(GetMessageMap, 0x00403aa0)
// RE_HOOK(CDIBStatic, 0x00403ab0)
// RE_HOOK(~CDIBStatic, 0x00403b70)
// RE_HOOK(OnCreate, 0x00403bf0)
// RE_HOOK(OnDestroy, 0x00403d70)
// RE_HOOK(OnPaletteChanged, 0x00403de0)
// RE_HOOK(OnQueryNewPalette, 0x00403e10)
// RE_HOOK(OnPaint, 0x00403eb0)
// RE_HOOK(OnEraseBkgnd, 0x00403ed0)
// RE_HOOK(Create, 0x00403ee0)
// RE_HOOK(LoadDIB, 0x00403f20)
// RE_HOOK(CreateDIB, 0x00404030)
// RE_HOOK(MakeBitmap, 0x00404080)
// RE_HOOK(Draw, 0x00404270)

// MFC run-time type info: the base class of CDIBStatic is CStatic.
static CRuntimeClass* __stdcall CDIBStatic_GetBaseClass()  // 0x00403a50
{
    return RUNTIME_CLASS(CStatic);
}

const CRuntimeClass CDIBStatic::classCDIBStatic = {
    "CDIBStatic", sizeof(CDIBStatic), 0xFFFF, &CDIBStatic::CreateObject, &CDIBStatic_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBStatic(RUNTIME_CLASS(CDIBStatic));  // 0x0040c658

// MFC message routing: unhandled messages go to CStatic's (that is, CWnd's) table.
static const AFX_MSGMAP* __stdcall CDIBStatic_GetBaseMessageMap()  // 0x00403a90
{
    return &CStatic::messageMap;  // MFC40 data ordinal 3762 (CStatic has no map of its own: CWnd::messageMap)
}

// 0x0040a758: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_PAINT, ON_WM_ERASEBKGND
// Window messages handled by the picture control.
static const AFX_MSGMAP_ENTRY CDIBStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDIBStatic::OnCreate},  // vcall thunk 0x004043d0
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnDestroy},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDIBStatic::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDIBStatic::OnQueryNewPalette},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnPaint},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CDIBStatic::OnEraseBkgnd},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDIBStatic::messageMap = {&CDIBStatic_GetBaseMessageMap, CDIBStatic_messageEntries};

// MFC factory: a new, empty picture control.
// 0x004039e0
CObject* __stdcall CDIBStatic::CreateObject()
{
    return new CDIBStatic;
}

// Returns the class descriptor above.
// 0x00403a80
CRuntimeClass* CDIBStatic::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBStatic::classCDIBStatic;
}

// Returns the message table above.
// 0x00403aa0
const AFX_MSGMAP* CDIBStatic::GetMessageMap() const
{
    return &CDIBStatic::messageMap;
}

// Constructor: no file, bitmap, palette or DIB section yet. m_pColors, m_style, m_x and m_y are set
// later by Create / OnCreate.
// 0x00403ab0
CDIBStatic::CDIBStatic()
{
    m_fileName.Empty();
    m_pDIB = NULL;
    m_pPal = NULL;
    m_pBMI = NULL;
    m_hBitmap = NULL;
}

// Destructor: clears the file name (the bitmap objects are freed in OnDestroy).
// 0x00403b70
CDIBStatic::~CDIBStatic()
{
    // vtable store (CDIBStatic_vftable 0x0040a800), SEH frame, ~CString m_fileName
    // (_dtor_fileName 0x00403bc5) and ~CStatic (_dtor_CStatic 0x00403bda) are
    // compiler-generated; m_fileName is at this+0x40, Empty() is 0x0040963a.
    m_fileName.Empty();
}

// WM_CREATE: loads the picture; then, with style bit 0, centres it in the control (m_x, m_y = the
// offset), and with style bit 1 resizes the control, and its parent, so the client area fits the picture
// exactly. Returns -1 (window creation fails) if the picture cannot be loaded.
// 0x00403bf0
int CDIBStatic::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if ((int)Default() == -1) {
        return -1;
    }
    if (!LoadDIB()) {
        return -1;
    }

    if (m_style & 1) {
        RECT rc;
        ::GetClientRect(m_hWnd, &rc);
        int cx = rc.right - rc.left;
        int cy = rc.bottom - rc.top;
        BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
        if (bi->biWidth < cx) {
            m_x = (cx - bi->biWidth) >> 1;
        } else {
            m_x = 0;
        }
        if (bi->biHeight < cy) {
            m_y = (cy - bi->biHeight) >> 1;
        } else {
            m_y = 0;
        }
    } else {
        m_y = 0;
        m_x = 0;
    }

    if (m_style & 2) {
        RECT rcWindow;
        RECT rcClient;
        ::GetWindowRect(m_hWnd, &rcWindow);
        ::GetClientRect(m_hWnd, &rcClient);
        // New window size = picture size + (window size - client size), i.e. the borders are kept.
        int cx = ((m_pDIB->m_pBMI->bmiHeader.biWidth - rcClient.right) - rcWindow.left) + rcClient.left + rcWindow.right;
        int cy = ((m_pDIB->m_pBMI->bmiHeader.biHeight - rcClient.bottom) - rcWindow.top) + rcClient.top + rcWindow.bottom;
        SetWindowPos(NULL, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER);

        CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));
        if (pParent != NULL) {
            ::GetWindowRect(pParent->m_hWnd, &rcWindow);
            ::GetClientRect(pParent->m_hWnd, &rcClient);
            pParent->SetWindowPos(NULL, 0, 0,
                                  ((cx - rcClient.right) - rcWindow.left) + rcClient.left + rcWindow.right,
                                  ((cy - rcClient.bottom) - rcWindow.top) + rcClient.top + rcWindow.bottom,
                                  SWP_NOMOVE | SWP_NOZORDER);
        }
    }
    return 0;
}

// WM_DESTROY: frees the DIB section, the bitmap, the palette and the colour-index header.
// 0x00403d70
void CDIBStatic::OnDestroy()
{
    if (m_hBitmap != NULL) {
        if (::DeleteObject(m_hBitmap)) {
            m_hBitmap = NULL;
        }
    }
    if (m_pDIB != NULL) {
        delete m_pDIB;
        m_pDIB = NULL;
    }
    if (m_pPal != NULL) {
        delete m_pPal;
        m_pPal = NULL;
    }
    // m_pBMI was allocated as a BYTE array but freed with plain delete (harmless for plain bytes).
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
    Default();
}

// WM_PALETTECHANGED: some window changed the system palette; re-realise ours unless the main window did it.
// It compares with the main window, not with this control, so when the kit's own main window realised
// a palette the pictures do not re-realise theirs.
// 0x00403de0
void CDIBStatic::OnPaletteChanged(CWnd* pFocusWnd)
{
    // AfxGetApp() == AfxGetModuleState() (Ordinal_1035)->m_pCurrentWinApp (+0x04)
    // ->m_pMainWnd (+0x20); GetSafeHwnd() inline: NULL -> 0, else m_hWnd (+0x20)
    if (pFocusWnd->m_hWnd != AfxGetApp()->m_pMainWnd->GetSafeHwnd()) {
        OnQueryNewPalette();
    }
}

// WM_QUERYNEWPALETTE: selects and realises our palette in the control's DC; TRUE if colours changed.
// 0x00403e10
BOOL CDIBStatic::OnQueryNewPalette()
{
    if (m_pDIB == NULL || m_pPal == NULL)
        return FALSE;

    CClientDC dc(this);
    dc.SelectPalette(m_pPal, FALSE);
    if (dc.RealizePalette())
        return TRUE;
    return FALSE;
}

// WM_PAINT: default painting, then the picture drawn over it.
// 0x00403eb0
void CDIBStatic::OnPaint()
{
    Default();
    Draw(NULL, 0, 0);
}

// WM_ERASEBKGND: default background erase; TRUE = handled.
// 0x00403ed0
BOOL CDIBStatic::OnEraseBkgnd(CDC* pDC)
{
    Default();
    return TRUE;
}

// Creates the picture control: remembers the file name (NULL or "" = a blank bitmap in the colours of
// pColors), the style bits and the colour table, then creates the child window (which runs OnCreate,
// where the picture is actually loaded).
// 0x00403ee0
BOOL CDIBStatic::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors)
{
    m_fileName = fileName;
    m_style = style;
    m_pColors = pColors;
    return CStatic::Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP, rect, pParentWnd, nID);
}

// Makes a fresh CDIB from the file (or blank from the colour table) and turns it into a DIB section.
// Returns FALSE, with no bitmap left, if any step fails.
// 0x00403f20
BOOL CDIBStatic::LoadDIB()
{
    if (m_pDIB != NULL) {
        delete m_pDIB;
        m_pDIB = NULL;
    }
    m_pDIB = new CDIB;
    if (m_pDIB != NULL) {
        if (m_fileName.IsEmpty()) {
            if (!CreateDIB()) {
                if (m_pDIB != NULL) {
                    delete m_pDIB;
                }
                m_pDIB = NULL;
                return FALSE;
            }
        } else {
            if (!m_pDIB->Load(m_fileName)) {
                if (m_pDIB != NULL) {
                    delete m_pDIB;
                }
                m_pDIB = NULL;
                return FALSE;
            }
        }
        if (MakeBitmap()) {
            return TRUE;
        }
        if (m_pDIB != NULL) {
            delete m_pDIB;
        }
        m_pDIB = NULL;
    }
    return FALSE;
}

// A blank bitmap the size of the control's client area, in the colours given to Create.
// 0x00404030
BOOL CDIBStatic::CreateDIB()
{
    if (m_pColors == NULL) {
        return FALSE;
    }
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    return m_pDIB->Create(rc.right - rc.left, rc.bottom - rc.top, m_pColors);
}

// Builds the palette and the DIB section for the CDIB and moves its pixels there. The DIB section's
// colour table holds palette indexes 0..255 (DIB_PAL_COLORS), so pixel n shows palette entry n; with
// the identity palette from CDIBPal this means the CDIB's colour n. Afterwards the CDIB's m_pBits points
// into the DIB section (not owned), so drawing into the CDIB draws into what Draw shows.
// 0x00404080
BOOL CDIBStatic::MakeBitmap()
{
    if (m_pDIB == NULL) {
        return FALSE;
    }
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
    m_pBMI = (BITMAPINFO*)new BYTE[sizeof(BITMAPINFOHEADER) + 256 * sizeof(WORD)];
    if (m_pBMI == NULL) {
        return FALSE;
    }

    // Copy the 40-byte info header (10 DWORDs).
    DWORD* pHdrDst = (DWORD*)m_pBMI;
    DWORD* pHdrSrc = (DWORD*)m_pDIB->m_pBMI;
    for (int n = 10; n != 0; n--) {
        *pHdrDst = *pHdrSrc;
        pHdrSrc++;
        pHdrDst++;
    }
    m_pBMI->bmiHeader.biClrUsed = 0;

    WORD* pIndex = (WORD*)m_pBMI->bmiColors;
    int i = 0;
    do {
        *pIndex = (WORD)i;
        pIndex++;
        i++;
    } while (i < 256);

    if (m_pPal != NULL) {
        delete m_pPal;
    }
    m_pPal = new CDIBPal;
    if (m_pPal == NULL) {
        return FALSE;
    }

    CClientDC dc(this);
    if (!m_pPal->Create(m_pDIB)) {
        if (m_pPal != NULL) {
            delete m_pPal;
        }
        m_pPal = NULL;
        return FALSE;
    }

    // REVIEW-BUG R-SCO-40: the old DIB section is deleted but m_hBitmap is not cleared, and the result of
    // CreateDIBSection is never checked. If it fails (out of memory, a huge bitmap), pBits stays NULL and
    // the copy below writes through a NULL pointer, crashing the kit.
    if (m_hBitmap != NULL) {
        ::DeleteObject(m_hBitmap);
    }
    CPalette* pOldPal = dc.SelectPalette(m_pPal, FALSE);
    dc.RealizePalette();
    void* pBits = NULL;
    m_hBitmap = ::CreateDIBSection(dc.m_hDC, m_pBMI, DIB_PAL_COLORS, &pBits, NULL, 0);
    dc.SelectPalette(pOldPal, FALSE);

    BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
    DWORD* pSrc = (DWORD*)m_pDIB->m_pBits;
    DWORD* pDst = (DWORD*)pBits;
    UINT size = (((UINT)bi->biWidth + 3) & 0xfffffffc) * bi->biHeight;
    for (UINT count = size >> 2; count != 0; count--) {
        *pDst = *pSrc;
        pSrc++;
        pDst++;
    }
    for (UINT tail = size & 3; tail != 0; tail--) {
        *(BYTE*)pDst = *(BYTE*)pSrc;
        pSrc = (DWORD*)((BYTE*)pSrc + 1);
        pDst = (DWORD*)((BYTE*)pDst + 1);
    }

    m_pDIB->FreeBits();
    m_pDIB->m_pBits = (BYTE*)pBits;
    m_pDIB->m_bMyBits = FALSE;
    return TRUE;
}

// Copies part of the picture to the screen: the area of pRect (the whole client area if NULL) that lies
// inside the picture, taken from the picture at offset (x, y) and drawn at (m_x, m_y) plus that area's
// position. The score page uses the offset to scroll its 700-pixel graph sideways.
// 0x00404270
void CDIBStatic::Draw(RECT* pRect, int x, int y)
{
    if (m_pDIB == NULL) {
        return;
    }

    CClientDC dc(this);

    RECT rcDraw, rcDIB, rc;
    if (pRect != NULL) {
        ::CopyRect(&rcDraw, pRect);
    } else {
        ::GetClientRect(m_hWnd, &rcDraw);
    }
    m_pDIB->GetRect(&rcDIB);
    ::IntersectRect(&rc, &rcDraw, &rcDIB);

    CPalette* pOldPal = NULL;
    if (m_pPal != NULL) {
        pOldPal = dc.SelectPalette(m_pPal, FALSE);
    }

    // A temporary memory DC holds the DIB section for the BitBlt copy.
    HDC hMemDC = ::CreateCompatibleDC(dc.m_hDC);
    HGDIOBJ hOld = ::SelectObject(hMemDC, m_hBitmap);
    ::BitBlt(dc.m_hDC, m_x + rc.left, m_y + rc.top, rc.right - rc.left, rc.bottom - rc.top,
             hMemDC, x + rc.left, y + rc.top, SRCCOPY);
    ::SelectObject(hMemDC, hOld);
    ::DeleteDC(hMemDC);

    if (pOldPal != NULL) {
        dc.SelectPalette(pOldPal, FALSE);
    }
}
