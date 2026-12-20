// ---- Overview (plain English) ----
// The Object Injector program object (one global, theApp). Creatures.exe starts the kit through OLE;
// then InitInstance creates the main window and starts the looping background music. Started by hand
// (double-clicked), the program only registers itself: its OLE server entry and the registry value
// "Tool7" that makes the game show an Object Injector button in its toolbar, and then quits.
// Injector.exe (Creatures 1 applet "Object Injector") application object
// (reconstruction; queue 7 scaffold, the reference bodies are refs/injectorapp/ref.cpp). Class declaration: src/injectorapp.h.
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, OnHelp). Compiler-generated or inline
// MFC code, not reconstructed as source: 0x00404b70 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x00404cf0 / 0x00404d00 (constructor on 0x0040e6d0) / 0x00404d10 (atexit registration through the CRT's atexit 0x0040ac50) and its
// atexit destructor 0x00404d20 (with 0x00404d5e / 0x00404d72: ~CFont of m_font, CWinApp::~CWinApp MFC40 ordinal 721), the scalar
// deleting destructor 0x00404c60 (the implicit destructor inlined: 0x00404cbc / 0x00404cd4), the CFont scalar deleting destructor
// 0x00405120 (vtable 0x0040b750 slot 1; 0x0040517f) and the out-of-line inline ~CFont 0x00405190 (0x004051d7: ~CGdiObject 0x00403d60),
// and the EH funclets 0x00404c19 / 0x00404c27 / 0x00404c35 / 0x00404c4d (constructor: m_font's ~CObject / ~CGdiObject / ~CFont,
// CWinApp), 0x00404eee / 0x00404f02 (InitInstance: CObject::operator delete 0x00401360 of the sheet / the sound manager; no CString
// local here), 0x00405046 (RegisterTool: ~CRegistryHandler; no CString locals here).
#include <windows.h>
#include "injectorapp.h"
#include "injectorsheet.h"
#include "registryhandler.h"
#include "soundmanager.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(CInjectorApp)
// RE_HOOK(GetMessageMap, 0x00404b80)
// RE_HOOK(CInjectorApp, 0x00404b90)
// RE_HOOK(OnHelp, 0x00404ce0)
// RE_HOOK(InitInstance, 0x00404d80)
// RE_HOOK(StopMusic, 0x00404f10)
// RE_HOOK(PlayMusic, 0x00404f40)
// RE_HOOK(RegisterTool, 0x00404f70)
// RE_HOOK(CreateAppFont, 0x00405050)
// RE_HOOK(ExitInstance, 0x00405090)

CInjectorApp theApp;  // 0x0040e6d0

static const AFX_MSGMAP* __stdcall CInjectorApp_GetBaseMessageMap()  // 0x00404b70
{
    return &CWinApp::messageMap;
}

// 0x0040b680: ON_COMMAND(ID_HELP, OnHelp)
static const AFX_MSGMAP_ENTRY CInjectorApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CInjectorApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CInjectorApp::messageMap = {&CInjectorApp_GetBaseMessageMap, CInjectorApp_messageEntries};

// Returns the program's message table (just the F1 help command).
// 0x00404b80
const AFX_MSGMAP* CInjectorApp::GetMessageMap() const
{
    return &CInjectorApp::messageMap;
}

// Constructor: no music playing, no main window yet.
// 0x00404b90
CInjectorApp::CInjectorApp()
{
    m_music = -1;
    m_sheet = NULL;
}

// F1 / Help: deliberately does nothing (no help file for this kit).
// 0x00404ce0
void CInjectorApp::OnHelp()
{
}

