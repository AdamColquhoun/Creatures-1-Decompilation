// ---- Overview (plain English) ----
// Creatures (1996) was written with Microsoft Foundation Classes (MFC) 4.0, the C++
// framework that wraps Windows for windows, dialogs, menus, documents and saving.
// The game calls the real MFC40.DLL at run time; this header only re-declares the
// pieces the game uses so the reconstruction can be compiled. It is the "application"
// half: run-time class info, message maps (how Windows messages reach handler
// functions), command targets, windows, toolbars and status bars, dialogs and
// controls, the application object, CString and documents. The basics (CObject,
// files, archives, GDI, arrays) are in mfc_min.h. Member layouts must match the
// real DLL byte for byte, which is why many members are just padding.
// MFC 4.0 (MFC40.DLL, _AFXDLL) application-framework subset used by Creatures.exe (Creatures 1): CCmdTarget, CWnd, CWinApp,
// runtime-class and message/dispatch/interface map records, OLE automation glue. Copied from Creatures 2's MFC 4.2 version
// (MFC42.DLL, ChroniclesKit.exe / Hatchery.exe). Like mfc_min.h this is NOT the MFC header: only what the reconstructed code
// uses, with the 32-bit layouts the binary relies on. Ordinal notes: "MFC40 ordinal N" / "(MFC40: N)" are Creatures.exe's
// MFC40.DLL imports; "MFC42 (ChroniclesKit.exe) ordinal N" notes are left from the Creatures 2 header (MFC42.DLL numbers).
#pragma once
#include <windows.h>
#include "mfc_min.h"

class CCmdTarget;
struct CCreateContext;  // afxext.h, only passed through
typedef void (CCmdTarget::*AFX_PMSG)(void);

// ---- Plain English: run-time class information and the message / dispatch tables.
// MFC finds a handler for each Windows message by walking these static tables,
// one per class, from the derived class to its base classes.
struct CRuntimeClass {
    LPCSTR m_lpszClassName;
    int m_nObjectSize;
    UINT m_wSchema;
    CObject* (__stdcall* m_pfnCreateObject)();
    CRuntimeClass* (__stdcall* m_pfnGetBaseClass)();
#ifdef _MSC_VER  // data audit D02: the records are writable in Creatures.exe (.data 0x004381b8..0x0043a760, after the
    // C++ initialiser table; its const tables are in 0x00432000-0x00438000) and MFC40's AFX_CLASSINIT #265 links each
    // one in through m_pNextClass at start-up. MFC 4.0 declares the records without const; the reconstruction keeps
    // `const` (the mangled names) and makes the link field mutable, so the compiler places the records in writable data.
    mutable CRuntimeClass* m_pNextClass;
#else
    CRuntimeClass* m_pNextClass;
#endif
};

HINSTANCE __stdcall AfxFindResourceHandle(LPCSTR lpszName, LPCSTR lpszType);  // MFC40 ordinal 1014

#define RUNTIME_CLASS(class_name) ((CRuntimeClass*)(&class_name::class##class_name))  // afx.h

