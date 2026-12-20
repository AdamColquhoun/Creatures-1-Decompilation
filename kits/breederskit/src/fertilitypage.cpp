// ---- Overview (plain English) ----
// The Fertility page of Breeder's Kit. Life cycle:
//   OnCreate     - get a game-side script holder (mode 1: run now, reply with text).
//   OnInitDialog - load the art ("Male.bmp", "Fertility.spr", "Pregnancy.spr", the game's palette.dta),
//                  build the off-screen pictures, precompute "chemical level -> pixels" tables, ask the
//                  game the creature's sex and load the CAOS script that reads its five chemicals, then
//                  start a 1-second timer.
//   OnTimer      - every second: if the player picked another creature, start again (Reload); then run
//                  the script (UpdateValues) and redraw what changed (Tick).
// The CAOS script (built in InitDisplay) is
//   "inst,dde: putv chem A,dde: putv chem 13,dde: putv chem C,dde: putv chem 65,dde: putv chem 59,endm"
// INST runs it within one game tick, each "dde: putv chem n" appends the level (0..255) of chemical n in
// the creature's blood to the reply followed by "|", ENDM ends it. A and C depend on the sex: female
// A = 63, C = 66 (66 is the pregnancy-progress chemical, 59 is health in the game's own displays);
// male A = 64, C = 59.
//
// Queues 18 / 19 / 20 batches (2026-12-06, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated (InitDisplay / LoadPalette: reference installs after build failures).
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") fertility page
// CFertilityPage (reconstruction; queues 18 / 19 / 20 = CFertilityPage A / B / C, ticks 18-20 prep 2026-12-06). Every body written from
// BreedersKit.exe's disassembly (archive/match/verify_fertilitypage_g18.py -> archive/logs/verify-fertilitypage-bytes-g18.log). Masked
// byte-identical to CPregnancyPage (modulo relocated dwords / call targets): GetRuntimeClass, GetMessageMap, OnPaletteChanged,
// LoadSettings, SaveSettings, LoadPalette (615 bytes), OnKillActive, OnSetActive; Funeral Kit CPhotoPage::OnCmdClose 0x004033c0 =
// OnCmdClose. Same code with other immediates (field offsets / block size): CreateObject (CPregnancyPage 0x00402280: 0x2424), OnSetFont
// (CPregnancyPage 0x00402810: +0x2188), RunScript (CPregnancyPage 0x004037c0: +0x2160 / +0x2164), TogglePause (Score Kit
// CScorePage::TogglePause 0x00408010: +0x2198 / +0x219c); Setup = Score Kit CScorePage::Setup 0x00408060 plus the m_initialized store.
// The rest is NEW. The reference bodies are refs/fertilitypage/ref.cpp. Class declaration (members, constructor / destructor layout):
// src/fertilitypage.h.
// IMPLEMENT_DYNCREATE(CFertilityPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x00408560 _GetBaseClass and 0x004085a0 _GetBaseMessageMap (the static functions below), 0x00408570
// / 0x00408580 the AFX_CLASSINIT initializer, 0x00408a50 the scalar deleting destructor and the EH funclets (CreateObject 0x00408555;
// constructor 0x0040888a..0x00408a44; destructor 0x00408b5a..0x00408c88; InitDisplay 0x004092b1 / 0x004092b9 / 0x00409418 /
// 0x0040942a; LoadPalette 0x00409ab7..0x00409ae9; LoadSpriteFiles 0x00409e43..0x00409e6d; DrawGraph 0x0040a382). The base handlers are
// MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer = Default(); CWnd::SetTimer / KillTimer = the USER32 calls on m_hWnd;
// CWinApp::LoadIcon = AfxGetModuleState + AfxFindResourceHandle(id, RT_GROUP_ICON) + ::LoadIcon.
// Refresh 0x0040a670 is a hooked member although its body is `jmp DrawPregnancy`: CSexSheet::OnEventData 0x0040b3a0 calls it (a real
// call target with its own caller, as tick 15 kept CGauge 0x00407000).
// ORIGINAL BUG: UpdateValues parses five numbers out of the reply without checking its length (each step skips len + 1 characters, so a
// short reply is read past its terminator) and indexes the 256-entry tables with them unchecked (m_tables[k][value]: a value >= 256 reads
// the following table or field).
// ORIGINAL QUIRKs: m_gauge is never created (m_pictures[1] = &m_gauge is never used); OnQueryNewPalette invalidates m_picture[0..2] only
// (not m_picture[3], not the pregnancy picture); CreatePictures leaks its palette block when a picture's Create fails; LoadSprites ignores
// both results; LoadSpriteFiles reads "Pregnancy.spr" through the archive built on "Fertility.spr" (after Flush / Close / Open of the same
// CFile); StopTimer also kills m_nextTimerId (the next id, not a timer); OnSetFont ignores its argument (m_pFont); OnCreate overwrites
// m_macro with InitMacro's result (0 fails the creation); InitDisplay formats into a 100-byte buffer (the format makes 99 characters at
// most); m_extraLevel / m_unknown874 / m_unknown2184 / m_running are written, never read. Uninitialised reads: the constructor leaves the
// tables, the values, m_timerOn, m_timer, m_nextTimerId, m_paused, the rectangles and the bar fields unset; the suite gives each an
// explicit value.
#include <windows.h>
#include <string.h>
#include "fertilitypage.h"
#include "sexsheet.h"
#include "registryhandler.h"
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CFertilityPage)
// RE_HOOK(CreateObject, 0x004084f0)
// RE_HOOK(GetRuntimeClass, 0x00408590)
// RE_HOOK(GetMessageMap, 0x004085b0)
// RE_HOOK(CFertilityPage, 0x004085c0)
// RE_HOOK(~CFertilityPage, 0x00408a70)
// RE_HOOK(DoDataExchange, 0x00408c90)
// RE_HOOK(OnCreate, 0x00408d60)
// RE_HOOK(OnDestroy, 0x00408de0)
// RE_HOOK(OnSetFont, 0x00408e40)
// RE_HOOK(OnInitDialog, 0x00408e50)
// RE_HOOK(OnPaint, 0x00409060)
// RE_HOOK(OnPaletteChanged, 0x00409080)
// RE_HOOK(OnQueryNewPalette, 0x00409090)
// RE_HOOK(Setup, 0x004090e0)
// RE_HOOK(InitDisplay, 0x00409140)
// RE_HOOK(QueryGender, 0x00409440)
// RE_HOOK(InitTables, 0x004094b0)
// RE_HOOK(Reload, 0x00409540)
// RE_HOOK(LoadSettings, 0x00409570)
// RE_HOOK(SaveSettings, 0x00409590)
// RE_HOOK(CreatePictures, 0x004095b0)
// RE_HOOK(LoadPalette, 0x00409850)
// RE_HOOK(LoadSprites, 0x00409b00)
// RE_HOOK(LoadBitmaps, 0x00409b20)
// RE_HOOK(LoadSpriteFiles, 0x00409b40)
// RE_HOOK(DrawPictures, 0x00409e80)
// RE_HOOK(Tick, 0x00409f20)
// RE_HOOK(DrawPregnancy, 0x00409f70)
// RE_HOOK(RedrawPregnancy, 0x0040a070)
// RE_HOOK(DrawBar3, 0x0040a090)
// RE_HOOK(RedrawBar3, 0x0040a1d0)
// RE_HOOK(DrawGraph, 0x0040a1f0)
// RE_HOOK(RedrawGraph, 0x0040a390)
// RE_HOOK(DrawBar1, 0x0040a3b0)
// RE_HOOK(RedrawBar1, 0x0040a4f0)
// RE_HOOK(DrawBar2, 0x0040a510)
// RE_HOOK(RedrawBar2, 0x0040a650)
// RE_HOOK(Refresh, 0x0040a670)
// RE_HOOK(UpdateValues, 0x0040a680)
// RE_HOOK(RunScript, 0x0040a7d0)
// RE_HOOK(OnKillActive, 0x0040a820)
// RE_HOOK(OnSetActive, 0x0040a830)
// RE_HOOK(StopTimer, 0x0040a840)
// RE_HOOK(TogglePause, 0x0040a890)
// RE_HOOK(OnTimer, 0x0040a8b0)
// RE_HOOK(OnCmdClose, 0x0040a920)

