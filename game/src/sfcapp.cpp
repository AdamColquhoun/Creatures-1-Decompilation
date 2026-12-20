// ---- Overview (plain English) ----
// SFCApp is the program itself (MFC's CWinApp): the single object created when Creatures.exe starts.
// It reads the user's settings from the registry (speech sounds on/off, the hidden "Privileges"
// developer switch, the voice set), finds the game folders, creates the document template that
// ties the world (SFCDoc), the main window (CMainFrame) and the view (SFCView) together, and
// registers the game as an OLE automation server so the applet kits can control it.
// Note the unusual start-up: run on its own, Creatures.exe only writes its registry entries and
// quits. It actually runs the world only when started through OLE (by the launcher / a kit).
// The world timer itself (StartWorldTimer / StopWorldTimer, a 90 ms Windows timer) is in keyboard.cpp;
// here it is only paused around the File New / File Open dialogs.
//
// Creatures.exe (Creatures 1) application object (reconstruction). Class declaration: src/sfcapp.h.
// IMPLEMENT_DYNCREATE(SFCApp, CWinApp) and its message map expanded (MFC 4.0, _AFXDLL). Compiler-generated, not
// reconstructed as source: the AFX_CLASSINIT 0x0042af00 / 0x0042af10, theApp's static constructor / atexit destructor
// 0x0042b210-0x0042b2bf (compiler-generated, incl. 0x0042b240), the scalar deleting destructor 0x0042b100 (and the
// compiler-generated inline member destructor 0x0042b1c0), the
// implicit ~CAboutDlg 0x0042bb30, the vcall thunks 0x0042bf50 / 0x0042bf60, the ILT jump 0x0042bda0 and the EH funclets.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "sfcapp.h"
#include "display.h"
#include "registry.h"
#include "soundmanager.h"
#include "sfcdoc.h"

// RE_CLASS(SFCApp)
// RE_HOOK(CreateObject, 0x0042ae80)
// RE_HOOK(GetRuntimeClass, 0x0042af20)
// RE_HOOK(GetMessageMap, 0x0042af40)
// RE_HOOK(GetPath, 0x0042b790)
// RE_HOOK(CopyPath, 0x0042b7c0)
// RE_HOOK(OnAppAbout, 0x0042bad0)
// RE_HOOK(OnIdle, 0x0042bba0)
// RE_HOOK(PreTranslateMessage, 0x0042bbe0)
// RE_HOOK(ShowTipAtStartup, 0x0042bbf0)
// RE_HOOK(ShowTipOfTheDay, 0x0042bc60)
// RE_HOOK(OnBurble, 0x0042bcc0)
// RE_HOOK(OnUpdateBurble, 0x0042bcf0)
// RE_HOOK(ExitInstance, 0x0042bd30)
// RE_HOOK(OnFileOpen, 0x0042bd60)
// RE_HOOK(OnFileNew, 0x0042bd80)
// RE_HOOK(SFCApp, 0x0042af50)
// RE_HOOK(WriteUninstallString, 0x0042b6d0)
// RE_HOOK(SetupDirectories, 0x0042b840)
// RE_HOOK(InitSound, 0x0042bdb0)
// RE_HOOK(InitInstance, 0x0042b2d0)

// The global pointer to the one application object (set by the constructor).
SFCApp* g_app;            // 0x0043a138
#ifdef _MSC_VER  // data audit D05: defined for the MSVC build (the gate's drivers define their own). Creatures.exe
// constructs g_registry from this unit's initialiser 0x0042ae30 (`push 0x438c1c; push 0x438c10; push 0x438bf8;
// mov ecx, 0x43def0; call CRegistry::CRegistry`, atexit 0x0042ae70 ~CRegistry), before SFCApp's AFX_CLASSINIT
// 0x0042af00 and theApp's constructor 0x0042b210 (initialiser table entries 87, 88, 89)
char g_versionMajor[] = "1.0";  // 0x00438c1c (after the literals "Gameware Development" 0x00438bf8, "Creatures 1" 0x00438c10)
CRegistry g_registry("Gameware Development", "Creatures 1", g_versionMajor);  // 0x0043def0
#endif
// A rough measure of spare CPU time, worked out in OnIdle and used by the bacteria code (fewer
// infections are attempted when the machine is busy) and reported to the kits over DDE.
int g_idleAverage;        // 0x0043a180
int g_lastIdleCount;      // 0x0043a184

