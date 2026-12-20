// ---- Overview (plain English) ----
// The picture control (see dibstatic.h). Creating the window loads the bitmap,
// makes a matching palette, and moves the pixels into a DIB section so that
// both the program (drawing pixels) and Windows (blitting to screen) can use
// them. Painting and the palette messages keep it on screen with the right
// colours.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") bitmap control CDIBStatic (reconstruction; queue 7 DIBStatic + CWeightFont, queue
// groups 7-8 prep 2026-12-13). Class declaration: src/dibstatic.h. Generated with refs/dibstatic/ref.cpp from one table by
// archive/match/port_g7_8.py: Health Kit's reference (applets/healthkit refs/dibstatic/ref.cpp, read-only; there Owner's Kit's 16
// members verbatim) cut to the 16 CDIBStatic members this program has (Owner's Kit's set; none of Health Kit's FillBackground /
// SetPaletteEntry164), bodies verbatim, every address re-keyed (archive/match/rekey_g7_8.py); every member identical (masked) to this
// program's bytes and to Owner's Kit's (archive/logs/verify-ported-g7-8.log). IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and its message
// map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x0040c3e0 _GetBaseClass and
// 0x0040c420 _GetBaseMessageMap (the static functions below), the AFX_CLASSINIT initializer 0x0040c3f0 / 0x0040c400 (static object
// 0x00416980), 0x0040c4e0 the scalar deleting destructor, the vcall thunk 0x0040cd60 {+0xc0} the WM_CREATE entry points at
// (&CDIBStatic::OnCreate of a virtual function), the EH funclets of CreateObject 0x0040c3d2 (CObject::operator delete copy
// 0x00401ab0), 0x0040c4bb / 0x0040c4c6 / 0x0040c4d8 (constructor: ~CString, ~CWnd, ~CStatic), 0x0040c555 / 0x0040c56a (destructor:
// ~CString m_fileName, ~CStatic), 0x0040c829 / 0x0040cbd6 / 0x0040cd52 (the local CClientDCs of OnQueryNewPalette / MakeBitmap /
// Draw), 0x0040c9b1 / 0x0040cbe8 (LoadDIB / MakeBitmap: operator delete of a failed new). No CBrush copies in this file (no
// FillBackground here). The CWnd inline virtual copies of the vtable (0x00401af0 / 0x00401b00 / 0x00401b10) sit in CScannerPage's file
// (queue 16's Library line). The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnEraseBkgnd =
// Default().
#include <windows.h>
#include <string.h>
#include "dibstatic.h"
#include "dib.h"
#include "dibpal.h"

// RE_CLASS(CDIBStatic)
// RE_HOOK(CreateObject, 0x0040c370)
// RE_HOOK(GetRuntimeClass, 0x0040c410)
// RE_HOOK(GetMessageMap, 0x0040c430)
// RE_HOOK(CDIBStatic, 0x0040c440)
// RE_HOOK(~CDIBStatic, 0x0040c500)
// RE_HOOK(OnCreate, 0x0040c580)
// RE_HOOK(OnDestroy, 0x0040c700)
// RE_HOOK(OnPaletteChanged, 0x0040c770)
// RE_HOOK(OnQueryNewPalette, 0x0040c7a0)
// RE_HOOK(OnPaint, 0x0040c840)
// RE_HOOK(OnEraseBkgnd, 0x0040c860)
// RE_HOOK(Create, 0x0040c870)
// RE_HOOK(LoadDIB, 0x0040c8b0)
// RE_HOOK(CreateDIB, 0x0040c9c0)
// RE_HOOK(MakeBitmap, 0x0040ca10)
// RE_HOOK(Draw, 0x0040cc00)

// MFC run-time type plumbing: the base class is CStatic.
static CRuntimeClass* __stdcall CDIBStatic_GetBaseClass()  // 0x0040c3e0
{
    return RUNTIME_CLASS(CStatic);
}

const CRuntimeClass CDIBStatic::classCDIBStatic = {
    "CDIBStatic", sizeof(CDIBStatic), 0xFFFF, &CDIBStatic::CreateObject, &CDIBStatic_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBStatic(RUNTIME_CLASS(CDIBStatic));  // 0x00416980

// Messages not handled here go on to CStatic's table.
static const AFX_MSGMAP* __stdcall CDIBStatic_GetBaseMessageMap()  // 0x0040c420
{
    return &CStatic::messageMap;  // MFC40 data import (IAT 0x0041796c; CStatic has no map of its own: CWnd::messageMap)
}

// Window messages handled by the control.
// message map 0x00413358 (entries 0x00413360): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_PAINT, ON_WM_ERASEBKGND
static const AFX_MSGMAP_ENTRY CDIBStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDIBStatic::OnCreate},  // vcall thunk 0x0040cd60
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnDestroy},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDIBStatic::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDIBStatic::OnQueryNewPalette},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnPaint},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CDIBStatic::OnEraseBkgnd},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDIBStatic::messageMap = {&CDIBStatic_GetBaseMessageMap, CDIBStatic_messageEntries};

