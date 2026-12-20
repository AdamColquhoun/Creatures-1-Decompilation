// ---- Overview (plain English) ----
// The Hatchery program itself (a standard MFC "document / view" program with OLE automation). Its
// constructor switches to the Creatures folder so the Hatchery's pictures and sounds are found. Run by
// hand, InitInstance only registers the program with Windows (OLE) and with Creatures (registry entry
// "Tool0" = "Hatchery.OLE|The Hatchery|Hatch a new norn|0", which puts it in the game's kits menu as
// applet 0) and quits. Run by the game through OLE, it creates the hatchery window and the sound player.
// Hatchery.exe (Creatures 1 applet) application object (reconstruction). Class declaration: src/hatcheryapp.h.
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record). Compiler-generated or inline MFC code, not
// reconstructed as source: 0x00401000 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x004011c0 / 0x004011d0 (constructor) / 0x004011e0 (atexit registration) and its atexit destructor 0x004011f0 (with
// 0x0040122e / 0x00401242: ~COleTemplateServer of m_server, CWinApp::~CWinApp MFC40 ordinal 721), the scalar deleting
// destructor 0x004010f0 (the implicit destructor inlined: 0x0040114c / 0x00401164), the inline ~COleTemplateServer
// 0x00401170 (0x004011b1: ~COleObjectFactory MFC40 ordinal 651), the vtable copies 0x00401800 / 0x00401820 / 0x00401830
// (CObject Serialize / AssertValid / Dump), the implicit ~CAboutDlg 0x00401690 (CDialog::~CDialog through 0x004016d1), and
// the EH funclets 0x004010c0 / 0x004010c8 / 0x004010e0 (constructor: the CString temporary, m_server, CWinApp), 0x00401407 /
// 0x00401419 (InitInstance: operator delete 0x00401810 of the template / sound manager), 0x00401411 / 0x0040142d
// (InitInstance: ~CCommandLineInfo, ~CRegistryHandler), 0x00401516 (RegisterTool), 0x0040167b (OnAppAbout: ~CAboutDlg),
// 0x004017d4 / 0x004017ed (GetMainDirectory: the result CString, ~CRegistryHandler).
#include <windows.h>
#include "hatcheryapp.h"
#include "aboutdlg.h"
#include "registryhandler.h"
#include "soundmanager.h"
#include "hatcherydoc.h"
#include "mainframe.h"
#include "hatcheryview.h"

// RE_CLASS(CHatcheryApp)
// RE_HOOK(GetMessageMap, 0x00401010)
// RE_HOOK(CHatcheryApp, 0x00401020)
// RE_HOOK(InitInstance, 0x00401250)
// RE_HOOK(RegisterTool, 0x00401440)
// RE_HOOK(OnAppAbout, 0x00401630)
// RE_HOOK(ExitInstance, 0x004016e0)
// RE_HOOK(GetMainDirectory, 0x00401710)

CHatcheryApp theApp;  // 0x0040a728

// MFC message routing: unhandled commands go to CWinApp's table.
static const AFX_MSGMAP* __stdcall CHatcheryApp_GetBaseMessageMap()  // 0x00401000
{
    return &CWinApp::messageMap;
}

// Menu commands handled by the application: About, and the standard New / Open.
// 0x00408008: ON_COMMAND(ID_APP_ABOUT, OnAppAbout), ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew),
// ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
static const AFX_MSGMAP_ENTRY CHatcheryApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_APP_ABOUT, ID_APP_ABOUT, AfxSig_vv, (AFX_PMSG)&CHatcheryApp::OnAppAbout},
    {WM_COMMAND, CN_COMMAND, ID_FILE_NEW, ID_FILE_NEW, AfxSig_vv, (AFX_PMSG)&CWinApp::OnFileNew},
    {WM_COMMAND, CN_COMMAND, ID_FILE_OPEN, ID_FILE_OPEN, AfxSig_vv, (AFX_PMSG)&CWinApp::OnFileOpen},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CHatcheryApp::messageMap = {&CHatcheryApp_GetBaseMessageMap, CHatcheryApp_messageEntries};

