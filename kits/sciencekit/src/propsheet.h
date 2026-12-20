// ---- Overview (plain English) ----
// CPropSheet is the generic main window shared by the kits: a tabbed dialog
// ("property sheet") with a cover page in front. Besides being a window it is
// the kit's telephone line to the game. It connects to the game's "SFC.OLE"
// automation object, creates "macros" (script runners living inside the game),
// sends them CAOS script text and reads back the text replies. It also
// receives notifications from the game (new creature selected, pause, close)
// through CToolOLE, remembers the window position / "always on top" / last tab
// in the registry, and pauses the kit when it loses focus.
// CScienceSheet (sciencesheet.h) derives from it and adds the five Science Kit
// pages.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") main window base (reconstruction; members in src/propsheet.cpp): CPropSheet, a
// CPropertySheet subclass (MFC40) that carries the roles of Hatchery's CHatcheryDoc (the "SFC.OLE" automation link to Creatures.exe:
// Connect / InitMacro / SendMacro, the quit macro) and CMainFrame (window position, "On Top" and the active page in the registry, the
// quit request on WM_CLOSE) plus the directory setup of Hatchery's application constructor. Queues 9 / 10 / 11 (CPropSheet A / B / C,
// queue groups 9-11 prep 2026-12-13). Health Kit's class (applets/healthkit src/propsheet.h, read-only, its FINAL version; there Owner's
// Kit's 38 members + 4) without Health Kit's UINT-caption constructor and SkipSubjectQuery (neither exists in ScienceKit.exe): its 40
// members are identical (masked) to this program's bytes and to Health Kit's / Owner's Kit's counterparts
// (archive/match/verify_ported_g9_11.py, archive/logs/verify-ported-g9-11.log, problems 0). DecodeMoniker 0x0040ba10 (Owner's Kit's
// CCertificatePage::DecodeMoniker text) and CheckPrivileges 0x0040ba50 (Health Kit's NEW, invented name) are CALLED here, unlike in
// Health Kit: DecodeMoniker once from CChromosonePage 0x00410130 (queue 26, call 0x004101d0), CheckPrivileges once from CInjectPage
// 0x0040a460 (queue 18, call 0x0040a4a9, level "Cheese" 0x00416520).
// Replaces the queue groups 1-3 minimal declaration (OnCommunicate only; its signature is unchanged, src/toolole.cpp still calls it;
// backup archive/backups/src.pre-g9prep/propsheet.h); a shared-header change: the locked suites were rerun / regated (NOTES.md, queue
// groups 9-11 prep entry).
// OnEventData 0x004081e0 and OnSpare 0x004081f0 (header-inline empty virtuals in the original source) are emitted in CScienceSheet's
// file here (queue 13's span; as Owner's Kit's OnSpare sat in COwnerSheet's file): they are slots +0xe0 / +0xf0 of both this class's
// vtable 0x00413240 and CScienceSheet's 0x00412a30, so they are this class's bodies, not overrides. The main window is a CScienceSheet
// (0xa0a8 bytes, derived from it; queues 13 / 14, vtable 0x00412a30), which overrides +0x00, +0x04, +0x30, +0xc4, +0xd0..+0xdc and
// +0xe4..+0xec (not WindowProc +0x9c, not OnEvent1 / OnEvent2 +0xc8 / +0xcc, not OnEventData +0xe0, not OnSpare +0xf0, not
// CreateSheet +0xf4) and adds +0xf8 (0x00408410: CreateSheet("Science.bmp" 0x004163e8)).
// 0x240 bytes, vtable 0x00413240 (62 slots; COleException's 0x00413338 follows), DYNAMIC class record 0x00416598 ("CPropSheet"
// 0x00416588, schema 0xffff, no CreateObject, _GetBaseClass 0x0040b0a0 returns RUNTIME_CLASS(CPropertySheet)), AFX_CLASSINIT object
// 0x0041697c, message map 0x00413190.
// Names: OnCommunicate, the event handlers and the empty virtuals are provisional (Score Kit's, named after what they do / what Score
// Kit's CScoreSheet overrides did; the siblings kept them); Connect / InitMacro / SendMacro / GetMainDirectory follow Hatchery;
// DecodeMoniker is Owner's Kit's name, CheckPrivileges Health Kit's (invented).
// Game events (CToolOLE::Communicate -> OnCommunicate): the low byte of event->lVal selects OnEvent1 (1) / OnEvent2 (2), the other
// three bytes are passed as data[0..2]: OnEvent1 data[0] 3 = set the quit code (data[1]), 4 = OnEventData(argument); OnEvent2 data[0]
// 6 = new subject, 7 = re-read the creature name, 8 = close, 9 = toggle pause.
// ORIGINAL QUIRKs (Owner's Kit's, reproduced; see src/propsheet.cpp): m_timerId never initialised by this class; m_skipSubject never set
// in this program (no SkipSubjectQuery here; CreateSheet clears it); OnInitDialog clamps the saved position only from above; OnDestroy
// frees m_buffer without clearing it; WindowProc tests WM_CONTEXTMENU twice. ORIGINAL BUG: DecodeMoniker's "%lx" target is uninitialised
// and sscanf's result ignored (as in Owner's Kit).
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "registryhandler.h"
#include "coverpage.h"
#include "layout_check.h"

