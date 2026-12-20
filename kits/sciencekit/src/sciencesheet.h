// ---- Overview (plain English) ----
// The Science Kit's main window: a tabbed dialog with five pages - Biochemistry
// (chemical graphs), Brain scanner, Decisions, Genetics and Injections - plus
// the cover picture from CPropSheet. It builds the pages, connects to the game
// shortly after it appears, and passes on game events (new creature, pause,
// shut-down) to the pages. It also pauses everything while minimised.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") main window CScienceSheet (reconstruction; members in src/sciencesheet.cpp; queue
// groups 12-14 prep = queues 13 / 14, CScienceSheet A / B, 2026-12-13). CScienceSheet is the CPropSheet subclass the app creates
// (CScienceKitApp::InitInstance: new CScienceSheet(string 0x183, &m_font, NULL, 0), then CreateScienceSheet()): it holds five pages as
// MEMBER objects (the constructor builds them in place: CMonitorPage +0x240 "Biochemistry", CScannerPage +0xe2c "Brain scanner",
// CDecisionPage +0x7fc0 "Decisions", CChromosonePage +0x8cec "Genetics", CInjectPage +0x95a8 "Injections"; CCoverPage is CPropSheet's
// own member +0xb0), adds all five once the OLE link to Creatures.exe is open (a one-shot start timer set in OnInitDialog; each failed
// Setup ends the chain; the order is monitor, chromosone, scanner, decision, inject), shows the title string 0x6d + the creature's name
// (while paused: 0x6d + 0x6c + the name), pauses / resumes the music, forwards a new subject (Reload of three pages), shutdown (StopTimer
// of all five) and pause (TogglePause of four) to its pages and pauses while minimized (OnSize).
// 0xa0a8 bytes (CScienceKitApp::InitInstance's new 0xa0a8 at 0x00409502), vtable 0x00412a30 (63 slots = CPropSheet's 62 + the new
// virtual +0xf8 CreateScienceSheet; 0x00412b2c holds 0, CCoverPage's message map 0x00412b30 follows), DYNAMIC class record 0x004163d0
// ("CScienceSheet" 0x004163bc, schema 0xffff, no CreateObject, _GetBaseClass 0x00408180 returns RUNTIME_CLASS(CPropSheet) 0x00416598).
// IMPLEMENT_DYNAMIC(CScienceSheet, CPropSheet) and the message map (0x004129c8, _GetBaseMessageMap 0x004081c0 returns
// &CPropSheet::messageMap 0x00413190) are written out in src/sciencesheet.cpp.
// Sources: the frame is Health Kit's CHealthSheet (= Breeder's Kit's CSexSheet / Owner's Kit's COwnerSheet; masked byte comparison:
// archive/match/verify_ported_g12_14.py -> archive/logs/verify-ported-g12-14.log); the destructor is Breeder's Kit's ~CSexSheet
// another exe: one of BreedersKit.exe / Creatures.exe 0x0040ad70 (five member pages, normalized-identical); OnNewSubject is NEW (Reload of the monitor, chromosone and scanner pages);
// the constructor, AddPages and OnShutdown are adapted (five pages); OnInitDialog, ShowTitle, ShowPausedTitle, OnPauseChange and OnSize
// have Health Kit's shape with other offsets / string ids. Names: the class name is the runtime-class record's; InitSheet,
// CreateScienceSheet, AddPages, IsSheetPaused and the data member names are INVENTED (the siblings' scheme); the virtual names are
// CPropSheet's (provisional); OnCreate / OnTimer / OnSize are MFC's; the pages' Reload is invented (Breeder's Kit's
// CFertilityPage::Reload precedent).
// Page mapping: the page class names are the program's own (runtime-class records CMonitorPage 0x00416188, CScannerPage 0x00416070,
// CDecisionPage 0x004162a0, CChromosonePage 0x00416770, CInjectPage 0x004164e0); each one's dialog (its constructor's
// CPropertyPage(IDD)) and tab title (AddPages' string) are: CMonitorPage 133 / 0x191 "Biochemistry", CScannerPage 134 / 0x192 "Brain
// scanner", CDecisionPage 135 / 0x18f "Decisions", CChromosonePage 143 / 0x18e "Genetics", CInjectPage 144 / 0x190 "Injections".
// The pages' headers (src/monitorpage.h, scannerpage.h, decisionpage.h, chromosonepage.h, injectpage.h) are MINIMAL (their own queues
// replace them). Not linked into src/sciencekitapp.cpp's suite (it fakes the constructor / destructor / CreateScienceSheet).
#pragma once
#include "propsheet.h"
#include "monitorpage.h"
#include "scannerpage.h"
#include "decisionpage.h"
#include "chromosonepage.h"
#include "injectpage.h"
#include "layout_check.h"

