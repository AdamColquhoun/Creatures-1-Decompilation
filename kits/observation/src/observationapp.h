// ---- Overview (plain English) ----
// The Observation Kit's program object. When Creatures.exe starts the kit for OLE automation it
// creates the main window (COverviewSheet with the cover page); started any other way it only
// registers itself (OLE server and the game's "Tool6" toolbar entry) and quits.
// observation.exe (Creatures 1 applet "Observation Kit") application object (reconstruction; members in src/observationapp.cpp; invented
// class name CObservationApp, the counterpart of Funeral Kit's CFuneralKitApp / Injector's CInjectorApp; the directory set-up is
// Hatchery's CHatcheryApp's). The CWinApp subclass theApp 0x0040a418 (no DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is
// CWinApp::GetRuntimeClass). InitInstance checks RunEmbedded / RunAutomated itself and creates the main window: a COverviewSheet
// property sheet (m_sheet, also m_pMainWnd) with the CCoverPage (m_cover) as its first page. Started by itself (not by Creatures.exe
// through OLE) it only registers the OLE server and the tool entry "Tool6" in Creatures' registry key and quits. The constructor
// changes to Creatures' main directory (GetMainDirectory: the app's own member here; the siblings have the same body as
// CPropSheet::GetMainDirectory). The message map has one entry, ON_COMMAND(ID_HELP, CWinApp::OnHelp) (MFC40 4142 itself: the
// siblings' empty OnHelp member does not exist here); there is no sound (no music members).
// 0xd8 bytes, vtable 0x004083d0 (40 slots: GetRuntimeClass MFC40 ordinal 3259 +0x00, the scalar deleting destructor 0x00401bc0 +0x04,
// GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the next dword, 0x00408470, starts CObject's vtable).
// The tick 1-3 prep (CToolOLE::Communicate) created this file with m_sheet and GetSheet only (backup
// archive/backups/src.pre-g4/observationapp.h); the app group (queue 4, tick 4 prep) added the rest.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class COverviewSheet;  // src/overviewsheet.h
class CCoverPage;      // src/coverpage.h

// The program object: main window, cover page and the kit's font.
class CObservationApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401a80

    CObservationApp();                                 // 0x00401a90 (the destructor is implicit: scalar deleting destructor 0x00401bc0
                                                       // with ~CFont 0x00402300 and CWinApp::~CWinApp ordinal 721)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x00401cd0
    virtual int ExitInstance();                        // vtable +0x6c, 0x00401eb0

    BOOL RegisterTool();                               // 0x00401f10 "Tool6" = "Overview.OLE|<string 0x75>|<string 0x76>|6"
    CString GetMainDirectory();                        // 0x00402040 the registry's "Main Directory" (caller: the constructor)
    COverviewSheet* GetSheet();                        // 0x00402130 (out of line, NOT inline: return m_sheet; caller CToolOLE::Communicate)
    BOOL CreateAppFont();                              // 0x00402140 m_font = MS Sans Serif 12 x 6 (the siblings' invented name)

    // m_sheet: the main window. m_cover: the cover page. m_font: the font of every page.
    COverviewSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x00401afd); InitInstance stores the new COverviewSheet
                              // (new 0x100, constructor 0x004030b0) here (0x00401dd0) and in m_pMainWnd (0x00401e07); ExitInstance
                              // destroys (vtable +0x5c) and deletes it (0x00401ecf / 0x00401ede)
    CCoverPage* m_cover;      // +0xc8 the sheet's first page: the constructor clears it (0x00401b07); InitInstance stores the new
                              // CCoverPage (new 0x90, constructor 0x00402c50; 0x00401e01) and adds it to the sheet; ExitInstance deletes it
    CFont m_font;             // +0xcc the sheet's font (CreateAppFont; COverviewSheet's constructor gets &m_font); ExitInstance deletes the
                              //        GDI object
    int m_unknownD4;          // +0xd4 cleared by the constructor (0x00401b11), read nowhere in the program (an unresolved placeholder name)

    static const AFX_MSGMAP messageMap;                // 0x00408398 (entries 0x004083a0)
};
VALIDATE_SIZE(CObservationApp, 0xd8);
VALIDATE_OFFSET(CObservationApp, m_sheet, 0xc4);
VALIDATE_OFFSET(CObservationApp, m_cover, 0xc8);
VALIDATE_OFFSET(CObservationApp, m_font, 0xcc);
VALIDATE_OFFSET(CObservationApp, m_unknownD4, 0xd4);
extern CObservationApp theApp;  // 0x0040a418
