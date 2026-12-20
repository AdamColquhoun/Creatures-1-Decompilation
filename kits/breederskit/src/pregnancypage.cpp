// ---- Overview (plain English) ----
// The unused "pregnancy" test tab (see pregnancypage.h): never shown, because CSexSheet::AddPages does
// not add it. If it were shown it would:
//   - get a mode-1 game script holder and load "inst,dde: putv chem 66,dde: putv chem 59,endm"
//     (asks the selected creature's pregnancy chemical 66 and health chemical 59), run it every 100 ms
//     but ignore the reply;
//   - rebuild the pregnancy animation files from bitmaps (writing Preg1.spr and Pregnancy.spr in the
//     game folder) and load them back;
//   - sweep a test level 0..255..0 (while the button is "on") to step the baby animation, and sweep the
//     gauge needle continuously.
//
// Queues 16 / 17 batches (2026-12-06, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") pregnancy page
// CPregnancyPage (reconstruction; queues 16 / 17 = CPregnancyPage A / B, ticks 16-17 prep 2026-12-06). Every body written from
// BreedersKit.exe's disassembly (archive/match/verify_pregnancypage_g16.py -> archive/logs/verify-pregnancypage-bytes-g16.log). Masked
// byte-identical to a sibling (modulo relocated dwords / call targets): GetRuntimeClass / GetMessageMap / OnPaletteChanged / OnSetActive /
// OnKillActive (Funeral Kit CPhotoPage 0x004018f0 / 0x00401910 / 0x004025d0 / 0x00403230 / 0x00403220), OnPaint / LoadSettings /
// SaveSettings (Funeral Kit CGravePage 0x004097f0 / 0x00409f30); same code with other immediates (the field offsets / block size):
// CreateObject (CPhotoPage FuneralKit.exe 0x00401850: 0xb0c), OnSetFont (CPhotoPage FuneralKit.exe 0x004024c0: +0xa3c), RunScript (Score Kit CScorePage 0x00409230:
// +0xa34 / +0xa38), OnToggle (Observation COptionsPage::TogglePause 0x00401720: +0x628), LoadPalette (Injector
// CObjectInjectorDlg::LoadPalette 0x00402230: the same code with esi / edi swapped); the rest is NEW. The reference bodies are
// refs/pregnancypage/ref.cpp. Class declaration (members, constructor / destructor layout): src/pregnancypage.h.
// IMPLEMENT_DYNCREATE(CPregnancyPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x004022f0 _GetBaseClass and 0x00402330 _GetBaseMessageMap (the static functions below), 0x00402300
// / 0x00402310 the AFX_CLASSINIT initializer (static object 0x00412760), 0x00402580 the scalar deleting destructor, the EH funclets
// (CreateObject 0x004022e5; constructor 0x004024b5..0x0040256d; destructor 0x00402630..0x004026be; LoadPalette 0x00402da7..0x00402dd9;
// LoadPregSprites 0x00402fa8..0x00402fd2; LoadSpriteFile 0x004031b7..0x004031e1; SavePregSprites 0x00403326..0x00403350;
// SaveSpriteFile 0x004034f1..0x0040351b) and the file-end inline copies used by every page (~CException 0x00403870, the CException /
// CFileException scalar deleting destructors 0x004038c0 / 0x00403930, ~CFileException 0x004039b0, CRect() 0x00403a20,
// CWnd::DoDataExchange 0x00403a30, CWnd::BeginModalState / EndModalState 0x00403a40 / 0x00403a50, the CStatic / CButton scalar deleting
// destructors 0x00403a60 / 0x00403a80). The base handlers are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint / OnTimer =
// Default(); CWnd::SetTimer / KillTimer = the USER32 calls on m_hWnd.
// ORIGINAL BUG: DrawPictures draws two sprites over the one-element m_sprites (the second is this + 0x5b4 read as a CPhasedSprite).
// ORIGINAL BUG: SavePregSprites / SaveSpriteFile build the store archive on the file even when CFile::Open failed (after the report).
// ORIGINAL QUIRKs: CreatePictures takes LoadPalette's -1 as success and leaks the palette block when a Create fails; OnSetFont ignores its
// argument; LoadSprites ignores all results but LoadSpriteFile's; UpdateValues never reads the reply. Uninitialised reads: the constructor
// leaves m_timer / m_nextTimerId / m_bitsSize / the table / the level fields unset; OnDestroy reads m_timer (a page destroyed before
// OnInitDialog's SetTimer passes the unset value to KillTimer when it is nonzero); the suite gives every such field an explicit value.
// ORIGINAL QUIRK: UpdateValues indexes m_frameTable[m_level] unchecked: falling past 0 (m_running with s_levelRising FALSE and m_level 0,
// e.g. after InitDisplay reset the level while falling) reads m_frameTable[-1] = m_running; rising at 255 reads m_frameTable[256] = m_level.
#include <windows.h>
#include <string.h>
#include "pregnancypage.h"
#include "propsheet.h"
#include "registryhandler.h"
#include "sprite.h"