struct AFX_MSGMAP_ENTRY {
    UINT nMessage, nCode, nID, nLastID, nSig;
    AFX_PMSG pfn;
};
#ifndef WM_CTLCOLOR
#define WM_CTLCOLOR 0x0019  // afxwin.h (Win16 message MFC still dispatches)
#endif
enum AfxSig { AfxSig_end = 0, AfxSig_hDWw = 4, AfxSig_is = 9, AfxSig_vv = 12, AfxSig_vw = 13, AfxSig_vwww = 16, AfxSig_vwii = 17, AfxSig_vW = 23, AfxSig_vM = 21, AfxSig_vs = 31, AfxSig_bv = 35,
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

// ---- Plain English: CCmdTarget, the base of everything that can receive commands.
class CCmdTarget : public CObject {
public:
    long m_dwRef;                    // +0x04
    LPUNKNOWN m_pOuterUnknown;       // +0x08
    DWORD m_xInnerUnknown;           // +0x0c
    struct XDispatch { DWORD m_vtbl; } m_xDispatch;  // +0x10 (IDispatch implementation)
    BOOL m_bResultExpected;          // +0x14
    struct XConnPtContainer { DWORD m_vtbl; } m_xConnPtContainer;  // +0x18
    void* m_pModuleState;            // +0x1c AFX_MODULE_STATE*
    CCmdTarget();                    // MFC42 (ChroniclesKit.exe) ordinal 290
    virtual ~CCmdTarget();           // MFC42 (ChroniclesKit.exe) ordinal 614
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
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
    void EnableAutomation();         // MFC42 (ChroniclesKit.exe) ordinal 2623
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void OnFinalRelease();   // MFC42 (ChroniclesKit.exe) ordinal 4622
#endif
    static const CRuntimeClass classCCmdTarget;  // MFC42 (ChroniclesKit.exe) data ordinal 1799
    static const AFX_MSGMAP messageMap;          // MFC42 (ChroniclesKit.exe) data ordinal 4226
    static const AFX_DISPMAP dispatchMap;        // MFC42 (ChroniclesKit.exe) data ordinal 2486
    static const AFX_INTERFACEMAP interfaceMap;  // MFC42 (ChroniclesKit.exe) data ordinal 4003
};

// ---- Plain English: point and rectangle helpers.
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
class CScrollBar;  // xpvalidate F04: named by CWnd::GetScrollBarCtrl
class CFrameWnd;
class CView;
class CDocument;
class CFile;
class CException;
class CFont;
class CDC;
// ---- Plain English: CWnd, the C++ wrapper of one Windows window.
class CCreateContext;
class CWnd : public CCmdTarget {
public:
    CWnd();                              // MFC42 (ChroniclesKit.exe) ordinal 567
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }  // afxwin.inl
    virtual ~CWnd();                     // MFC42 (ChroniclesKit.exe) ordinal 818
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    // data audit D04: MFC40's own CWnd overrides of CCmdTarget virtuals (mfc40.dll's CWnd vtable 0x61b26aec, from the
    // constructor #509, against CCmdTarget's mfc40.dll 0x61b2b34c, #286); without them the game's window vtables held CCmdTarget's
    virtual void OnFinalRelease();                                          // +0x18, MFC40 ordinal 4101
    virtual CRuntimeClass* GetRuntimeClass() const;                         // +0x00, MFC40 ordinal 3262 (returns classCWnd)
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
    virtual void DoDataExchange(CDataExchange* pDX) {}                      // +0x88 (afxwin.inl: empty; exe copy 0x004051b0)
    virtual void BeginModalState() { ::EnableWindow(m_hWnd, FALSE); }       // +0x8c (inline; exe copy 0x004051c0)
    virtual void EndModalState() { ::EnableWindow(m_hWnd, TRUE); }          // +0x90 (inline; exe copy 0x004051d0)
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
    BOOL SetWindowPos(const CWnd* pWndInsertAfter, int x, int y, int cx, int cy, UINT nFlags);  // MFC42 (ChroniclesKit.exe) ordinal 6197
    void DragAcceptFiles(BOOL bAccept = TRUE);  // MFC40 ordinal 2238
    static const CWnd wndNoTopMost;      // MFC42 (ChroniclesKit.exe) data ordinal 6378 (MFC40: 5651)
    static const CWnd wndTopMost;        // MFC42 (ChroniclesKit.exe) data ordinal 6380 (MFC40: 5653)
    static const CWnd wndTop;            // MFC40 data ordinal 5652
    int GetScrollPos(int nBar) const;    // MFC40 ordinal 3273
    int SetScrollPos(int nBar, int nPos, BOOL bRedraw = TRUE);  // MFC40 ordinal 5427
    void SetScrollRange(int nBar, int nMinPos, int nMaxPos, BOOL bRedraw = TRUE);  // MFC40 ordinal 5428
    void EnableScrollBarCtrl(int nBar, BOOL bEnable = TRUE);    // MFC40 ordinal 2310
    void SetWindowText(LPCSTR lpszString);  // MFC42 (ChroniclesKit.exe) ordinal 6199 (SetWindowTextA; MFC40: 5492)
    BOOL ShowWindow(int nCmdShow);          // MFC42 (ChroniclesKit.exe) ordinal 6215
    CFont* GetFont() const { return (CFont*)CGdiObject::FromHandle((HGDIOBJ)::SendMessage(m_hWnd, WM_GETFONT, 0, 0)); }
    void SetFont(CFont* pFont, BOOL bRedraw = TRUE) { ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)((CGdiObject*)pFont)->GetSafeHandle(), bRedraw); }
    inline BOOL SetMenu(CMenu* pMenu);   // afxwin.inl, defined after CMenu
    static CWnd* __stdcall FromHandle(HWND hWnd);  // MFC42 (ChroniclesKit.exe) ordinal 2864
    HICON SetIcon(HICON hIcon, BOOL bBigIcon) { return (HICON)::SendMessage(m_hWnd, WM_SETICON, bBigIcon, (LPARAM)hIcon); }
    void GetWindowRect(LPRECT lpRect) const { ::GetWindowRect(m_hWnd, lpRect); }
    void GetClientRect(LPRECT lpRect) const { ::GetClientRect(m_hWnd, lpRect); }
    LRESULT Default();                   // MFC42 (ChroniclesKit.exe) ordinal 2379
    // afxwin.inl: the CWnd message handlers a class passes on to (each is Default(), MFC40 ordinal 2081)
    void OnSize(UINT, int, int) { Default(); }
    void OnLButtonDown(UINT, CPoint) { Default(); }
    void OnRButtonDown(UINT, CPoint) { Default(); }
    void OnChar(UINT, UINT, UINT) { Default(); }
    void OnSetFocus(CWnd*) { Default(); }
    void OnKillFocus(CWnd*) { Default(); }
    void OnTimer(UINT) { Default(); }  // emitted where a message map names it (CTipDlg: 0x004115f0)
    void OnPaletteChanged(CWnd*) { Default(); }
    void OnInitMenu(CMenu*) { Default(); }
    void OnGetMinMaxInfo(MINMAXINFO*) { Default(); }
    void OnHelpFinder();                 // MFC40 ordinal 4145 (xpvalidate round 3: mfc40.dll's #4145 is AfxGetApp()->WinHelp(0, HELP_FINDER),
                                         // i.e. CWnd::OnHelpFinder; was the guessed name CFrameWnd::OnHelp. CMainFrame maps 0xe143 / 0xe145-0xe147 to it)
    BOOL OnQueryNewPalette() { return (BOOL)Default(); }
    void GetWindowText(CString& rString) const;   // MFC42 (ChroniclesKit.exe) ordinal 3874 (MFC40: 3383)
    CWnd* GetParentOwner() const;                 // MFC42 (ChroniclesKit.exe) ordinal 3496
    CWnd* GetDlgItem(int nID) const;              // MFC40 ordinal 2707
    void ScreenToClient(LPRECT lpRect) const  // afxwin2.inl (MFC40: inline)
    {
        ::ScreenToClient(m_hWnd, (POINT*)lpRect);
        ::ScreenToClient(m_hWnd, ((POINT*)lpRect) + 1);
    }
    DWORD GetStyle() const;                       // MFC42 (ChroniclesKit.exe) ordinal 3797
    DWORD GetExStyle() const;                     // MFC42 (ChroniclesKit.exe) ordinal 3138
    BOOL ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0);  // MFC42 (ChroniclesKit.exe) ordinal 4287
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    BOOL Create(LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd,
                UINT nID, CCreateContext* pContext = NULL);  // MFC42 (ChroniclesKit.exe) ordinal 2124 (virtual in MFC; not overridden here)
    virtual BOOL DestroyWindow();        // vtable +0x5c, MFC40 ordinal 2140 (MFC42 (ChroniclesKit.exe): +0x60, ordinal 2446)
#endif
    void OnDestroy();                    // MFC42 (ChroniclesKit.exe) ordinal 6453
    BOOL CreateEx(DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle,
                  const RECT& rect, CWnd* pParentWnd, UINT nID, LPVOID lpParam = NULL);  // MFC42 (ChroniclesKit.exe) ordinal 6442
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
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
#ifndef _MSC_VER  // xpvalidate F04: CalcWindowRect is a real virtual (+0x64) in the MFC40 block above
    void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = adjustBorder) { CalcWindowRect_virtual(lpClientRect, nAdjustType); }
    void CalcWindowRect_virtual(LPRECT lpClientRect, UINT nAdjustType);  // CWnd::CalcWindowRect, MFC40 ordinal 1494 (vtable +0x64)
