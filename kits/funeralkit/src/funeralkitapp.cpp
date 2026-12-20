// ---- Overview (plain English) ----
// Start-up and shut-down of the Funeral Kit program. InitInstance decides between two ways of being run:
//  - by hand (no OLE command line): register the "Funeral.OLE" server and the kit's menu entry "Tool9" in the
//    game's registry key, then quit at once;
//  - by the game through OLE (when a creature dies the game connects applet slot 9): create the graveyard window
//    (CFuneralSheet) and start the looping music "kitf".
// The music is stopped / restarted when the game pauses / resumes (through CFuneralSheet::OnPause / OnResume).
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") application object (reconstruction; ticks 9-12 scaffold (queue 12), the
// reference bodies are refs/funeralkitapp/ref.cpp). Class declaration: src/funeralkitapp.h. Ported from applets/injector's
// injectorapp.cpp scaffold (re-keyed by archive/match/rekey_g9_12.py).
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, OnHelp). Compiler-generated or inline
// MFC code, not reconstructed as source: 0x00406a00 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x00406b80 / 0x00406b90 (constructor on 0x00411720) / 0x00406ba0 (atexit registration through the CRT's atexit 0x0040cd80) and its
// atexit destructor 0x00406bb0 (with 0x00406bee / 0x00406c02: ~CFont of m_font, CWinApp::~CWinApp MFC40 ordinal 721), the scalar
// deleting destructor 0x00406af0 (the implicit destructor inlined: 0x00406b4c / 0x00406b64), the CFont scalar deleting destructor
// 0x00407040 (vtable 0x0040ecb0 slot 1; 0x0040709f) and the out-of-line inline ~CFont 0x004070b0 (0x004070f7: ~CGdiObject 0x004034b0),
// and the EH funclets 0x00406aa9 / 0x00406ab7 / 0x00406ac5 / 0x00406add (constructor: m_font's ~CObject / ~CGdiObject / ~CFont,
// CWinApp), 0x00406d9c / 0x00406db7 / 0x00406dcb (InitInstance: CObject::operator delete 0x00401670 of the sheet / the sound manager,
// ~CString of the caption), 0x00406f4b / 0x00406f53 / 0x00406f65 (RegisterTool: the two CStrings, ~CRegistryHandler).
#include <windows.h>
#include "funeralkitapp.h"
#include "funeralsheet.h"
#include "registryhandler.h"
#include "soundmanager.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(CFuneralKitApp)
// RE_HOOK(GetMessageMap, 0x00406a10)
// RE_HOOK(CFuneralKitApp, 0x00406a20)
// RE_HOOK(OnHelp, 0x00406b70)
// RE_HOOK(InitInstance, 0x00406c10)
// RE_HOOK(StopMusic, 0x00406de0)
// RE_HOOK(PlayMusic, 0x00406e10)
// RE_HOOK(RegisterTool, 0x00406e40)
// RE_HOOK(CreateAppFont, 0x00406f70)
// RE_HOOK(ExitInstance, 0x00406fb0)

CFuneralKitApp theApp;  // 0x00411720

// The message map: only F1 (ID_HELP) is caught, and sent to the empty OnHelp so no help window opens.
static const AFX_MSGMAP* __stdcall CFuneralKitApp_GetBaseMessageMap()  // 0x00406a00
{
    return &CWinApp::messageMap;
}

// 0x0040ebe0: ON_COMMAND(ID_HELP, OnHelp)
static const AFX_MSGMAP_ENTRY CFuneralKitApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CFuneralKitApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CFuneralKitApp::messageMap = {&CFuneralKitApp_GetBaseMessageMap, CFuneralKitApp_messageEntries};

// Returns this class's message map (MFC uses it to route menu and key commands).
// 0x00406a10
const AFX_MSGMAP* CFuneralKitApp::GetMessageMap() const
{
    return &CFuneralKitApp::messageMap;
}

// Constructor of the single global application object: no music playing yet, no main window yet.
// 0x00406a20
CFuneralKitApp::CFuneralKitApp()
{
    m_music = -1;
    m_sheet = NULL;
}

// F1 handler: deliberately does nothing (the kit has no help file).
// 0x00406b70
void CFuneralKitApp::OnHelp()
{
}