// RE_CLASS(CPregnancyPage)
// RE_HOOK(CreateObject, 0x00402280)
// RE_HOOK(GetRuntimeClass, 0x00402320)
// RE_HOOK(GetMessageMap, 0x00402340)
// RE_HOOK(CPregnancyPage, 0x00402350)
// RE_HOOK(~CPregnancyPage, 0x004025a0)
// RE_HOOK(DoDataExchange, 0x004026d0)
// RE_HOOK(OnCreate, 0x00402740)
// RE_HOOK(OnDestroy, 0x004027c0)
// RE_HOOK(OnSetFont, 0x00402810)
// RE_HOOK(OnInitDialog, 0x00402820)
// RE_HOOK(OnPaint, 0x004028f0)
// RE_HOOK(OnPaletteChanged, 0x00402900)
// RE_HOOK(OnQueryNewPalette, 0x00402910)
// RE_HOOK(InitDisplay, 0x00402950)
// RE_HOOK(InitTables, 0x004029a0)
// RE_HOOK(LoadSettings, 0x004029e0)
// RE_HOOK(SaveSettings, 0x00402a00)
// RE_HOOK(CreatePictures, 0x00402a20)
// RE_HOOK(LoadPalette, 0x00402b40)
// RE_HOOK(LoadSprites, 0x00402df0)
// RE_HOOK(LoadBitmaps, 0x00402e20)
// RE_HOOK(LoadPregSprites, 0x00402e40)
// RE_HOOK(LoadSpriteFile, 0x00402fe0)
// RE_HOOK(SavePregSprites, 0x004031f0)
// RE_HOOK(SaveSpriteFile, 0x00403360)
// RE_HOOK(DrawPictures, 0x00403530)
// RE_HOOK(Tick, 0x00403580)
// RE_HOOK(DrawPregnancy, 0x004035a0)
// RE_HOOK(RedrawPicture, 0x00403690)
// RE_HOOK(UpdateGauge, 0x004036b0)
// RE_HOOK(UpdateValues, 0x004036d0)
// RE_HOOK(RunScript, 0x004037c0)
// RE_HOOK(OnKillActive, 0x00403810)
// RE_HOOK(OnSetActive, 0x00403820)
// RE_HOOK(OnTimer, 0x00403830)
// RE_HOOK(OnToggle, 0x00403850)

// Directions of the two demo sweeps (shared by all instances, as file statics in the original).
BOOL s_levelRising = TRUE;  // 0x00412138 UpdateValues: m_level counts up (TRUE) or down
BOOL s_gaugeRising = TRUE;  // 0x0041213c UpdateValues: m_gaugeValue counts up (TRUE) or down

// Runtime-type plumbing: the parent class is CPropertyPage.
static CRuntimeClass* __stdcall CPregnancyPage_GetBaseClass()  // 0x004022f0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x0041386c)
}

const CRuntimeClass CPregnancyPage::classCPregnancyPage = {
    "CPregnancyPage", sizeof(CPregnancyPage), 0xFFFF, &CPregnancyPage::CreateObject, &CPregnancyPage_GetBaseClass, NULL};  // 0x00412120
static const AFX_CLASSINIT _init_CPregnancyPage(RUNTIME_CLASS(CPregnancyPage));  // 0x00412760

static const AFX_MSGMAP* __stdcall CPregnancyPage_GetBaseMessageMap()  // 0x00402330
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x00413864)
}