#endif
    BOOL UpdateData(BOOL bSaveAndValidate = TRUE);   // MFC40 ordinal 5610
    BOOL EnableWindow(BOOL bEnable = TRUE);          // MFC40 ordinal 2317
    int GetDlgCtrlID() const;                        // MFC40 ordinal 2704
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);  // MFC40 ordinal 3956 (ON_WM_CTLCOLOR)
    static const AFX_MSGMAP messageMap;  // MFC42 (ChroniclesKit.exe) data ordinal 4275
    HWND m_hWnd;            // +0x20
    HWND m_hWndOwner;       // +0x24
    UINT m_nFlags;          // +0x28
    WNDPROC m_pfnSuper;     // +0x2c
    int m_nModalResult;     // +0x30
    void* m_pDropTarget;    // +0x34 COleDropTarget*
    void* m_pCtrlCont;      // +0x38 COleControlContainer*
    void* m_pCtrlSite;      // +0x3c COleControlSite*
};

// ---- Plain English: control bars (the toolbar and the status / event bar).
class CDataExchange;
class CControlBar : public CWnd {  // afxext.h (its members are counted in the derived classes' m_unknown40)
public:
    void EnableDocking(DWORD dwDockStyle);                         // MFC40 ordinal 2303
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (CStatusBar / CToolBar vtables; the CStatusBar ordinals)
    // data audit D04: MFC40's own CControlBar overrides of CWnd virtuals: the slots CStatusBar's (mfc40.dll 0x61b28184, #476) and
    // CToolBar's (mfc40.dll 0x61b27dc4, #499) vtables share and CWnd's has otherwise
    virtual BOOL DestroyWindow();                                           // +0x5c, MFC40 ordinal 2138
    virtual BOOL PreTranslateMessage(MSG* pMsg);                            // +0x94, MFC40 ordinal 4693
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam); // +0x9c, MFC40 ordinal 5642
    virtual void PostNcDestroy();                                           // +0xa8, MFC40 ordinal 4650
    // data audit D04: CControlBar's own CalcFixedLayout / CalcDynamicLayout / OnBarStyleChange are not identified (CStatusBar and
    // CToolBar override all three); until 2026-12-19 these carried CStatusBar's ordinals, which MyToolBar's vtable then held
    virtual SIZE CalcFixedLayout(BOOL bStretch, BOOL bHorz);               // +0xbc (CStatusBar: 1481, CToolBar: 1482)
    virtual SIZE CalcDynamicLayout(int nLength, DWORD nMode);              // +0xc0 (CStatusBar: 1476, CToolBar: 1477)
    virtual void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler) = 0;  // +0xc4 (pure; CStatusBar: 4530, CToolBar: 4531)
    virtual void DelayShow(BOOL bShow);                                     // +0xc8, MFC40 ordinal 2090
    virtual BOOL IsVisible() const;                                         // +0xcc, MFC40 ordinal 3618
    virtual DWORD RecalcDelayShow(void* lpLayout);                          // +0xd0, MFC40 ordinal 4844
    virtual BOOL IsDockBar() const;                                         // +0xd4, MFC40 ordinal 3561
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle);      // +0xd8 (CStatusBar: 3848, CToolBar: 3849)
    virtual void DoPaint(CDC* pDC);                                         // +0xdc, MFC40 ordinal 2215
    virtual BOOL SetStatusText(int nHit);                                   // +0xe0, MFC40 ordinal 5451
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
    void GetItemRect(int nIndex, LPRECT lpRect) const;             // MFC40 ordinal 2876
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout
    virtual void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler);  // +0xc4, MFC40 ordinal 4530
    // data audit D04: MFC40's own CStatusBar overrides (mfc40.dll's CStatusBar vtable 0x61b28184 against CWnd's / CToolBar's)
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2951
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4674
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3887
    virtual SIZE CalcFixedLayout(BOOL bStretch, BOOL bHorz);               // +0xbc, MFC40 ordinal 1481
    virtual SIZE CalcDynamicLayout(int nLength, DWORD nMode);              // +0xc0, MFC40 ordinal 1476
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle);      // +0xd8, MFC40 ordinal 3848
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);              // +0xe4, MFC40 ordinal 2265
#endif
    void GetPaneText(int nIndex, CString& rString) const;          // MFC40 ordinal 3033
    BOOL SetPaneText(int nIndex, LPCSTR lpszNewText, BOOL bUpdate = TRUE);  // MFC40 ordinal 5374
    void SetPaneStyle(int nIndex, UINT nStyle);                    // MFC40 ordinal 5373
    BOOL SetIndicators(const UINT* lpIDArray, int nIDCount);       // MFC40 ordinal 5314
    static const CRuntimeClass classCStatusBar;                    // MFC40 data ordinal 1685
    static const AFX_MSGMAP messageMap;                            // MFC40 data ordinal 3752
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
    BOOL Create(CWnd* pParentWnd, DWORD dwStyle, UINT nID);          // MFC40 ordinal 1846 (afxext.h defaults: WS_CHILD | WS_VISIBLE | CBRS_TOP, AFX_IDW_TOOLBAR)
    BOOL LoadBitmap(LPCSTR lpszResourceName);                        // MFC40 ordinal 3643
    BOOL LoadBitmap(UINT nIDResource) { return LoadBitmap(MAKEINTRESOURCE(nIDResource)); }
    BOOL SetButtons(const UINT* lpIDArray, int nIDCount);            // MFC40 ordinal 5214
    void SetButtonInfo(int nIndex, UINT nID, UINT nStyle, int iImage);  // MFC40 ordinal 5213
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout
    virtual void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler);  // +0xc4, MFC40 ordinal 4531
    // data audit D04: MFC40's own CToolBar overrides (mfc40.dll's CToolBar vtable 0x61b27dc4 against CWnd's / CStatusBar's)
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2954
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4664
    virtual int OnToolHitTest(CPoint point, void* pTI) const;              // +0x68, MFC40 ordinal 4509
    virtual SIZE CalcFixedLayout(BOOL bStretch, BOOL bHorz);               // +0xbc, MFC40 ordinal 1482
    virtual SIZE CalcDynamicLayout(int nLength, DWORD nMode);              // +0xc0, MFC40 ordinal 1477
    virtual void OnBarStyleChange(DWORD dwOldStyle, DWORD dwNewStyle);      // +0xd8, MFC40 ordinal 3849
