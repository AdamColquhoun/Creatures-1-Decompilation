// ---- Overview (plain English) ----
// Declares CPropSheet, the generic base of the kit's main window: a modeless property sheet that owns the
// OLE connection to the game ("SFC.OLE"), the registry settings (window position, "On Top", last tab),
// the cover page, the pause logic and the handling of the game's applet events. CScoreSheet derives from
// it and fills in the empty virtual hooks.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) main window (reconstruction; members in src/propsheet.cpp): CPropSheet, a
// CPropertySheet subclass (MFC40) that carries the roles of Hatchery's CHatcheryDoc (the "SFC.OLE" automation link to
// Creatures.exe: Connect / InitMacro / SendMacro, the quit macro) and CMainFrame (window position, "On Top" and the active page
// in the registry, the quit request on WM_CLOSE) plus the directory setup of Hatchery's application constructor. The main
// window is a CScoreSheet (0xbf0, derived from it; queue 13), which overrides the empty virtuals +0xd0..+0xec.
// 0x240 bytes, vtable 0x0040a210 (62 slots), DYNAMIC class record 0x0040c0c8 ("CPropSheet" 0x0040c0b8, schema 0xffff, no
// CreateObject, _GetBaseClass 0x004017a0 returns RUNTIME_CLASS(CPropertySheet)).
// Names: OnCommunicate, the event handlers and the empty virtuals are provisional (named after what they do / what
// CScoreSheet's overrides do); Connect / InitMacro / SendMacro / GetMainDirectory follow Hatchery.
// Game events (CToolOLE::Communicate -> OnCommunicate): the low byte of event->lVal selects OnEvent1 (1) / OnEvent2 (2), the
// other three bytes are passed as data[0..2]: OnEvent1 data[0] 3 = set the quit code (data[1]), 4 = OnEventData(argument);
// OnEvent2 data[0] 6 = new subject, 7 = re-read the creature name, 8 = close, 9 = toggle pause.
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "registryhandler.h"
#include "coverpage.h"
#include "layout_check.h"

