// ---- Overview (plain English) ----
// The "Brain activity" tab. On first display it:
//   1. asks the game for the lobes ("dde: lobe,endm" in a mode-1 holder). The game's reply is binary:
//      a count byte, then 5 bytes per lobe (x, y, width, height on the 64 x 64 neuron map, and the
//      lobe's flags), then 0xff (game macro.cpp, DdeCommand 'lobe');
//   2. turns its macro holder into a mode-2 holder ("ask the brain") and loads "inst,setv var0 1,endm",
//      meant to set VAR0 = 1, which would make the game report each neuron's STATE (game brain.cpp,
//      CBrain::Query). In fact a mode-2 holder never runs its script (see R-HLT-20 below);
//   3. loads six lobe sprites ("Lobes.spr", 8 brightness frames each).
// Then once a second the game replies with three characters per active neuron: x + '0', y + '0' and
// value / 16 + '0' (the value being the neuron's output, since VAR0 stays 0). The page sums the values inside each lobe's rectangle, averages them, and draws the
// lobe's sprite in the matching brightness at a fixed spot on the brain picture.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") "Brain activity" page
// CScannerPage (reconstruction; queues 24 / 25 = CScannerPage A / B, queue groups 24-25 prep 2026-12-12), written from HealthKit.exe's own
// bytes (archive/match/verify_ported_g24_25.py -> archive/logs/verify-ported-g24-25.log). Masked byte-identical to sibling code (only call
// targets / relocated dwords / one displacement differ): CreateObject / GetRuntimeClass / GetMessageMap (Owner's Kit's CPhotoPage head,
// CreateObject's size immediate aside), OnPaint (Owner's Kit's COwnerPage::OnPaint), OnPaletteChanged / OnQueryNewPalette (CPhotoPage's;
// m_picture's displacement aside), OnSetFont (Funeral Kit's CGravePage's), SaveSettings (Breeder's Kit's CPregnancyPage's), InitPage
// (CPhotoPage's), OnKillActive / OnSetActive (CPhotoPage's), Unused5 (CStatePage::Unused5), OnCmdClose (Owner's Kit's CCertificatePage's):
// 12 members. The same shape modulo displacements / call targets: StopTimer / TogglePause / Setup / OnTimer (CStatePage's), ClearDisplay /
// ClearPicture / ReloadScript (CPhotoPage::InitPictures), OnCreate / OnDestroy (Breeder's Kit's CPregnancyPage's, adapted), LoadSpriteFile
// / LoadLobeSprites / SaveSpriteFile (CPregnancyPage's, six sprites). NEW (read end to end): the constructor / destructor, DoDataExchange,
// OnInitDialog, InitInterval, LoadLobes, SaveBackground, RestoreBackground, ClearActivity, UpdateDisplay, ReadActivity, RedrawPicture,
// LoadLobeScript, LoadLobeBitmaps, SaveLobeSprites. UNREFERENCED in HealthKit.exe: ClearDisplay, InitPage, ReloadScript, Unused5,
// LoadLobeBitmaps, LoadLobeSprites, SaveLobeSprites, SaveSpriteFile.
// Class declaration (members, constructor / destructor layout): src/scannerpage.h.
// IMPLEMENT_DYNCREATE(CScannerPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x0040adc0 _GetBaseClass and 0x0040ae00 _GetBaseMessageMap (the static functions below), 0x0040add0
// / 0x0040ade0 the AFX_CLASSINIT initializer (static object 0x00416984), 0x0040b020 the scalar deleting destructor, the inline CSize() /
// CPoint() copies 0x0040c0b0 / 0x0040c0c0, the EH funclets (CreateObject 0x0040adb5; constructor 0x0040afbe..0x0040b018; destructor
// 0x0040b0ac..0x0040b0f8; LoadSpriteFile 0x0040b6af..0x0040b6d9; LoadLobeSprites 0x0040bd4e..0x0040bd78; SaveLobeSprites
// 0x0040beb9..0x0040bee3; SaveSpriteFile 0x0040c06e..0x0040c098). The constructor's unwind funclet 0x0040afe8 passes 6 (not 0x28) as the
// element size to the `vector destructor iterator' (compiler code; reached only when a member constructor throws).
// The base handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default(); CWnd::SetFont = SendMessage(
// WM_SETFONT, GetSafeHandle(), bRedraw); CWnd::GetClientRect / SetTimer / KillTimer = the USER32 calls on m_hWnd; CWnd::GetSafeHwnd =
// this ? m_hWnd : NULL; CArchive's << / >> of WORD / DWORD expanded inline (FillBuffer / Flush when the buffer is short).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result (0 fails the creation);
// OnInitDialog returns TRUE when the picture's Create fails (no timer, m_timerRunning unchanged) and ignores SaveBackground's / LoadLobes'
// / InitInterval's results (m_interval stays unset when InitInterval fails); InitInterval / SaveSettings test &m_pSheet->m_registry;
// LoadLobes replaces m_macro with InitMacro(2)'s result; m_lobeFrame and m_running are written, never read; RedrawPicture's client
// rectangle is unused; LoadLobeSprites / SaveLobeSprites name the error "Can not create data file." for a read too.
// ORIGINAL BUGs: LoadLobes, UpdateDisplay and ReadActivity trust the reply (no range checks: a lobe rectangle or a digit triple outside
// 0..63 indexes past m_activity; ReadActivity reads a triple's second / third character past a terminating NUL); UpdateDisplay divides by
// the lobe's area unchecked (width or height 0 with flag bit 0 clear: division by zero); SaveSpriteFile writes the archive even when the
// file did not open; LoadSpriteFile's failed allocation leaves m_bitsSize set.
// Uninitialised reads: the constructor leaves m_timer, m_timerRunning (until Setup), m_interval, m_paused and the lobe tables unset; the
// suite gives each an explicit value.
#include <windows.h>
#include <string.h>
#include "scannerpage.h"
#include "healthsheet.h"
#include "dib.h"