// The Science Kit main window; the five pages live inside it as members.
class CScienceSheet : public CPropSheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCScienceSheet;     // 0x004163d0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004081b0

    // 0x00408220 (InitInstance: (string 0x183, &m_font, NULL, 0)): CPropSheet(caption, font, pParentWnd, iSelectPage), the five pages'
    // constructors, vtable 0x00412a30, InitSheet(font)
    CScienceSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    virtual ~CScienceSheet();                          // 0x00408330 (scalar deleting destructor 0x00408200, vtable +0x04; empty body,
                                                       // then ~CInjectPage, ~CChromosonePage, ~CDecisionPage, ~CScannerPage,
                                                       // ~CMonitorPage, ~CPropSheet)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004081d0
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00408460
    // CPropSheet's virtuals, overridden (+0xc8 OnEvent1, +0xcc OnEvent2, +0xe0 OnEventData, +0xf0 OnSpare and +0xf4 CreateSheet are not)
    virtual void ShowTitle();                          // +0xd0, 0x00408750 caption = string 0x6d + m_name
    virtual void ShowPausedTitle();                    // +0xd4, 0x00408660 caption = string 0x6d + string 0x6c + m_name
    virtual void OnNewSubject();                       // +0xd8, 0x004087f0 Reload of the monitor, chromosone and scanner pages
    virtual void OnShutdown();                         // +0xdc, 0x00408820 StopTimer of the five pages
    virtual void OnPauseChange();                      // +0xe4, 0x00408890 toggles m_pagePaused and four pages' pause
    virtual void OnResume();                           // +0xe8, 0x00408870 the app's PlayMusic
    virtual void OnPause();                            // +0xec, 0x00408880 the app's StopMusic
    // the new virtual
    virtual BOOL CreateScienceSheet();                 // +0xf8, 0x00408410 CPropSheet::CreateSheet("Science.bmp") (non-virtual call)

    void InitSheet(CFont* font);                       // 0x00408400 (invented name; the constructor's call): CPropSheet::Init(font)
    void AddPages();                                   // 0x004084d0 (invented name; OnTimer's start timer): OpenLink, the pages
    BOOL IsSheetPaused();                              // 0x00408860 IsPaused() (a 5-byte jmp; CScannerPage 0x004013b0, CMonitorPage
                                                       //        0x00403a40, CDecisionPage 0x00407140, CInjectPage 0x0040a100)

    // message handlers (message map 0x004129c8, entries 0x004129d0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00408420 WM_CREATE
    void OnTimer(UINT nIDEvent);                       // 0x004084a0 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x004088e0 WM_SIZE

    static const AFX_MSGMAP messageMap;                // 0x004129c8

    // Chemical level graphs over time.
    CMonitorPage m_monitorPage;           // +0x0240 "Biochemistry" (added first by AddPages, string 0x191)
    // Picture of the brain's lobes and neuron activity.
    CScannerPage m_scannerPage;           // +0x0e2c "Brain scanner" (string 0x192; added third)
    // What the norn is attending to and deciding.
    CDecisionPage m_decisionPage;         // +0x7fc0 "Decisions" (string 0x18f; added fourth)
    // The creature's genome: gene counts by type and the genome file.
    CChromosonePage m_chromosonePage;     // +0x8cec "Genetics" (string 0x18e; added second)
    // Inject chemicals into the creature.
    CInjectPage m_injectPage;             // +0x95a8 "Injections" (string 0x190; added last)
    // TRUE while the pages are paused (whatever the reason).
    BOOL m_pagePaused;       // +0xa0a0 toggled by OnPauseChange; cleared by OnInitDialog; OnSize resumes only while it is 1
    // TRUE if the pause was caused by minimising the window.
    BOOL m_iconPaused;       // +0xa0a4 set when minimizing paused the sheet (OnSize), cleared on restoring it and by OnInitDialog
};
VALIDATE_SIZE(CScienceSheet, 0xa0a8);
VALIDATE_OFFSET(CScienceSheet, m_monitorPage, 0x240);
VALIDATE_OFFSET(CScienceSheet, m_scannerPage, 0xe2c);
VALIDATE_OFFSET(CScienceSheet, m_decisionPage, 0x7fc0);
VALIDATE_OFFSET(CScienceSheet, m_chromosonePage, 0x8cec);
VALIDATE_OFFSET(CScienceSheet, m_injectPage, 0x95a8);
VALIDATE_OFFSET(CScienceSheet, m_pagePaused, 0xa0a0);
VALIDATE_OFFSET(CScienceSheet, m_iconPaused, 0xa0a4);
