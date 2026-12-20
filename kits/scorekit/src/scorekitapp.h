// ---- Overview (plain English) ----
// Declares the Score Kit application object. Its InitInstance either (when started by hand) just
// registers the program as an OLE server and as kit "Tool8" in Creatures' registry key, or (when started
// by the game through OLE) opens the main window and starts the looping background music "kitp".
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) application object (reconstruction; members in src/scorekitapp.cpp;
// invented class name). The CWinApp subclass theApp 0x0040c660 (no DECLARE_DYNAMIC: no runtime class record; vtable slot 0 is
// CWinApp::GetRuntimeClass). The counterpart of Hatchery's CHatcheryApp (same AppWizard shape), but without a document template,
// a command-line object, a COleTemplateServer or an about box: InitInstance checks RunEmbedded / RunAutomated itself, creates the
// main window (a CScoreSheet property sheet, stored in m_sheet and m_pMainWnd) and starts the looping music "kitp"; the music is
// replayed / stopped by CScoreSheet's OnResume / OnPause overrides. Started by itself (not by Creatures.exe through OLE) it only
// registers the OLE server and the tool entry "Tool8" in Creatures' registry key and quits. The directory set-up of Hatchery's
// constructor is CPropSheet's (Init 0x00401af0 / GetMainDirectory 0x00402140).
// 0xd4 bytes, vtable 0x0040a918 (40 slots: GetRuntimeClass MFC40 Ordinal_3259 +0x00, the scalar deleting destructor 0x004049a0
// +0x04, GetMessageMap +0x30, InitInstance +0x54, ExitInstance +0x6c; the next dword, 0x0040a9b8, starts CFont's vtable).
// tick 4 created this file with m_sheet only (CToolOLE::Communicate reads it); tick 6 (app group) added the rest.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPropSheet;  // src/propsheet.h (the main window is a CScoreSheet, src/scoresheet.h, derived from it)

// The Score Kit application (one global object, theApp).
class CScoreKitApp : public CWinApp {
public:
    // DECLARE_MESSAGE_MAP first: GetMessageMap is the first virtual declared, so its definition owns the vtable
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004048c0

    CScoreKitApp();                                    // 0x004048d0 (the destructor is implicit: scalar deleting destructor
                                                       // 0x004049a0 with ~CFont 0x00404f50 and CWinApp::~CWinApp Ordinal_721)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x00404ac0
    virtual int ExitInstance();                        // vtable +0x6c, 0x00404e50

    void OnHelp();                                     // 0x00404a20 ON_COMMAND(ID_HELP): empty (hides CWinApp::OnHelp, F1 help off)
    BOOL RegisterTool();                               // 0x00404c80 "Tool8" = "Score.OLE|<string 0x6f>|<string 0x70>|8"
    BOOL CreateAppFont();                              // 0x00404db0 m_font = MS Sans Serif 12 x 6 (invented name)
    void StopMusic();                                  // 0x00404df0 (CScoreSheet::OnPause; invented name)
    void PlayMusic();                                  // 0x00404e20 (CScoreSheet::OnResume; invented name)

    CPropSheet* m_sheet;  // +0xc4 the main window: the constructor clears it (0x0040493e); InitInstance stores the new CScoreSheet
                          // (new 0xbf0, constructor 0x00402ff0) here and in m_pMainWnd (0x00404ba5 / 0x00404bab); ExitInstance
                          // destroys and deletes it
    CFont m_font;         // +0xc8 the sheet's font (CreateAppFont; CScoreSheet's constructor gets &m_font); ExitInstance deletes the
                          //        GDI object
    int m_music;          // +0xd0 the looping "kitp" sound's handle (SoundManager::Play; -1: none)

    static const AFX_MSGMAP messageMap;                // 0x0040a8e0 (entries 0x0040a8e8)
};
VALIDATE_SIZE(CScoreKitApp, 0xd4);
VALIDATE_OFFSET(CScoreKitApp, m_sheet, 0xc4);
VALIDATE_OFFSET(CScoreKitApp, m_font, 0xc8);
VALIDATE_OFFSET(CScoreKitApp, m_music, 0xd0);
extern CScoreKitApp theApp;  // 0x0040c660
