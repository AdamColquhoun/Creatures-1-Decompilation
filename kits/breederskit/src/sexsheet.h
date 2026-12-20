// ---- Overview (plain English) ----
// CSexSheet is Breeder's Kit's actual main window: the tabbed dialog the player sees. It starts with a
// cover picture, and once the link to the game is open it adds two tabs: the Fertility page (watch a
// norn's fertility / pregnancy chemistry and influence breeding) and the "Aphrodisiac" shop page (drop
// breeding-related objects into the world). It keeps the caption showing the selected creature's name,
// pauses everything while minimized, and notices when the player selects a different creature in the game
// by comparing the creature's "moniker" (its unique genetic ID string).
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") main window CSexSheet (reconstruction; members in src/sexsheet.cpp; ticks 13-14 =
// queues 13 / 14, CSexSheet A / B). CSexSheet is the CPropSheet subclass the app creates (CBreedersKitApp::InitInstance: new
// CSexSheet(string 0x6e, &m_font, NULL, 0), then CreateSexSheet()): it holds three pages as member objects (the fertility page, the
// pregnancy-monitoring page and the aphrodisiac page), adds the fertility and aphrodisiac pages once the OLE link to Creatures.exe is open
// (a one-shot start timer set in OnInitDialog; the pregnancy page is constructed but never added: ORIGINAL QUIRK), shows the title
// string 0x6c + the creature's name (while paused: 0x6c + 0x6d + the name), pauses / resumes the music, forwards pause / refresh /
// shutdown to its pages, pauses while minimized (OnSize), and follows the game's selected creature through its moniker ("dde: getb monk":
// ReadMoniker / CheckSubjectChange, called by the fertility page). The same source as Injector's CInjectorSheet / Score Kit's
// CScoreSheet / Funeral Kit's CFuneralSheet (masked byte comparison: archive/match/verify_sexsheet_g13.py,
// archive/logs/verify-sexsheet-bytes-g13.log); OnEvent2, ReadMoniker and CheckSubjectChange are new (written from the disassembly).
// 0x35ac bytes (CBreedersKitApp::InitInstance's new 0x35ac at 0x004056bf), vtable 0x0040fea0 (63 slots = CPropSheet's 62 + the new
// virtual +0xf8 CreateSexSheet), DYNAMIC class record 0x00412638 ("CSexSheet" 0x0041262c, schema 0xffff, no CreateObject,
// _GetBaseClass 0x0040abe0 returns RUNTIME_CLASS(CPropSheet) 0x00412358). IMPLEMENT_DYNAMIC(CSexSheet, CPropSheet) and the message
// map (0x0040fe38, _GetBaseMessageMap 0x0040ac20 returns &CPropSheet::messageMap 0x0040f838) are written out in src/sexsheet.cpp.
// Names: the class name is the runtime-class record's; InitSheet, AddPages, CreateSexSheet, ReadMoniker, CheckSubjectChange and the
// data member names are INVENTED (Injector's / Score Kit's scheme); the virtual names are CPropSheet's (provisional); the rest is MFC's.
// Ticks 13-14 replaced the queue-12 minimal declaration (constructor / destructor / CreateSexSheet signatures unchanged; backup
// archive/backups/sexsheet.h.pre-g13).
#pragma once
#include "propsheet.h"
#include "fertilitypage.h"
#include "pregnancypage.h"
#include "addobjectpage.h"
#include "layout_check.h"

