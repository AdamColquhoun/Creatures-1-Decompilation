// ---- Overview (plain English) ----
// The Score Kit program itself. Run by hand, it only registers itself (as the OLE server "Score.OLE" and
// as kit 8, "Tool8", in Creatures' registry key, so the game lists it in its kits menu) and quits. Run by
// the game through OLE, it opens the score window and plays the looping background tune "kitp".
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) application object
// (reconstruction; tick 6 scaffold, the reference bodies are refs/scorekitapp/ref.cpp). Class declaration: src/scorekitapp.h.
// Its message map written out (MFC 4.0, _AFXDLL; no runtime class record): ON_COMMAND(ID_HELP, OnHelp). Compiler-generated or inline
// MFC code, not reconstructed as source: 0x004048b0 _GetBaseMessageMap (the static function below), theApp's dynamic initializer
// 0x00404a30 / 0x00404a40 (constructor on 0x0040c660) / 0x00404a50 (atexit registration through the CRT's atexit 0x004099a0) and its
// atexit destructor 0x00404a60 (with 0x00404a9e / 0x00404ab2: ~CFont of m_font, CWinApp::~CWinApp MFC40 ordinal 721), the scalar
// deleting destructor 0x004049a0 (the implicit destructor inlined: 0x004049fc / 0x00404a14), the CFont scalar deleting destructor
// 0x00404ee0 (vtable 0x0040a9b8 slot 1; 0x00404f3f) and the out-of-line inline ~CFont 0x00404f50 (0x00404f97: ~CGdiObject 0x004013d0),
// and the EH funclets 0x00404959 / 0x00404967 / 0x00404975 / 0x0040498d (constructor: m_font's ~CObject / ~CGdiObject / ~CFont,
// CWinApp), 0x00404c43 / 0x00404c5e / 0x00404c72 (InitInstance: CObject::operator delete 0x00401320 of the sheet / the sound manager,
// ~CString of the caption), 0x00404d8b / 0x00404d93 / 0x00404da5 (RegisterTool: the two CStrings, ~CRegistryHandler).
#include <windows.h>
#include "scorekitapp.h"
#include "scoresheet.h"
#include "registryhandler.h"
#include "soundmanager.h"

#ifndef ID_HELP
#define ID_HELP 0xE146  // afxres.h (the F1 command)
#endif

// RE_CLASS(CScoreKitApp)
// RE_HOOK(GetMessageMap, 0x004048c0)
// RE_HOOK(CScoreKitApp, 0x004048d0)
// RE_HOOK(OnHelp, 0x00404a20)
// RE_HOOK(InitInstance, 0x00404ac0)
// RE_HOOK(RegisterTool, 0x00404c80)
// RE_HOOK(CreateAppFont, 0x00404db0)
// RE_HOOK(StopMusic, 0x00404df0)
// RE_HOOK(PlayMusic, 0x00404e20)
// RE_HOOK(ExitInstance, 0x00404e50)

CScoreKitApp theApp;  // 0x0040c660

// MFC message routing: unhandled commands go to CWinApp's table.
static const AFX_MSGMAP* __stdcall CScoreKitApp_GetBaseMessageMap()  // 0x004048b0
{
    return &CWinApp::messageMap;
}