// Runtime-type plumbing: the parent class is CPropertyPage.
static CRuntimeClass* __stdcall CFertilityPage_GetBaseClass()  // 0x00408560
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CFertilityPage::classCFertilityPage = {
    "CFertilityPage", sizeof(CFertilityPage), 0xFFFF, &CFertilityPage::CreateObject, &CFertilityPage_GetBaseClass, NULL};  // 0x00412548
static const AFX_CLASSINIT _init_CFertilityPage(RUNTIME_CLASS(CFertilityPage));

static const AFX_MSGMAP* __stdcall CFertilityPage_GetBaseMessageMap()  // 0x004085a0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// message map 0x0040fb78 (entries 0x0040fb80): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_PAINT, ON_WM_PALETTECHANGED,
// ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x463, OnCmdClose)
// Windows messages handled by this page, plus the page's Close button (command 0x463).
static const AFX_MSGMAP_ENTRY CFertilityPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CFertilityPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CFertilityPage::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CFertilityPage::OnTimer},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CFertilityPage::OnPaint},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CFertilityPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CFertilityPage::OnQueryNewPalette},
    {WM_COMMAND, 0, 0x463, 0x463, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CFertilityPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CFertilityPage::messageMap = {&CFertilityPage_GetBaseMessageMap, CFertilityPage_messageEntries};

// Builds a new page (MFC dynamic creation).
// 0x004084f0
CObject* __stdcall CFertilityPage::CreateObject()
{
    return new CFertilityPage;
}

// MFC boilerplate: runtime type record.
// 0x00408590
CRuntimeClass* CFertilityPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CFertilityPage::classCFertilityPage;
}

// MFC boilerplate: message routing table.
// 0x004085b0
const AFX_MSGMAP* CFertilityPage::GetMessageMap() const
{
    return &CFertilityPage::messageMap;
}

// Constructor: no sheet, no script holder, no art loaded yet; assumes female until told otherwise.
// 0x004085c0
CFertilityPage::CFertilityPage() : CPropertyPage(CFertilityPage::IDD)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptLoaded = FALSE;
    m_pFont = NULL;
    m_pBits = NULL;
    m_pPregBits = NULL;
    m_pregnant = FALSE;
    m_female = TRUE;
}