#endif
    virtual void GetItemRect(int nIndex, LPRECT lpRect) const;       // vtable +0xe4, MFC40 ordinal 2877
    static const CRuntimeClass classCToolBar;                        // MFC40 data ordinal 1693
};
#define TBBS_BUTTON 0x0000     // afxext.h button styles
#define TBBS_SEPARATOR 0x0001
// ---- Plain English: the main frame window and the view inside it.
#define TBBS_CHECKBOX 0x0002
class CFrameWnd : public CWnd {  // 0xc0 bytes (members not modelled)
public:
    BYTE m_unknown40[0x80];
    CFrameWnd();                                                     // MFC40 ordinal 351
    virtual ~CFrameWnd();                                            // MFC40 ordinal 600
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4668
    // data audit D04: MFC40's own CFrameWnd overrides of CWnd virtuals (mfc40.dll's CFrameWnd vtable 0x61b27004, #351)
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
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                  // vtable +0x60, MFC40 ordinal 4668
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void GetMessageString(UINT nID, CString& rMessage) const;  // vtable +0xc8, MFC40 ordinal 2962
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void ActivateFrame(int nCmdShow = -1);                   // vtable +0xd0, MFC40 ordinal 862 (XP validation F05; was misnamed OnUpdateFrameMenu)
#endif
    void EnableDocking(DWORD dwDockStyle);                           // MFC40 ordinal 2304
    void DockControlBar(CControlBar* pBar, UINT nDockBarID = 0, LPCRECT lpRect = NULL);  // MFC40 ordinal 2181
    int OnCreate(LPCREATESTRUCT lpCreateStruct);                     // MFC40 ordinal 3938 (WM_CREATE)
    void OnClose();                                                  // MFC40 ordinal 3896 (WM_CLOSE)
    void OnPaletteChanged(CWnd* pFocusWnd);                          // MFC40 ordinal 4333 (WM_PALETTECHANGED)
    static const CRuntimeClass classCFrameWnd;                       // MFC40 data ordinal 1599
    static const AFX_MSGMAP messageMap;                              // MFC40 data ordinal 3731
};
class CDocument;
class CScrollBar;  // afxwin.h, only passed through (OnHScroll / OnVScroll)
class CView : public CWnd {  // 0x44 bytes
public:
    CDocument* m_pDocument;                          // +0x40
    CView();                                         // MFC40 ordinal 503
    virtual ~CView();                                // MFC40 ordinal 719
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);                         // +0x60, MFC40 ordinal 4676
    // data audit D04: MFC40's own CView overrides of CWnd virtuals (mfc40.dll's CView vtable 0x61b2bb5c, #503)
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
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);  // vtable +0x60, MFC40 ordinal 4676
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void OnInitialUpdate();                  // vtable +0xe4, MFC40 ordinal 4186
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void OnDraw(CDC* pDC) = 0;               // vtable +0xf4
#endif
    static const CRuntimeClass classCView;           // MFC40 data ordinal 1700
    static const AFX_MSGMAP messageMap;              // MFC40 data ordinal 3760
};

// ---- Plain English: dialogs and the standard controls (buttons, lists, combo boxes...).
// CButton (afxwin.h): constructed inline (CWnd() + its vtable), destroyed by the import.
class CButton : public CWnd {
public:
    CButton() {}
    virtual ~CButton();  // MFC42 (ChroniclesKit.exe) ordinal 609
    BOOL Create(LPCSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // MFC42 (ChroniclesKit.exe) ordinal 2078
    int GetCheck() const { return (int)::SendMessage(m_hWnd, BM_GETCHECK, 0, 0); }
    void SetCheck(int nCheck) { ::SendMessage(m_hWnd, BM_SETCHECK, nCheck, 0); }
};

class CDialog : public CWnd {  // afxwin.h, 0x60 bytes (m_nIDHelp, the template, m_pParentWnd, ... not modelled)
public:
    BYTE m_dialogData[0x60 - 0x40];
    CDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);  // MFC40 ordinal 315
    virtual ~CDialog();                                 // MFC40 ordinal 570
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    // data audit D04: MFC40's own CDialog overrides of CWnd virtuals (mfc40.dll's CDialog vtable 0x61b29e6c, #315)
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
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual int DoModal();                              // MFC40 ordinal 2199
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL OnInitDialog();                        // vtable +0xc0, MFC40 ordinal 4173 (+0xc4 is MFC42's, ChroniclesKit.exe)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void OnOK();                                // MFC40 ordinal 4312
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void OnCancel();                            // MFC40 ordinal 4304?
#endif
    static const AFX_MSGMAP messageMap;                 // MFC40 data ordinal
};
class CFileDialog : public CDialog {  // afxdlgs.h (MFC 4.0; CCommonDialog adds no data), m_ofn at +0x60
public:
    OPENFILENAME m_ofn;  // +0x60 (lpstrTitle at +0x90)
    // then m_bOpenFileDialog, m_strFilter, m_szFileTitle, m_szFileName, ... (not modelled; the object is 0x1fc bytes)
#ifdef _MSC_VER  // data audit D16: the rest of MFC40's object, so a local CFileDialog has room for what the constructor
    // (#341) writes: mfc40.dll's constructor addresses this+0xb0 .. this+0x1f8 (m_szFileName at +0xf4, 260 bytes; the last
    // dword at +0x1f8); without it the object was 0xb8 bytes and #341 wrote 0x144 bytes past it, over the caller's frame
    BYTE m_unknownAfterOfn[0x1fc - 0x60 - sizeof(OPENFILENAME)];
#endif
    CFileDialog(BOOL bOpenFileDialog, LPCSTR lpszDefExt = NULL, LPCSTR lpszFileName = NULL,
                DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, LPCSTR lpszFilter = NULL, CWnd* pParentWnd = NULL);  // MFC40 341
    virtual int DoModal();          // MFC40 2200 (called directly on a local)
    CString GetPathName() const;    // MFC40 3046
#ifdef _MSC_VER
    // xpvalidate F12: MFC40's m_strFilter (a CString at +0xb0, after m_ofn's 0x4c bytes and m_bOpenFileDialog) must be
    // destroyed. The original's inline ~CFileDialog 0x00412020 (ShowFileDialog 0x00411ea0) is `lea ecx, [this+0xb0];
    // call ~CString (#706)` then the base destructor 0x004122f0. The SDK's OPENFILENAME here is 0x58 bytes (MFC 4.0's
    // was 0x4c), so the member cannot be declared at its offset; the destructor names it by offset.
    ~CFileDialog();  // defined after CString (below)
#endif
};
#ifdef _MSC_VER
static_assert(sizeof(CFileDialog) == 0x1fc, "CFileDialog: MFC40 object size (data audit D16)");
#endif
void __stdcall DDX_Check(CDataExchange* pDX, int nIDC, int& value);      // MFC40 ordinal 2007
void __stdcall DDX_Text(CDataExchange* pDX, int nIDC, CString& value);   // MFC40 ordinal 2072
void __stdcall DDV_MaxChars(CDataExchange* pDX, const CString& value, int nChars);  // MFC40 ordinal 1996

