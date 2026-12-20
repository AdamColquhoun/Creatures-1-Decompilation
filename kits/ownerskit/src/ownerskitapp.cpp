// ---- Overview (plain English) ----
// The application object's code: start-up (OLE, the main window, the music), the music on/off
// helpers used when the game pauses, registering the kit with the game, and shut-down.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") application object COwnersKitApp (reconstruction; queue 13 App, tick 13 prep;
// invented class name). Class declaration: src/ownerskitapp.h. Ported from applets/breederskit's breederskitapp.cpp (there from
// applets/funeralkit's funeralkitapp.cpp) and checked against OwnersKit.exe's own bytes (archive/match/verify_ported_g13.py ->
// archive/logs/verify-ported-g13.log; Breeder's Kit's span 0x00405400..0x00405a2f = this span 0x00409ec0..0x0040a4ef, one delta
// +0x4ac0): GetMessageMap, the constructor, OnHelp, StopMusic, CreateAppFont and ExitInstance are identical to Breeder's Kit's
// (BreedersKit.exe 0x00405410 / 0x00405420 / 0x00405570 / BreedersKit.exe 0x004057d0 / BreedersKit.exe 0x00405960 / 0x004059a0) and Funeral Kit's (0x00406a10 / 0x00406a20 / 0x00406b70
// / 0x00406de0 / HealthKit.exe 0x00406f70 / 0x00406fb0) modulo relocated dwords and call targets; PlayMusic = Breeder's Kit's 0x00405800 except the
// sound id "kito" 0x6f74696b ("kitb" there); RegisterTool = Breeder's Kit's 0x00405830 except the strings 0x76 / 0x77 (0x74 / 0x75
// there), the tool number 2 (5 there, twice) and the ProgID "Owner.OLE" 0x0041229c; InitInstance = Breeder's Kit's 0x00405610 (Score
// Kit's shape) except the caption string 0x70 (0x6e there), the sheet (new 0xb74 COwnerSheet, constructor 0x00401090; 0x35ac
// CSexSheet there) and "kito".
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, OnHelp). Compiler-generated or inline
// MFC code, not reconstructed as source: 0x00409ec0 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x0040a040 / 0x0040a050 (constructor on 0x00412848) / 0x0040a060 (atexit registration through the CRT's atexit 0x0040d550) and its
// atexit destructor 0x0040a070 (with 0x0040a0ae / 0x0040a0c2: ~CFont 0x004075e0 of m_font 0x00412910, CWinApp::~CWinApp MFC40 ordinal
// 721), the scalar deleting destructor 0x00409fb0 (the implicit destructor inlined: 0x0040a00c / 0x0040a024), and the EH funclets
// 0x00409f69 / 0x00409f77 / 0x00409f85 / 0x00409f9d (constructor: m_font's ~CObject 0x00402320 / ~CGdiObject 0x00404250 / ~CFont
// 0x004075e0, CWinApp), 0x0040a253 / 0x0040a26e / 0x0040a282 (InitInstance: CObject::operator delete 0x004022a0 of the sheet / the
// sound manager, ~CString of the caption), 0x0040a3fb / 0x0040a403 / 0x0040a415 (RegisterTool: the two CStrings, ~CRegistryHandler).
// Unlike Breeder's Kit's span, CFont's scalar deleting destructor and out-of-line ~CFont are not in this file (the inline ~CFont copy
// used here is 0x004075e0, CWeightFont's file, queue 7 library).
// ORIGINAL BUG (reproduced, tested as such): InitInstance does not test the new SoundManager: a failed allocation stores NULL in
// g_soundManager and calls SetCacheSize / Play through it (the suite stubs both members on both sides, so scenario nomemat=2 records
// the calls on NULL instead of crashing). ORIGINAL QUIRKs: InitInstance stores the new sheet in m_sheet and m_pMainWnd before testing
// it, and a sheet whose CreateOwnerSheet fails stays allocated and installed (FALSE is returned); StopMusic / PlayMusic do not test
// g_soundManager; RegisterTool returns TRUE whatever SetString returns; ExitInstance leaves m_sheet pointing at the deleted sheet. No
// uninitialised reads.
#include <windows.h>
#include "ownerskitapp.h"
#include "ownersheet.h"
#include "registryhandler.h"
#include "soundmanager.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(COwnersKitApp)
// RE_HOOK(GetMessageMap, 0x00409ed0)
// RE_HOOK(COwnersKitApp, 0x00409ee0)
// RE_HOOK(OnHelp, 0x0040a030)
// RE_HOOK(InitInstance, 0x0040a0d0)
// RE_HOOK(StopMusic, 0x0040a290)
// RE_HOOK(PlayMusic, 0x0040a2c0)
// RE_HOOK(RegisterTool, 0x0040a2f0)
// RE_HOOK(CreateAppFont, 0x0040a420)
// RE_HOOK(ExitInstance, 0x0040a460)

