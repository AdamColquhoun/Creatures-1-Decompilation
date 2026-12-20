// ---- Overview (plain English) ----
// Declarations for the main window (CMainFrame, see mainframe.cpp) and the applet table it keeps:
// each AppletSlot describes one kit program that can be opened from the menu, and AppletDispatch is
// the OLE connection used to send it event notifications.
//
// Creatures.exe (Creatures 1) main frame window (reconstruction): the single CMainFrame (g_mainFrame) is the
// application's CFrameWnd. It owns the toolbar (with the speech combo box) and the event bar, keeps the window
// position in the registry, passes the palette messages and the world timer on to the view and the document, and
// holds the table of up to 20 OLE applets (menu commands 0x8086 + index; at most 4 open at once).
// Members are in src/mainframe.cpp; the DECLARE_DYNCREATE members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "eventbar.h"
#include "mytoolbar.h"

// One argument of an applet notification, laid out exactly like an OLE VARIANT holding a 32-bit int.
struct AppletArg {  // a VARIANT (16 bytes) as the applet dispatch takes it
    WORD m_type;       // +0x00 3 = VT_I4
    WORD m_reserved[3];
    long m_value;      // +0x08
    long m_unused;
};
// The OLE connection to one running applet kit (MFC's COleDispatchDriver, declared here by hand).
struct AppletDispatch {   // an applet's OLE dispatch driver (a COleDispatchDriver: its MFC members are the MFC40 imports)
    void* m_lpDispatch;   // +0x00 NULL until ConnectApplet
    BOOL m_bAutoRelease;  // +0x04
    AppletDispatch();                                     // MFC40 392 COleDispatchDriver::COleDispatchDriver
    ~AppletDispatch() { ReleaseDispatch(); }              // inline ~COleDispatchDriver (afxdisp.inl)
    const AppletDispatch& operator=(const AppletDispatch& source);  // MFC40 745 COleDispatchDriver::operator=
    BOOL CreateDispatch(LPCSTR progID, COleException* error = NULL);  // MFC40 1862 COleDispatchDriver::CreateDispatch
    long Notify(AppletArg* event, AppletArg* argument);   // 0x00409ae0 (src/applet.cpp) InvokeHelper(1, method, VT_BOOL)
    void __cdecl InvokeHelper(DISPID dispID, WORD flags, VARTYPE vtRet, void* pvRet, const BYTE* paramInfo, ...);  // MFC40 3537
    void ReleaseDispatch();                               // MFC40 4933 COleDispatchDriver::ReleaseDispatch
};
#pragma pack(push, 1)  // the slots are 0xae bytes (their dispatch drivers are unaligned)
// One entry of the Applets menu: the kit's name, menu text, status prompt, toolbar image, a state
// set by CAOS, and its OLE connection while it is open.
struct AppletSlot {  // one OLE applet (the slot constructor 0x0041d490 / destructor 0x00414470 are compiler-generated)
    char m_name[0x20];          // +0x00 the applet's name (ConnectApplet creates the dispatch from it; SetAppletState looks it up)
    char m_menuText[0x20];      // +0x20 its menu command's text (LoadApplets appends it to the applet menu)
    char m_prompt[0x64];        // +0x40 the status bar prompt of its menu command
    BYTE m_image;               // +0xa4 toolbar image digit + 6 (ParseAppletEntry adds 6 to the entry's last field)
    BYTE m_state;               // +0xa5 set by SetAppletState (the CAOS command TOOL sets 1)
    AppletDispatch m_dispatch;  // +0xa6 the applet is open while m_dispatch.m_lpDispatch != NULL
};
// The main window. One instance, reached through g_mainFrame.
class CMainFrame : public CFrameWnd {  // 0xfe4 bytes, vtable 0x00433ee0, CRuntimeClass 0x00439978 (DECLARE_DYNCREATE)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x0041d2b0
    static const CRuntimeClass classCMainFrame;        // 0x00439978 (its _GetBaseClass, 0x0041d320, returns RUNTIME_CLASS(CFrameWnd))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0041d350

    int m_appletCount;          // +0xc0 slots in use
    AppletSlot m_applets[20];   // +0xc4
    int m_openApplets;          // +0xe5c applets open now (ConnectApplet adds, CloseApplet subtracts)
    CEventBar m_eventBar;       // +0xe60
    MyToolBar m_toolBar;        // +0xefc

    CMainFrame();                                      // 0x0041d380 sets g_mainFrame (the destructor is implicit: 0x0041d5f0, scalar deleting destructor 0x0041d470)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);    // vtable +0x60, 0x0041d790 the saved window position
    virtual void GetMessageString(UINT nID, CString& rMessage) const;  // vtable +0xc8, 0x0041d850 the applet prompts
    virtual void ActivateFrame(int nCmdShow = -1);     // vtable +0xd0, 0x0041e320 (MFC40 CFrameWnd::ActivateFrame #862; was named OnUpdateFrameMenu)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0041d370

    void SetAppletState(const char* name, BYTE state); // 0x0041d8a0 the slot with that name gets m_state
    BOOL UpdateCreatureMenu();                         // 0x0041e350 rebuilds g_population and the creature menu (FALSE: no menu / API failure)
    void UpdateTitle();                                // 0x0041e730 "Creatures" and the selected creature's name
    void LocaliseMenu();                               // 0x0041e7f0 the menu bar's placeholder titles from the string table

    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0041d6a0 WM_CREATE
    void OnApplet(UINT nID);                           // 0x0041d920 ON_COMMAND_RANGE(0x8086, 0x808f) opens / closes the applet
    void OnUpdateApplet(CCmdUI* pCmdUI);               // 0x0041d990 ON_UPDATE_COMMAND_UI_RANGE(0x8086, 0x808f)
    BOOL OnQueryNewPalette();                          // 0x0041da80 WM_QUERYNEWPALETTE
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0041da90 WM_PALETTECHANGED
    void OnClose();                                    // 0x0041dac0 WM_CLOSE saves the window position
    void OnGetMinMaxInfo(MINMAXINFO* lpMMI);           // 0x0041db20 WM_GETMINMAXINFO the view no larger than the world window allows
    void OnLearnAllWords();                            // 0x0041e310 ON_COMMAND(0x8009) the selected creature learns every word
    void OnTimer(UINT nIDEvent);                       // 0x0041dc10 WM_TIMER the world tick

    static const AFX_MSGMAP messageMap;                // 0x00433d70
};
#pragma pack(pop)
#ifdef _MSC_VER
VALIDATE_SIZE(AppletSlot, 0xae);
VALIDATE_SIZE(CMainFrame, 0xfe4);
VALIDATE_OFFSET(CMainFrame, m_appletCount, 0xc0);
VALIDATE_OFFSET(CMainFrame, m_openApplets, 0xe5c);
VALIDATE_OFFSET(CMainFrame, m_eventBar, 0xe60);
VALIDATE_OFFSET(CMainFrame, m_toolBar, 0xefc);
#endif
extern CMainFrame* g_mainFrame;  // 0x0043a140
extern int g_skipMinMaxInfo;     // 0x004399a0 set while the frame is iconic: the next WM_GETMINMAXINFO is passed over
BOOL CloseApplet(int slot);      // 0x00414b00 (src/applet.cpp) releases the slot's dispatch, one open applet less