// message map 0x0040f060 (entries 0x0040f068): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_PAINT, ON_BN_CLICKED(0x458, OnToggle),
// ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE
// Windows messages handled here, plus the start/stop button 0x458.
static const AFX_MSGMAP_ENTRY CPregnancyPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPregnancyPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPregnancyPage::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CPregnancyPage::OnTimer},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPregnancyPage::OnPaint},
    {WM_COMMAND, BN_CLICKED, 0x458, 0x458, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPregnancyPage::OnToggle},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CPregnancyPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CPregnancyPage::OnQueryNewPalette},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPregnancyPage::messageMap = {&CPregnancyPage_GetBaseMessageMap, CPregnancyPage_messageEntries};

// Builds a new page (MFC dynamic creation).
// 0x00402280
CObject* __stdcall CPregnancyPage::CreateObject()
{
    return new CPregnancyPage;
}

// MFC boilerplate: runtime type record.
// 0x00402320
CRuntimeClass* CPregnancyPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPregnancyPage::classCPregnancyPage;
}

// MFC boilerplate: message routing table.
// 0x00402340
const AFX_MSGMAP* CPregnancyPage::GetMessageMap() const
{
    return &CPregnancyPage::messageMap;
}

// Constructor: no sheet, no script holder, sweep stopped.
// 0x00402350
CPregnancyPage::CPregnancyPage() : CPropertyPage(CPregnancyPage::IDD)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptLoaded = FALSE;
    m_pFont = NULL;
    m_pBits = NULL;
    m_running = FALSE;
    m_levelValue = 0;
}

// Destructor: nothing by hand.
// 0x004025a0
CPregnancyPage::~CPregnancyPage()
{
}

// Links the controls: the gauge frame, the start/stop button, the picture frame, and a number box
// showing the test level (checked to stay 0..255).
// 0x004026d0
void CPregnancyPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x45a, m_gaugeFrame);
    DDX_Control(pDX, 0x458, m_toggleButton);
    DDX_Control(pDX, 0x457, m_pictureFrame);
    DDX_Text(pDX, 0x459, m_levelValue);
    DDV_MinMaxInt(pDX, m_levelValue, 0, 255);
}

// Page window created: needs a sheet (nothing ever gives it one, another sign the page is unused);
// gets a mode-1 game script holder and applies the font.
// 0x00402740
int CPregnancyPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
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

// Page going away: stop the timer, free the pixel block, empty the title.
// 0x004027c0
void CPregnancyPage::OnDestroy()
{
    if (m_timer != 0)
        ::KillTimer(m_hWnd, m_timer);
    if (m_pBits != NULL)
    {
        delete m_pBits;
        m_pBits = NULL;
    }
    SaveSettings();
    m_title.Empty();
    Default();
}

// Always uses the kit's font, whatever Windows suggests.
// 0x00402810
void CPregnancyPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Page ready: load / convert the art, create the pictures, build the frame table (same as the
// Fertility page's) and start a 100 ms timer.
// 0x00402820
BOOL CPregnancyPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    InitTables();
    if (!LoadSprites())
        return TRUE;
    if (!CreatePictures())
        return TRUE;
    m_font.Create(16, 1, 0, VARIABLE_PITCH, FF_SWISS, NULL);
    LoadSettings();
    int i = 0;
    do {
        m_frameTable[i] = i / 12 + 1;
        i++;
    } while (i < 100);
    if (i < 256) {
        for (int remaining = 256 - i; remaining != 0; remaining--) {
            m_frameTable[i] = 8;
            i++;
        }
    }
    m_frameTable[0] = 0;
    InitDisplay();
    m_timer = SetTimer(m_nextTimerId++, 100, NULL);
    return TRUE;
}

// Paint: standard handling.
// 0x004028f0
void CPregnancyPage::OnPaint()
{
    CPropertyPage::OnPaint();
}

// Another window changed the palette: re-apply ours unless the change came from this page.
// 0x00402900
void CPregnancyPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// Realise our palette and repaint both pictures.
// 0x00402910
BOOL CPregnancyPage::OnQueryNewPalette()
{
    if (!m_pictures[0]->OnQueryNewPalette())
        return FALSE;

    for (int i = 0; i < 2; i++)
        ::InvalidateRect(m_pictures[i]->m_hWnd, NULL, FALSE);

    return TRUE;
}

