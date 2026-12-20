// ---- Overview (plain English) ----
// The Observation Kit's application object (theApp). Start-up runs in two ways:
// - Started by Creatures.exe for OLE automation (the player pressed the kit's toolbar button): the
//   OLE class factory is registered so the game can create the "OVERVIEW.OLE" object, and the main
//   window, a COverviewSheet with the cover page, is created. The sheet then connects back to the
//   game on its own.
// - Started any other way (e.g. by the installer, or double-clicked): it only registers the OLE
//   server and the game's toolbar entry "Tool6" (registry value "Overview.OLE|<menu text>|<prompt>|6"
//   in HKCU "Software\Gameware Development\Creatures 1\1.0") and quits.
// The constructor also changes to the game's folder ("Main Directory" in HKLM).
// observation.exe (Creatures 1 applet "Observation Kit") application object (reconstruction; tick 4 scaffold (queue 4), the reference
// bodies are refs/observationapp/ref.cpp). Class declaration: src/observationapp.h. Pattern: applets/funeralkit src/funeralkitapp.cpp
// (CFuneralKitApp) and applets/hatchery src/hatcheryapp.cpp (the directory set-up).
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, CWinApp::OnHelp). Compiler-generated or
// inline MFC code, not reconstructed as source: 0x00401a70 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x00401c40 / 0x00401c50 (constructor on 0x0040a418) / 0x00401c60 (atexit registration through the CRT's atexit 0x00406db0) and its
// atexit destructor 0x00401c70 (with 0x00401cae / 0x00401cc2: ~CFont of m_font, CWinApp::~CWinApp MFC40 ordinal 721), the scalar deleting
// destructor 0x00401bc0 (the implicit destructor inlined: 0x00401c1c / 0x00401c34), the EH funclets 0x00401b72 (constructor: ~CString of
// the GetMainDirectory temporary) / 0x00401b7a / 0x00401b88 / 0x00401b96 / 0x00401bae (constructor: m_font's ~CObject / ~CGdiObject /
// ~CFont, CWinApp), 0x00401e7b / 0x00401e85 / 0x00401e8f / 0x00401ea1 (InitInstance: CObject::operator delete 0x00401750 of the cover page
// / the sheet block, ~CString of the two strings), 0x0040201b / 0x00402023 / 0x00402035 (RegisterTool: the two CStrings,
// ~CRegistryHandler), 0x00402101 / 0x0040211a (GetMainDirectory: the result CString, ~CRegistryHandler), and the app file's inline MFC
// copies 0x00402180 .. 0x00402347 (CObject / CGdiObject / CFont scalar deleting destructors and destructors with their funclets).
#include <windows.h>
#include "observationapp.h"
#include "overviewsheet.h"
#include "coverpage.h"
#include "registryhandler.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(CObservationApp)
// RE_HOOK(GetMessageMap, 0x00401a80)
// RE_HOOK(CObservationApp, 0x00401a90)
// RE_HOOK(InitInstance, 0x00401cd0)
// RE_HOOK(ExitInstance, 0x00401eb0)
// RE_HOOK(RegisterTool, 0x00401f10)
// RE_HOOK(GetMainDirectory, 0x00402040)
// RE_HOOK(GetSheet, 0x00402130)
// RE_HOOK(CreateAppFont, 0x00402140)

CObservationApp theApp;  // 0x0040a418

// MFC plumbing: the message map (F1 help only).
static const AFX_MSGMAP* __stdcall CObservationApp_GetBaseMessageMap()  // 0x00401a70
{
    return &CWinApp::messageMap;
}

// 0x004083a0: ON_COMMAND(ID_HELP, CWinApp::OnHelp)
static const AFX_MSGMAP_ENTRY CObservationApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CWinApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CObservationApp::messageMap = {&CObservationApp_GetBaseMessageMap, CObservationApp_messageEntries};

// Returns the message table.
// 0x00401a80
const AFX_MSGMAP* CObservationApp::GetMessageMap() const
{
    return &CObservationApp::messageMap;
}

