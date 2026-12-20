// ---- Overview (plain English) ----
// The 256-colour picture control: on creation it loads the image, builds its palette and a DIB section, then
// positions the image. Draw copies (part of) the DIB section to the screen; the palette messages make sure the
// right colours are active when the window has the focus.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") bitmap control CDIBStatic (reconstruction; ticks 5-8 scaffold (queue 7) = Injector's tick 9 one, re-keyed by archive/match/rekey_g5_8.py: every hooked member
// starts as the placeholder body, the reference bodies are in refs/dibstatic/ref.cpp). Class declaration: src/dibstatic.h.
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00404e70 _GetBaseClass and 0x00404eb0 _GetBaseMessageMap (the static functions below),
// 0x00404e80 / 0x00404e90 the AFX_CLASSINIT initializer (static object 0x004116b8), 0x00404f70 the scalar deleting destructor,
// 0x004057f0 the vcall thunk {+0xc0} the WM_CREATE entry points at (&CDIBStatic::OnCreate of a virtual function), the EH funclets
// 0x00404e62 (CreateObject: CObject::operator delete 0x00401670), 0x00404f4b / 0x00404f56 / 0x00404f68 (constructor: ~CString,
// ~CWnd, ~CStatic), 0x00404fe5 / 0x00404ffa (destructor: ~CString m_fileName, ~CStatic), 0x004052b9 / 0x00405666 / 0x004057e2 (the
// local CClientDCs of OnQueryNewPalette / MakeBitmap / Draw), 0x00405441 / 0x00405678 (LoadDIB / MakeBitmap: operator delete of a
// failed new). The base handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnEraseBkgnd = Default().
#include <windows.h>
#include <string.h>
#include "dibstatic.h"
#include "dib.h"
#include "dibpal.h"

// RE_CLASS(CDIBStatic)
// RE_HOOK(CreateObject, 0x00404e00)
// RE_HOOK(GetRuntimeClass, 0x00404ea0)
// RE_HOOK(GetMessageMap, 0x00404ec0)
// RE_HOOK(CDIBStatic, 0x00404ed0)
// RE_HOOK(~CDIBStatic, 0x00404f90)
// RE_HOOK(OnCreate, 0x00405010)
// RE_HOOK(OnDestroy, 0x00405190)
// RE_HOOK(OnPaletteChanged, 0x00405200)
// RE_HOOK(OnQueryNewPalette, 0x00405230)
// RE_HOOK(OnPaint, 0x004052d0)
// RE_HOOK(OnEraseBkgnd, 0x004052f0)
// RE_HOOK(Create, 0x00405300)
// RE_HOOK(LoadDIB, 0x00405340)
// RE_HOOK(CreateDIB, 0x00405450)
// RE_HOOK(MakeBitmap, 0x004054a0)
// RE_HOOK(Draw, 0x00405690)

// MFC run-time type information: CDIBStatic derives from CStatic.
static CRuntimeClass* __stdcall CDIBStatic_GetBaseClass()  // 0x00404e70
{
    return RUNTIME_CLASS(CStatic);
}

const CRuntimeClass CDIBStatic::classCDIBStatic = {
    "CDIBStatic", sizeof(CDIBStatic), 0xFFFF, &CDIBStatic::CreateObject, &CDIBStatic_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBStatic(RUNTIME_CLASS(CDIBStatic));  // 0x004116b8

// Messages handled by the picture control.
static const AFX_MSGMAP* __stdcall CDIBStatic_GetBaseMessageMap()  // 0x00404eb0
{
    return &CStatic::messageMap;  // MFC40 data ordinal 3762 (CStatic has no map of its own: CWnd::messageMap)
}

// 0x0040e778: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_PAINT, ON_WM_ERASEBKGND
static const AFX_MSGMAP_ENTRY CDIBStatic_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDIBStatic::OnCreate},  // vcall thunk 0x004057f0
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnDestroy},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDIBStatic::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDIBStatic::OnQueryNewPalette},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDIBStatic::OnPaint},
    {WM_ERASEBKGND, 0, 0, 0, 1 /* AfxSig_bD */, (AFX_PMSG)(BOOL (CCmdTarget::*)(CDC*))&CDIBStatic::OnEraseBkgnd},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDIBStatic::messageMap = {&CDIBStatic_GetBaseMessageMap, CDIBStatic_messageEntries};

// MFC factory function: makes a blank picture control.
// 0x00404e00
CObject* __stdcall CDIBStatic::CreateObject()
{
    return new CDIBStatic;
}

// Returns the run-time class record ("CDIBStatic").
// 0x00404ea0
CRuntimeClass* CDIBStatic::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBStatic::classCDIBStatic;
}

// Returns this class's message map.
// 0x00404ec0
const AFX_MSGMAP* CDIBStatic::GetMessageMap() const
{
    return &CDIBStatic::messageMap;
}

// Constructor: no image, palette or bitmap yet.
// 0x00404ed0
CDIBStatic::CDIBStatic()
{
    m_fileName.Empty();
    m_pDIB = NULL;
    m_pPal = NULL;
    m_pBMI = NULL;
    m_hBitmap = NULL;
}

// Destructor: clears the file name (the image is freed in OnDestroy).
// 0x00404f90
CDIBStatic::~CDIBStatic()
{
    m_fileName.Empty();
}

// WM_CREATE: loads the image (failure cancels the window), then either centres it in the control (style 1) or
// puts it at the top-left, and with style 2 resizes the control and its parent window to fit it.
// 0x00405010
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
        // new window size = image size + the border (window size minus client size)
        int cx = ((m_pDIB->m_pBMI->bmiHeader.biWidth - rcClient.right) - rcWindow.left)
                 + rcClient.left + rcWindow.right;
        int cy = ((m_pDIB->m_pBMI->bmiHeader.biHeight - rcClient.bottom) - rcWindow.top)
                 + rcClient.top + rcWindow.bottom;
        SetWindowPos(NULL, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER);

        CWnd* pParent = GetParent();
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

