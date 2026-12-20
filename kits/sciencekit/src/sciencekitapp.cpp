// ---- Overview (plain English) ----
// Start-up and shut-down code of the Science Kit program. InitInstance runs
// first: it turns on OLE, decides whether the game started us (then it builds
// the window and plays music) or a user double-clicked the exe (then it only
// writes the registry entries that make the game show "Science Kit" in its
// menu, and exits). ExitInstance tears everything down again. The music
// helpers are called when the game pauses or resumes the kit.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") application object CScienceKitApp (reconstruction; queue 12 App, queue groups 12-14
// prep 2026-12-13; invented class name). Class declaration: src/sciencekitapp.h. Ported from applets/healthkit's healthkitapp.cpp (its
// FINAL refs/healthkitapp/ref.cpp, read-only; there from Owner's Kit's / Breeder's Kit's app file) and checked against ScienceKit.exe's
// own bytes (archive/match/verify_ported_g12_14.py -> archive/logs/verify-ported-g12-14.log; Health Kit's 0x00406690..0x0040689f /
// 0x00406a60..HealthKit.exe 0x00406abf = 0x00409240.. / 0x00409610.. (+0x2bb0), HealthKit.exe 0x00406bf0..HealthKit.exe 0x00406cbf = 0x004097b0.. (+0x2bc0)): GetMessageMap,
// the constructor, OnHelp, StopMusic, CreateAppFont and ExitInstance are identical to Health Kit's (0x004066a0 / 0x004066b0 / 0x00406800
// / 0x00406a60 / HealthKit.exe 0x00406bf0 / 0x00406c30) modulo relocated dwords and call targets; PlayMusic = Health Kit's 0x00406a90 except the sound
// id "kits" 0x7374696b ("kith" there); RegisterTool = Health Kit's 0x00406ac0 except the strings 0x194 / 0x195 (0x72 / 0x73 there), the
// tool number 4 (3 there, twice) and the ProgID "Science.OLE" 0x00416484; InitInstance = Health Kit's 0x004068a0 except the caption
// string 0x183 (0x6d there), the sheet (new 0xa0a8 CScienceSheet, constructor 0x00408220; 0x42e8 CHealthSheet there) and "kits" (the
// same 122 instructions; asserted hunks in the log).
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, OnHelp). Compiler-generated or inline
// MFC code, not reconstructed as source: 0x00409240 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x004093c0 / 0x004093d0 (constructor on 0x00416848) / 0x004093e0 (atexit registration through the CRT's atexit 0x004111d0) and its
// atexit destructor 0x004093f0 (with 0x0040942e / 0x00409442: ~CFont of m_font 0x00416910, CWinApp::~CWinApp MFC40 ordinal 721), the
// scalar deleting destructor 0x00409330 (the implicit destructor inlined: 0x0040938c / 0x004093a4), and the EH funclets 0x004092e9 /
// 0x004092f7 / 0x00409305 / 0x0040931d (constructor: m_font's ~CObject / ~CGdiObject / ~CFont, CWinApp), 0x004095d6 / 0x004095f1 /
// 0x00409605 (InitInstance: CObject::operator delete of the sheet / the sound manager, ~CString of the caption), 0x00409781 / 0x00409789
// / 0x0040979b (RegisterTool: the two CStrings, ~CRegistryHandler). Unlike Health Kit's span, this file does not end with CFont's inline
// copies (they sit in CWeightFont's file, queue 8, here).
// ORIGINAL BUG (reproduced, tested as such): InitInstance does not test the new SoundManager: a failed allocation stores NULL in
// g_soundManager and calls SetCacheSize / Play through it (the suite stubs both members on both sides, so scenario nomemat=2 records
// the calls on NULL instead of crashing). ORIGINAL QUIRKs: InitInstance stores the new sheet in m_sheet and m_pMainWnd before testing
// it, and a sheet whose CreateScienceSheet fails stays allocated and installed (FALSE is returned); StopMusic / PlayMusic do not test
// g_soundManager; RegisterTool returns TRUE whatever SetString returns; ExitInstance leaves m_sheet pointing at the deleted sheet. No
// uninitialised reads. (Resources, not code: string 0x195 is "Advanced monitoring", German "Sp\xe4tere Beobachtung".)
#include <windows.h>
#include "sciencekitapp.h"
#include "sciencesheet.h"
#include "registryhandler.h"
#include "soundmanager.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(CScienceKitApp)
// RE_HOOK(GetMessageMap, 0x00409250)
// RE_HOOK(CScienceKitApp, 0x00409260)
// RE_HOOK(OnHelp, 0x004093b0)
// RE_HOOK(InitInstance, 0x00409450)
// RE_HOOK(StopMusic, 0x00409610)
// RE_HOOK(PlayMusic, 0x00409640)
// RE_HOOK(RegisterTool, 0x00409670)
// RE_HOOK(CreateAppFont, 0x004097b0)
// RE_HOOK(ExitInstance, 0x004097f0)

// The one and only application object; MFC finds it through a global hook and
// calls InitInstance on it when the program starts.
CScienceKitApp theApp;  // 0x00416848

// Tells MFC where to look for commands this class does not handle itself: the
// standard CWinApp table.
static const AFX_MSGMAP* __stdcall CScienceKitApp_GetBaseMessageMap()  // 0x00409240
{
    return &CWinApp::messageMap;
}

// Message table: the only entry routes the F1 "help" command to the empty OnHelp.
// 0x00412cf8: ON_COMMAND(ID_HELP, OnHelp)
static const AFX_MSGMAP_ENTRY CScienceKitApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CScienceKitApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CScienceKitApp::messageMap = {&CScienceKitApp_GetBaseMessageMap, CScienceKitApp_messageEntries};

