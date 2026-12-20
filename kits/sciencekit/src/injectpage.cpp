// ---- Overview (plain English) ----
// The Injections page (see injectpage.h). Set-up loads the syringe picture
// (Dose.bmp), the sprites (dosage.spr and its coloured variants) and the
// medicine names (injections.str). Dragging the slider redraws the liquid
// level; "Go" sends the injection to the game and starts a 10 ms timer that
// animates the plunger and the emptying syringe.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Injections" page CInjectPage (reconstruction; queue groups 17-18 = queues 17 / 18,
// CInjectPage A / B, prep 2026-12-13). Class declaration: src/injectpage.h (members, layout, constructor / destructor, quirks and bugs).
// Written from ScienceKit.exe's own bytes, with the siblings' texts where the member is the same (Health Kit's CStatePage /
// CScannerPage, Breeder's Kit's CPregnancyPage, Owner's Kit's CPhotoPage; read-only) (archive/match/verify_ported_g17_18.py ->
// archive/logs/verify-ported-g17-18.log).
// ORIGINAL QUIRKs / BUGs to reproduce (see the header and the reference): OnSetFont ignores its argument; OnCreate overwrites m_macro;
// OnInitDialog returns TRUE when Create fails; LoadSettings / SaveSettings test &m_registry; LoadSpriteFile's open error says "create";
// LoadInjectScript shifts m_amount in place; OnVScroll's table index is unchecked; OnSelChange deletes the frames without emptying the
// arrays; LoadSpriteFile leaks an older m_pBits; OnTimer's GetSafeHwnd test covers this == NULL.
// IMPLEMENT_DYNCREATE(CInjectPage, CPropertyPage) and the message map are written out below (not hooked).
#include <windows.h>
#include <string.h>
#include "injectpage.h"
#include "sciencesheet.h"
#include "dib.h"

// RE_CLASS(CInjectPage)
// RE_HOOK(CreateObject, 0x00409b30)
// RE_HOOK(GetRuntimeClass, 0x00409bd0)
// RE_HOOK(GetMessageMap, 0x00409bf0)
// RE_HOOK(CInjectPage, 0x00409c00)
// RE_HOOK(~CInjectPage, 0x00409eb0)
// RE_HOOK(DoDataExchange, 0x00409fe0)
// RE_HOOK(OnCreate, 0x0040a020)
// RE_HOOK(OnDestroy, 0x0040a0a0)
// RE_HOOK(OnSetFont, 0x0040a0f0)
// RE_HOOK(OnInitDialog, 0x0040a100)
// RE_HOOK(TogglePause, 0x0040a2a0)
// RE_HOOK(StopTimer, 0x0040a2c0)
// RE_HOOK(OnPaint, 0x0040a2f0)
// RE_HOOK(OnPaletteChanged, 0x0040a300)
// RE_HOOK(OnQueryNewPalette, 0x0040a310)
// RE_HOOK(Setup, 0x0040a320)
// RE_HOOK(LoadSettings, 0x0040a380)
// RE_HOOK(SaveSettings, 0x0040a400)
// RE_HOOK(InitPage, 0x0040a450)
// RE_HOOK(LoadInjections, 0x0040a460)
// RE_HOOK(ApplySelection, 0x0040a680)
// RE_HOOK(LoadSprites, 0x0040a690)
// RE_HOOK(LoadSpriteFile, 0x0040a6a0)
// RE_HOOK(SetLevel, 0x0040a880)
// RE_HOOK(OnStateChange, 0x0040a990)
// RE_HOOK(Animate, 0x0040a9a0)
// RE_HOOK(LoadInjectScript, 0x0040aaf0)
// RE_HOOK(Inject, 0x0040ac20)
// RE_HOOK(OnKillActive, 0x0040ac50)
// RE_HOOK(OnSetActive, 0x0040ac60)
// RE_HOOK(OnTimer, 0x0040ac70)
// RE_HOOK(OnSelChange, 0x0040aca0)
// RE_HOOK(OnVScroll, 0x0040af90)
// RE_HOOK(OnGo, 0x0040b000)
// RE_HOOK(OnCmdClose, 0x0040b070)

