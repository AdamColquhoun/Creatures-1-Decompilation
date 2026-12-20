// ---- Overview (plain English) ----
// CPropSheet is the common base of every kit's main window (shared, with small differences, by the other kits).
// It is a tabbed property sheet that also:
//  - holds the OLE automation link to the running game ("SFC.OLE") and sends it CAOS script text
//    (Connect, InitMacro, LoadScript, RequestReply, SendMacro);
//  - receives the game's event notifications (OnCommunicate, called from CToolOLE) and splits them into
//    virtual handlers that each kit overrides;
//  - remembers the window position, "always on top" and the last open tab in the registry;
//  - pauses itself when it gets the keyboard focus, and asks the game to close it ("app: quit") on WM_CLOSE.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") main window base (reconstruction; members in src/propsheet.cpp): CPropSheet,
// a CPropertySheet subclass (MFC40) that carries the roles of Hatchery's CHatcheryDoc (the "SFC.OLE" automation link to
// Creatures.exe: Connect / InitMacro / SendMacro, the quit macro) and CMainFrame (window position, "On Top" and the active page
// in the registry, the quit request on WM_CLOSE) plus the directory setup of Hatchery's application constructor. Injector's /
// Score Kit's class: ported from applets/injector src/propsheet.h (ticks 9-12 prep, queue 10 / 11; re-keyed by
// archive/match/rekey_g9_12.py): all 38 of Injector's members identical modulo addresses (archive/match/pair_spans.py --segments,
// archive/logs/pair-propsheet.log; OnEventData / OnSpare are in this file here), + SkipSubjectQuery 0x004043f0 (Injector dropped it;
// Score Kit's 0x00401f50, byte-identical) = Score Kit's full 39. The main window is a CFuneralSheet (0x7f4, derived from it; queue 15),
// which overrides +0xc4, OnEvent2 +0xcc, +0xd0, +0xd8 and +0xe0..+0xec and adds +0xf8 (vtable 0x0040ed48).
// 0x240 bytes, vtable 0x0040e658 (62 slots; COleException's 0x0040e750 follows), DYNAMIC class record 0x004111f8 ("CPropSheet"
// 0x004111e8, schema 0xffff, no CreateObject, _GetBaseClass 0x00403c40 returns RUNTIME_CLASS(CPropertySheet)).
// Replaces the ticks-5-8 minimal declaration (OnCommunicate only; its signature is unchanged, src/toolole.cpp still calls it;
// backup archive/backups/propsheet.h.minimal-g5-8).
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