// Destructor: nothing by hand (members clean up after themselves).
// 0x00408a70
CFertilityPage::~CFertilityPage()
{
}

// Links the dialog template's controls to member variables: four text labels, five picture frames
// (graph, three bars, baby picture) and the sex icon.
// 0x00408c90
void CFertilityPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x454, m_label1);
    DDX_Control(pDX, 0x456, m_label3);
    DDX_Control(pDX, 0x455, m_label0);
    DDX_Control(pDX, 0x453, m_label2);
    DDX_Control(pDX, 0x457, m_pregFrame);
    DDX_Control(pDX, 0x3fb, m_graphFrame);
    DDX_Control(pDX, 0x3fc, m_bar1Frame);
    DDX_Control(pDX, 0x3fd, m_bar2Frame);
    DDX_Control(pDX, 0x439, m_bar3Frame);
    DDX_Control(pDX, 0x447, m_sexIcon);
}

// Page window created: needs its sheet; gets a mode-1 game script holder (fails the page without one),
// sets the first timer id and applies the kit's font.
// 0x00408d60
int CFertilityPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if ((int)Default() == -1)
        return -1;
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0)
        return -1;
    m_nextTimerId = 1;
    if (m_pFont != NULL)
        ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// Page going away: stop the timer, free the sprite pixel blocks, (pretend to) save settings.
// 0x00408de0
void CFertilityPage::OnDestroy()
{
    StopTimer();
    // m_pBits at +0x820 (BYTE*, trivially destructible: plain operator delete)
    if (m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
    // m_pPregBits at +0x824 (BYTE*)
    if (m_pPregBits != NULL) {
        delete m_pPregBits;
        m_pPregBits = NULL;
    }
    SaveSettings();
    // m_title at +0x90 is a CString: CString::Empty (CString_Empty_2293)
    m_title.Empty();
    // CWnd::Default (CWnd_Default_2081) on this
    CWnd::Default();
}

// Always uses the kit's font, whatever Windows suggests.
// 0x00408e40
void CFertilityPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Page ready: load the art, build the pictures and the scale tables, show the current creature and
// start the 1-second update timer.
// 0x00408e50
BOOL CFertilityPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_initialized = TRUE;
    InitTables();
    m_paused = m_pSheet->IsPaused();
    m_pSheet->ReadMoniker();
    // (LoadSprites always says yes. If a sprite file is missing, CreatePictures below reads frame lists that
    // are empty and the kit crashes: that is the practical effect of the "LoadSprites ignores both
    // results" quirk listed at the top.)
    if (!LoadSprites())
        return TRUE;
    if (!CreatePictures())
        return TRUE;
    m_font.Create(14, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL);
    m_values[0] = 0;
    m_values[1] = 0;
    m_values[2] = 0;
    m_values[3] = 0;
    m_values[4] = 0;
    int h0 = m_rects[0].bottom - m_rects[0].top;
    int h1 = m_rects[1].bottom - m_rects[1].top;
    int h2 = m_rects[2].bottom - m_rects[2].top;
    int h3 = m_rects[3].bottom - m_rects[3].top;
    m_scale = h2;
    int n = 0x100;
    int idx = 0;
    // Scale tables: a chemical level 0..255 becomes a height in pixels for each display:
    // table 0 = graph height, tables 1 and 3 = bar 1, table 2 = bar 2, table 4 = bar 3.
    do {
        m_tables[3][idx] = idx * h1 / 256;
        m_tables[0][idx] = idx * h0 / 256;
        m_tables[1][idx] = m_tables[3][idx];
        m_tables[2][idx] = idx * h2 / 256;
        m_tables[4][idx] = idx * h3 / 256;
        idx++;
        n--;
    } while (n != 0);
    LoadSettings();
    m_unknown874 = 0;
    int i = 0;
    do {
        int v = i / 12;
        i++;
        // Baby-picture frame for a bar-3 height: heights 0..99 -> frame 1 + height / 12 (1..9),
        // 100..255 -> frame 8, and height 0 -> no picture (set just below).
        // REVIEW-QUIRK R-BRK-31: heights 96..99 give frame 9 but 100 and above give frame 8, so near the end of
        // a pregnancy the picture would step back one frame (only if bar 3's track is that tall).
        m_frameTable[i - 1] = v + 1;
    } while (i < 100);
    if (i < 0x100) {
        for (int c = 0x100 - i; c != 0; c--) {
            m_frameTable[i] = 8;
            i++;
        }
    }
    m_frameTable[0] = 0;
    InitDisplay();
    // Timer id 1, every 1000 ms. (Here the id SetTimer returns is kept, so OnTimer's comparison works.)
    m_timer = SetTimer(m_nextTimerId++, 1000, NULL);
    m_timerOn = TRUE;
    return TRUE;
}

// Paint: also repaint the sex icon, then default painting.
// 0x00409060
void CFertilityPage::OnPaint()
{
    // Ghidra: *(HWND*)(this + 0x2404) == m_sexIcon (+0x23e4) . m_hWnd (CWnd +0x20)
    ::InvalidateRect(m_sexIcon.m_hWnd, NULL, FALSE);
    // CWnd_Default_2081 == CWnd::Default() (MFC40 Ordinal_2081), non-virtual, this only
    Default();
}

