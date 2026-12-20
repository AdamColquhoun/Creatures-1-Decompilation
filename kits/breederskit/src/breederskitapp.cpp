// ---- Overview (plain English) ----
// Start-up and shut-down code of Breeder's Kit. The kit is a small separate program that the game
// (Creatures.exe) starts and talks to over OLE automation. Here we: initialise OLE; if we were not
// started by the game, register ourselves (OLE class "Sex.OLE" plus a "Tool5" registry entry in the
// game's key) and exit; otherwise build the main tabbed window (CSexSheet), create the shared sound
// manager and loop the kit's theme tune (sound id "kitb"). ExitInstance tears all of it down.
//
// Queue 12 batch (2026-12-05, claude-cli / sonnet): every hooked member installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") application object CBreedersKitApp (reconstruction; queue 12 App, tick 12;
// invented class name). Class declaration: src/breederskitapp.h. Ported from applets/funeralkit's funeralkitapp.cpp and checked
// against BreedersKit.exe's own bytes (archive/match/verify_app_g12.py -> archive/logs/verify-app-bytes-g12.log): GetMessageMap,
// the constructor, OnHelp, StopMusic, CreateAppFont and ExitInstance are identical to Funeral Kit's (0x00406a10 / 0x00406a20 /
// 0x00406b70 / 0x00406de0 / FuneralKit.exe 0x00406f70 / FuneralKit.exe 0x00406fb0) modulo relocated dwords and call targets; PlayMusic = Funeral Kit's 0x00406e10
// except the sound id "kitb" 0x6274696b; RegisterTool = Funeral Kit's 0x00406e40 except the strings 0x74 / 0x75, the tool number 5
// and the ProgID "Sex.OLE"; InitInstance = Score Kit's 0x00404ac0 (applets/scorekit) except the caption string 0x6e, the sheet
// (new 0x35ac CSexSheet) and "kitb".
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, OnHelp). Compiler-generated or inline
// MFC code, not reconstructed as source: 0x00405400 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x00405580 / 0x00405590 (constructor on 0x00412770) / 0x004055a0 (atexit registration through the CRT's atexit 0x0040e340) and its
// atexit destructor 0x004055b0 (with 0x004055ee / 0x00405602: ~CFont of m_font, CWinApp::~CWinApp MFC40 ordinal 721), the scalar
// deleting destructor 0x004054f0 (the implicit destructor inlined: 0x0040554c / 0x00405564), the CFont scalar deleting destructor
// 0x00405a30 (vtable 0x0040f820 slot 1; 0x00405a8f) and the out-of-line inline ~CFont 0x00405aa0 (0x00405ae7: ~CGdiObject 0x004052e0),
// and the EH funclets 0x004054a9 / 0x004054b7 / 0x004054c5 / 0x004054dd (constructor: m_font's ~CObject / ~CGdiObject / ~CFont,
// CWinApp), 0x00405793 / 0x004057ae / 0x004057c2 (InitInstance: CObject::operator delete 0x00402250 of the sheet / the sound manager,
// ~CString of the caption), 0x0040593b / 0x00405943 / 0x00405955 (RegisterTool: the two CStrings, ~CRegistryHandler).
// ORIGINAL BUG (reproduced, tested as such): InitInstance does not test the new SoundManager: a failed allocation stores NULL in
// g_soundManager and calls SetCacheSize / Play through it (the suite stubs both members on both sides, so scenario nomemat=2 records
// the calls on NULL instead of crashing). ORIGINAL QUIRKs: InitInstance stores the new sheet in m_sheet and m_pMainWnd before testing
// it, and a sheet whose CreateSexSheet fails stays allocated and installed (FALSE is returned); StopMusic / PlayMusic do not test
// g_soundManager; RegisterTool returns TRUE whatever SetString returns; ExitInstance leaves m_sheet pointing at the deleted sheet. No
// uninitialised reads.
#include <windows.h>
#include "breederskitapp.h"
#include "sexsheet.h"
#include "registryhandler.h"
#include "soundmanager.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(CBreedersKitApp)
// RE_HOOK(GetMessageMap, 0x00405410)
// RE_HOOK(CBreedersKitApp, 0x00405420)
// RE_HOOK(OnHelp, 0x00405570)
// RE_HOOK(InitInstance, 0x00405610)
// RE_HOOK(StopMusic, 0x004057d0)
// RE_HOOK(PlayMusic, 0x00405800)
// RE_HOOK(RegisterTool, 0x00405830)
// RE_HOOK(CreateAppFont, 0x00405960)
// RE_HOOK(ExitInstance, 0x004059a0)

CBreedersKitApp theApp;  // 0x00412770

// MFC message-map plumbing: unhandled commands fall through to CWinApp's own table.
static const AFX_MSGMAP* __stdcall CBreedersKitApp_GetBaseMessageMap()  // 0x00405400
{
    return &CWinApp::messageMap;
}

