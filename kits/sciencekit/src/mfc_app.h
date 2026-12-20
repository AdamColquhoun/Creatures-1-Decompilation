// ---- Overview (plain English) ----
// The second half of the cut-down MFC replacement (see mfc_min.h): the parts
// for building a Windows program. It declares the run-time class records and
// message tables that route Windows messages to handler functions, the window
// classes (CWnd and its controls: buttons, lists, sliders, dialogs, property
// pages and sheets), the application object (CWinApp), CString, collection
// classes, and the OLE automation server glue that lets the game call back
// into the kit. As in mfc_min.h, only what the kits use is declared, with
// MFC 4.0's exact memory layout.
//
// MFC 4.2 (MFC42.DLL, _AFXDLL) application-framework subset used by the Creatures 1 applets (Hatchery.exe pilot, ScoreKit.exe, Injector.exe, FuneralKit.exe; MFC40.DLL, comments name the evidence, Score Kit addresses are Score Kit's): CCmdTarget,
// CWnd, CWinApp, runtime-class and message/dispatch/interface map records, OLE automation glue.
// Like mfc_min.h this is NOT the MFC header: only what the reconstructed code uses, with the
// 32-bit layouts the binary relies on (ordinals of the MFC42.DLL imports noted).
#pragma once
#include <windows.h>
#include "mfc_min.h"

class CCmdTarget;
struct CCreateContext;  // afxext.h, only passed through
typedef void (CCmdTarget::*AFX_PMSG)(void);

// Describes a class at run time (name, size, how to create it).
struct CRuntimeClass {
    LPCSTR m_lpszClassName;
    int m_nObjectSize;
    UINT m_wSchema;
    CObject* (__stdcall* m_pfnCreateObject)();
    CRuntimeClass* (__stdcall* m_pfnGetBaseClass)();
#ifdef _MSC_VER  // xpvalidate KD01 (the game's D02): the kit exe keeps its class records in writable .data and MFC40's
    // AFX_CLASSINIT #265 links each one in through m_pNextClass at start-up; the records stay `const` (the mangled
    // names), the link field is mutable so the compiler places them in writable data
    mutable CRuntimeClass* m_pNextClass;
#else
    CRuntimeClass* m_pNextClass;
#endif
};

HINSTANCE __stdcall AfxFindResourceHandle(LPCSTR lpszName, LPCSTR lpszType);  // MFC40 ordinal 1014

#define RUNTIME_CLASS(class_name) ((CRuntimeClass*)(&class_name::class##class_name))  // afx.h

// Message tables: each entry links a Windows message (or a button command) to
// the function that handles it. Also the OLE dispatch and interface tables.
struct AFX_MSGMAP_ENTRY {
    UINT nMessage, nCode, nID, nLastID, nSig;
    AFX_PMSG pfn;
};
#ifndef WM_CTLCOLOR
#define WM_CTLCOLOR 0x0019  // afxwin.h (Win16 message MFC still dispatches)
#endif
enum AfxSig { AfxSig_end = 0, AfxSig_hDWw = 4, AfxSig_is = 9, AfxSig_vv = 12, AfxSig_vw = 13, AfxSig_vwww = 16, AfxSig_vwii = 17, AfxSig_vwl = 18, AfxSig_vW = 23, AfxSig_vM = 21, AfxSig_vs = 31, AfxSig_bv = 35,
              AfxSig_vwwW = 29, AfxSig_cmdui = 44, AfxSig_vwp = 49 };  // afxmsg_.h (MFC 4.0 values)
#define CN_COMMAND 0               // afxwin.h
#define ID_FILE_NEW 0xE100         // afxres.h
#define ID_FILE_OPEN 0xE101
#define ID_APP_ABOUT 0xE140
#define ID_APP_EXIT 0xE141
#define CN_UPDATE_COMMAND_UI ((UINT)-1)

class CCmdUI {  // afxwin.h: the menu item / toolbar button an ON_UPDATE_COMMAND_UI handler updates (no virtual destructor)
public:
    UINT m_nID;
    UINT m_nIndex;
    void* m_pMenu;
    void* m_pSubMenu;
    void* m_pOther;
    BOOL m_bEnableChanged;
    BOOL m_bContinueRouting;
    UINT m_nIndexMax;
    void* m_pParentMenu;
    virtual void Enable(BOOL bOn = TRUE);   // vtable +0x00
    virtual void SetCheck(int nCheck = 1);  // vtable +0x04
    virtual void SetRadio(BOOL bOn = TRUE); // vtable +0x08
    virtual void SetText(LPCSTR lpszText);  // vtable +0x0c
};

struct AFX_MSGMAP {
    const AFX_MSGMAP* (__stdcall* pfnGetBaseMap)();
    const AFX_MSGMAP_ENTRY* lpEntries;
};
enum AFX_DISPMAP_FLAGS { afxDispCustom = 0, afxDispStock = 1 };
struct AFX_DISPMAP_ENTRY {
    LPCSTR lpszName;
    long lDispID;
    LPCSTR lpszParams;
    WORD vt;
    AFX_PMSG pfn;
    AFX_PMSG pfnSet;
    size_t nPropOffset;
    AFX_DISPMAP_FLAGS flags;
};
struct AFX_DISPMAP {
    const AFX_DISPMAP* (__stdcall* pfnGetBaseMap)();
    const AFX_DISPMAP_ENTRY* lpEntries;
    UINT* lpEntryCount;
    DWORD* lpStockPropMask;
};
struct AFX_INTERFACEMAP_ENTRY {
    const void* piid;
    size_t nOffset;
};
struct AFX_INTERFACEMAP {
    const AFX_INTERFACEMAP* (__stdcall* pfnGetBaseMap)();
    const AFX_INTERFACEMAP_ENTRY* pEntry;
};

#define VTS_PVARIANT "\x4C"  // VT_VARIANT | VT_MFCBYREF

// Base of every class that can receive commands and messages.
class CCmdTarget : public CObject {
public:
    long m_dwRef;                    // +0x04
    LPUNKNOWN m_pOuterUnknown;       // +0x08
    DWORD m_xInnerUnknown;           // +0x0c
    struct XDispatch { DWORD m_vtbl; } m_xDispatch;  // +0x10 (IDispatch implementation)
    BOOL m_bResultExpected;          // +0x14
    struct XConnPtContainer { DWORD m_vtbl; } m_xConnPtContainer;  // +0x18
    void* m_pModuleState;            // +0x1c AFX_MODULE_STATE*
    CCmdTarget();                    // ordinal 290
    virtual ~CCmdTarget();           // ordinal 614
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04): MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3906
    virtual void OnFinalRelease();                                          // +0x18, MFC40 ordinal 4096
    virtual BOOL IsInvokeAllowed(long dispid);                              // +0x1c, MFC40 ordinal 3580
    virtual BOOL GetDispatchIID(void* pIID);                                // +0x20, MFC40 ordinal 2694
    virtual UINT GetTypeInfoCount();                                        // +0x24, MFC40 ordinal 3340
    virtual void* GetTypeLibCache();                                        // +0x28, MFC40 ordinal 3346
    virtual long GetTypeLib(DWORD lcid, void* ppTypeLib);                   // +0x2c, MFC40 ordinal 3345
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2916
    virtual const AFX_DISPMAP* GetDispatchMap() const;                      // +0x34, MFC40 ordinal 2696
    virtual const void* GetConnectionMap() const;                           // +0x38, MFC40 ordinal 2620
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;                // +0x3c, MFC40 ordinal 2845
    virtual const void* GetEventSinkMap() const;                            // +0x40, MFC40 ordinal 2744
    virtual BOOL OnCreateAggregates();                                      // +0x44, MFC40 ordinal 3945
    virtual LPUNKNOWN GetInterfaceHook(const void* piid);                   // +0x48, MFC40 ordinal 2843
    virtual BOOL GetExtraConnectionPoints(void* pConnPoints);               // +0x4c, MFC40 ordinal 2754
    virtual void* GetConnectionHook(const void* iid);                       // +0x50, MFC40 ordinal 2617
