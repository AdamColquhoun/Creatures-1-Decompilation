// ---- Overview (plain English) ----
// Start-up and shut-down of the Health Kit program. InitInstance decides between two ways of being run:
// started by the game through OLE (it then builds the tabbed main window and starts the music), or
// started by hand (it then writes its registry entries so the game's kit menu shows "Health Kit", and
// exits). The music is stopped and restarted when the game is paused / resumed.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") application object CHealthKitApp (reconstruction; queue 16 App, queue groups 16-17
// prep 2026-12-12; invented class name). Class declaration: src/healthkitapp.h. Ported from applets/ownerskit's ownerskitapp.cpp (there
// from applets/breederskit's breederskitapp.cpp) and checked against HealthKit.exe's own bytes (archive/match/verify_ported_g16_17.py ->
// archive/logs/verify-ported-g16-17.log; Owner's Kit's span 0x00409ec0..0x0040a4ef = this span 0x00406690..0x00406cbf, one delta -0x3830;
// Breeder's Kit's 0x00405400..0x00405aef = 0x00406690..0x00406d7f, +0x1290): GetMessageMap, the constructor, OnHelp, StopMusic,
// CreateAppFont and ExitInstance are identical to Owner's Kit's (0x00409ed0 / 0x00409ee0 / 0x0040a030 / 0x0040a290 / 0x0040a420 /
// 0x0040a460) and Breeder's Kit's (0x00405410 / 0x00405420 / 0x00405570 / 0x004057d0 / 0x00405960 / 0x004059a0) modulo relocated dwords
// and call targets; PlayMusic = Owner's Kit's 0x0040a2c0 except the sound id "kith" 0x6874696b ("kito" there); RegisterTool = Owner's
// Kit's 0x0040a2f0 except the strings 0x72 / 0x73 (0x76 / 0x77 there), the tool number 3 (2 there, twice) and the ProgID "Health.OLE"
// 0x004162a8; InitInstance = Owner's Kit's 0x0040a0d0 except the caption string 0x6d (0x70 there), the sheet (new 0x42e8 CHealthSheet,
// constructor 0x0040fe50; 0xb74 COwnerSheet there) and "kith".
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, OnHelp). Compiler-generated or inline
// MFC code, not reconstructed as source: 0x00406690 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x00406810 / 0x00406820 (constructor on 0x00416848) / 0x00406830 (atexit registration through the CRT's atexit 0x00410fa0) and its
// atexit destructor 0x00406840 (with 0x0040687e / 0x00406892: ~CFont 0x00406d30 of m_font 0x00416910, CWinApp::~CWinApp MFC40 ordinal
// 721), the scalar deleting destructor 0x00406780 (the implicit destructor inlined: 0x004067dc / 0x004067f4), and the EH funclets
// 0x00406739 / 0x00406747 / 0x00406755 / 0x0040676d (constructor: m_font's ~CObject 0x00401390 / ~CGdiObject 0x00401460 / ~CFont
// 0x00406d30, CWinApp), 0x00406a23 / 0x00406a3e / 0x00406a52 (InitInstance: CObject::operator delete 0x004013b0 of the sheet / the
// sound manager, ~CString of the caption), 0x00406bcb / 0x00406bd3 / 0x00406be5 (RegisterTool: the two CStrings, ~CRegistryHandler).
// As in Breeder's Kit's span (not Owner's Kit's), the file ends with CFont's inline scalar deleting destructor 0x00406cc0 and destructor
// 0x00406d30 (vptr 0x004129b0; funclets 0x00406d1f / 0x00406d77: ~CGdiObject 0x00401460).
// ORIGINAL BUG (reproduced, tested as such): InitInstance does not test the new SoundManager: a failed allocation stores NULL in
// g_soundManager and calls SetCacheSize / Play through it (the suite stubs both members on both sides, so scenario nomemat=2 records
// the calls on NULL instead of crashing). ORIGINAL QUIRKs: InitInstance stores the new sheet in m_sheet and m_pMainWnd before testing
// it, and a sheet whose CreateHealthSheet fails stays allocated and installed (FALSE is returned); StopMusic / PlayMusic do not test
// g_soundManager; RegisterTool returns TRUE whatever SetString returns; ExitInstance leaves m_sheet pointing at the deleted sheet. No
// uninitialised reads. (Resources, not code: the German string table holds the French "Kit sant\xe9" / "Monitorage initial" for 0x72 /
// 0x73.)
#include <windows.h>
#include "healthkitapp.h"
#include "healthsheet.h"
#include "registryhandler.h"
#include "soundmanager.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(CHealthKitApp)
// RE_HOOK(GetMessageMap, 0x004066a0)
// RE_HOOK(CHealthKitApp, 0x004066b0)
// RE_HOOK(OnHelp, 0x00406800)
// RE_HOOK(InitInstance, 0x004068a0)
// RE_HOOK(StopMusic, 0x00406a60)
// RE_HOOK(PlayMusic, 0x00406a90)
// RE_HOOK(RegisterTool, 0x00406ac0)
// RE_HOOK(CreateAppFont, 0x00406bf0)
// RE_HOOK(ExitInstance, 0x00406c30)