// Another window changed the palette: re-apply ours unless the change came from this page.
// 0x00409080
void CFertilityPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (this != pFocusWnd) {
        OnQueryNewPalette();
    }
}

// Realise the graph picture's palette and repaint the pictures that use it.
// 0x00409090
BOOL CFertilityPage::OnQueryNewPalette()
{
    if (!m_picture[0].OnQueryNewPalette())
        return FALSE;

    for (int i = 0; i < 3; i++)
        ::InvalidateRect(m_picture[i].m_hWnd, NULL, FALSE);

    return TRUE;
}

// Prepares the page before it is added: sheet, tab title, font; no tab icon (hIcon NULL).
// 0x004090e0
BOOL CFertilityPage::Setup(CSexSheet* sheet, LPCSTR title, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.hIcon = NULL;
    m_psp.dwFlags |= PSP_USEHICON;
    m_pFont = font;
    m_timerOn = FALSE;
    m_initialized = FALSE;
    return TRUE;
}

// Starts the display afresh for the selected creature: zero the values, ask its sex, draw the empty
// pictures, set the labels (string resources 0x65 / 0x66 for a female, 0x67 / 0x68 for a male) and the
// sex icon (icon 0xbb female, 0xbc male), and load the chemical-reading CAOS script (see the file top).
// 0x00409140
BOOL CFertilityPage::InitDisplay()
{
    for (int k = 0; k < 5; k++)
        m_values[k] = 0;
    m_bar1 = 0;
    m_drawnBar1 = 0;
    m_drawnBar3 = 0;
    m_graphValue = 0;
    m_graphX = 0;
    m_bar2 = 0;
    m_drawnBar2 = 0;
    m_extraLevel = 0;
    m_frame = 0;
    m_drawnFrame = 0;
    m_maxBar3 = 1;

    int sex;
    if (!QueryGender(&sex))
        return FALSE;
    m_female = (sex == 2);
    DrawPictures();

    int first, third;
    HICON hIcon;
    if (m_female) {
        first = 0x3f;
        third = 0x42;
        CString label0;
        label0.LoadString(0x65);
        CString label3;
        label3.LoadString(0x66);
        m_labels[0]->SetWindowText(label0);
        m_labels[3]->SetWindowText(label3);
        hIcon = AfxGetApp()->LoadIcon(0xbb);
        // Female: show the (empty) baby picture.
        m_pictures[0]->Draw(NULL, 0, 0);
    } else {
        POINT pt = {0, 0};
        CString label0;
        label0.LoadString(0x67);
        CString label3;
        label3.LoadString(0x68);
        third = 0x3b;
        first = 0x40;
        m_labels[0]->SetWindowText(label0);
        m_labels[3]->SetWindowText(label3);
        // Male: draw the "Male.bmp" picture in the baby-picture area instead.
        m_maleSprite.Draw(m_pictures[0]->m_pDIB, FALSE, &pt, &m_pregRects[0]);
        m_pictures[0]->Draw(&m_pregRects[0], 0, 0);
        hIcon = AfxGetApp()->LoadIcon(0xbc);
        m_pregnant = FALSE;
    }
    ::SendMessage(m_sexIcon.m_hWnd, STM_SETICON, (WPARAM)hIcon, 0);
    ::InvalidateRect(m_sexIcon.m_hWnd, NULL, FALSE);

    // With these numbers the script is exactly 99 characters + the closing zero = 100 bytes: it just fits.
    char script[100];
    wsprintfA(script, "inst,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,dde: putv chem %d,endm", first,
              0xd, third, 0x41, 0x3b);  // s_chemScript 0x00412560
    RunScript(script);
    return TRUE;
}

// Asks the game the creature's sex with "dde: putv gend": GEND is 1 for male, 2 for female, so the
// reply is "1|" or "2|". Only the first character is used.
// 0x00409440
BOOL CFertilityPage::QueryGender(int* pSex)
{
    if (!m_pSheet->LoadScript(m_macro, "dde: putv gend"))
        return FALSE;
    if (!m_pSheet->RequestReply(m_macro))
        return FALSE;
    *pSex = ((const char*)m_pSheet->m_reply)[0] - '0';
    return TRUE;
}

// Fills the lookup tables of control pointers used by the drawing code.
// 0x004094b0
void CFertilityPage::InitTables()
{
    m_pictures[0] = &m_pregPicture[0];
    m_frames[1] = &m_bar1Frame;
    m_labels[3] = &m_label3;
    m_frames[0] = &m_graphFrame;
    m_frames[2] = &m_bar2Frame;
    m_frames[4] = &m_pregFrame;
    m_labels[1] = &m_label1;
    m_labels[0] = &m_label0;
    m_frames[3] = &m_bar3Frame;
    m_pictures[1] = &m_gauge;
    m_labels[2] = &m_label2;
}

// The player selected another creature: start the display again and draw at once.
// 0x00409540
BOOL CFertilityPage::Reload()
{
    if (this != NULL && m_hWnd != NULL) {
        InitDisplay();
        UpdateValues();
        Tick();
    }
    return TRUE;
}

