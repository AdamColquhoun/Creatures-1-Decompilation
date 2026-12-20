// ---- Overview (plain English) ----
// The Health Kit's main window: a tabbed dialog with a cover picture and four pages,
//   "Fitness page"     (CFitnessPage)   a body picture with a beating heart, an ECG trace and a
//                                       thermometer, driven by four chemical levels of the creature;
//   "Drives and needs" (CStatePage)     five meters: pain, hunger, tiredness, sleepiness, boredom;
//   "Brain activity"   (CScannerPage)   a brain picture whose six lobes light up with neuron activity;
//   "Doctor's page"    (CAddObjectPage) a small "shop" of herbs and food the player can hand out.
// It builds on CPropSheet (the game link and window handling) and adds the pages once the link to the
// game is open, the window title with the creature's name, pausing while minimised, and the music.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") main window CHealthSheet (reconstruction; members in src/healthsheet.cpp; queue groups
// 18-19 = queues 18 / 19, CHealthSheet A / B). CHealthSheet is the CPropSheet subclass the app creates (CHealthKitApp::InitInstance: new
// CHealthSheet(string 0x6d, &m_font, NULL, 0), then CreateHealthSheet()): it holds four pages as MEMBER objects (the constructors build
// them in place: CFitnessPage +0x240 "Fitness page", CStatePage +0x1100 "Drives and needs", CScannerPage +0x2b80 "Brain activity",
// CAddObjectPage +0x3ebc "Doctor's page"; CCoverPage is CPropSheet's own member +0xb0), adds all four once the OLE link to Creatures.exe
// is open (a one-shot start timer set in OnInitDialog; each failed Setup ends the chain), shows the title string 0x66 + the creature's
// name (while paused: 0x66 + 0x67 + the name), pauses / resumes the music, forwards pause / shutdown to its pages and pauses while
// minimized (OnSize).
// 0x42e8 bytes (CHealthKitApp::InitInstance's new 0x42e8 at 0x0040694f), vtable 0x004133c8 (63 slots = CPropSheet's 62 + the new virtual
// +0xf8 CreateHealthSheet; the next table, CShopItem's, starts at 0x004134c8), DYNAMIC class record 0x00416798 ("CHealthSheet" 0x00416788,
// schema 0xffff, no CreateObject, _GetBaseClass 0x0040fce0 returns RUNTIME_CLASS(CPropSheet) 0x004162d8). IMPLEMENT_DYNAMIC(CHealthSheet,
// CPropSheet) and the message map (0x00413360, _GetBaseMessageMap 0x0040fd20 returns &CPropSheet::messageMap 0x004129c8) are written out
// in src/healthsheet.cpp.
// Sources: the frame is Breeder's Kit's CSexSheet / Owner's Kit's COwnerSheet (masked byte comparison:
// archive/match/verify_ported_g18_19.py -> archive/logs/verify-ported-g18-19.log); OnShutdown is NEW (three pages' StopTimer); the
// constructors, the destructor, OnInitDialog, AddPages and OnPauseChange are adapted (four pages). Names: the class name is the
// runtime-class record's; InitSheet, CreateHealthSheet, AddPages, IsSheetPaused and the data member names are INVENTED (the siblings'
// scheme); the virtual names are CPropSheet's (provisional); OnCreate / OnTimer / OnSize are MFC's.
// Page mapping (NOTES Open questions; verify-ported-g18-19.log section 3b): the page class names are the program's own (runtime-class
// records CFitnessPage 0x00416600, CStatePage 0x00416100, CScannerPage 0x00416560, CAddObjectPage 0x004161e0); each one's
// dialog (its constructor's CPropertyPage(IDD)) and tab title (AddPages' string) are: CFitnessPage 138 "Fitness" / 0x6e "Fitness page",
// CStatePage 139 "State" / 0x71 "Drives and needs", CScannerPage 134 "Monitor" / 0x70 "Brain activity", CAddObjectPage 142 "Add Object"
// / 0x6f "Doctor's page".
// Queue groups 18-19 replaced the queue-16 minimal declaration (constructor 0x0040fe50 (LPCSTR caption, CFont* font, CWnd* pParentWnd,
// UINT iSelectPage), virtual destructor 0x0040ff40 and virtual CreateHealthSheet +0xf8 0x00410010 unchanged, sizeof 0x42e8 unchanged;
// backup archive/backups/src.pre-g18prep/healthsheet.h). The pages' headers (src/fitnesspage.h, statepage.h, scannerpage.h,
// addobjectpage.h) are MINIMAL (queues 20-28 replace them).
#pragma once
#include "propsheet.h"
#include "fitnesspage.h"
#include "statepage.h"
#include "scannerpage.h"
#include "addobjectpage.h"
#include "layout_check.h"

