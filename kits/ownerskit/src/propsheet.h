// ---- Overview (plain English) ----
// CPropSheet is the base of the kit's main window: a tabbed dialog (MFC property sheet) that also
// owns the link to the running game. It
//   - opens the "SFC.OLE" connection and offers small helpers to send CAOS scripts to the game and
//     read back their text replies (InitMacro / LoadScript / RequestReply / SendMacro);
//   - asks the game which creature is selected ("the subject") and what it is called;
//   - receives the game's events (new subject, rename, close, pause) through OnCommunicate and turns
//     them into virtual calls that the real main window, COwnerSheet, overrides;
//   - remembers the window position, "always on top" and the last open tab in the registry;
//   - "auto-pauses" (shows the paused title) when the window is activated, until the mouse is used;
//   - tells the game to close this applet when the window closes.
// The same class is shared, nearly byte for byte, by several of the other kits.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") main window base (reconstruction; members in src/propsheet.cpp): CPropSheet,
// a CPropertySheet subclass (MFC40) that carries the roles of Hatchery's CHatcheryDoc (the "SFC.OLE" automation link to
// Creatures.exe: Connect / InitMacro / SendMacro, the quit macro) and CMainFrame (window position, "On Top" and the active page
// in the registry, the quit request on WM_CLOSE) plus the directory setup of Hatchery's application constructor. Breeder's Kit's /
// Funeral Kit's class: ported from applets/breederskit src/propsheet.h (read-only; its final file; ticks 10-11 prep, queues 10 / 11;
// re-keyed by archive/match/rekey_propsheet_g10.py): all 38 members are identical to Breeder's Kit's byte for byte modulo relocations /
// call targets (archive/match/verify_ported_g10.py, archive/logs/verify-ported-g10.log). As in Breeder's Kit, Funeral Kit's 39th
// member SkipSubjectQuery is ABSENT (no function between OnInitDialog's end and OnPaint 0x00406120, no `mov [ecx+0x210], 1` in the
// image; the only store to +0x210 is CreateSheet's clear 0x00405dd7); the field m_skipSubject +0x210 is still cleared by CreateSheet
// and read by OpenLink (always FALSE here). OnSpare's one body 0x00401060 is emitted in COwnerSheet's file (between COwnerSheet's
// GetMessageMap 0x00401050 and its scalar deleting destructor 0x00401070), not in this class's span; it is still this class's member
// (vtable slot +0xf0 of both vtables). The main window is a COwnerSheet (0xb74, derived from it; queues 14 / 15, vtable 0x0040e080),
// which overrides +0xc4 and +0xd0..+0xec (not OnEvent1 / OnEvent2 +0xc8 / +0xcc, not OnSpare +0xf0, not CreateSheet +0xf4) and adds
// +0xf8.
// 0x240 bytes, vtable 0x0040eab0 (62 slots; COleException's 0x0040eba8 follows), DYNAMIC class record 0x00412348 ("CPropSheet"
// 0x0041233c, schema 0xffff, no CreateObject, _GetBaseClass 0x00405980 returns RUNTIME_CLASS(CPropertySheet)).
// Replaces the ticks-1-2 minimal declaration (OnCommunicate only; its signature is unchanged, src/toolole.cpp still calls it;
// backup archive/backups/propsheet.h.pre-g10).
// Names: OnCommunicate, the event handlers and the empty virtuals are provisional (Score Kit's, named after what they do / what
// Score Kit's CScoreSheet overrides did; Funeral Kit and Breeder's Kit kept them); Connect / InitMacro / SendMacro /
// GetMainDirectory follow Hatchery.
// Game events (CToolOLE::Communicate -> OnCommunicate): the low byte of event->lVal selects OnEvent1 (1) / OnEvent2 (2), the
// other three bytes are passed as data[0..2]: OnEvent1 data[0] 3 = set the quit code (data[1]), 4 = OnEventData(argument);
// OnEvent2 data[0] 6 = new subject, 7 = re-read the creature name, 8 = close, 9 = toggle pause.
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "registryhandler.h"
#include "coverpage.h"
#include "layout_check.h"