#endif
    void EnableAutomation();         // ordinal 2623
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void OnFinalRelease();   // ordinal 4622
#endif
    void BeginWaitCursor();          // MFC40 ordinal 1449 (inferred: Score Kit CPropSheet::OpenLink 0x00401fa0, inline CWaitCursor())
    void EndWaitCursor();            // MFC40 ordinal 2327 (inferred: the inline ~CWaitCursor copy 0x00402980)
    static const CRuntimeClass classCCmdTarget;  // data ordinal 1799
    static const AFX_MSGMAP messageMap;          // data ordinal 4226
    static const AFX_DISPMAP dispatchMap;        // data ordinal 2486
    static const AFX_INTERFACEMAP interfaceMap;  // data ordinal 4003
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3117: `mov eax, <classCCmdTarget>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3117
#endif
};

// Points and rectangles.
struct CPoint : public tagPOINT {};
class CRect : public tagRECT {  // afxwin.h (no constructor call: the default constructor is empty)
public:
    CRect() {}
    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
    operator LPRECT() { return this; }
    operator LPCRECT() const { return this; }
};
class CMenu;
class CDataExchange;
class CScrollBar;
// A window. The base of all controls, dialogs and property pages.
class CWnd : public CCmdTarget {
public:
    CWnd();                              // ordinal 567
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }  // afxwin.inl
    virtual ~CWnd();                     // ordinal 818
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04): MFC40 virtual layout (mfc40.dll's CWnd vtable 0x61b26aec, constructor #509)
    virtual CRuntimeClass* GetRuntimeClass() const;                         // +0x00, MFC40 ordinal 3262 (returns classCWnd)
    virtual void OnFinalRelease();                                          // +0x18, MFC40 ordinal 4101
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2961
    virtual void PreSubclassWindow();                                       // +0x54, MFC40 ordinal 4691
    virtual BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                        UINT nID, CCreateContext* pContext = NULL);         // +0x58, MFC40 ordinal 1850
    virtual BOOL DestroyWindow();                                           // +0x5c, MFC40 ordinal 2140
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4677
    virtual void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = 0 /* adjustBorder */);  // +0x64, MFC40 ordinal 1494
    virtual int OnToolHitTest(CPoint point, void* pTI) const;              // +0x68, MFC40 ordinal 4510
    virtual CScrollBar* GetScrollBarCtrl(int nBar) const;                   // +0x6c, MFC40 ordinal 3268
    virtual void WinHelp(DWORD dwData, UINT nCmd = 1 /* HELP_CONTEXT */);   // +0x70, MFC40 ordinal 5649
    virtual BOOL ContinueModal();                                           // +0x74, MFC40 ordinal 1785
    virtual void EndModalLoop(int nResult);                                 // +0x78, MFC40 ordinal 2323
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);                   // +0x7c, MFC40 ordinal 3922
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0x80, MFC40 ordinal 4296
    virtual WNDPROC* GetSuperWndProcAddr();                                 // +0x84, MFC40 ordinal 3314
    // xpvalidate KD02 (the game's mfc_app.h): afxwin.inl inlines; the kit exe has its own copies in CWnd-derived vtables
    // (e.g. OwnersKit.exe 0x004024b0 `ret 4`, 0x004024c0 / 0x004024d0 EnableWindow(m_hWnd, FALSE / TRUE)) and does
    // not import MFC40 #2189 / #1446 / #2325
    virtual void DoDataExchange(CDataExchange* pDX) {}                      // +0x88 (afxwin.inl: empty)
    virtual void BeginModalState() { ::EnableWindow(m_hWnd, FALSE); }       // +0x8c (afxwin.inl)
    virtual void EndModalState() { ::EnableWindow(m_hWnd, TRUE); }          // +0x90 (afxwin.inl)
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x94, MFC40 ordinal 4704
    virtual BOOL OnAmbientProperty(void* pSite, long dispid, void* pvar);   // +0x98, MFC40 ordinal 3837
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam); // +0x9c, MFC40 ordinal 5647
    virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xa0, MFC40 ordinal 4608
    virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // +0xa4, MFC40 ordinal 2086
    virtual void PostNcDestroy();                                           // +0xa8, MFC40 ordinal 4657
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3890
    virtual BOOL CheckAutoCenter();                                         // +0xb0, MFC40 ordinal 1540
    virtual BOOL IsFrameWnd() const;                                        // +0xb4, MFC40 ordinal 3578
    virtual BOOL SetOccDialogInfo(void* pOccDialogInfo);                    // +0xb8, MFC40 ordinal 5363
#endif
    BOOL SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, UINT nFlags);  // ordinal 6197
    void DragAcceptFiles(BOOL bAccept = TRUE);  // MFC40 ordinal 2238
    static const CWnd wndNoTopMost;      // data ordinal 6378 (MFC40: 5651)
    static const CWnd wndTopMost;        // data ordinal 6380 (MFC40: 5653)
    static const CWnd wndTop;            // MFC40 data ordinal 5652
    int GetScrollPos(int nBar) const;    // MFC40 ordinal 3273
    int SetScrollPos(int nBar, int nPos, BOOL bRedraw = TRUE);  // MFC40 ordinal 5427
    void SetScrollRange(int nBar, int nMinPos, int nMaxPos, BOOL bRedraw = TRUE);  // MFC40 ordinal 5428
    void EnableScrollBarCtrl(int nBar, BOOL bEnable = TRUE);    // MFC40 ordinal 2310
    void SetWindowText(LPCSTR lpszString);  // ordinal 6199 (SetWindowTextA; MFC40: 5492)
    BOOL ShowWindow(int nCmdShow);          // ordinal 6215
    CFont* GetFont() const { return (CFont*)CGdiObject::FromHandle((HGDIOBJ)::SendMessage(m_hWnd, WM_GETFONT, 0, 0)); }
    void SetFont(CFont* pFont, BOOL bRedraw = TRUE) { ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)((CGdiObject*)pFont)->GetSafeHandle(), bRedraw); }
    inline BOOL SetMenu(CMenu* pMenu);   // afxwin.inl, defined after CMenu
    static CWnd* __stdcall FromHandle(HWND hWnd);  // ordinal 2864 (MFC40: 2515, inferred: Score Kit CDIBStatic::OnCreate 0x00403d03)
    CWnd* GetParent() const { return CWnd::FromHandle(::GetParent(m_hWnd)); }  // afxwin2.inl (MFC 4.0: inline)
    HICON SetIcon(HICON hIcon, BOOL bBigIcon) { return (HICON)::SendMessage(m_hWnd, WM_SETICON, bBigIcon, (LPARAM)hIcon); }
    void GetWindowRect(LPRECT lpRect) const { ::GetWindowRect(m_hWnd, lpRect); }
    void GetClientRect(LPRECT lpRect) const { ::GetClientRect(m_hWnd, lpRect); }
    LRESULT Default();                   // ordinal 2379
    LRESULT SendMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0) { return ::SendMessage(m_hWnd, message, wParam, lParam); }  // afxwin2.inl
    // MFC40 ordinal 5142 (inferred: CMainFrame 0x00401ea0 / 0x00401f00 push hWnd, WM_PALETTECHANGED, wParam, 0, TRUE, FALSE; callee pops)
    static void __stdcall SendMessageToDescendants(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam, BOOL bDeep, BOOL bOnlyPerm);
    void SendMessageToDescendants(UINT message, WPARAM wParam = 0, LPARAM lParam = 0, BOOL bDeep = TRUE, BOOL bOnlyPerm = FALSE)
    {
        CWnd::SendMessageToDescendants(m_hWnd, message, wParam, lParam, bDeep, bOnlyPerm);  // afxwin2.inl
    }
    // afxwin.inl: the CWnd message handlers a class passes on to (each is Default(), MFC40 ordinal 2081)
    void OnSize(UINT, int, int) { Default(); }
    void OnLButtonDown(UINT, CPoint) { Default(); }
    void OnRButtonDown(UINT, CPoint) { Default(); }
    void OnChar(UINT, UINT, UINT) { Default(); }
    void OnSetFocus(CWnd*) { Default(); }
    void OnKillFocus(CWnd*) { Default(); }
    void OnTimer(UINT) { Default(); }  // emitted where a message map names it (CTipDlg: Creatures.exe 0x004115f0)
    void OnPaletteChanged(CWnd*) { Default(); }
    void OnInitMenu(CMenu*) { Default(); }
    void OnGetMinMaxInfo(MINMAXINFO*) { Default(); }
    BOOL OnQueryNewPalette() { return (BOOL)Default(); }
    BOOL OnEraseBkgnd(CDC*) { return (BOOL)Default(); }   // afxwin.inl (Score Kit CDIBStatic::OnEraseBkgnd 0x00403ed0's base call)
    void OnMouseMove(UINT, CPoint) { Default(); }
    // MFC40 ordinal 4593 (inferred; Science Kit queue groups 17-18 prep: CInjectPage::OnVScroll 0x0040af90's base call, an import, not the
    // afxwin.inl Default() inline: CWnd::OnVScroll reflects the message to the scroll bar control first)
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    void OnLButtonDblClk(UINT, CPoint) { Default(); }
    int OnCreate(LPCREATESTRUCT) { return (int)Default(); }  // Score Kit CPropSheet::OnCreate 0x00401c30's base call
    void OnPaint() { Default(); }                           // Score Kit CPropSheet::OnPaint 0x00401f60 (jmp Default)
    void OnSysCommand(UINT, LPARAM) { Default(); }          // afxwin2.inl (Observation CObservationDlg::OnSysCommand 0x004024c0's base call)
    void OnShowWindow(BOOL, UINT) { Default(); }            // Score Kit CPropSheet::OnShowWindow 0x00402940
    void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // MFC40 ordinal 4161 (inferred: Score Kit CScorePage::OnHScroll
                                                                      // 0x004092a0's base call; out of line in MFC 4.0)
    BOOL IsIconic() const { return ::IsIconic(m_hWnd); }    // afxwin2.inl
    BOOL PostMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0) { return ::PostMessage(m_hWnd, message, wParam, lParam); }  // afxwin2.inl
    // virtual in MFC (vtable +0x9c in MFC40); modelled non-virtual: a class overriding it declares its own virtual
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // MFC40 ordinal 5647 (CWnd::WindowProc)
#endif
    // virtual in MFC (vtable +0xa8 in MFC40); modelled non-virtual: a class overriding it declares its own virtual (CCertificatePage)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    void PostNcDestroy();  // MFC40 ordinal 4657 (inferred; CWnd::PostNcDestroy, the base Owner's Kit's CCertificatePage::PostNcDestroy calls)
#endif
    // virtual in MFC (vtable +0x70 in MFC40); modelled as an inline forwarding to the import (as CalcWindowRect below)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    void WinHelp(DWORD dwData, UINT nCmd = HELP_CONTEXT) { WinHelp_virtual(dwData, nCmd); }
#endif
    void WinHelp_virtual(DWORD dwData, UINT nCmd);  // CWnd::WinHelp, MFC40 ordinal 5649 (inferred; vtable +0x70)
    // afxwin2.inl inlines (MFC 4.0): the window's DC as a temporary CDC, timers, invalidation
    CDC* GetDC() { return CDC::FromHandle(::GetDC(m_hWnd)); }
    int ReleaseDC(CDC* pDC) { return ::ReleaseDC(m_hWnd, pDC->m_hDC); }
    UINT SetTimer(UINT nIDEvent, UINT nElapse, TIMERPROC lpfnTimer) { return (UINT)::SetTimer(m_hWnd, nIDEvent, nElapse, lpfnTimer); }
    BOOL KillTimer(int nIDEvent) { return ::KillTimer(m_hWnd, nIDEvent); }
    void Invalidate(BOOL bErase = TRUE) { ::InvalidateRect(m_hWnd, NULL, bErase); }
    void GetWindowText(CString& rString) const;   // ordinal 3874 (MFC40: 3383)
    CWnd* GetParentOwner() const;                 // ordinal 3496
    CWnd* GetDlgItem(int nID) const;              // MFC40 ordinal 2707
    void ScreenToClient(LPRECT lpRect) const  // afxwin2.inl (MFC40: inline)
    {
        ::ScreenToClient(m_hWnd, (POINT*)lpRect);
        ::ScreenToClient(m_hWnd, ((POINT*)lpRect) + 1);
    }
    DWORD GetStyle() const;                       // ordinal 3797
    DWORD GetExStyle() const;                     // ordinal 3138
    BOOL ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0);  // ordinal 4287
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                UINT nID, CCreateContext* pContext = NULL);  // ordinal 2124 (virtual in MFC; not overridden here)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL DestroyWindow();        // vtable +0x60, ordinal 2446
#endif
    void OnDestroy();                    // ordinal 6453
    BOOL CreateEx(DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle,
                  const RECT& rect, CWnd* pParentWnd, UINT nID, LPVOID lpParam = NULL);  // ordinal 6442
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void DoDataExchange(CDataExchange* pDX);  // vtable +0x88 (CWnd's is empty)
#endif
    BOOL CreateEx(DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, int x, int y, int nWidth,
                  int nHeight, HWND hWndParent, HMENU nIDorHMenu, LPVOID lpParam = NULL);  // MFC40 ordinal 1869
    void MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE);  // MFC40 ordinal 3786
    void MoveWindow(LPCRECT lpRect, BOOL bRepaint = TRUE)  // afxwin2.inl
    {
        MoveWindow(lpRect->left, lpRect->top, lpRect->right - lpRect->left, lpRect->bottom - lpRect->top, bRepaint);
    }
    enum AdjustType { adjustBorder = 0, adjustOutside = 1 };
    // virtual in MFC (vtable +0x64 in MFC40); modelled as an inline forwarding to the import so the drivers that define
    // CWnd's key function need not define it
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = adjustBorder) { CalcWindowRect_virtual(lpClientRect, nAdjustType); }
#endif
    void CalcWindowRect_virtual(LPRECT lpClientRect, UINT nAdjustType);  // CWnd::CalcWindowRect, MFC40 ordinal 1494 (vtable +0x64)
    BOOL UpdateData(BOOL bSaveAndValidate = TRUE);   // MFC40 ordinal 5610
    BOOL EnableWindow(BOOL bEnable = TRUE);          // MFC40 ordinal 2317
    int GetDlgCtrlID() const;                        // MFC40 ordinal 2704
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);  // MFC40 ordinal 3956 (ON_WM_CTLCOLOR)
    static const AFX_MSGMAP messageMap;  // data ordinal 4275
    HWND m_hWnd;            // +0x20
    HWND m_hWndOwner;       // +0x24
    UINT m_nFlags;          // +0x28
    WNDPROC m_pfnSuper;     // +0x2c
    int m_nModalResult;     // +0x30
    void* m_pDropTarget;    // +0x34 COleDropTarget*
    void* m_pCtrlCont;      // +0x38 COleControlContainer*
    void* m_pCtrlSite;      // +0x3c COleControlSite*
};

// CWindowDC (afxwin.h): acquires a window DC and releases it on destruction.
// Frame-type windows, tool / status bars and views (used by other applets).
class CWindowDC : public CDC {
public:
    HWND m_hWnd;
    explicit CWindowDC(CWnd* pWnd);  // MFC40 ordinal 505
    virtual ~CWindowDC();
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3260: `mov eax, <classCWindowDC>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3260
#endif
};

class CDataExchange;
class CControlBar : public CWnd {  // afxext.h (its members are counted in the derived classes' m_unknown40)
public:
    void EnableDocking(DWORD dwDockStyle);                         // MFC40 ordinal 2303
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D04): MFC40 CControlBar overrides and virtuals
    virtual BOOL DestroyWindow();                                           // +0x5c, MFC40 ordinal 2138
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x94, MFC40 ordinal 4693
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam); // +0x9c, MFC40 ordinal 5642
    virtual void PostNcDestroy();                                           // +0xa8, MFC40 ordinal 4650
    virtual SIZE CalcFixedLayout(BOOL bStretch, BOOL bHorz);               // +0xbc (CStatusBar: 1481, CToolBar: 1482)
    virtual SIZE CalcDynamicLayout(int nLength, DWORD nMode);              // +0xc0 (CStatusBar: 1476, CToolBar: 1477)
    virtual void OnUpdateCmdUI(class CFrameWnd* pTarget, BOOL bDisableIfNoHndler) = 0;  // +0xc4 (pure; CStatusBar: 4530, CToolBar: 4531)
    virtual void DelayShow(BOOL bShow);                                     // +0xc8, MFC40 ordinal 2090
    virtual BOOL IsVisible() const;                                         // +0xcc, MFC40 ordinal 3618
    virtual DWORD RecalcDelayShow(void* lpLayout);                          // +0xd0, MFC40 ordinal 4844
    virtual BOOL IsDockBar() const;                                         // +0xd4, MFC40 ordinal 3561
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle);      // +0xd8 (CStatusBar: 3848, CToolBar: 3849)
    virtual void DoPaint(CDC* pDC);                                         // +0xdc, MFC40 ordinal 2215
    virtual BOOL SetStatusText(int nHit);                                   // +0xe0, MFC40 ordinal 5451
