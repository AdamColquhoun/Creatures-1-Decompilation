// ---- Overview (plain English) ----
// CPropSheet: the base class of the Object Injector's main window, a tabbed dialog ("property sheet")
// that also owns the link to the running game. It knows how to connect to Creatures.exe over OLE, send
// it CAOS scripts and read replies, follow the game's notifications (creature selected / gone, game
// paused) and remember the window's position in the registry. CInjectorSheet derives from it and adds
// the actual injector page. The empty virtual "hooks" below exist so derived sheets can react to events.
// Injector.exe (Creatures 1 applet "Object Injector") main window base (reconstruction; members in src/propsheet.cpp): CPropSheet,
// a CPropertySheet subclass (MFC40) that carries the roles of Hatchery's CHatcheryDoc (the "SFC.OLE" automation link to
// Creatures.exe: Connect / InitMacro / SendMacro, the quit macro) and CMainFrame (window position, "On Top" and the active page
// in the registry, the quit request on WM_CLOSE) plus the directory setup of Hatchery's application constructor. Score Kit's
// class (applets/scorekit src/propsheet.h, tick 5): 38 of its 39 members identical modulo addresses (archive/match/pair_spans.py
// --segments, archive/logs/pair-propsheet.log), SkipSubjectQuery absent. The main window is a CInjectorSheet (0xa28, derived
// from it; queue 12), which overrides +0xc4 and the empty virtuals +0xd0..+0xdc / +0xe4..+0xec and adds +0xf8.
// 0x240 bytes, vtable 0x0040bcb8 (62 slots; COleException's 0x0040bdb0 follows), DYNAMIC class record 0x0040e570 ("CPropSheet"
// 0x0040e560, schema 0xffff, no CreateObject, _GetBaseClass 0x00408d50 returns RUNTIME_CLASS(CPropertySheet)).
// Tick 5 replaced the tick-4 minimal declaration (OnCommunicate only; its signature is unchanged, src/toolole.cpp still calls it).
// Names: OnCommunicate, the event handlers and the empty virtuals are provisional (Score Kit's, named after what they do / what
// Score Kit's CScoreSheet overrides did); Connect / InitMacro / SendMacro / GetMainDirectory follow Hatchery.
// Game events (CToolOLE::Communicate -> OnCommunicate): the low byte of event->lVal selects OnEvent1 (1) / OnEvent2 (2), the
// other three bytes are passed as data[0..2]: OnEvent1 data[0] 3 = set the quit code (data[1]), 4 = OnEventData(argument);
// OnEvent2 data[0] 6 = new subject, 7 = re-read the creature name, 8 = close, 9 = toggle pause.
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "registryhandler.h"
#include "coverpage.h"
#include "layout_check.h"