// MFC run-time type plumbing: the base class is CPropertyPage.
static CRuntimeClass* __stdcall CInjectPage_GetBaseClass()  // 0x00409ba0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CInjectPage::classCInjectPage = {
    "CInjectPage", sizeof(CInjectPage), 0xFFFF, &CInjectPage::CreateObject, &CInjectPage_GetBaseClass, NULL};  // 0x004164e0
static const AFX_CLASSINIT _init_CInjectPage(RUNTIME_CLASS(CInjectPage));

// Messages not handled here go on to CPropertyPage's table.
static const AFX_MSGMAP* __stdcall CInjectPage_GetBaseMessageMap()  // 0x00409be0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// Window messages handled by the page: list change, slider, Go button, ...
// message map 0x00412ec8 (entries 0x00412ed0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_PAINT, ON_CBN_SELCHANGE(0x456, OnSelChange),
// ON_WM_VSCROLL, ON_BN_CLICKED(0x457, OnGo), ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x488, OnCmdClose)
static const AFX_MSGMAP_ENTRY CInjectPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CInjectPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CInjectPage::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CInjectPage::OnTimer},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CInjectPage::OnPaint},
    {WM_COMMAND, 1 /* CBN_SELCHANGE */, 0x456, 0x456, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CInjectPage::OnSelChange},
    {WM_VSCROLL, 0, 0, 0, AfxSig_vwwW, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, CScrollBar*))&CInjectPage::OnVScroll},
    {WM_COMMAND, 0 /* BN_CLICKED */, 0x457, 0x457, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CInjectPage::OnGo},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CInjectPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CInjectPage::OnQueryNewPalette},
    {WM_COMMAND, 0, 0x488, 0x488, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CInjectPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CInjectPage::messageMap = {&CInjectPage_GetBaseMessageMap, CInjectPage_messageEntries};

// Lets MFC create the page from its class record (DYNCREATE boilerplate).
// 0x00409b30
CObject* __stdcall CInjectPage::CreateObject()
{
    return new CInjectPage;
}

// Returns the run-time class record (MFC boilerplate).
// 0x00409bd0
CRuntimeClass* CInjectPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CInjectPage::classCInjectPage;
}

// Returns the message table (MFC boilerplate).
// 0x00409bf0
const AFX_MSGMAP* CInjectPage::GetMessageMap() const
{
    return &CInjectPage::messageMap;
}

// Constructor: dialog template 144; fixed positions of the plunger and liquid
// within the syringe picture (pixels): plunger at (80,190), liquid area
// (35,10)-(105,223).
// 0x00409c00
CInjectPage::CInjectPage() : CPropertyPage(CInjectPage::IDD)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptLoaded = FALSE;
    m_pFont = NULL;
    m_timer = 0;
    m_pBits = NULL;
    m_plungerPos.x = 0x50;
    m_plungerPos.y = 0xbe;
    SetRect(&m_plungerRect, 0x50, 0xbe, 0x6d, 0xf1);
    m_liquidPos.x = 0x23;
    m_liquidPos.y = 10;
    SetRect(&m_liquidRect, 0x23, 10, 0x69, 0xdf);
    SetRect(&m_levelRect, m_liquidRect.left, m_liquidRect.top, m_liquidRect.right, 0xdf);
}

// Destructor: nothing to do by hand.
// 0x00409eb0
CInjectPage::~CInjectPage()
{
}

// Connects the slider, the medicine list and the picture frame to the members.
// 0x00409fe0
void CInjectPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x455, m_slider);
    DDX_Control(pDX, 0x456, m_combo);
    DDX_Control(pDX, 0x474, m_frame);
}

// WM_CREATE: refuses to exist without a sheet, gets a mode-1 macro from the
// game and applies the font.
// 0x0040a020
int CInjectPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL) {
        return -1;
    }
    if ((int)Default() == -1) {
        return -1;
    }
    // ORIGINAL QUIRK: the old macro value is passed in and replaced by the result
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0) {
        return -1;
    }
    if (m_pFont != NULL) {
        ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    }
    return 0;
}