// WM_DESTROY: deletes the DIB section, the image, the palette and the header.
// 0x00405190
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

// Another window realised its palette: unless it was our main window, re-apply ours.
// 0x00405200
void CDIBStatic::OnPaletteChanged(CWnd* pFocusWnd)
{
    CWnd* pMain = AfxGetModuleState()->m_pCurrentWinApp->m_pMainWnd;
    HWND hMain = pMain ? pMain->m_hWnd : NULL;
    if (pFocusWnd->m_hWnd != hMain) {
        OnQueryNewPalette();
    }
}

// Selects and realises the image's palette; TRUE if any colours changed.
// 0x00405230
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

// WM_PAINT: default painting, then the image on top.
// 0x004052d0
void CDIBStatic::OnPaint()
{
    Default();
    Draw(NULL, 0, 0);
}

// WM_ERASEBKGND: default erase.
// 0x004052f0
BOOL CDIBStatic::OnEraseBkgnd(CDC* pDC)
{
    Default();
    return TRUE;
}

// Remembers the file name, style and colours, then creates the control window (WM_CREATE does the loading).
// 0x00405300
BOOL CDIBStatic::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors)
{
    m_fileName = fileName;
    m_style = style;
    m_pColors = pColors;
    return CStatic::Create(NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP, rect, pParentWnd, nID);
}

// Makes a fresh CDIB from the file (or a blank one when no file name was given) and its DIB section.
// 0x00405340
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

// Blank image the size of the control, in the given colours (FALSE if no colours were given).
// 0x00405450
BOOL CDIBStatic::CreateDIB()
{
    if (m_pColors == NULL) {
        return FALSE;
    }
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    return m_pDIB->Create(rc.right - rc.left, rc.bottom - rc.top, m_pColors);
}

// Builds the palette and a DIB section for the image, copies the pixels into it, then frees the CDIB's own
// pixel memory and points the CDIB at the section's pixels instead.
// 0x004054a0
BOOL CDIBStatic::MakeBitmap()
{
    if (m_pDIB != NULL) {
        if (m_pBMI != NULL) {
            delete m_pBMI;
            m_pBMI = NULL;
        }
        m_pBMI = (BITMAPINFO*)new BYTE[sizeof(BITMAPINFOHEADER) + 256 * sizeof(WORD)];
        if (m_pBMI != NULL) {
            DWORD* pDst = (DWORD*)m_pBMI;
            DWORD* pSrc = (DWORD*)m_pDIB->m_pBMI;
            // copy the 40-byte BITMAPINFOHEADER (10 DWORDs)
            for (int n = 10; n != 0; n--) {
                *pDst = *pSrc;
                pSrc++;
                pDst++;
            }
            m_pBMI->bmiHeader.biClrUsed = 0;
            int i = 0;
            WORD* pIndex = (WORD*)m_pBMI->bmiColors;
            // colour table as palette indices 0..255 (DIB_PAL_COLORS)
            do {
                *pIndex = (WORD)i;
                pIndex++;
                i++;
            } while (i < 256);
            if (m_pPal != NULL) {
                delete m_pPal;
            }
            m_pPal = new CDIBPal;
            if (m_pPal != NULL) {
                CClientDC dc(this);
                if (m_pPal->Create(m_pDIB)) {
                    if (m_hBitmap != NULL) {
                        ::DeleteObject(m_hBitmap);
                    }
                    CPalette* pOldPal = dc.SelectPalette(m_pPal, FALSE);
                    ::RealizePalette(dc.m_hDC);
                    DWORD* pBits = NULL;
                    // REVIEW-BUG R-FUN-16: the result is not checked. If Windows cannot create the section (out of
                    // memory or GDI resources), pBits stays NULL and the copy loop below writes through a NULL
                    // pointer, crashing the kit.
                    m_hBitmap = ::CreateDIBSection(dc.m_hDC, m_pBMI, DIB_PAL_COLORS,
                                                   (void**)&pBits, NULL, 0);
                    dc.SelectPalette(pOldPal, FALSE);
                    BITMAPINFOHEADER* bi = &m_pDIB->m_pBMI->bmiHeader;
                    DWORD* pFrom = (DWORD*)m_pDIB->m_pBits;
                    DWORD* pTo = pBits;
                    for (UINT count = ((((UINT)bi->biWidth + 3) & 0xfffffffc) * (UINT)bi->biHeight) >> 2;
                         count != 0; count--) {
                        *pTo = *pFrom;
                        pFrom++;
                        pTo++;
                    }
                    m_pDIB->FreeBits();
                    m_pDIB->m_pBits = (BYTE*)pBits;
                    m_pDIB->m_bMyBits = FALSE;
                    return TRUE;
                }
                if (m_pPal != NULL) {
                    delete m_pPal;
                }
                m_pPal = NULL;
            }
        }
    }
    return FALSE;
}

// Copies the part of the image inside *pRect (the whole control if NULL), offset by (x, y) in the image, to
// the screen at (m_x, m_y), with the palette selected.
// 0x00405690
void CDIBStatic::Draw(RECT* pRect, int x, int y)
{
    if (m_pDIB == NULL) {
        return;
    }

    CClientDC dc(this);

    RECT rcDraw, rcDIB, rc;
    if (pRect == NULL) {
        ::GetClientRect(m_hWnd, &rcDraw);
    } else {
        ::CopyRect(&rcDraw, pRect);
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
