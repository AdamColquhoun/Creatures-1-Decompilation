// ---- Overview (plain English) ----
// The picture control's code (see dibstatic.h). On creation it loads the bitmap, builds a palette
// and a DIB section, moves the pixels into the section, and optionally centres the picture or
// resizes itself (and its parent) to fit. Painting copies the section to the screen with the
// palette selected; the palette messages keep colours right on 256-colour displays.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") bitmap control CDIBStatic (reconstruction; queue 7, ticks 6-7 prep 2026-12-06).
// Class declaration: src/dibstatic.h. The 16 members are Breeder's Kit's (= Funeral Kit's / Injector's) byte for byte modulo addresses.
// Ported from applets/breederskit refs/dibstatic/ref.cpp (read-only, its FINAL version), every address re-keyed by
// archive/match/rekey_g6_7.py (checked: archive/logs/verify-ported-g6.log; the 16 members, Breeder's Kit's 0x00404750..0x0040513f,
// byte-identical modulo relocations / call targets). Breeder's Kit's FillBackground (0x00405140, absent here), its funclets
// and the CBrush / CGdiObject copies after it were dropped together with their prose.
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x0040a650 _GetBaseClass and 0x0040a690 _GetBaseMessageMap (the static functions below), the
// AFX_CLASSINIT initializer 0x0040a660 / 0x0040a670 (static object 0x0041291c), 0x0040a750 the scalar deleting destructor, the
// vcall thunk 0x0040afd0 {+0xc0} the WM_CREATE entry points at (&CDIBStatic::OnCreate of a virtual function), the EH funclets of
// CreateObject 0x0040a642 (CObject::operator delete copy 0x004022a0), 0x0040a72b / 0x0040a736 / 0x0040a748 (constructor: ~CString,
// ~CWnd, ~CStatic), 0x0040a7c5 / 0x0040a7da (destructor: ~CString m_fileName, ~CStatic), 0x0040aa99 / 0x0040ae46 / 0x0040afc2 (the
// local CClientDCs of OnQueryNewPalette / MakeBitmap / Draw) and 0x0040ac21 / 0x0040ae58 (LoadDIB / MakeBitmap: operator delete of a
// failed new). The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnEraseBkgnd = Default().
#include <windows.h>
#include <string.h>
#include "dibstatic.h"
#include "dib.h"
#include "dibpal.h"

// RE_CLASS(CDIBStatic)
// RE_HOOK(CreateObject, 0x0040a5e0)
// RE_HOOK(GetRuntimeClass, 0x0040a680)
// RE_HOOK(GetMessageMap, 0x0040a6a0)
// RE_HOOK(CDIBStatic, 0x0040a6b0)
// RE_HOOK(~CDIBStatic, 0x0040a770)
// RE_HOOK(OnCreate, 0x0040a7f0)
// RE_HOOK(OnDestroy, 0x0040a970)
// RE_HOOK(OnPaletteChanged, 0x0040a9e0)
// RE_HOOK(OnQueryNewPalette, 0x0040aa10)
// RE_HOOK(OnPaint, 0x0040aab0)
// RE_HOOK(OnEraseBkgnd, 0x0040aad0)
// RE_HOOK(Create, 0x0040aae0)
// RE_HOOK(LoadDIB, 0x0040ab20)
// RE_HOOK(CreateDIB, 0x0040ac30)
// RE_HOOK(MakeBitmap, 0x0040ac80)
// RE_HOOK(Draw, 0x0040ae70)

// MFC helper: tells the runtime-class system that CDIBStatic derives from CStatic.
static CRuntimeClass* __stdcall CDIBStatic_GetBaseClass()  // 0x0040a650
{
    return RUNTIME_CLASS(CStatic);
}

const CRuntimeClass CDIBStatic::classCDIBStatic = {
    "CDIBStatic", sizeof(CDIBStatic), 0xFFFF, &CDIBStatic::CreateObject, &CDIBStatic_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBStatic(RUNTIME_CLASS(CDIBStatic));  // 0x0041291c

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall CDIBStatic_GetBaseMessageMap()  // 0x0040a690
{
    return &CStatic::messageMap;  // MFC40 data ordinal 3762 (CStatic has no map of its own: CWnd::messageMap)
}

// Which Windows messages the control handles.
// message map 0x0040f1f0 (entries 0x0040f1f8): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_PAINT, ON_WM_ERASEBKGND
static const AFX_MSGMAP_ENTRY CDIBStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDIBStatic::OnCreate},  // vcall thunk 0x0040afd0
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnDestroy},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDIBStatic::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDIBStatic::OnQueryNewPalette},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnPaint},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CDIBStatic::OnEraseBkgnd},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDIBStatic::messageMap = {&CDIBStatic_GetBaseMessageMap, CDIBStatic_messageEntries};