// 0x0040a8e8: ON_COMMAND(ID_HELP, OnHelp)
// The one command handled: F1 help, routed to an empty handler (no help file).
static const AFX_MSGMAP_ENTRY CScoreKitApp_messageEntries[] = {
    {WM_COMMAND, CN_COMMAND, ID_HELP, ID_HELP, AfxSig_vv, (AFX_PMSG)&CScoreKitApp::OnHelp},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CScoreKitApp::messageMap = {&CScoreKitApp_GetBaseMessageMap, CScoreKitApp_messageEntries};

// Returns the message table above.
// 0x004048c0
const AFX_MSGMAP* CScoreKitApp::GetMessageMap() const
{
    return &CScoreKitApp::messageMap;
}

// Constructor (runs before WinMain, on the global theApp): no music handle yet, no window yet.
// 0x004048d0
CScoreKitApp::CScoreKitApp()
{
    m_music = -1;
    m_sheet = NULL;
}

// F1: deliberately does nothing.
// 0x00404a20
void CScoreKitApp::OnHelp()
{
}

// Program start. Initialises OLE; if the program was not launched by OLE (no /Embedding or /Automation
// on the command line), it writes its registration and returns FALSE (the program ends). Otherwise it
// registers its class factory (so the game's CreateDispatch("Score.OLE") reaches this process), builds the
// font, creates the score window and the sound player, and starts the music.
// 0x00404ac0
BOOL CScoreKitApp::InitInstance()
{
    if (!AfxOleInit()) {
        // String 100: the "OLE initialisation failed" message.
        AfxMessageBox(100, MB_OK, (UINT)-1);
        return FALSE;
    }

    Enable3dControls();

    if (!RunEmbedded() && !RunAutomated()) {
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

    CString caption;
    // String 0x6d: the window caption.
    caption.LoadString(0x6d);

    CScoreSheet* sheet = new CScoreSheet(caption, &m_font, NULL, 0);
    m_sheet = sheet;
    m_pMainWnd = sheet;

    if (sheet != NULL) {
        if (sheet->CreateScoreSheet()) {
            // 64 KB sound cache; then the looping tune "kitp" (0x7074696b is the four bytes 'k','i','t','p' read as a
            // little-endian number; the file is Sounds\kitp.wav) at volume -1000 (-10 dB), centre pan.
            if (g_soundManager == NULL)
                g_soundManager = new SoundManager;

            g_soundManager->SetCacheSize(64);
            g_soundManager->Play(0x7074696b, &m_music, -1000, 0, TRUE);
            return TRUE;
        }
    }

    return FALSE;
}

// Writes the kit's entry to the game's registry key: "Tool8" = "Score.OLE|<name>|<description>|8".
// The game reads these ToolN entries to know which kits exist, which OLE name starts each one and which
// applet slot it uses (8 is the slot the game's CScore::Notify sends score events to).
// Note: Open needs both the per-user and the machine-wide key; without the machine-wide one nothing is
// written. The value goes to the per-user key (machine = FALSE).
// 0x00404c80
BOOL CScoreKitApp::RegisterTool()
{
    CRegistryHandler registry;

    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    CString title;
    CString description;
    title.LoadString(0x6f);
    description.LoadString(0x70);

    char name[96];
    char value[192];
    wsprintf(name, "Tool%d", 8);
    wsprintf(value, "%s|%s|%s|%d", "Score.OLE", (LPCSTR)title, (LPCSTR)description, 8);
    registry.SetString(FALSE, name, value);

    return TRUE;
}

// Creates the application's 12-pixel "MS Sans Serif" font, used by the sheet and its pages.
// 0x00404db0
BOOL CScoreKitApp::CreateAppFont()
{
    // 0x26 = FF_SWISS | VARIABLE_PITCH | 4 (no named constant for the extra bit)
    return m_font.Attach(::CreateFont(12, 6, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, 0x26, "MS Sans Serif"));
}

// Stops the background tune (game paused).
// 0x00404df0
void CScoreKitApp::StopMusic()
{
    if (m_music != -1) {
        g_soundManager->Stop(m_music, FALSE);
        m_music = -1;
    }
}

// Starts the background tune again (game resumed). It does not check whether it is already playing.
// 0x00404e20
void CScoreKitApp::PlayMusic()
{
    g_soundManager->Play(0x7074696b, &m_music, -1000, 0, TRUE);
}

// Program end: stops the music, deletes the sound player and the font, destroys and deletes the window.
// 0x00404e50
int CScoreKitApp::ExitInstance()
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
        // The second NULL test is redundant (it is what the compiler kept of "delete m_sheet").
        if (m_sheet != NULL)
            delete m_sheet;
    }
    return CWinApp::ExitInstance();
}