// MFC run-time class plumbing: tells MFC that SFCApp derives from CWinApp.
static CRuntimeClass* __stdcall SFCApp_GetBaseClass()  // 0x0042aef0
{
    return RUNTIME_CLASS(CWinApp);
}

const CRuntimeClass SFCApp::classSFCApp = {"SFCApp", sizeof(SFCApp), 0xFFFF, &SFCApp::CreateObject, &SFCApp_GetBaseClass, NULL};
// data audit D07: MFC 4.0 (_AFXDLL) registers DYNCREATE classes too: initialiser 0x0042af00 `push 0x43a168; mov ecx,
// 0x43dee8; call AFX_CLASSINIT::AFX_CLASSINIT (MFC40 #265)`, before theApp's constructor (moved here from the top)
static const AFX_CLASSINIT _init_SFCApp(RUNTIME_CLASS(SFCApp));
SFCApp theApp;            // 0x0043def8 (initialiser 0x0042b210, atexit 0x0042b240)

// MFC message-map plumbing: menu commands the application handles itself (tips, About, speech
// sounds, File New / Open).
static const AFX_MSGMAP* __stdcall SFCApp_GetBaseMessageMap()  // 0x0042af30
{
    return &CWinApp::messageMap;
}

// 0x00434300
static const AFX_MSGMAP_ENTRY SFCApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, 0x6b, 0x6b, AfxSig_vv, (AFX_PMSG)&SFCApp::ShowTipOfTheDay},
    {WM_COMMAND, CN_COMMAND, ID_APP_ABOUT, ID_APP_ABOUT, AfxSig_vv, (AFX_PMSG)&SFCApp::OnAppAbout},
    {WM_COMMAND, CN_COMMAND, 0x8012, 0x8012, AfxSig_vv, (AFX_PMSG)&SFCApp::OnBurble},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 0x8012, 0x8012, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&SFCApp::OnUpdateBurble},
    // REVIEW-QUIRK R-GD-20: the Tip of the Day command (0x6b) is listed twice; MFC uses the first
    // matching row, so the second is never reached.
    {WM_COMMAND, CN_COMMAND, 0x6b, 0x6b, AfxSig_vv, (AFX_PMSG)&SFCApp::ShowTipOfTheDay},
    {WM_COMMAND, CN_COMMAND, ID_FILE_NEW, ID_FILE_NEW, AfxSig_vv, (AFX_PMSG)&SFCApp::OnFileNew},
    {WM_COMMAND, CN_COMMAND, ID_FILE_OPEN, ID_FILE_OPEN, AfxSig_vv, (AFX_PMSG)&SFCApp::OnFileOpen},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP SFCApp::messageMap = {&SFCApp_GetBaseMessageMap, SFCApp_messageEntries};

// Factory used by MFC to create an SFCApp by class name.
// 0x0042ae80
CObject* __stdcall SFCApp::CreateObject()
{
    return new SFCApp;
}

// Returns SFCApp's run-time class description.
// 0x0042af20
CRuntimeClass* SFCApp::GetRuntimeClass() const
{
    return (CRuntimeClass*)&SFCApp::classSFCApp;
}

// Returns SFCApp's command table.
// 0x0042af40
const AFX_MSGMAP* SFCApp::GetMessageMap() const
{
    return &SFCApp::messageMap;
}