// CDialog / CPropertyPage (afxdlgs.h): the CDialog members (+0x40..+0x5f) and the page's
// PROPSHEETPAGE, caption and first-activation flag are not modelled.
class CPropertyPage : public CWnd {  // 0x90 bytes; MFC42's CPropertyPage (ChroniclesKit.exe): not used by Creatures.exe, its vtable offsets are MFC42's
public:
    BYTE m_pageData[0x90 - 0x40];
    CPropertyPage();                                       // MFC42 (ChroniclesKit.exe) ordinal 491
    CPropertyPage(UINT nIDTemplate, UINT nIDCaption = 0);  // MFC42 (ChroniclesKit.exe) ordinal 489
    void Construct(UINT nIDTemplate, UINT nIDCaption = 0);  // MFC42 (ChroniclesKit.exe) ordinal 2038 (for pages constructed as members)
    virtual ~CPropertyPage();                              // MFC42 (ChroniclesKit.exe) ordinal 768
    virtual BOOL OnInitDialog();                           // vtable +0xc4, CDialog::OnInitDialog MFC42 (ChroniclesKit.exe) ordinal 4710
    virtual BOOL OnSetActive();                            // vtable +0xe0, MFC42 (ChroniclesKit.exe) ordinal 4976
    virtual BOOL OnKillActive();                           // vtable +0xe4, MFC42 (ChroniclesKit.exe) ordinal 4742
    static const CRuntimeClass classCPropertyPage;         // MFC42 (ChroniclesKit.exe) data ordinal 1907
    static const AFX_MSGMAP messageMap;                    // MFC42 (ChroniclesKit.exe) data ordinal 4258
};

// Member controls (afxwin.h / afxcmn.h): constructed inline (CWnd() + their vtable), destroyed by the imports.
class CComboBox : public CWnd {
public:
    CComboBox() {}
    virtual ~CComboBox();  // MFC42 (ChroniclesKit.exe) ordinal 616 (MFC40: 548)
    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);  // MFC40 ordinal 1808
    void GetLBText(int nIndex, CString& rString) const;                     // MFC40 ordinal 2890
    int GetCount() const { return (int)::SendMessage(m_hWnd, CB_GETCOUNT, 0, 0); }
    int FindStringExact(int nIndexStart, LPCSTR lpszFind) const { return (int)::SendMessage(m_hWnd, CB_FINDSTRINGEXACT, nIndexStart, (LPARAM)lpszFind); }
    int DeleteString(UINT nIndex) { return (int)::SendMessage(m_hWnd, CB_DELETESTRING, nIndex, 0); }
    int InsertString(int nIndex, LPCSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_INSERTSTRING, nIndex, (LPARAM)lpszString); }
    void ResetContent() { ::SendMessage(m_hWnd, CB_RESETCONTENT, 0, 0); }
    int AddString(LPCSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_ADDSTRING, 0, (LPARAM)lpszString); }
    int SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, CB_SETCURSEL, nSelect, 0); }
};
class CListBox : public CWnd {  // vtable 0x00432a10 in Creatures 1 (its scalar deleting destructor 0x004051e0)
public:
    CListBox() {}
    virtual ~CListBox();  // MFC40 ordinal 606
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    // data audit D04: MFC40's own overrides (vtable 0x00432a10 slots 0 and +0xac; #3162 returns classCListBox)
    virtual CRuntimeClass* GetRuntimeClass() const;                         // +0x00, MFC40 ordinal 3162
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);  // +0xac, MFC40 ordinal 3884 (ret 0x10)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);               // +0xbc, MFC40 ordinal 2261
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);      // +0xc0, MFC40 ordinal 3710
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);       // +0xc4, MFC40 ordinal 1753
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);         // +0xc8, MFC40 ordinal 2114
    virtual int VKeyToItem(UINT nKey, UINT nIndex);                         // +0xcc, MFC40 ordinal 5639
    virtual int CharToItem(UINT nKey, UINT nIndex);                         // +0xd0, MFC40 ordinal 1535
#endif
    int GetCurSel() const { return (int)::SendMessage(m_hWnd, LB_GETCURSEL, 0, 0); }
    int SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, LB_SETCURSEL, nSelect, 0); }
    int AddString(LPCSTR lpszItem) { return (int)::SendMessage(m_hWnd, LB_ADDSTRING, 0, (LPARAM)lpszItem); }
};
class CStatic : public CWnd {
public:
    CStatic() {}
    virtual ~CStatic();  // MFC42 (ChroniclesKit.exe) ordinal 795
};
class CRichEditCtrl : public CWnd {
public:
    CRichEditCtrl() {}
    virtual ~CRichEditCtrl();  // MFC42 (ChroniclesKit.exe) ordinal 781
};
void __stdcall DDX_Control(CDataExchange* pDX, int nIDC, CWnd& rControl);  // MFC42 (ChroniclesKit.exe) ordinal 2302 (MFC40: 2008)
#ifndef LVM_SETEXTENDEDLISTVIEWSTYLE  // commctrl.h
#define LVM_SETEXTENDEDLISTVIEWSTYLE 0x1036
#define LVM_GETEXTENDEDLISTVIEWSTYLE 0x1037
#define LVS_EX_HEADERDRAGDROP 0x10
#define LVS_EX_FULLROWSELECT 0x20
#define LVIF_TEXT 0x0001
#define LVCFMT_LEFT 0x0000
#endif
class CListCtrl : public CWnd {
public:
    CListCtrl() {}
    virtual ~CListCtrl();  // MFC42 (ChroniclesKit.exe) ordinal 693
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }
    int InsertColumn(int nCol, LPCSTR lpszColumnHeading, int nFormat = LVCFMT_LEFT, int nWidth = -1,
                     int nSubItem = -1);  // MFC42 (ChroniclesKit.exe) ordinal 3996
    int InsertItem(UINT nMask, int nItem, LPCSTR lpszItem, UINT nState, UINT nStateMask, int nImage,
                   LPARAM lParam);  // MFC42 (ChroniclesKit.exe) ordinal 3998
    BOOL SetItemText(int nItem, int nSubItem, LPCSTR lpszText);  // MFC42 (ChroniclesKit.exe) ordinal 6907
};