// Resets the demo values, draws the empty pictures and loads the CAOS query (see the file top).
// 0x00402950
BOOL CPregnancyPage::InitDisplay()
{
    m_level = 0;        // +0xa2c
    m_gaugeValue = 0;   // +0xa30
    m_unknown618 = 0;   // +0x618
    m_unknown61c = 0;   // +0x61c
    m_frame = 0;        // +0x620
    m_drawnFrame = 0;   // +0x624
    DrawPictures();
    RunScript("inst,dde: putv chem 66,dde: putv chem 59,endm");  // s_initScript 0x00412140
    return TRUE;
}

// Fills the lookup tables of picture / frame pointers.
// 0x004029a0
void CPregnancyPage::InitTables()
{
    m_frames[0] = &m_pictureFrame;
    m_frames[1] = &m_gaugeFrame;
    m_pictures[0] = &m_picture[0];
    m_pictures[1] = &m_gauge;
}

// "Load settings": an empty stub (tests a pointer that cannot be NULL).
// 0x004029e0
BOOL CPregnancyPage::LoadSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// "Save settings": the same empty stub.
// 0x00402a00
BOOL CPregnancyPage::SaveSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// Creates the baby picture (sized to the animation's first frame) and the gauge (fixed 212 x 34
// pixels), both using the game's palette; the baby overlay goes at (27, 68).
// 0x00402a20
BOOL CPregnancyPage::CreatePictures()
{
    RGBQUAD* pColors = (RGBQUAD*)new BYTE[0x400];
    if (pColors == NULL)
        return FALSE;

    // (LoadPalette returns -1, which counts as success, when the registry key cannot be opened: the
    // pictures then get an uninitialised colour table. Already listed as a quirk at the top; same as
    // R-BRK-33 in fertilitypage.cpp.)
    if (!LoadPalette(pColors)) {
        delete pColors;
        return FALSE;
    }

    CSprite* picture = (CSprite*)m_sprites[0].m_frames[0];
    ::SetRect(&m_rects[0], 0, 0, picture->m_width, picture->m_height);
    if (!m_pictures[0]->Create(m_frames[0], m_rects[0], NULL, 0x474, 2, pColors))
        return FALSE;

    ::SetRect(&m_rects[1], 0, 0, 0xd4, 0x22);
    if (!m_pictures[1]->Create(m_frames[1], m_rects[1], NULL, 0x474, 2, pColors))
        return FALSE;

    delete pColors;

    CSprite* overlay = (CSprite*)m_sprites[0].m_frames[2];
    ::SetRect(&m_drawRect, 0x1b, 0x44, overlay->m_width + 0x1b, overlay->m_height + 0x44);
    m_drawPos.x = 0x1b;
    m_drawPos.y = 0x44;
    return TRUE;
}

// Reads the game's palette.dta (256 x RGB, 6-bit values scaled by 4). Same code as the Fertility page's,
// including the unchecked strcat into the 96-byte path (see R-BRK-34 in fertilitypage.cpp).
// 0x00402b40
BOOL CPregnancyPage::LoadPalette(RGBQUAD* pColors)
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return -1;

    char path[0x60];
    registry.GetString(TRUE, "Palette Directory", path, sizeof(path), "");

    char name[] = "palette.dta";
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

// Loads the art the long way round: bitmaps -> Preg1.spr -> written back -> Pregnancy.spr written ->
// Pregnancy.spr read. Only the last step's result counts.
// 0x00402df0
BOOL CPregnancyPage::LoadSprites()
{
    LoadBitmaps();
    LoadPregSprites();
    // REVIEW-QUIRK R-BRK-38: every time the page opened it would overwrite the game's Preg1.spr and
    // Pregnancy.spr. If "Preg1.spr" were missing, the files would be rewritten from whatever frames the
    // bitmaps gave (or none), corrupting the Pregnancy.spr that the real Fertility page needs. Harmless
    // only because this page is never shown.
    SavePregSprites();
    SaveSpriteFile();
    return LoadSpriteFile();
}

// Loads the ten bitmaps "Preg_0.bmp" .. "Preg_9.bmp" as animation frames.
// 0x00402e20
BOOL CPregnancyPage::LoadBitmaps()
{
    return m_sprites[0].LoadFrames("Preg", 10);
}