// Constructor (runs before WinMain): reads the speech-sounds setting and the hidden "Privileges"
// registry value. The two magic words are stored scrambled so they don't show up in the binary:
// "doctor" gives developer mode (2: File New on start, no auto-save, single-stepping, ...) and
// "skirty" gives level 1. Anything else (default "User") is an ordinary player (0).
// 0x0042af50
SFCApp::SFCApp()
{
    char encoded[2][13] = { "rxovtbcdotdo", "yitkrjigkcsf" };
    char words[2][7];
    char privileges[32];
    int i;
    int j;

    // Unscramble: each word is every second character of its string, read backwards from index 10
    // ("rxovtbcdotdo" -> d,o,c,t,o,r).
    i = 0;
    do {
        j = 0;
        do {
            words[i][j] = encoded[i][10 - 2 * j];
            j++;
        } while (j < 6);
        words[i][6] = '\0';
        i++;
    } while (i < 2);

    g_app = this;
    g_registry.GetInt(FALSE, "Burble", &m_speechSounds, TRUE);
    g_registry.GetString(FALSE, "Privileges", privileges, 0x1d, "User");
    m_privileges = _strcmpi(privileges, words[0]) == 0 ? 2 : 0;
    if (_strcmpi(privileges, words[1]) == 0) {
        m_privileges = 1;
    }
}

// 0x004343c0 the OLE server's class ID {380459A0-3587-11CF-94B8-444553540000}
static const CLSID clsid = {0x380459a0, 0x3587, 0x11cf, {0x94, 0xb8, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

// Start-up. Works out the game folder (My Documents\creatures\Creatures 1\), starts OLE, creates
// the document template, reads the directory table and the uninstall entry, then:
//  - when started through OLE (automation / embedding): opens world.sfc (or a new world for
//    developers), shows the window, starts the sound and shows a tip;
//  - when started directly: registers the OLE server and version / patch information and returns
//    FALSE, which makes the program exit at once.
// 0x0042b2d0
BOOL SFCApp::InitInstance()
{
    // the game directory: "creatures\Creatures 1\" in the user's documents folder
    char personal[MAX_PATH];
    CString shellFolders("Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders\\");
    HKEY key;
    if (RegOpenKeyEx(HKEY_CURRENT_USER, shellFolders, 0, KEY_READ, &key) == ERROR_SUCCESS) {
        DWORD type;
        DWORD size = MAX_PATH;
        RegQueryValueEx(key, "Personal", NULL, &type, (BYTE*)personal, &size);
        RegCloseKey(key);
        strcat(personal, "\\");
    }
    // REVIEW-BUG R-GD-21: "personal" is only filled in if the registry key opens and the value is
    // read. If either fails, the uninitialised stack buffer is used as the folder name. strcat
    // also has no room check if the value is MAX_PATH long.
    m_directory = personal;
    m_directory += "creatures\\Creatures 1\\";
    m_worldPath = m_directory + "world.sfc";

    // Initialize OLE libraries
    if (!AfxOleInit()) {
        AfxMessageBox(100, 0, (UINT)-1);  // IDP_OLE_INIT_FAILED
        return FALSE;
    }
    Enable3dControls();
    LoadStdProfileSettings(0);  // no MRU list

    // the document template: SFCDoc in a CMainFrame with a SFCView (IDR_MAINFRAME 0x80)
    CSingleDocTemplate* pDocTemplate = new CSingleDocTemplate(0x80, RUNTIME_CLASS(SFCDoc), RUNTIME_CLASS(CMainFrame), RUNTIME_CLASS(SFCView));
    AddDocTemplate(pDocTemplate);
    m_server.ConnectTemplate(clsid, pDocTemplate, TRUE);

    SetupDirectories(FALSE);
    WriteUninstallString();
    // There is no main window yet: it is created when the document is opened below.
    m_pMainWnd = NULL;

    CCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);
    if (cmdInfo.m_bRunEmbedded || cmdInfo.m_bRunAutomated) {
        // started by OLE: the world opens in the server
        // Make the class factories visible to COM so the kit that started us can connect.
        COleTemplateServer::RegisterAll();
        // (m_pMainWnd was set to NULL just above and nothing in between creates a window, so this
        // early return looks unreachable.)
        if (m_pMainWnd != NULL)
            return TRUE;
        if (m_privileges == 2) {
            OnFileNew();
        } else if (!OpenDocumentFile(m_worldPath)) {
            return FALSE;
        }
        m_nCmdShow = SW_SHOWNORMAL;
        m_pMainWnd->DragAcceptFiles(TRUE);
        if (g_soundManager == NULL)
            InitSound();
        ShowTipAtStartup();
        return TRUE;
    }

    // started by itself: register the server and the patch information, then quit
    m_server.UpdateRegistry(OAT_DISPATCH_OBJECT);
    COleObjectFactory::UpdateRegistryAll(TRUE);
    // Extra registry entries read by Gameware's patch / update tools.
    CRegistry patch("Gameware Development", "Creatures 1", "Patch");
    patch.SetString(TRUE, "P&G", "The App you've been waiting for!");
    char buildId[11];
    sprintf(buildId, "%s.%s", "1.0", "4");  // version, build
    patch.SetString(TRUE, "Build ID", buildId);
    // Remove the CD's auto-run marker key, if present.
    CString autoRun("Software\\");
    autoRun += "Gameware Development";
    autoRun += "\\CreaturesAutoRun";
    RegDeleteKey(HKEY_LOCAL_MACHINE, autoRun);
    patch.SetString(TRUE, "Build type", "Release");
    return FALSE;
}

// Writes "<install folder>\Remove.exe" as the uninstaller path in Windows' Add/Remove Programs
// entry, if that entry exists. (The string handling is strcat / strlen expanded inline.)
// 0x0042b6d0
void SFCApp::WriteUninstallString()
{
    char path[0x100];
    HKEY key;
    UINT count;
    UINT n;
    int remaining;
    const char* scan;
    const char* from;
    char* cursor;
    char* dest;
    char ch;
    LONG status;

    // REVIEW-QUIRK R-GD-22: no room check: a Main Directory value close to 256 characters plus
    // "\Remove.exe" would overflow path. Also, if the stored folder already ends in a backslash
    // the result contains a double backslash.
    g_registry.GetString(TRUE, "Main Directory", path, 0x100, "");

    count = 0xffffffff;
    scan = "\\Remove.exe";
    do {
        from = scan;
        if (count == 0) {
            break;
        }
        count = count - 1;
        from = scan + 1;
        ch = *scan;
        scan = from;
    } while (ch != '\0');
    count = ~count;

    remaining = -1;
    cursor = path;
    do {
        dest = cursor;
        if (remaining == 0) {
            break;
        }
        remaining = remaining - 1;
        dest = cursor + 1;
        ch = *cursor;
        cursor = dest;
    } while (ch != '\0');

    from = from - count;
    dest = dest - 1;
    for (n = count >> 2; n != 0; n = n - 1) {
        *(DWORD*)dest = *(const DWORD*)from;
        from = from + 4;
        dest = dest + 4;
    }
    for (n = count & 3; n != 0; n = n - 1) {
        *dest = *from;
        from = from + 1;
        dest = dest + 1;
    }

    status = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
                          "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\CreaturesDeinstKey",
                          0, KEY_WRITE, &key);
    if (status == ERROR_SUCCESS) {
        count = 0xffffffff;
        cursor = path;
        do {
            if (count == 0) {
                break;
            }
            count = count - 1;
            ch = *cursor;
            cursor = cursor + 1;
        } while (ch != '\0');
        // ~count is the string length plus 1, so the terminating zero is stored too (as REG_SZ wants).
        RegSetValueEx(key, "UninstallString", 0, REG_SZ, (const BYTE*)path, ~count);
        RegCloseKey(key);
    }
}