// The main window; the four pages are plain members, built together with the sheet.
class CHealthSheet : public CPropSheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCHealthSheet;      // 0x00416798
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040fd10

    // 0x0040fd40: UNREFERENCED (dead code): the LPCSTR constructor's text with CPropSheet's UINT-caption constructor 0x00406de0
    CHealthSheet(UINT nIDCaption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    // 0x0040fe50 (InitInstance: (string 0x6d, &m_font, NULL, 0)): CPropSheet(caption, font, pParentWnd, iSelectPage), the four pages'
    // constructors, vtable 0x004133c8, InitSheet(font)
    CHealthSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    virtual ~CHealthSheet();                           // 0x0040ff40 (scalar deleting destructor 0x0040fe30, vtable +0x04; empty body,
                                                       // then ~CAddObjectPage, ~CScannerPage, ~CStatePage, ~CFitnessPage, ~CPropSheet)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040fd30
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00410060
    // CPropSheet's virtuals, overridden (+0xc8 OnEvent1, +0xcc OnEvent2, +0xe0 OnEventData, +0xf0 OnSpare and +0xf4 CreateSheet are not)
    virtual void ShowTitle();                          // +0xd0, 0x00410350 caption = string 0x66 + m_name
    virtual void ShowPausedTitle();                    // +0xd4, 0x00410260 caption = string 0x66 + string 0x67 + m_name
    virtual void OnNewSubject();                       // +0xd8, 0x00410420 empty
    virtual void OnShutdown();                         // +0xdc, 0x004100a0 StopTimer of the fitness, state and scanner pages
    virtual void OnPauseChange();                      // +0xe4, 0x00410430 toggles m_pagePaused and the four pages' pause
    virtual void OnResume();                           // +0xe8, 0x00410400 the app's PlayMusic
    virtual void OnPause();                            // +0xec, 0x00410410 the app's StopMusic
    // the new virtual
    virtual BOOL CreateHealthSheet();                  // +0xf8, 0x00410010 CPropSheet::CreateSheet("Health.bmp") (non-virtual call)

    void InitSheet(CFont* font);                       // 0x00410000 (invented name; the constructors' call): CPropSheet::Init(font)
    void AddPages();                                   // 0x00410100 (invented name; OnTimer's start timer): OpenLink, the pages
    BOOL IsSheetPaused();                              // 0x004103f0 IsPaused() (a 5-byte jmp; CStatePage 0x00403420, CScannerPage
                                                       //        0x0040b220, CFitnessPage 0x0040c590)

    // message handlers (message map 0x00413360, entries 0x00413368)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00410020 WM_CREATE
    void OnTimer(UINT nIDEvent);                       // 0x004100d0 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x00410480 WM_SIZE

    static const AFX_MSGMAP messageMap;                // 0x00413360

    CFitnessPage m_fitnessPage;       // +0x0240 "Fitness page" (added first by AddPages, string 0x6e)
    CStatePage m_statePage;           // +0x1100 "Drives and needs" (string 0x71)
    CScannerPage m_scannerPage;       // +0x2b80 "Brain activity" (string 0x70)
    CAddObjectPage m_addObjectPage;   // +0x3ebc "Doctor's page" (string 0x6f, "Health", "Black.bmp")
    BOOL m_pagePaused;       // +0x42e0 toggled by OnPauseChange; cleared by OnInitDialog; OnSize resumes only while it is 1
    BOOL m_iconPaused;       // +0x42e4 set when minimizing paused the sheet (OnSize), cleared on restoring it and by OnInitDialog
};
VALIDATE_SIZE(CHealthSheet, 0x42e8);
VALIDATE_OFFSET(CHealthSheet, m_fitnessPage, 0x240);
VALIDATE_OFFSET(CHealthSheet, m_statePage, 0x1100);
VALIDATE_OFFSET(CHealthSheet, m_scannerPage, 0x2b80);
VALIDATE_OFFSET(CHealthSheet, m_addObjectPage, 0x3ebc);
VALIDATE_OFFSET(CHealthSheet, m_pagePaused, 0x42e0);
VALIDATE_OFFSET(CHealthSheet, m_iconPaused, 0x42e4);