// MFC factory function (the class is DYNCREATE).
// 0x0040a5e0
CObject* __stdcall CDIBStatic::CreateObject()
{
    return new CDIBStatic;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x0040a680
CRuntimeClass* CDIBStatic::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBStatic::classCDIBStatic;
}

// MFC boilerplate: returns this class's message map.
// 0x0040a6a0
const AFX_MSGMAP* CDIBStatic::GetMessageMap() const
{
    return &CDIBStatic::messageMap;
}

// Empty control: no picture yet.
// 0x0040a6b0
CDIBStatic::CDIBStatic()
{
    m_fileName.Empty();
    m_pDIB = NULL;
    m_pPal = NULL;
    m_pBMI = NULL;
    m_hBitmap = NULL;
}

// Clears the file name (the rest is freed in OnDestroy).
// 0x0040a770
CDIBStatic::~CDIBStatic()
{
    m_fileName.Empty();
}

// WM_CREATE: loads the picture, then works out where to draw it: centred (style bit 0) or at the
// top-left; with style bit 1 the control and its parent window are resized to fit the picture.
// 0x0040a7f0
int CDIBStatic::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1)
        return -1;

    if (!LoadDIB())
        return -1;

    if ((m_style & 1) == 0) {
        m_y = 0;
        m_x = 0;
    } else {
        RECT rcClient;
        ::GetClientRect(m_hWnd, &rcClient);
        int width = m_pDIB->m_pBMI->bmiHeader.biWidth;
        int height = m_pDIB->m_pBMI->bmiHeader.biHeight;
        if (width < rcClient.right - rcClient.left)
            // Half the spare space on each side (>> 1 = divide by 2).
            m_x = ((rcClient.right - rcClient.left) - width) >> 1;
        else
            m_x = 0;
        if (height < rcClient.bottom - rcClient.top)
            m_y = ((rcClient.bottom - rcClient.top) - height) >> 1;
        else
            m_y = 0;
    }

    if ((m_style & 2) != 0) {
        RECT rcWindow;
        RECT rcClient;
        ::GetWindowRect(m_hWnd, &rcWindow);
        ::GetClientRect(m_hWnd, &rcClient);
        // New outer size = picture size + this window's border (outer size minus inner size).
        int cx = ((m_pDIB->m_pBMI->bmiHeader.biWidth - rcClient.right) - rcWindow.left) + rcClient.left + rcWindow.right;
        int cy = ((m_pDIB->m_pBMI->bmiHeader.biHeight - rcClient.bottom) - rcWindow.top) + rcClient.top + rcWindow.bottom;
        SetWindowPos(NULL, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER);

        CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));
        if (pParent != NULL) {
            ::GetWindowRect(pParent->m_hWnd, &rcWindow);
            ::GetClientRect(pParent->m_hWnd, &rcClient);
            // The parent grows by the same rule: its border plus the control's new outer size.
            pParent->SetWindowPos(NULL, 0, 0,
                                  cx + ((rcClient.left - rcClient.right) - rcWindow.left) + rcWindow.right,
                                  ((rcClient.top - rcClient.bottom) - rcWindow.top) + rcWindow.bottom + cy,
                                  SWP_NOMOVE | SWP_NOZORDER);
        }
    }
    return 0;
}

// WM_DESTROY: frees the DIB section, the bitmap object, the palette and the header block.
// 0x0040a970
void CDIBStatic::OnDestroy()
{
    if (m_hBitmap != NULL) {
        if (::DeleteObject(m_hBitmap)) {
            m_hBitmap = NULL;
        }
    }
    if (m_pDIB != NULL) {
        // A call through the virtual destructor (vtable slot 1) with "delete" = 1, i.e. delete m_pDIB.
        ((void (__thiscall*)(CDIB*, int))(*(void***)m_pDIB)[1])(m_pDIB, 1);
        m_pDIB = NULL;
    }
    if (m_pPal != NULL) {
        ((void (__thiscall*)(CDIBPal*, int))(*(void***)m_pPal)[1])(m_pPal, 1);
        m_pPal = NULL;
    }
    if (m_pBMI != NULL) {
        operator delete(m_pBMI);
        m_pBMI = NULL;
    }
    Default();
}

// Another window changed the palette: unless it was our main window, realize ours again.
// 0x0040a9e0
void CDIBStatic::OnPaletteChanged(CWnd* pFocusWnd)
{
    CWnd* pMainWnd = AfxGetModuleState()->m_pCurrentWinApp->m_pMainWnd;
    HWND hMainWnd = (pMainWnd != NULL) ? pMainWnd->m_hWnd : NULL;
    if (pFocusWnd->m_hWnd != hMainWnd) {
        OnQueryNewPalette();
    }
}