CHealthKitApp theApp;  // 0x00416848

// MFC plumbing: tells the message map machinery that unhandled messages go to CWinApp's own table.
static const AFX_MSGMAP* __stdcall CHealthKitApp_GetBaseMessageMap()  // 0x00406690
{
    return &CWinApp::messageMap;
}

// The message map: F1 (ID_HELP) goes to OnHelp, which does nothing, so there is no help file.
// 0x004128e0: ON_COMMAND(ID_HELP, OnHelp)
static const AFX_MSGMAP_ENTRY CHealthKitApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CHealthKitApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CHealthKitApp::messageMap = {&CHealthKitApp_GetBaseMessageMap, CHealthKitApp_messageEntries};

// MFC plumbing: returns this class's message table.
// 0x004066a0
const AFX_MSGMAP* CHealthKitApp::GetMessageMap() const
{
    return &CHealthKitApp::messageMap;
}

// Constructor: no music playing yet (-1) and no main window yet.
// 0x004066b0
CHealthKitApp::CHealthKitApp()
{
    m_music = -1;
    m_sheet = NULL;
}

// F1 handler: deliberately empty, which switches off MFC's default help.
// 0x00406800
void CHealthKitApp::OnHelp()
{
}

// Program start. Sets up OLE; if the game launched us (embedded / automated), registers the OLE class
// factory, creates the font and the main window (the property sheet) and starts the looping music.
// Otherwise it only (re)registers the OLE server and the kit-menu entry, then returns FALSE to quit.
// 0x004068a0
BOOL CHealthKitApp::InitInstance()
{
    if (!AfxOleInit()) {
        // string 100: the "OLE initialization failed" message
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    // Started by Creatures.exe through OLE ("/Embedding" or "/Automation" on the command line).
    if (RunEmbedded() || RunAutomated()) {
        if (!COleObjectFactory::RegisterAll()) {
            AfxMessageBox("Could not register OLE factories", MB_OK, 0);
        } else if (CreateAppFont()) {
            // string 0x6d: the first window caption ("Please wait..." in the English string table)
            CString caption;
            caption.LoadString(0x6d);

            CHealthSheet* sheet = new CHealthSheet(caption, &m_font, NULL, 0);
            m_sheet = sheet;
            m_pMainWnd = sheet;

            if (sheet != NULL) {
                if (sheet->CreateHealthSheet()) {
                    if (g_soundManager == NULL)
                        g_soundManager = new SoundManager;

                    // 64 KB sample cache; then loop "kith" (the Health Kit tune) at volume -1000
                    // (DirectSound hundredths of a decibel, i.e. 10 dB quieter), centred, looping.
                    g_soundManager->SetCacheSize(64);
                    g_soundManager->Play(0x6874696b, &m_music, -1000, 0, TRUE);
                    return TRUE;
                }
            }
        }
    } else {
        // Started by hand: write the OLE server registration and the game's "Tool3" entry, then quit.
        COleObjectFactory::UpdateRegistryAll(TRUE);
        RegisterTool();
    }

    return FALSE;
}

// Stops the background music (called by the sheet when the game is paused).
// 0x00406a60
void CHealthKitApp::StopMusic()
{
    if (m_music != -1) {
        g_soundManager->Stop(m_music, FALSE);
        m_music = -1;
    }
}

// Starts the looping background music again (called when the game is resumed).
// Note: it does not check whether the tune is already playing; see R-HLT-02 in propsheet.cpp for a
// sequence where it is started twice and the first copy can no longer be stopped.
// 0x00406a90
void CHealthKitApp::PlayMusic()
{
    // 0x6874696b: bytes 6b 69 74 68 = "kith" (Owner's Kit uses "kito", 0x6f74696b)
    g_soundManager->Play(0x6874696b, &m_music, -1000, 0, TRUE);
}

// Writes the kit's entry into the game's registry key HKCU\SOFTWARE\Gameware Development\Creatures 1\1.0
// as value "Tool3" = "Health.OLE|<title>|<description>|3". The game reads Tool0..Tool19 at start-up
// to build its kit menu and toolbar; 3 is the toolbar picture number.
// 0x00406ac0
BOOL CHealthKitApp::RegisterTool()
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    CString title;
    CString description;
    title.LoadString(0x72);
    description.LoadString(0x73);

    char name[96];
    char value[192];
    wsprintf(name, "Tool%d", 3);
    wsprintf(value, "%s|%s|%s|%d", "Health.OLE", (LPCSTR)title, (LPCSTR)description, 3);
    registry.SetString(FALSE, name, value);
    return TRUE;
}

// Creates the 12-pixel "MS Sans Serif" font that the sheet and its pages use.
// 0x00406bf0
BOOL CHealthKitApp::CreateAppFont()
{
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}

// Program end: stops the music, deletes the sound manager, the font and the main window.
// 0x00406c30
int CHealthKitApp::ExitInstance()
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
