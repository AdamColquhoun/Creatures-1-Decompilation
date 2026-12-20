// ---- Overview (plain English) ----
// The picture control (see dibstatic.h). On creation it loads its picture (from a file, or a blank one
// of the window's size), optionally centres it in the window (style bit 1) or resizes the window and
// its parent to fit it (style bit 2), builds the palette and moves the pixels into a DIB section.
// Draw copies a rectangle of the picture to the screen; the palette messages keep its colours right.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") bitmap control CDIBStatic (reconstruction; queue 10, queue group 10 prep
// 2026-12-12). Class declaration: src/dibstatic.h. Generated with refs/dibstatic/ref.cpp from one table by
// archive/match/gen_dibstatic_g10.py. Owner's Kit's 16 members (applets/ownerskit refs/dibstatic/ref.cpp, read-only, its FINAL version)
// and Breeder's Kit's FillBackground (applets/breederskit refs/dibstatic/ref.cpp, read-only; its comment addresses re-keyed) copied
// verbatim; every one identical (masked) to this program's bytes (archive/logs/verify-ported-g10.log). NEW (from the disassembly, same
// log section 3): SetPaletteEntry164 0x0040ac00.
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x0040a170 _GetBaseClass and 0x0040a1b0 _GetBaseMessageMap (the static functions below), the
// AFX_CLASSINIT initializer 0x0040a180 / 0x0040a190 (static object 0x00416980), 0x0040a270 the scalar deleting destructor, the
// vcall thunk 0x0040ac80 {+0xc0} the WM_CREATE entry points at (&CDIBStatic::OnCreate of a virtual function), the EH funclets of
// CreateObject 0x0040a162 (CObject::operator delete copy 0x004013b0), 0x0040a24b / 0x0040a256 / 0x0040a268 (constructor: ~CString,
// ~CWnd, ~CStatic), 0x0040a2e5 / 0x0040a2fa (destructor: ~CString m_fileName, ~CStatic), 0x0040a5b9 / 0x0040a966 / 0x0040aae2 (the
// local CClientDCs of OnQueryNewPalette / MakeBitmap / Draw), 0x0040a741 / 0x0040a978 (LoadDIB / MakeBitmap: operator delete of a
// failed new) and FillBackground's 0x0040abc7 (~CWindowDC), 0x0040abcf / 0x0040abd7 (the CBrush local's ~CObject / ~CGdiObject
// unwinds) and 0x0040abe9 (its ~CBrush), and the inline CBrush copies at this file's end: the scalar deleting destructor 0x0040ac90
// (vtable 0x00412e80 +0x04) and ~CBrush 0x0040ad00 (-> ~CGdiObject copy 0x00401460) with their funclets 0x0040acef / 0x0040ad47.
// The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnEraseBkgnd = Default().
#include <windows.h>
#include <string.h>
#include "dibstatic.h"
#include "dib.h"
#include "dibpal.h"

// RE_CLASS(CDIBStatic)
// RE_HOOK(CreateObject, 0x0040a100)
// RE_HOOK(GetRuntimeClass, 0x0040a1a0)
// RE_HOOK(GetMessageMap, 0x0040a1c0)
// RE_HOOK(CDIBStatic, 0x0040a1d0)
// RE_HOOK(~CDIBStatic, 0x0040a290)
// RE_HOOK(OnCreate, 0x0040a310)
// RE_HOOK(OnDestroy, 0x0040a490)
// RE_HOOK(OnPaletteChanged, 0x0040a500)
// RE_HOOK(OnQueryNewPalette, 0x0040a530)
// RE_HOOK(OnPaint, 0x0040a5d0)
// RE_HOOK(OnEraseBkgnd, 0x0040a5f0)
// RE_HOOK(Create, 0x0040a600)
// RE_HOOK(LoadDIB, 0x0040a640)
// RE_HOOK(CreateDIB, 0x0040a750)
// RE_HOOK(MakeBitmap, 0x0040a7a0)
// RE_HOOK(Draw, 0x0040a990)
// RE_HOOK(FillBackground, 0x0040aaf0)
// RE_HOOK(SetPaletteEntry164, 0x0040ac00)