// RE_CLASS(CScannerPage)
// RE_HOOK(CreateObject, 0x0040ad50)
// RE_HOOK(GetRuntimeClass, 0x0040adf0)
// RE_HOOK(GetMessageMap, 0x0040ae10)
// RE_HOOK(CScannerPage, 0x0040ae20)
// RE_HOOK(~CScannerPage, 0x0040b040)
// RE_HOOK(DoDataExchange, 0x0040b100)
// RE_HOOK(OnCreate, 0x0040b120)
// RE_HOOK(OnDestroy, 0x0040b1a0)
// RE_HOOK(OnSetFont, 0x0040b210)
// RE_HOOK(OnInitDialog, 0x0040b220)
// RE_HOOK(StopTimer, 0x0040b2e0)
// RE_HOOK(OnPaint, 0x0040b310)
// RE_HOOK(OnPaletteChanged, 0x0040b320)
// RE_HOOK(OnQueryNewPalette, 0x0040b330)
// RE_HOOK(Setup, 0x0040b340)
// RE_HOOK(InitInterval, 0x0040b3a0)
// RE_HOOK(SaveSettings, 0x0040b3c0)
// RE_HOOK(LoadLobes, 0x0040b3e0)
// RE_HOOK(LoadSpriteFile, 0x0040b4e0)
// RE_HOOK(SaveBackground, 0x0040b6f0)
// RE_HOOK(RestoreBackground, 0x0040b750)
// RE_HOOK(ClearDisplay, 0x0040b790)
// RE_HOOK(TogglePause, 0x0040b7a0)
// RE_HOOK(ClearPicture, 0x0040b7c0)
// RE_HOOK(InitPage, 0x0040b7d0)
// RE_HOOK(ClearActivity, 0x0040b7e0)
// RE_HOOK(ReloadScript, 0x0040b800)
// RE_HOOK(UpdateDisplay, 0x0040b810)
// RE_HOOK(ReadActivity, 0x0040b910)
// RE_HOOK(RedrawPicture, 0x0040b990)
// RE_HOOK(LoadLobeScript, 0x0040b9c0)
// RE_HOOK(OnKillActive, 0x0040bad0)
// RE_HOOK(OnSetActive, 0x0040bae0)
// RE_HOOK(Unused5, 0x0040baf0)
// RE_HOOK(OnTimer, 0x0040bb00)
// RE_HOOK(LoadLobeBitmaps, 0x0040bb40)
// RE_HOOK(LoadLobeSprites, 0x0040bbe0)
// RE_HOOK(SaveLobeSprites, 0x0040bd80)
// RE_HOOK(SaveSpriteFile, 0x0040bef0)
// RE_HOOK(OnCmdClose, 0x0040c0a0)