// Program start. Sets up OLE, then either just registers the kit (run by hand) or, when the game launched it
// through OLE, builds the graveyard window and starts the music. Returning FALSE ends the program.
// 0x00406c10
BOOL CFuneralKitApp::InitInstance()
{
    // OLE could not be started: show string resource 100 (an error message) and quit
    if (!AfxOleInit()) {
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    // Not started by OLE ("/Embedding" or "/Automation" on the command line): the user ran the exe directly.
    // Write the OLE server registration and the game's kit-menu entry, then quit (FALSE).
    if (!RunEmbedded() && !RunAutomated()) {
        COleObjectFactory::UpdateRegistryAll(TRUE);
        RegisterTool();
        return FALSE;
    }

    // Tell COM that the "Funeral.OLE" class (CToolOLE) can now be created, so the game's CreateDispatch succeeds.
    if (!COleObjectFactory::RegisterAll()) {
        AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        return FALSE;
    }

    if (!CreateAppFont())
        return FALSE;

    m_pMainWnd = NULL;

    CString caption;
    // string 0x66: the window caption
    caption.LoadString(0x66);

    CFuneralSheet* sheet = new CFuneralSheet(caption, &m_font, NULL, 0);
    m_sheet = sheet;
    if (sheet == NULL)
        return FALSE;

    // Creates the window, the cover page and (if earlier graves exist) the photo-album page.
    if (!sheet->CreateFuneralSheet())
        return FALSE;

    m_pMainWnd = m_sheet;

    // The sound manager is made after the window exists: DirectSound needs the main window's handle.
    if (g_soundManager == NULL)
        g_soundManager = new SoundManager;

    // 64 KB of sound cache; 0x6674696b is the sound id "kitf" (Sounds\kitf.wav), played looping at volume -1000
    // (-10 dB, a bit quieter than full), centred (pan 0). Its slot number goes into m_music.
    g_soundManager->SetCacheSize(64);
    g_soundManager->Play(0x6674696b, &m_music, -1000, 0, TRUE);
    return TRUE;
}

// Stops the background music (the game paused). Does nothing if it is not playing.
// 0x00406de0
void CFuneralKitApp::StopMusic()
{
    if (m_music != -1) {
        g_soundManager->Stop(m_music, FALSE);
        m_music = -1;
    }
}

// Starts the looping background music "kitf" again (the game resumed).
// 0x00406e10
void CFuneralKitApp::PlayMusic()
{
    g_soundManager->Play(0x6674696b, &m_music, -1000, 0, TRUE);
}

// Adds the kit to the game's kit menu: writes "Tool9" = "Funeral.OLE|<title>|<tooltip>|9" under
// HKEY_CURRENT_USER\SOFTWARE\Gameware Development\Creatures 1\1.0. The game reads Tool0..Tool19 at start-up
// (LoadApplets in the game's applet.cpp): OLE program id, menu text, description and slot number.
// 0x00406e40
BOOL CFuneralKitApp::RegisterTool()
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    CString title;
    CString description;
    title.LoadString(0x6a);        // "Creature Graveyard"
    description.LoadString(0x6b);  // "Pay your respects"
    char name[96];
    char value[192];
    wsprintf(name, "Tool%d", 9);
    wsprintf(value, "%s|%s|%s|%d", "Funeral.OLE", (LPCSTR)title, (LPCSTR)description, 9);
    registry.SetString(FALSE, name, value);
    return TRUE;
}

// Makes the 12-pixel "MS Sans Serif" font that all the pages use. 0x26 = VARIABLE_PITCH | FF_SWISS.
// 0x00406f70
BOOL CFuneralKitApp::CreateAppFont()
{
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}

// Program end: stops the music and frees the sound manager, deletes the font, destroys and frees the
// main window, then lets MFC finish.
// 0x00406fb0
int CFuneralKitApp::ExitInstance()
{
    if (g_soundManager != NULL) {
        if (m_music != -1) {
            g_soundManager->Stop(m_music, FALSE);
        }
        if (g_soundManager != NULL) {
            delete g_soundManager;
        }
        g_soundManager = NULL;
    }
    if (m_font.GetSafeHandle() != NULL) {
        m_font.DeleteObject();
    }
    if (m_sheet != NULL) {
        m_sheet->DestroyWindow();
        if (m_sheet != NULL) {
            delete m_sheet;
        }
    }
    return CWinApp::ExitInstance();
}