// Reads "Preg1.spr" into the same animation object.
// 0x00402e40
BOOL CPregnancyPage::LoadPregSprites()
{
    CFile file;
    CFileException e;
    char name[0x40];

    // m_sprites starts at this+0x58c with a 0x28 stride; m_bitsSize is at this+0x5b4;
    // the per-sprite m_bitsSize is at sprite+0x24.
    m_bitsSize = 0;
    for (int i = 0; i < 1; i++) {
        wsprintfA(name, "Preg%d.spr", i + 1);
        if (!file.Open(name, CFile::modeRead, &e)) {
            if (!e.ReportError(MB_OK, 0))
                AfxMessageBox("Can not create data file.", MB_OK, 0);
            return FALSE;
        }
        CArchive ar(&file, CArchive::load, 0x1000, NULL);
        // REVIEW-QUIRK R-BRK-39: SerializeFrames overwrites the frame list without deleting the ten frames
        // LoadBitmaps just loaded, so they leak (dormant: the page is never shown).
        m_sprites[i].SerializeFrames(ar, NULL);
        m_bitsSize += m_sprites[i].m_bitsSize;
        ar.Flush();
        file.Close();
    }
    return TRUE;
}

// Reads "Pregnancy.spr": a 2-byte count (skipped), the pixel total, then the animation, with all
// frames' pixels in one block owned by the page.
// 0x00402fe0
BOOL CPregnancyPage::LoadSpriteFile()
{
    CFile file;
    CFileException e;
    char name[0x40] = "Pregnancy.spr";

    if (!file.Open(name, CFile::modeRead, &e)) {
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

    int i = 0;
    do {
        m_sprites[i].SerializeFrames(ar, pBits);
        pBits += m_sprites[i].m_bitsSize;
        i++;
    } while (i != 1);

    ar.Flush();
    file.Close();
    return TRUE;
}

// Writes the animation back out as "Preg1.spr".
// 0x004031f0
void CPregnancyPage::SavePregSprites()
{
    CFile file;
    CFileException e;
    char name[64];

    for (int i = 0; i < 1; i++) {
        wsprintfA(name, "Preg%d.spr", i + 1);
        if (!file.Open(name, CFile::modeCreate | CFile::modeWrite, &e)) {
            if (!e.ReportError(MB_OK, 0))
                AfxMessageBox("Can not create data file.", MB_OK, 0);
        }
        CArchive ar(&file, CArchive::store, 0x1000, NULL);
        m_sprites[i].SerializeFrames(ar, NULL);
        ar.Flush();
        file.Close();
    }
}

// Writes "Pregnancy.spr": count, pixel total, then the animation.
// 0x00403360
void CPregnancyPage::SaveSpriteFile()
{
    CFile file;
    // inline CFileException ctor: CException(), CString(), vtable 0x0040f3a0,
    // m_cause = 0, m_lOsError = -1, CString = (LPCSTR)NULL
    CFileException e;
    char name[0x40] = "Pregnancy.spr";

    if (!file.Open(name, CFile::modeCreate | CFile::modeWrite, &e)) {   // 0x1001
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not create data file.", MB_OK, 0);
    }

    CArchive ar(&file, CArchive::store, 0x1000, NULL);   // store == 0

    // ar << (WORD)2;  (m_lpBufCur +0x24, m_lpBufMax +0x28)
    if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
        ar.Flush();
    // REVIEW-QUIRK R-BRK-40: the count written is 2, but only one animation follows. Readers skip the count
    // (they know how many to expect), so it does no harm.
    *(WORD*)ar.m_lpBufCur = 2;
    ar.m_lpBufCur += sizeof(WORD);

    // ar << (DWORD)m_bitsSize;  (DWORD m_bitsSize at +0x5b4, read before the flush test)
    DWORD bitsSize = m_bitsSize;
    if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(DWORD))
        ar.Flush();
    *(DWORD*)ar.m_lpBufCur = bitsSize;
    ar.m_lpBufCur += sizeof(DWORD);

    int count = 1;
    CPhasedSprite* sprite = m_sprites;   // CPhasedSprite m_sprites[1] at +0x58c, stride 0x28
    do {
        sprite->SerializeFrames(ar, NULL);
        count--;
        sprite++;
    } while (count != 0);

    ar.Flush();
    file.Close();
}