// Constructor (runs before WinMain, as theApp is a global object): changes the current directory to
// the game's folder from the registry, with a message box if that fails.
// 0x00401a90
CObservationApp::CObservationApp()
{
    m_sheet = NULL;
    m_cover = NULL;
    m_unknownD4 = 0;

    // REVIEW-QUIRK R-OBS-20: this runs during global construction, before MFC or OLE are set up, and can
    // show a message box from there. The kit opens no files of its own, so the directory change serves no
    // purpose. Also: m_unknownD4 is never used, InitInstance loads string 0x66 into 'wait' and never uses
    // it, and the sheet's two pages are never deleted (leaked at exit).
    if (!SetCurrentDirectory(GetMainDirectory()))
        AfxMessageBox("Unable to locate Creatures' directory.\nUsing current directory instead.\n", MB_OK, 0);
}

// Program start-up. Starts OLE. Not started for automation: registers the server and the tool entry,
// then quits (FALSE). Otherwise registers the class factory, makes the font, and creates the
// modeless main window with the cover page.
// 0x00401cd0
BOOL CObservationApp::InitInstance()
{
    if (!AfxOleInit())
    {
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    // Not started by the game (no /Embedding or /Automation switch): register and quit.
    if (!RunEmbedded() && !RunAutomated())
    {
        COleObjectFactory::UpdateRegistryAll(TRUE);
        RegisterTool();
        return FALSE;
    }

    if (!COleObjectFactory::RegisterAll())
    {
        AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        return FALSE;
    }

    if (!CreateAppFont())
        return FALSE;

    CString wait;
    wait.LoadString(0x66);

    CString caption;
    caption.LoadString(0x67);

    m_sheet = new COverviewSheet(caption, &m_font, NULL, 0);
    m_cover = new CCoverPage;
    m_pMainWnd = m_sheet;

    if (m_pMainWnd == NULL)
        return FALSE;

    m_sheet->AddPage(m_cover);

    if (!m_sheet->Create(NULL,
                         WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                         WS_EX_DLGMODALFRAME))
        return FALSE;

    return TRUE;
}

// Program exit: frees the font, destroys and deletes the main window, then the cover page (the sheet
// does not delete its pages).
// 0x00401eb0
int CObservationApp::ExitInstance()
{
    if (m_font.GetSafeHandle() != NULL)
        m_font.DeleteObject();

    if (m_sheet != NULL) {
        m_sheet->DestroyWindow();
        if (m_sheet != NULL)
            delete m_sheet;
    }

    if (m_cover != NULL)
        delete m_cover;

    return CWinApp::ExitInstance();
}

// Adds the kit to the game's toolbar list: HKCU "...\Creatures 1\1.0" value "Tool6" =
// "Overview.OLE|<menu text 0x75>|<prompt 0x76>|6". 6 is the kit's slot (and toolbar image) in the
// game. Open also needs the HKLM key, so without a game installation nothing is written.
// 0x00401f10
BOOL CObservationApp::RegisterTool()
{
    CRegistryHandler registry;

    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    CString title;
    CString description;
    title.LoadString(0x75);
    description.LoadString(0x76);

    char name[96];
    char value[192];
    wsprintf(name, "Tool%d", 6);
    wsprintf(value, "%s|%s|%s|%d", "Overview.OLE", (LPCSTR)title, (LPCSTR)description, 6);

    registry.SetString(FALSE, name, value);
    return TRUE;
}

// Returns the game's folder: HKLM "...\Creatures 1\1.0" value "Main Directory" (default "C:\" if the
// value is missing), or "" if the key does not exist.
// 0x00402040
CString CObservationApp::GetMainDirectory()
{
    CRegistryHandler registry;

    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return CString("");

    char path[96] = "";
    // (A path of 96 characters or more reads as missing, so "C:\" is used: see R-OBS-21.)
    registry.GetString(TRUE, "Main Directory", path, sizeof(path), "C:\\");
    return CString(path);
}

// Returns the main window (used by CToolOLE::Communicate).
// 0x00402130
COverviewSheet* CObservationApp::GetSheet()
{
    return m_sheet;
}

// Creates the kit's font: MS Sans Serif, 12 pixels high, 6 wide.
// 0x00402140
BOOL CObservationApp::CreateAppFont()
{
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}
