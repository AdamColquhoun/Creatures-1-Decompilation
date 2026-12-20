// ---- Overview (plain English) ----
// CPropSheet is the base of Breeder's Kit's main window: a tabbed dialog ("property sheet") that is also
// the kit's link to the running game. It:
//   - opens the OLE connection to the game's "SFC.OLE" object and wraps it in simple helpers
//     (InitMacro / LoadScript / RequestReply / SendMacro) for sending CAOS script and reading replies;
//   - asks the game who the currently selected creature is ("the subject") and what it is called;
//   - receives game events (pause, new creature selected, close) from CToolOLE and turns them into
//     virtual calls that the derived CSexSheet fills in;
//   - remembers its screen position, "always on top" flag and last open tab in the registry;
//   - drives the sound manager from a timer.
// The same class, with small differences, is used by the other kits.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") main window base (reconstruction; members in src/propsheet.cpp): CPropSheet,
// a CPropertySheet subclass (MFC40) that carries the roles of Hatchery's CHatcheryDoc (the "SFC.OLE" automation link to
// Creatures.exe: Connect / InitMacro / SendMacro, the quit macro) and CMainFrame (window position, "On Top" and the active page
// in the registry, the quit request on WM_CLOSE) plus the directory setup of Hatchery's application constructor. Funeral Kit's
// class: ported from applets/funeralkit src/propsheet.h (ticks 10-11 prep, queue 10 / 11; re-keyed by archive/match/rekey_g10.py):
// all 38 of Breeder's Kit's members are identical to Funeral Kit's modulo addresses (masked bytes: archive/match/verify_propsheet_g10.py,
// archive/logs/verify-propsheet-bytes-g10.log). Funeral Kit's 39th member SkipSubjectQuery (0x004043f0 there) is ABSENT from
// BreedersKit.exe (no function between OnInitDialog's end and OnPaint 0x004062a0, no `mov [ecx+0x210], 1` in the image); the field
// m_skipSubject +0x210 is still cleared by CreateSheet and read by OpenLink (always FALSE here). The main window is a CSexSheet
// (0x35ac, derived from it; queues 13 / 14), which overrides +0xc4 and +0xcc..+0xec and adds +0xf8 (vtable 0x0040fea0).
// 0x240 bytes, vtable 0x0040f8e8 (62 slots; COleException's 0x0040f9e0 follows), DYNAMIC class record 0x00412358 ("CPropSheet"
// 0x0041234c, schema 0xffff, no CreateObject, _GetBaseClass 0x00405af0 returns RUNTIME_CLASS(CPropertySheet)).
// Replaces the ticks-1-2 minimal declaration (OnCommunicate only; its signature is unchanged, src/toolole.cpp still calls it;
// backup archive/backups/propsheet.h.pre-g10).
// Names: OnCommunicate, the event handlers and the empty virtuals are provisional (Score Kit's, named after what they do / what
// Score Kit's CScoreSheet overrides did; Funeral Kit kept them); Connect / InitMacro / SendMacro / GetMainDirectory follow Hatchery.
// Game events (CToolOLE::Communicate -> OnCommunicate): the low byte of event->lVal selects OnEvent1 (1) / OnEvent2 (2), the
// other three bytes are passed as data[0..2]: OnEvent1 data[0] 3 = set the quit code (data[1]), 4 = OnEventData(argument);
// OnEvent2 data[0] 6 = new subject, 7 = re-read the creature name, 8 = close, 9 = toggle pause.
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "registryhandler.h"
#include "coverpage.h"
#include "layout_check.h"

