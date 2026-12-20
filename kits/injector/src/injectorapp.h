// ---- Overview (plain English) ----
// CInjectorApp: the Object Injector program object. Creates the main window when the game starts the
// kit, plays the background music, and registers the kit with the game when run on its own.
// Injector.exe (Creatures 1 applet "Object Injector") application object (reconstruction; members in src/injectorapp.cpp; invented
// class name). The CWinApp subclass theApp 0x0040e6d0 (no DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is
// CWinApp::GetRuntimeClass). The same source as Score Kit's CScoreKitApp (applets/scorekit src/scorekitapp.h): 7 of its 9 members
// identical modulo addresses (PlayMusic plays "kith" instead of "kitp"), InitInstance / RegisterTool adapted (Injector's caption,
// main window, music and tool entry). InitInstance checks RunEmbedded / RunAutomated itself, creates the main window (a CInjectorSheet
// property sheet, stored in m_sheet and m_pMainWnd) and starts the looping music "kito"; the music is replayed ("kith") / stopped by
// CInjectorSheet's OnResume / OnPause overrides 0x00405790 / 0x004057a0. Started by itself (not by Creatures.exe through OLE) it only
// registers the OLE server and the tool entry "Tool7" in Creatures' registry key and quits. The directory set-up is CPropSheet's
// (Init 0x00409080 / GetMainDirectory 0x004096c0).
// 0xd4 bytes, vtable 0x0040b6b0 (40 slots: GetRuntimeClass MFC40 Ordinal_3259 +0x00, the scalar deleting destructor 0x00404c60
// +0x04, GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the next dword, 0x0040b750, starts CFont's vtable).
// tick 4 created this file with m_sheet only (CToolOLE::Communicate reads it); the app group (queue 7) added the rest.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPropSheet;  // src/propsheet.h (the main window is a CInjectorSheet, src/injectorsheet.h, derived from it)

// The program object (the single global theApp).
class CInjectorApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00404b80

    CInjectorApp();                                    // 0x00404b90 (the destructor is implicit: scalar deleting destructor
                                                       // 0x00404c60 with ~CFont 0x00405190 and CWinApp::~CWinApp Ordinal_721)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x00404d80
    virtual int ExitInstance();                        // vtable +0x6c, 0x00405090

    void OnHelp();                                     // 0x00404ce0 ON_COMMAND(ID_HELP): empty (hides CWinApp::OnHelp, F1 help off)
    void StopMusic();                                  // 0x00404f10 (CInjectorSheet::OnPause 0x004057a0; invented name)
    void PlayMusic();                                  // 0x00404f40 (CInjectorSheet::OnResume 0x00405790; invented name) "kith"
    BOOL RegisterTool();                               // 0x00404f70 "Tool7" = "ObjectInjector.OLE|Object Injector|Add new objects|7"
    BOOL CreateAppFont();                              // 0x00405050 m_font = MS Sans Serif 12 x 6 (invented name)

    // the main window
    CPropSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x00404bfe); InitInstance stores the new CInjectorSheet
                          // (new 0xa28, constructor 0x00405370) here and in m_pMainWnd (0x00404e56 / 0x00404e5c); ExitInstance
                          // destroys and deletes it
    // the kit's font
    CFont m_font;         // +0xc8 the sheet's font (CreateAppFont; CInjectorSheet's constructor gets &m_font); ExitInstance deletes the
                          //        GDI object
    // handle of the looping background tune, -1 when none
    int m_music;          // +0xd0 the looping music's handle (SoundManager::Play: "kito" from InitInstance, "kith" from PlayMusic;
                          //        -1: none)

    static const AFX_MSGMAP messageMap;                // 0x0040b678 (entries 0x0040b680)
};
VALIDATE_SIZE(CInjectorApp, 0xd4);
VALIDATE_OFFSET(CInjectorApp, m_sheet, 0xc4);
VALIDATE_OFFSET(CInjectorApp, m_font, 0xc8);
VALIDATE_OFFSET(CInjectorApp, m_music, 0xd0);
extern CInjectorApp theApp;  // 0x0040e6d0