// Returns this class's message table (MFC message-routing boilerplate).
// 0x00409250
const AFX_MSGMAP* CScienceKitApp::GetMessageMap() const
{
    return &CScienceKitApp::messageMap;
}

// Constructor: no music playing yet (-1) and no main window yet.
// 0x00409260
CScienceKitApp::CScienceKitApp()
{
    m_music = -1;
    m_sheet = NULL;
}

// F1 / Help command: deliberately does nothing, so pressing F1 shows no help.
// 0x004093b0
void CScienceKitApp::OnHelp()
{
}

// Program start-up. Returns TRUE to keep running (the window is open), FALSE to
// quit straight away. Steps: start OLE, enable 3-D looking dialog controls,
// register/unregister mode if not started by the game, create the window,
// create the sound system and start the looping theme tune.
// 0x00409450
BOOL CScienceKitApp::InitInstance()
{
    if (!AfxOleInit()) {
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    // Old Windows 95 era call that gives dialog controls the grey "chiselled" look.
    Enable3dControls();

    // RunEmbedded / RunAutomated look at the command line for "/Embedding" or
    // "/Automation", which Windows adds when another program (here Creatures.exe)
    // asks OLE to start us. Neither present means a human ran the exe directly:
    // just refresh the registry and quit.
    if (RunEmbedded() == 0) {
        if (RunAutomated() == 0) {
            COleObjectFactory::UpdateRegistryAll(TRUE);
            RegisterTool();
            return FALSE;
        }
    }

    // Tell OLE "the Science.OLE object can now be created", so the game can
    // connect to us (see toolole.cpp).
    if (!COleObjectFactory::RegisterAll()) {
        AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        return FALSE;
    }

    if (CreateAppFont()) {
        // String resource 0x183 is the window title.
        CString caption;
        caption.LoadString(0x183);

        CScienceSheet* sheet = new CScienceSheet(caption, &m_font, NULL, 0);
        // Note: stored before the NULL test below (already flagged as an ORIGINAL QUIRK
        // in the file header).
        m_sheet = sheet;
        m_pMainWnd = sheet;

        if (sheet != NULL) {
            if (sheet->CreateScienceSheet()) {
                // The sound manager is a single global shared with the pages. Not checked for
                // NULL after "new" (the ORIGINAL BUG described in the header).
                if (g_soundManager == NULL)
                    g_soundManager = new SoundManager;
                // Keep up to 64 decoded sound effects in memory.
                g_soundManager->SetCacheSize(64);
                // 0x7374696b is the four letters "kits" packed into one number (read the bytes
                // backwards: 6b='k', 69='i', 74='t', 73='s'); the game's sound files are named
                // by such 4-letter codes. -1000 is the volume (DirectSound hundredths of a
                // decibel, so 10 dB quieter), 0 is the pan (centre) and TRUE means loop forever.
                // The handle of the playing sound is written to m_music so it can be stopped.
                g_soundManager->Play(0x7374696b, &m_music, -1000, 0, TRUE);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Stops the looping theme tune, if it is playing. Called when the game pauses
// the kit (for example when the kit window is hidden).
// 0x00409610
void CScienceKitApp::StopMusic()
{
    if (m_music != -1) {
        g_soundManager->Stop(m_music, FALSE);
        m_music = -1;
    }
}

// Starts the theme tune ("kits") again, looping. Called when the game resumes
// the kit. Does not check whether it is already playing.
// 0x00409640
void CScienceKitApp::PlayMusic()
{
    g_soundManager->Play(0x7374696b, &m_music, -1000, 0, TRUE);
}

// Writes this kit's entry into the game's registry key, so Creatures.exe can
// list it in its menu and knows how to start it. The value looks like
// "Science.OLE|<menu title>|<description>|4": the OLE name to create, two
// strings from the resources, and the tool number 4 (Science Kit's slot).
// 0x00409670
BOOL CScienceKitApp::RegisterTool()
{
    CRegistryHandler registry;
    // Opens the game's own key "Software\Gameware Development\Creatures 1\1.0",
    // both the per-user copy (created if missing) and the machine-wide copy
    // (see registryhandler.cpp). Fails if the machine-wide key does not exist.
    BOOL opened = registry.Open("Gameware Development", "Creatures 1", "1.0");

    if (opened) {
        CString title;
        CString description;
        char name[96];
        char value[192];

        title.LoadString(0x194);
        description.LoadString(0x195);
        wsprintf(name, "Tool%d", 4);
        wsprintf(value, "%s|%s|%s|%d", "Science.OLE", (LPCSTR)title, (LPCSTR)description, 4);
        // FALSE selects the per-user (HKEY_CURRENT_USER) copy of the key.
        registry.SetString(FALSE, name, value);
    }

    return opened != 0;
}

// Creates the small font used by all pages: MS Sans Serif, 12 pixels high and 6
// wide, normal weight. 0x26 is the "pitch and family" byte: variable pitch,
// Swiss (sans-serif) family. Returns FALSE if Windows could not make the font.
// 0x004097b0
BOOL CScienceKitApp::CreateAppFont()
{
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}

// Program shut-down: stop and delete the sound system, free the font, close and
// delete the main window, then let MFC finish its own clean-up.
// 0x004097f0
int CScienceKitApp::ExitInstance()
{
    if (g_soundManager != NULL) {
        if (m_music != -1)
            g_soundManager->Stop(m_music, FALSE);
        // Redundant second test: g_soundManager was already known to be non-NULL here.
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