// The main-window base class; see the overview above. COwnerSheet derives from it.
class CPropSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPropSheet;        // 0x00412348
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004059b0

    CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x00405ad0 (COwnerSheet's constructor
                                                       // 0x00401090 is the only caller)
    virtual ~CPropSheet();                             // 0x00405bf0 (scalar deleting destructor 0x00405a60, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004059d0
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x00406940 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00405fd0 (CPropertySheet's last virtual)
// The virtual hooks below are empty here and are filled in by COwnerSheet.
    // new virtuals (COwnerSheet adds +0xf8 after these)
    virtual BOOL OnEvent1(BYTE* data, VARIANT* argument);  // +0xc8, 0x004067d0 (OnCommunicate case 1)
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x00406820 (OnCommunicate case 2; not overridden)
    virtual void ShowTitle();                          // +0xd0, 0x004059e0 empty (COwnerSheet override 0x00401ef0)
    virtual void ShowPausedTitle();                    // +0xd4, 0x004059f0 empty (COwnerSheet override 0x00401fa0)
    virtual void OnNewSubject();                       // +0xd8, 0x00405a00 empty (COwnerSheet override 0x004021a0)
    virtual void OnShutdown();                         // +0xdc, 0x00405a10 empty (COwnerSheet override 0x00401420)
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x00405a20 empty (COwnerSheet override 0x004018f0;
                                                       // header-inline in the original source, emitted in this file here)
    virtual void OnPauseChange();                      // +0xe4, 0x00405a30 empty (COwnerSheet override 0x00402090)
    virtual void OnResume();                           // +0xe8, 0x00405a40 empty (COwnerSheet override 0x004020d0)
    virtual void OnPause();                            // +0xec, 0x00405a50 empty (COwnerSheet override 0x004020e0)
    virtual void OnSpare();                            // +0xf0, 0x00401060 empty (never called, not overridden;
                                                       // header-inline, emitted in COwnerSheet's file)
    virtual BOOL CreateSheet(LPCSTR text);             // +0xf4, 0x00405da0 (COwnerSheet +0xf8 0x004012c0 calls it
                                                       // with "Owner.bmp")

    // message handlers (message map 0x0040ea00, entries 0x0040ea08)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00405e00 WM_CREATE
    void OnDestroy();                                  // 0x00405e50 WM_DESTROY
    void OnPaint();                                    // 0x00406120 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00406130 WM_TIMER
    void OnClose();                                    // 0x00405f50 WM_CLOSE
    void OnShowWindow(BOOL bShow, UINT nStatus);       // 0x00406a40 WM_SHOWWINDOW

    void Init(CFont* font);                            // 0x00405cc0 (constructor part; COwnerSheet 0x004012b0
                                                       // calls it again)
    BOOL OpenLink();                                   // 0x00406160 (COwnerSheet 0x00401460)
    BOOL QuerySubject();                               // 0x00406220 "dde: putv ownr" until there is a subject
    void QueryName();                                  // 0x004062b0 "dde: getb cnam" into m_name
    CString GetMainDirectory();                        // 0x00406300 (Hatchery: CHatcheryApp::GetMainDirectory)
    BOOL Connect(LPCSTR progId);                       // 0x004063f0
    LONG InitMacro(short mode, LONG macro);            // 0x004064c0 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x00406540
    BOOL IsPaused();                                   // 0x00406590 (COwnerSheet 0x004021f0 and its forwarder
                                                       // 0x00401f90, which the pages 0x00402e70 / 0x00409790 call)
    void EnableAutoPause(BOOL enable);                 // 0x004065a0 (COwnerSheet 0x004021f0)
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x004065c0 (LoadMacro, DISPID 5)
    BOOL SendMacro(LPCSTR script);                     // 0x00406650 (ExecuteMacro, DISPID 2, in a temporary macro; OnClose
                                                       // calls it)
    BOOL RequestReply(LONG macro);                     // 0x00406710 (RequestMacro, DISPID 1)
    // the game's applet events, forwarded by CToolOLE::Communicate: the low byte of event->lVal selects 1 / 2 (virtual
    // handlers +0xc8 / +0xcc with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x00406770

// ---- data members ----
// (Several fields are about "pausing": m_paused follows the game's own pause, while
// m_activatePaused / m_autoPaused are the kit's temporary pause after its window was activated.)
    SfcDispatch m_sfc;            // +0x08c the "SFC.OLE" automation driver (Creatures.exe)
    CRegistryHandler m_registry;  // +0x094 HKCU "...\Creatures 1\Owners Kit" (COwnerSheet::OnCreate 0x004012d0 opens it)
    CCoverPage m_coverPage;       // +0x0b0 the first page (CreateSheet)
    LONG m_macro;                 // +0x1f8 the server-side macro (QuerySubject's InitMacro)
    BOOL m_onTop;                 // +0x1fc registry "On Top": SetWindowPos(&wndTopMost) in OnInitDialog
    BYTE m_quitCode;              // +0x200 the %d of the quit macro (OnEvent1 case 3)
    BOOL m_paused;                // +0x204 OnEvent2 case 9 toggles it
    BOOL m_ignoreActivate;        // +0x208 EnableAutoPause(FALSE) sets it: the next WM_ACTIVATE does not pause
    CString m_name;               // +0x20c the creature's name ("dde: getb cnam")
    BOOL m_skipSubject;           // +0x210 OpenLink skips QuerySubject / QueryName (nothing in OwnersKit.exe sets it:
                                  //        CreateSheet clears it; Funeral Kit's SkipSubjectQuery is absent)
    CFont* m_font;                // +0x214 WM_SETFONT in OnCreate, the cover page's font
    UINT m_unlinked;              // +0x218 1 (Init) until OpenLink clears it; COwnerSheet::OnInitDialog 0x00401360
                                  //        also uses it as its timer's id (post-incremented)
    UINT m_timerId;               // +0x21c the id given to SetTimer in OnInitDialog (post-incremented), compared by OnTimer,
                                  //        killed by OnDestroy (never initialised in this class)
    UINT m_unknown220;            // +0x220 not used by this class (COwnerSheet::OnInitDialog 0x00401360 stores its
                                  //        SetTimer result, COwnerSheet::OnTimer 0x00401430 compares it)
    UINT m_timer;                 // +0x224 SetTimer's result (OnInitDialog)
    BOOL m_activatePaused;        // +0x228 paused by a WM_ACTIVATE (WindowProc)
    char* m_buffer;               // +0x22c 0x1000-byte BSTR (SysAllocStringByteLen(NULL, 0x1000), OpenLink): the scripts sent
                                  //        and the server's replies
    BSTR m_reply;                 // +0x230 the reply VARIANT's value after LoadScript / SendMacro / RequestReply
    BOOL m_closing;               // +0x234 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    BOOL m_autoPaused;            // +0x238 set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    CString m_unknown23c;         // +0x23c constructed / destroyed only

    static const AFX_MSGMAP messageMap;                // 0x0040ea00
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