// Returns one of the 8 game folders (see SFCApp.h): the machine-wide value, or the per-user one.
// 0x0042b790
char* SFCApp::GetPath(int kind, BOOL alt)
{
    if (alt == 0) {
        return m_paths[kind];
    }
    return m_userPaths[kind];
}

// Copies one of the 8 game folders into buffer (strcpy written out inline). The caller must
// provide at least 128 bytes.
// 0x0042b7c0
void SFCApp::CopyPath(int kind, char* buffer, BOOL alt)
{
    UINT count;
    UINT n;
    const char* scan;
    const char* from;
    char ch;

    if (alt == 0) {
        count = 0xffffffff;
        scan = m_paths[kind];
        do {
            if (count == 0) {
                break;
            }
            count = count - 1;
            ch = *scan;
            scan = scan + 1;
        } while (ch != '\0');
        count = ~count;
        from = scan - count;
        for (n = count >> 2; n != 0; n = n - 1) {
            *(DWORD*)buffer = *(const DWORD*)from;
            from = from + 4;
            buffer = buffer + 4;
        }
        for (n = count & 3; n != 0; n = n - 1) {
            *buffer = *from;
            from = from + 1;
            buffer = buffer + 1;
        }
        return;
    }
    count = 0xffffffff;
    scan = m_userPaths[kind];
    do {
        if (count == 0) {
            break;
        }
        count = count - 1;
        ch = *scan;
        scan = scan + 1;
    } while (ch != '\0');
    count = ~count;
    from = scan - count;
    for (n = count >> 2; n != 0; n = n - 1) {
        *(DWORD*)buffer = *(const DWORD*)from;
        from = from + 4;
        buffer = buffer + 4;
    }
    for (n = count & 3; n != 0; n = n - 1) {
        *buffer = *from;
        from = from + 1;
        buffer = buffer + 1;
    }
    return;
}