// Draws the empty backgrounds (see the ORIGINAL BUG at the top: it also "draws" a second, nonexistent sprite).
// 0x00403530
void CPregnancyPage::DrawPictures()
{
    POINT pt = {0, 0};
    for (int i = 0; i < 2; i++)
        m_sprites[i].Draw(m_pictures[i]->m_pDIB, FALSE, &pt, NULL, 0);
}

// One 100 ms step: advance the demo values and redraw.
// 0x00403580
void CPregnancyPage::Tick()
{
    if (UpdateValues()) {
        DrawPregnancy();
        UpdateGauge();
    }
}

// When the level crosses zero, switch the whole background (frame 0 = no pregnancy, frame 1 =
// pregnant) over a fixed 100 x 113 area; otherwise, if the wanted baby frame changed, draw it at (27, 68).
// 0x004035a0
void CPregnancyPage::DrawPregnancy()
{
    int phase = m_level != 0;
    if (m_sprites[0].m_phase != phase) {
        POINT pt = {0, 0};
        RECT rect = {0, 0, 100, 113};
        m_sprites[0].Draw(m_pictures[0]->m_pDIB, FALSE, &pt, &rect, phase);
        RedrawPicture(NULL);
        m_sprites[0].m_phase = phase;
        m_drawnFrame = 0;
        return;
    }
    if (m_drawnFrame != m_frame) {
        RECT rect = m_drawRect;
        m_sprites[0].Draw(m_pictures[0]->m_pDIB, FALSE, &m_drawPos, &rect, m_frame + 1);
        RedrawPicture(&rect);
        m_drawnFrame = m_frame;
    }
}

// Copies (part of) the baby picture to the screen.
// 0x00403690
void CPregnancyPage::RedrawPicture(RECT* pRect)
{
    m_pictures[0]->Draw(pRect, 0, 0);
}

// Moves the gauge needle to the demo gauge value.
// 0x004036b0
void CPregnancyPage::UpdateGauge()
{
    m_gauge.SetValue(m_gaugeValue);
}

// Runs the CAOS query (the answer is ignored), then moves the level one step up or down while the
// sweep is on (bouncing between 0 and 255), always moves the gauge value likewise, picks the baby frame
// for the level and shows the level in the number box.
// 0x004036d0
BOOL CPregnancyPage::UpdateValues()
{
    if (m_scriptLoaded != 0) {
        if (m_pSheet->RequestReply(m_macro)) {
            if (m_running != 0) {
                if (s_levelRising == 0) {
                    if (m_running != 0) {
                        m_level = m_level - 1;
                        if (m_level < 1) {
                            s_levelRising = 1;
                        }
                    }
                } else {
                    m_level = m_level + 1;
                    if (m_level > 0xfe) {
                        s_levelRising = 0;
                    }
                }
            }
            if (s_gaugeRising == 0) {
                m_gaugeValue = m_gaugeValue - 1;
                if (m_gaugeValue < 1) {
                    s_gaugeRising = 1;
                }
            } else {
                m_gaugeValue = m_gaugeValue + 1;
                if (m_gaugeValue > 0xfe) {
                    s_gaugeRising = 0;
                }
            }
            m_frame = m_frameTable[m_level];
            m_levelValue = m_level;
            UpdateData(FALSE);
            return TRUE;
        }
    }
    return FALSE;
}

// Hands the CAOS query to the game-side holder (run later by UpdateValues).
// 0x004037c0
BOOL CPregnancyPage::RunScript(LPCSTR script)
{
    if (m_macro == 0) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    if (script == NULL) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    m_scriptLoaded = m_pSheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Leaving the tab: standard behaviour.
// 0x00403810
BOOL CPregnancyPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: standard behaviour.
// 0x00403820
BOOL CPregnancyPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Timer tick: our 100 ms timer -> one demo step.
// 0x00403830
void CPregnancyPage::OnTimer(UINT nIDEvent)
{
    if (m_timer == nIDEvent) {
        Tick();
        return;
    }
    Default();
    return;
}

// The start/stop button: toggles the level sweep.
// 0x00403850
void CPregnancyPage::OnToggle()
{
    m_running = (m_running == 0);
}
