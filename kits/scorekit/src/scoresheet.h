// ---- Overview (plain English) ----
// Declares CScoreSheet, Score Kit's main window: a property sheet with a cover tab and the score tab.
// It adds the score tab once the OLE link to the game is up, changes the window title while paused,
// and forwards the game's "score changed" and pause events to the score tab and the music.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) main window CScoreSheet (reconstruction; members in src/scoresheet.cpp; tick 11).
// CScoreSheet is the CPropSheet subclass the app creates (CScoreKitApp::InitInstance: new CScoreSheet(caption, &m_font, NULL, 0), then
// CreateScoreSheet()): it adds the score page (m_scorePage, a CScorePage, src/scorepage.h) once the OLE link to Creatures.exe is open
// (a one-shot start timer set in OnInitDialog), shows the title "Leistungs-Set" (string 0x65; " - Unterbrochen" (0x6c) appended while
// paused), pauses / resumes the score page and the music, and pauses while minimized (OnSize). It overrides CPropSheet's empty
// virtuals +0xd0..+0xec (whose provisional names were taken from these overrides). No Hatchery counterpart.
// 0xbf0 bytes, vtable 0x0040a3e8 (63 slots = CPropSheet's 62 + the new virtual +0xf8 CreateScoreSheet), DYNAMIC class record 0x0040c290
// ("CScoreSheet" 0x0040c284, schema 0xffff, no CreateObject, _GetBaseClass 0x00402f70 returns RUNTIME_CLASS(CPropSheet)).
// IMPLEMENT_DYNAMIC(CScoreSheet, CPropSheet) and the message map are written out in src/scoresheet.cpp.
// Names: InitSheet and AddScorePage are invented; the virtual names are CPropSheet's (provisional); the rest is MFC's.
#pragma once
#include "propsheet.h"
#include "scorepage.h"
#include "layout_check.h"

// Score Kit's main window (a CPropSheet with the score page added).
class CScoreSheet : public CPropSheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCScoreSheet;       // 0x0040c290
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00402fa0

    // 0x00402ff0: CPropSheet(caption, font, pParentWnd, iSelectPage), m_scorePage's constructor, vtable 0x0040a3e8, InitSheet(font)
    CScoreSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    virtual ~CScoreSheet();                            // 0x00403090 (scalar deleting destructor 0x00402fd0, vtable +0x04; then
                                                       // ~CScorePage m_scorePage, ~CPropSheet)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00402fc0
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00403160
    // CPropSheet's virtuals, overridden
    virtual void ShowTitle();                          // +0xd0, 0x004032c0 caption = string 0x65
    virtual void ShowPausedTitle();                    // +0xd4, 0x004033a0 caption = string 0x65 + string 0x6c
    virtual void OnNewSubject();                       // +0xd8, 0x00403470 empty
    virtual void OnShutdown();                         // +0xdc, 0x004031b0 m_scorePage.StopTimer()
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x004031c0 m_scorePage.Refresh() (argument ignored)
    virtual void OnPauseChange();                      // +0xe4, 0x00403360 toggles m_pagePaused, m_scorePage.TogglePause()
    virtual void OnResume();                           // +0xe8, 0x00403380 the app's PlayMusic
    virtual void OnPause();                            // +0xec, 0x00403390 the app's StopMusic
    // the new virtual
    virtual BOOL CreateScoreSheet();                   // +0xf8, 0x00403110 CPropSheet::CreateSheet("Score.bmp") (non-virtual call)

    void InitSheet(CFont* font);                       // 0x00403100 (invented name; the constructor's call): CPropSheet::Init(font)
    void AddScorePage();                               // 0x00403200 (invented name; OnTimer's start timer): OpenLink, the score page

    // message handlers (message map 0x0040a380, entries 0x0040a388)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00403120 WM_CREATE
    void OnTimer(UINT nIDEvent);                       // 0x004031d0 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x00403480 WM_SIZE

    static const AFX_MSGMAP messageMap;                // 0x0040a380

    CScorePage m_scorePage;  // +0x240 the score page (added by AddScorePage)
    BOOL m_pagePaused;       // +0xbe8 toggled by OnPauseChange (with the score page's own flag); cleared by OnInitDialog; OnSize
                             //        resumes only while it is 1
    BOOL m_iconPaused;       // +0xbec set when minimizing paused the sheet (OnSize), cleared on restoring it and by OnInitDialog
};
VALIDATE_SIZE(CScoreSheet, 0xbf0);
VALIDATE_OFFSET(CScoreSheet, m_scorePage, 0x240);
VALIDATE_OFFSET(CScoreSheet, m_pagePaused, 0xbe8);
VALIDATE_OFFSET(CScoreSheet, m_iconPaused, 0xbec);
