// ---- Overview (plain English) ----
// The application object of the Health Kit, one of the small "kit" programs that plug into Creatures 1.
// Creatures.exe starts the kit through OLE automation when the player picks it from the kit menu. This
// object then opens the kit's main window (a tabbed property sheet, CHealthSheet) and loops a short
// piece of background music ("kith"). Run by hand instead, it only registers itself in the registry
// so the game lists it in its kit menu, and quits.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") application object (reconstruction; members in src/healthkitapp.cpp; invented class
// name CHealthKitApp, after Owner's Kit's COwnersKitApp / Breeder's Kit's CBreedersKitApp). The CWinApp subclass theApp 0x00416848 (no
// DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is CWinApp::GetRuntimeClass). The same source as Owner's Kit's COwnersKitApp
// (ported from applets/ownerskit src/ownerskitapp.h, its FINAL version, read-only; re-keyed; byte check archive/match/verify_ported_g16_17.py
// -> archive/logs/verify-ported-g16-17.log): 6 of its 9 members identical to Owner's Kit's (= Breeder's Kit's) modulo addresses,
// PlayMusic except its sound id ("kith" instead of "kito"), RegisterTool except its strings / tool number (0x72 / 0x73, 3, "Health.OLE"),
// InitInstance except the caption string (0x6d), the main window (new 0x42e8 CHealthSheet, constructor 0x0040fe50) and the music
// ("kith"). InitInstance checks RunEmbedded / RunAutomated itself, creates the main window (a CHealthSheet property sheet, stored in
// m_sheet and m_pMainWnd) and starts the looping music "kith"; the music is replayed ("kith" again) / stopped by CHealthSheet's
// OnResume / OnPause overrides 0x00410400 / 0x00410410 (jmp PlayMusic / StopMusic); started by itself (not by Creatures.exe through
// OLE) it only registers the OLE server and the tool entry "Tool3" in Creatures' registry key and quits. The directory set-up is
// CPropSheet's (Init 0x004071f0 / GetMainDirectory 0x00407970, src/propsheet.cpp).
// 0xd4 bytes, vtable 0x00412910 (40 slots: GetRuntimeClass MFC40 ordinal 3259 +0x00, the scalar deleting destructor 0x00406780 +0x04,
// GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the next table, 0x004129b0, is the plain CFont vtable).
// The queue groups 1-2 prep (queue 1) created this file with m_sheet only (CToolOLE::Communicate 0x00408ba0 reads it inline: MOV
// ECX,[EAX+0xc4] after AfxGetModuleState()->m_pCurrentWinApp; backup archive/backups/src.pre-g16prep/healthkitapp.h); the App group
// (queue 16, queue groups 16-17 prep 2026-12-12) added the rest. Locked users: src/toolole.cpp, behavior-test/toolole/driver.cpp,
// refs/toolole/ref.cpp (m_sheet and sizeof only; m_sheet keeps its offset +0xc4 and its type).
// m_sheet: the app file stores it at 0x0040671e (the constructor) and 0x00406985 (InitInstance: the new main window).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPropSheet;  // src/propsheet.h (the main window is a CHealthSheet, src/healthsheet.h, derived from it)

// The program itself (MFC's CWinApp). Holds the main window, the dialog font and the music handle.
class CHealthKitApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004066a0

    CHealthKitApp();                                   // 0x004066b0 (the destructor is implicit: scalar deleting destructor
                                                       // 0x00406780 with ~CFont 0x00406d30 and CWinApp::~CWinApp ordinal 721)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x004068a0
    virtual int ExitInstance();                        // vtable +0x6c, 0x00406c30

    void OnHelp();                                     // 0x00406800 ON_COMMAND(ID_HELP): empty (hides CWinApp::OnHelp, F1 help off)
    void StopMusic();                                  // 0x00406a60 (CHealthSheet::OnPause 0x00410410; invented name)
    void PlayMusic();                                  // 0x00406a90 (CHealthSheet::OnResume 0x00410400; invented name) "kith"
    BOOL RegisterTool();                               // 0x00406ac0 "Tool3" = "Health.OLE|<string 0x72>|<string 0x73>|3"
    BOOL CreateAppFont();                              // 0x00406bf0 m_font = MS Sans Serif 12 x 6 (invented name)

    CPropSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x0040671e); InitInstance stores the new CHealthSheet
                          // (new 0x42e8, constructor 0x0040fe50) here and in m_pMainWnd (0x00406985 / 0x0040698b); ExitInstance
                          // destroys (vtable +0x5c) and deletes it
    CFont m_font;         // +0xc8 the sheet's font (CreateAppFont; CHealthSheet's constructor gets &m_font); ExitInstance deletes the
                          //        GDI object
    int m_music;          // +0xd0 the looping music's handle (SoundManager::Play: "kith" from InitInstance and PlayMusic; -1: none)

    static const AFX_MSGMAP messageMap;                // 0x004128d8 (entries 0x004128e0)
};
VALIDATE_SIZE(CHealthKitApp, 0xd4);
VALIDATE_OFFSET(CHealthKitApp, m_sheet, 0xc4);
VALIDATE_OFFSET(CHealthKitApp, m_font, 0xc8);
VALIDATE_OFFSET(CHealthKitApp, m_music, 0xd0);
extern CHealthKitApp theApp;  // 0x00416848