static CRuntimeClass* __stdcall CDIBStatic_GetBaseClass()  // 0x0040a170
{
    return RUNTIME_CLASS(CStatic);
}

const CRuntimeClass CDIBStatic::classCDIBStatic = {
    "CDIBStatic", sizeof(CDIBStatic), 0xFFFF, &CDIBStatic::CreateObject, &CDIBStatic_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBStatic(RUNTIME_CLASS(CDIBStatic));  // 0x00416980

static const AFX_MSGMAP* __stdcall CDIBStatic_GetBaseMessageMap()  // 0x0040a1b0
{
    return &CStatic::messageMap;  // MFC40 data import (IAT 0x00417878; CStatic has no map of its own: CWnd::messageMap)
}

// message map 0x00412d08 (entries 0x00412d10): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_PAINT, ON_WM_ERASEBKGND
static const AFX_MSGMAP_ENTRY CDIBStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDIBStatic::OnCreate},  // vcall thunk 0x0040ac80
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnDestroy},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDIBStatic::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDIBStatic::OnQueryNewPalette},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnPaint},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CDIBStatic::OnEraseBkgnd},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDIBStatic::messageMap = {&CDIBStatic_GetBaseMessageMap, CDIBStatic_messageEntries};

// MFC plumbing: creates an object for the run-time class system.
// 0x0040a100
CObject* __stdcall CDIBStatic::CreateObject()
{
    return new CDIBStatic;
}

// MFC plumbing: run-time type information.
// 0x0040a1a0
CRuntimeClass* CDIBStatic::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBStatic::classCDIBStatic;
}

// MFC plumbing: this class's message table.
// 0x0040a1c0
const AFX_MSGMAP* CDIBStatic::GetMessageMap() const
{
    return &CDIBStatic::messageMap;
}

// Constructor: no picture, palette or bitmap yet.
// 0x0040a1d0
CDIBStatic::CDIBStatic()
{
    m_fileName.Empty();
    m_pDIB = NULL;
    m_pPal = NULL;
    m_pBMI = NULL;
    m_hBitmap = NULL;
}

// Destructor: members clean up after themselves (the resources were freed in OnDestroy).
// 0x0040a290
CDIBStatic::~CDIBStatic()
{
    m_fileName.Empty();
}

// WM_CREATE: loads the picture; style bit 1 centres it in the window, style bit 2 resizes this window
// (and its parent) so the picture fits exactly. A failed load fails the window creation.
// 0x0040a310
int CDIBStatic::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    RECT rcClient;
    RECT rcWindow;

    if (Default() == -1)
        return -1;

    if (!LoadDIB())
        return -1;

    if ((m_style & 1) == 0)
    {
        m_y = 0;
        m_x = 0;
    }
    else
    {
        ::GetClientRect(m_hWnd, &rcClient);
        int width = m_pDIB->m_pBMI->bmiHeader.biWidth;
        int height = m_pDIB->m_pBMI->bmiHeader.biHeight;
        if (width < rcClient.right - rcClient.left)
            m_x = ((rcClient.right - rcClient.left) - width) >> 1;
        else
            m_x = 0;
        if (height < rcClient.bottom - rcClient.top)
            m_y = ((rcClient.bottom - rcClient.top) - height) >> 1;
        else
            m_y = 0;
    }

    if ((m_style & 2) != 0)
    {
        ::GetWindowRect(m_hWnd, &rcWindow);
        ::GetClientRect(m_hWnd, &rcClient);
        int cx = ((m_pDIB->m_pBMI->bmiHeader.biWidth - rcClient.right) - rcWindow.left)
                 + rcClient.left + rcWindow.right;
        int cy = ((m_pDIB->m_pBMI->bmiHeader.biHeight - rcClient.bottom) - rcWindow.top)
                 + rcClient.top + rcWindow.bottom;
        SetWindowPos(NULL, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER);

        CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));
        if (pParent != NULL)
        {
            ::GetWindowRect(pParent->m_hWnd, &rcWindow);
            ::GetClientRect(pParent->m_hWnd, &rcClient);
            pParent->SetWindowPos(NULL, 0, 0,
                                  cx + (((rcClient.left - rcClient.right) - rcWindow.left) + rcWindow.right),
                                  (((rcClient.top - rcClient.bottom) - rcWindow.top) + rcWindow.bottom) + cy,
                                  SWP_NOMOVE | SWP_NOZORDER);
        }
    }
    return 0;
}