// Lets MFC create a CDIBStatic from its class record (DYNCREATE boilerplate).
// 0x0040c370
CObject* __stdcall CDIBStatic::CreateObject()
{
    return new CDIBStatic;
}

// Returns the run-time class record (MFC boilerplate).
// 0x0040c410
CRuntimeClass* CDIBStatic::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBStatic::classCDIBStatic;
}

// Returns the message table (MFC boilerplate).
// 0x0040c430
const AFX_MSGMAP* CDIBStatic::GetMessageMap() const
{
    return &CDIBStatic::messageMap;
}

// Constructor: no picture yet. Style, colours and position are set by Create.
// 0x0040c440
CDIBStatic::CDIBStatic()
{
    m_fileName.Empty();
    m_pDIB = NULL;
    m_pPal = NULL;
    m_pBMI = NULL;
    m_hBitmap = NULL;
}

// Destructor: only the file name needs clearing; the picture objects are freed
// in OnDestroy when the window goes away.
// 0x0040c500
CDIBStatic::~CDIBStatic()
{
    m_fileName.Empty();
}

// WM_CREATE: loads (or creates) the picture. Style bit 0 centres the picture
// in the control; bit 1 resizes the control, and its parent window, so the
// picture fits exactly. Returns -1 (window creation fails) if loading failed.
// 0x0040c580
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
        // New outer size = picture size + the control's border (window size minus
        // client size).
        int cx = ((m_pDIB->m_pBMI->bmiHeader.biWidth - rcClient.right) - rcWindow.left) + rcClient.left + rcWindow.right;
        int cy = ((m_pDIB->m_pBMI->bmiHeader.biHeight - rcClient.bottom) - rcWindow.top) + rcClient.top + rcWindow.bottom;
        SetWindowPos(NULL, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER);

        CWnd* pParent = CWnd::FromHandle(::GetParent(m_hWnd));
        if (pParent != NULL) {
            ::GetWindowRect(pParent->m_hWnd, &rcWindow);
            ::GetClientRect(pParent->m_hWnd, &rcClient);
            pParent->SetWindowPos(NULL, 0, 0,
                                  // Same border arithmetic for the parent window, around the new control size.
                                  cx + (((rcClient.left - rcClient.right) - rcWindow.left) + rcWindow.right),
                                  (((rcClient.top - rcClient.bottom) - rcWindow.top) + rcWindow.bottom) + cy,
                                  SWP_NOMOVE | SWP_NOZORDER);
        }
    }
    return 0;
}

// WM_DESTROY: frees the DIB section, the picture, the palette and the header copy.
// 0x0040c700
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
    Default();
}

// Some window changed the system palette: unless it was our own main window,
// re-apply our palette so the picture keeps its colours.
// 0x0040c770
void CDIBStatic::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd->m_hWnd != AfxGetApp()->m_pMainWnd->GetSafeHwnd())
        OnQueryNewPalette();
}

// Selects and realises our palette on the control's screen DC. Returns TRUE if
// Windows had to change any colours.
// 0x0040c7a0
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

// WM_PAINT: default painting first, then copy the whole picture to the screen.
// 0x0040c840
void CDIBStatic::OnPaint()
{
    Default();
    Draw(NULL, 0, 0);
}

// WM_ERASEBKGND: lets the default erase run, but reports "done".
// 0x0040c860
BOOL CDIBStatic::OnEraseBkgnd(CDC* pDC)
{
    CStatic::OnEraseBkgnd(pDC);
    return TRUE;
}

// Stores the settings and creates the child window; the picture itself is
// loaded in OnCreate, which Windows calls during CStatic::Create. An empty file
// name means "make a blank picture the size of the control in pColors".
// 0x0040c870
BOOL CDIBStatic::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors)
{
    m_fileName = fileName;
    m_style = style;
    m_pColors = pColors;
    return CStatic::Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP, rect, pParentWnd, nID);
}

// Makes a new CDIB from the file (or blank from m_pColors), then MakeBitmap.
// On any failure the CDIB is deleted and FALSE returned.
// 0x0040c8b0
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
                if (m_pDIB != NULL)
                    delete m_pDIB;
                m_pDIB = NULL;
            } else {
makeBitmap:
                if (MakeBitmap())
                    return TRUE;
                if (m_pDIB != NULL)
                    delete m_pDIB;
                m_pDIB = NULL;
            }
        } else {
            if (m_pDIB->Load(m_fileName))
                goto makeBitmap;
            if (m_pDIB != NULL)
                delete m_pDIB;
            m_pDIB = NULL;
        }
    }
    return FALSE;
}

// Blank picture the size of the control's client area, in colour table m_pColors.
// 0x0040c9c0
BOOL CDIBStatic::CreateDIB()
{
    if (m_pColors == NULL)
        return FALSE;
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    return m_pDIB->Create(rc.right - rc.left, rc.bottom - rc.top, m_pColors);
}