// The kit's main window base: property sheet + game link + registry settings.
class CPropSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPropSheet;        // 0x0040e570
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00408d80

    CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x00408e90 (CInjectorSheet's constructor
                                                       // 0x00405370 is the only caller)
    virtual ~CPropSheet();                             // 0x00408fb0 (scalar deleting destructor 0x00408e20, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00408da0
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x00409d00 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00409390 (CPropertySheet's last virtual)
    // new virtuals (CInjectorSheet adds +0xf8 after these)
    virtual BOOL OnEvent1(BYTE* data, VARIANT* argument);  // +0xc8, 0x00409b90 (OnCommunicate case 1)
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x00409be0 (OnCommunicate case 2)
    virtual void ShowTitle();                          // +0xd0, 0x00408db0 empty (CInjectorSheet override 0x004056e0)
    virtual void ShowPausedTitle();                    // +0xd4, 0x00408dc0 empty (CInjectorSheet override 0x00405610)
    virtual void OnNewSubject();                       // +0xd8, 0x00408dd0 empty (CInjectorSheet override 0x00405780)
    virtual void OnShutdown();                         // +0xdc, 0x00408de0 empty (CInjectorSheet override 0x00405520, empty too)
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x00405330 empty (not overridden; emitted in the
                                                       // CInjectorSheet file: header-inline in the original source)
    virtual void OnPauseChange();                      // +0xe4, 0x00408df0 empty (CInjectorSheet override 0x004057b0)
    virtual void OnResume();                           // +0xe8, 0x00408e00 empty (CInjectorSheet override 0x00405790)
    virtual void OnPause();                            // +0xec, 0x00408e10 empty (CInjectorSheet override 0x004057a0)
    virtual void OnSpare();                            // +0xf0, 0x00405340 empty (never called, not overridden; emitted in
                                                       // the CInjectorSheet file too)
    virtual BOOL CreateSheet(LPCSTR text);             // +0xf4, 0x00409160 (CInjectorSheet +0xf8 0x00405490 calls it
                                                       // with "Jigsaw.bmp")

    // message handlers (message map 0x0040bc08, entries 0x0040bc10)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x004091c0 WM_CREATE
    void OnDestroy();                                  // 0x00409210 WM_DESTROY
    void OnPaint();                                    // 0x004094e0 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x004094f0 WM_TIMER
    void OnClose();                                    // 0x00409310 WM_CLOSE
    void OnShowWindow(BOOL bShow, UINT nStatus);       // 0x00409e00 WM_SHOWWINDOW

    void Init(CFont* font);                            // 0x00409080 (constructor part; CInjectorSheet::InitSheet 0x00405480
                                                       // calls it again)
    // (Score Kit's SkipSubjectQuery(), m_skipSubject = TRUE, is absent from Injector.exe: unreferenced, dropped by /OPT:REF;
    // CInjectorSheet::OnInitDialog 0x004054e0 does not call it, so m_skipSubject is never set here)
    BOOL OpenLink();                                   // 0x00409520 (CInjectorSheet::AddInjectorPage 0x00405560)
    BOOL QuerySubject();                               // 0x004095e0 "dde: putv ownr" until there is a subject
    void QueryName();                                  // 0x00409670 "dde: getb cnam" into m_name
    CString GetMainDirectory();                        // 0x004096c0 (Hatchery: CHatcheryApp::GetMainDirectory)
    BOOL Connect(LPCSTR progId);                       // 0x004097b0
    LONG InitMacro(short mode, LONG macro);            // 0x00409880 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x00409900
    BOOL IsPaused();                                   // 0x00409950 (CInjectorSheet::OnSize 0x004057d0)
    void EnableAutoPause(BOOL enable);                 // 0x00409960 (CInjectorSheet::OnSize 0x004057d0)
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x00409980 (LoadMacro, DISPID 5)
    BOOL SendMacro(LPCSTR script);                     // 0x00409a10 (ExecuteMacro, DISPID 2, in a temporary macro; OnClose
                                                       // and CObjectInjectorDlg 0x00402550 call it)
    BOOL RequestReply(LONG macro);                     // 0x00409ad0 (RequestMacro, DISPID 1)
    // the game's applet events, forwarded by CToolOLE::Communicate: the low byte of event->lVal selects 1 / 2 (virtual
    // handlers +0xc8 / +0xcc with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x00409b30

    // the OLE connection used to send CAOS scripts to the game
    SfcDispatch m_sfc;            // +0x08c the "SFC.OLE" automation driver (Creatures.exe)
    // where the window position / On Top / last tab are stored
    CRegistryHandler m_registry;  // +0x094 HKCU "...\Creatures 1\Injector Kit" (CInjectorSheet::OnCreate 0x004054a0 opens it)
    // the picture page shown first (and alone until the link is up)
    CCoverPage m_coverPage;       // +0x0b0 the first page (CreateSheet)
    // handle of the game-side script runner used for the creature queries
    LONG m_macro;                 // +0x1f8 the server-side macro (QuerySubject's InitMacro)
    // the "keep window always on top" setting
    BOOL m_onTop;                 // +0x1fc registry "On Top": SetWindowPos(&wndTopMost) in OnInitDialog
    // the kit's slot number in the game (7 for the Injector), told by the game in event 1 / 3
    BYTE m_quitCode;              // +0x200 the %d of the quit macro (OnEvent1 case 3)
    // TRUE while the game itself is paused
    BOOL m_paused;                // +0x204 OnEvent2 case 9 toggles it
    // skip the auto-pause on the next activation
    BOOL m_ignoreActivate;        // +0x208 EnableAutoPause(FALSE) sets it: the next WM_ACTIVATE does not pause
    // the selected creature's name (not shown anywhere in the Injector)
    CString m_name;               // +0x20c the creature's name ("dde: getb cnam")
    // never TRUE in the Injector, so it always asks for a selected creature
    BOOL m_skipSubject;           // +0x210 OpenLink skips QuerySubject / QueryName (CreateSheet clears it; nothing in
                                  //        Injector.exe sets it)
    // the font for the sheet and its pages (owned by the app)
    CFont* m_font;                // +0x214 WM_SETFONT in OnCreate, the cover page's font
    // nonzero until OpenLink ran; also abused as a timer id
    UINT m_unlinked;              // +0x218 1 (Init) until OpenLink clears it; CInjectorSheet also uses it as its start
                                  //        timer's id
    // the sound timer's id (uninitialised: see R-INJ-01 in propsheet.cpp)
    UINT m_timerId;               // +0x21c the id given to SetTimer in OnInitDialog (post-incremented), compared by OnTimer,
                                  //        killed by OnDestroy (never initialised in this class)
    UINT m_unknown220;            // +0x220 CInjectorSheet's start timer (OnInitDialog 0x004054e0)
    UINT m_timer;                 // +0x224 SetTimer's result (OnInitDialog)
    // TRUE while the window has paused itself because it was activated
    BOOL m_activatePaused;        // +0x228 paused by a WM_ACTIVATE (WindowProc)
    // the 4 KB text buffer shared by every script and every reply
    char* m_buffer;               // +0x22c 0x1000-byte BSTR (SysAllocStringByteLen(NULL, 0x1000), OpenLink): the scripts sent
                                  //        and the server's replies
    BSTR m_reply;                 // +0x230 the reply VARIANT's value after LoadScript / SendMacro / RequestReply
    // TRUE once closing started: SendMacro then keeps its holder so APP: QUIT runs
    BOOL m_closing;               // +0x234 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    // TRUE during an auto pause; the game's own pause toggle is then ignored
    BOOL m_autoPaused;            // +0x238 set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    CString m_unknown23c;         // +0x23c constructed / destroyed only

    static const AFX_MSGMAP messageMap;                // 0x0040bc08
};
VALIDATE_SIZE(CPropSheet, 0x240);
VALIDATE_OFFSET(CPropSheet, m_psh, 0x40);
VALIDATE_OFFSET(CPropSheet, m_sfc, 0x8c);
VALIDATE_OFFSET(CPropSheet, m_registry, 0x94);
VALIDATE_OFFSET(CPropSheet, m_coverPage, 0xb0);
VALIDATE_OFFSET(CPropSheet, m_macro, 0x1f8);
VALIDATE_OFFSET(CPropSheet, m_quitCode, 0x200);
VALIDATE_OFFSET(CPropSheet, m_name, 0x20c);
VALIDATE_OFFSET(CPropSheet, m_font, 0x214);
VALIDATE_OFFSET(CPropSheet, m_buffer, 0x22c);
VALIDATE_OFFSET(CPropSheet, m_autoPaused, 0x238);
VALIDATE_OFFSET(CPropSheet, m_unknown23c, 0x23c);
