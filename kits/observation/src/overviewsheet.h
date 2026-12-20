// ---- Overview (plain English) ----
// The Observation Kit's main window: a property sheet holding the cover, creature list and options
// pages. It also owns the link to the game: SFC.OLE for sending CAOS scripts, and the game's event
// calls arriving through CToolOLE. It stores the window position, "always on top" and the five
// alert settings in HKCU "...\Creatures 1\Overview Kit\1.0". See overviewsheet.cpp.
// observation.exe (Creatures 1 applet "Observation Kit") main window (reconstruction; members in src/overviewsheet.cpp): COverviewSheet,
// a CPropertySheet subclass that carries the roles of the siblings' CPropSheet (the "SFC.OLE" automation link to Creatures.exe: Connect /
// InitMacro / SendMacro, the quit macro, the window position / "On Top" / active page in the registry) and of their <App>Sheet (the start
// timer, the pages, the pause on minimise) in ONE class, in an older layout: ShowTitle / ShowPausedTitle / OnPauseChange / OnEvent1 /
// OnEvent2 are plain members (called directly), the only new virtual is the empty OnEventData +0xc8. It owns the two pages it creates in
// its constructor (CDetailsPage, the creature list; COptionsPage, the alert options; the cover page is the app's) and the five alert
// options both pages read ("Warn Level", "Message Box", "Alert on Birth", "Alert on Pregnancy", "Alert near Death" in HKCU
// "...\Creatures 1\Overview Kit").
// 0x100 bytes, vtable 0x00408908 (51 slots = CPropertySheet's 49 + OnInitDialog +0xc4 0x00403ae0 + OnEventData +0xc8 0x00403030;
// overrides +0x00 GetRuntimeClass, +0x04 (scalar deleting destructor 0x00403040), +0x30 GetMessageMap, +0x9c WindowProc), DYNAMIC class
// record 0x0040a1f8 ("COverviewSheet" 0x0040a1e8, schema 0xffff, no CreateObject, _GetBaseClass 0x00402ff0 returns
// RUNTIME_CLASS(CPropertySheet)), message map 0x00408870 (WM_CLOSE, WM_CREATE, WM_DESTROY, WM_TIMER, WM_SIZE).
// History: the tick 1-3 prep (CToolOLE::Communicate) declared OnCommunicate only, the tick 4 prep (the app) added the constructor and the
// destructor (backup archive/backups/src.pre-g5/overviewsheet.h); the ticks 5-6 prep (queue 5 / 6) wrote the full declaration (those three
// signatures unchanged: src/toolole.cpp / src/observationapp.cpp call them).
// Names: OnCommunicate, OnEvent1 / OnEvent2, OnEventData, OnPauseChange, ShowTitle / ShowPausedTitle, IsPaused, Connect, InitMacro,
// FreeMacro, LoadScript, SendMacro, RequestReply, OpenLink are the siblings' (provisional there); OpenRegistry, ApplyOnTop, SetOnTop,
// GetOnTop, CloseSheet, SetOptions, GetWarnLevel, GetAlertNearDeath, GetAlertOnPregnancy, GetAlertOnBirth, GetMessageBox and the member
// variable names m_warnLevel .. m_alertNearDeath, m_detailsPage, m_optionsPage, m_pagesPaused are INVENTED; the rest is MFC's.
// Game events (CToolOLE::Communicate -> OnCommunicate): the low byte of event->lVal selects OnEvent1 (1) / OnEvent2 (2), the other three
// bytes are passed as data[0..2]: OnEvent1 data[0] 3 = set the quit code (data[1]), 4 = OnEventData(argument); OnEvent2 data[0] 8 = close,
// 9 = toggle pause.
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "registryhandler.h"
#include "layout_check.h"

class CDetailsPage;  // src/detailspage.h
class COptionsPage;  // src/optionspage.h