// Builds the palette and the DIB section, and moves the pixels into it.
// The DIB section's colour table is not colours but palette slot numbers 0-255
// (DIB_PAL_COLORS), so each pixel value means "slot n of our palette": with
// the palette built from the same colour table, pixels show their own colours
// and can be drawn without any colour conversion.
// 0x0040ca10
BOOL CDIBStatic::MakeBitmap()
{
    if (m_pDIB != NULL) {
        if (m_pBMI != NULL) {
            ::operator delete(m_pBMI);
            m_pBMI = NULL;
        }

        // 40-byte header + 256 two-byte palette indices (0x228 bytes).
        m_pBMI = (BITMAPINFO*)::operator new(sizeof(BITMAPINFOHEADER) + 256 * sizeof(WORD));
        if (m_pBMI != NULL) {
            DWORD* hdrDst = (DWORD*)m_pBMI;
            const DWORD* hdrSrc = (const DWORD*)m_pDIB->m_pBMI;
            // 10 DWORDs = the 40-byte BITMAPINFOHEADER.
            for (int n = 10; n != 0; n--)
                *hdrDst++ = *hdrSrc++;

            m_pBMI->bmiHeader.biClrUsed = 0;

            WORD* pIndices = (WORD*)m_pBMI->bmiColors;
            int i = 0;
            do {
                *pIndices++ = (WORD)i;
                i++;
            } while (i < 0x100);

            if (m_pPal != NULL)
                delete m_pPal;

            m_pPal = new CDIBPal;
            if (m_pPal != NULL) {
                CClientDC dc(this);

                if (m_pPal->Create(m_pDIB)) {
                    if (m_hBitmap != NULL)
                        ::DeleteObject(m_hBitmap);

                    CPalette* pOldPal = dc.SelectPalette(m_pPal, FALSE);
                    dc.RealizePalette();

                    void* pBits = NULL;
                    // REVIEW-BUG R-SCI-07: the result is not checked. If Windows cannot create the
                    // DIB section (for example out of memory), pBits stays NULL and the copy below
                    // writes through a NULL pointer and crashes.
                    m_hBitmap = ::CreateDIBSection(dc.m_hDC, m_pBMI, DIB_PAL_COLORS, &pBits, NULL, 0);

                    dc.SelectPalette(pOldPal, FALSE);

                    BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
                    const DWORD* src = (const DWORD*)m_pDIB->m_pBits;
                    DWORD* dst = (DWORD*)pBits;
                    // Copy the pixels 4 bytes at a time: (padded row width * height) / 4 DWORDs.
                    for (UINT count = (((bi->biWidth + 3) & ~3) * bi->biHeight) >> 2; count != 0; count--)
                        *dst++ = *src++;

                    const BYTE* bsrc = (const BYTE*)src;
                    BYTE* bdst = (BYTE*)dst;
                    // Dead loop (count 0): leftover of the compiler's inline copy for the 1-3 byte
                    // remainder, which is always 0 here because rows are padded to 4 bytes.
                    for (int rem = 0; rem != 0; rem--)
                        *bdst++ = *bsrc++;

                    // From now on the CDIB's pixels ARE the DIB section's pixels: drawing into the
                    // CDIB changes what Draw blits. m_bMyBits FALSE stops the CDIB freeing them.
                    m_pDIB->FreeBits();
                    m_pDIB->m_pBits = (BYTE*)pBits;
                    m_pDIB->m_bMyBits = FALSE;
                    return TRUE;
                }

                delete m_pPal;
                m_pPal = NULL;
            }
        }
    }
    return FALSE;
}

// Copies part of the picture to the screen. pRect is the area to update in
// picture coordinates (NULL = the whole control), clipped to the picture; x, y
// shift the source. The picture is drawn at its offset (m_x, m_y).
// 0x0040cc00
void CDIBStatic::Draw(RECT* pRect, int x, int y)
{
    if (m_pDIB == NULL)
        return;
    CClientDC dc(this);
    RECT rcDraw, rcDIB, rc;
    if (pRect != NULL)
        ::CopyRect(&rcDraw, pRect);
    else
        ::GetClientRect(m_hWnd, &rcDraw);
    m_pDIB->GetRect(&rcDIB);
    ::IntersectRect(&rc, &rcDraw, &rcDIB);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    int srcX = x + rc.left;
    int dstX = m_x;
    int srcY = y + rc.top;
    int dstY = m_y + rc.top;
    CPalette* pOldPal = NULL;
    if (m_pPal != NULL)
        pOldPal = dc.SelectPalette(m_pPal, FALSE);
    HDC hMemDC = ::CreateCompatibleDC(dc.m_hDC);
    HGDIOBJ hOld = ::SelectObject(hMemDC, m_hBitmap);
    // Note the asymmetry: dstY already includes rc.top but dstX gets rc.left only
    // here; the result is the same position.
    ::BitBlt(dc.m_hDC, dstX + rc.left, dstY, width, height, hMemDC, srcX, srcY, SRCCOPY);
    ::SelectObject(hMemDC, hOld);
    ::DeleteDC(hMemDC);
    if (pOldPal != NULL)
        dc.SelectPalette(pOldPal, FALSE);
}