// The kit's main window and its link to the game (see the overview).
class CPropSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPropSheet;        // 0x0040c0c8
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004017d0

    CPropSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x00401900 (CScoreSheet's constructor
                                                       // passes the app's caption string, &app->m_font (+0xc8), NULL, 0)
    virtual ~CPropSheet();                             // 0x00401a20 (scalar deleting destructor 0x00401890, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004017f0
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x00402780 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00401e00 (CPropertySheet's last virtual)
    // new virtuals (CScoreSheet adds +0xf8 after these)
    virtual BOOL OnEvent1(BYTE* data, VARIANT* argument);  // +0xc8, 0x00402610 (OnCommunicate case 1)
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x00402660 (OnCommunicate case 2)
    virtual void ShowTitle();                          // +0xd0, 0x00401800 empty (CScoreSheet: caption = string 0x65)
    virtual void ShowPausedTitle();                    // +0xd4, 0x00401810 empty (CScoreSheet: string 0x65 + string 0x6c)
    virtual void OnNewSubject();                       // +0xd8, 0x00401820 empty (CScoreSheet: empty too)
    virtual void OnShutdown();                         // +0xdc, 0x00401830 empty (CScoreSheet: the score page's 0x00407fe0)
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x00401840 empty (CScoreSheet: the score page's 0x00408110)
    virtual void OnPauseChange();                      // +0xe4, 0x00401850 empty (CScoreSheet: the score page's 0x00408010)
    virtual void OnResume();                           // +0xe8, 0x00401860 empty (CScoreSheet: the app's music, 0x00404e20)
    virtual void OnPause();                            // +0xec, 0x00401870 empty (CScoreSheet: stops it, 0x00404df0)
    virtual void OnSpare();                            // +0xf0, 0x00401880 empty (never called, not overridden)
    virtual BOOL CreateSheet(LPCSTR text);             // +0xf4, 0x00401bd0 (CScoreSheet +0xf8 calls it with "Score.bmp")

    // message handlers (message map 0x0040a160, entries 0x0040a168)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00401c30 WM_CREATE
    void OnDestroy();                                  // 0x00401c80 WM_DESTROY
    void OnPaint();                                    // 0x00401f60 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00401f70 WM_TIMER
    void OnClose();                                    // 0x00401d80 WM_CLOSE (CScorePage's command 0x469 calls it too)
    void OnShowWindow(BOOL bShow, UINT nStatus);       // 0x00402940 WM_SHOWWINDOW

    void Init(CFont* font);                            // 0x00401af0 (constructor part; CScoreSheet's constructor calls it again)
    void SkipSubjectQuery();                           // 0x00401f50 (CScoreSheet::OnInitDialog)
    BOOL OpenLink();                                   // 0x00401fa0 (CScoreSheet's start timer)
    BOOL QuerySubject();                               // 0x00402060 "dde: putv ownr" until there is a subject
    void QueryName();                                  // 0x004020f0 "dde: getb cnam" into m_name
    CString GetMainDirectory();                        // 0x00402140 (Hatchery: CHatcheryApp::GetMainDirectory)
    BOOL Connect(LPCSTR progId);                       // 0x00402230
    LONG InitMacro(short mode, LONG macro);            // 0x00402300 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x00402380
    BOOL IsPaused();                                   // 0x004023d0 (CScoreSheet / CScorePage)
    void EnableAutoPause(BOOL enable);                 // 0x004023e0 (CScoreSheet)
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x00402400 (LoadMacro, DISPID 5)
    BOOL SendMacro(LPCSTR script);                     // 0x00402490 (ExecuteMacro, DISPID 2, in a temporary macro)
    BOOL RequestReply(LONG macro);                     // 0x00402550 (RequestMacro, DISPID 1)
    // the game's applet events, forwarded by CToolOLE::Communicate: the low byte of event->lVal selects 1 / 2 (virtual
    // handlers +0xc8 / +0xcc with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x004025b0

    // m_sfc is the "remote control" for the game: each call runs one of the game's five OLE methods.
    SfcDispatch m_sfc;            // +0x08c the "SFC.OLE" automation driver (Creatures.exe)
    CRegistryHandler m_registry;  // +0x094 HKCU "Gameware Development\Creatures 1\Score Kit\1.0" (CScoreSheet::OnCreate opens it)
    CCoverPage m_coverPage;       // +0x0b0 the first page (CreateSheet)
    LONG m_macro;                 // +0x1f8 the server-side macro (QuerySubject's InitMacro)
    BOOL m_onTop;                 // +0x1fc registry "On Top": SetWindowPos(&wndTopMost) in OnInitDialog
    BYTE m_quitCode;              // +0x200 the %d of the quit macro (OnEvent1 case 3)
    BOOL m_paused;                // +0x204 OnEvent2 case 9 toggles it
    BOOL m_ignoreActivate;        // +0x208 EnableAutoPause(FALSE) sets it: the next WM_ACTIVATE does not pause
    CString m_name;               // +0x20c the creature's name ("dde: getb cnam")
    BOOL m_skipSubject;           // +0x210 OpenLink skips QuerySubject / QueryName (SkipSubjectQuery; CreateSheet clears it)
    CFont* m_font;                // +0x214 WM_SETFONT in OnCreate, the cover page's font
    UINT m_unlinked;              // +0x218 1 (Init) until OpenLink clears it; CScoreSheet also uses it as its start timer's id
    UINT m_timerId;               // +0x21c the id given to SetTimer in OnInitDialog (post-incremented), compared by OnTimer,
                                  //        killed by OnDestroy (never initialised in this class)
    UINT m_unknown220;            // +0x220 CScoreSheet's start timer
    UINT m_timer;                 // +0x224 SetTimer's result (OnInitDialog)
    BOOL m_activatePaused;        // +0x228 paused by a WM_ACTIVATE (WindowProc)
    char* m_buffer;               // +0x22c 0x1000-byte BSTR (SysAllocStringByteLen(NULL, 0x1000), OpenLink): the scripts sent
                                  //        and the server's replies
    BSTR m_reply;                 // +0x230 the reply VARIANT's value after LoadScript / SendMacro / RequestReply
    BOOL m_closing;               // +0x234 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    BOOL m_autoPaused;            // +0x238 set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    CString m_unknown23c;         // +0x23c constructed / destroyed only

    static const AFX_MSGMAP messageMap;                // 0x0040a160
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