// Main window and game link of the Observation Kit.
class COverviewSheet : public CPropertySheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCOverviewSheet;    // 0x0040a1f8
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00403020

    // CPropertySheet(caption, pParentWnd, iSelectPage); the font is stored at +0xfc (InitInstance passes &theApp.m_font); creates the
    // two pages (new 0x3a4 CDetailsPage -> m_detailsPage, new 0x12c COptionsPage -> m_optionsPage)
    COverviewSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);  // 0x004030b0 (new 0x100 first; ret 0x10)
    virtual ~COverviewSheet();                         // 0x00403270 (scalar deleting destructor 0x00403040, vtable +0x04; then
                                                       // ~CRegistryHandler, SfcDispatch's implicit destructor 0x00403060, ~CPropertySheet;
                                                       // the pages are not deleted)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00403310
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // vtable +0x9c, 0x00403da0 (MFC: CWnd::WindowProc)
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00403ae0 (CPropertySheet's last virtual)
    virtual void OnEventData(VARIANT* argument);       // vtable +0xc8, 0x00403030 empty (OnEvent1 case 4; the only new virtual)

    // message handlers (message map 0x00408870, entries 0x00408878)
    void OnClose();                                    // 0x004038a0 WM_CLOSE
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00403910 WM_CREATE
    void OnDestroy();                                  // 0x00403980 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x00403c80 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x00404050 WM_SIZE

    // the "SFC.OLE" link (the siblings' CPropSheet members, adapted)
    BOOL Connect(LPCSTR progId);                       // 0x00403320
    LONG InitMacro(short mode, LONG macro);            // 0x004033f0 destroys macro (if any), returns a new one (0: failed)
    BOOL FreeMacro(LONG macro);                        // 0x00403470
    BOOL LoadScript(LONG macro, LPCSTR text);          // 0x004034c0 (LoadMacro, DISPID 5; caller CDetailsPage 0x00405810)
    BOOL SendMacro(LPCSTR script);                     // 0x00403540 (ExecuteMacro, DISPID 2, in a temporary macro; OnClose calls it)
    BOOL RequestReply(LONG macro);                     // 0x00403600 (RequestMacro, DISPID 1; caller CDetailsPage 0x004055f0)
    BOOL OpenLink();                                   // 0x00403660 (OnTimer's start timer): Connect, the buffer, the two pages
    // the game's applet events, forwarded by CToolOLE::Communicate: the low byte of event->lVal selects 1 / 2 (handlers 0x004037a0 /
    // 0x004037f0 with the rest of the event and argument), anything else answers TRUE
    BOOL OnCommunicate(VARIANT* event, VARIANT* argument);  // 0x00403740
    BOOL OnEvent1(BYTE* data, VARIANT* argument);      // 0x004037a0 (OnCommunicate case 1)
    BOOL OnEvent2(BYTE* data, VARIANT* argument);      // 0x004037f0 (OnCommunicate case 2)

    BOOL OpenRegistry(LPCSTR company, LPCSTR product, LPCSTR version);  // 0x00403ac0 m_registry.OpenUser (caller OnCreate)
    void ApplyOnTop();                                 // 0x00403cb0 SetWindowPos(topmost / not) (caller COptionsPage 0x00401340)
    void SetOnTop(BOOL onTop);                         // 0x00403ce0 (caller COptionsPage 0x00401340)
    void CloseSheet();                                 // 0x00403cf0 OnClose() as a tail jump (caller COptionsPage 0x00401300)
    BOOL GetOnTop();                                   // 0x00403d00 (caller COptionsPage 0x00401440)
    // the five alert options in field order (callers COptionsPage 0x00401300 / 0x004016c0)
    void SetOptions(BOOL alertNearDeath, BOOL alertPregnancy, BOOL alertBirth, BOOL messageBox, int warnLevel);  // 0x00403d10 (ret 0x14)
    int GetWarnLevel();                                // 0x00403d50 (callers COptionsPage 0x00401480 / 0x00401560)
    BOOL GetAlertNearDeath();                          // 0x00403d60 (caller COptionsPage 0x00401560)
    BOOL GetAlertOnPregnancy();                        // 0x00403d70 (caller COptionsPage 0x00401560)
    BOOL GetAlertOnBirth();                            // 0x00403d80 (caller COptionsPage 0x00401560)
    BOOL GetMessageBox();                              // 0x00403d90 (caller COptionsPage 0x00401560)
    BOOL IsPaused();                                   // 0x00403ea0 (callers COptionsPage 0x00401440, CDetailsPage 0x004057e0 / 0x00405920)
    void OnPauseChange();                              // 0x00403eb0 toggles m_pagesPaused and both pages' pause flags
    void ShowPausedTitle();                            // 0x00403ee0 SetWindowText(string 0x67 + string 0x74)
    void ShowTitle();                                  // 0x00403fb0 SetWindowText(string 0x67)

    // The alert settings (saved in the registry): life-force warning level in percent, show message
    // boxes, and the three alert kinds.
    int m_warnLevel;              // +0x8c registry "Warn Level" (the constructor: 25)
    BOOL m_messageBox;            // +0x90 registry "Message Box" (0)
    BOOL m_alertBirth;            // +0x94 registry "Alert on Birth" (1)
    BOOL m_alertPregnancy;        // +0x98 registry "Alert on Pregnancy" (1)
    BOOL m_alertNearDeath;        // +0x9c registry "Alert near Death" (1)
    // The two working pages (created by the constructor, added by OpenLink, never deleted).
    CDetailsPage* m_detailsPage;  // +0xa0 new 0x3a4 (constructor); OpenLink adds and sets it up
    COptionsPage* m_optionsPage;  // +0xa4 new 0x12c (constructor); OpenLink adds and sets it up
    UINT m_timerId;               // +0xa8 the start timer: OnInitDialog sets 3 and starts it (30 ms), OnTimer kills it and opens the link
    // The game link: the SFC.OLE driver, the 1 KB text buffer for scripts and replies (not initialised
    // until OpenLink, see R-OBS-05), the closing flag and the slot number used by the quit script.
    SfcDispatch m_sfc;            // +0xac the "SFC.OLE" automation driver (Creatures.exe)
    char* m_buffer;               // +0xb4 0x400-byte BSTR (SysAllocStringByteLen(NULL, 0x400), OpenLink): the scripts sent; RequestReply
                                  //        replaces it with the reply BSTR
    BOOL m_closing;               // +0xb8 set by OnClose (SendMacro then keeps its macro), cleared by OnCreate
    LONG m_macro;                 // +0xbc the server-side macro (OpenLink clears it; no member of this class sets it otherwise)
    BYTE m_quitCode;              // +0xc0 the %d of the quit macro (OnEvent1 case 3)
    // Window settings and the settings key.
    BOOL m_onTop;                 // +0xc4 registry "On Top" (the constructor: 1): SetWindowPos(&wndTopMost) in OnInitDialog / ApplyOnTop
    CRegistryHandler m_registry;  // +0xc8 HKCU "...\Creatures 1\Overview Kit" (OnCreate opens it)
    // Pause bookkeeping. m_paused follows the game's pause events; m_pagesPaused is what the pages were
    // last told; the others record why the kit paused itself (activation, minimise).
    BOOL m_pagesPaused;           // +0xe4 toggled by OnPauseChange (with both pages' flags)
    BOOL m_activatePaused;        // +0xe8 paused by a WM_ACTIVATE (WindowProc)
    BOOL m_autoPaused;            // +0xec set with m_activatePaused; OnEvent2 case 9 does nothing while it is set
    BOOL m_ignoreActivate;        // +0xf0 (the constructor: 1) the next WM_ACTIVATE does not pause, it only clears this
    BOOL m_iconPaused;            // +0xf4 set when minimising paused the sheet (OnSize)
    BOOL m_paused;                // +0xf8 OnEvent2 case 9 toggles it (IsPaused)
    CFont* m_font;                // +0xfc WM_SETFONT in OnCreate

    static const AFX_MSGMAP messageMap;                // 0x00408870
};
VALIDATE_SIZE(COverviewSheet, 0x100);
VALIDATE_OFFSET(COverviewSheet, m_psh, 0x40);
VALIDATE_OFFSET(COverviewSheet, m_warnLevel, 0x8c);
VALIDATE_OFFSET(COverviewSheet, m_alertNearDeath, 0x9c);
VALIDATE_OFFSET(COverviewSheet, m_detailsPage, 0xa0);
VALIDATE_OFFSET(COverviewSheet, m_timerId, 0xa8);
VALIDATE_OFFSET(COverviewSheet, m_sfc, 0xac);
VALIDATE_OFFSET(COverviewSheet, m_buffer, 0xb4);
VALIDATE_OFFSET(COverviewSheet, m_macro, 0xbc);
VALIDATE_OFFSET(COverviewSheet, m_quitCode, 0xc0);
VALIDATE_OFFSET(COverviewSheet, m_onTop, 0xc4);
VALIDATE_OFFSET(COverviewSheet, m_registry, 0xc8);
VALIDATE_OFFSET(COverviewSheet, m_pagesPaused, 0xe4);
VALIDATE_OFFSET(COverviewSheet, m_ignoreActivate, 0xf0);
VALIDATE_OFFSET(COverviewSheet, m_paused, 0xf8);
VALIDATE_OFFSET(COverviewSheet, m_font, 0xfc);
