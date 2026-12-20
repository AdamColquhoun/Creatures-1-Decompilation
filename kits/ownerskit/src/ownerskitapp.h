// ---- Overview (plain English) ----
// The Owner's Kit's application object (one global instance, theApp). When the game launches the kit
// through OLE it creates the main window (COwnerSheet) and starts the background music. When the kit
// is started by hand instead (double-clicked), it just registers itself with Windows and with the
// game (so it appears in the game's list of kits) and exits at once.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") application object (reconstruction; members in src/ownerskitapp.cpp; invented class
// name COwnersKitApp, after Breeder's Kit's CBreedersKitApp / Funeral Kit's CFuneralKitApp). The CWinApp subclass theApp 0x00412848 (no
// DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is CWinApp::GetRuntimeClass). The same source as Breeder's Kit's
// CBreedersKitApp (ported from applets/breederskit src/breederskitapp.h, its FINAL version, read-only; re-keyed; byte check
// archive/match/verify_ported_g13.py): 6 of its 9 members identical to Breeder's Kit's (= Funeral Kit's) modulo addresses, PlayMusic
// except its sound id ("kito" instead of "kitb"), RegisterTool except its strings / tool number (0x76 / 0x77, 2, "Owner.OLE"),
// InitInstance except the caption string (0x70), the main window (new 0xb74 COwnerSheet, constructor 0x00401090) and the music
// ("kito"). InitInstance checks RunEmbedded / RunAutomated itself, creates the main window (a COwnerSheet property sheet, stored in
// m_sheet and m_pMainWnd) and starts the looping music "kito"; the music is replayed ("kito" again) / stopped by COwnerSheet's
// OnResume / OnPause overrides 0x004020d0 / 0x004020e0 (jmp PlayMusic / StopMusic); started by itself (not by Creatures.exe through
// OLE) it only registers the OLE server and the tool entry "Tool2" in Creatures' registry key and quits. The directory set-up is
// CPropSheet's (Init 0x00405cc0 / GetMainDirectory 0x00406300, src/propsheet.cpp).
// 0xd4 bytes, vtable 0x0040f150 (40 slots: GetRuntimeClass MFC40 ordinal 3259 +0x00, the scalar deleting destructor 0x00409fb0 +0x04,
// GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the next dwords, 0x0040f1f0, are CDIBStatic's message map).
// Tick 1-2 (queue 1) created this file with m_sheet only (CToolOLE::Communicate 0x00405140 reads it inline: MOV ECX,[EAX+0xc4] after
// AfxGetModuleState()->m_pCurrentWinApp; backup archive/backups/ownerskitapp.h.pre-g13); the app group (queue 13, tick 13 prep) added
// the rest. Locked users: src/toolole.cpp, behavior-test/toolole/driver.cpp, refs/toolole/ref.cpp (m_sheet and sizeof only; m_sheet
// keeps its offset +0xc4 and its type).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPropSheet;  // src/propsheet.h (the main window is a COwnerSheet, src/ownersheet.h, derived from it)

// The application object; see the overview above.
class COwnersKitApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00409ed0

    COwnersKitApp();                                   // 0x00409ee0 (the destructor is implicit: scalar deleting destructor
                                                       // 0x00409fb0 with ~CFont 0x004075e0 and CWinApp::~CWinApp ordinal 721)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x0040a0d0
    virtual int ExitInstance();                        // vtable +0x6c, 0x0040a460

    void OnHelp();                                     // 0x0040a030 ON_COMMAND(ID_HELP): empty (hides CWinApp::OnHelp, F1 help off)
    void StopMusic();                                  // 0x0040a290 (COwnerSheet::OnPause 0x004020e0; invented name)
    void PlayMusic();                                  // 0x0040a2c0 (COwnerSheet::OnResume 0x004020d0; invented name) "kito"
    BOOL RegisterTool();                               // 0x0040a2f0 "Tool2" = "Owner.OLE|<string 0x76>|<string 0x77>|2"
    BOOL CreateAppFont();                              // 0x0040a420 m_font = MS Sans Serif 12 x 6 (invented name)

    CPropSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x00409f4e); InitInstance stores the new COwnerSheet
                          // (new 0xb74, constructor 0x00401090) here and in m_pMainWnd (0x0040a1b5 / 0x0040a1bb); ExitInstance
                          // destroys (vtable +0x5c) and deletes it
    CFont m_font;         // +0xc8 the sheet's font (CreateAppFont; COwnerSheet's constructor gets &m_font); ExitInstance deletes the
                          //        GDI object
    int m_music;          // +0xd0 the looping music's handle (SoundManager::Play: "kito" from InitInstance and PlayMusic; -1: none)

    static const AFX_MSGMAP messageMap;                // 0x0040f118 (entries 0x0040f120)
};
VALIDATE_SIZE(COwnersKitApp, 0xd4);
VALIDATE_OFFSET(COwnersKitApp, m_sheet, 0xc4);
VALIDATE_OFFSET(COwnersKitApp, m_font, 0xc8);
VALIDATE_OFFSET(COwnersKitApp, m_music, 0xd0);
extern COwnersKitApp theApp;  // 0x00412848
