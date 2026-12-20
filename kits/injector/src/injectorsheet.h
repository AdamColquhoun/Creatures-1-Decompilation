// ---- Overview (plain English) ----
// CInjectorSheet: the Object Injector's main window, a CPropSheet that, once the game link is open,
// adds the one working page (CObjectInjectorDlg) and handles the title, music and minimise-pause.
// Injector.exe (Creatures 1 applet "Object Injector") main window CInjectorSheet (reconstruction; members in src/injectorsheet.cpp;
// tick 11 = queue 12). CInjectorSheet is the CPropSheet subclass the app creates (CInjectorApp::InitInstance: new
// CInjectorSheet("Please wait...", &m_font, NULL, 0), then CreateInjectorSheet()): it adds the injector page (m_injectorPage, a
// CObjectInjectorDlg, src/objectinjectordlg.h) once the OLE link to Creatures.exe is open (a one-shot start timer set in
// OnInitDialog), shows the title "Object Injector " (string 0x66; while paused: 0x66 + string 0x67, which Injector.exe does not
// have, so LoadString gives ""), pauses / resumes the music, and pauses while minimized (OnSize). It overrides CPropSheet's empty
// virtuals +0xd0..+0xdc and +0xe4..+0xec (not +0xe0 OnEventData / +0xf0 OnSpare, whose empty bodies 0x00405330 / 0x00405340 sit in
// this file). The same source as Score Kit's CScoreSheet (applets/scorekit src/scoresheet.h): 11 of the 18 members identical modulo
// addresses (archive/match/pair_spans.py --segments, archive/logs/pair-injectorsheet.log), OnInitDialog / AddInjectorPage /
// ShowTitle / ShowPausedTitle / OnSize adapted, OnShutdown / OnPauseChange different (they no longer forward to the page); Score
// Kit's OnEventData override (+0xe0) is absent.
// 0xa28 bytes, vtable 0x0040b7d0 (63 slots = CPropSheet's 62 + the new virtual +0xf8 CreateInjectorSheet), DYNAMIC class record
// 0x0040e350 ("CInjectorSheet" 0x0040e33c, schema 0xffff, no CreateObject, _GetBaseClass 0x004052d0 returns RUNTIME_CLASS(CPropSheet)).
// IMPLEMENT_DYNAMIC(CInjectorSheet, CPropSheet) and the message map are written out in src/injectorsheet.cpp.
// Names: InitSheet and AddInjectorPage are invented (Score Kit's InitSheet / AddScorePage scheme; AddPage itself would hide
// CPropertySheet::AddPage, which the member calls), CreateInjectorSheet is the provisional name of the +0xf8 virtual (Score Kit's
// CreateScoreSheet); the virtual names are CPropSheet's (provisional); the rest is MFC's.
// Tick 11 replaced the queue-7 minimal declaration (ctor / dtor / CreateInjectorSheet signatures unchanged).
#pragma once
#include "propsheet.h"
#include "objectinjectordlg.h"
#include "layout_check.h"

// The Injector's main window (one per program run, created by CInjectorApp::InitInstance).
class CInjectorSheet : public CPropSheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCInjectorSheet;    // 0x0040e350
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00405300

    // 0x00405370: CPropSheet(caption, font, pParentWnd, iSelectPage), m_injectorPage's constructor, vtable 0x0040b7d0, InitSheet(font)
    CInjectorSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    virtual ~CInjectorSheet();                         // 0x00405410 (scalar deleting destructor 0x00405350, vtable +0x04; then
                                                       // ~CObjectInjectorDlg m_injectorPage, ~CPropSheet)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00405320
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x004054e0
    // CPropSheet's virtuals, overridden
    virtual void ShowTitle();                          // +0xd0, 0x004056e0 caption = string 0x66
    virtual void ShowPausedTitle();                    // +0xd4, 0x00405610 caption = string 0x66 + string 0x67
    virtual void OnNewSubject();                       // +0xd8, 0x00405780 empty
    virtual void OnShutdown();                         // +0xdc, 0x00405520 empty (Score Kit: m_scorePage.StopTimer())
    virtual void OnPauseChange();                      // +0xe4, 0x004057b0 toggles m_pagePaused only (Score Kit: + the page's)
    virtual void OnResume();                           // +0xe8, 0x00405790 the app's PlayMusic
    virtual void OnPause();                            // +0xec, 0x004057a0 the app's StopMusic
    // the new virtual
    virtual BOOL CreateInjectorSheet();                // +0xf8, 0x00405490 CPropSheet::CreateSheet("Jigsaw.bmp") (non-virtual call)

    void InitSheet(CFont* font);                       // 0x00405480 (invented name; the constructor's call): CPropSheet::Init(font)
    void AddInjectorPage();                            // 0x00405560 (invented name; OnTimer's start timer): OpenLink, the page

    // message handlers (message map 0x0040b768, entries 0x0040b770)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x004054a0 WM_CREATE
    void OnTimer(UINT nIDEvent);                       // 0x00405530 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x004057d0 WM_SIZE

    static const AFX_MSGMAP messageMap;                // 0x0040b768

    // the page that loads .cob files and injects their objects
    CObjectInjectorDlg m_injectorPage;  // +0x240 the injector page (added by AddInjectorPage)
    // the "paused" flag flipped by every pause / resume hook
    BOOL m_pagePaused;       // +0xa20 toggled by OnPauseChange; cleared by OnInitDialog; OnSize resumes only while it is 1
    // TRUE while the kit counts as paused because it is minimised
    BOOL m_iconPaused;       // +0xa24 set when minimizing paused the sheet (OnSize), cleared on restoring it and by OnInitDialog
};
VALIDATE_SIZE(CInjectorSheet, 0xa28);
VALIDATE_OFFSET(CInjectorSheet, m_injectorPage, 0x240);
VALIDATE_OFFSET(CInjectorSheet, m_pagePaused, 0xa20);
VALIDATE_OFFSET(CInjectorSheet, m_iconPaused, 0xa24);