// WM_DESTROY: frees the picture, the palette and the Windows bitmap.
// 0x0040a490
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
        ::operator delete(m_pBMI);
        m_pBMI = NULL;
    }
    CWnd::Default();
}

// Another window changed the system palette: re-apply ours (unless we caused it).
// 0x0040a500
void CDIBStatic::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd->m_hWnd != AfxGetApp()->m_pMainWnd->GetSafeHwnd())
        OnQueryNewPalette();
}

// Selects and realises our palette; repaints if any colours changed.
// 0x0040a530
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

// WM_PAINT: copies the whole picture to the screen.
// 0x0040a5d0
void CDIBStatic::OnPaint()
{
    Default();
    Draw(NULL, 0, 0);
}

// WM_ERASEBKGND: does nothing (the picture covers the window), which avoids flicker.
// 0x0040a5f0
BOOL CDIBStatic::OnEraseBkgnd(CDC* pDC)
{
    CStatic::OnEraseBkgnd(pDC);
    return TRUE;
}

// Remembers the file name, colours and style, then creates the window (which loads the picture).
// 0x0040a600
BOOL CDIBStatic::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors)
{
    m_fileName = fileName;
    m_style = style;
    m_pColors = pColors;
    return CStatic::Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP, rect, pParentWnd, nID);
}

// Loads the picture from m_fileName, or creates a blank one of the window's size when there is no
// file name, then builds the palette and the bitmap.
// 0x0040a640
BOOL CDIBStatic::LoadDIB()
{
    // m_pDIB is at +0x48, m_fileName (CString) at +0x40
    if (m_pDIB != NULL) {
        delete m_pDIB;
        m_pDIB = NULL;
    }
    m_pDIB = new CDIB;
    if (m_pDIB != NULL) {
        if (m_fileName.IsEmpty()) {
            if (CreateDIB()) {
                goto makeBitmap;
            }
            if (m_pDIB != NULL) {
                delete m_pDIB;
            }
            m_pDIB = NULL;
        } else {
            if (m_pDIB->Load(m_fileName)) {
makeBitmap:
                if (MakeBitmap()) {
                    return TRUE;
                }
                if (m_pDIB != NULL) {
                    delete m_pDIB;
                }
                m_pDIB = NULL;
            } else {
                if (m_pDIB != NULL) {
                    delete m_pDIB;
                }
                m_pDIB = NULL;
            }
        }
    }
    return FALSE;
}

// Creates a blank picture of the window's client size in the given colours.
// 0x0040a750
BOOL CDIBStatic::CreateDIB()
{
    if (m_pColors == NULL)
        return FALSE;
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    return m_pDIB->Create(rc.right - rc.left, rc.bottom - rc.top, m_pColors);
}