// The Breeder's Kit window: CPropSheet's game link plus the kit's own pages.
class CSexSheet : public CPropSheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCSexSheet;         // 0x00412638
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040ac10

    // 0x0040ac60: CPropSheet(caption, font, pParentWnd, iSelectPage), the three pages' and two CStrings' constructors, vtable 0x0040fea0,
    // InitSheet(font)
    // Builds the window object and its page objects (the window itself is made by CreateSexSheet).
    CSexSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    virtual ~CSexSheet();                              // 0x0040ad70 (scalar deleting destructor 0x0040ac40, vtable +0x04; empty body,
                                                       // then ~CString m_lastMoniker / m_moniker, ~CAddObjectPage, ~CPregnancyPage,
                                                       // ~CFertilityPage, ~CPropSheet)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040ac30
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x0040aea0
    // CPropSheet's virtuals, overridden (+0xc8 OnEvent1, +0xf0 OnSpare and +0xf4 CreateSheet are not)
    // Overrides of CPropSheet's hooks: caption, pause, music and page refresh.
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x0040b060 event 6 (new subject) swallowed once the fertility
                                                       //        page is initialised; always TRUE
    virtual void ShowTitle();                          // +0xd0, 0x0040b300 caption = string 0x6c + m_name
    virtual void ShowPausedTitle();                    // +0xd4, 0x0040b210 caption = string 0x6c + string 0x6d + m_name
    virtual void OnNewSubject();                       // +0xd8, 0x0040b3b0 empty
    virtual void OnShutdown();                         // +0xdc, 0x0040aef0 m_fertilityPage.StopTimer()
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x0040b3a0 m_fertilityPage.Refresh() (argument not read)
    virtual void OnPauseChange();                      // +0xe4, 0x0040b030 toggles m_pagePaused and both added pages' pause
    virtual void OnResume();                           // +0xe8, 0x0040b1f0 the app's PlayMusic
    virtual void OnPause();                            // +0xec, 0x0040b200 the app's StopMusic
    // the new virtual
    // Creates the window with the "Sex.bmp" cover picture.
    virtual BOOL CreateSexSheet();                     // +0xf8, 0x0040ae50 CPropSheet::CreateSheet("Sex.bmp") (non-virtual call)

    // Helpers: set-up, adding the real pages once linked, and detecting a change of selected creature.
    void InitSheet(CFont* font);                       // 0x0040ae40 (invented name; the constructor's call): CPropSheet::Init(font)
    void AddPages();                                   // 0x0040af30 (invented name; OnTimer's start timer): OpenLink, the pages
    void ReadMoniker();                                // 0x0040b0b0 (invented name; CFertilityPage's WM_INITDIALOG handler 0x00408e86):
                                                       //        "dde: getb monk" into m_lastMoniker
    BOOL CheckSubjectChange();                         // 0x0040b100 (invented name; CFertilityPage 0x0040a8ed): re-reads the moniker;
                                                       //        on a change re-reads the name, shows the title, TRUE

    // message handlers (message map 0x0040fe38, entries 0x0040fe40)
    // Windows message handlers: open the kit's registry key, the one-shot start timer, minimize = pause.
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040ae60 WM_CREATE
    void OnTimer(UINT nIDEvent);                       // 0x0040af00 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x0040b3c0 WM_SIZE

    static const AFX_MSGMAP messageMap;                // 0x0040fe38

    // The pages (embedded objects, not pointers):
    CFertilityPage m_fertilityPage;   // +0x0240 the fertility page (added by AddPages, string 0x70)
    CPregnancyPage m_pregnancyPage;   // +0x2664 the pregnancy-monitoring page (constructed / destroyed only: never added)
    CAddObjectPage m_addObjectPage;   // +0x3170 the aphrodisiac page (added by AddPages, string 0x6f, "Aphro", "Shop.bmp")
    // Pause bookkeeping, moniker strings and the script holder used for the moniker questions:
    BOOL m_pagePaused;       // +0x3594 toggled by OnPauseChange; cleared by OnInitDialog; OnSize resumes only while it is 1
    BOOL m_iconPaused;       // +0x3598 set when minimizing paused the sheet (OnSize), cleared on restoring it and by OnInitDialog
    CString m_moniker;       // +0x359c the moniker just read by CheckSubjectChange
    CString m_lastMoniker;   // +0x35a0 the moniker of the creature shown (ReadMoniker; CheckSubjectChange after a change)
    DWORD m_unknown35a4;     // +0x35a4 never read or written in BreedersKit.exe
    LONG m_monikerMacro;     // +0x35a8 the server-side macro of the moniker queries (InitMacro; cleared by OnInitDialog)
};
VALIDATE_SIZE(CSexSheet, 0x35ac);
VALIDATE_OFFSET(CSexSheet, m_fertilityPage, 0x240);
VALIDATE_OFFSET(CSexSheet, m_pregnancyPage, 0x2664);
VALIDATE_OFFSET(CSexSheet, m_addObjectPage, 0x3170);
VALIDATE_OFFSET(CSexSheet, m_pagePaused, 0x3594);
VALIDATE_OFFSET(CSexSheet, m_iconPaused, 0x3598);
VALIDATE_OFFSET(CSexSheet, m_moniker, 0x359c);
VALIDATE_OFFSET(CSexSheet, m_lastMoniker, 0x35a0);
VALIDATE_OFFSET(CSexSheet, m_monikerMacro, 0x35a8);