#endif
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3121: `mov eax, <classCControlBar>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3121
#endif
};
#define CBRS_ALIGN_LEFT 0x1000L    // afxres.h control bar styles
#define CBRS_ALIGN_TOP 0x2000L
#define CBRS_ALIGN_RIGHT 0x4000L
#define CBRS_ALIGN_BOTTOM 0x8000L
#define CBRS_BORDER_TOP 0x0200L
#define CBRS_BOTTOM (CBRS_ALIGN_BOTTOM | CBRS_BORDER_TOP)
#define AFX_IDW_STATUS_BAR 0xE801
class CStatusBar : public CControlBar {  // 0x80 bytes (CControlBar members and the pane array not modelled)
public:
    BYTE m_unknown40[0x40];
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_BOTTOM, UINT nID = AFX_IDW_STATUS_BAR);  // MFC40 ordinal 1843
    CStatusBar();                                                  // MFC40 ordinal 476
    virtual ~CStatusBar();                                         // MFC40 ordinal 702
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D04): MFC40's own CStatusBar overrides (mfc40.dll's CStatusBar vtable 0x61b28184)
    virtual void OnUpdateCmdUI(class CFrameWnd* pTarget, BOOL bDisableIfNoHndler);  // +0xc4, MFC40 ordinal 4530
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2951
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4674
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3887
    virtual SIZE CalcFixedLayout(BOOL bStretch, BOOL bHorz);               // +0xbc, MFC40 ordinal 1481
    virtual SIZE CalcDynamicLayout(int nLength, DWORD nMode);              // +0xc0, MFC40 ordinal 1476
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle);      // +0xd8, MFC40 ordinal 3848
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);              // +0xe4, MFC40 ordinal 2265
#endif
    void GetItemRect(int nIndex, LPRECT lpRect) const;             // MFC40 ordinal 2876
    void GetPaneText(int nIndex, CString& rString) const;          // MFC40 ordinal 3033
    BOOL SetPaneText(int nIndex, LPCSTR lpszNewText, BOOL bUpdate = TRUE);  // MFC40 ordinal 5374
    void SetPaneStyle(int nIndex, UINT nStyle);                    // MFC40 ordinal 5373
    BOOL SetIndicators(const UINT* lpIDArray, int nIDCount);       // MFC40 ordinal 5314
    static const CRuntimeClass classCStatusBar;                    // MFC40 data ordinal 1685
    static const AFX_MSGMAP messageMap;                            // MFC40 data ordinal 3752
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3243: `mov eax, <classCStatusBar>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3243
#endif
};
#define ID_SEPARATOR 0          // afxres.h: a separator / stretchy pane in an indicator array
#define SBPS_NORMAL 0x0000      // afxext.h pane styles
#define SBPS_NOBORDERS 0x0100
#define SBPS_DISABLED 0x04000000
class CToolBar : public CControlBar {  // 0xa0 bytes (CControlBar members and the button data not modelled)
public:
    BYTE m_unknown40[0x60];
    CToolBar();                                                      // MFC40 ordinal 499
    virtual ~CToolBar();                                             // MFC40 ordinal 713
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D04): MFC40's own CToolBar overrides (mfc40.dll's CToolBar vtable 0x61b27dc4)
    virtual void OnUpdateCmdUI(class CFrameWnd* pTarget, BOOL bDisableIfNoHndler);  // +0xc4, MFC40 ordinal 4531
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2954
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4664
    virtual int OnToolHitTest(CPoint point, void* pTI) const;              // +0x68, MFC40 ordinal 4509
    virtual SIZE CalcFixedLayout(BOOL bStretch, BOOL bHorz);               // +0xbc, MFC40 ordinal 1482
    virtual SIZE CalcDynamicLayout(int nLength, DWORD nMode);              // +0xc0, MFC40 ordinal 1477
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle);      // +0xd8, MFC40 ordinal 3849
    virtual void GetItemRect(int nIndex, LPRECT lpRect) const;              // +0xe4, MFC40 ordinal 2877
#endif
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID);          // MFC40 ordinal 1846 (afxext.h defaults: WS_CHILD | WS_VISIBLE | CBRS_TOP, AFX_IDW_TOOLBAR)
    BOOL LoadBitmap(LPCSTR lpszResourceName);                        // MFC40 ordinal 3643
    BOOL LoadBitmap(UINT nIDResource) { return LoadBitmap(MAKEINTRESOURCE(nIDResource)); }
    BOOL SetButtons(const UINT* lpIDArray, int nIDCount);            // MFC40 ordinal 5214
    void SetButtonInfo(int nIndex, UINT nID, UINT nStyle, int iImage);  // MFC40 ordinal 5213
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void GetItemRect(int nIndex, LPRECT lpRect) const;       // vtable +0xe4, MFC40 ordinal 2877
#endif
    static const CRuntimeClass classCToolBar;                        // MFC40 data ordinal 1693
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3251: `mov eax, <classCToolBar>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3251
#endif
};
#define TBBS_BUTTON 0x0000     // afxext.h button styles
#define TBBS_SEPARATOR 0x0001
#define TBBS_CHECKBOX 0x0002
#define FWS_ADDTOTITLE 0x00008000L  // afxwin.h frame window style: the document name is added to the caption
class CDocument;
class CView;
class CFrameWnd : public CWnd {  // 0xc0 bytes (members not modelled)
public:
    BYTE m_unknown40[0x80];
    CFrameWnd();                                                     // MFC40 ordinal 351
    virtual ~CFrameWnd();                                            // MFC40 ordinal 600
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D04 / F05): MFC40 virtual layout (mfc40.dll's CFrameWnd vtable 0x61b27004, #351)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4668
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3909
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2930
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);                   // +0x7c, MFC40 ordinal 3917
    virtual void BeginModalState();                                         // +0x8c, MFC40 ordinal 1445
    virtual void EndModalState();                                           // +0x90, MFC40 ordinal 2324
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x94, MFC40 ordinal 4696
    virtual void PostNcDestroy();                                           // +0xa8, MFC40 ordinal 4653
    virtual BOOL IsFrameWnd() const;                                        // +0xb4, MFC40 ordinal 3577
    virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext);  // +0xbc, MFC40 ordinal 3647
    virtual CDocument* GetActiveDocument();                                 // +0xc0, MFC40 ordinal 2527
    virtual CFrameWnd* GetActiveFrame();                                    // +0xc4, MFC40 ordinal 2528
    virtual void GetMessageString(UINT nID, CString& rMessage) const;       // +0xc8, MFC40 ordinal 2962
    virtual void RecalcLayout(BOOL bNotify = TRUE);                         // +0xcc, MFC40 ordinal 4845
    virtual void ActivateFrame(int nCmdShow = -1);                          // +0xd0, MFC40 ordinal 862
    virtual void OnSetPreviewMode(BOOL bPreview, void* pModeStuff);         // +0xd4, MFC40 ordinal 4463
    virtual CWnd* GetMessageBar();                                          // +0xd8, MFC40 ordinal 2913
    virtual BOOL NegotiateBorderSpace(UINT nBorderCmd, LPRECT lpRectBorder);  // +0xdc, MFC40 ordinal 3790
    virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);  // +0xe0, MFC40 ordinal 3947
    virtual void OnUpdateFrameTitle(BOOL bAddToTitle);                      // +0xe4, MFC40 ordinal 4548
    virtual void OnUpdateFrameMenu(HMENU hMenuAlt);                         // +0xe8, MFC40 ordinal 4545
    virtual HACCEL GetDefaultAccelerator();                                 // +0xec, MFC40 ordinal 2676
    virtual void DelayUpdateFrameMenu(HMENU hMenuAlt);                      // +0xf0, MFC40 ordinal 2091
    virtual void ExitHelpMode();                                            // +0xf4, MFC40 ordinal 2388
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                  // vtable +0x60, MFC40 ordinal 4668
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void GetMessageString(UINT nID, CString& rMessage) const;  // vtable +0xc8, MFC40 ordinal 2962
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void OnUpdateFrameMenu(HMENU hMenuAlt);                  // vtable +0xd0, MFC40 ordinal 862
#endif
    void EnableDocking(DWORD dwDockStyle);                           // MFC40 ordinal 2304
    void DockControlBar(CControlBar* pBar, UINT nDockBarID = 0, LPCRECT lpRect = NULL);  // MFC40 ordinal 2181
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                     // MFC40 ordinal 3938 (WM_CREATE)
    void OnClose();                                                  // MFC40 ordinal 3896 (WM_CLOSE)
    void OnPaletteChanged(CWnd* pFocusWnd);                          // MFC40 ordinal 4333 (WM_PALETTECHANGED)
    void OnHelp();                                                   // MFC40 ordinal 4145 (the main frame maps four help ids to it; name a guess)
    void OnDestroy();                                                // MFC40 ordinal 3976 (inferred; WM_DESTROY, Hatchery CMainFrame::OnDestroy's last call)
    CView* GetActiveView() const;                                    // MFC40 ordinal 2533 (inferred; Hatchery CMainFrame::OnQueryNewPalette)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual CDocument* GetActiveDocument();                          // vtable +0xc0, MFC40 ordinal 2527 (inferred; next to +0xc4 GetActiveFrame 2528)
#endif
    static const CRuntimeClass classCFrameWnd;                       // MFC40 data ordinal 1599
    static const AFX_MSGMAP messageMap;                              // MFC40 data ordinal 3731
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3157: `mov eax, <classCFrameWnd>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3157
#endif
};
class CDocument;
class CScrollBar : public CWnd {  // afxwin.h: constructed inline (CWnd() + its vtable, Score Kit 0x0040ac38: slot 0 GetRuntimeClass MFC40
                                 // 3232, slot 1 the scalar deleting destructor 0x004093b0), destroyed by the import; afxwin2.inl inlines
public:
    CScrollBar() {}
    virtual ~CScrollBar();
#ifdef _MSC_VER  // xpvalidate KD03: MFC40's own override (mfc40.dll #3232: `mov eax, <classCScrollBar>; ret`), slot 0 of
    // the kit's vtable copy (Score Kit 0x0040ac38)
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3232
#endif  // MFC40 ordinal 689 (inferred: Score Kit CScorePage's member +0x968, funclet 0x00407ac4)
    int GetScrollPos() const { return ::GetScrollPos(m_hWnd, SB_CTL); }
    int SetScrollPos(int nPos, BOOL bRedraw = TRUE) { return ::SetScrollPos(m_hWnd, SB_CTL, nPos, bRedraw); }
    void GetScrollRange(int* lpMinPos, int* lpMaxPos) const { ::GetScrollRange(m_hWnd, SB_CTL, lpMinPos, lpMaxPos); }
    void SetScrollRange(int nMinPos, int nMaxPos, BOOL bRedraw = TRUE) { ::SetScrollRange(m_hWnd, SB_CTL, nMinPos, nMaxPos, bRedraw); }
};
class CView : public CWnd {  // 0x44 bytes
public:
    CDocument* m_pDocument;                          // +0x40
    CView();                                         // MFC40 ordinal 503
    virtual ~CView();                                // MFC40 ordinal 719
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D04): MFC40 virtual layout (mfc40.dll's CView vtable 0x61b2bb5c, #503)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4676
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3913
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2959
    virtual void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = 0 /* adjustBorder */);  // +0x64, MFC40 ordinal 1493
    virtual CScrollBar* GetScrollBarCtrl(int nBar) const;                   // +0x6c, MFC40 ordinal 3267
    virtual void PostNcDestroy();                                           // +0xa8, MFC40 ordinal 4656
    virtual BOOL IsSelected(const CObject* pDocItem) const;                 // +0xbc, MFC40 ordinal 3606
    virtual BOOL OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll = TRUE);  // +0xc0, MFC40 ordinal 4414
    virtual BOOL OnScrollBy(SIZE sizeScroll, BOOL bDoScroll = TRUE);        // +0xc4, MFC40 ordinal 4417
    virtual DWORD OnDragEnter(void* pDataObject, DWORD dwKeyState, CPoint point);  // +0xc8, MFC40 ordinal 4000
    virtual DWORD OnDragOver(void* pDataObject, DWORD dwKeyState, CPoint point);   // +0xcc, MFC40 ordinal 4005
    virtual void OnDragLeave();                                             // +0xd0, MFC40 ordinal 4002
    virtual BOOL OnDrop(void* pDataObject, DWORD dropEffect, CPoint point); // +0xd4, MFC40 ordinal 4019
    virtual DWORD OnDropEx(void* pDataObject, DWORD dropDefault, DWORD dropList, CPoint point);  // +0xd8, MFC40 ordinal 4021
    virtual DWORD OnDragScroll(DWORD dwKeyState, CPoint point);             // +0xdc, MFC40 ordinal 4007
    virtual void OnPrepareDC(CDC* pDC, void* pInfo = NULL);                 // +0xe0, MFC40 ordinal 4348
    virtual void OnInitialUpdate();                                         // +0xe4, MFC40 ordinal 4186
    virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);  // +0xe8, MFC40 ordinal 3833
    virtual void OnActivateFrame(UINT nState, CFrameWnd* pFrameWnd);        // +0xec, MFC40 ordinal 3826
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);    // +0xf0, MFC40 ordinal 4521
    virtual void OnDraw(CDC* pDC) = 0;                                      // +0xf4 (pure)
    virtual BOOL OnPreparePrinting(void* pInfo);                            // +0xf8, MFC40 ordinal 4350
    virtual void OnBeginPrinting(CDC* pDC, void* pInfo);                    // +0xfc, MFC40 ordinal 3853
    virtual void OnPrint(CDC* pDC, void* pInfo);                            // +0x100, MFC40 ordinal 4357
    virtual void OnEndPrinting(CDC* pDC, void* pInfo);                      // +0x104, MFC40 ordinal 4064
    virtual void OnEndPrintPreview(CDC* pDC, void* pInfo, POINT point, void* pView);  // +0x108, MFC40 ordinal 4065
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x60, MFC40 ordinal 4676
#endif
    int OnCreate(LPCREATESTRUCT lpCreateStruct);     // MFC40 ordinal 3944 (inferred: Hatchery CHatcheryView::OnCreate 0x00404db0's base call)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void OnInitialUpdate();                  // vtable +0xe4, MFC40 ordinal 4186
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void OnDraw(CDC* pDC) = 0;               // vtable +0xf4
#endif
    static const CRuntimeClass classCView;           // MFC40 data ordinal 1700
    static const AFX_MSGMAP messageMap;              // MFC40 data ordinal 3760
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3258: `mov eax, <classCView>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3258
#endif
};

// CButton (afxwin.h): constructed inline (CWnd() + its vtable), destroyed by the import.
// Buttons, dialogs and the file open / save dialog.
class CButton : public CWnd {
public:
    CButton() {}
    virtual ~CButton();  // ordinal 609 (MFC40: 542, inferred)
    BOOL Create(LPCSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // ordinal 2078
    int GetCheck() const { return (int)::SendMessage(m_hWnd, BM_GETCHECK, 0, 0); }
    void SetCheck(int nCheck) { ::SendMessage(m_hWnd, BM_SETCHECK, nCheck, 0); }
#ifdef _MSC_VER  // xpvalidate KF01: CButton's own virtuals (the kits' CButton vtable copies, e.g. Owner's Kit 0x0040e4d0 +0xbc = thunk of MFC40 #2255)
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3879 (Breeder's Kit copy 0x0040f220)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);              // +0xbc, MFC40 ordinal 2255
#endif
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3113: `mov eax, <classCButton>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3113
#endif
};

