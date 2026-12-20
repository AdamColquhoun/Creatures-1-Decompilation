// ---- Overview (plain English) ----
// The picture control used throughout the kit. Loading goes: Create (store settings, make window) ->
// OnCreate -> LoadDIB (read the .bmp, or CreateDIB for a blank one) -> MakeBitmap (build a palette and a
// DIB section, copy the pixels into it, and make the CDIB use the section's memory, so later drawing into
// the CDIB shows up in what is blitted to the screen). Draw copies a rectangle of the image to the window.
//
// Queue 7 batch (2026-12-05, claude-cli / sonnet): every hooked member installed and gated (ReAgent candidates; MakeBitmap is the refs/dibstatic/ref.cpp body).
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") bitmap control CDIBStatic (reconstruction; queue 7, tick 7). Class declaration:
// src/dibstatic.h. The 16 members shared with Funeral Kit / Injector are identical to Funeral Kit's 0x00404e00..0x00405690 instruction
// for instruction modulo addresses (BreedersKit.exe's Ghidra export checked against applets/funeralkit's); FillBackground 0x00405140 is
// NEW (CWindowDC + LTGRAY_BRUSH stock brush + FillRect; its fill rect's size is read from a RECT the original never writes).
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x004047c0 _GetBaseClass and 0x00404800 _GetBaseMessageMap (the static functions below),
// 0x004047d0 / 0x004047e0 the AFX_CLASSINIT initializer (static object 0x0041276c), 0x004048c0 the scalar deleting destructor,
// 0x00405250 the vcall thunk {+0xc0} the WM_CREATE entry points at (&CDIBStatic::OnCreate of a virtual function), the EH funclets
// 0x004047b2 (CreateObject: CObject::operator delete copy 0x00402250), 0x0040489b / 0x004048a6 / 0x004048b8 (constructor: ~CString,
// ~CWnd, ~CStatic), 0x00404935 / 0x0040494a (destructor: ~CString m_fileName, ~CStatic), 0x00404c09 / 0x00404fb6 / 0x00405132 (the
// local CClientDCs of OnQueryNewPalette / MakeBitmap / Draw), 0x00404d91 / 0x00404fc8 (LoadDIB / MakeBitmap: operator delete of a
// failed new), FillBackground's 0x00405217 (~CWindowDC) / 0x0040521f / 0x00405227 (the inline CBrush constructor's unwinds: ~CObject
// copy 0x00402230, ~CGdiObject copy 0x004052e0) / 0x00405239 (~CBrush copy 0x004053b0), and the inline CGdiObject / CBrush copies
// 0x00405260 (CGdiObject scalar deleting destructor), 0x004052e0 (~CGdiObject: DeleteObject), 0x00405340 (CBrush scalar deleting
// destructor), 0x004053b0 (~CBrush). The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint /
// OnEraseBkgnd = Default().
#include <windows.h>
#include <string.h>
#include "dibstatic.h"
#include "dib.h"
#include "dibpal.h"

// RE_CLASS(CDIBStatic)
// RE_HOOK(CreateObject, 0x00404750)
// RE_HOOK(GetRuntimeClass, 0x004047f0)
// RE_HOOK(GetMessageMap, 0x00404810)
// RE_HOOK(CDIBStatic, 0x00404820)
// RE_HOOK(~CDIBStatic, 0x004048e0)
// RE_HOOK(OnCreate, 0x00404960)
// RE_HOOK(OnDestroy, 0x00404ae0)
// RE_HOOK(OnPaletteChanged, 0x00404b50)
// RE_HOOK(OnQueryNewPalette, 0x00404b80)
// RE_HOOK(OnPaint, 0x00404c20)
// RE_HOOK(OnEraseBkgnd, 0x00404c40)
// RE_HOOK(Create, 0x00404c50)
// RE_HOOK(LoadDIB, 0x00404c90)
// RE_HOOK(CreateDIB, 0x00404da0)
// RE_HOOK(MakeBitmap, 0x00404df0)
// RE_HOOK(Draw, 0x00404fe0)
// RE_HOOK(FillBackground, 0x00405140)

// Runtime-type plumbing: the parent class is CStatic.
static CRuntimeClass* __stdcall CDIBStatic_GetBaseClass()  // 0x004047c0
{
    return RUNTIME_CLASS(CStatic);
}

const CRuntimeClass CDIBStatic::classCDIBStatic = {
    "CDIBStatic", sizeof(CDIBStatic), 0xFFFF, &CDIBStatic::CreateObject, &CDIBStatic_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBStatic(RUNTIME_CLASS(CDIBStatic));  // 0x0041276c

static const AFX_MSGMAP* __stdcall CDIBStatic_GetBaseMessageMap()  // 0x00404800
{
    return &CStatic::messageMap;  // MFC40 data ordinal 3762 (CStatic has no map of its own: CWnd::messageMap)
}

// message map 0x0040f5a0 (entries 0x0040f5a8): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_PAINT, ON_WM_ERASEBKGND
// The Windows messages handled here: create, destroy, two palette messages, paint, erase background.
static const AFX_MSGMAP_ENTRY CDIBStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDIBStatic::OnCreate},  // vcall thunk 0x00405250
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnDestroy},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDIBStatic::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDIBStatic::OnQueryNewPalette},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnPaint},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CDIBStatic::OnEraseBkgnd},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDIBStatic::messageMap = {&CDIBStatic_GetBaseMessageMap, CDIBStatic_messageEntries};

