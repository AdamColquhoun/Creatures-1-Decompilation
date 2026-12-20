// ---- Overview (plain English) ----
// CPropSheet is the general-purpose main window shared (with small differences) by several Creatures 1
// kits: a tabbed dialog ("property sheet") that also owns the kit's connection to the game. It
//   - connects to Creatures.exe's "SFC.OLE" object and wraps the CAOS-script calls (InitMacro,
//     LoadScript, RequestReply, SendMacro), using one 4 KB text buffer for scripts and replies;
//   - asks the game which creature is selected ("dde: putv ownr") and its name ("dde: getb cnam");
//   - receives the game's event notifications (OnCommunicate) and turns them into virtual calls:
//     new creature selected, creature renamed, close the kit, game paused / resumed;
//   - remembers its window position, "always on top" setting and last tab in the registry;
//   - tells the game "this kit is closing" (CAOS "app: quit <slot>") when the window closes.
// The Health Kit's real main window is CHealthSheet (healthsheet.h), which derives from this class.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") main window base (reconstruction; members in src/propsheet.cpp): CPropSheet, a
// CPropertySheet subclass (MFC40) that carries the roles of Hatchery's CHatcheryDoc (the "SFC.OLE" automation link to Creatures.exe:
// Connect / InitMacro / SendMacro, the quit macro) and CMainFrame (window position, "On Top" and the active page in the registry, the
// quit request on WM_CLOSE) plus the directory setup of Hatchery's application constructor. Queues 13 / 14 / 15 (CPropSheet A / B / C,
// queue groups 13-15 prep 2026-12-12). Owner's Kit's class (applets/ownerskit src/propsheet.h, read-only, its FINAL version; =
// Breeder's Kit's / Funeral Kit's): its 38 members are identical (masked) to this program's bytes (archive/match/verify_ported_g13_15.py,
// archive/logs/verify-ported-g13-15.log, problems 0). Health Kit's 4 more members: the UINT-caption constructor overload 0x00406de0
// (Owner's Kit's constructor with MFC40 446 CPropertySheet(UINT nIDCaption, CWnd*, UINT) for 447, INFERRED ordinal; unreferenced: only
// the dead CHealthSheet UINT constructor 0x0040fd40 calls it), Funeral Kit's SkipSubjectQuery 0x00407650 (byte-identical; unreferenced
// here, so m_skipSubject is never set at run time, as in Owner's Kit), Owner's Kit's CCertificatePage::DecodeMoniker text 0x00407840
// (here in this class's file, byte-identical; unreferenced) and NEW CheckPrivileges 0x00407880 (invented name; unreferenced).
// Replaces the queue groups 1-2 minimal declaration (OnCommunicate only; its signature is unchanged, src/toolole.cpp still calls it;
// backup archive/backups/src.pre-g13prep/propsheet.h); a shared-header change: the locked toolole suite was rerun / regated.
// OnSpare's one body 0x00406f80 is emitted in this file here (as in Funeral Kit / Breeder's Kit; Owner's Kit's sat in COwnerSheet's
// file). The main window is a CHealthSheet (0x42e8 bytes, derived from it; queues 18 / 19, vtable 0x004133c8), which overrides +0x00,
// +0x04, +0x30, +0xc4, +0xd0..+0xdc and +0xe4..+0xec (not WindowProc +0x9c, not OnEvent1 / OnEvent2 +0xc8 / +0xcc, not OnEventData
// +0xe0, not OnSpare +0xf0, not CreateSheet +0xf4) and adds +0xf8 (0x00410010: CreateSheet("Health.bmp")).
// 0x240 bytes, vtable 0x00412a78 (62 slots; COleException's 0x00412b70 follows), DYNAMIC class record 0x004162d8 ("CPropSheet"
// 0x004162cc, schema 0xffff, no CreateObject, _GetBaseClass 0x00406d80 returns RUNTIME_CLASS(CPropertySheet)), AFX_CLASSINIT object
// 0x0041691c, message map 0x004129c8.
// Names: OnCommunicate, the event handlers and the empty virtuals are provisional (Score Kit's, named after what they do / what Score
// Kit's CScoreSheet overrides did; the siblings kept them); Connect / InitMacro / SendMacro / GetMainDirectory follow Hatchery;
// SkipSubjectQuery is Funeral Kit's (Score Kit's) name, DecodeMoniker Owner's Kit's, CheckPrivileges invented.
// Game events (CToolOLE::Communicate -> OnCommunicate): the low byte of event->lVal selects OnEvent1 (1) / OnEvent2 (2), the other
// three bytes are passed as data[0..2]: OnEvent1 data[0] 3 = set the quit code (data[1]), 4 = OnEventData(argument); OnEvent2 data[0]
// 6 = new subject, 7 = re-read the creature name, 8 = close, 9 = toggle pause.
// ORIGINAL QUIRKs (Owner's Kit's, reproduced; see src/propsheet.cpp): m_timerId never initialised by this class; m_skipSubject never set
// in this program (SkipSubjectQuery is unreferenced); OnInitDialog clamps the saved position only from above; OnDestroy frees m_buffer
// without clearing it; WindowProc tests WM_CONTEXTMENU twice. ORIGINAL BUG: DecodeMoniker's "%lx" target is uninitialised and sscanf's
// result ignored (as in Owner's Kit).
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "registryhandler.h"
#include "coverpage.h"
#include "layout_check.h"