// Main window base class shared by the kits: tabbed dialog + game connection + pause handling.
// The many empty virtuals below are hooks for the derived sheet (CSexSheet) to fill in.
class CPropSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPropSheet;        // 0x00412358
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00405b20

    CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x00405c50 (CSexSheet's constructor
                                                       // 0x0040ac60 is the only caller)
    virtual ~CPropSheet();                             // 0x00405d70 (scalar deleting destructor 0x00405be0, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00405b40
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x00406ac0 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00406150 (CPropertySheet's last virtual)
    // new virtuals (CSexSheet adds +0xf8 after these)
    // Game-event handlers (see OnCommunicate in propsheet.cpp for the event codes).
    virtual BOOL OnEvent1(BYTE* data, VARIANT* argument);  // +0xc8, 0x00406950 (OnCommunicate case 1)
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x004069a0 (OnCommunicate case 2; CSexSheet override 0x0040b060)
    // Hooks for the derived sheet: redraw the caption, react to a new creature, shutdown, pause and resume.
    virtual void ShowTitle();                          // +0xd0, 0x00405b50 empty (CSexSheet override 0x0040b300)
    virtual void ShowPausedTitle();                    // +0xd4, 0x00405b60 empty (CSexSheet override 0x0040b210)
    virtual void OnNewSubject();                       // +0xd8, 0x00405b70 empty (CSexSheet override 0x0040b3b0)
    virtual void OnShutdown();                         // +0xdc, 0x00405b80 empty (CSexSheet override 0x0040aef0)
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x00405b90 empty (CSexSheet override 0x0040b3a0;
                                                       // header-inline in the original source, emitted in this file here)
    virtual void OnPauseChange();                      // +0xe4, 0x00405ba0 empty (CSexSheet override 0x0040b030)
    virtual void OnResume();                           // +0xe8, 0x00405bb0 empty (CSexSheet override 0x0040b1f0)
    virtual void OnPause();                            // +0xec, 0x00405bc0 empty (CSexSheet override 0x0040b200)
    virtual void OnSpare();                            // +0xf0, 0x00405bd0 empty (never called, not overridden;
                                                       // header-inline, emitted in this file here)
    // Creates the window with its cover page (the picture shown before the real pages are added).
    virtual BOOL CreateSheet(LPCSTR text);             // +0xf4, 0x00405f20 (CSexSheet +0xf8 0x0040ae50 calls it
                                                       // with "Sex.bmp")

    // message handlers (message map 0x0040f838, entries 0x0040f840)
    // Ordinary Windows message handlers.
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00405f80 WM_CREATE
    void OnDestroy();                                  // 0x00405fd0 WM_DESTROY
    void OnPaint();                                    // 0x004062a0 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x004062b0 WM_TIMER
    void OnClose();                                    // 0x004060d0 WM_CLOSE
    void OnShowWindow(BOOL bShow, UINT nStatus);       // 0x00406bc0 WM_SHOWWINDOW

    // Helpers: set-up, opening the game link, asking about the selected creature, and the CAOS plumbing.
    void Init(CFont* font);                            // 0x00405e40 (constructor part; CSexSheet 0x0040ae40
                                                       // calls it again)
    BOOL OpenLink();                                   // 0x004062e0 (CSexSheet 0x0040af30)
    BOOL QuerySubject();                               // 0x004063a0 "dde: putv ownr" until there is a subject
    void QueryName();                                  // 0x00406430 "dde: getb cnam" into m_name
    CString GetMainDirectory();                        // 0x00406480 (Hatchery: CHatcheryApp::GetMainDirectory)
    BOOL Connect(LPCSTR progId);                       // 0x00406570
    LONG InitMacro(short mode, LONG macro);            // 0x00406640 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x004066c0
    BOOL IsPaused();                                   // 0x00406710 (CSexSheet 0x0040b3c0, the pages 0x00408e50 / 0x0040cd00)
    void EnableAutoPause(BOOL enable);                 // 0x00406720 (CSexSheet 0x0040b3c0)
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x00406740 (LoadMacro, DISPID 5)
    BOOL SendMacro(LPCSTR script);                     // 0x004067d0 (ExecuteMacro, DISPID 2, in a temporary macro; OnClose
                                                       // calls it)
    BOOL RequestReply(LONG macro);                     // 0x00406890 (RequestMacro, DISPID 1)
    // the game's applet events, forwarded by CToolOLE::Communicate: the low byte of event->lVal selects 1 / 2 (virtual
    // handlers +0xc8 / +0xcc with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x004068f0

    // Data: the game link, the kit's registry key, the cover page, script holder handles, pause flags,
    // the selected creature's name, timers and the shared 4 KB text buffer used for scripts and replies.
    SfcDispatch m_sfc;            // +0x08c the "SFC.OLE" automation driver (Creatures.exe)
    CRegistryHandler m_registry;  // +0x094 HKCU "...\Creatures 1\Breeder's Kit" (CSexSheet::OnCreate 0x0040ae60 opens it)
    CCoverPage m_coverPage;       // +0x0b0 the first page (CreateSheet)
    LONG m_macro;                 // +0x1f8 the server-side macro (QuerySubject's InitMacro)
    BOOL m_onTop;                 // +0x1fc registry "On Top": SetWindowPos(&wndTopMost) in OnInitDialog
    BYTE m_quitCode;              // +0x200 the %d of the quit macro (OnEvent1 case 3)
    BOOL m_paused;                // +0x204 OnEvent2 case 9 toggles it
    BOOL m_ignoreActivate;        // +0x208 EnableAutoPause(FALSE) sets it: the next WM_ACTIVATE does not pause
    CString m_name;               // +0x20c the creature's name ("dde: getb cnam")
    BOOL m_skipSubject;           // +0x210 OpenLink skips QuerySubject / QueryName (nothing in BreedersKit.exe sets it:
                                  //        CreateSheet clears it; Funeral Kit's SkipSubjectQuery is absent)
    CFont* m_font;                // +0x214 WM_SETFONT in OnCreate, the cover page's font
    UINT m_unlinked;              // +0x218 1 (Init) until OpenLink clears it; CSexSheet::OnInitDialog 0x0040aea0
                                  //        also uses it as its timer's id (post-incremented)
    UINT m_timerId;               // +0x21c the id given to SetTimer in OnInitDialog (post-incremented), compared by OnTimer,
                                  //        killed by OnDestroy (never initialised in this class)
    UINT m_unknown220;            // +0x220 not used by this class (CSexSheet::OnInitDialog 0x0040aea0 stores its
                                  //        SetTimer result, 0x0040af00 compares it)
    UINT m_timer;                 // +0x224 SetTimer's result (OnInitDialog)
    BOOL m_activatePaused;        // +0x228 paused by a WM_ACTIVATE (WindowProc)
    char* m_buffer;               // +0x22c 0x1000-byte BSTR (SysAllocStringByteLen(NULL, 0x1000), OpenLink): the scripts sent
                                  //        and the server's replies
    BSTR m_reply;                 // +0x230 the reply VARIANT's value after LoadScript / SendMacro / RequestReply
    BOOL m_closing;               // +0x234 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    BOOL m_autoPaused;            // +0x238 set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    CString m_unknown23c;         // +0x23c constructed / destroyed only

    static const AFX_MSGMAP messageMap;                // 0x0040f838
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