// Base main window for a kit: property sheet + OLE link to the game + registry
// settings + pause handling. The empty virtuals are hooks for the derived sheet.
class CPropSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPropSheet;        // 0x00416598
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040b0d0

    CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x0040b1e0 (CScienceSheet's constructor
                                                       // 0x00408220 is the only caller)
    virtual ~CPropSheet();                             // 0x0040b300 (scalar deleting destructor 0x0040b170, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040b0f0
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x0040c180 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x0040b6e0 (CPropertySheet's last virtual)
    // new virtuals (CScienceSheet adds +0xf8 after these)
    virtual BOOL OnEvent1(BYTE* data, VARIANT* argument);  // +0xc8, 0x0040c010 (OnCommunicate case 1; not overridden)
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x0040c060 (OnCommunicate case 2; not overridden)
    virtual void ShowTitle();                          // +0xd0, 0x0040b100 empty (CScienceSheet override 0x00408750)
    virtual void ShowPausedTitle();                    // +0xd4, 0x0040b110 empty (CScienceSheet override 0x00408660)
    virtual void OnNewSubject();                       // +0xd8, 0x0040b120 empty (CScienceSheet override 0x004087f0)
    virtual void OnShutdown();                         // +0xdc, 0x0040b130 empty (CScienceSheet override 0x00408820)
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x004081e0 empty (CScienceSheet's file; not overridden)
    virtual void OnPauseChange();                      // +0xe4, 0x0040b140 empty (CScienceSheet override 0x00408890)
    virtual void OnResume();                           // +0xe8, 0x0040b150 empty (CScienceSheet override 0x00408870)
    virtual void OnPause();                            // +0xec, 0x0040b160 empty (CScienceSheet override 0x00408880)
    virtual void OnSpare();                            // +0xf0, 0x004081f0 empty (CScienceSheet's file; never called, not
                                                       // overridden)
    virtual BOOL CreateSheet(LPCSTR text);             // +0xf4, 0x0040b4b0 (CScienceSheet +0xf8 0x00408410 calls it
                                                       // with "Science.bmp")

    // message handlers (message map 0x00413190, entries 0x00413198)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040b510 WM_CREATE
    void OnDestroy();                                  // 0x0040b560 WM_DESTROY
    void OnPaint();                                    // 0x0040b830 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x0040b840 WM_TIMER
    void OnClose();                                    // 0x0040b660 WM_CLOSE
    void OnShowWindow(BOOL bShow, UINT nStatus);       // 0x0040c280 WM_SHOWWINDOW

    void Init(CFont* font);                            // 0x0040b3d0 (constructor part; CScienceSheet 0x00408400 calls it
                                                       // again)
    BOOL OpenLink();                                   // 0x0040b870 (CScienceSheet 0x004084d0)
    BOOL QuerySubject();                               // 0x0040b930 "dde: putv ownr" until there is a subject
    void QueryName();                                  // 0x0040b9c0 "dde: getb cnam" into m_name
    // Owner's Kit's CCertificatePage::DecodeMoniker text (this unused): the four bytes of the "%lx" value of hex, low byte first, and
    // a NUL into moniker (CChromosonePage 0x00410130 calls it with the sheet's m_reply text)
    void DecodeMoniker(LPCSTR hex, char* moniker);     // 0x0040ba10
    // Health Kit's NEW (invented name; this unused): TRUE when level equals the HKCU "Privileges" value of
    // "Gameware Development\Creatures 1\1.0" (GetString's default "User"); CInjectPage 0x0040a460 asks for "Cheese"
    BOOL CheckPrivileges(LPCSTR level);                // 0x0040ba50
    CString GetMainDirectory();                        // 0x0040bb40 (Hatchery: CHatcheryApp::GetMainDirectory)
    BOOL Connect(LPCSTR progId);                       // 0x0040bc30
    LONG InitMacro(short mode, LONG macro);            // 0x0040bd00 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x0040bd80
    BOOL IsPaused();                                   // 0x0040bdd0 (CScienceSheet 0x00408860 / 0x004088e0)
    void EnableAutoPause(BOOL enable);                 // 0x0040bde0 (CScienceSheet 0x004088e0)
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x0040be00 (LoadMacro, DISPID 5)
    BOOL SendMacro(LPCSTR script);                     // 0x0040be90 (ExecuteMacro, DISPID 2, in a temporary macro; OnClose
                                                       // calls it)
    BOOL RequestReply(LONG macro);                     // 0x0040bf50 (RequestMacro, DISPID 1)
    // the game's applet events, forwarded by CToolOLE::Communicate 0x00409b10: the low byte of event->lVal selects 1 / 2 (virtual
    // handlers +0xc8 / +0xcc with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x0040bfb0

    // Driver for the game's SFC.OLE object: each call is a remote method call into
    // Creatures.exe.
    SfcDispatch m_sfc;            // +0x08c the "SFC.OLE" automation driver (Creatures.exe)
    // The kit's own registry key, where window position etc. are kept.
    CRegistryHandler m_registry;  // +0x094 HKCU "...\Creatures 1\Science Kit" (CScienceSheet::OnCreate 0x00408420 opens it)
    // The "cover" page: a picture shown as the first tab.
    CCoverPage m_coverPage;       // +0x0b0 the first page (CreateSheet)
    // Handle of the macro used for the subject / name queries (0 = none).
    LONG m_macro;                 // +0x1f8 the server-side macro (QuerySubject's InitMacro)
    // TRUE if the window should float above all other windows.
    BOOL m_onTop;                 // +0x1fc registry "On Top": SetWindowPos(&wndTopMost) in OnInitDialog
    // Number sent back with "app: quit" when the kit closes (set by the game).
    BYTE m_quitCode;              // +0x200 the %d of the quit macro (OnEvent1 case 3)
    // TRUE while the game has paused the kit.
    BOOL m_paused;                // +0x204 OnEvent2 case 9 toggles it
    // TRUE: ignore the next window activation (do not auto-pause on it).
    BOOL m_ignoreActivate;        // +0x208 EnableAutoPause(FALSE) sets it: the next WM_ACTIVATE does not pause
    // The selected norn's name, shown in the title bar.
    CString m_name;               // +0x20c the creature's name ("dde: getb cnam")
    // Always FALSE in this program: OpenLink always asks for the subject.
    BOOL m_skipSubject;           // +0x210 OpenLink skips QuerySubject / QueryName (nothing in ScienceKit.exe sets it: the
                                  //        siblings' SkipSubjectQuery does not exist here; CreateSheet clears it)
    // Font for the sheet and cover page (owned by the app object).
    CFont* m_font;                // +0x214 WM_SETFONT in OnCreate, the cover page's font
    // 1 until the OLE link has been opened; game events that need the link are
    // refused while it is set.
    UINT m_unlinked;              // +0x218 1 (Init) until OpenLink clears it
    // Id of the 90 ms "housekeeping" timer that drives the sound manager.
    UINT m_timerId;               // +0x21c the id given to SetTimer in OnInitDialog (post-incremented), compared by OnTimer,
                                  //        killed by OnDestroy (never initialised in this class)
    // Unused here; CScienceSheet reuses this slot as its one-shot start timer id.
    UINT m_unknown220;            // +0x220 not used by this class
    // Value returned by SetTimer (not used afterwards).
    UINT m_timer;                 // +0x224 SetTimer's result (OnInitDialog)
    // TRUE while the kit is paused because another window became active.
    BOOL m_activatePaused;        // +0x228 paused by a WM_ACTIVATE (WindowProc)
    // 4 KB text buffer shared by all script requests: the script text goes out in
    // it and the game writes the reply text back into the same memory.
    char* m_buffer;               // +0x22c 0x1000-byte BSTR (SysAllocStringByteLen(NULL, 0x1000), OpenLink): the scripts sent
                                  //        and the server's replies
    // Where the last reply came back (in practice the same memory as m_buffer).
    BSTR m_reply;                 // +0x230 the reply VARIANT's value after LoadScript / SendMacro / RequestReply
    // TRUE once the window is closing.
    BOOL m_closing;               // +0x234 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    // TRUE while auto-paused by focus loss; the game's own pause toggle is ignored then.
    BOOL m_autoPaused;            // +0x238 set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    // Never used.
    CString m_unknown23c;         // +0x23c constructed / destroyed only

    static const AFX_MSGMAP messageMap;                // 0x00413190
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