// MFC plumbing (IMPLEMENT_DYNCREATE / BEGIN_MESSAGE_MAP written out): type record and message table.
static CRuntimeClass* __stdcall CScannerPage_GetBaseClass()  // 0x0040adc0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CScannerPage::classCScannerPage = {
    "CScannerPage", sizeof(CScannerPage), 0xFFFF, &CScannerPage::CreateObject, &CScannerPage_GetBaseClass, NULL};  // 0x00416560
static const AFX_CLASSINIT _init_CScannerPage(RUNTIME_CLASS(CScannerPage));

static const AFX_MSGMAP* __stdcall CScannerPage_GetBaseMessageMap()  // 0x0040ae00
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// message map 0x00412e98 (entries 0x00412ea0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_PAINT, ON_WM_PALETTECHANGED,
// ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x463, OnCmdClose)
static const AFX_MSGMAP_ENTRY CScannerPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CScannerPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CScannerPage::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CScannerPage::OnTimer},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CScannerPage::OnPaint},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CScannerPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CScannerPage::OnQueryNewPalette},
    {WM_COMMAND, 0, 0x463, 0x463, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CScannerPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CScannerPage::messageMap = {&CScannerPage_GetBaseMessageMap, CScannerPage_messageEntries};

// MFC plumbing: creates an object for the run-time class system.
// 0x0040ad50
CObject* __stdcall CScannerPage::CreateObject()
{
    return new CScannerPage;
}

// MFC plumbing: run-time type information.
// 0x0040adf0
CRuntimeClass* CScannerPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CScannerPage::classCScannerPage;
}

// MFC plumbing: this class's message table.
// 0x0040ae10
const AFX_MSGMAP* CScannerPage::GetMessageMap() const
{
    return &CScannerPage::messageMap;
}

// Constructor: clears the pointers and sets the fixed screen positions of the six lobe sprites on the
// brain picture (the order of these stores is the compiler's).
// 0x0040ae20
CScannerPage::CScannerPage() : CPropertyPage(CScannerPage::IDD)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptLoaded = FALSE;
    m_pFont = NULL;
    m_savedBits = NULL;
    m_nextTimerId = 1;
    m_drawPos[0].x = 18;
    m_drawPos[0].y = 6;
    m_drawPos[1].x = 172;
    m_drawPos[2].x = 199;
    m_drawPos[2].y = 116;
    m_drawPos[3].x = 103;
    m_drawPos[3].y = 124;
    m_drawPos[4].y = 149;
    m_drawPos[5].x = 9;
    m_drawPos[5].y = 72;
    m_pBits = NULL;
    m_drawPos[1].y = 25;
    m_drawPos[4].x = 25;
}

// Destructor: the members clean up after themselves.
// 0x0040b040
CScannerPage::~CScannerPage()
{
}

// Connects the dialog's picture frame (control 0x3fb) to m_frame.
// 0x0040b100
void CScannerPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x3fb, m_frame);
}

// WM_CREATE: gets a mode-1 (run now, reply with text) macro holder from the game and sets the font.
// 0x0040b120
int CScannerPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL) {
        return -1;
    }
    if ((int)Default() == -1) {
        return -1;
    }
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0) {
        return -1;
    }
    if (m_pFont != NULL) {
        ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    }
    return 0;
}

// WM_DESTROY: kills the timer and frees the sprite pixels and the background copy.
// 0x0040b1a0
void CScannerPage::OnDestroy()
{
    if (m_timer != 0)
        KillTimer(m_timer);
    if (m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
    if (m_savedBits != NULL) {
        delete m_savedBits;
        m_savedBits = NULL;
    }
    SaveSettings();
    m_title.Empty();
    Default();
}

// Font hook: always uses the sheet's font.
// 0x0040b210
void CScannerPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// First display of the tab: creates the brain picture, keeps a clean copy of it, asks the game for the
// lobes, starts the 1-second timer and loads the brain-activity script.
// 0x0040b220
BOOL CScannerPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_paused = m_pSheet->IsSheetPaused();
    RECT rect;
    ::GetClientRect(m_frame.m_hWnd, &rect);
    if (!m_picture.Create(&m_frame, rect, "Lobes.bmp", 0x474, 1, NULL))
        return TRUE;
    SaveBackground();
    LoadLobes();
    InitInterval();
    m_timer = SetTimer(m_nextTimerId++, m_interval, NULL);
    m_timerRunning = TRUE;
    LoadLobeScript();
    return TRUE;
}