// CBitmapButton (afxext.h, MFC 4.0; Injector ticks 13 / 14, CObjectInjectorDlg's two buttons): a CButton with four CBitmap members,
// constructed inline (CButton() + the four CBitmap() + its vtable, Injector 0x0040b388; GetRuntimeClass MFC40 3111), its destructor implicit
// (Injector's out-of-line copy 0x00404000: ~CBitmap x4, then ~CButton MFC40 542).
class CBitmapButton : public CButton {  // 0x60 bytes
public:
    CBitmap m_bitmap;          // +0x40
    CBitmap m_bitmapSel;       // +0x48
    CBitmap m_bitmapFocus;     // +0x50
    CBitmap m_bitmapDisabled;  // +0x58
    CBitmapButton() {}
    BOOL AutoLoad(UINT nID, CWnd* pParent);  // MFC40 ordinal 1440 (inferred)
#ifdef _MSC_VER  // xpvalidate KF01: CBitmapButton's override (Owner's Kit's copy 0x0040e650 +0xbc = thunk of MFC40 #2254)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);              // +0xbc, MFC40 ordinal 2254
#endif
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3111: `mov eax, <classCBitmapButton>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3111
#endif
};

class CDialog : public CWnd {  // afxwin.h, 0x60 bytes (m_nIDHelp, the template, m_pParentWnd, ... not modelled)
public:
    BYTE m_dialogData[0x60 - 0x40];
    CDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);  // MFC40 ordinal 315
    virtual ~CDialog();                                 // MFC40 ordinal 570
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D04): MFC40 virtual layout (mfc40.dll's CDialog vtable 0x61b29e6c, #315)
    virtual CRuntimeClass* GetRuntimeClass() const;                         // +0x00, MFC40 ordinal 3134 (returns classCDialog)
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3907
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2923
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x94, MFC40 ordinal 4694
    virtual BOOL CheckAutoCenter();                                         // +0xb0, MFC40 ordinal 1539
    virtual BOOL SetOccDialogInfo(void* pOccDialogInfo);                    // +0xb8, MFC40 ordinal 5360
    virtual int DoModal();                                                  // +0xbc, MFC40 ordinal 2199
    virtual BOOL OnInitDialog();                                            // +0xc0, MFC40 ordinal 4173
    virtual void OnSetFont(CFont* pFont);                                   // +0xc4, MFC40 ordinal 4450
    virtual void OnOK();                                                    // +0xc8, MFC40 ordinal 4312
    virtual void OnCancel();                                                // +0xcc, MFC40 ordinal 3859
    virtual void PreInitDialog();                                           // +0xd0, MFC40 ordinal 4681
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual int DoModal();                              // MFC40 ordinal 2199
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnInitDialog();                        // vtable +0xc4, MFC40 ordinal 4173
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void OnOK();                                // MFC40 ordinal 4312
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void OnCancel();                            // MFC40 ordinal 4304?
#endif
    static const AFX_MSGMAP messageMap;                 // MFC40 data ordinal 3724
};
class CFileDialog : public CDialog {  // afxdlgs.h (MFC 4.0; CCommonDialog adds no data), m_ofn at +0x60
public:
    OPENFILENAME m_ofn;  // +0x60 (lpstrTitle at +0x90)
    // then m_bOpenFileDialog, m_strFilter, m_szFileTitle, m_szFileName, ... (not modelled; the object is 0x1fc bytes)
#ifdef _MSC_VER  // xpvalidate KF14 (the game's D16): the rest of MFC40's object, so a local CFileDialog has room for what
    // the constructor (#341) writes (this+0xb0 .. this+0x1f8; m_szFileName at +0xf4). Injector.exe BrowseFile 0x00402f80 reserves
    // it (`sub esp, 0x20c`, the object at [ebp-0x218]); without it the object was 0xb8 bytes and #341 / DoModal wrote over the
    // caller's frame (k2 seq 57 with callbacks: ERROR, strcpy to the overwritten fileName "C:\P" 0x505c3a43)
    BYTE m_unknownAfterOfn[0x1fc - 0x60 - sizeof(OPENFILENAME)];
#endif
    CFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt = NULL, LPCSTR lpszFileName = NULL,
                DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, LPCSTR lpszFilter = NULL, CWnd* pParentWnd = NULL);  // MFC40 341
    virtual int DoModal();          // MFC40 2200 (called directly on a local)
    CString GetPathName() const;    // MFC40 3046
#ifdef _MSC_VER
    // xpvalidate KF14 (the game's F12): MFC40's m_strFilter (a CString at +0xb0) is destroyed by the implicit inline
    // ~CFileDialog: Injector.exe 0x00403100 (BrowseFile's local, funclet 0x004030f4) `mov ecx, [ebp-0x10]; add ecx, 0xb0; call
    // ~CString (#706)`, then the base destructor. The SDK's OPENFILENAME is 0x58 bytes (MFC 4.0's 0x4c), so the member is
    // named by offset
    ~CFileDialog();  // defined after CString (below)
#endif
};
#ifdef _MSC_VER
static_assert(sizeof(CFileDialog) == 0x1fc, "CFileDialog: MFC40 object size (xpvalidate KF14)");
#endif
void __stdcall DDX_Check(CDataExchange* pDX, int nIDC, int& value);      // MFC40 ordinal 2007
void __stdcall DDX_Text(CDataExchange* pDX, int nIDC, CString& value);   // MFC40 ordinal 2072
void __stdcall DDX_Text(CDataExchange* pDX, int nIDC, int& value);       // MFC40 ordinal 2064 (inferred: the int overload; Injector ticks 13 / 14)
void __stdcall DDV_MaxChars(CDataExchange* pDX, const CString& value, int nChars);  // MFC40 ordinal 1996
void __stdcall DDV_MinMaxInt(CDataExchange* pDX, int value, int minVal, int maxVal);  // MFC40 ordinal 2001 (inferred; CPregnancyPage::DoDataExchange 0x004026d0, ticks 16-17 prep)

// CDialog / CPropertyPage (afxdlgs.h, MFC 4.0: 0x8c bytes, Score Kit CCoverPage / CScorePage put their first member at +0x8c):
// the CDialog members (+0x40..+0x5f) and the page's caption (+0x88) are not modelled; the Win95 PROPSHEETPAGE m_psp (+0x60, 0x28
// bytes) is (CCoverPage::Setup sets PSP_USETITLE | PSP_USEHICON, pszTitle and hIcon).
// One tab page of a property sheet (each Science Kit page derives from it).
class CPropertyPage : public CWnd {  // 0x8c bytes (MFC 4.0)
public:
    BYTE m_dialogData[0x60 - 0x40];
    struct {
        DWORD dwSize;         // +0x60
        DWORD dwFlags;        // +0x64 PSP_*
        HINSTANCE hInstance;  // +0x68
        LPCSTR pszTemplate;   // +0x6c
        HICON hIcon;          // +0x70 (with PSP_USEHICON)
        LPCSTR pszTitle;      // +0x74 (with PSP_USETITLE)
        void* pfnDlgProc;     // +0x78
        LPARAM lParam;        // +0x7c
        void* pfnCallback;    // +0x80
        UINT* pcRefParent;    // +0x84
    } m_psp;
    BYTE m_pageData[0x8c - 0x88];  // m_strCaption (not modelled)
    CPropertyPage();                                       // ordinal 491
    CPropertyPage(UINT nIDTemplate, UINT nIDCaption = 0);  // ordinal 489 (MFC40: 439, inferred: Score Kit CCoverPage 0x004035f0)
    void Construct(UINT nIDTemplate, UINT nIDCaption = 0);  // ordinal 2038 (for pages constructed as members)
    virtual ~CPropertyPage();                              // ordinal 768 (MFC40: 675, inferred)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40 CPropertyPage virtual layout (mfc40.dll's vtable 0x61b2a0b4, constructor #439: CDialog's
    // slots + 8 of its own); the shim derives it from CWnd, so the CDialog slots are declared here with CDialog's ordinals (MFC 4.0's
    // CPropertyPage does not override OnInitDialog / OnSetFont / DoModal: the slots hold #4173 / #4450 / #2199)
    virtual CRuntimeClass* GetRuntimeClass() const;                         // +0x00, MFC40 ordinal 3220 (returns classCPropertyPage)
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3907 (CDialog's)
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2944
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0x80, MFC40 ordinal 4294
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x94, MFC40 ordinal 4701
    virtual BOOL CheckAutoCenter();                                         // +0xb0, MFC40 ordinal 1539 (CDialog's)
    virtual BOOL SetOccDialogInfo(void* pOccDialogInfo);                    // +0xb8, MFC40 ordinal 5360
    virtual int DoModal();                                                  // +0xbc, MFC40 ordinal 2199
    virtual BOOL OnInitDialog();                                            // +0xc0, MFC40 ordinal 4173
    virtual void OnSetFont(CFont* pFont);                                   // +0xc4, MFC40 ordinal 4450
    virtual void OnOK();                                                    // +0xc8, MFC40 ordinal 4313
    virtual void OnCancel();                                                // +0xcc, MFC40 ordinal 3860
    virtual void PreInitDialog();                                           // +0xd0, MFC40 ordinal 4681 (CDialog's)
    virtual BOOL OnApply();                                                 // +0xd4, MFC40 ordinal 3842
    // xpvalidate KD04: the slot is declared under another name so that CMonitorPage::OnReset (0x00405b00, the BN_CLICKED
    // 0x40e handler, not virtual in the original) does not override it: ScienceKit.exe's CMonitorPage vtable keeps MFC40's
    // #4402 at +0xd8 (thunk 0x004109ce), the name MFC 4.0 gives the slot is OnReset
    virtual void OnPropertyPageReset();                                     // +0xd8, MFC40 ordinal 4402 (CPropertyPage::OnReset)
    virtual BOOL OnSetActive();                                             // +0xdc, MFC40 ordinal 4429
    virtual BOOL OnKillActive();                                            // +0xe0, MFC40 ordinal 4205
    virtual BOOL OnQueryCancel();                                           // +0xe4, MFC40 ordinal 4362
    virtual LRESULT OnWizardBack();                                         // +0xe8, MFC40 ordinal 4605
    virtual LRESULT OnWizardNext();                                         // +0xec, MFC40 ordinal 4607
    virtual BOOL OnWizardFinish();                                          // +0xf0, MFC40 ordinal 4606
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnInitDialog();                           // MFC40 vtable +0xc0, CDialog::OnInitDialog ordinal 4173
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnSetActive();                            // MFC40 vtable +0xdc, ordinal 4429 (inferred)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnKillActive();                           // MFC40 vtable +0xe0, ordinal 4205 (inferred)
#endif
    // virtual in MFC (CDialog, vtable +0xc4 in MFC40); modelled non-virtual: a class overriding it declares its own virtual
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    void OnSetFont(CFont* pFont);                          // CDialog::OnSetFont, MFC40 ordinal 4450 (inferred)
#endif
    // MFC 4.0: the WM_DESTROY base handler is CWnd's afxwin2.inl inline Default() (as CPropertySheet's below)
    void OnDestroy() { Default(); }
    static const CRuntimeClass classCPropertyPage;         // data ordinal 1907 (MFC40: 1662, inferred)
    static const AFX_MSGMAP messageMap;                    // data ordinal 4258 (MFC40: 3745, inferred)
};

// Member controls (afxwin.h / afxcmn.h): constructed inline (CWnd() + their vtable), destroyed by the imports.
// Standard controls: combo box, list box, static text, edit box, spin
// button, slider (trackbar), rich edit, list view; and the Windows message
// numbers the kit sends to them.
class CComboBox : public CWnd {
public:
    CComboBox() {}
    virtual ~CComboBox();  // ordinal 616 (MFC40: 548)
    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // MFC40 ordinal 1808
    void GetLBText(int nIndex, CString& rString) const;                     // MFC40 ordinal 2890
    int GetCount() const { return (int)::SendMessage(m_hWnd, CB_GETCOUNT, 0, 0); }
    int FindStringExact(int nIndexStart, LPCSTR lpszFind) const { return (int)::SendMessage(m_hWnd, CB_FINDSTRINGEXACT, nIndexStart, (LPARAM)lpszFind); }
    int DeleteString(UINT nIndex) { return (int)::SendMessage(m_hWnd, CB_DELETESTRING, nIndex, 0); }
    int InsertString(int nIndex, LPCSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_INSERTSTRING, nIndex, (LPARAM)lpszString); }
    void ResetContent() { ::SendMessage(m_hWnd, CB_RESETCONTENT, 0, 0); }
    int AddString(LPCSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_ADDSTRING, 0, (LPARAM)lpszString); }
    int SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, CB_SETCURSEL, nSelect, 0); }
    int GetCurSel() const { return (int)::SendMessage(m_hWnd, CB_GETCURSEL, 0, 0); }  // afxwin2.inl (Science Kit CMonitorPage)
    int GetLBText(int nIndex, LPSTR lpszText) const { return (int)::SendMessage(m_hWnd, CB_GETLBTEXT, nIndex, (LPARAM)lpszText); }  // afxwin2.inl