// The kit's main window and game link. The empty virtuals are hooks for the derived sheet.
class CPropSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPropSheet;        // 0x004162d8
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00406db0

    CPropSheet(UINT nIDCaption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x00406de0 (unreferenced: the dead CHealthSheet
                                                       // UINT constructor 0x0040fd40 is its only caller)
    CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x00407000 (CHealthSheet's constructor
                                                       // 0x0040fe50 is the only caller)
    virtual ~CPropSheet();                             // 0x00407120 (scalar deleting destructor 0x00406f90, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00406dd0
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x00407fb0 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00407500 (CPropertySheet's last virtual)
    // new virtuals (CHealthSheet adds +0xf8 after these)
    virtual BOOL OnEvent1(BYTE* data, VARIANT* argument);  // +0xc8, 0x00407e40 (OnCommunicate case 1; not overridden)
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x00407e90 (OnCommunicate case 2; not overridden)
    virtual void ShowTitle();                          // +0xd0, 0x00406f00 empty (CHealthSheet override 0x00410350)
    virtual void ShowPausedTitle();                    // +0xd4, 0x00406f10 empty (CHealthSheet override 0x00410260)
    virtual void OnNewSubject();                       // +0xd8, 0x00406f20 empty (CHealthSheet override 0x00410420)
    virtual void OnShutdown();                         // +0xdc, 0x00406f30 empty (CHealthSheet override 0x004100a0)
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x00406f40 empty (not overridden here)
    virtual void OnPauseChange();                      // +0xe4, 0x00406f50 empty (CHealthSheet override 0x00410430)
    virtual void OnResume();                           // +0xe8, 0x00406f60 empty (CHealthSheet override 0x00410400)
    virtual void OnPause();                            // +0xec, 0x00406f70 empty (CHealthSheet override 0x00410410)
    virtual void OnSpare();                            // +0xf0, 0x00406f80 empty (never called, not overridden)
    virtual BOOL CreateSheet(LPCSTR text);             // +0xf4, 0x004072d0 (CHealthSheet +0xf8 0x00410010 calls it
                                                       // with "Health.bmp")

    // message handlers (message map 0x004129c8, entries 0x004129d0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00407330 WM_CREATE
    void OnDestroy();                                  // 0x00407380 WM_DESTROY
    void OnPaint();                                    // 0x00407660 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00407670 WM_TIMER
    void OnClose();                                    // 0x00407480 WM_CLOSE
    void OnShowWindow(BOOL bShow, UINT nStatus);       // 0x004080b0 WM_SHOWWINDOW

    void Init(CFont* font);                            // 0x004071f0 (constructor part; CHealthSheet 0x00410000 calls it
                                                       // again)
    void SkipSubjectQuery();                           // 0x00407650 m_skipSubject = TRUE (Funeral Kit's; unreferenced here)
    BOOL OpenLink();                                   // 0x004076a0 (CHealthSheet 0x00410100)
    BOOL QuerySubject();                               // 0x00407760 "dde: putv ownr" until there is a subject
    void QueryName();                                  // 0x004077f0 "dde: getb cnam" into m_name
    // Owner's Kit's CCertificatePage::DecodeMoniker text (this unused; unreferenced here): the four bytes of the "%lx" value of hex,
    // low byte first, and a NUL into moniker
    void DecodeMoniker(LPCSTR hex, char* moniker);     // 0x00407840
    // NEW (invented name; this unused; unreferenced): TRUE when level equals the HKCU "Privileges" value of
    // "Gameware Development\Creatures 1\1.0" (GetString's default "User")
    BOOL CheckPrivileges(LPCSTR level);                // 0x00407880
    CString GetMainDirectory();                        // 0x00407970 (Hatchery: CHatcheryApp::GetMainDirectory)
    BOOL Connect(LPCSTR progId);                       // 0x00407a60
    LONG InitMacro(short mode, LONG macro);            // 0x00407b30 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x00407bb0
    BOOL IsPaused();                                   // 0x00407c00 (CHealthSheet 0x00410480, its forwarder 0x004103e7, the
                                                       // page 0x00404ce0)
    void EnableAutoPause(BOOL enable);                 // 0x00407c10 (CHealthSheet 0x00410480)
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x00407c30 (LoadMacro, DISPID 5)
    BOOL SendMacro(LPCSTR script);                     // 0x00407cc0 (ExecuteMacro, DISPID 2, in a temporary macro; OnClose
                                                       // calls it)
    BOOL RequestReply(LONG macro);                     // 0x00407d80 (RequestMacro, DISPID 1)
    // the game's applet events, forwarded by CToolOLE::Communicate 0x00408ba0: the low byte of event->lVal selects 1 / 2 (virtual
    // handlers +0xc8 / +0xcc with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x00407de0

    // --- data (offsets in the original object) ---
    SfcDispatch m_sfc;            // +0x08c the "SFC.OLE" automation driver (Creatures.exe)
    CRegistryHandler m_registry;  // +0x094 HKCU "...\Creatures 1\Health Kit" (CHealthSheet::OnCreate 0x00410020 opens it)
    CCoverPage m_coverPage;       // +0x0b0 the first page (CreateSheet)
    LONG m_macro;                 // +0x1f8 the server-side macro (QuerySubject's InitMacro)
    BOOL m_onTop;                 // +0x1fc registry "On Top": SetWindowPos(&wndTopMost) in OnInitDialog
    BYTE m_quitCode;              // +0x200 the %d of the quit macro (OnEvent1 case 3)
    BOOL m_paused;                // +0x204 OnEvent2 case 9 toggles it
    BOOL m_ignoreActivate;        // +0x208 EnableAutoPause(FALSE) sets it: the next WM_ACTIVATE does not pause
    CString m_name;               // +0x20c the creature's name ("dde: getb cnam")
    BOOL m_skipSubject;           // +0x210 OpenLink skips QuerySubject / QueryName (only SkipSubjectQuery sets it, and nothing in
                                  //        HealthKit.exe calls that: CreateSheet clears it)
    CFont* m_font;                // +0x214 WM_SETFONT in OnCreate, the cover page's font
    UINT m_unlinked;              // +0x218 1 (Init) until OpenLink clears it
    UINT m_timerId;               // +0x21c the id given to SetTimer in OnInitDialog (post-incremented), compared by OnTimer,
                                  //        killed by OnDestroy (never initialised in this class)
    UINT m_unknown220;            // +0x220 not used by this class
    UINT m_timer;                 // +0x224 SetTimer's result (OnInitDialog)
    BOOL m_activatePaused;        // +0x228 paused by a WM_ACTIVATE (WindowProc)
    char* m_buffer;               // +0x22c 0x1000-byte BSTR (SysAllocStringByteLen(NULL, 0x1000), OpenLink): the scripts sent
                                  //        and the server's replies
    BSTR m_reply;                 // +0x230 the reply VARIANT's value after LoadScript / SendMacro / RequestReply
    BOOL m_closing;               // +0x234 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    BOOL m_autoPaused;            // +0x238 set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    CString m_unknown23c;         // +0x23c constructed / destroyed only

    static const AFX_MSGMAP messageMap;                // 0x004129c8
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