// Builds the palette from the picture's colours and a DIB section (a Windows bitmap whose pixels the
// program can write directly); the picture's pixels are copied into it and the picture then uses the
// DIB section's pixels instead of its own block.
// 0x0040a7a0
BOOL CDIBStatic::MakeBitmap()
{
    if (m_pDIB == NULL)
        return FALSE;

    if (m_pBMI != NULL) {
        delete[] (BYTE*)m_pBMI;
        m_pBMI = NULL;
    }

    m_pBMI = (BITMAPINFO*)new BYTE[sizeof(BITMAPINFOHEADER) + 256 * sizeof(WORD)];
    if (m_pBMI == NULL)
        return FALSE;

    memcpy(m_pBMI, m_pDIB->m_pBMI, sizeof(BITMAPINFOHEADER));
    m_pBMI->bmiHeader.biClrUsed = 0;

    WORD* pIndices = (WORD*)m_pBMI->bmiColors;
    for (int i = 0; i < 256; i++)
        pIndices[i] = (WORD)i;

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
    m_hBitmap = ::CreateDIBSection(dc.m_hDC, m_pBMI, DIB_PAL_COLORS, &pBits, NULL, 0);

    dc.SelectPalette(pOldPal, FALSE);

    BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
    UINT size = (((UINT)bi->biWidth + 3U) & ~3U) * (UINT)bi->biHeight;
    // REVIEW-BUG R-HLT-12: CreateDIBSection's result is not checked. If Windows cannot create the bitmap
    // (out of memory / GDI resources) pBits stays NULL and this copy writes through a NULL pointer, and the
    // picture is then left with NULL pixels, which every drawing routine dereferences.
    memcpy(pBits, m_pDIB->m_pBits, size);

    m_pDIB->FreeBits();
    m_pDIB->m_pBits = (BYTE*)pBits;
    m_pDIB->m_bMyBits = FALSE;

    return TRUE;
}

// Copies a rectangle of the picture (clipped to the picture) to the screen, offset by x, y in the
// picture, through a temporary memory DC.
// 0x0040a990
void CDIBStatic::Draw(RECT* pRect, int x, int y)
{
    if (m_pDIB == NULL)
        return;

    CClientDC dc(this);
    RECT rcDraw, rcDIB, rc;

    if (pRect == NULL)
        ::GetClientRect(m_hWnd, &rcDraw);
    else
        ::CopyRect(&rcDraw, pRect);

    m_pDIB->GetRect(&rcDIB);
    ::IntersectRect(&rc, &rcDraw, &rcDIB);

    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    int srcX = x + rc.left;
    int destX = m_x;
    int srcY = y + rc.top;
    int destY = m_y + rc.top;

    CPalette* pOldPal = NULL;
    if (m_pPal != NULL)
        pOldPal = dc.SelectPalette(m_pPal, FALSE);

    HDC hMemDC = ::CreateCompatibleDC(dc.m_hDC);
    HGDIOBJ hOld = ::SelectObject(hMemDC, m_hBitmap);
    ::BitBlt(dc.m_hDC, destX + rc.left, destY, width, height, hMemDC, srcX, srcY, SRCCOPY);
    ::SelectObject(hMemDC, hOld);
    ::DeleteDC(hMemDC);

    if (pOldPal != NULL)
        dc.SelectPalette(pOldPal, FALSE);
}

// Fills the control with light grey. Dead code: nothing calls it. (See the ORIGINAL BUG note: the
// size it uses is never set.)
// 0x0040aaf0
void CDIBStatic::FillBackground()
{
    if (m_pDIB != NULL) {
        CBrush brush;
        CWindowDC dc(this);
        RECT rect;
        RECT unset;   // ORIGINAL BUG: never written, read uninitialised by the SetRect arguments below
        ::GetWindowRect(m_hWnd, &rect);
        ::SetRect(&rect, 0, 0, unset.right - unset.left, unset.bottom - unset.top);
        brush.m_hObject = (HGDIOBJ)::GetStockObject(LTGRAY_BRUSH);
        ::FillRect(dc.m_hDC, &rect, (HBRUSH)brush.m_hObject);
        brush.DeleteObject();
    }
}

// Changes palette colour 164. Not called by the Health Kit (dead code).
// 0x0040ac00
void CDIBStatic::SetPaletteEntry164(BYTE red, BYTE green, BYTE blue)
{
    CDC* pDC = CDC::FromHandle(::GetWindowDC(m_hWnd));
    PALETTEENTRY pe;
    pe.peRed = red;
    pe.peGreen = green;
    pe.peBlue = blue;
    pe.peFlags = PC_NOCOLLAPSE;
    m_pPal->SetEntry164(&pe);
    CPalette* pOldPal = pDC->SelectPalette(m_pPal, FALSE);
    pDC->SelectPalette(pOldPal, FALSE);
    pDC->RealizePalette();
    ::ReleaseDC(m_hWnd, pDC->m_hDC);
}