// Stops the timer (window closing).
// 0x0040b2e0
void CScannerPage::StopTimer()
{
    if (m_timerRunning) {
        ::KillTimer(m_hWnd, m_timer);
        m_timerRunning = FALSE;
    }
}

// WM_PAINT: default painting.
// 0x0040b310
void CScannerPage::OnPaint()
{
    CPropertyPage::OnPaint();
}

// Another window changed the system palette: re-apply ours (unless we caused it).
// 0x0040b320
void CScannerPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// Realises the picture's palette.
// 0x0040b330
BOOL CScannerPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by the sheet before the page is added: remembers the sheet, the tab title and the font.
// 0x0040b340
BOOL CScannerPage::Setup(CHealthSheet* sheet, LPCSTR title, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.hIcon = NULL;
    m_psp.dwFlags |= PSP_USEHICON;
    m_pFont = font;
    m_timerRunning = FALSE;
    return TRUE;
}

// The update interval: always 1000 ms (the registry test is always true).
// 0x0040b3a0
BOOL CScannerPage::InitInterval()
{
    if (&m_pSheet->m_registry == NULL)
        return FALSE;
    m_interval = 1000;
    return TRUE;
}

// Placeholder for saving settings: a do-nothing test.
// 0x0040b3c0
BOOL CScannerPage::SaveSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// Asks the game where the brain's lobes are on its 64 x 64 neuron map ("dde: lobe,endm") and stores
// up to six of them. Then switches to a mode-2 holder for the activity requests and loads the sprites.
// 0x0040b3e0
BOOL CScannerPage::LoadLobes()
{
    if (!m_pSheet->LoadScript(m_macro, "dde: lobe,endm"))
        return FALSE;

    // The reply is binary: count, then x, y, width, height, flags per lobe, then 0xff. The game reports
    // its length as count * 4 + 1 (game bug R-GC-15) and zeroes the last reported byte; for the first
    // six lobes the kit reads only bytes 1..30, which stays inside that shortened length when the brain
    // has at least eight lobes (all bytes are still written to the buffer; only byte count * 4 is
    // zeroed). With fewer lobes that byte falls inside the data used here: with exactly six lobes it is
    // the fifth lobe's height. No creature selected: the game's 'lobe' code uses TARG unchecked (R-HLT-05).
    if (!m_pSheet->RequestReply(m_macro))
        return FALSE;

    const BYTE* p = (const BYTE*)m_pSheet->m_reply;
    BYTE first = *p;
    UINT count = first;
    // at most six lobes are kept (the picture has six regions); a brain with more lobes (the standard
    // norn genome has nine) has the rest ignored
    if (5 < first)
        count = 6;

    if (count != 0)
    {
        p = p + 1;
        int i = 0;
        do
        {
            int next = i + 1;
            m_lobePos[i].x = p[0];
            m_lobePos[i].y = p[1];
            m_lobeSize[i].cx = p[2];
            m_lobeSize[i].cy = p[3];
            m_lobeFlags[i] = p[4];
            m_lobeArea[i] = m_lobeSize[i].cx * m_lobeSize[i].cy;
            p += 5;
            i = next;
        } while (i < (int)count);
    }

    // mode 2: each request makes the game list the active neurons of TARG (CMacroHolder::AskBrain); TARG is
// fixed now to the currently selected creature (see R-HLT-21 at ReadActivity)
    m_macro = m_pSheet->InitMacro(2, m_macro);
    if (m_macro == 0)
        return FALSE;

    return LoadSpriteFile();
}