#ifdef _MSC_VER  // xpvalidate KF01: CComboBox's own virtuals (Science Kit's copy 0x004125d8, thunks of the MFC40 ordinals below)
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3881
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);              // +0xbc, MFC40 ordinal 2258
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);     // +0xc0, MFC40 ordinal 3709
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);      // +0xc4, MFC40 ordinal 1752
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);        // +0xc8, MFC40 ordinal 2112
#endif
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3120: `mov eax, <classCComboBox>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3120
#endif
};
class CListBox : public CWnd {  // vtable 0x00432a10 in Creatures 1 (its scalar deleting destructor 0x004051e0)
public:
    CListBox() {}
    virtual ~CListBox();  // MFC40 ordinal 606
    int GetCurSel() const { return (int)::SendMessage(m_hWnd, LB_GETCURSEL, 0, 0); }
    int SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, LB_SETCURSEL, nSelect, 0); }
    int AddString(LPCSTR lpszItem) { return (int)::SendMessage(m_hWnd, LB_ADDSTRING, 0, (LPARAM)lpszItem); }
#ifdef _MSC_VER  // xpvalidate KF01 (the game's D04): CListBox's own virtuals (Creatures.exe's copy 0x00432a10)
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3884
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);              // +0xbc, MFC40 ordinal 2261
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);     // +0xc0, MFC40 ordinal 3710
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);      // +0xc4, MFC40 ordinal 1753
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);        // +0xc8, MFC40 ordinal 2114
    virtual int VKeyToItem(UINT nKey, UINT nIndex);                        // +0xcc, MFC40 ordinal 5639
    virtual int CharToItem(UINT nKey, UINT nIndex);                        // +0xd0, MFC40 ordinal 1535
#endif
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3162: `mov eax, <classCListBox>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3162
#endif
};
class CStatic : public CWnd {  // afxwin.h (MFC 4.0: no message map of its own, CStatic::messageMap is CWnd::messageMap)
public:
    CStatic() {}
    virtual ~CStatic();  // ordinal 795 (MFC40: 701, inferred: Score Kit CDIBStatic's destructor 0x00403b70 / funclet 0x00403b48)
    BOOL Create(LPCSTR lpszText, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID = 0xffff);  // MFC40 ordinal 1842 (inferred:
                                                   // Score Kit CDIBStatic::Create 0x00403ee0; not virtual in MFC 4.0)
    static const CRuntimeClass classCStatic;  // MFC40 data ordinal 1684 (inferred: Score Kit CDIBStatic's _GetBaseClass 0x00403a50)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3242: `mov eax, <classCStatic>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3242
#endif
};
// CEdit (afxwin.h, MFC 4.0; Funeral Kit tick 16, CGravePage m_edit +0x13c, CPhotoPage +0x4dc): constructed inline (CWnd() + its vtable
// 0x0040e260, slot 0 = GetRuntimeClass MFC40 3145, inferred), destroyed by the import; Create is not virtual in MFC 4.0.
class CEdit : public CWnd {
public:
    CEdit() {}
    virtual ~CEdit();  // MFC40 ordinal 582 (inferred)
    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // MFC40 ordinal 1817 (inferred)
    void LimitText(int nChars = 0) { ::SendMessage(m_hWnd, EM_LIMITTEXT, nChars, 0); }  // afxwin2.inl (Observation COptionsPage::OnInitDialog)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3145: `mov eax, <classCEdit>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3145
#endif
};
#ifndef UDM_SETRANGE  // commctrl.h
#define UDM_SETRANGE 0x0465  // WM_USER + 101
#endif
// CSpinButtonCtrl (afxcmn.h, MFC 4.0; Observation tick 10, COptionsPage m_spin +0x98): constructed inline (CWnd() + its vtable 0x004081d8,
// slot 0 = GetRuntimeClass MFC40 3240, inferred), destroyed by the import (699, inferred); SetRange is the afxcmn.inl inline.
class CSpinButtonCtrl : public CWnd {
public:
    CSpinButtonCtrl() {}
    virtual ~CSpinButtonCtrl();  // MFC40 ordinal 699 (inferred)
    void SetRange(int nLower, int nUpper) { ::SendMessage(m_hWnd, UDM_SETRANGE, 0, MAKELPARAM(nUpper, nLower)); }  // afxcmn.inl
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3240: `mov eax, <classCSpinButtonCtrl>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3240
#endif
};
#ifndef TBM_GETPOS  // commctrl.h (trackbar)
#define TBM_GETPOS 0x0400      // WM_USER
#define TBM_SETPOS 0x0405      // WM_USER + 5
#define TBM_SETTICFREQ 0x0414  // WM_USER + 20
#endif
#ifndef CB_GETCURSEL  // winuser.h
#define CB_GETCURSEL 0x0147
#endif
#ifndef CB_INSERTSTRING  // winuser.h
#define CB_INSERTSTRING 0x014A
#endif
// CSliderCtrl (afxcmn.h, MFC 4.0; Science Kit queue groups 17-18 prep, CInjectPage m_slider +0xa38): constructed inline (CWnd() + its
// vtable 0x004130d0, slot 0 = GetRuntimeClass MFC40 3237, slot 1 the inline scalar deleting destructor copy 0x0040b080), destroyed by the
// import (696, inferred); SetRange is an import (5415, inferred), GetPos / SetPos / SetTicFreq the afxcmn.inl inlines (TBM_GETPOS /
// TBM_SETPOS / TBM_SETTICFREQ; CInjectPage sends them through ::SendMessage on m_hWnd).
class CSliderCtrl : public CWnd {
public:
    CSliderCtrl() {}
    virtual ~CSliderCtrl();  // MFC40 ordinal 696 (inferred)
    void SetRange(int nMin, int nMax, BOOL bRedraw = FALSE);  // MFC40 ordinal 5415 (inferred)
    int GetPos() const { return (int)::SendMessage(m_hWnd, TBM_GETPOS, 0, 0L); }
    void SetPos(int nPos) { ::SendMessage(m_hWnd, TBM_SETPOS, TRUE, nPos); }
    void SetTicFreq(int nFreq) { ::SendMessage(m_hWnd, TBM_SETTICFREQ, nFreq, 0L); }
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3237: `mov eax, <classCSliderCtrl>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3237
#endif
};
class CRichEditCtrl : public CWnd {
public:
    CRichEditCtrl() {}
    virtual ~CRichEditCtrl();  // ordinal 781
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3229: `mov eax, <classCRichEditCtrl>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3229
#endif
};
void __stdcall DDX_Control(CDataExchange* pDX, int nIDC, CWnd& rControl);  // ordinal 2302 (MFC40: 2008)
#ifndef LVM_SETEXTENDEDLISTVIEWSTYLE  // commctrl.h
#define LVM_SETEXTENDEDLISTVIEWSTYLE 0x1036
#define LVM_GETEXTENDEDLISTVIEWSTYLE 0x1037
#define LVS_EX_HEADERDRAGDROP 0x10
#define LVS_EX_FULLROWSELECT 0x20
#define LVIF_TEXT 0x0001
#define LVCFMT_LEFT 0x0000
#endif
// LV_COLUMN / LV_ITEM as the commctrl.h of MFC 4.0's time defined them (1995/96, before _WIN32_IE 0x0300 added iImage / iOrder and
// iIndent): 0x18 / 0x24 bytes (Observation tick 11-12, CDetailsPage m_column +0x94 / m_item +0xac). Today's headers declare larger
// structs under the same names, so these carry their own.
struct LV_COLUMN40 {
    UINT mask;       // +0x00 LVCF_*
    int fmt;         // +0x04 LVCFMT_*
    int cx;          // +0x08
    LPSTR pszText;   // +0x0c
    int cchTextMax;  // +0x10
    int iSubItem;    // +0x14
};
struct LV_ITEM40 {
    UINT mask;       // +0x00 LVIF_*
    int iItem;       // +0x04
    int iSubItem;    // +0x08
    UINT state;      // +0x0c
    UINT stateMask;  // +0x10
    LPSTR pszText;   // +0x14
    int cchTextMax;  // +0x18
    int iImage;      // +0x1c
    LPARAM lParam;   // +0x20
};
class CImageList;
class CListCtrl : public CWnd {
public:
    CListCtrl() {}
    virtual ~CListCtrl();  // ordinal 693 (MFC40: 607, inferred)
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }
    int InsertColumn(int nCol, LPCSTR lpszColumnHeading, int nFormat = LVCFMT_LEFT, int nWidth = -1,
                     int nSubItem = -1);  // ordinal 3996
    int InsertItem(UINT nMask, int nItem, LPCSTR lpszItem, UINT nState, UINT nStateMask, int nImage,
                   LPARAM lParam);  // ordinal 3998
    BOOL SetItemText(int nItem, int nSubItem, LPCSTR lpszText);  // ordinal 6907
    // MFC 4.0 (Observation tick 11-12, CDetailsPage): the two out-of-line members it imports and the afxcmn.inl inlines it uses
    // (SendMessageA to m_hWnd; defined below, after CImageList and the LVM_ constants)
    CString GetItemText(int nItem, int nSubItem) const;  // MFC40 ordinal 2883 (inferred; hidden CString result)
    BOOL SetItem(int nItem, int nSubItem, UINT nMask, LPCSTR lpszItem, int nImage, UINT nState, UINT nStateMask,
                 LPARAM lParam);  // MFC40 ordinal 5319 (inferred)
    int GetItemCount() const;                                      // LVM_GETITEMCOUNT
    CImageList* SetImageList(CImageList* pImageList, int nImageList);  // LVM_SETIMAGELIST, CImageList::FromHandle of the old one
    int InsertColumn(int nCol, const LV_COLUMN40* pColumn);        // LVM_INSERTCOLUMN (wParam nCol)
    int InsertItem(const LV_ITEM40* pItem);                        // LVM_INSERTITEM
    BOOL SetItem(const LV_ITEM40* pItem);                          // LVM_SETITEM
    BOOL DeleteItem(int nItem);                                    // LVM_DELETEITEM (wParam nItem)
#ifdef _MSC_VER  // xpvalidate KF01: CListCtrl's own virtuals (Observation's copy 0x00408c88, thunks of the MFC40 ordinals below)
    virtual const AFX_MSGMAP* GetMessageMap() const;                       // +0x30, MFC40 ordinal 2931
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3885
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);              // +0xbc, MFC40 ordinal 2262
#endif
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3163: `mov eax, <classCListCtrl>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3163
#endif
};