// "Load settings": does nothing useful (only tests a pointer that cannot be NULL); a stub.
// 0x00409570
BOOL CFertilityPage::LoadSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// "Save settings": the same empty stub.
// 0x00409590
BOOL CFertilityPage::SaveSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// Creates the five off-screen pictures, each exactly the size of its background sprite, all sharing
// the game's 256-colour palette, then works out where each bar's marker can slide: a track starting
// 29 pixels (0x1d) from the left, from the top down to (picture height - marker height). The baby
// overlay goes at (27, 68).
// 0x004095b0
BOOL CFertilityPage::CreatePictures()
{
    RGBQUAD* pColors = (RGBQUAD*)::operator new(0x400);
    if (pColors == NULL)
        return FALSE;

    if (!LoadPalette(pColors))
    {
        ::operator delete(pColors);
        return FALSE;
    }

    for (int i = 0; i < 4; i++)
    {
        RECT rect;
        ::SetRect(&rect, 0, 0,
                  ((CSprite*)m_sprites[i].m_frames[0])->m_width,
                  ((CSprite*)m_sprites[i].m_frames[0])->m_height);
        // Style 2 = size the frame to the picture. No file name: a blank picture in the palette's colours.
        if (!m_picture[i].Create(m_frames[i], rect, NULL, 0x474, 2, pColors))
            return FALSE;
    }

    ::SetRect(&m_pregRects[0], 0, 0,
              ((CSprite*)m_pregSprites[0].m_frames[0])->m_width,
              ((CSprite*)m_pregSprites[0].m_frames[0])->m_height);
    if (!m_pictures[0]->Create(m_frames[4], m_pregRects[0], NULL, 0x474, 2, pColors))
        return FALSE;

    // REVIEW-QUIRK R-BRK-32: each picture keeps the pColors pointer (CDIBStatic::m_pColors), which now points
    // at freed memory. Harmless as long as no picture reloads itself (it only reads the colours while
    // being created), but a dangling pointer all the same.
    ::operator delete(pColors);

    ::SetRect(&m_marker1, 0, 0,
              ((CSprite*)m_sprites[1].m_frames[2])->m_width,
              ((CSprite*)m_sprites[1].m_frames[2])->m_height);
    ::SetRect(&m_rects[1], 0x1d, 0,
              (m_marker1.right - m_marker1.left) + 0x1d,
              (m_picture[1].m_pDIB->m_pBMI->bmiHeader.biHeight - m_marker1.bottom) + m_marker1.top);

    ::SetRect(&m_marker2, 0, 0,
              ((CSprite*)m_sprites[2].m_frames[2])->m_width,
              ((CSprite*)m_sprites[2].m_frames[2])->m_height);
    ::SetRect(&m_rects[2], 0x1d, 0,
              (m_marker2.right - m_marker2.left) + 0x1d,
              (m_picture[2].m_pDIB->m_pBMI->bmiHeader.biHeight - m_marker2.bottom) + m_marker2.top);

    ::SetRect(&m_marker3, 0, 0,
              ((CSprite*)m_sprites[3].m_frames[2])->m_width,
              ((CSprite*)m_sprites[3].m_frames[2])->m_height);
    ::SetRect(&m_rects[3], 0x1d, 0,
              (m_marker3.right - m_marker3.left) + 0x1d,
              (m_picture[3].m_pDIB->m_pBMI->bmiHeader.biHeight - m_marker3.bottom) + m_marker3.top);

    ::SetRect(&m_rects[0], 0, 0,
              ((CSprite*)m_sprites[0].m_frames[0])->m_width,
              ((CSprite*)m_sprites[0].m_frames[0])->m_height);

    ::SetRect(&m_drawRect, 0x1b, 0x44,
              ((CSprite*)m_pregSprites[0].m_frames[2])->m_width + 0x1b,
              ((CSprite*)m_pregSprites[0].m_frames[2])->m_height + 0x44);
    m_drawPos.x = 0x1b;
    m_drawPos.y = 0x44;
    return TRUE;
}