// Selects and realizes our palette in this window. Returns TRUE if any colours changed.
// 0x0040aa10
BOOL CDIBStatic::OnQueryNewPalette()
{
    if (m_pDIB == NULL || m_pPal == NULL) {
        return FALSE;
    }

    CClientDC dc(this);
    dc.SelectPalette(m_pPal, FALSE);
    if (dc.RealizePalette()) {
        return TRUE;
    }
    return FALSE;
}

// WM_PAINT: default painting, then the picture on top.
// 0x0040aab0
void CDIBStatic::OnPaint()
{
    Default();
    Draw(NULL, 0, 0);
}

// WM_ERASEBKGND: let the default erase run, then report "erased" (TRUE).
// 0x0040aad0
BOOL CDIBStatic::OnEraseBkgnd(CDC* pDC)
{
    CStatic::OnEraseBkgnd(pDC);
    return TRUE;
}

// Remembers the picture file, style and colour table, then creates the child window (the real set-up
// happens in OnCreate, which Windows calls during Create).
// 0x0040aae0
BOOL CDIBStatic::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors)
{
    m_fileName = fileName;
    m_style = style;
    m_pColors = pColors;
    return CStatic::Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP, rect, pParentWnd, nID);
}

// Creates m_pDIB: loads m_fileName, or makes a blank bitmap if the name is empty; then builds the
// palette and DIB section (MakeBitmap). On any failure m_pDIB is deleted and FALSE returned.
// 0x0040ab20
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
            }
            else {
                goto makeBitmap;
            }
        }
        else {
            if (m_pDIB->Load(m_fileName)) {
makeBitmap:
                if (MakeBitmap()) {
                    return TRUE;
                }
                if (m_pDIB != NULL) {
                    delete m_pDIB;
                }
                m_pDIB = NULL;
            }
            else {
                if (m_pDIB != NULL) {
                    delete m_pDIB;
                }
                m_pDIB = NULL;
            }
        }
    }
    return FALSE;
}

// Makes a blank bitmap the size of the control, using the colour table given to Create.
// 0x0040ac30
BOOL CDIBStatic::CreateDIB()
{
    if (m_pColors == NULL)
        return FALSE;

    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    return m_pDIB->Create(rc.right - rc.left, rc.bottom - rc.top, m_pColors);
}

// Builds the palette and a DIB section matching m_pDIB, copies the pixels into the section, and
// then makes m_pDIB use the section's pixels (so drawing into m_pDIB changes what is shown).
// 0x0040ac80
BOOL CDIBStatic::MakeBitmap()
{
    if (m_pDIB == NULL)
        return FALSE;
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
    // The section's BITMAPINFO uses DIB_PAL_COLORS: instead of 256 RGB colours it holds 256 WORD
    // indices into the selected palette, here simply 0..255.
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
    // REVIEW-BUG R-OWN-08: the result of CreateDIBSection is not checked. If it fails (for example
    // when Windows runs short of GDI memory), pBits stays NULL and the memcpy below writes through a
    // NULL pointer, crashing the kit.
    m_hBitmap = ::CreateDIBSection(dc.m_hDC, m_pBMI, DIB_PAL_COLORS, &pBits, NULL, 0);
    dc.SelectPalette(pOldPal, FALSE);
    BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
    memcpy(pBits, m_pDIB->m_pBits, ((bi->biWidth + 3) & ~3) * bi->biHeight);
    m_pDIB->FreeBits();
    m_pDIB->m_pBits = (BYTE*)pBits;
    m_pDIB->m_bMyBits = FALSE;
    return TRUE;
}

// Copies the part of the picture inside *pRect (or the whole control when pRect is NULL), taken
// from (x, y) further into the picture, to the window at the picture's position (m_x, m_y).
// 0x0040ae70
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

    CPalette* pOldPal = NULL;
    if (m_pPal != NULL)
        pOldPal = dc.SelectPalette(m_pPal, FALSE);

    HDC hMemDC = ::CreateCompatibleDC(dc.m_hDC);
    HGDIOBJ hOld = ::SelectObject(hMemDC, m_hBitmap);
    ::BitBlt(dc.m_hDC, m_x + rc.left, m_y + rc.top, rc.right - rc.left, rc.bottom - rc.top,
             hMemDC, x + rc.left, y + rc.top, SRCCOPY);
    ::SelectObject(hMemDC, hOld);
    ::DeleteDC(hMemDC);

    if (pOldPal != NULL)
        dc.SelectPalette(pOldPal, FALSE);
}