// CPropertySheet (afxdlgs.h): the page array, caption and flags are not modelled; the PROPSHEETHEADER m_psh (+0x40, the
// Win95 header, 0x28 bytes) is (Score Kit's CPropSheet sets PSH_USEHICON and hIcon).
// The tabbed property sheet (the Science Kit's main window derives from it).
class CPropertySheet : public CWnd {  // 0x8c bytes
public:
    struct {
        DWORD dwSize;         // +0x40
        DWORD dwFlags;        // +0x44 PSH_*
        HWND hwndParent;      // +0x48
        HINSTANCE hInstance;  // +0x4c
        HICON hIcon;          // +0x50 (with PSH_USEHICON)
        LPCSTR pszCaption;    // +0x54
        UINT nPages;          // +0x58
        UINT nStartPage;      // +0x5c
        void* ppsp;           // +0x60
        void* pfnCallback;    // +0x64
    } m_psh;
    BYTE m_sheetData[0x8c - 0x68];
    CPropertySheet(LPCSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);  // ordinal 497 (MFC40: 447)
    virtual ~CPropertySheet();                                                          // ordinal 771 (MFC40: 678)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40 CPropertySheet virtual layout (mfc40.dll's vtable 0x61b2a1ac, constructor #447, 50 slots)
    virtual CRuntimeClass* GetRuntimeClass() const;                         // +0x00, MFC40 ordinal 3221 (returns classCPropertySheet)
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3912
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2945
    virtual BOOL ContinueModal();                                           // +0x74, MFC40 ordinal 1784
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);                   // +0x7c, MFC40 ordinal 3920
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x94, MFC40 ordinal 4702
    virtual int DoModal();                                                  // +0xbc, MFC40 ordinal 2213
    virtual void BuildPropPageArray();                                      // +0xc0, MFC40 ordinal 1461
    virtual BOOL OnInitDialog();                                            // +0xc4, MFC40 ordinal 4178
#endif
    BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)-1, DWORD dwExStyle = 0);  // ordinal 2109 (MFC40: 1835, inferred)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnInitDialog();         // ordinal 4715 (MFC40: 4178, inferred; vtable +0xc4)
#endif
    void EnableStackedTabs(BOOL bStacked);  // ordinal 2637
    int GetActiveIndex() const;          // ordinal 2881 (MFC40: 2530, inferred)
    BOOL SetActivePage(int nPage);       // MFC40 ordinal 5181 (inferred)
    void AddPage(CPropertyPage* pPage);  // ordinal 1008 (MFC40: 895)
    void RemovePage(CPropertyPage* pPage);  // MFC40 ordinal 4993 (inferred; Owner's Kit COwnerSheet 0x00401900 / 0x00401930, queues 14 / 15)
    int GetPageCount() const;            // MFC40 ordinal 3024 (inferred; Funeral Kit CFuneralSheet 0x00407fb0 / 0x00408430)
    // afxdlgs.inl (MFC 4.0 inline): (CPropertyPage*)m_pages[nPage]; m_pages (CPtrArray, +0x68) is not modelled (m_sheetData), its
    // m_pData is at +0x6c (Funeral Kit CFuneralSheet::SaveGraveyard 0x00407fb0 reads [this + 0x6c][nPage])
    CPropertyPage* GetPage(int nPage) const { return (CPropertyPage*)(*(void* const* const*)(m_sheetData + 4))[nPage]; }
    void OnClose();                      // MFC40 ordinal 3900 (inferred: WM_CLOSE base handler of Score Kit's CPropSheet)
    // MFC 4.0: the WM_DESTROY base handler is CWnd's afxwin2.inl inline Default() (Score Kit CPropSheet::OnDestroy 0x00401c80
    // ends with Default(), MFC40 ordinal 2081); CWnd::OnDestroy above is MFC42's out-of-line import
    void OnDestroy() { Default(); }
    static const CRuntimeClass classCPropertySheet;  // data ordinal 1908 (MFC40: 1663)
    static const AFX_MSGMAP messageMap;              // MFC40 data ordinal 3746
};

// Threads, image lists, menus and document templates.
class CWinThread : public CCmdTarget {
public:
    CWnd* m_pMainWnd;  // +0x20
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual CWnd* GetMainWnd();  // vtable +0x7c
#endif
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04): MFC40 virtual layout (slot order from the mfc40.dll CWinApp vtable 0x61b2cf44, #504)
    virtual BOOL InitInstance();                                            // +0x54, MFC40 ordinal 3459
    virtual int Run();                                                      // +0x58, MFC40 ordinal 5053
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x5c, MFC40 ordinal 4703
    virtual BOOL PumpMessage();                                             // +0x60, MFC40 ordinal 4719
    virtual BOOL OnIdle(LONG lCount);                                       // +0x64, MFC40 ordinal 4165
    virtual BOOL IsIdleMessage(MSG* pMsg);                                  // +0x68, MFC40 ordinal 3579
    virtual int ExitInstance();                                             // +0x6c, MFC40 ordinal 2390
    virtual LRESULT ProcessWndProcException(void* e, const MSG* pMsg);      // +0x70, MFC40 ordinal 4715
    virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg);               // +0x74, MFC40 ordinal 4713
    virtual CWnd* GetMainWnd();                                             // +0x78, MFC40 ordinal 2909
    virtual void Delete();                                                  // +0x7c, MFC40 ordinal 2097
#endif
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3261: `mov eax, <classCWinThread>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3261
#endif
};
CWinThread* __stdcall AfxGetThread();  // ordinal 1175

// HTML Help (htmlhelp.h / htmlhelp.lib, statically linked: 0x00408ed0)
#ifndef HH_DISPLAY_TOPIC
#define HH_DISPLAY_TOPIC 0x0000
HWND __stdcall HtmlHelpA(HWND hwndCaller, LPCSTR pszFile, UINT uCommand, DWORD_PTR dwData);
#endif

#ifndef KIT_FAKE_WIN
#include <commctrl.h>
#else
#define PSM_GETTABCONTROL 0x0474
#define TCM_SETIMAGELIST 0x1303
#define TCM_SETITEM 0x1306
#define TCIF_IMAGE 0x0002
#define PSP_USEHICON 0x00000002  // prsht.h (CCoverPage::Setup)
#define PSP_USETITLE 0x00000008
#endif
#ifdef KIT_FAKE_WIN  // commctrl.h list view values (Observation tick 11-12, CDetailsPage; the mingw build takes them from commctrl.h)
#define LVM_SETIMAGELIST 0x1003
#define LVM_GETITEMCOUNT 0x1004
#define LVM_SETITEM 0x1006     // LVM_SETITEMA
#define LVM_INSERTITEM 0x1007  // LVM_INSERTITEMA
#define LVM_DELETEITEM 0x1008
#define LVM_INSERTCOLUMN 0x101b  // LVM_INSERTCOLUMNA
#define LVSIL_NORMAL 0
#define LVSIL_SMALL 1
#define LVIF_IMAGE 0x0002
#define LVCF_FMT 0x0001
#define LVCF_WIDTH 0x0002
#define LVCF_TEXT 0x0004
#define LVCF_SUBITEM 0x0008
#endif
// CImageList (afxwin.h): the vtable pointer and the HIMAGELIST are modelled (8 bytes).
class CImageList : public CObject {
public:
    HIMAGELIST m_hImageList;  // +0x04
    CImageList();             // ordinal 384 (MFC40: 353, inferred)
    virtual ~CImageList();    // ordinal 686 (MFC40: 604, inferred)
    BOOL Create(int cx, int cy, UINT nFlags, int nInitial, int nGrow);  // ordinal 2096
    BOOL Create(UINT nBitmapID, int cx, int nGrow, COLORREF crMask);  // MFC40 ordinal 1825 (inferred: Observation CDetailsPage 0x00405920)
    HIMAGELIST GetSafeHandle() const { return this == NULL ? NULL : m_hImageList; }
    static CImageList* __stdcall FromHandle(HIMAGELIST hImageList);  // ordinal 2862 (MFC40: 2513, inferred)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3161: `mov eax, <classCImageList>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3161
#endif
};
// afxcmn.inl (MFC 4.0) CListCtrl inlines
inline int CListCtrl::GetItemCount() const { return (int)::SendMessage(m_hWnd, LVM_GETITEMCOUNT, 0, 0L); }
inline CImageList* CListCtrl::SetImageList(CImageList* pImageList, int nImageList)
{
    return CImageList::FromHandle((HIMAGELIST)::SendMessage(m_hWnd, LVM_SETIMAGELIST, nImageList, (LPARAM)pImageList->GetSafeHandle()));
}
inline int CListCtrl::InsertColumn(int nCol, const LV_COLUMN40* pColumn)
{
    return (int)::SendMessage(m_hWnd, LVM_INSERTCOLUMN, nCol, (LPARAM)pColumn);
}
inline int CListCtrl::InsertItem(const LV_ITEM40* pItem) { return (int)::SendMessage(m_hWnd, LVM_INSERTITEM, 0, (LPARAM)pItem); }
inline BOOL CListCtrl::SetItem(const LV_ITEM40* pItem) { return (BOOL)::SendMessage(m_hWnd, LVM_SETITEM, 0, (LPARAM)pItem); }
inline BOOL CListCtrl::DeleteItem(int nItem) { return (BOOL)::SendMessage(m_hWnd, LVM_DELETEITEM, nItem, 0L); }