// Loads "Lobes.spr": a frame-count WORD, the total pixel size, then six frame sets (one per lobe) whose
// pixels all go into one block.
// 0x0040b4e0
BOOL CScannerPage::LoadSpriteFile()
{
    CFile file;
    CFileException e;
    char name[0x40] = "Lobes.spr";
    if (!file.Open(name, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        return FALSE;
    }
    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    WORD count;
    ar >> count;
    ar >> m_bitsSize;
    BYTE* pBits = new BYTE[m_bitsSize];
    m_pBits = pBits;
    if (pBits == NULL)
        return FALSE;
    for (int i = 0; i < 6; i++) {
        m_lobes[i].SerializeFrames(ar, pBits);
        pBits += m_lobes[i].m_bitsSize;
    }
    ar.Flush();
    file.Close();
    return TRUE;
}

// Keeps a copy of the clean brain picture (to wipe the old lobe drawings each second).
// 0x0040b6f0
BOOL CScannerPage::SaveBackground()
{
    CDIB* pDIB = m_picture.m_pDIB;
    m_savedSize = pDIB->m_pBMI->bmiHeader.biSizeImage;
    m_savedBits = new BYTE[m_savedSize];
    if (m_savedBits == NULL)
        return FALSE;
    memcpy(m_savedBits, pDIB->m_pBits, m_savedSize);
    return TRUE;
}

// Copies the clean picture back over the drawing.
// 0x0040b750
BOOL CScannerPage::RestoreBackground()
{
    if (m_savedBits == NULL)
        return FALSE;

    DWORD size = m_savedSize;
    DWORD* src = (DWORD*)m_savedBits;
    DWORD* dst = (DWORD*)m_picture.m_pDIB->m_pBits;

    for (DWORD n = size >> 2; n != 0; n--)
    {
        *dst = *src;
        src++;
        dst++;
    }
    for (size = size & 3; size != 0; size--)
    {
        *(BYTE*)dst = *(BYTE*)src;
        src = (DWORD*)((BYTE*)src + 1);
        dst = (DWORD*)((BYTE*)dst + 1);
    }
    return TRUE;
}

// Wipes the picture. Dead code: nothing calls it.
// 0x0040b790
BOOL CScannerPage::ClearDisplay()
{
    ClearPicture();
    return TRUE;
}

// Flips this page's pause flag (the timer does nothing while paused).
// 0x0040b7a0
void CScannerPage::TogglePause()
{
    m_paused = !m_paused;
    m_running = !m_paused;
}

// Wipes the picture (restores the clean copy).
// 0x0040b7c0
BOOL CScannerPage::ClearPicture()
{
    RestoreBackground();
    return TRUE;
}

// Empty placeholder. Dead code.
// 0x0040b7d0
BOOL CScannerPage::InitPage()
{
    return TRUE;
}

// Clears the 64 x 64 activity map.
// 0x0040b7e0
BOOL CScannerPage::ClearActivity()
{
    memset(m_activity, 0, sizeof(m_activity));
    return TRUE;
}

// Reloads the activity script. Dead code: nothing calls it.
// 0x0040b800
BOOL CScannerPage::ReloadScript()
{
    LoadLobeScript();
    return TRUE;
}

// One timer tick: reads the activity, then for each of the six lobes averages the activity over the
// lobe's rectangle (unless its flag bit 0 says "use the plain sum"), halves it (rounded) to pick a
// brightness frame, draws that frame and finally copies the picture to the screen.
// 0x0040b810
void CScannerPage::UpdateDisplay()
{
    if (ReadActivity() != 0) {
        int i = 0;
        do {
            int sum = 0;
            int x = m_lobePos[i].x;
            if (x < m_lobeSize[i].cx + x) {
                int y0 = m_lobePos[i].y;
                int rowBase = x << 6;
                int rows = (m_lobeSize[i].cx + x) - x;
                int y = y0;
                do {
                    for (; y < m_lobeSize[i].cy + y0; y = y + 1) {
                        sum = sum + (UINT)((BYTE*)m_activity)[rowBase + y];
                    }
                    rowBase = rowBase + 0x40;
                    rows = rows - 1;
                    y = y0;
                } while (rows != 0);
            }
            if ((m_lobeFlags[i] & 1) == 0) {
                sum = sum / m_lobeArea[i];
            }
            // (sum + 1) >> 1: the average state level 0..15 becomes a frame number 0..8.
            // REVIEW-QUIRK R-HLT-10: the lobe sprites have 8 frames (0..7; the game folder's Lobes.spr has 8 per
            // lobe), so a lobe whose neurons are all at the highest level (average 15) asks for frame 8, which
            // CPhasedSprite::Draw silently skips: the busiest possible lobe is drawn like an idle one (no glow).
            // With flag bit 0 set the plain sum is used and almost any activity overshoots the frame range.
            sum = sum + 1 >> 1;
            m_lobeFrame[i] = sum;
            m_lobes[i].Draw(m_picture.m_pDIB, TRUE, &m_drawPos[i], NULL, sum);
            i = i + 1;
        } while (i < 6);
        RedrawPicture();
    }
}

// Asks the game for the brain activity and fills the 64 x 64 map: the reply holds three characters per
// active neuron, x + '0', y + '0' and its level / 16 + '0' (neurons at 0 are left out). The level is the
// neuron's output, not its state (R-HLT-20). Characters are not range-checked: a reply character below
// '0' or x / y of 64 or more would write outside the map, but the game's brain grid fits 64 x 64.
// REVIEW-BUG R-HLT-21: the game answers for the holder's TARG, which it set to the creature selected at
// the moment the holder was created (LoadLobes, the first time this tab is shown) and never updates:
// AskBrain does not reset the macro, and nothing here recreates the holder when the player selects
// another creature (CHealthSheet::OnNewSubject is empty). So after a change of creature the brain shown
// is still the first creature's, under the new creature's name. If that first creature is later removed
// from the world, the game reads its brain through a stale pointer and may crash.
// 0x0040b910
BOOL CScannerPage::ReadActivity()
{
    if (m_scriptLoaded == 0 || !m_pSheet->RequestReply(m_macro))
        return FALSE;
    ClearActivity();
    ClearPicture();
    const char* p = (const char*)m_pSheet->m_reply;
    while (*p != '\0') {
        BYTE x = (BYTE)(p[0] - '0');
        BYTE y = (BYTE)(p[1] - '0');
        BYTE v = (BYTE)(p[2] - '0');
        ((BYTE*)m_activity)[x * 64 + y] = v;
        p += 3;
    }
    return TRUE;
}

// Copies the picture to the screen.
// 0x0040b990
void CScannerPage::RedrawPicture()
{
    RECT rect;
    ::GetClientRect(m_frame.m_hWnd, &rect);
    m_picture.Draw(NULL, 0, 0);
}

// Builds and loads the script "inst,setv var0 1,endm". The intent: set the holder's variable VAR0 to 1,
// which the game's brain report reads to choose "neuron state" (0 = the neurons' output, 2..4 dendrite
// figures; game brain.cpp, CBrain::Query).
// REVIEW-QUIRK R-HLT-20: the script never runs. In a mode-2 holder the game's RequestMacro goes to
// CMacroHolder::AskBrain, which only calls the brain's Query with VAR0 / VAR1; LoadMacro (LoadScript
// here) only stores the text (game sfcole.cpp / macroholder.cpp). VAR0 therefore keeps the 0 it got when
// the holder was made, and the page shows the neurons' OUTPUT levels, not their states. Both are 0..255
// activity figures, so the display still looks plausible.
// 0x0040b9c0
BOOL CScannerPage::LoadLobeScript()
{
    if (m_macro == 0) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    char line[0x60] = {0};
    char script[0x1000] = {0};
    wsprintf(script, "inst,");
    wsprintf(line, "setv var0 %d,", 1);
    strcat(script, line);
    strcat(script, "endm");
    m_scriptLoaded = m_pSheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Tab is being left: default behaviour.
// 0x0040bad0
BOOL CScannerPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Tab is being shown: default behaviour.
// 0x0040bae0
BOOL CScannerPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Empty function with five unused arguments. Dead code.
// 0x0040baf0
void CScannerPage::Unused5(UINT a, UINT b, UINT c, UINT d, UINT e)
{
}

// WM_TIMER: the 1-second tick updates the brain picture unless the page is paused.
// 0x0040bb00
void CScannerPage::OnTimer(UINT nIDEvent)
{
    if (GetSafeHwnd() == NULL) {
        StopTimer();
        return;
    }
    if (m_timer == nIDEvent) {
        if (!m_paused)
            UpdateDisplay();
    } else {
        Default();
    }
}

// Loads the lobe sprites from 48 separate bitmaps "lobe<i>_<frame>.bmp". Dead code: a developer tool
// for building the sprite files; nothing calls it.
// 0x0040bb40
BOOL CScannerPage::LoadLobeBitmaps()
{
    if (!m_lobes[0].LoadFrames("lobe0", 8))
        return FALSE;
    if (!m_lobes[1].LoadFrames("lobe1", 8))
        return FALSE;
    if (!m_lobes[2].LoadFrames("lobe2", 8))
        return FALSE;
    if (!m_lobes[3].LoadFrames("lobe3", 8))
        return FALSE;
    if (!m_lobes[4].LoadFrames("lobe4", 8))
        return FALSE;
    if (!m_lobes[5].LoadFrames("lobe5", 8))
        return FALSE;
    return TRUE;
}

// Loads six per-lobe sprite files "Lobe_<i>.spr". Dead code.
// 0x0040bbe0
BOOL CScannerPage::LoadLobeSprites()
{
    CFile file;
    CFileException e;
    char name[0x40];

    m_bitsSize = 0;
    for (int i = 0; i < 6; i++) {
        wsprintf(name, "Lobe_%d.spr", i);
        if (!file.Open(name, CFile::modeRead, &e)) {
            if (!e.ReportError(MB_OK, 0))
                AfxMessageBox("Can not create data file.", MB_OK, 0);
            return FALSE;
        }
        CArchive ar(&file, CArchive::load, 0x1000, NULL);
        m_lobes[i].SerializeFrames(ar, NULL);
        m_bitsSize += m_lobes[i].m_bitsSize;
        ar.Flush();
        file.Close();
    }
    return TRUE;
}

// Writes six per-lobe sprite files "Lobe_<i>.spr". Dead code.
// 0x0040bd80
void CScannerPage::SaveLobeSprites()
{
    CFile file;
    CFileException e;
    char name[0x40];
    int i = 0;

    do {
        wsprintf(name, "Lobe_%d.spr", i);
        if (!file.Open(name, CFile::modeCreate | CFile::modeWrite, &e)) {
            if (!e.ReportError(MB_OK, 0))
                AfxMessageBox("Can not create data file.", MB_OK, 0);
            break;
        }
        {
            CArchive ar(&file, CArchive::store, 0x1000, NULL);
            m_lobes[i].SerializeFrames(ar, NULL);
            i++;
            ar.Flush();
            file.Close();
        }
    } while (i < 6);
}

// Writes all six lobes' sprites into one file "Lobes.spr" (the format LoadSpriteFile reads). Dead code:
// the developers' tool that produced the shipped file.
// 0x0040bef0
void CScannerPage::SaveSpriteFile()
{
    CFile file;
    CFileException e;
    char name[0x40] = "Lobes.spr";

    if (!file.Open(name, CFile::modeCreate | CFile::modeWrite, &e)) {
        if (!e.ReportError(0, 0))
            AfxMessageBox("Can not create data file.", 0, 0);
    }
    // ORIGINAL BUG: a failed Open is reported, then the archive is written anyway.

    CArchive ar(&file, CArchive::store, 0x1000, NULL);

    // Inlined operator<<(WORD): flush when fewer than 2 bytes remain, store 6, advance.
    if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
        ar.Flush();
    *(WORD*)ar.m_lpBufCur = 6;
    ar.m_lpBufCur += 2;

    // Inlined operator<<(DWORD): flush when fewer than 4 bytes remain, store, advance.
    DWORD bitsSize = m_bitsSize;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
        ar.Flush();
    *(DWORD*)ar.m_lpBufCur = bitsSize;
    ar.m_lpBufCur += 4;

    for (int i = 0; i < 6; i++)
        m_lobes[i].SerializeFrames(ar, NULL);

    ar.Flush();
    file.Close();
}

// The dialog's Close button: closes the whole kit.
// 0x0040c0a0
void CScannerPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