// The shared kit main window (see the overview). The Funeral Kit's CFuneralSheet derives from it.
class CPropSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPropSheet;        // 0x004111f8
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00403c70

    CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x00403da0 (CFuneralSheet's constructor
                                                       // 0x00407180 is the only caller)
    virtual ~CPropSheet();                             // 0x00403ec0 (scalar deleting destructor 0x00403d30, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00403c90
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x00404c20 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x004042a0 (CPropertySheet's last virtual)
    // new virtuals (CFuneralSheet adds +0xf8 after these)
    virtual BOOL OnEvent1(BYTE* data, VARIANT* argument);  // +0xc8, 0x00404ab0 (OnCommunicate case 1)
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x00404b00 (OnCommunicate case 2; CFuneralSheet override 0x00408330)
    virtual void ShowTitle();                          // +0xd0, 0x00403ca0 empty (CFuneralSheet override 0x004082f0)
    virtual void ShowPausedTitle();                    // +0xd4, 0x00403cb0 empty (not overridden)
    virtual void OnNewSubject();                       // +0xd8, 0x00403cc0 empty (CFuneralSheet override 0x00408300, empty too)
    virtual void OnShutdown();                         // +0xdc, 0x00403cd0 empty (not overridden)
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x00403ce0 empty (CFuneralSheet override 0x004083e0;
                                                       // header-inline in the original source, emitted in this file here)
    virtual void OnPauseChange();                      // +0xe4, 0x00403cf0 empty (CFuneralSheet override 0x00408310)
    virtual void OnResume();                           // +0xe8, 0x00403d00 empty (CFuneralSheet override 0x004083c0)
    virtual void OnPause();                            // +0xec, 0x00403d10 empty (CFuneralSheet override 0x004083d0)
    virtual void OnSpare();                            // +0xf0, 0x00403d20 empty (never called, not overridden;
                                                       // header-inline, emitted in this file here)
    virtual BOOL CreateSheet(LPCSTR text);             // +0xf4, 0x00404070 (CFuneralSheet +0xf8 0x00407420 calls it
                                                       // with "Funeral.bmp")

    // message handlers (message map 0x0040e5a8, entries 0x0040e5b0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x004040d0 WM_CREATE
    void OnDestroy();                                  // 0x00404120 WM_DESTROY
    void OnPaint();                                    // 0x00404400 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00404410 WM_TIMER
    void OnClose();                                    // 0x00404220 WM_CLOSE
    void OnShowWindow(BOOL bShow, UINT nStatus);       // 0x00404d20 WM_SHOWWINDOW

    void Init(CFont* font);                            // 0x00403f90 (constructor part; CFuneralSheet 0x004073d0
                                                       // calls it again)
    void SkipSubjectQuery();                           // 0x004043f0 m_skipSubject = TRUE (CFuneralSheet::OnInitDialog 0x00407550;
                                                       // Score Kit's 0x00401f50, absent from Injector.exe)
    BOOL OpenLink();                                   // 0x00404440 (CFuneralSheet 0x004075e0)
    BOOL QuerySubject();                               // 0x00404500 "dde: putv ownr" until there is a subject
    void QueryName();                                  // 0x00404590 "dde: getb cnam" into m_name
    CString GetMainDirectory();                        // 0x004045e0 (Hatchery: CHatcheryApp::GetMainDirectory)
    BOOL Connect(LPCSTR progId);                       // 0x004046d0
    LONG InitMacro(short mode, LONG macro);            // 0x004047a0 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x00404820
    BOOL IsPaused();                                   // 0x00404870 (CFuneralSheet::OnSize 0x004085b0)
    void EnableAutoPause(BOOL enable);                 // 0x00404880 (CFuneralSheet::OnSize 0x004085b0)
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x004048a0 (LoadMacro, DISPID 5)
    BOOL SendMacro(LPCSTR script);                     // 0x00404930 (ExecuteMacro, DISPID 2, in a temporary macro; OnClose
                                                       // calls it)
    BOOL RequestReply(LONG macro);                     // 0x004049f0 (RequestMacro, DISPID 1)
    // the game's applet events, forwarded by CToolOLE::Communicate: the low byte of event->lVal selects 1 / 2 (virtual
    // handlers +0xc8 / +0xcc with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x00404a50

    // m_sfc: the OLE connection to the game (empty until OpenLink).
    SfcDispatch m_sfc;            // +0x08c the "SFC.OLE" automation driver (Creatures.exe)
    // m_registry: this kit's own settings key.
    CRegistryHandler m_registry;  // +0x094 HKCU "...\Creatures 1\Funeral Kit" (CFuneralSheet::OnCreate 0x00407450 opens it)
    // m_coverPage: tab 0, the kit's title picture.
    CCoverPage m_coverPage;       // +0x0b0 the first page (CreateSheet)
    // m_macro: handle of a script runner inside the game (the game's own memory address, used as an id).
    LONG m_macro;                 // +0x1f8 the server-side macro (QuerySubject's InitMacro)
    // m_onTop: keep the window above other windows.
    BOOL m_onTop;                 // +0x1fc registry "On Top": SetWindowPos(&wndTopMost) in OnInitDialog
    // m_quitCode: the kit's applet slot number in the game (9 for the Funeral Kit), told by the game when it
    // connects; sent back in "app: quit <n>" so the game knows which kit is closing.
    BYTE m_quitCode;              // +0x200 the %d of the quit macro (OnEvent1 case 3)
    // m_paused: the game is paused (base-class handling of event 9; the Funeral Kit uses its own flag).
    BOOL m_paused;                // +0x204 OnEvent2 case 9 toggles it
    // m_ignoreActivate: skip the auto-pause on the next activation.
    BOOL m_ignoreActivate;        // +0x208 EnableAutoPause(FALSE) sets it: the next WM_ACTIVATE does not pause
    // m_name: the selected creature's name (kits that track a creature; the Funeral Kit puts its caption here).
    CString m_name;               // +0x20c the creature's name ("dde: getb cnam")
    // m_skipSubject: do not ask the game for the selected creature when linking (the Funeral Kit sets it).
    BOOL m_skipSubject;           // +0x210 OpenLink skips QuerySubject / QueryName (SkipSubjectQuery sets it, CreateSheet
                                  //        clears it)
    // m_font: the font all pages use (owned by the application).
    CFont* m_font;                // +0x214 WM_SETFONT in OnCreate, the cover page's font
    // m_unlinked: nonzero until the link to the game has been attempted.
    UINT m_unlinked;              // +0x218 1 (Init) until OpenLink clears it; CFuneralSheet also uses it as its start
                                  //        timer's id
    // m_timerId: id of the sound-update timer (see R-FUN-09 in propsheet.cpp).
    UINT m_timerId;               // +0x21c the id given to SetTimer in OnInitDialog (post-incremented), compared by OnTimer,
                                  //        killed by OnDestroy (never initialised in this class)
    // m_unknown220: the derived sheet's one-shot "open the link" timer.
    UINT m_unknown220;            // +0x220 CFuneralSheet's start timer (OnInitDialog 0x00407550)
    // m_timer: what SetTimer returned for the sound-update timer.
    UINT m_timer;                 // +0x224 SetTimer's result (OnInitDialog)
    // m_activatePaused: paused because the window was activated from the keyboard (WindowProc).
    BOOL m_activatePaused;        // +0x228 paused by a WM_ACTIVATE (WindowProc)
    // m_buffer: 4 KB text buffer shared with the game: scripts go out in it and replies come back in it.
    char* m_buffer;               // +0x22c 0x1000-byte BSTR (SysAllocStringByteLen(NULL, 0x1000), OpenLink): the scripts sent
                                  //        and the server's replies
    // m_reply: points at the reply text (in practice always m_buffer, which the game fills in place).
    BSTR m_reply;                 // +0x230 the reply VARIANT's value after LoadScript / SendMacro / RequestReply
    // m_closing: the window is closing (the quit script's runner is then not freed).
    BOOL m_closing;               // +0x234 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    // m_autoPaused: the activation pause is on; game pause events are ignored meanwhile.
    BOOL m_autoPaused;            // +0x238 set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    // m_unknown23c: unused.
    CString m_unknown23c;         // +0x23c constructed / destroyed only

    static const AFX_MSGMAP messageMap;                // 0x0040e5a8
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
