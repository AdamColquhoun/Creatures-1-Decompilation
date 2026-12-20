// ---- Overview (plain English) ----
// CDIBStatic: a picture control. It is a child window that loads a 256-colour .bmp (or makes a blank
// picture), builds a palette for it and a Windows "DIB section" (a bitmap whose pixels the program can
// write directly), and paints it. Because the CDIB's pixel pointer is switched to the DIB section's
// memory, anything drawn into the CDIB (an object's sprite, for instance) appears on screen with the
// next Draw. The cover page and the injector page use it for all their pictures.
// Injector.exe (Creatures 1 applet "Object Injector") bitmap control CDIBStatic (reconstruction; queue 10 scaffold = Score Kit's tick 9 one, re-keyed: every hooked member
// starts as the placeholder body, the reference bodies are in refs/dibstatic/ref.cpp). Class declaration: src/dibstatic.h.
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x004083c0 _GetBaseClass and 0x00408400 _GetBaseMessageMap (the static functions below),
// 0x004083d0 / 0x004083e0 the AFX_CLASSINIT initializer (static object 0x0040e810), 0x004084c0 the scalar deleting destructor,
// 0x00408d40 the vcall thunk {+0xc0} the WM_CREATE entry points at (&CDIBStatic::OnCreate of a virtual function), the EH funclets
// 0x004083b2 (CreateObject: CObject::operator delete 0x00401360), 0x0040849b / 0x004084a6 / 0x004084b8 (constructor: ~CString,
// ~CWnd, ~CStatic), 0x00408535 / 0x0040854a (destructor: ~CString m_fileName, ~CStatic), 0x00408809 / 0x00408bb6 / 0x00408d32 (the
// local CClientDCs of OnQueryNewPalette / MakeBitmap / Draw), 0x00408991 / 0x00408bc8 (LoadDIB / MakeBitmap: operator delete of a
// failed new). The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnEraseBkgnd = Default().
#include <windows.h>
#include <string.h>
#include "dibstatic.h"
#include "dib.h"
#include "dibpal.h"

// RE_CLASS(CDIBStatic)
// RE_HOOK(CreateObject, 0x00408350)
// RE_HOOK(GetRuntimeClass, 0x004083f0)
// RE_HOOK(GetMessageMap, 0x00408410)
// RE_HOOK(CDIBStatic, 0x00408420)
// RE_HOOK(~CDIBStatic, 0x004084e0)
// RE_HOOK(OnCreate, 0x00408560)
// RE_HOOK(OnDestroy, 0x004086e0)
// RE_HOOK(OnPaletteChanged, 0x00408750)
// RE_HOOK(OnQueryNewPalette, 0x00408780)
// RE_HOOK(OnPaint, 0x00408820)
// RE_HOOK(OnEraseBkgnd, 0x00408840)
// RE_HOOK(Create, 0x00408850)
// RE_HOOK(LoadDIB, 0x00408890)
// RE_HOOK(CreateDIB, 0x004089a0)
// RE_HOOK(MakeBitmap, 0x004089f0)
// RE_HOOK(Draw, 0x00408be0)

// MFC plumbing (IMPLEMENT_DYNCREATE): base class, run-time class record and the message map.
static CRuntimeClass* __stdcall CDIBStatic_GetBaseClass()  // 0x004083c0
{
    return RUNTIME_CLASS(CStatic);
}

const CRuntimeClass CDIBStatic::classCDIBStatic = {
    "CDIBStatic", sizeof(CDIBStatic), 0xFFFF, &CDIBStatic::CreateObject, &CDIBStatic_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBStatic(RUNTIME_CLASS(CDIBStatic));  // 0x0040e810

static const AFX_MSGMAP* __stdcall CDIBStatic_GetBaseMessageMap()  // 0x00408400
{
    return &CStatic::messageMap;  // MFC40 data ordinal 3762 (CStatic has no map of its own: CWnd::messageMap)
}

// 0x0040ba98: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_PAINT, ON_WM_ERASEBKGND
static const AFX_MSGMAP_ENTRY CDIBStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDIBStatic::OnCreate},  // vcall thunk 0x00408d40
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnDestroy},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDIBStatic::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDIBStatic::OnQueryNewPalette},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnPaint},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CDIBStatic::OnEraseBkgnd},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDIBStatic::messageMap = {&CDIBStatic_GetBaseMessageMap, CDIBStatic_messageEntries};

// Factory function used by MFC's run-time class system.
// 0x00408350
CObject* __stdcall CDIBStatic::CreateObject()
{
    return new CDIBStatic;
}

// MFC run-time type information: says "I am a CDIBStatic".
// 0x004083f0
CRuntimeClass* CDIBStatic::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBStatic::classCDIBStatic;
}

// Returns this control's message table.
// 0x00408410
const AFX_MSGMAP* CDIBStatic::GetMessageMap() const
{
    return &CDIBStatic::messageMap;
}

// Constructor: no picture yet (style, colours and position are set later by Create / OnCreate).
// 0x00408420
CDIBStatic::CDIBStatic()
{
    m_fileName.Empty();
    m_pDIB = NULL;
    m_pPal = NULL;
    m_pBMI = NULL;
    m_hBitmap = NULL;
}

// Destructor: the picture itself was freed in OnDestroy.
// 0x004084e0
CDIBStatic::~CDIBStatic()
{
    m_fileName.Empty();
}

