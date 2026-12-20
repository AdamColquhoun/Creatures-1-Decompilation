// ---- Overview (plain English) ----
// The application object of the Science Kit, a small helper program that the
// Creatures game launches to let the player study a norn's biology: its
// chemistry, brain decisions and genes. Every MFC program has exactly one
// "app" object; this one starts OLE (the Windows mechanism the kit and the game
// use to talk to each other), creates the main window (a tabbed property sheet,
// CScienceSheet), plays the kit's background music, and cleans up at exit.
// Run by hand instead of by the game, it just registers itself with Windows and
// in the game's registry key (so the game lists it in its Kits menu) and quits.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") application object (reconstruction; members in src/sciencekitapp.cpp; invented class
// name CScienceKitApp, after Health Kit's CHealthKitApp / Owner's Kit's COwnersKitApp / Breeder's Kit's CBreedersKitApp). The CWinApp
// subclass theApp 0x00416848 (no DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is CWinApp::GetRuntimeClass). The same source
// as Health Kit's CHealthKitApp (ported from applets/healthkit src/healthkitapp.h, its FINAL version, read-only; re-keyed; byte check
// archive/match/verify_ported_g12_14.py -> archive/logs/verify-ported-g12-14.log): 6 of its 9 members identical to Health Kit's modulo
// addresses, PlayMusic except its sound id ("kits" instead of "kith"), RegisterTool except its strings / tool number (0x194 / 0x195, 4,
// "Science.OLE"), InitInstance except the caption string (0x183), the main window (new 0xa0a8 CScienceSheet, constructor 0x00408220)
// and the music ("kits"). InitInstance checks RunEmbedded / RunAutomated itself, creates the main window (a CScienceSheet property
// sheet, stored in m_sheet and m_pMainWnd) and starts the looping music "kits"; the music is replayed ("kits" again) / stopped by
// CScienceSheet's OnResume / OnPause overrides 0x00408870 / 0x00408880 (jmp PlayMusic / StopMusic); started by itself (not by
// Creatures.exe through OLE) it only registers the OLE server and the tool entry "Tool4" in Creatures' registry key and quits. The
// directory set-up is CPropSheet's (Init 0x0040b3d0 / GetMainDirectory 0x0040bb40, src/propsheet.cpp).
// 0xd4 bytes, vtable 0x00412d28 (40 slots: GetRuntimeClass MFC40 ordinal 3259 +0x00, the scalar deleting destructor 0x00409330 +0x04,
// GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the dword after the 40 slots, 0x00412dc8, starts the next table).
// The queue groups 1-3 prep (queue 1) created this file with m_sheet only (CToolOLE::Communicate 0x00409b10 reads it inline: MOV
// ECX,[EAX+0xc4] after AfxGetModuleState()->m_pCurrentWinApp; backup archive/backups/src.pre-g12prep/sciencekitapp.h); the App group
// (queue 12, queue groups 12-14 prep 2026-12-13) added the rest. Locked users: src/toolole.cpp, behavior-test/toolole/driver.cpp,
// refs/toolole/ref.cpp (m_sheet and sizeof only; m_sheet keeps its offset +0xc4 and its type).
// m_sheet: the app file stores it at 0x004092ce (the constructor) and 0x00409538 (InitInstance: the new main window).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPropSheet;  // src/propsheet.h (the main window is a CScienceSheet, src/sciencesheet.h, derived from it)

// The Science Kit's application object (one global instance, theApp).
class CScienceKitApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00409250

    CScienceKitApp();                                  // 0x00409260 (the destructor is implicit: scalar deleting destructor
                                                       // 0x00409330 with the inline ~CFont and CWinApp::~CWinApp ordinal 721)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x00409450
    virtual int ExitInstance();                        // vtable +0x6c, 0x004097f0

    void OnHelp();                                     // 0x004093b0 ON_COMMAND(ID_HELP): empty (hides CWinApp::OnHelp, F1 help off)
    void StopMusic();                                  // 0x00409610 (CScienceSheet::OnPause 0x00408880; invented name)
    void PlayMusic();                                  // 0x00409640 (CScienceSheet::OnResume 0x00408870; invented name) "kits"
    BOOL RegisterTool();                               // 0x00409670 "Tool4" = "Science.OLE|<string 0x194>|<string 0x195>|4"
    BOOL CreateAppFont();                              // 0x004097b0 m_font = MS Sans Serif 12 x 6 (invented name)

    CPropSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x004092ce); InitInstance stores the new CScienceSheet
                          // (new 0xa0a8, constructor 0x00408220) here and in m_pMainWnd (0x00409538 / 0x0040953e); ExitInstance
                          // destroys (vtable +0x5c) and deletes it
    CFont m_font;         // +0xc8 the sheet's font (CreateAppFont; CScienceSheet's constructor gets &m_font); ExitInstance deletes the
                          //        GDI object
    int m_music;          // +0xd0 the looping music's handle (SoundManager::Play: "kits" from InitInstance and PlayMusic; -1: none)

    static const AFX_MSGMAP messageMap;                // 0x00412cf0 (entries 0x00412cf8)
};
VALIDATE_SIZE(CScienceKitApp, 0xd4);
VALIDATE_OFFSET(CScienceKitApp, m_sheet, 0xc4);
VALIDATE_OFFSET(CScienceKitApp, m_font, 0xc8);
VALIDATE_OFFSET(CScienceKitApp, m_music, 0xd0);
extern CScienceKitApp theApp;  // 0x00416848