// CPropertySheet (afxdlgs.h): the page array, PROPSHEETHEADER, caption and flags are not modelled.
class CPropertySheet : public CWnd {  // 0x8c bytes
public:
    BYTE m_sheetData[0x8c - 0x40];
    CPropertySheet(LPCSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);  // MFC42 (ChroniclesKit.exe) ordinal 497
    virtual ~CPropertySheet();                                                          // MFC42 (ChroniclesKit.exe) ordinal 771
    BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)-1, DWORD dwExStyle = 0);  // MFC42 (ChroniclesKit.exe) ordinal 2109
    virtual BOOL OnInitDialog();         // MFC42 (ChroniclesKit.exe) ordinal 4715
    void EnableStackedTabs(BOOL bStacked);  // MFC42 (ChroniclesKit.exe) ordinal 2637
    int GetActiveIndex() const;          // MFC42 (ChroniclesKit.exe) ordinal 2881
    void AddPage(CPropertyPage* pPage);  // MFC42 (ChroniclesKit.exe) ordinal 1008
    static const CRuntimeClass classCPropertySheet;  // MFC42 (ChroniclesKit.exe) data ordinal 1908
    static const AFX_MSGMAP messageMap;
};

// ---- Plain English: threads, image lists and menus.
class CWinThread : public CCmdTarget {
public:
    CWnd* m_pMainWnd;  // +0x20
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block below
    virtual CWnd* GetMainWnd();  // vtable +0x78, MFC40 ordinal 2909 (+0x7c is MFC42's, ChroniclesKit.exe)
#else  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll CWinApp vtable)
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
};
CWinThread* __stdcall AfxGetThread();  // MFC42 (ChroniclesKit.exe) ordinal 1175

// HTML Help (htmlhelp.h / htmlhelp.lib; statically linked in ChroniclesKit.exe at ChroniclesKit.exe 0x00408ed0; Creatures.exe
// links no HTML Help: in Creatures.exe that address falls inside another function)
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
#endif
// CImageList (afxwin.h): the vtable pointer and the HIMAGELIST are modelled (8 bytes).
class CImageList : public CObject {
public:
    HIMAGELIST m_hImageList;  // +0x04
    CImageList();             // MFC42 (ChroniclesKit.exe) ordinal 384
    virtual ~CImageList();    // MFC42 (ChroniclesKit.exe) ordinal 686
    BOOL Create(int cx, int cy, UINT nFlags, int nInitial, int nGrow);  // MFC42 (ChroniclesKit.exe) ordinal 2096
    HIMAGELIST GetSafeHandle() const { return this == NULL ? NULL : m_hImageList; }
    static CImageList* __stdcall FromHandle(HIMAGELIST hImageList);  // MFC42 (ChroniclesKit.exe) ordinal 2862
};

class CMenu : public CObject {  // vtable Hatchery.exe 0x004087d0
public:
    HMENU m_hMenu;  // +0x04
    CMenu() : m_hMenu(NULL) {}
    virtual ~CMenu() { DestroyMenu(); }
    BOOL Attach(HMENU hMenu);  // MFC42 (ChroniclesKit.exe) ordinal 1644
    HMENU Detach();            // MFC42 (ChroniclesKit.exe) ordinal 2455
    BOOL DestroyMenu();        // MFC42 (ChroniclesKit.exe) ordinal 2438
    static CMenu* __stdcall FromHandle(HMENU hMenu);  // MFC40 ordinal 2514
    HMENU GetSafeHmenu() const { return this == NULL ? NULL : m_hMenu; }
    BOOL LoadMenu(UINT nIDResource)
    {
        return Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_MENU), MAKEINTRESOURCE(nIDResource)));
    }
};
inline BOOL CWnd::SetMenu(CMenu* pMenu) { return ::SetMenu(m_hWnd, pMenu->GetSafeHmenu()); }

// ---- Plain English: the application object (one per program) and its document template.
class CDocTemplate : public CCmdTarget {  // afxwin.h (members not modelled)
};
class CSingleDocTemplate : public CDocTemplate {  // 0x6c bytes in MFC40
public:
    BYTE m_templateData[0x6c - 0x20];
    CSingleDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass);  // MFC40 ordinal 469
};
class CCommandLineInfo;

class CWinApp : public CWinThread {  // remaining CWinThread / CWinApp members up to +0xc4, not modelled
public:
    BYTE m_winAppData[0x70 - 0x24];  // the rest of CWinThread (to +0x64), m_hInstance, m_hPrevInstance, m_lpCmdLine
    int m_nCmdShow;            // +0x70
    BYTE m_winAppData1[0x88 - 0x74];
    LPCSTR m_pszHelpFilePath;  // +0x88 the full path of the help file (Creatures.hlp, next to the program)
    BYTE m_winAppData2[0xc4 - 0x8c];
    CWinApp(LPCSTR lpszAppName = NULL);  // MFC40 ordinal 504
    virtual ~CWinApp();                  // MFC42 (ChroniclesKit.exe) ordinal 815
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    virtual CDocument* OpenDocumentFile(LPCSTR lpszFileName);               // +0x80, MFC40 ordinal 4627
    virtual void AddToRecentFileList(LPCSTR lpszPathName);                  // +0x84, MFC40 ordinal 965
    virtual BOOL InitApplication();                                         // +0x88, MFC40 ordinal 3431
    virtual BOOL SaveAllModified();                                         // +0x8c, MFC40 ordinal 5070
    virtual int DoMessageBox(LPCSTR lpszPrompt, UINT nType, UINT nIDPrompt);  // +0x90, MFC40 ordinal 2197
    virtual void DoWaitCursor(int nCode);                                   // +0x94, MFC40 ordinal 2234 (1 shows the wait cursor, -1 restores it)
    virtual BOOL OnDDECommand(LPSTR lpszCommand);                           // +0x98, MFC40 ordinal 3963
    virtual void WinHelp(DWORD dwData, UINT nCmd = 1 /* HELP_CONTEXT */);   // +0x9c, MFC40 ordinal 5648
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual int ExitInstance();          // vtable +0x6c (MFC40 ordinal 2390)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL InitInstance();                 // vtable +0x54 (CWinThread's slot)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL PreTranslateMessage(MSG* pMsg);  // vtable +0x5c (MFC40 ordinal 4703)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL OnIdle(LONG lCount);            // vtable +0x64 (MFC40 ordinal 4165)
#endif
    void OnFileNew();                    // MFC40 ordinal 4084 (ID_FILE_NEW)
    void OnFileOpen();                   // MFC40 ordinal 4086 (ID_FILE_OPEN)
    static const CRuntimeClass classCWinApp;  // MFC40 data ordinal 1701
    BOOL Enable3dControls();             // MFC40 ordinal 2299
    void LoadStdProfileSettings(UINT nMaxMRU = 4);  // MFC40 ordinal 3655
    void AddDocTemplate(CDocTemplate* pTemplate);   // MFC40 ordinal 873
    void ParseCommandLine(CCommandLineInfo& rCmdInfo);  // MFC40 ordinal 4635
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual CDocument* OpenDocumentFile(LPCSTR lpszFileName);  // vtable +0x80 (MFC40 ordinal 4627)
#endif
    BOOL RunEmbedded();                  // MFC42 (ChroniclesKit.exe) ordinal 5717
    BOOL RunAutomated();                 // MFC42 (ChroniclesKit.exe) ordinal 5716
    void OnHelpFinder();                 // MFC42 (ChroniclesKit.exe) ordinal 4675
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void DoWaitCursor(int nCode);  // vtable +0x94 (1 shows the wait cursor, -1 restores it)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void WinHelp(DWORD dwData, UINT nCmd);  // vtable +0x9c, MFC40 ordinal 5648 (+0xa0 is MFC42's, ChroniclesKit.exe)
#endif
    void OnHelp();                       // MFC42 (ChroniclesKit.exe) ordinal 4673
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
};