// 0x0040f750: ON_COMMAND(ID_HELP, OnHelp)
// The one command this class handles itself: F1 (Help), routed to an empty function.
static const AFX_MSGMAP_ENTRY CBreedersKitApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CBreedersKitApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CBreedersKitApp::messageMap = {&CBreedersKitApp_GetBaseMessageMap, CBreedersKitApp_messageEntries};

// Returns this class's command routing table (MFC boilerplate).
// 0x00405410
const AFX_MSGMAP* CBreedersKitApp::GetMessageMap() const
{
    return &CBreedersKitApp::messageMap;
}

// Constructor: runs before WinMain (theApp is a global). Nothing playing, no window yet.
// 0x00405420
CBreedersKitApp::CBreedersKitApp()
{
    m_music = -1;
    m_sheet = NULL;
}

// F1 / Help: deliberately does nothing, so MFC's default help (which would look for a .hlp file) is off.
// 0x00405570
void CBreedersKitApp::OnHelp()
{
}

// Program start. Returns TRUE to keep running (message loop) or FALSE to quit at once.
// Run by the game through OLE: opens the tabbed window and starts the music. Run by hand: registers
// itself with Windows and the game, then quits.
// 0x00405610
BOOL CBreedersKitApp::InitInstance()
{
    // OLE could not start: show string resource 100 (an error message) and quit.
    if (!AfxOleInit()) {
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    // Gives dialogs the grey 3-D look of Windows 95.
    Enable3dControls();

    // Neither "/Embedding" nor "/Automation" on the command line means a person launched the exe:
    // write the OLE class registration and the game's "Tool5" entry, then exit without a window.
    if (!RunEmbedded() && !RunAutomated()) {
        COleObjectFactory::UpdateRegistryAll(TRUE);
        RegisterTool();
        return FALSE;
    }

    // Tell COM that our "Sex.OLE" class factory is live, so the game can talk to us.
    if (!COleObjectFactory::RegisterAll()) {
        AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        return FALSE;
    }

    if (!CreateAppFont())
        return FALSE;

    CString caption;
    // String 0x6e: the window caption ("Breeder's Kit" or similar).
    caption.LoadString(0x6e);

    CSexSheet* sheet = new CSexSheet(caption, &m_font, NULL, 0);
    m_sheet = sheet;
    m_pMainWnd = sheet;

    // (See the header note: the pointer is stored before it is tested.)
    if (sheet == NULL)
        return FALSE;

    if (!sheet->CreateSexSheet())
        return FALSE;

    if (g_soundManager == NULL)
        g_soundManager = new SoundManager;

    // Keep up to 64 sounds loaded in memory.
    g_soundManager->SetCacheSize(64);
    // 0x6274696b is the four letters "kitb" stored little-endian: the sound file name of the kit's tune.
    // -1000 is the DirectSound volume (-10 dB, quieter than full), 0 the pan (centre), TRUE = loop forever.
    g_soundManager->Play(0x6274696b, &m_music, -1000, 0, TRUE);
    return TRUE;
}

// Stops the theme tune if it is playing (called when the game is paused).
// 0x004057d0
void CBreedersKitApp::StopMusic()
{
    if (m_music != -1) {
        g_soundManager->Stop(m_music, FALSE);
        m_music = -1;
    }
}

// Starts the looping theme tune "kitb" again (called when the game resumes).
// 0x00405800
void CBreedersKitApp::PlayMusic()
{
    // REVIEW-QUIRK R-BRK-01: no "already playing" test, unlike StopMusic. If two resume events arrived
    // without a pause between them, a second copy of the tune would start and the first one's handle would
    // be overwritten in m_music, so StopMusic could never stop it.
    g_soundManager->Play(0x6274696b, &m_music, -1000, 0, TRUE);
}

// Records the kit in the game's registry key under HKEY_CURRENT_USER (SetString with FALSE = the user key)
// "Gameware Development\Creatures 1\1.0" as value "Tool5" =
// "Sex.OLE|<menu title>|<description>|5". The game reads ToolN entries to build its list of kits.
// 0x00405830
BOOL CBreedersKitApp::RegisterTool()
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    CString title;
    CString description;
    title.LoadString(0x74);
    description.LoadString(0x75);

    char name[96];
    char value[192];
    // Breeder's Kit is tool number 5 among the kits.
    wsprintf(name, "Tool%d", 5);
    wsprintf(value, "%s|%s|%s|%d", "Sex.OLE", (LPCSTR)title, (LPCSTR)description, 5);
    registry.SetString(FALSE, name, value);
    return TRUE;
}

// Creates the 12-pixel-high, 6-pixel-wide "MS Sans Serif" font the pages use.
// 0x26 = DEFAULT_PITCH | FF_SWISS (a sans-serif family).
// 0x00405960
BOOL CBreedersKitApp::CreateAppFont()
{
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}

// Program end: stop the music, destroy the sound manager, free the font, destroy and delete the main window.
// 0x004059a0
int CBreedersKitApp::ExitInstance()
{
    // (The second NULL test is redundant: it is what "delete" compiles to.)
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