// WM_CREATE: loads the picture, then works out where it is drawn: centred in the control if style
// bit 0 is set, else at the top-left; with style bit 1 the control (and its parent) are resized to fit
// the picture exactly.
// 0x00408560
int CDIBStatic::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (Default() == -1) {
        return -1;
    }
    if (!LoadDIB()) {
        return -1;
    }
    RECT rcClient;
    RECT rcWindow;
    if ((m_style & 1) == 0) {
        m_y = 0;
        m_x = 0;
    } else {
        ::GetClientRect(m_hWnd, &rcClient);
        int width = m_pDIB->m_pBMI->bmiHeader.biWidth;
        int height = m_pDIB->m_pBMI->bmiHeader.biHeight;
        if (width < rcClient.right - rcClient.left) {
            // centre: half the spare width
            m_x = ((rcClient.right - rcClient.left) - width) >> 1;
        } else {
            m_x = 0;
        }
        if (height < rcClient.bottom - rcClient.top) {
            m_y = ((rcClient.bottom - rcClient.top) - height) >> 1;
        } else {
            m_y = 0;
        }
    }
    if ((m_style & 2) != 0) {
        ::GetWindowRect(m_hWnd, &rcWindow);
        ::GetClientRect(m_hWnd, &rcClient);
        // new window width = picture width + the border (window width minus client width)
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

// WM_DESTROY: frees the DIB section, the picture, the palette and the header copy.
// 0x004086e0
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
    Default();
}

// WM_PALETTECHANGED: if another window changed the screen palette, realise ours again.
// 0x00408750
void CDIBStatic::OnPaletteChanged(CWnd* pFocusWnd)
{
    // Only the main window counts as "us" here; a change made by this very control would trigger another
    // realisation (harmless: realising an unchanged palette changes nothing).
    if (pFocusWnd->m_hWnd != AfxGetApp()->m_pMainWnd->GetSafeHwnd()) {
        OnQueryNewPalette();
    }
}

// WM_QUERYNEWPALETTE: select and realise our palette; TRUE if any screen colours changed.
// 0x00408780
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

// WM_PAINT: default painting (validates the window), then draws the whole picture.
// 0x00408820
void CDIBStatic::OnPaint()
{
    CStatic::OnPaint();
    Draw(NULL, 0, 0);
}

// WM_ERASEBKGND: claims the background is erased, so the picture is not wiped first (no flicker).
// 0x00408840
BOOL CDIBStatic::OnEraseBkgnd(CDC* pDC)
{
    Default();
    return TRUE;
}

// Remembers the file name, style bits and colour table, then creates the child window; the picture
// is loaded in WM_CREATE.
// 0x00408850
BOOL CDIBStatic::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors)
{
    m_fileName = fileName;
    m_style = style;
    m_pColors = pColors;
    return CStatic::Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP, rect, pParentWnd, nID);
}

// Creates the CDIB: from the .bmp file, or blank in the given colours when the file name is empty, and
// then the DIB section.
// 0x00408890
BOOL CDIBStatic::LoadDIB()
{
    if (m_pDIB != NULL) {
        delete m_pDIB;
        m_pDIB = NULL;
    }
    m_pDIB = new CDIB;
    if (m_pDIB == NULL)
        return FALSE;
    if (m_fileName.IsEmpty()) {
        if (!CreateDIB()) {
            delete m_pDIB;
            m_pDIB = NULL;
            return FALSE;
        }
    } else if (!m_pDIB->Load(m_fileName)) {
        delete m_pDIB;
        m_pDIB = NULL;
        return FALSE;
    }
    if (!MakeBitmap()) {
        delete m_pDIB;
        m_pDIB = NULL;
        return FALSE;
    }
    return TRUE;
}

// Blank picture the size of the control, in the colours passed to Create (fails without colours).
// 0x004089a0
BOOL CDIBStatic::CreateDIB()
{
    if (m_pColors == NULL) {
        return FALSE;
    }
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    return m_pDIB->Create(rc.right - rc.left, rc.bottom - rc.top, m_pColors);
}

// Builds the palette and the DIB section, copies the picture's pixels into the section and makes the
// CDIB use the section's memory from now on.
// 0x004089f0
BOOL CDIBStatic::MakeBitmap()
{
    if (m_pDIB == NULL)
        return FALSE;
    if (m_pBMI != NULL) {
        delete m_pBMI;
        m_pBMI = NULL;
    }
    m_pBMI = (BITMAPINFO*)new BYTE[sizeof(BITMAPINFOHEADER) + 256 * sizeof(WORD)];
    if (m_pBMI == NULL)
        return FALSE;
    memcpy(m_pBMI, m_pDIB->m_pBMI, sizeof(BITMAPINFOHEADER));
    m_pBMI->bmiHeader.biClrUsed = 0;
    WORD* pIndex = (WORD*)m_pBMI->bmiColors;
    // DIB_PAL_COLORS: the colour table holds palette indices 0..255 (WORDs) instead of RGB values, so the
    // section's pixels map 1:1 onto the selected palette.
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
    // REVIEW-BUG R-INJ-26: the result is not checked. If Windows cannot create the section (out of GDI
    // memory), pBits stays NULL and the memcpy below writes through NULL: the kit crashes.
    m_hBitmap = ::CreateDIBSection(dc.m_hDC, m_pBMI, DIB_PAL_COLORS, &pBits, NULL, 0);
    dc.SelectPalette(pOldPal, FALSE);
    BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
    // copies stride x height bytes; a .bmp whose pixel block was shorter than that (see R-INJ-27) is read
    // past its end here
    memcpy(pBits, m_pDIB->m_pBits, ((bi->biWidth + 3) & ~3) * bi->biHeight);
    m_pDIB->FreeBits();
    m_pDIB->m_pBits = (BYTE*)pBits;
    m_pDIB->m_bMyBits = FALSE;
    return TRUE;
}

// Copies the part of the picture inside *pRect (the whole control if NULL), offset by (x, y) in the
// picture, to the screen at (m_x, m_y) + that part, through a memory DC holding the DIB section.
// 0x00408be0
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