// Builds a new picture control (MFC dynamic creation).
// 0x00404750
CObject* __stdcall CDIBStatic::CreateObject()
{
    return new CDIBStatic;
}

// MFC boilerplate: runtime type record.
// 0x004047f0
CRuntimeClass* CDIBStatic::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBStatic::classCDIBStatic;
}

// MFC boilerplate: message routing table.
// 0x00404810
const AFX_MSGMAP* CDIBStatic::GetMessageMap() const
{
    return &CDIBStatic::messageMap;
}

// Constructor: no image, palette or bitmap yet (style, position and colour table are set by Create / OnCreate).
// 0x00404820
CDIBStatic::CDIBStatic()
{
    m_fileName.Empty();
    m_pDIB = NULL;
    m_pPal = NULL;
    m_pBMI = NULL;
    m_hBitmap = NULL;
}

// Destructor: just clears the file name (the GDI objects were freed in OnDestroy).
// 0x004048e0
CDIBStatic::~CDIBStatic()
{
    m_fileName.Empty();
}

// The window now exists: load the image, then optionally centre it in the control (style bit 0) and/or
// resize the control and its parent window to fit the image exactly (style bit 1).
// 0x00404960
int CDIBStatic::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1) {
        return -1;
    }
    if (!LoadDIB()) {
        return -1;
    }
    if ((m_style & 1) == 0) {
        m_y = 0;
        m_x = 0;
    } else {
        RECT rcClient;
        ::GetClientRect(m_hWnd, &rcClient);
        int biWidth = m_pDIB->m_pBMI->bmiHeader.biWidth;
        int biHeight = m_pDIB->m_pBMI->bmiHeader.biHeight;
        if (biWidth < rcClient.right - rcClient.left) {
            // ">> 1" halves: the margin left over, split equally on both sides.
            m_x = ((rcClient.right - rcClient.left) - biWidth) >> 1;
        } else {
            m_x = 0;
        }
        if (biHeight < rcClient.bottom - rcClient.top) {
            m_y = ((rcClient.bottom - rcClient.top) - biHeight) >> 1;
        } else {
            m_y = 0;
        }
    }
    if ((m_style & 2) != 0) {
        RECT rcWindow;
        RECT rcClient;
        ::GetWindowRect(m_hWnd, &rcWindow);
        ::GetClientRect(m_hWnd, &rcClient);
        // New outer size = image size + the border thickness (window size minus client size).
        int cx = ((m_pDIB->m_pBMI->bmiHeader.biWidth - rcClient.right) - rcWindow.left)
                 + rcClient.left + rcWindow.right;
        int cy = ((m_pDIB->m_pBMI->bmiHeader.biHeight - rcClient.bottom) - rcWindow.top)
                 + rcClient.top + rcWindow.bottom;
        SetWindowPos(NULL, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER);
        CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));
        if (pParent != NULL) {
            ::GetWindowRect(pParent->m_hWnd, &rcWindow);
            ::GetClientRect(pParent->m_hWnd, &rcClient);
            pParent->SetWindowPos(NULL, 0, 0,
                                  cx + ((rcClient.left - rcClient.right) - rcWindow.left) + rcWindow.right,
                                  ((rcClient.top - rcClient.bottom) - rcWindow.top) + rcWindow.bottom + cy,
                                  SWP_NOMOVE | SWP_NOZORDER);
        }
    }
    return 0;
}

// Window going away: free the DIB section, the image, the palette and the header block.
// 0x00404ae0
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
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
    CWnd::Default();
}

// Some window changed the screen palette: unless it was our main window, re-apply our palette.
// 0x00404b50
void CDIBStatic::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd->m_hWnd != AfxGetApp()->m_pMainWnd->GetSafeHwnd())
    {
        OnQueryNewPalette();
    }
}

// Selects and realises our palette on the screen. TRUE if any colours changed.
// 0x00404b80
BOOL CDIBStatic::OnQueryNewPalette()
{
    if (m_pDIB == NULL || m_pPal == NULL)
        return FALSE;

    CClientDC dc(this);
    dc.SelectPalette(m_pPal, FALSE);
    if (::RealizePalette(dc.m_hDC))
        return TRUE;
    return FALSE;
}

// Paint: let Windows do its default, then draw the whole image on top.
// 0x00404c20
void CDIBStatic::OnPaint()
{
    Default();
    Draw(NULL, 0, 0);
}