// The one and only application object; MFC finds it and runs InitInstance at start-up.
COwnersKitApp theApp;  // 0x00412848

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall COwnersKitApp_GetBaseMessageMap()  // 0x00409ec0
{
    return &CWinApp::messageMap;
}

// The only command handled: F1 help, which does nothing.
// 0x0040f120: ON_COMMAND(ID_HELP, OnHelp)
static const AFX_MSGMAP_ENTRY COwnersKitApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&COwnersKitApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP COwnersKitApp::messageMap = {&COwnersKitApp_GetBaseMessageMap, COwnersKitApp_messageEntries};

// MFC boilerplate: returns this class's message map.
// 0x00409ed0
const AFX_MSGMAP* COwnersKitApp::GetMessageMap() const
{
    return &COwnersKitApp::messageMap;
}

// No music playing and no main window yet.
// 0x00409ee0
COwnersKitApp::COwnersKitApp()
{
    m_music = -1;
    m_sheet = NULL;
}

// F1 / Help: deliberately does nothing (there is no help file).
// 0x0040a030
void COwnersKitApp::OnHelp()
{
}

// Start-up. Initialises OLE; if Windows did not start us as an OLE server (the game creating
// "Owner.OLE"), registers the kit and quits. Otherwise registers the class factory so the game can
// connect, creates the font and the main window, starts the sound manager and the music.
// 0x0040a0d0
BOOL COwnersKitApp::InitInstance()
{
    if (!AfxOleInit()) {
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    // Started by hand: write the OLE registration and the game's "Tool2" entry, then exit (FALSE).
    if (!RunEmbedded()) {
        if (!RunAutomated()) {
            COleObjectFactory::UpdateRegistryAll(TRUE);
            RegisterTool();
            return FALSE;
        }
    }

    if (!COleObjectFactory::RegisterAll()) {
        AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        return FALSE;
    }

    if (!CreateAppFont())
        return FALSE;

    CString caption;
    caption.LoadString(0x70);

    COwnerSheet* sheet = NULL;
    sheet = new COwnerSheet(caption, &m_font, NULL, 0);
    m_sheet = sheet;
    m_pMainWnd = sheet;

    if (sheet != NULL) {
        if (sheet->CreateOwnerSheet()) {
            if (g_soundManager == NULL) {
                g_soundManager = new SoundManager;
            }
            // A 64 KB sound cache, then "kito" (the four bytes 'k','i','t','o' = 0x6f74696b in memory
            // order), the kit's music, looping, at volume -1000 (10 dB quieter), centred.
            g_soundManager->SetCacheSize(64);
            g_soundManager->Play(0x6f74696b, &m_music, -1000, 0, TRUE);
            return TRUE;
        }
    }

    return FALSE;
}

// Stops the background music (the game was paused).
// 0x0040a290
void COwnersKitApp::StopMusic()
{
    if (m_music != -1) {
        g_soundManager->Stop(m_music, FALSE);
        m_music = -1;
    }
}

// Starts the background music again (the game was un-paused). Does not check whether it is
// already playing (see R-OWN-09 in propsheet.cpp).
// 0x0040a2c0
void COwnersKitApp::PlayMusic()
{
    g_soundManager->Play(0x6f74696b, &m_music, -1000, 0, TRUE);
}

// Tells the game about this kit: writes "Tool2" = "Owner.OLE|<name>|<description>|2" under
// HKCU\Software\Gameware Development\Creatures 1\1.0. The game reads these "ToolN" entries to
// list the kits it can open, and creates the "Owner.OLE" object to start this one.
// 0x0040a2f0
BOOL COwnersKitApp::RegisterTool()
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    CString title;
    CString description;
    title.LoadString(0x76);
    description.LoadString(0x77);

    char name[96];
    char value[192];
    wsprintf(name, "Tool%d", 2);
    wsprintf(value, "%s|%s|%s|%d", "Owner.OLE", (LPCSTR)title, (LPCSTR)description, 2);
    registry.SetString(FALSE, name, value);
    return TRUE;
}

// Creates the kit's font: 12 pixels high, 6 wide, MS Sans Serif.
// 0x0040a420
BOOL COwnersKitApp::CreateAppFont()
{
    // 0x26 = variable pitch (2) + Swiss family (0x20) + the usual extra 4.
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}

// Shut-down: stops the music and deletes the sound manager, deletes the font, and destroys and
// deletes the main window if it still exists.
// 0x0040a460
int COwnersKitApp::ExitInstance()
{
    if (g_soundManager != NULL) {
        if (m_music != -1)
            g_soundManager->Stop(m_music, FALSE);
        if (g_soundManager != NULL)
            delete g_soundManager;
        g_soundManager = NULL;
    }
    if (m_font.GetSafeHandle() != NULL)
        m_font.DeleteObject();
    if (m_sheet != NULL) {
        m_sheet->DestroyWindow();
        if (m_sheet != NULL)
            delete m_sheet;
    }
    return CWinApp::ExitInstance();
}
