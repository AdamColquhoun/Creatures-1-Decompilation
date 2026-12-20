// ---- Overview (plain English) ----
// Declaration of SFCApp, the application object of Creatures.exe (see sfcapp.cpp). It holds the
// player's settings, the table of game folders and the OLE server that lets the applet kits
// start and control the game. COleTemplateServer below is a stand-in declaration of the MFC class
// of that name, written out because the project does not use Microsoft's headers.
//
// Creatures.exe (Creatures 1) application object (reconstruction): SFCApp, the CWinApp of the game (theApp 0x0043def8,
// g_app 0x0043a138). It owns the registry settings read at start-up (speech sounds "Burble", "Privileges"), the
// directory table (8 kinds, machine and user values) and the OLE template server. Members are in src/sfcapp.cpp;
// the DECLARE_DYNCREATE / DECLARE_MESSAGE_MAP members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDocTemplate;

#pragma pack(push, 1)
enum OLE_APPTYPE { OAT_INPLACE_SERVER = 0, OAT_SERVER = 1, OAT_CONTAINER = 2, OAT_DISPATCH_OBJECT = 3 };  // afxdisp.h
// MFC's helper that connects a document template to a COM class factory, so an outside program
// (a kit) can ask COM for the game and get the running world.
class COleTemplateServer : public COleObjectFactory {  // afxdisp.h (0x50 bytes in MFC40)
public:
    CDocTemplate* m_pDocTemplate;  // +0x4c (MFC40 #411 stores 0 there)
    COleTemplateServer();                                                         // MFC40 ordinal 411
    void ConnectTemplate(REFCLSID clsid, CDocTemplate* pDocTemplate, BOOL bMultiInstance);  // MFC40 ordinal 1764
    void UpdateRegistry(int nAppType, LPCSTR* rglpszRegister = NULL, LPCSTR* rglpszOverwrite = NULL);  // MFC40 ordinal 5628
};

#pragma pack(pop)
#include "tipdlg.h"  // CTipDlg
#include "aboutdlg.h"  // CAboutDlg
#pragma pack(push, 1)


// The application: one instance (theApp), reached through g_app.
class SFCApp : public CWinApp {  // 0x924 bytes, vtable 0x004343d0, CRuntimeClass 0x0043a168 (schema 0xffff)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x0042ae80
    static const CRuntimeClass classSFCApp;          // 0x0043a168 (its _GetBaseClass, 0x0042aef0, returns RUNTIME_CLASS(CWinApp))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x0042af20

    BOOL m_speechSounds;          // +0xc4 registry "Burble": creatures' speech is played (Voice sounds); OnBurble toggles it
    int m_privileges;             // +0xc8 registry "Privileges" word: 2 (developer: File New instead of the world), 1, else 0
    CString m_directory;          // +0xcc the game directory (ends in a backslash)
    CString m_worldPath;          // +0xd0 the world file the document saves to
    COleTemplateServer m_server;  // +0xd4
    // Kinds used with GetPath / CopyPath: 0 main, 1 sound, 2 macro, 3 palette, 4 image, 5 genetics,
    // 6 body data, 7 programs. Each entry is a folder name ending in a backslash (or empty).
    char m_paths[8][0x80];        // +0x124 the directories (registry, machine): main, sound, macro, palette, image, genetics, body data, programs
    char m_userPaths[8][0x80];    // +0x524 the same names under the user key

    SFCApp();                                          // 0x0042af50 (the destructor is implicit: scalar deleting destructor 0x0042b100)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0042af40
    virtual BOOL InitInstance();                       // vtable +0x54, 0x0042b2d0
    virtual BOOL PreTranslateMessage(MSG* pMsg);       // vtable +0x5c, 0x0042bbe0
    virtual BOOL OnIdle(LONG lCount);                  // vtable +0x64, 0x0042bba0
    virtual int ExitInstance();                        // vtable +0x6c, 0x0042bd30
    virtual void OnFileOpen();                         // vtable +0xa0, 0x0042bd60 (new virtual; ID_FILE_OPEN through the vcall thunk 0x0042bf50)
    virtual void OnFileNew();                          // vtable +0xa4, 0x0042bd80 (new virtual; ID_FILE_NEW through the vcall thunk 0x0042bf60)

    void WriteUninstallString();                       // 0x0042b6d0
    char* GetPath(int kind, BOOL alt);                 // 0x0042b790 m_paths[kind] (alt: m_userPaths[kind])
    void CopyPath(int kind, char* buffer, BOOL alt);   // 0x0042b7c0 strcpy of the same
    void SetupDirectories(BOOL write);                 // 0x0042b840
    void OnAppAbout();                                 // 0x0042bad0 ID_APP_ABOUT
    void ShowTipAtStartup();                           // 0x0042bbf0
    void ShowTipOfTheDay();                            // 0x0042bc60 command 0x6b
    void OnBurble();                                   // 0x0042bcc0 command 0x8012
    void OnUpdateBurble(CCmdUI* pCmdUI);               // 0x0042bcf0
    void InitSound();                                  // 0x0042bdb0

    static const AFX_MSGMAP messageMap;                // 0x004342f8
};
#pragma pack(pop)
#ifdef _MSC_VER
VALIDATE_SIZE(SFCApp, 0x924);
VALIDATE_OFFSET(SFCApp, m_speechSounds, 0xc4);
VALIDATE_OFFSET(SFCApp, m_server, 0xd4);
VALIDATE_OFFSET(SFCApp, m_paths, 0x124);
#endif
extern SFCApp* g_app;          // 0x0043a138 (the constructor stores this)
extern SFCApp theApp;          // 0x0043def8
extern int g_idleAverage;      // 0x0043a180 the smoothed idle count (OnIdle; InfectRandomCreature infects more often below 100)
extern int g_lastIdleCount;    // 0x0043a184 the last positive idle count