// Background erase: report "done" so Windows does not paint grey under the picture (avoids flicker).
// 0x00404c40
BOOL CDIBStatic::OnEraseBkgnd(CDC* pDC)
{
    Default();
    return TRUE;
}

// Stores the settings and creates the child window; loading the image happens in OnCreate.
// 0x00404c50
BOOL CDIBStatic::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors)
{
    m_fileName = fileName;
    m_style = style;
    m_pColors = pColors;
    return CStatic::Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP, rect, pParentWnd, nID);
}

// Makes a new CDIB: loads it from m_fileName, or creates a blank one if no file name was given, then
// builds the palette and DIB section. On any failure the CDIB is deleted and FALSE returned.
// 0x00404c90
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

// Blank image the size of the control, using the colour table passed to Create (fails without one).
// 0x00404da0
BOOL CDIBStatic::CreateDIB()
{
    if (m_pColors == NULL) {
        return FALSE;
    }
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    return m_pDIB->Create(rc.right - rc.left, rc.bottom - rc.top, m_pColors);
}

// Builds the screen-side copy of the image. The header copy uses DIB_PAL_COLORS: its colour table is
// 256 WORD indices 0..255 into the currently selected palette, so pixel value N means palette entry N.
// 0x00404df0
BOOL CDIBStatic::MakeBitmap()
{
    if (m_pDIB == NULL)
        return FALSE;
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
    // 40-byte header + 256 two-byte palette indices = 0x228 bytes.
    m_pBMI = (BITMAPINFO*)new BYTE[sizeof(BITMAPINFOHEADER) + 256 * sizeof(WORD)];
    if (m_pBMI == NULL)
        return FALSE;
    memcpy(m_pBMI, m_pDIB->m_pBMI, sizeof(BITMAPINFOHEADER));
    m_pBMI->bmiHeader.biClrUsed = 0;
    WORD* pIndex = (WORD*)m_pBMI->bmiColors;
    for (int i = 0; i < 256; i++)
        *pIndex++ = (WORD)i;
    if (m_pPal != NULL)
        delete m_pPal;
    m_pPal = new CDIBPal;
    if (m_pPal == NULL)
        return FALSE;
    CClientDC dc(this);
    if (!m_pPal->Create(m_pDIB)) {
        delete m_pPal;
        m_pPal = NULL;
        return FALSE;
    }
    if (m_hBitmap != NULL)
        ::DeleteObject(m_hBitmap);
    CPalette* pOldPal = dc.SelectPalette(m_pPal, FALSE);
    dc.RealizePalette();
    void* pBits = NULL;
    // REVIEW-BUG R-BRK-11: neither the returned handle nor pBits is checked. If CreateDIBSection fails
    // (out of GDI memory, odd bitmap header), pBits stays NULL and the memcpy below writes to address 0,
    // crashing the kit; the function would also return TRUE with no bitmap.
    m_hBitmap = ::CreateDIBSection(dc.m_hDC, m_pBMI, DIB_PAL_COLORS, &pBits, NULL, 0);
    dc.SelectPalette(pOldPal, FALSE);
    BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
    // Each pixel row of an 8-bit DIB is padded to a multiple of 4 bytes: "(w + 3) & ~3" rounds up.
    memcpy(pBits, m_pDIB->m_pBits, ((bi->biWidth + 3) & ~3) * bi->biHeight);
    m_pDIB->FreeBits();
    m_pDIB->m_pBits = (BYTE*)pBits;
    // From now on the CDIB draws into the DIB section's memory, which it must not free itself.
    m_pDIB->m_bMyBits = FALSE;
    return TRUE;
}

// Copies part of the image to the screen: the part of pRect (or the whole control) that overlaps the
// image, read from (x, y) further into the image, written at the image's on-screen position (m_x, m_y).
// 0x00404fe0
void CDIBStatic::Draw(RECT* pRect, int x, int y)
{
    if (m_pDIB == NULL) {
        return;
    }
    CClientDC dc(this);
    RECT rcDraw;
    RECT rcDIB;
    RECT rc;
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

// Meant to paint the control's area light grey. Because of the original bug noted inside, it fills an
// empty rectangle and so draws nothing.
// 0x00405140
void CDIBStatic::FillBackground()
{
    if (m_pDIB != NULL) {
        CBrush brush;
        CWindowDC dc(this);
        RECT rect;
        // ORIGINAL BUG: the fill size is computed from a second RECT (ebp-0x24) the original never writes; GetWindowRect fills
        // `rect` and its result is then discarded by SetRect. Modelled with zeros (what the emulator's fresh stack holds).
        RECT unset = {0, 0, 0, 0};
        ::GetWindowRect(m_hWnd, &rect);
        ::SetRect(&rect, 0, 0, unset.right - unset.left, unset.bottom - unset.top);
        brush.m_hObject = (HGDIOBJ)::GetStockObject(LTGRAY_BRUSH);
        dc.FillRect(&rect, &brush);
        // (Deleting a stock brush is harmless: Windows ignores it.)
        brush.DeleteObject();
    }
}