// WM_DESTROY: stops the timer, saves the chosen medicine, frees the sprite pixels.
// 0x0040a0a0
void CInjectPage::OnDestroy()
{
    if (m_timer != 0)
        ::KillTimer(m_hWnd, m_timer);
    SaveSettings();
    if (m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
    m_title.Empty();
    Default();
}

// Always uses the sheet's font, whatever Windows suggests.
// 0x0040a0f0
void CInjectPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Dialog ready: sets the slider to 0-255 with a tick every 32 and starts it at
// 255 (top = empty syringe), loads the picture, builds the dose -> height
// table, draws the empty syringe, restores the chosen medicine and fills the list.
// 0x0040a100
BOOL CInjectPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_paused = m_pSheet->IsSheetPaused();
    m_running = !m_paused;
    InitPage();
    m_slider.SetRange(0, 0xff, FALSE);
    ::SendMessage(m_slider.m_hWnd, TBM_SETTICFREQ, 0x20, 0);
    ::SendMessage(m_slider.m_hWnd, TBM_SETPOS, TRUE, 0xff);
    RECT rect;
    ::GetClientRect(m_frame.m_hWnd, &rect);
    if (!m_picture.Create(&m_frame, rect, "Dose.bmp", 0x474, 1, NULL))
        return TRUE;
    int height = m_levelRect.bottom - m_levelRect.top;
    for (int i = 0; i < 256; i++)
        m_levelTable[i] = i * height / 256;
    m_level = 0;
    m_busy = FALSE;
    m_state = 0;
    if (LoadSprites())
    {
        RECT clip = m_liquidRect;
        clip.top = 0xdf;
        m_sprites[0].Draw(m_picture.m_pDIB, FALSE, &m_plungerPos, NULL, 0);
        m_sprites[1].Draw(m_picture.m_pDIB, FALSE, &m_liquidPos, &clip, 1);
    }
    LoadSettings();
    LoadInjections();
    OnSelChange();
    return TRUE;
}

// Pause state of the kit changed: flip the flag ("Go" is ignored while paused).
// 0x0040a2a0
void CInjectPage::TogglePause()
{
    m_paused = !m_paused;
}

// Stops the animation timer (window closing).
// 0x0040a2c0
void CInjectPage::StopTimer()
{
    if (m_timerRunning) {
        ::KillTimer(m_hWnd, m_timer);
        m_timerRunning = FALSE;
    }
}

// WM_PAINT: default painting (the picture control paints itself).
// 0x0040a2f0
void CInjectPage::OnPaint()
{
    Default();
}