// Reads the 8 game folders (main, sounds, macros, palettes, images, genetics, body data, programs)
// from both the machine and the user registry keys, and makes the main folder the current
// directory. With write = TRUE it would first write default values to the registry.
// 0x0042b840
void SFCApp::SetupDirectories(BOOL write)
{
    const char* keys[8] = {"Main Directory", "Sound Directory", "Macro Directory", "Palette Directory",
                           "Image Directory", "Genetics Directory", "Body Data", "Programs"};
    for (int i = 0; i < 8; i++) {
        memset(m_paths[i], 0, sizeof m_paths[i]);
        memset(m_userPaths[i], 0, sizeof m_userPaths[i]);
    }
    // REVIEW-QUIRK R-GD-23: the only call passes FALSE, so this "write defaults" branch is dead code.
    // It would also be fragile: strcpy into 128 bytes with no length check, it cuts at the FIRST '.'
    // of the help-file path (a folder name containing a dot gives the wrong folder), and the
    // backwards loop has no lower limit if there is no backslash before the dot.
    if (write) {
        // the main directory is the help file's directory: cut its path at the first '.' back to a backslash
        char main[0x80] = "";
        strcpy(main, m_pszHelpFilePath);
        char* p = strchr(main, '.');
        if (p != NULL)
            while (*p != '\\')
                *p-- = '\0';
        const char* values[8] = {main, "Sounds\\", "Macros\\", "Palettes\\", "Images\\", "Genetics\\", "Body data\\", ""};
        for (int i = 0; i < 8; i++)
            g_registry.SetString(TRUE, keys[i], values[i]);
    }
    char (*path)[0x80] = m_paths;
    for (const char** key = keys; key < keys + 8; key++, path++) {
        char machine[0x80];
        char user[0x80];
        g_registry.GetString(TRUE, *key, machine, 0x80, "");
        g_registry.GetString(FALSE, *key, user, 0x80, "");
        // Only the first key (the main directory) is checked: if it can't be made the current
        // directory the player is warned and the current directory is kept.
        if (key == keys && !SetCurrentDirectory(machine)) {
            CString text;
            text.LoadString(0xef32);  // the main directory is not in the directory list: the current one is used
            AfxMessageBox(text, 0, 0);
        }
        strcpy(path[0], machine);
        // path[8] is 8 rows of 128 bytes further on, i.e. the same row of m_userPaths.
        strcpy(path[8], user);  // m_userPaths
    }
}

// Help / About: shows the About box.
// 0x0042bad0
void SFCApp::OnAppAbout()
{
    CAboutDlg aboutDlg;
    aboutDlg.DoModal();
}

// Called by MFC whenever there are no Windows messages to handle. lCount counts the idle calls
// since the last message; the last count before a message arrives becomes g_lastIdleCount, and
// g_idleAverage keeps a running average (new = (last + 4 * old) / 5). A high value means a fast,
// idle machine.
// 0x0042bba0
BOOL SFCApp::OnIdle(LONG lCount)
{
    if (lCount > 0) {
        g_lastIdleCount = lCount;
    } else {
        g_idleAverage = (g_lastIdleCount + g_idleAverage * 4) / 5;
    }
    CWinApp::OnIdle(lCount);
    // REVIEW-QUIRK R-GD-24: returning TRUE always asks MFC for more idle time, so the program never
    // sleeps while waiting for messages and keeps one CPU core busy. This is what makes the idle
    // count a measure of spare speed, but it also burns CPU (and battery) all the time.
    return TRUE;
}