// Program start. Started by the game (OLE "embedded" / "automation" mode): registers the OLE class
// factory so the game can reach the kit's CToolOLE object, creates the font and the main window, then
// creates the sound manager and starts the looping tune "kito". Started any other way: registers
// the kit and exits.
// 0x00404d80
BOOL CInjectorApp::InitInstance()
{
    if (!AfxOleInit()) {
        // string 100: "OLE initialization failed. Make sure that the OLE libraries are the correct version."
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    if (!RunEmbedded() && !RunAutomated()) {
        // Writes the "ObjectInjector.OLE" server entries (HKEY_CLASSES_ROOT) so the game can start the kit.
        COleObjectFactory::UpdateRegistryAll(TRUE);
        RegisterTool();
        return FALSE;
    }

    if (!COleObjectFactory::RegisterAll()) {
        AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        return FALSE;
    }

    if (!CreateAppFont())
        return FALSE;

    CInjectorSheet* sheet = new CInjectorSheet("Please wait...", &m_font, NULL, 0);
    m_sheet = sheet;
    m_pMainWnd = sheet;

    if (sheet == NULL)
        return FALSE;

    if (!sheet->CreateInjectorSheet())
        return FALSE;

    if (g_soundManager == NULL)
        g_soundManager = new SoundManager;

    // 64 KB of sound cache: just enough for kito.wav (61,870 bytes); kith.wav needs kito evicted first.
    g_soundManager->SetCacheSize(64);
    // 0x6f74696b is "kito" (bytes k i t o in memory order): Sounds\kito.wav, volume -1000 (-10 dB),
    // centred, looping. The handle goes to m_music.
    g_soundManager->Play(0x6f74696b, &m_music, -1000, 0, TRUE);
    return TRUE;
}

// Stops the background tune (called when the game pauses).
// 0x00404f10
void CInjectorApp::StopMusic()
{
    if (m_music != -1) {
        g_soundManager->Stop(m_music, FALSE);
        m_music = -1;
    }
}

// Starts the background tune "kith" (0x6874696b) when the game resumes; a different tune from the
// one played at start-up.
// 0x00404f40
void CInjectorApp::PlayMusic()
{
    // The handle is overwritten without stopping an older tune first (see R-INJ-07 in propsheet.cpp).
    g_soundManager->Play(0x6874696b, &m_music, -1000, 0, TRUE);
}

// Registers the kit with the game: HKCU\Software\Gameware Development\Creatures 1\1.0 value "Tool7" =
// "ObjectInjector.OLE|Object Injector|Add new objects|7": the OLE name the game connects to, the menu
// text, the tool-tip prompt and the toolbar picture number.
// 0x00404f70
BOOL CInjectorApp::RegisterTool()
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    char name[96];
    char value[192];
    wsprintf(name, "Tool%d", 7);
    wsprintf(value, "%s|%s|%s|%d", "ObjectInjector.OLE", "Object Injector", "Add new objects", 7);
    // REVIEW-QUIRK R-INJ-12: slot 7 is hard-coded and simply overwritten, whatever kit was registered there,
    // and the result is ignored (TRUE is returned even if the value could not be written). Running the
    // exe by hand is the only way this happens.
    registry.SetString(FALSE, name, value);
    return TRUE;
}

// Creates the kit's 12-pixel MS Sans Serif font (used by the sheet and its pages).
// 0x00405050
BOOL CInjectorApp::CreateAppFont()
{
    // 12 pixels high, 6 wide, normal weight; 0x26 = FF_SWISS (0x20) | VARIABLE_PITCH (2) | an extra 4 that CreateFont ignores
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}

// Program end: stops the music, deletes the sound manager, frees the font and destroys / deletes the
// main window.
// 0x00405090
int CInjectorApp::ExitInstance()
{
    if (g_soundManager != NULL) {
        if (m_music != -1)
            g_soundManager->Stop(m_music, FALSE);
        if (g_soundManager != NULL)
            delete g_soundManager;
        g_soundManager = NULL;
    }
    // (&m_font can never be NULL; the test is the compiler's leftover of an inline GetSafeHandle.)
    if (&m_font != NULL && m_font.m_hObject != NULL)
        m_font.DeleteObject();
    if (m_sheet != NULL) {
        m_sheet->DestroyWindow();
        if (m_sheet != NULL)
            delete m_sheet;
    }
    return CWinApp::ExitInstance();
}
