// ---- Overview (plain English) ----
// The application object of the Funeral Kit, the small helper program that shows the Creatures graveyard.
// The game (Creatures.exe) starts it through OLE when a norn dies ("Funeral.OLE" in the game's applet slot 9).
// Started by hand instead, it only registers itself (OLE server + the "Tool9" entry that puts it in the game's
// kit menu) and quits. When the game starts it, it builds the main window (a CFuneralSheet: a tabbed property
// sheet with a cover page, a photo-album page of earlier graves and one page per newly dead creature) and plays
// the kit's looping background music "kitf".
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") application object (reconstruction; members in src/funeralkitapp.cpp; invented
// class name CFuneralKitApp). The CWinApp subclass theApp 0x00411720 (no DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is
// CWinApp::GetRuntimeClass). The same source as Injector's CInjectorApp / Score Kit's CScoreKitApp (ported from applets/injector
// src/injectorapp.h, re-keyed by archive/match/rekey_g9_12.py): 6 of its 9 members identical to Injector's modulo addresses, PlayMusic
// except its sound id ("kitf" instead of "kith"), InitInstance / RegisterTool ADAPTED (Score Kit's shape: the caption and the tool
// texts are CStrings loaded from the string table (0x66; 0x6a / 0x6b), Funeral Kit's main window, music and tool entry).
// InitInstance checks RunEmbedded / RunAutomated itself, creates the main window (a CFuneralSheet property sheet, stored in m_sheet
// and m_pMainWnd) and starts the looping music "kitf"; the music is replayed ("kitf" again) / stopped by CFuneralSheet's OnResume /
// OnPause overrides 0x004083c0 / 0x004083d0. Started by itself (not by Creatures.exe through OLE) it only registers the OLE server
// and the tool entry "Tool9" in Creatures' registry key and quits. The directory set-up is CPropSheet's (Init 0x00403f90 /
// GetMainDirectory 0x004045e0).
// 0xd4 bytes, vtable 0x0040ec10 (40 slots: GetRuntimeClass MFC40 ordinal 3259 +0x00, the scalar deleting destructor 0x00406af0
// +0x04, GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the next dword, 0x0040ecb0, starts CFont's vtable).
// Ticks 5-8 created this file with m_sheet only (CToolOLE::Communicate reads it; backup archive/backups/funeralkitapp.h.minimal-g5-8);
// the app group (queue 12) added the rest.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPropSheet;  // src/propsheet.h (the main window is a CFuneralSheet, src/funeralsheet.h, derived from it)

// The MFC application class: start-up (InitInstance), shut-down (ExitInstance), the music and the font.
class CFuneralKitApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00406a10

    CFuneralKitApp();                                  // 0x00406a20 (the destructor is implicit: scalar deleting destructor
                                                       // 0x00406af0 with ~CFont 0x004070b0 and CWinApp::~CWinApp ordinal 721)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x00406c10
    virtual int ExitInstance();                        // vtable +0x6c, 0x00406fb0

    void OnHelp();                                     // 0x00406b70 ON_COMMAND(ID_HELP): empty (hides CWinApp::OnHelp, F1 help off)
    void StopMusic();                                  // 0x00406de0 (CFuneralSheet::OnPause 0x004083d0; invented name)
    void PlayMusic();                                  // 0x00406e10 (CFuneralSheet::OnResume 0x004083c0; invented name) "kitf"
    BOOL RegisterTool();                               // 0x00406e40 "Tool9" = "Funeral.OLE|<string 0x6a>|<string 0x6b>|9"
    BOOL CreateAppFont();                              // 0x00406f70 m_font = MS Sans Serif 12 x 6 (invented name)

    // m_sheet: the main window; CToolOLE::Communicate forwards the game's events to it.
    CPropSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x00406a8e); InitInstance stores the new CFuneralSheet
                          // (new 0x7f4, constructor 0x00407180) here and in m_pMainWnd (0x00406cf8 / 0x00406d1e); ExitInstance
                          // destroys (vtable +0x5c) and deletes it
    // m_font: the small "MS Sans Serif" font every page uses.
    CFont m_font;         // +0xc8 the sheet's font (CreateAppFont; CFuneralSheet's constructor gets &m_font); ExitInstance deletes the
                          //        GDI object
    // m_music: the sound slot the looping music plays in, so it can be stopped later.
    int m_music;          // +0xd0 the looping music's handle (SoundManager::Play: "kitf" from InitInstance and PlayMusic; -1: none)

    static const AFX_MSGMAP messageMap;                // 0x0040ebd8 (entries 0x0040ebe0)
};
VALIDATE_SIZE(CFuneralKitApp, 0xd4);
VALIDATE_OFFSET(CFuneralKitApp, m_sheet, 0xc4);
VALIDATE_OFFSET(CFuneralKitApp, m_font, 0xc8);
VALIDATE_OFFSET(CFuneralKitApp, m_music, 0xd0);
extern CFuneralKitApp theApp;  // 0x00411720