// The class id under which the document template is registered as an OLE server.
// 0x00408068 the OLE server's class ID {BE01C580-66B3-11CF-8756-0020AF4B3441} ("Hatchery.OLE"'s document)
static const CLSID clsid = {0xbe01c580, 0x66b3, 0x11cf, {0x87, 0x56, 0x00, 0x20, 0xaf, 0x4b, 0x34, 0x41}};

// Returns the message table above.
// 0x00401010
const AFX_MSGMAP* CHatcheryApp::GetMessageMap() const
{
    return &CHatcheryApp::messageMap;
}

// Constructor (runs before WinMain, on the global theApp): makes the Creatures folder the current
// directory, so that relative names like "Hatchery\\egg0.bmp" and "Sounds\\hfan.wav" work.
// 0x00401020
CHatcheryApp::CHatcheryApp()
{
    if (!SetCurrentDirectory(GetMainDirectory())) {
        AfxMessageBox("Unable to locate Creatures' directory.\nUsing current directory instead.\n", MB_OK, 0);
    }
}

// Program start: initialises OLE, sets up the document template (document, frame, view), parses the
// command line. If not launched by OLE (/Embedding or /Automation) it registers itself and quits.
// Otherwise it registers its OLE class factories (so the game's CreateDispatch("Hatchery.OLE") reaches
// this process), creates the window (ProcessShellCommand: a new, empty document) and the sound player
// with a 128 KB cache.
// 0x00401250
BOOL CHatcheryApp::InitInstance()
{
    // REVIEW-QUIRK R-HAT-13: this registry object is never used.
    CRegistryHandler registry;

    if (!AfxOleInit()) {
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    // Resource 0x80 holds the window title and document strings.
    CSingleDocTemplate* pDocTemplate = new CSingleDocTemplate(
        0x80,
        RUNTIME_CLASS(CHatcheryDoc),
        RUNTIME_CLASS(CMainFrame),
        RUNTIME_CLASS(CHatcheryView));
    AddDocTemplate(pDocTemplate);
    m_server.ConnectTemplate(clsid, pDocTemplate, TRUE);

    CCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);

    if (!cmdInfo.m_bRunEmbedded && !cmdInfo.m_bRunAutomated) {
        COleObjectFactory::UpdateRegistryAll(TRUE);
        // Both branches return FALSE: after registering, the program always ends here.
        if (!RegisterTool())
            return FALSE;
        return FALSE;
    }

    if (!COleObjectFactory::RegisterAll()) {
        AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        return FALSE;
    }

    // Re-registers the OLE entries on every OLE start too (harmless).
    COleObjectFactory::UpdateRegistryAll(TRUE);

    if (!ProcessShellCommand(cmdInfo))
        return FALSE;

    if (g_soundManager == NULL)
        g_soundManager = new SoundManager;
    g_soundManager->SetCacheSize(128);

    return TRUE;
}

// Writes the kit entry "Tool0" into the game's registry key (per-user part). Returns FALSE if the key
// cannot be opened (that also needs the machine-wide key to exist).
// 0x00401440
BOOL CHatcheryApp::RegisterTool()
{
    CRegistryHandler registry;

    int opened = registry.Open("Gameware Development", "Creatures 1", "1.0");
    if (opened != 0) {
        char name[128];
        char value[256];

        wsprintf(name, "Tool%d", 0);
        wsprintf(value, "%s|%s|%s|%d", "Hatchery.OLE", "The Hatchery", "Hatch a new norn", 0);
        registry.SetString(FALSE, name, value);
    }

    return opened != 0;
}

// Help / About: shows the About box.
// 0x00401630
void CHatcheryApp::OnAppAbout()
{
    CAboutDlg aboutDlg;
    aboutDlg.DoModal();
}

// Program end: deletes the sound player (which stops every sound).
// 0x004016e0
int CHatcheryApp::ExitInstance()
{
    if (g_soundManager != NULL) {
        delete g_soundManager;
        g_soundManager = NULL;
    }
    return CWinApp::ExitInstance();
}

// Reads the game's folder: HKLM\SOFTWARE\Gameware Development\Creatures 1\1.0 "Main Directory" (default
// "C:\"); "" if the key cannot be opened.
// 0x00401710
CString CHatcheryApp::GetMainDirectory()
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0")) {
        return CString("");
    }
    char path[128] = "";
    registry.GetString(TRUE, "Main Directory", path, sizeof(path), "C:\\");
    return CString(path);
}