// ---- Plain English: module state, CString (MFC's text string) and archive operators for it.
struct AFX_MODULE_STATE {
    BOOL m_bDLL;                  // +0x00
    CWinApp* m_pCurrentWinApp;    // +0x04
};
AFX_MODULE_STATE* __stdcall AfxGetModuleState();  // MFC42 (ChroniclesKit.exe) ordinal 1168
inline CWinApp* AfxGetApp() { return AfxGetModuleState()->m_pCurrentWinApp; }
void __stdcall AfxOleLockApp();    // MFC42 (ChroniclesKit.exe) ordinal 1206
void __stdcall AfxOleUnlockApp();  // MFC42 (ChroniclesKit.exe) ordinal 1223

// MFC CString: one pointer to the character data (CStringData header precedes it).
class CString {
public:
    LPSTR m_pchData;
    CString();                                  // MFC42 (ChroniclesKit.exe) ordinal 540 (MFC40: 486)
    CString(LPCSTR lpsz);                       // MFC42 (ChroniclesKit.exe) ordinal 537 (MFC40: 483)
    CString(const CString& s);                  // MFC42 (ChroniclesKit.exe) ordinal 535 (MFC40: 481)
    ~CString();                                 // MFC42 (ChroniclesKit.exe) ordinal 800 (MFC40: 706)
    const CString& operator=(const CString& s); // MFC42 (ChroniclesKit.exe) ordinal 858 (MFC40: 760)
    const CString& operator=(LPCSTR lpsz);      // MFC42 (ChroniclesKit.exe) ordinal 860 (MFC40: 762)
    BOOL LoadString(UINT nID);                  // MFC42 (ChroniclesKit.exe) ordinal 4160 (LoadStringA)
    void __cdecl Format(LPCSTR lpszFormat, ...);  // MFC42 (ChroniclesKit.exe) ordinal 2818
    const CString& operator+=(LPCSTR lpsz);       // MFC42 (ChroniclesKit.exe) ordinal 941 (MFC40: 836)
    const CString& operator+=(char ch);           // MFC42 (ChroniclesKit.exe) ordinal 940 (MFC40: 835)
    const CString& operator+=(const CString& s);  // MFC42 (ChroniclesKit.exe) ordinal 939
    CString Right(int nCount) const;              // MFC42 (ChroniclesKit.exe) ordinal 5710
    void Empty();                                 // MFC42 (ChroniclesKit.exe) ordinal 2614 (MFC40: 2293)
    void SetAt(int nIndex, char ch);              // MFC40 ordinal 5188
    void MakeLower();                             // MFC40: 3695
    void MakeReverse();                           // MFC40: 3696
    int Find(char ch) const;                      // MFC40: 2426
    char operator[](int nIndex) const { return m_pchData[nIndex]; }  // afx.inl (GetAt)
    LPSTR GetBuffer(int nMinBufLength);           // MFC40: 2557
    void TrimRight();                             // MFC40: 5570
    void ReleaseBuffer(int nNewLength = -1);      // MFC40: 4931
#ifdef _MSC_VER
    int GetLength() const { return ((const int*)m_pchData)[-2]; }  // afx.inl inline: GetData()->nDataLength (MFC40 has no export)
    BOOL IsEmpty() const { return GetLength() == 0; }              // afx.inl inline
#else
    int GetLength() const;                        // afx.inl inline (GetData()->nDataLength); out-of-line here like IsEmpty
    BOOL IsEmpty() const;                         // afx.inl inline (GetData()->nDataLength == 0); declared here so the
                                                  // native tests can supply it
#endif
    operator LPCSTR() const { return m_pchData; }
    int Compare(LPCSTR lpsz) const { return _mbscmp((const unsigned char*)m_pchData, (const unsigned char*)lpsz); }  // afx.inl (_tcscmp)
};
#ifdef _MSC_VER  // xpvalidate F06: afx.inl (MFC 4.0) CFileException::CFileException, inline: CException() (MFC40 ordinal 336),
// CString() (MFC40 ordinal 486) for m_strFileName, the members, then CString::operator=(LPCSTR) (MFC40 ordinal 762);
// as in CWinBMP::SaveBitmap 0x00409560-0x0040962e
#include <new>  // placement new (msvc-shim/new)
inline CFileException::CFileException(int cause, LONG lOsError, LPCSTR pstrFileName) : m_cause(cause), m_lOsError(lOsError)
{
    ::new ((void*)&m_strFileName) CString();
    *(CString*)&m_strFileName = pstrFileName;
}
// data audit D09: MFC 4.0 exports neither destructor (afx.h declares none; the compiler instantiates them in the
// program): ~CFileException 0x004098d0 sets the vptr 0x00433230, destroys m_strFileName (CString::~CString, MFC40
// ordinal 706) and runs ~CException (the program's copy 0x00409790); ~COleException 0x00414bc0 sets 0x00433cd8 and
// runs ~CException
inline CFileException::~CFileException()
{
    ((CString*)&m_strFileName)->~CString();
}
inline COleException::~COleException() {}
inline CFileDialog::~CFileDialog()  // xpvalidate F12 (see the class)
{
    ((CString*)((BYTE*)this + 0xb0))->~CString();
}
#endif
inline int CDC::DrawText(const CString& str, LPRECT lpRect, UINT nFormat)
{
    return DrawText((LPCSTR)str, str.GetLength(), lpRect, nFormat);
}