// Reads the game's 256-colour palette from "<Palette Directory>palette.dta" (folder from the game's
// HKEY_LOCAL_MACHINE registry key). The file holds 256 x (red, green, blue) as 6-bit VGA values 0..63;
// "<< 2" scales them to 0..252.
// 0x00409850
BOOL CFertilityPage::LoadPalette(RGBQUAD* pColors)
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        // REVIEW-BUG R-BRK-33: -1 is not FALSE: when the game's registry key cannot be opened this reports
        // success, and CreatePictures goes on using a colour table that was never filled (random colours).
        return -1;

    char path[0x60];
    registry.GetString(TRUE, "Palette Directory", path, sizeof(path), "");

    char name[] = "palette.dta";
    // REVIEW-BUG R-BRK-34: path is 96 bytes and GetString may fill up to 95 characters; adding "palette.dta"
    // (11 more) overflows the stack buffer if the palette folder's path is longer than 84 characters.
    strcat(path, name);

    CFile file;
    CFileException e;
    if (!file.Open(path, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not open data file.", MB_OK, 0);
        return 0;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    for (int i = 0; i < 256; i++) {
        BYTE c;
        ar >> c;
        pColors[i].rgbRed = c << 2;
        ar >> c;
        pColors[i].rgbGreen = c << 2;
        ar >> c;
        pColors[i].rgbBlue = c << 2;
        pColors[i].rgbReserved = 0;
    }
    return 1;
}

// Loads all the page's art. Results are ignored (see the note in OnInitDialog).
// 0x00409b00
BOOL CFertilityPage::LoadSprites()
{
    LoadBitmaps();
    LoadSpriteFiles();
    return TRUE;
}

// Loads the male symbol picture.
// 0x00409b20
BOOL CFertilityPage::LoadBitmaps()
{
    return m_maleSprite.Load("Male.bmp");
}

// Reads the animation files. "Fertility.spr" holds a 2-byte count (skipped), the total pixel size, and
// four animations (graph, bar 1, bar 2, bar 3) whose pixels are packed into one block; "Pregnancy.spr"
// has the same layout with one animation (the baby). The same archive object is reused for the
// second file after closing and reopening the CFile underneath it.
// 0x00409b40
BOOL CFertilityPage::LoadSpriteFiles()
{
    CFile file;
    CFileException e;
    char name[0x40] = "Fertility.spr";

    if (!file.Open(name, CFile::modeRead, &e))
    {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);

    if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
        ar.FillBuffer(ar.m_lpBufCur + 2 - ar.m_lpBufMax);
    ar.m_lpBufCur += 2;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
        ar.FillBuffer(ar.m_lpBufCur + 4 - ar.m_lpBufMax);
    m_bitsSize = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    BYTE* pBits = new BYTE[m_bitsSize];
    m_pBits = pBits;
    if (pBits == NULL)
        return FALSE;

    for (int i = 0; i < 4; i++)
    {
        m_sprites[i].SerializeFrames(ar, pBits);
        pBits += m_sprites[i].m_bitsSize;
    }
    ar.Flush();
    file.Close();

    char name2[0x40] = "Pregnancy.spr";

    if (!file.Open(name2, CFile::modeRead, &e))
    {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        return FALSE;
    }

    if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
        ar.FillBuffer(ar.m_lpBufCur + 2 - ar.m_lpBufMax);
    ar.m_lpBufCur += 2;
    if (ar.m_lpBufMax < ar.m_lpBufCur + 4)
        ar.FillBuffer(ar.m_lpBufCur + 4 - ar.m_lpBufMax);
    m_bitsSize = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    pBits = new BYTE[m_bitsSize];
    m_pPregBits = pBits;
    if (pBits == NULL)
        return FALSE;

    for (int i = 0; i < 1; i++)
    {
        m_pregSprites[i].SerializeFrames(ar, pBits);
        pBits += m_pregSprites[i].m_bitsSize;
    }
    ar.Flush();
    file.Close();
    return TRUE;
}

// Draws each picture's empty background (frame 0 of its animation) and shows it.
// 0x00409e80
void CFertilityPage::DrawPictures()
{
    POINT pt = {0, 0};

    for (int i = 0; i < 4; i++)
    {
        m_sprites[i].Draw(m_picture[i].m_pDIB, FALSE, &pt, NULL, 0);
        m_picture[i].FillBackground();
        m_picture[i].Draw(NULL, 0, 0);
    }

    for (int i = 0; i < 1; i++)
    {
        m_pregSprites[i].Draw(m_pictures[i]->m_pDIB, FALSE, &pt, NULL, 0);
    }
}

// One update: read new values from the game, then redraw the baby picture, the bars and the graph.
// 0x00409f20
void CFertilityPage::Tick()
{
    if (!::IsWindow(m_hWnd))
        return;

    if (!UpdateValues())
        return;

    DrawPregnancy();
    DrawBar1();
    DrawGraph();
    DrawBar2();
    DrawBar3();
}

// For a pregnant female, when the wanted frame changed: draw the background (frame 0, or frame 1 once
// bar 3 is above zero) over a fixed 100 x 140 area, then the baby frame (m_frame + 1) at (27, 68), and
// copy both to the screen.
// 0x00409f70
void CFertilityPage::DrawPregnancy()
{
    if (m_pregnant && m_female && m_frame != m_drawnFrame)
    {
        POINT pt = {0, 0};
        // Fixed size of the baby picture area, in pixels.
        RECT rect = {0, 0, 100, 140};
        int phase = (m_bar3 != 0);
        m_pregSprites[0].Draw(m_pictures[0]->m_pDIB, FALSE, &pt, &rect, phase);
        RedrawPregnancy(NULL);
        m_pregSprites[0].m_phase = phase;
        m_unknown2184 = 0;
        RECT drawRect = m_drawRect;
        m_pregSprites[0].Draw(m_pictures[0]->m_pDIB, FALSE, &m_drawPos, &drawRect, m_frame + 1);
        RedrawPregnancy(&drawRect);
        m_drawnFrame = m_frame;
    }
}

// Copies (part of) the baby picture to the screen.
// 0x0040a070
void CFertilityPage::RedrawPregnancy(RECT* pRect)
{
    m_pictures[0]->Draw(pRect, 0, 0);
}

// Moves bar 3's marker: repaint the bar background where the marker was (frame 1), draw the marker
// (frame 2, transparent) at its new height, copy the union of both areas to the screen. Heights are
// measured upwards from the bottom of the track.
// 0x0040a090
void CFertilityPage::DrawBar3()
{
    if (this == NULL || m_hWnd == NULL || m_drawnBar3 == m_bar3)
        return;

    int bottom = m_rects[3].bottom;

    RECT oldRect;
    ::CopyRect(&oldRect, &m_marker3);
    ::OffsetRect(&oldRect, m_rects[3].left, bottom - m_drawnBar3);

    POINT pt = {0, 0};
    m_sprites[3].Draw(m_picture[3].m_pDIB, FALSE, &pt, &oldRect, 1);

    m_drawnBar3 = m_bar3;

    RECT newRect;
    ::CopyRect(&newRect, &m_marker3);
    ::OffsetRect(&newRect, m_rects[3].left, bottom - m_bar3);

    pt.x = newRect.left;
    pt.y = newRect.top;
    m_sprites[3].Draw(m_picture[3].m_pDIB, TRUE, &pt, &newRect, 2);

    RECT both;
    ::UnionRect(&both, &newRect, &oldRect);

    RECT redraw = both;
    RedrawBar3(&redraw);
}

// Copies (part of) bar 3's picture to the screen.
// 0x0040a1d0
void CFertilityPage::RedrawBar3(RECT* pRect)
{
    m_picture[3].Draw(pRect, 0, 0);
}

// Adds one 4-pixel-wide column to the scrolling graph. When the right edge is reached the whole graph
// shifts 4 pixels left first. Above the value: background (frame 0); below it: filled (frame 1).
// For a pregnant female the graph shows the 5th chemical instead and the first label changes to
// string 0x68.
// 0x0040a1f0
void CFertilityPage::DrawGraph()
{
    if (this == NULL || m_hWnd == NULL)
        return;

    if (m_female && m_pregnant)
    {
        // REVIEW-QUIRK R-BRK-35: m_pregGraphValue was scaled with table 4 (bar 3's track height), not table 0
        // (the graph's height). If bar 3's track is taller than the graph, values near 255 give a column
        // taller than the graph, and the clip rectangle below gets a negative top (drawing outside the picture).
        m_graphValue = m_pregGraphValue;
        CString label;
        label.LoadString(0x68);
        m_labels[0]->SetWindowText(label);
    }

    int width = m_rects[0].right - m_rects[0].left;
    int height = m_rects[0].bottom - m_rects[0].top;
    RECT all = {0, 0, width, height};

    if (m_graphX >= width)
    {
        m_graphX = width - 4;
        // (ScrollBits always shifts left, whatever the sign.)
        m_picture[0].m_pDIB->ScrollBits(-4);
    }

    POINT pt = {m_graphX, 0};
    RECT clip = {m_graphX, 0, m_graphX + 4, height - m_graphValue};
    m_sprites[0].Draw(m_picture[0].m_pDIB, FALSE, &pt, &clip, 0);

    clip.top = height - m_graphValue;
    clip.bottom = height;
    m_sprites[0].Draw(m_picture[0].m_pDIB, FALSE, &pt, &clip, 1);

    m_graphX += 4;
    RedrawGraph(&all);
    ::InvalidateRect(m_sexIcon.m_hWnd, NULL, FALSE);
}

// Copies (part of) the graph to the screen.
// 0x0040a390
void CFertilityPage::RedrawGraph(RECT* pRect)
{
    m_picture[0].Draw(pRect, 0, 0);
}

// Moves bar 1's marker (same method as DrawBar3).
// 0x0040a3b0
void CFertilityPage::DrawBar1()
{
    if (this != NULL && m_hWnd != NULL && m_drawnBar1 != m_bar1)
    {
        int bottom = m_rects[1].bottom;

        RECT oldRect;
        ::CopyRect(&oldRect, &m_marker1);
        ::OffsetRect(&oldRect, m_rects[1].left, bottom - m_drawnBar1);

        POINT pt;
        pt.x = 0;
        pt.y = 0;
        m_sprites[1].Draw(m_picture[1].m_pDIB, FALSE, &pt, &oldRect, 1);

        m_drawnBar1 = m_bar1;

        RECT newRect;
        ::CopyRect(&newRect, &m_marker1);
        ::OffsetRect(&newRect, m_rects[1].left, bottom - m_bar1);

        pt.x = newRect.left;
        pt.y = newRect.top;
        m_sprites[1].Draw(m_picture[1].m_pDIB, TRUE, &pt, &newRect, 2);

        RECT both;
        ::UnionRect(&both, &newRect, &oldRect);

        RECT redraw = both;
        RedrawBar1(&redraw);
    }
}

// Copies (part of) bar 1's picture to the screen.
// 0x0040a4f0
void CFertilityPage::RedrawBar1(RECT* pRect)
{
    m_picture[1].Draw(pRect, 0, 0);
}

// Moves bar 2's marker (same method as DrawBar3).
// 0x0040a510
void CFertilityPage::DrawBar2()
{
    if (this == NULL || m_hWnd == NULL || m_bar2 == m_drawnBar2)
        return;

    int bottom = m_rects[2].bottom;

    RECT oldRect;
    ::CopyRect(&oldRect, &m_marker2);
    ::OffsetRect(&oldRect, m_rects[2].left, bottom - m_drawnBar2);
    POINT pt = {0, 0};
    m_sprites[2].Draw(m_picture[2].m_pDIB, FALSE, &pt, &oldRect, 1);

    m_drawnBar2 = m_bar2;

    RECT newRect;
    ::CopyRect(&newRect, &m_marker2);
    ::OffsetRect(&newRect, m_rects[2].left, bottom - m_bar2);
    pt.x = newRect.left;
    pt.y = newRect.top;
    m_sprites[2].Draw(m_picture[2].m_pDIB, TRUE, &pt, &newRect, 2);

    RECT both;
    ::UnionRect(&both, &newRect, &oldRect);
    RECT redraw = both;
    RedrawBar2(&redraw);
}

// Copies (part of) bar 2's picture to the screen.
// 0x0040a650
void CFertilityPage::RedrawBar2(RECT* pRect)
{
    m_picture[2].Draw(pRect, 0, 0);
}

// "Game data changed" from the game: redraw the baby picture if needed.
// 0x0040a670
void CFertilityPage::Refresh()
{
    DrawPregnancy();
}

// Runs the loaded CAOS script in the game and parses the reply "v0|v1|v2|v3|v4|" into five numbers,
// then converts them to pixel heights:
//   graph = chemical A, bar 1 = chemical 13, bar 3 = chemical C (pregnancy for a female),
//   bar 2 = a mix of the three: (graph - bar3 + bar1) / 2, scaled again by bar 2's height / 256.
// For a female, bar 3 rising above its previous maximum marks her pregnant; bar 3 at 0 means not.
// 0x0040a680
BOOL CFertilityPage::UpdateValues()
{
    if (!m_scriptLoaded)
        return FALSE;

    if (!m_pSheet->RequestReply(m_macro))
        return FALSE;

    LPCSTR reply = (LPCSTR)m_pSheet->m_reply;
    for (int i = 0; i < 5; i++)
    {
        int length;
        m_values[i] = ParseNumber(reply, &length);
        // Skip the digits and the "|" separator.
        reply += length + 1;
    }

    m_graphValue = m_tables[0][m_values[0]];
    m_bar1 = m_tables[1][m_values[1]];
    m_bar3 = m_tables[4][m_values[2]];
    m_pregGraphValue = m_tables[4][m_values[4]];
    // REVIEW-QUIRK R-BRK-36: the three inputs are already pixel heights on different scales (different track
    // heights), and the result is scaled by m_scale / 256 a second time, so bar 2 never gets near the top
    // of its track. Odd maths, but harmless.
    m_bar2 = ((m_graphValue - m_bar3 + m_bar1) >> 1) * m_scale / 256;
    if (m_bar2 <= 0)
        m_bar2 = 0;
    m_extraLevel = m_tables[3][m_values[3]];

    if (m_female)
    {
        // REVIEW-QUIRK R-BRK-37: "pregnant" is only detected when bar 3 rises above the highest value seen so far
        // (m_maxBar3 is reset only by InitDisplay). A second pregnancy of the same female, after the first one
        // ended without the creature being reselected, is not shown until bar 3 beats the first one's peak.
        if (m_maxBar3 < m_bar3)
        {
            m_pregnant = TRUE;
            m_maxBar3 = m_bar3;
        }
        if (m_bar3 == 0)
        {
            m_pregnant = FALSE;
            m_frame = 0;
        }
        else
        {
            m_frame = m_frameTable[m_bar3];
        }
    }

    UpdateData(FALSE);
    return TRUE;
}

// Hands the CAOS script to the game-side holder (not run yet: UpdateValues runs it every second).
// 0x0040a7d0
BOOL CFertilityPage::RunScript(LPCSTR script)
{
    if (m_macro == 0 || script == NULL)
    {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    m_scriptLoaded = m_pSheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Leaving the tab: standard behaviour.
// 0x0040a820
BOOL CFertilityPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: standard behaviour.
// 0x0040a830
BOOL CFertilityPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Stops the update timer (also "kills" the next-id counter, which is not a timer).
// 0x0040a840
void CFertilityPage::StopTimer()
{
    if (m_timerOn)
    {
        ::KillTimer(m_hWnd, m_nextTimerId);
        ::KillTimer(m_hWnd, m_timer);
        m_timer = 0;
        m_nextTimerId = 0;
        m_timerOn = FALSE;
    }
}

// Pause / unpause the page (the game was paused, or the window minimized / auto-paused).
// 0x0040a890
void CFertilityPage::TogglePause()
{
    m_paused = (m_paused == 0);
    m_running = (m_paused == 0);
}

// Timer tick: if it is our 1-second timer and we are not paused, check whether the player selected
// another creature (restart the display if so) and update.
// 0x0040a8b0
void CFertilityPage::OnTimer(UINT nIDEvent)
{
    if (this == NULL || m_hWnd == NULL)
    {
        StopTimer();
        return;
    }

    if (!m_timerOn || m_timer != nIDEvent)
    {
        Default();
        return;
    }

    if (m_paused)
        return;

    if (!::IsWindow(m_hWnd))
        return;

    if (m_pSheet->CheckSubjectChange())
        Reload();
    Tick();
}

// The page's Close button: close the whole kit (which also tells the game).
// 0x0040a920
void CFertilityPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