// Another window changed the palette: re-apply ours.
// 0x0040a300
void CInjectPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// We get the focus: let the picture realise its palette.
// 0x0040a310
BOOL CInjectPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Prepares the page before it is added to the sheet: owner, tab text (no
// icon), font.
// 0x0040a320
BOOL CInjectPage::Setup(CScienceSheet* sheet, LPCSTR title, CFont* font)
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

// Reads the chosen medicine from the kit's registry key ("Chemical"); values
// outside 0-10 become 0.
// REVIEW-QUIRK R-SCI-17: the default passed to GetInt is m_chemical, which
// has never been set (the constructor leaves it alone). On a first run that
// garbage is written to the registry as the default; the range check below
// then turns it into 0 for this run.
// 0x0040a380
BOOL CInjectPage::LoadSettings()
{
    if (&m_pSheet->m_registry == NULL)
        return FALSE;

    char name[0x60];
    int value;
    wsprintf(name, "Chemical");
    m_pSheet->m_registry.GetInt(FALSE, name, &value, m_chemical);
    if (value < 0 || value > 10)
        value = 0;
    m_chemical = value;
    return TRUE;
}

// Saves the chosen medicine to the kit's registry key.
// 0x0040a400
BOOL CInjectPage::SaveSettings()
{
    // m_pSheet (+0x8c) is read once into a local, like Ghidra's iVar1.
    CScienceSheet* pSheet = m_pSheet;

    // The registry handler is embedded in the sheet (CPropSheet::m_registry, +0x94),
    // so this tests (pSheet + 0x94) == 0. It is only true for a NULL sheet and is
    // otherwise dead; the original test is kept as is.
    if (&pSheet->m_registry == NULL)
        return FALSE;

    char name[0x60];
    wsprintf(name, "Chemical");

    // SetInt(machine, name, value): machine = FALSE selects m_hUser (HKEY_CURRENT_USER).
    // m_chemical is the int at +0x118, just past m_picture (+0xb4, 0x64 bytes).
    pSheet->m_registry.SetInt(FALSE, name, m_chemical);
    return TRUE;
}

// Placeholder for page set-up; does nothing.
// 0x0040a450
BOOL CInjectPage::InitPage()
{
    return TRUE;
}

// Fills the medicine list from injections.str (in the game folder): exactly
// seven MFC strings. Then selects the saved medicine.
// 0x0040a460
BOOL CInjectPage::LoadInjections()
{
    ::SendMessage(m_combo.m_hWnd, CB_RESETCONTENT, 0, 0);
    // The result is ignored, so the hidden "Cheese" privilege level changes
    // nothing here. The 0-10 range accepted by LoadSettings and the 17 cases in
    // OnSelChange suggest that a longer, privileged medicine list was planned.
    m_pSheet->CheckPrivileges("Cheese");
    char name[96];
    strcpy(name, "injections.str");
    CFile file;
    CFileException e;
    if (!file.Open(name, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not open data file.", MB_OK, 0);
        return FALSE;
    }
    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    CString text;
    WPARAM wParam = 0;
    do {
        ar >> text;
        if (::SendMessage(m_combo.m_hWnd, CB_INSERTSTRING, wParam, (LPARAM)(LPCSTR)text) != wParam)
            return FALSE;
        wParam = wParam + 1;
    } while ((int)wParam < 7);
    text.Empty();
    ::SendMessage(m_combo.m_hWnd, CB_SETCURSEL, m_chemical, 0);
    m_lastSel = m_chemical;
    return TRUE;
}

// Placeholder called when the medicine changes; does nothing.
// 0x0040a680
BOOL CInjectPage::ApplySelection()
{
    return TRUE;
}

// Loads the default (blue) syringe sprites.
// 0x0040a690
BOOL CInjectPage::LoadSprites()
{
    return LoadSpriteFile("dosage.spr", TRUE);
}

// Reads a syringe sprite file: a 2-byte count (ignored), the size of the pixel
// block, then the plunger animation and the liquid picture, whose pixels are
// put one after the other in a single block (m_pBits).
// 0x0040a6a0
BOOL CInjectPage::LoadSpriteFile(LPCSTR fileName, BOOL unused)
{
    CFile file;
    CFileException e;
    if (!file.Open(fileName, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0)) {
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        }
        return FALSE;
    }
    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    WORD count;
    ar >> count;
    ar >> m_bitsSize;
    BYTE* pBits = new BYTE[m_bitsSize];
    m_pBits = pBits;
    if (pBits == NULL) {
        return FALSE;
    }
    m_sprites[0].SerializeFrames(ar, pBits);
    m_sprites[1].SerializeFrames(ar, pBits + m_sprites[0].m_bitsSize);
    ar.Flush();
    file.Close();
    return TRUE;
}

// Draws the liquid at a new height. Only the strip between the old and the new
// height is redrawn: from the full-syringe picture (frame 1) when rising, from
// the empty one (frame 0) when falling. The plunger is shown up (frame 0) or,
// while the animation empties the syringe, down (frame 5). Then the changed
// parts are copied to the screen.
// 0x0040a880
void CInjectPage::SetLevel(int level)
{
    if (m_level == level) {
        return;
    }

    RECT rect = m_liquidRect;
    rect.bottom = m_levelRect.bottom;
    BOOL rising;

    if (m_level < level) {
        rect.top = m_levelRect.bottom - level;
        rect.bottom = m_levelRect.bottom - m_level;
        rising = TRUE;
        m_plungerFrame = 0;
    } else {
        rect.top = m_levelRect.bottom - m_level;
        rect.bottom = m_levelRect.bottom - level;
        rising = FALSE;
        if (m_dragging != 1) {
            m_plungerFrame = 5;
        } else {
            m_plungerFrame = 0;
        }
    }

    m_level = level;
    m_sprites[1].Draw(m_picture.m_pDIB, FALSE, &m_liquidPos, &rect, rising);
    m_sprites[0].Draw(m_picture.m_pDIB, FALSE, &m_plungerPos, NULL, m_plungerFrame);
    m_picture.Draw(&m_plungerRect, 0, 0);
    m_picture.Draw(&rect, 0, 0);
    m_dragging = FALSE;
}

// Hook called when the animation switches between emptying and refilling; empty.
// 0x0040a990
void CInjectPage::OnStateChange(BOOL filling)
{
}

// One animation step (every 10 ms after "Go"):
//   state 1: show plunger frames 0-5 one per step (pushing down);
//   state 2: lower the liquid 4 pixels per step until empty;
//   state 3: show plunger frames 5-0 (pulling back), then reset the slider to
//            "empty" and stop the timer.
// 0x0040a9a0
void CInjectPage::Animate()
{
    int state = m_state;
    if (state == 1) {
        if (m_plungerFrame < 6) {
            m_busy = TRUE;
            m_sprites[0].Draw(m_picture.m_pDIB, FALSE, &m_plungerPos, NULL, m_plungerFrame);
            m_picture.Draw(&m_plungerRect, 0, 0);
            m_dragging = FALSE;
            m_plungerFrame = m_plungerFrame + 1;
            return;
        }
        m_state = 2;
        OnStateChange(TRUE);
    lowerLevel:
        if (m_level != 0) {
            int level = m_level - 4;
            if (level < 1) {
                level = 0;
            }
            SetLevel(level);
            return;
        }
        m_state = 3;
        m_plungerFrame = 6;
        OnStateChange(FALSE);
    } else {
        if (state == 2) {
            goto lowerLevel;
        }
        if (state != 3) {
            goto killTimer;
        }
    }
    if (m_plungerFrame != 0) {
        m_plungerFrame = m_plungerFrame - 1;
        m_sprites[0].Draw(m_picture.m_pDIB, FALSE, &m_plungerPos, NULL, m_plungerFrame);
        m_picture.Draw(&m_plungerRect, 0, 0);
        m_busy = FALSE;
        return;
    }
    m_state = 0;
    ::SendMessage(m_slider.m_hWnd, TBM_SETPOS, TRUE, 0xff);
killTimer:
    KillTimer(m_timer);
}

// Builds the injection script and gives it to the game macro:
// "inst,chem <medicine + 100> <dose / 8>,endm". In CAOS, CHEM n amount adds
// amount to chemical n of the creature (capped at 255; the game only uses the
// low byte of amount). So a full syringe (255) gives 31 units.
// 0x0040aaf0
BOOL CInjectPage::LoadInjectScript(int unused)
{
    if (m_macro == 0) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    char line[0x60] = {0};
    char script[0x1000] = {0};
    wsprintf(script, "inst,");
    // (Divides m_amount itself: the ORIGINAL BUG in the header. In practice it does
    // no harm: "Go" needs liquid in the syringe, which needs a new slider drag,
    // which sets m_amount afresh.)
    m_amount >>= 3;
    // List position -> chemical number (100 = Energy ... 106 = Anti-oxidant).
    m_chemical += 100;
    wsprintf(line, "chem %d %d,", m_chemical, m_amount);
    strcat(script, line);
    strcat(script, "endm");
    m_chemical -= 100;
    m_scriptLoaded = m_pSheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Sends the injection: loads the script and runs it in the game (the reply,
// which is empty, is not looked at).
// 0x0040ac20
BOOL CInjectPage::Inject()
{
    if (!LoadInjectScript(0)) {
        return FALSE;
    }
    m_pSheet->RequestReply(m_macro);
    return TRUE;
}

// Leaving the page: default behaviour.
// 0x0040ac50
BOOL CInjectPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the page: default behaviour.
// 0x0040ac60
BOOL CInjectPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: the animation timer runs the next animation step.
// 0x0040ac70
void CInjectPage::OnTimer(UINT nIDEvent)
{
    if (this == NULL || m_hWnd == NULL) {
        StopTimer();
        return;
    }
    if (m_timer == nIDEvent) {
        Animate();
        return;
    }
    Default();
}

// A different medicine was chosen. During an injection the choice is undone.
// Otherwise: empty the syringe, reset the slider, throw away the old sprites
// and load the syringe sprites in the medicine's colour (ydosage, odosage,
// bdosage, cdosage, pdosage, sdosage or dosage.spr), then redraw everything.
// 0x0040aca0
void CInjectPage::OnSelChange()
{
    if (m_busy) {
        ::SendMessage(m_combo.m_hWnd, CB_SETCURSEL, m_lastSel, 0);
        return;
    }
    m_chemical = m_lastSel = (int)::SendMessage(m_combo.m_hWnd, CB_GETCURSEL, 0, 0);
    ApplySelection();
    while (m_level != 0) {
        m_dragging = TRUE;
        int level = m_level - 4;
        if (level < 1) {
            level = 0;
        }
        SetLevel(level);
    }
    m_level = 0;
    m_state = 0;
    ::SendMessage(m_slider.m_hWnd, TBM_SETPOS, TRUE, 0xff);
    m_level = 0;
    RECT clip;
    clip.left = m_liquidRect.left;
    m_busy = FALSE;
    m_state = 0;
    clip.right = m_liquidRect.right;
    clip.bottom = m_liquidRect.bottom;
    clip.top = 0xdf;
    for (int i = 0; i < 6; i++) {
        if (m_sprites[0].m_frames.m_pData[i] != NULL) {
            delete m_sprites[0].m_frames.m_pData[i];
        }
    }
    for (int i = 0; i < 2; i++) {
        if (m_sprites[1].m_frames.m_pData[i] != NULL) {
            delete m_sprites[1].m_frames.m_pData[i];
        }
    }
    if (m_pBits != NULL) {
        delete m_pBits;
        m_pBits = NULL;
    }
    LPCSTR file;
    // Medicine -> syringe sprite file; positions above 6 are only reachable with a
    // longer list than the seven names shipped.
    switch (m_chemical) {
    case 0:
        file = "ydosage.spr";
        break;
    case 1:
        LoadSpriteFile("odosage.spr", FALSE);
        m_sprites[1].Draw(m_picture.m_pDIB, FALSE, &m_liquidPos, &clip, 1);
        m_sprites[0].Draw(m_picture.m_pDIB, FALSE, &m_plungerPos, NULL, 0);
        m_picture.Draw(NULL, 0, 0);
        return;
    case 2:
    case 7:
    case 14:
        file = "bdosage.spr";
        break;
    case 3:
    case 8:
    case 13:
        file = "cdosage.spr";
        break;
    case 4:
    case 9:
    case 12:
        file = "pdosage.spr";
        break;
    case 5:
        file = "sdosage.spr";
        break;
    case 6:
    case 11:
    case 16:
        file = "dosage.spr";
        break;
    case 10:
    case 15:
        file = "odosage.spr";
        break;
    default:
        file = "bdosage.spr";
        break;
    }
    LoadSpriteFile(file, FALSE);
    m_sprites[0].Draw(m_picture.m_pDIB, FALSE, &m_plungerPos, NULL, 0);
    m_sprites[1].Draw(m_picture.m_pDIB, FALSE, &m_liquidPos, &clip, 1);
    m_picture.Draw(NULL, 0, 0);
}

// WM_VSCROLL: the dose slider moved (ignored during an injection). The dose is
// 255 minus the slider position, because the slider's top is position 0;
// the liquid is redrawn at the matching height.
// 0x0040af90
void CInjectPage::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
    if (m_state != 0) {
        return;
    }
    m_dragging = TRUE;
    // In plain words: pScrollBar is the control that sent the message. The slider
    // always sends its own handle, so this works in practice; but a WM_VSCROLL
    // with no control attached (for example a synthetic message from another
    // program) gives NULL here and the kit crashes reading pScrollBar->m_hWnd.
    // KQUIRK-2 (ORIGINAL BUG, kept; xpvalidate/NOTES-kits-data.md): pScrollBar is not NULL-tested (0x0040afba); a
    // WM_VSCROLL with lParam 0 (not from the trackbar) crashes the original and the reconstruction alike
    int amount = 0xff - (int)::SendMessage(pScrollBar->m_hWnd, TBM_GETPOS, 0, 0);
    m_amount = amount;
    SetLevel(m_levelTable[amount]);
    CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

// "Go" button: if not paused, not already injecting, the syringe is not empty
// and a medicine is chosen, start the 10 ms animation timer and send the
// injection to the game.
// 0x0040b000
void CInjectPage::OnGo()
{
    if (m_paused || m_state != 0 || m_level == 0 || m_chemical < 0) {
        return;
    }
    m_timer = SetTimer(++m_nextTimerId, 10, NULL);
    m_state = 1;
    m_plungerFrame = 0;
    m_timerRunning = TRUE;
    Inject();
}

// The page's Close button: closes the whole kit.
// 0x0040b070
void CInjectPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