// No special message filtering; passes straight to MFC.
// 0x0042bbe0
BOOL SFCApp::PreTranslateMessage(MSG* pMsg)
{
    return CWinApp::PreTranslateMessage(pMsg);
}

// Shows the Tip of the Day dialog at start-up, if the player has not switched it off.
// 0x0042bbf0
void SFCApp::ShowTipAtStartup()
{
    CTipDlg dlg(NULL);
    if (dlg.m_bStartup) {
        dlg.DoModal();
    }
}

// Help / Tip of the Day: always shows the dialog.
// 0x0042bc60
void SFCApp::ShowTipOfTheDay()
{
    CTipDlg dlg;
    dlg.DoModal();
}

// Toggles whether creatures' speech is played aloud, and remembers the choice in the registry.
// 0x0042bcc0
void SFCApp::OnBurble()
{
    m_speechSounds = !m_speechSounds;
    g_registry.SetInt(FALSE, "Burble", m_speechSounds);
}

// Ticks the speech-sounds menu item; greys it out while the world is paused.
// 0x0042bcf0
void SFCApp::OnUpdateBurble(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_speechSounds != 0);
    pCmdUI->Enable(g_0043a15c == 0);
}

// On exit: deletes the sound manager (stops all sound) before MFC's own clean-up.
// 0x0042bd30
int SFCApp::ExitInstance()
{
    if (g_soundManager != NULL) {
        delete g_soundManager;
        g_soundManager = NULL;
    }
    return CWinApp::ExitInstance();
}

// File / Open: the world timer is stopped while the file dialog and the load run.
// QUIRK-8 (xpvalidate NOTES-data.md): the timer is restarted unconditionally (and OnOpenDocument restarts it
// too), so a world that was paused before File > Open runs afterwards while the toolbar still shows Pause;
// a second Pause does nothing until Play is pressed.
// 0x0042bd60
void SFCApp::OnFileOpen()
{
    StopWorldTimer();
    CWinApp::OnFileOpen();
    StartWorldTimer();
}

// File / New: the same, around creating a new world.
// 0x0042bd80
void SFCApp::OnFileNew()
{
    StopWorldTimer();
    CWinApp::OnFileNew();
    StartWorldTimer();
}

// Creates the sound manager (with a 512 KB sample cache) and picks the creatures' voice set from the
// hidden registry value "Sonic": "barney", "bibble" or "nilnil" select alternative voice files
// (named by the four-character codes below); otherwise the default voice is used.
// 0x0042bdb0
void SFCApp::InitSound()
{
    // the three voice words, stored in the binary as every second character backwards
    char encoded[3][13] = {"YjEINxR4Asba", "EnLhBRBdISbe", "LsIbNeLdICny"};
    char words[3][7];
    for (int i = 0; i < 3; i++) {
        // (MSVC's loop runs j up to 6 and reads encoded[i][-2], which the terminator below overwrites)
        for (int j = 0; j < 6; j++)
            words[i][j] = encoded[i][10 - 2 * j];
        words[i][6] = '\0';
    }
    g_soundManager = new SoundManager;
    g_soundManager->SetCacheSize(0x200);
    char sonic[32];
    g_registry.GetString(FALSE, "Sonic", sonic, 0x1d, "None");
    if (_strcmpi(sonic, words[0]) == 0)  // "barney"
        g_soundManager->m_voice = 0x796e7262;  // the bytes "brny"
    if (_strcmpi(sonic, words[2]) == 0)  // "nilnil"
        g_soundManager->m_voice = 0x6c6e6c6e;  // "nlnl"
    if (_strcmpi(sonic, words[1]) == 0)  // "bibble"
        g_soundManager->m_voice = 0x62696c62;  // "blib"
}