// ---- Plain English: command line parsing, class registration helpers, paint DC, object list
// and the OLE class factory.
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

CString __stdcall operator+(const CString& string, LPCSTR lpsz);  // MFC42 (ChroniclesKit.exe) ordinal 924
CString __stdcall operator+(const CString& string1, const CString& string2);  // MFC42 (ChroniclesKit.exe) ordinal 922
CArchive& __stdcall operator<<(CArchive& ar, const CString& string);  // MFC42 (ChroniclesKit.exe) ordinal 882 (MFC40: 784)
CArchive& __stdcall operator>>(CArchive& ar, CString& string);        // MFC42 (ChroniclesKit.exe) ordinal 879 (MFC40: 781)
CArchive& __stdcall operator<<(CArchive& ar, CTime time);             // MFC42 (ChroniclesKit.exe) ordinal 887
CArchive& __stdcall operator>>(CArchive& ar, CTime& rtime);           // MFC42 (ChroniclesKit.exe) ordinal 880
#ifdef _MSC_VER  // data audit D03: MFC 4.0 has no AfxClassInit; AFX_CLASSINIT's constructor is MFC40 #265 (thiscall,
// `mov esi, ecx ... mov eax, esi; ret 4` in mfc40.dll), called by every initialiser as `push <record>; mov ecx,
// <1-byte static>; call #265` (e.g. CBacterium's 0x0040a230: record 0x00438f58, object 0x0043bedc)
struct AFX_CLASSINIT {  // IMPLEMENT_SERIAL registers the class from a static object's constructor
    AFX_CLASSINIT(CRuntimeClass* pNewClass);  // MFC40 ordinal 265
};
#else
void __stdcall AfxClassInit(CRuntimeClass* pNewClass);                // MFC42 (ChroniclesKit.exe) ordinal 6571 (AFX_CLASSINIT)
struct AFX_CLASSINIT {  // IMPLEMENT_SERIAL registers the class from a static object's constructor
    AFX_CLASSINIT(CRuntimeClass* pNewClass) { AfxClassInit(pNewClass); }
};
#endif


class CPaintDC : public CDC {  // 0x54 bytes
public:
    HWND m_hWnd;           // +0x10
    PAINTSTRUCT m_ps;      // +0x14
    CPaintDC(CWnd* pWnd);  // MFC40 ordinal 421
    virtual ~CPaintDC();   // MFC40 ordinal 662
};

LPCSTR __stdcall AfxRegisterWndClass(UINT nClassStyle, HCURSOR hCursor = 0, HBRUSH hbrBackground = 0,
                                     HICON hIcon = 0);  // MFC42 (ChroniclesKit.exe) ordinal 1233

BOOL __stdcall AfxOleInit();                                       // MFC40 ordinal 1066
BOOL __stdcall AfxInitRichEdit();                                  // MFC42 (ChroniclesKit.exe) ordinal 6438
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
};

class COleObjectFactory : public CCmdTarget {
public:
    BYTE m_factoryData[0x2c];  // +0x20 m_pNextFactory, m_dwRegister, m_clsid, m_pRuntimeClass, m_bMultiInstance, m_lpszProgID, m_bOAT, m_xClassFactory (not modelled); 0x4c bytes in MFC40
    COleObjectFactory(REFCLSID clsid, CRuntimeClass* pRuntimeClass, BOOL bMultiInstance, LPCSTR lpszProgID);  // MFC40 ordinal 403
    virtual ~COleObjectFactory();  // MFC42 (ChroniclesKit.exe) ordinal 743
    static BOOL __stdcall RegisterAll();                  // MFC40 ordinal 4869
    static void __stdcall UpdateRegistryAll(BOOL bRegister = TRUE);  // MFC40 ordinal 5630
};

// ---- Plain English: CDocument, the base of SFCDoc (the world).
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
#ifdef _MSC_VER  // xpvalidate F04: MFC40 virtual layout (slot order from the mfc40.dll vtables, ordinals from their entries)
    // data audit D04: MFC40's own CDocument overrides of CCmdTarget virtuals (mfc40.dll's CDocument vtable 0x61b2b42c, #325)
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, void* pHandlerInfo);  // +0x14, MFC40 ordinal 3908
    virtual void OnFinalRelease();                                          // +0x18, MFC40 ordinal 4097
    virtual const AFX_MSGMAP* GetMessageMap() const;                        // +0x30, MFC40 ordinal 2926
    virtual void SetTitle(LPCSTR lpszTitle);                                // +0x54, MFC40 ordinal 5470
    virtual void SetPathName(LPCSTR lpszPathName, BOOL bAddToMRU = TRUE);   // +0x58, MFC40 ordinal 5385
    virtual BOOL IsModified() { return m_bModified; }                       // +0x5c (afxwin2.inl; exe copy 0x00404ea0)
    virtual void SetModifiedFlag(BOOL bModified = TRUE) { m_bModified = bModified; }  // +0x60 (afxwin2.inl; exe copy 0x00404eb0)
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
    virtual void OnIdle();                                                  // +0xb0, MFC40 ordinal 4163 (data audit D11: a bare `ret` in mfc40.dll, no parameter; was BOOL OnIdle(LONG))
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL OnNewDocument();    // MFC40 ordinal 4282
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void DeleteContents();   // MFC40 ordinal 2100 (vtable +0x70)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL OnOpenDocument(LPCSTR lpszPathName);  // MFC40 ordinal 4316 (vtable +0x78)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual BOOL OnSaveDocument(LPCSTR lpszPathName);  // MFC40 ordinal 4407 (vtable +0x7c)
#endif
#ifndef _MSC_VER  // xpvalidate F04: declared in the MFC40 virtual block above
    virtual void OnCloseDocument();  // MFC40 ordinal 3902 (vtable +0x80)
#endif
    void OnFileSave();               // MFC40 ordinal 4090 (ID_FILE_SAVE handler)
    void OnFileSaveAs();             // MFC40 ordinal 4091 (ID_FILE_SAVE_AS handler)
    void OnFileSendMail();           // MFC40 ordinal 4093
    void OnUpdateFileSendMail(CCmdUI* pCmdUI);  // MFC40 ordinal 4543
    static const CRuntimeClass classCDocument;  // MFC40 data ordinal 1583
    static const AFX_MSGMAP messageMap;         // MFC40 data ordinal 3727
};