class CMenu : public CObject {  // vtable Hatchery.exe 0x004087d0
public:
    HMENU m_hMenu;  // +0x04
    CMenu() : m_hMenu(NULL) {}
    virtual ~CMenu() { DestroyMenu(); }
    BOOL Attach(HMENU hMenu);  // ordinal 1644
    HMENU Detach();            // ordinal 2455
    BOOL DestroyMenu();        // ordinal 2438
    static CMenu* __stdcall FromHandle(HMENU hMenu);  // MFC40 ordinal 2514
    HMENU GetSafeHmenu() const { return this == NULL ? NULL : m_hMenu; }
    BOOL LoadMenu(UINT nIDResource)
    {
        return Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_MENU), MAKEINTRESOURCE(nIDResource)));
    }
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3177: `mov eax, <classCMenu>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3177
#endif
};
inline BOOL CWnd::SetMenu(CMenu* pMenu) { return ::SetMenu(m_hWnd, pMenu->GetSafeHmenu()); }

class CDocTemplate : public CCmdTarget {  // afxwin.h (members not modelled)
};
class CSingleDocTemplate : public CDocTemplate {  // 0x6c bytes in MFC40
public:
    BYTE m_templateData[0x6c - 0x20];
    CSingleDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass);  // MFC40 ordinal 469
};
class CCommandLineInfo;

// The application object: start-up, message loop, registry and profile.
class CWinApp : public CWinThread {  // remaining CWinThread / CWinApp members up to +0xc4, not modelled
public:
    BYTE m_winAppData[0x70 - 0x24];  // the rest of CWinThread (to +0x64), m_hInstance, m_hPrevInstance, m_lpCmdLine
    int m_nCmdShow;            // +0x70
    BYTE m_winAppData1[0x88 - 0x74];
    LPCSTR m_pszHelpFilePath;  // +0x88 the full path of the help file (Creatures.hlp, next to the program)
    BYTE m_winAppData2[0xc4 - 0x8c];
    CWinApp(LPCSTR lpszAppName = NULL);  // MFC40 ordinal 504
    virtual ~CWinApp();                  // ordinal 815 (MFC40: 721)
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04): MFC40 virtual layout (mfc40.dll's CWinApp vtable 0x61b2cf44, #504)
    virtual CDocument* OpenDocumentFile(LPCSTR lpszFileName);               // +0x80, MFC40 ordinal 4627
    virtual void AddToRecentFileList(LPCSTR lpszPathName);                  // +0x84, MFC40 ordinal 965
    virtual BOOL InitApplication();                                         // +0x88, MFC40 ordinal 3431
    virtual BOOL SaveAllModified();                                         // +0x8c, MFC40 ordinal 5070
    virtual int DoMessageBox(LPCSTR lpszPrompt, UINT nType, UINT nIDPrompt);  // +0x90, MFC40 ordinal 2197
    virtual void DoWaitCursor(int nCode);                                   // +0x94, MFC40 ordinal 2234 (1 shows the wait cursor, -1 restores it)
    virtual BOOL OnDDECommand(LPSTR lpszCommand);                           // +0x98, MFC40 ordinal 3963
    virtual void WinHelp(DWORD dwData, UINT nCmd = 1 /* HELP_CONTEXT */);   // +0x9c, MFC40 ordinal 5648
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual int ExitInstance();          // vtable +0x6c (MFC40 ordinal 2390)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL InitInstance();                 // vtable +0x54 (CWinThread's slot)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL PreTranslateMessage(MSG* pMsg);  // vtable +0x5c (MFC40 ordinal 4703)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnIdle(LONG lCount);            // vtable +0x64 (MFC40 ordinal 4165)
#endif
    void OnFileNew();                    // MFC40 ordinal 4084 (ID_FILE_NEW)
    void OnFileOpen();                   // MFC40 ordinal 4086 (ID_FILE_OPEN)
    static const CRuntimeClass classCWinApp;  // MFC40 data ordinal 1701
    BOOL Enable3dControls();             // MFC40 ordinal 2299
    void LoadStdProfileSettings(UINT nMaxMRU = 4);  // MFC40 ordinal 3655
    void AddDocTemplate(CDocTemplate* pTemplate);   // MFC40 ordinal 873
    void ParseCommandLine(CCommandLineInfo& rCmdInfo);  // MFC40 ordinal 4635
    BOOL ProcessShellCommand(CCommandLineInfo& rCmdInfo);  // MFC40 ordinal 4714 (inferred: Hatchery CHatcheryApp::InitInstance 0x00401250)
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual CDocument* OpenDocumentFile(LPCSTR lpszFileName);  // vtable +0x80 (MFC40 ordinal 4627)
#endif
    BOOL RunEmbedded();                  // ordinal 5717
    BOOL RunAutomated();                 // ordinal 5716
    void OnHelpFinder();                 // ordinal 4675
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void DoWaitCursor(int nCode);  // vtable +0x94 (1 shows the wait cursor, -1 restores it)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void WinHelp(DWORD dwData, UINT nCmd);  // vtable +0xa0
#endif
    void OnHelp();                       // ordinal 4673
    HICON LoadIcon(UINT nIDResource) const
    {
        return ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_GROUP_ICON), MAKEINTRESOURCE(nIDResource));
    }
    HCURSOR LoadStandardCursor(LPCSTR lpszCursorName) const { return ::LoadCursor(NULL, lpszCursorName); }  // afxwin2.inl
    HCURSOR LoadCursor(UINT nIDResource) const
    {
        return ::LoadCursor(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_GROUP_CURSOR), MAKEINTRESOURCE(nIDResource));
    }
    static const AFX_MSGMAP messageMap;  // MFC40 data ordinal 3761
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3259: `mov eax, <classCWinApp>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3259
#endif
};

struct AFX_MODULE_STATE {
    BOOL m_bDLL;                  // +0x00
    CWinApp* m_pCurrentWinApp;    // +0x04
};
AFX_MODULE_STATE* __stdcall AfxGetModuleState();  // ordinal 1168
inline CWinApp* AfxGetApp() { return AfxGetModuleState()->m_pCurrentWinApp; }
class CWaitCursor {  // afxwin.h / afxwin2.inl: inline; its destructor is emitted out of line where needed (Score Kit 0x00402980)
public:
    CWaitCursor() { AfxGetApp()->BeginWaitCursor(); }
    ~CWaitCursor() { AfxGetApp()->EndWaitCursor(); }
};
void __stdcall AfxOleLockApp();    // ordinal 1206
void __stdcall AfxOleUnlockApp();  // ordinal 1223

// MFC CString: one pointer to the character data (CStringData header precedes it).
// MFC's text string class.
class CString {
public:
    LPSTR m_pchData;
    CString();                                  // ordinal 540 (MFC40: 486)
    CString(LPCSTR lpsz);                       // ordinal 537 (MFC40: 483)
    CString(const CString& s);                  // ordinal 535 (MFC40: 481)
    ~CString();                                 // ordinal 800 (MFC40: 706)
    const CString& operator=(const CString& s); // ordinal 858 (MFC40: 760)
    const CString& operator=(LPCSTR lpsz);      // ordinal 860 (MFC40: 762)
    BOOL LoadString(UINT nID);                  // ordinal 4160 (LoadStringA)
    void __cdecl Format(LPCSTR lpszFormat, ...);  // ordinal 2818
    const CString& operator+=(LPCSTR lpsz);       // ordinal 941 (MFC40: 836)
    const CString& operator+=(char ch);           // ordinal 940 (MFC40: 835)
    const CString& operator+=(const CString& s);  // ordinal 939
    CString Right(int nCount) const;              // ordinal 5710 (MFC40: 5049)
    CString Left(int nCount) const;               // MFC40: 3626 (inferred; Observation CDetailsPage 0x00405b00)
    void Empty();                                 // ordinal 2614 (MFC40: 2293)
    void SetAt(int nIndex, char ch);              // MFC40 ordinal 5188
    void MakeLower();                             // MFC40: 3695
    void MakeUpper();                             // MFC40: 3697
    void MakeReverse();                           // MFC40: 3696
    int Find(char ch) const;                      // MFC40: 2426
    char operator[](int nIndex) const { return m_pchData[nIndex]; }  // afx.inl (GetAt)
    LPSTR GetBuffer(int nMinBufLength);           // MFC40: 2557
    void TrimRight();                             // MFC40: 5570
    void TrimLeft();                              // MFC40: 5569 (inferred: Owner's Kit 0x0040ca90)
    void ReleaseBuffer(int nNewLength = -1);      // MFC40: 4931
#ifdef _MSC_VER  // xpvalidate KF02 (the game's F02): afx.inl inlines (MFC40 exports no GetLength / IsEmpty)
    int GetLength() const { return ((const int*)m_pchData)[-2]; }  // GetData()->nDataLength
    BOOL IsEmpty() const { return GetLength() == 0; }
#else
    int GetLength() const;                        // afx.inl inline (GetData()->nDataLength); out-of-line here like IsEmpty
    BOOL IsEmpty() const;                         // afx.inl inline (GetData()->nDataLength == 0); declared here so the
                                                  // native tests can supply it
#endif
    operator LPCSTR() const { return m_pchData; }
    int Compare(LPCSTR lpsz) const { return _mbscmp((const unsigned char*)m_pchData, (const unsigned char*)lpsz); }  // afx.inl (_tcscmp)
};
#ifdef _MSC_VER  // xpvalidate KF04: afx.inl (MFC 4.0) CFileException::CFileException, inline: CException() (MFC40 ordinal 336),
// CString() (MFC40 ordinal 486) for m_strFileName, the members, then CString::operator=(LPCSTR) (MFC40 ordinal 762); MFC 4.0
// exports neither destructor (the compiler instantiates them in the program, the game's D09)
#include <new>  // placement new (msvc-shim/new)
inline CFileException::CFileException(int cause, LONG lOsError, LPCSTR pstrFileName) : m_cause(cause), m_lOsError(lOsError)
{
    ::new ((void*)&m_strFileName) CString();
    *(CString*)&m_strFileName = pstrFileName;
}
inline CFileException::~CFileException()
{
    ((CString*)&m_strFileName)->~CString();
}
inline COleException::~COleException() {}
inline CFileDialog::~CFileDialog()  // xpvalidate KF14 (see the class)
{
    ((CString*)((BYTE*)this + 0xb0))->~CString();
}
#endif
inline int CDC::DrawText(const CString& str, LPRECT lpRect, UINT nFormat)
{
    return DrawText((LPCSTR)str, str.GetLength(), lpRect, nFormat);
}
inline BOOL CDC::TextOut(int x, int y, const CString& str)
{
    return TextOut(x, y, (LPCSTR)str, str.GetLength());  // afxwin1.inl
}

class CCommandLineInfo : public CObject {  // afxwin.h (MFC 4.0)
public:
    BOOL m_bShowSplash;       // +0x04
    BOOL m_bRunEmbedded;      // +0x08 /Embedding
    BOOL m_bRunAutomated;     // +0x0c /Automation
    int m_nShellCommand;      // +0x10
    CString m_strFileName;    // +0x14
    CString m_strPrinterName;
    CString m_strDriverName;
    CString m_strPortName;
    CCommandLineInfo();       // MFC40 ordinal 292
    ~CCommandLineInfo();      // MFC40 ordinal 549
};
inline BOOL operator==(const CString& s1, LPCSTR s2) { return s1.Compare(s2) == 0; }  // afx.inl
inline BOOL operator!=(const CString& s1, LPCSTR s2) { return s1.Compare(s2) != 0; }  // afx.inl

CString __stdcall operator+(const CString& string, LPCSTR lpsz);  // ordinal 924
CString __stdcall operator+(const CString& string1, const CString& string2);  // ordinal 922
CArchive& __stdcall operator<<(CArchive& ar, const CString& string);  // ordinal 882 (MFC40: 784)
CArchive& __stdcall operator>>(CArchive& ar, CString& string);        // ordinal 879 (MFC40: 781)
CArchive& __stdcall operator<<(CArchive& ar, CTime time);             // ordinal 887
CArchive& __stdcall operator>>(CArchive& ar, CTime& rtime);           // ordinal 880
// Registers each class record at program start (MFC 4.0 style vs. test build).
#ifdef _MSC_VER  // xpvalidate KF06 (the game's D03): MFC 4.0 has no AfxClassInit; AFX_CLASSINIT's constructor is MFC40 #265
struct AFX_CLASSINIT {  // IMPLEMENT_SERIAL registers the class from a static object's constructor
    AFX_CLASSINIT(CRuntimeClass* pNewClass);  // MFC40 ordinal 265
};
#else
void __stdcall AfxClassInit(CRuntimeClass* pNewClass);                // ordinal 6571 (AFX_CLASSINIT)
struct AFX_CLASSINIT {  // IMPLEMENT_SERIAL registers the class from a static object's constructor
    AFX_CLASSINIT(CRuntimeClass* pNewClass) { AfxClassInit(pNewClass); }
};
#endif


// Painting device context, global MFC helper functions, list and array
// collections, and the OLE object factory (lets the game create the kit's
// automation object).
class CPaintDC : public CDC {  // 0x54 bytes
public:
    HWND m_hWnd;           // +0x10
    PAINTSTRUCT m_ps;      // +0x14
    CPaintDC(CWnd* pWnd);  // MFC40 ordinal 421
    virtual ~CPaintDC();   // MFC40 ordinal 662
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3212: `mov eax, <classCPaintDC>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3212
#endif
};

LPCSTR __stdcall AfxRegisterWndClass(UINT nClassStyle, HCURSOR hCursor = 0, HBRUSH hbrBackground = 0,
                                     HICON hIcon = 0);  // ordinal 1233

BOOL __stdcall AfxOleInit();                                       // MFC40 ordinal 1066
BOOL __stdcall AfxInitRichEdit();                                  // ordinal 6438
int __stdcall AfxMessageBox(UINT nIDPrompt, UINT nType, UINT nIDHelp);   // MFC40 ordinal 1060
int __stdcall AfxMessageBox(LPCSTR lpszText, UINT nType, UINT nIDHelp);  // MFC40 ordinal 1061

struct __POSITION {};  // afx.h
typedef __POSITION* POSITION;

// CObList (afxcoll.h): doubly linked list of CObject pointers, nodes allocated in blocks
class CObList : public CObject {  // 0x1c bytes
public:
    struct CNode {
        CNode* pNext;
        CNode* pPrev;
        CObject* data;
    };
    CNode* m_pNodeHead;   // +0x04
    CNode* m_pNodeTail;   // +0x08
    int m_nCount;         // +0x0c
    CNode* m_pNodeFree;   // +0x10
    void* m_pBlocks;      // +0x14 CPlex*
    int m_nBlockSize;     // +0x18
    CObList(int nBlockSize = 10);  // MFC40 ordinal 375
    virtual ~CObList();            // MFC40 ordinal 626
    POSITION GetHeadPosition() const { return (POSITION)m_pNodeHead; }  // afxcoll.inl
    CObject*& GetNext(POSITION& rPosition)                             // afxcoll.inl
    {
        CNode* pNode = (CNode*)rPosition;
        rPosition = (POSITION)pNode->pNext;
        return pNode->data;
    }
    POSITION AddHead(CObject* newElement);                         // MFC40 ordinal 883
    void RemoveAt(POSITION position);                               // MFC40 ordinal 4961
    POSITION Find(CObject* searchValue, POSITION startAfter = NULL) const;  // MFC40 ordinal 2424
    void RemoveAll();                                               // MFC40 ordinal 4953
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3186: `mov eax, <classCObList>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3186
#endif
};

