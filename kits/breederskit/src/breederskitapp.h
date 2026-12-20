// ---- Overview (plain English) ----
// The application object of Breeder's Kit, the Creatures 1 add-on program for watching and steering norn
// breeding. Every MFC program has exactly one of these (theApp); Windows starts here. When the game launches
// the kit through OLE, InitInstance opens the main window (a tabbed property sheet, CSexSheet) and starts
// the kit's background music. When the player double-clicks the exe directly, it just records itself in
// the game's registry key as "Tool5" (so the game's Tools menu can list it) and quits.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") application object (reconstruction; members in src/breederskitapp.cpp; invented
// class name CBreedersKitApp). The CWinApp subclass theApp 0x00412770 (no DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is
// CWinApp::GetRuntimeClass). The same source as Funeral Kit's CFuneralKitApp / Score Kit's CScoreKitApp (ported from applets/funeralkit
// src/funeralkitapp.h, re-keyed; byte check archive/match/verify_app_g12.py): 6 of its 9 members identical to Funeral Kit's modulo
// addresses, PlayMusic except its sound id ("kitb" instead of "kitf"), RegisterTool except its strings / tool number (0x74 / 0x75, 5,
// "Sex.OLE"), InitInstance = Score Kit's shape (m_sheet and m_pMainWnd stored right after the new, before the NULL test; Funeral Kit
// clears m_pMainWnd first and sets it only after the sheet was created) with Breeder's Kit's caption (string 0x6e), main window and
// music. InitInstance checks RunEmbedded / RunAutomated itself, creates the main window (a CSexSheet property sheet, stored in m_sheet
// and m_pMainWnd) and starts the looping music "kitb"; the music is replayed ("kitb" again) / stopped by CSexSheet's OnResume /
// OnPause overrides 0x0040b1f0 / 0x0040b200. Started by itself (not by Creatures.exe through OLE) it only registers the OLE server and
// the tool entry "Tool5" in Creatures' registry key and quits. The directory set-up is CPropSheet's (Init 0x00405e40 /
// GetMainDirectory 0x00406480, src/propsheet.cpp).
// 0xd4 bytes, vtable 0x0040f780 (40 slots: GetRuntimeClass MFC40 ordinal 3259 +0x00, the scalar deleting destructor 0x004054f0
// +0x04, GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the next dword, 0x0040f820, starts CFont's vtable).
// Tick 1-2 (queue 1) created this file with m_sheet only (CToolOLE::Communicate reads it; backup archive/backups/breederskitapp.h.pre-g12);
// the app group (queue 12) added the rest.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPropSheet;  // src/propsheet.h (the main window is a CSexSheet, src/sexsheet.h, derived from it)

// The Breeder's Kit program itself: owns the main window, its font and the looping music.
class CBreedersKitApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    // (MFC plumbing: returns the table that routes Windows commands to the methods below.)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00405410

    // Sets "no window yet" and "no music playing".
    CBreedersKitApp();                                 // 0x00405420 (the destructor is implicit: scalar deleting destructor
                                                       // 0x004054f0 with ~CFont 0x00405aa0 and CWinApp::~CWinApp ordinal 721)
    // Program start-up: opens the window and starts music (see breederskitapp.cpp).
    virtual BOOL InitInstance();                       // vtable +0x54, 0x00405610
    // Program shut-down: stops music, frees the sound system, font and window.
    virtual int ExitInstance();                        // vtable +0x6c, 0x004059a0

    // F1 does nothing in this kit.
    void OnHelp();                                     // 0x00405570 ON_COMMAND(ID_HELP): empty (hides CWinApp::OnHelp, F1 help off)
    // Music on/off, used when the game is paused or resumed.
    void StopMusic();                                  // 0x004057d0 (CSexSheet::OnPause 0x0040b200; invented name)
    void PlayMusic();                                  // 0x00405800 (CSexSheet::OnResume 0x0040b1f0; invented name) "kitb"
    // Writes the kit's entry into the game's registry key so the game knows the kit exists.
    BOOL RegisterTool();                               // 0x00405830 "Tool5" = "Sex.OLE|<string 0x74>|<string 0x75>|5"
    // Makes the small "MS Sans Serif" font used by all the pages.
    BOOL CreateAppFont();                              // 0x00405960 m_font = MS Sans Serif 12 x 6 (invented name)

    // m_sheet: the main window (the tabbed sheet); also how OLE calls from the game reach the pages.
    CPropSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x0040548e); InitInstance stores the new CSexSheet
                          // (new 0x35ac, constructor 0x0040ac60) here and in m_pMainWnd (0x004056f5 / 0x004056fb); ExitInstance
                          // destroys (vtable +0x5c) and deletes it
    // m_font: the font shared by every page of the sheet.
    CFont m_font;         // +0xc8 the sheet's font (CreateAppFont; CSexSheet's constructor gets &m_font); ExitInstance deletes the
                          //        GDI object
    // m_music: handle of the looping background tune, or -1 when nothing is playing.
    int m_music;          // +0xd0 the looping music's handle (SoundManager::Play: "kitb" from InitInstance and PlayMusic; -1: none)

    static const AFX_MSGMAP messageMap;                // 0x0040f748 (entries 0x0040f750)
};
VALIDATE_SIZE(CBreedersKitApp, 0xd4);
VALIDATE_OFFSET(CBreedersKitApp, m_sheet, 0xc4);
VALIDATE_OFFSET(CBreedersKitApp, m_font, 0xc8);
VALIDATE_OFFSET(CBreedersKitApp, m_music, 0xd0);
extern CBreedersKitApp theApp;  // 0x00412770