// CStringArray (afxcoll.h, MFC 4.0; Injector tick 12, CShopItem): CObArray-shaped (0x14 bytes, an array of CString); the MFC40 ordinals
// are INFERRED (shared/mfc40_ordinals.tsv). GetAt is the MFC 4.0 afxcoll.inl inline that returns a COPY (CString by value; Injector's
// out-of-line copy 0x00402ab0 in the CObjectInjectorDlg file); Add = SetAtGrow(m_nSize, newElement) (inline, the LPCTSTR overload).
class CStringArray : public CObject {
public:
    CString* m_pData;   // +0x04
    int m_nSize;        // +0x08
    int m_nMaxSize;     // +0x0c
    int m_nGrowBy;      // +0x10
    CStringArray();                                    // MFC40 ordinal 487 (inferred)
    virtual ~CStringArray();                           // MFC40 ordinal 707 (inferred)
    int GetSize() const { return m_nSize; }            // afxcoll.inl
    CString GetAt(int nIndex) const { return m_pData[nIndex]; }  // afxcoll.inl (MFC 4.0: by value)
    CString& ElementAt(int nIndex) { return m_pData[nIndex]; }  // afxcoll.inl (CChromosonePage::ShowGene / ShowLobe 0x0040fa50 / 0x0040faa0:
    CString& operator[](int nIndex) { return ElementAt(nIndex); }  // m_pData[n] passed straight to operator=(const CString&) 760)
    void SetSize(int nNewSize, int nGrowBy = -1);      // MFC40 ordinal 5441 (inferred)
    void SetAtGrow(int nIndex, LPCSTR newElement);     // MFC40 ordinal 5193 (inferred; the LPCTSTR overload)
    int Add(LPCSTR newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }  // afxcoll.inl
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3247: `mov eax, <classCStringArray>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3247
#endif
};

// CUIntArray (afxcoll.h, MFC 4.0; Funeral Kit tick 15, CFuneralSheet +0x7b0 / +0x7c4): CObArray-shaped (0x14 bytes, an array of UINT); the
// MFC40 ordinals are INFERRED (shared/mfc40_ordinals.tsv, tick 1); GetAt / operator[] / Add are the afxcoll.inl inlines
// (Add = SetAtGrow(m_nSize, newElement)).
class CUIntArray : public CObject {
public:
    UINT* m_pData;      // +0x04
    int m_nSize;        // +0x08
    int m_nMaxSize;     // +0x0c
    int m_nGrowBy;      // +0x10
    CUIntArray();                                      // MFC40 ordinal 502 (inferred)
    virtual ~CUIntArray();                             // MFC40 ordinal 718 (inferred)
    int GetSize() const { return m_nSize; }            // afxcoll.inl
    UINT GetAt(int nIndex) const { return m_pData[nIndex]; }  // afxcoll.inl
    UINT operator[](int nIndex) const { return m_pData[nIndex]; }
    void SetSize(int nNewSize, int nGrowBy = -1);      // MFC40 ordinal 5442 (inferred)
    void SetAtGrow(int nIndex, UINT newElement);       // MFC40 ordinal 5194 (inferred)
    int Add(UINT newElement) { int nIndex = m_nSize; SetAtGrow(nIndex, newElement); return nIndex; }  // afxcoll.inl
    void RemoveAll() { SetSize(0); }                   // afxcoll.inl
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3256: `mov eax, <classCUIntArray>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3256
#endif
};

// CDWordArray (afxcoll.h, MFC 4.0; Science Kit queue groups 21-22 prep, CMonitorPage +0x188 m_themeData): CObArray-shaped (0x14 bytes, an
// array of DWORD); constructor MFC40 327, destructor 580, SetSize 5438 (ScienceKit.exe's thunks 0x00410c26 / 0x00410c14 / 0x00410c38,
// ordinals INFERRED: shared/mfc40_ordinals.tsv); RemoveAll / GetAt / operator[] are the afxcoll.inl inlines.
class CDWordArray : public CObject {
public:
    DWORD* m_pData;     // +0x04
    int m_nSize;        // +0x08
    int m_nMaxSize;     // +0x0c
    int m_nGrowBy;      // +0x10
    CDWordArray();                                     // MFC40 ordinal 327 (inferred)
    virtual ~CDWordArray();                            // MFC40 ordinal 580 (inferred)
    int GetSize() const { return m_nSize; }            // afxcoll.inl
    DWORD GetAt(int nIndex) const { return m_pData[nIndex]; }  // afxcoll.inl
    DWORD operator[](int nIndex) const { return m_pData[nIndex]; }
    DWORD& operator[](int nIndex) { return m_pData[nIndex]; }
    void SetSize(int nNewSize, int nGrowBy = -1);      // MFC40 ordinal 5438 (inferred)
    void RemoveAll() { SetSize(0); }                   // afxcoll.inl
    void SetAtGrow(int nIndex, DWORD newElement);      // MFC40 ordinal 5190 (Science Kit CMonitorPage::LoadThemes)
    void InsertAt(int nIndex, DWORD newElement, int nCount = 1);  // MFC40 ordinal 3487 (CMonitorPage::OnAdd)
    void RemoveAt(int nIndex, int nCount = 1);         // MFC40 ordinal 4959 (CMonitorPage::OnRemove)
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3143: `mov eax, <classCDWordArray>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3143
#endif
};

class COleObjectFactory : public CCmdTarget {
public:
    BYTE m_factoryData[0x30];  // m_pNextFactory, m_dwRegister, m_clsid, ... (not modelled)
    COleObjectFactory(REFCLSID clsid, CRuntimeClass* pRuntimeClass, BOOL bMultiInstance, LPCSTR lpszProgID);  // ordinal 446
    virtual ~COleObjectFactory();  // ordinal 743
    static BOOL __stdcall RegisterAll();                  // MFC40 ordinal 4869
    static void __stdcall UpdateRegistryAll(BOOL bRegister = TRUE);  // MFC40 ordinal 5630
};
// COleTemplateServer (afxdisp.h): the factory that connects the OLE server to the document template (0x50 bytes in MFC40:
// COleObjectFactory 0x4c + m_pDocTemplate; the base is modelled as 0x50 bytes above, so the tail is not modelled here).
// Its destructor is inline (Hatchery: 0x00401170, ~COleObjectFactory MFC40 ordinal 651).
class COleTemplateServer : public COleObjectFactory {
public:
    COleTemplateServer();                                                                   // MFC40 ordinal 411
    void ConnectTemplate(REFCLSID clsid, CDocTemplate* pDocTemplate, BOOL bMultiInstance);  // MFC40 ordinal 1764
};

// Documents (used by other applets only).
// ---- documents (afxwin.h) ----------------------------------------------------------------
class CDocument : public CCmdTarget {  // 0x54 bytes
public:
    CString m_strTitle;              // +0x20
    CString m_strPathName;           // +0x24
    void* m_pDocTemplate;            // +0x28 CDocTemplate*
    struct { void* m_vtbl; void* m_pNodeHead; void* m_pNodeTail; int m_nCount; void* m_pNodeFree; void* m_pBlocks; int m_nBlockSize; }
        m_viewList;                  // +0x2c CPtrList
    BOOL m_bModified;                // +0x48
    BOOL m_bAutoDelete;              // +0x4c
    BOOL m_bEmbedded;                // +0x50
    CDocument();                     // MFC40 ordinal 325
    virtual ~CDocument();            // MFC40 (thunk 0x00430ca8)
#ifdef _MSC_VER  // xpvalidate KF01 (the game's F04 / D04): MFC40 virtual layout (mfc40.dll's CDocument vtable 0x61b2b42c, #325)
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3908
    virtual void OnFinalRelease();                                          // +0x18, MFC40 ordinal 4097
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2926
    virtual void SetTitle(LPCSTR lpszTitle);                                // +0x54, MFC40 ordinal 5470
    virtual void SetPathName(LPCSTR lpszPathName, BOOL bAddToMRU = TRUE);   // +0x58, MFC40 ordinal 5385
    virtual BOOL IsModified() { return m_bModified; }                       // +0x5c (afxwin2.inl)
    virtual void SetModifiedFlag(BOOL bModified = TRUE) { m_bModified = bModified; }  // +0x60 (afxwin2.inl)
    virtual POSITION GetFirstViewPosition() const;                          // +0x64, MFC40 ordinal 2789
    virtual CView* GetNextView(POSITION& rPosition) const;                  // +0x68, MFC40 ordinal 3007
    virtual void OnChangedViewList();                                       // +0x6c, MFC40 ordinal 3870
    virtual void DeleteContents();                                          // +0x70, MFC40 ordinal 2100
    virtual BOOL OnNewDocument();                                           // +0x74, MFC40 ordinal 4282
    virtual BOOL OnOpenDocument(LPCSTR lpszPathName);                       // +0x78, MFC40 ordinal 4316
    virtual BOOL OnSaveDocument(LPCSTR lpszPathName);                       // +0x7c, MFC40 ordinal 4407
    virtual void OnCloseDocument();                                         // +0x80, MFC40 ordinal 3902
    virtual void ReportSaveLoadException(LPCSTR lpszPathName, CException* e, BOOL bSaving, UINT nIDPDefault);  // +0x84, MFC40 ordinal 5005
    virtual CFile* GetFile(LPCSTR lpszFileName, UINT nOpenFlags, void* pError);  // +0x88, MFC40 ordinal 2774
    virtual void ReleaseFile(CFile* pFile, BOOL bAbort);                    // +0x8c, MFC40 ordinal 4934
    virtual BOOL CanCloseFrame(CFrameWnd* pFrame);                          // +0x90, MFC40 ordinal 1510
    virtual BOOL SaveModified();                                            // +0x94, MFC40 ordinal 5079
    virtual void PreCloseFrame(CFrameWnd* pFrame);                          // +0x98, MFC40 ordinal 4659
    virtual BOOL DoSave(LPCSTR lpszPathName, BOOL bReplace = TRUE);         // +0x9c, MFC40 ordinal 2224
    virtual BOOL DoFileSave();                                              // +0xa0, MFC40 ordinal 2195
    virtual void UpdateFrameCounts();                                       // +0xa4, MFC40 ordinal 5612
    virtual HMENU GetDefaultMenu();                                         // +0xa8, MFC40 ordinal 2681
    virtual HACCEL GetDefaultAccelerator();                                 // +0xac, MFC40 ordinal 2675
    virtual void OnIdle();                                                  // +0xb0, MFC40 ordinal 4163
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL IsModified() { return m_bModified; }                      // vtable +0x5c, afxwin.inl inline (exe copy 0x00405680)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void SetModifiedFlag(BOOL bModified = TRUE) { m_bModified = bModified; }  // vtable +0x60, inline (exe copy another exe: one of FuneralKit.exe / Hatchery.exe 0x00405690)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual POSITION GetFirstViewPosition() const;   // vtable +0x64, MFC40 ordinal 2789
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual CView* GetNextView(POSITION& rPosition) const;  // vtable +0x68, MFC40 ordinal 3007
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnNewDocument();    // MFC40 ordinal 4282 (vtable +0x74)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void DeleteContents();   // MFC40 ordinal 2100 (vtable +0x70)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnOpenDocument(LPCSTR lpszPathName);  // MFC40 ordinal 4316 (vtable +0x78)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual BOOL OnSaveDocument(LPCSTR lpszPathName);  // MFC40 ordinal 4407 (vtable +0x7c)
#endif
#ifndef _MSC_VER  // xpvalidate KF01: declared in the MFC40 virtual block
    virtual void OnCloseDocument();  // MFC40 ordinal 3902 (vtable +0x80)
#endif
    void OnFileSave();               // MFC40 ordinal 4090 (ID_FILE_SAVE handler)
    void OnFileSaveAs();             // MFC40 ordinal 4091 (ID_FILE_SAVE_AS handler)
    void OnFileSendMail();           // MFC40 ordinal 4093
    void OnUpdateFileSendMail(CCmdUI* pCmdUI);  // MFC40 ordinal 4543
    static const CRuntimeClass classCDocument;  // MFC40 data ordinal 1583
    static const AFX_MSGMAP messageMap;         // MFC40 data ordinal 3727
#ifdef _MSC_VER  // xpvalidate KF01: MFC40's own override (mfc40.dll #3141: `mov eax, <classCDocument>; ret`), slot 0 of the kit's vtable copy
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, MFC40 ordinal 3141
#endif
};
