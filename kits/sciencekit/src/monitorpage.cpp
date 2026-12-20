// ---- Overview (plain English) ----
// The Biochemistry page (see monitorpage.h). Start-up (OnInitDialog) loads
// the chemical names and themes, prepares the off-screen graph with its axes
// and selects the saved theme. Then every second OnTimer -> UpdateTrace asks
// the game for the four chemical levels and draws the next 4-pixel piece of
// each line; when the lines reach the right edge the graph scrolls left by
// 50 pixels. Changing a drop-down or a theme reloads the game script and
// clears the graph. The CAOS sent is "inst,dde: putv chem A,dde: putv chem
// B,dde: putv chem C,dde: putv chem D,endm": CHEM n is the level of chemical
// n in the selected creature, PUTV writes it as text plus '|', so the reply
// looks like "12|0|255|37" (the game turns the final '|' into the end of
// the string).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Biochemistry" page CMonitorPage (reconstruction; queue groups 21-22 = queues 21 /
// 22, CMonitorPage A / B, prep 2026-12-18). Class declaration: src/monitorpage.h (members, layout, constructor / destructor, quirks and
// bugs). Written from ScienceKit.exe's own bytes, with the siblings' texts where the member is the same (Health Kit's CStatePage, Funeral
// Kit's CPhotoPage / CGravePage; read-only) (archive/match/verify_ported_g21_22.py -> archive/logs/verify-ported-g21-22.log). The class
// spans queues 21-24: queues 23 / 24 (CMonitorPage C / D, queue groups 23-24 prep 2026-12-18, archive/match/verify_ported_g23_24.py ->
// archive/logs/verify-ported-g23-24.log) append their RE_HOOK lines after queue 22's and their bodies after the queue 23 marker below.
// ORIGINAL QUIRKs / BUGs to reproduce (see the header and the reference): OnSetFont ignores its argument; OnCreate overwrites m_macro;
// OnInitDialog ignores its helpers' results; LoadSettings / SaveSettings test &m_registry; InitBitmap's fill size is in bits per pixel;
// LoadAllChemicals goes on after a failed Open; SaveThemes has no bounds check on m_themeData.
// Queues 23 / 24: ORIGINAL QUIRKs / BUGs in the header (OnChemSelChange's m_combos[m_chemMap[nCombo]], ReadReply's / ApplyTheme's
// unchecked indexes, OnAdd's unbounded copy, OnRemove's m_theme + 1, LoadThemes' current directory, ...).
// IMPLEMENT_DYNCREATE(CMonitorPage, CPropertyPage) and the message map (complete, program order) are written out below (not hooked).
#include <windows.h>
#include <string.h>
#include "monitorpage.h"
#include "sciencesheet.h"
#include "addthemedlg.h"
#include "parsenumber.h"

// RE_CLASS(CMonitorPage)
// RE_HOOK(CreateObject, 0x00403110)
// RE_HOOK(GetRuntimeClass, 0x004031b0)
// RE_HOOK(GetMessageMap, 0x004031d0)
// RE_HOOK(CMonitorPage, 0x004031e0)
// RE_HOOK(~CMonitorPage, 0x00403600)
// RE_HOOK(DoDataExchange, 0x004037e0)
// RE_HOOK(OnCreate, 0x00403880)
// RE_HOOK(OnDestroy, 0x00403920)
// RE_HOOK(TogglePause, 0x00403a10)
// RE_HOOK(OnSetFont, 0x00403a30)
// RE_HOOK(OnInitDialog, 0x00403a40)
// RE_HOOK(OnPaint, 0x00403b40)
// RE_HOOK(OnPaletteChanged, 0x00403c00)
// RE_HOOK(OnQueryNewPalette, 0x00403c10)
// RE_HOOK(Setup, 0x00403c20)
// RE_HOOK(Reload, 0x00403c80)
// RE_HOOK(StopTimer, 0x00403ca0)
// RE_HOOK(LoadSettings, 0x00403cd0)
// RE_HOOK(SaveSettings, 0x00403da0)
// RE_HOOK(LoadAllChemicals, 0x00403e50)
// RE_HOOK(MakeChemicalsFile, 0x00404030)
// RE_HOOK(SaveThemes, 0x00404330)
// RE_HOOK(InitComboPointers, 0x004045f0)
// RE_HOOK(CreatePens, 0x00404630)
// RE_HOOK(InitBitmap, 0x004046a0)
// RE_HOOK(LoadChemicals, 0x00404840)
// RE_HOOK(LoadThemes, 0x00404b00)
// RE_HOOK(InitTraceTable, 0x00404d50)
// RE_HOOK(ClearTrace, 0x00404de0)
// RE_HOOK(FillBackground, 0x00404ec0)
// RE_HOOK(ApplyTheme, 0x00404fc0)
// RE_HOOK(ReadSelections, 0x00405070)
// RE_HOOK(ResetTrace, 0x004050d0)
// RE_HOOK(UpdateTrace, 0x004050e0)
// RE_HOOK(ReadReply, 0x004052e0)
// RE_HOOK(ScrollTrace, 0x00405360)
// RE_HOOK(DrawGrid, 0x004053c0)
// RE_HOOK(OnChemSelChange, 0x00405760)
// RE_HOOK(LoadMonitorScript, 0x004057d0)
// RE_HOOK(OnKillActive, 0x004058f0)
// RE_HOOK(OnSetActive, 0x00405900)
// RE_HOOK(OnTimer, 0x00405910)
// RE_HOOK(OnThemeSelChange, 0x00405950)
// RE_HOOK(OnSelChangeChem0, 0x00405a50)
// RE_HOOK(OnSelChangeChem1, 0x00405ad0)
// RE_HOOK(OnSelChangeChem2, 0x00405ae0)
// RE_HOOK(OnSelChangeChem3, 0x00405af0)
// RE_HOOK(OnReset, 0x00405b00)
// RE_HOOK(OnAdd, 0x00405b10)
// RE_HOOK(OnRemove, 0x00405d20)
// RE_HOOK(OnCmdClose, 0x00405ea0)

// MFC run-time type plumbing: the base class is CPropertyPage.
static CRuntimeClass* __stdcall CMonitorPage_GetBaseClass()  // 0x00403180
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CMonitorPage::classCMonitorPage = {
    "CMonitorPage", sizeof(CMonitorPage), 0xFFFF, &CMonitorPage::CreateObject, &CMonitorPage_GetBaseClass, NULL};  // 0x00416188
static const AFX_CLASSINIT _init_CMonitorPage(RUNTIME_CLASS(CMonitorPage));

// Messages not handled here go on to CPropertyPage's table.
static const AFX_MSGMAP* __stdcall CMonitorPage_GetBaseMessageMap()  // 0x004031c0
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// The page's message table: drop-down changes, buttons, timer, paint...
// message map 0x00412358 (entries 0x00412360: 15 + the end), in the program's order: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER,
// ON_WM_PAINT, ON_CBN_SELCHANGE(0x404 / 0x409 / 0x40a / 0x40b), ON_BN_CLICKED(0x40e) (no control 0x40e in dialog 133),
// ON_CBN_SELCHANGE(0x405), ON_BN_CLICKED(0x45a) / (0x459), ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x488) (queue groups
// 23-24 prep: the queue 24 handlers' entries added in their places).
static const AFX_MSGMAP_ENTRY CMonitorPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CMonitorPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CMonitorPage::OnTimer},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnPaint},
    {WM_COMMAND, CBN_SELCHANGE, 0x404, 0x404, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnSelChangeChem0},
    {WM_COMMAND, CBN_SELCHANGE, 0x409, 0x409, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnSelChangeChem1},
    {WM_COMMAND, CBN_SELCHANGE, 0x40a, 0x40a, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnSelChangeChem2},
    {WM_COMMAND, CBN_SELCHANGE, 0x40b, 0x40b, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnSelChangeChem3},
    {WM_COMMAND, 0 /* BN_CLICKED */, 0x40e, 0x40e, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnReset},
    {WM_COMMAND, CBN_SELCHANGE, 0x405, 0x405, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnThemeSelChange},
    {WM_COMMAND, 0 /* BN_CLICKED */, 0x45a, 0x45a, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnAdd},
    {WM_COMMAND, 0 /* BN_CLICKED */, 0x459, 0x459, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnRemove},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CMonitorPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CMonitorPage::OnQueryNewPalette},
    {WM_COMMAND, 0, 0x488, 0x488, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMonitorPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CMonitorPage::messageMap = {&CMonitorPage_GetBaseMessageMap, CMonitorPage_messageEntries};

// Lets MFC create the page from its class record (DYNCREATE boilerplate).
// 0x00403110
CObject* __stdcall CMonitorPage::CreateObject()
{
    return new CMonitorPage;
}

// Returns the run-time class record (MFC boilerplate).
// 0x004031b0
CRuntimeClass* CMonitorPage::GetRuntimeClass() const
{
    return RUNTIME_CLASS(CMonitorPage);
}

// Returns the message table (MFC boilerplate).
// 0x004031d0
const AFX_MSGMAP* CMonitorPage::GetMessageMap() const
{
    return &CMonitorPage::messageMap;
}

// Constructor: dialog template 133, nothing connected yet, timer id 1, and
// the four line colours (red, blue, green, purple).
// 0x004031e0
CMonitorPage::CMonitorPage() : CPropertyPage(CMonitorPage::IDD)
{
    // Implicit member construction emitted by the compiler (14 calls), in declaration order:
    //   m_title (CString)               +0x90   0x00410b1e
    //   m_axisPen (CPen)                +0xa0   inline vtable stores, m_hObject = 0
    //   m_pens[4] (CPen[4])             +0xa8   0x004110a0 (size 8, count 4)
    //   m_memDC (CDC)                   +0xe4   0x00410c32
    //   m_bitmap (CBitmap)              +0xf4   inline vtable stores, m_hObject = 0
    //   CStringArray x2                 +0x120, +0x140   0x00410c2c
    //   m_themeData (CDWordArray)       +0x188  0x00410c26
    //   CButton x2, CComboBox x5, CStatic x1  +0x9ec..+0xbac  0x00410b18 each

    m_pSheet       = 0;          // +0x8c
    m_macro        = 0;          // +0x94
    m_scriptLoaded = 0;          // +0x98
    m_pFont        = 0;          // +0x9c
    m_timerId      = 1;          // +0x138

    m_colours[0] = 0x0000ff;     // +0xc8
    m_colours[1] = 0xff0000;     // +0xcc
    m_colours[2] = 0x008000;     // +0xd0
    m_colours[3] = 0x800080;     // +0xd4
}

// Destructor: nothing to do by hand.
// 0x00403600
CMonitorPage::~CMonitorPage()
{
    // Intentionally empty: all 17 calls are compiler-generated implicit destruction.
    // Reverse declaration order (SEH state 0xf -> 0, then base):
    //   m_frame        (CStatic)       0x004036d8
    //   m_chemCombo[3] (CComboBox)     0x004036e6
    //   m_chemCombo[2] (CComboBox)     0x004036f4
    //   m_chemCombo[1] (CComboBox)     0x00403702
    //   m_chemCombo[0] (CComboBox)     0x00403710
    //   m_themeCombo   (CComboBox)     0x0040371e
    //   m_addButton    (CButton)       0x0040372c
    //   m_removeButton (CButton)       0x0040373a
    //   m_themeData    (CDWordArray)   0x00403748
    //   m_allChemicals (CStringArray)  0x00403756
    //   m_unusedNames  (CStringArray)  0x00403764
    //   m_bitmap       (CBitmap)       0x00403772
    //   m_memDC        (CDC)           0x00403780
    //   m_pens[4]      (CPen[4])       0x0040378e (array destructor)
    //   m_axisPen      (CPen)          0x004037a6
    //   m_title        (CString)       0x004037b4
    //   CPropertyPage base             0x004037cc
}

// Connects the dialog's controls (buttons, drop-downs, graph frame) to the members.
// 0x004037e0
void CMonitorPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x459, m_removeButton);   // +0x9ec CButton
    DDX_Control(pDX, 0x45a, m_addButton);      // +0xa2c CButton
    DDX_Control(pDX, 0x405, m_themeCombo);     // +0xa6c CComboBox
    DDX_Control(pDX, 0x404, m_chemCombo0);     // +0xaac CComboBox
    DDX_Control(pDX, 0x409, m_chemCombo1);     // +0xaec CComboBox
    DDX_Control(pDX, 0x40a, m_chemCombo2);     // +0xb2c CComboBox
    DDX_Control(pDX, 0x40b, m_chemCombo3);     // +0xb6c CComboBox
    DDX_Control(pDX, 0x3fb, m_frame);          // +0xbac CStatic
}

// WM_CREATE: refuses to exist without a sheet, gets a mode-1 macro ("run and
// return text") from the game, sets the drawing sizes, applies the font and
// creates the pens. -1 = creation fails.
// 0x00403880
int CMonitorPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == 0) {
        return -1;
    }
    if (Default() == -1) {                        // CWnd_Default_2081 (0x00410b36), this only
        return -1;
    }

    m_macro = m_pSheet->InitMacro(1, m_macro);    // 0x0040bd00
    if (m_macro == 0) {
        return -1;
    }

    m_margin     = 6;       // +0xdc
    m_scrollStep = 0x32;    // +0xe0
    m_penWidth   = 2;       // +0xd8

    if (m_pFont != 0) {
        ::SendMessageA(m_hWnd, WM_SETFONT, (WPARAM)m_pFont->m_hObject, 1);
    }

    return CreatePens() ? 0 : -1;                 // 0x00404630
}

// WM_DESTROY: stops the timer, frees pens, bitmap and off-screen surface, and
// saves the selected theme and the theme list.
// 0x00403920
void CMonitorPage::OnDestroy()
{
    // +0x13c: live timer id (placeholder name, no symbol in the evidence)
    if (m_timer != 0) {
        ::KillTimer(m_hWnd, m_timer);                    // m_hWnd at CWnd +0x20
    }

    // m_pens[4] at +0xa8, stride 8
    int n = 4;
    CPen* pPen = m_pens;
    do {
        if (pPen != NULL && pPen->m_hObject != NULL) {
            pPen->DeleteObject();
        }
        pPen++;
        n--;
    } while (n != 0);

    // m_axisPen at +0xa0
    if (&m_axisPen != NULL && m_axisPen.m_hObject != NULL) {
        m_axisPen.DeleteObject();
    }

    // +0xfc: previously selected GDI object (placeholder name m_pOldBitmap)
    HGDIOBJ hOld;
    if (m_pOldBitmap == NULL) {
        hOld = NULL;
    } else {
        hOld = m_pOldBitmap->m_hObject;                  // +4
    }
    CDC::SelectGdiObject(m_memDC.m_hDC, hOld);           // m_hDC at +0xe8

    // m_bitmap at +0xf4, m_hObject at +0xf8
    if (&m_bitmap != NULL && m_bitmap.m_hObject != NULL) {
        m_bitmap.DeleteObject();
    }

    // m_memDC at +0xe4, m_hDC at +0xe8
    if (&m_memDC != NULL && m_memDC.m_hDC != NULL) {
        m_memDC.DeleteDC();
    }

    SaveSettings();
    SaveThemes();

    m_title.Empty();                // CString at +0x90
    m_themeData.SetSize(0, -1);     // CDWordArray at +0x188

    Default();                      // CWnd::Default()
}

// Pause state of the kit changed: flip the flag (the timer skips while paused).
// 0x00403a10
void CMonitorPage::TogglePause()
{
    int wasPaused = m_paused;
    m_paused  = (wasPaused == 0);
    m_running = (m_paused == 0);   // the binary compares the newly stored value, not the old one
}

// Always uses the sheet's font, whatever Windows suggests.
// 0x00403a30
void CMonitorPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Dialog ready: loads names, themes and settings, prepares the graph, starts
// the 1-second timer and applies the saved theme.
// 0x00403a40
BOOL CMonitorPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_paused = m_pSheet->IsSheetPaused();
    m_initialising = TRUE;
    InitComboPointers();
    LoadAllChemicals();
    MakeChemicalsFile();
    LoadChemicals();
    LoadThemes();
    InitBitmap();
    InitTraceTable();
    ClearTrace();
    LoadSettings();
    // REVIEW-BUG R-SCI-14: m_selection has never been set at this point (the
    // constructor leaves it uninitialised), and it holds chemical NUMBERS, not
    // list positions, so these SetCurSel calls select garbage. ApplyTheme (via
    // OnThemeSelChange below) normally fixes it, but for a theme chemical that
    // is not in the list the old garbage stays in m_selection and is sent to the
    // game as "dde: putv chem <garbage>", which the game uses unchecked as a
    // chemical index.
    for (int i = 0; i < 4; i++) {
        m_y[i] = m_plotBottom;
        m_lastY[i] = m_plotBottom;
        m_combos[i]->SetCurSel(m_selection[i]);
    }
    m_themeCombo.SetCurSel(m_theme);
    m_lastTheme = m_theme;
    m_timer = SetTimer(m_timerId, 1000, NULL);
    m_timerRunning = TRUE;
    OnThemeSelChange();
    return TRUE;
}

// WM_PAINT: copies the off-screen graph into the frame.
// 0x00403b40
void CMonitorPage::OnPaint()
{
    Default();

    // CPaintDC of the frame control (CStatic at +0xbac); the member name m_frame is a guess
    CPaintDC dc(&m_frame);

    int top  = m_rect.top;     // +0x104
    int left = m_rect.left;    // +0x100

    // The "this != -0xe4" test in the decompile is the inlined null check of
    // CDC::GetSafeHdc() on &m_memDC (+0xe4), which reads m_hDC at +0xe8.
    BitBlt(dc.m_hDC,
           left, top,
           m_rect.right - left,     // +0x108
           m_rect.bottom - top,     // +0x10c
           m_memDC.GetSafeHdc(),
           left, top,
           SRCCOPY);                // 0xcc0020
}

// Another window changed the palette: re-check ours.
// 0x00403c00
void CMonitorPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// Palette query: default handling (the graph uses no palette of its own).
// 0x00403c10
BOOL CMonitorPage::OnQueryNewPalette()
{
    return Default();
}

// Prepares the page before it is added to the sheet: owner, tab text (no
// icon), font.
// 0x00403c20
BOOL CMonitorPage::Setup(CScienceSheet* sheet, LPCSTR title, CFont* font)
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

// A different creature was selected: clear the graph (if the page exists yet).
// 0x00403c80
BOOL CMonitorPage::Reload()
{
    if (GetSafeHwnd() != NULL) {
        return ClearTrace();
    }
    return TRUE;
}

// Stops the update timer (window closing).
// 0x00403ca0
void CMonitorPage::StopTimer()
{
    if (m_timerRunning != 0) {                  // +0x9e8
        ::KillTimer(m_hWnd, m_timer);           // m_hWnd +0x20, m_timer +0x13c
        m_timerRunning = 0;                     // +0x9e8
    }
}

// Reads the selected theme from the kit's registry key (value name from
// string 0x67, "Theme"), default 0.
// 0x00403cd0
BOOL CMonitorPage::LoadSettings()
{
    CRegistryHandler* registry = &m_pSheet->m_registry;
    if (registry == NULL)
        return FALSE;

    m_theme = 0;
    CString name;
    name.LoadString(0x67);
    int value;
    registry->GetIntByName(FALSE, name, &value, m_theme);
    m_theme = value;
    return TRUE;
}

// Saves the selected theme to the kit's registry key.
// 0x00403da0
BOOL CMonitorPage::SaveSettings()
{
    CRegistryHandler* registry = &m_pSheet->m_registry;
    if (registry != NULL) {
        CString name;
        name.LoadString(0x67);
        registry->SetIntByName(FALSE, name, m_theme);
    }
    return registry != NULL;
}

// Reads the 256 chemical names from allchemicals.str (in the game folder,
// the current directory). File layout: a 2-byte count (ignored, always 256)
// then 256 MFC strings (a length byte, then the characters).
// 0x00403e50
void CMonitorPage::LoadAllChemicals()
{
    // The 16-char name plus NUL is copied into a stack buffer (local_90..local_80).
    char szFileName[17] = "allchemicals.str";

    CFile file;

    // The CException ctor, the CString ctor, the vtable store, m_cause = 0 and
    // m_lOsError = -1 are the inlined CFileException constructor. The
    // CString::operator=(NULL) call is part of it.
    CFileException e;

    // ORIGINAL BUG: the result of Open is only reported, never returned on.
    // The code carries on to build the archive and read from the failed file.
    if (!file.Open(szFileName, CFile::modeRead, &e))   // flags 0
    {
        if (!e.ReportError(0, 0))
        {
            AfxMessageBox("Can not open data file.", 0, 0);   // s_CanNotOpenDataFile
        }
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);   // mode 1

    CString str;

    // Inlined "ar >> (WORD)": the guard is a pointer compare (m_lpBufMax < m_lpBufCur + 2).
    // FillBuffer gets (cur - max) + 2. m_lpBufCur then advances by 2, and the WORD is discarded.
    if (ar.m_lpBufCur + sizeof(WORD) > ar.m_lpBufMax)
    {
        ar.FillBuffer(sizeof(WORD) - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    }
    ar.m_lpBufCur += sizeof(WORD);

    m_allChemicals.SetSize(256, -1);                    // CStringArray at +0x140

    // 0x400 bytes / 4 = 256 entries, written via m_pData (+0x144).
    for (int i = 0; i < 256; i++)
    {
        ar >> str;
        m_allChemicals.m_pData[i] = str;
    }

    ar.Close();
    file.Close();
    // Destructors run in reverse order: str, ar, e, file (the _unwind_* funclets).
}

// Writes chemicals.str in the game folder: the names of the chemicals worth
// showing, and fills m_chemMap (list position -> chemical number). Skipped:
// "Waste Water", "tox", names made only of digits (unnamed chemicals such as
// "73", and empty names) and names containing exactly two digits /
// underscores, which catches the "not_allocated2" style placeholders of
// allchemicals.str.
// 0x00404030
BOOL CMonitorPage::MakeChemicalsFile()
{
    char name[] = "chemicals.str";
    CFile file;
    CFileException e;
    CRegistryHandler registry;

    // REVIEW-BUG R-SCI-16: Open's result is not checked. If the game's registry
    // key cannot be opened, GetString does nothing and "path" is left as
    // uninitialised stack bytes, which strcat then extends (possible overrun and
    // a garbage file name). The same pattern is in SaveThemes and LoadChemicals.
    registry.Open("Gameware Development", "Creatures 1", "1.0");

    char path[MAX_PATH];
    // Note: reads "Main Directory" from the per-user copy of the key (FALSE),
    // whereas CPropSheet::GetMainDirectory reads the machine-wide copy; if it is
    // missing there, "" is used (the current directory, which is the game folder
    // anyway) and an empty value is stored in the user key.
    registry.GetString(FALSE, "Main Directory", path, MAX_PATH, "");
    strcat(path, name);

    if (!file.Open(path, CFile::modeCreate | CFile::modeWrite, &e)) {
        if (!e.ReportError(MB_OK, 0)) {
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        }
        return FALSE;
    }

    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    CString text;
    int i = 0;

    m_chemCount = 0;
    do {
        int digits = 0;
        text = m_allChemicals.m_pData[i];
        int length = text.GetLength();
        int k = 0;
        if (0 < length) {
            // Count the characters that are digits or '_'.
            do {
                BYTE c = (BYTE)text[k];
                if (c == '0' || c == '1' || c == '2' || c == '3' || c == '4' ||
                    c == '_' || c == '5' || c == '6' || c == '7' || c == '8' ||
                    c == '9') {
                    digits++;
                }
                k++;
            } while (k < length);
        }
        if (_mbscmp((const unsigned char*)(LPCSTR)text, (const unsigned char*)"Waste Water") == 0) {
            text.Empty();
        } else if (_mbscmp((const unsigned char*)(LPCSTR)text, (const unsigned char*)"tox") == 0 ||
                   digits == 2) {
            text.Empty();
        } else if (digits != length) {
            m_chemMap[m_chemCount] = i;
            ar << text;
            m_chemCount++;
        }
        i++;
    } while (i < 0x100);
    text.Empty();
    return TRUE;
}

// Writes the theme list to themes.str in the game folder: a 2-byte count, then
// for each theme its name and its 4-byte chemical set.
// 0x00404330
BOOL CMonitorPage::SaveThemes()
{
    char name[] = "themes.str";
    CFile file;
    CFileException e;
    CRegistryHandler registry;
    registry.Open("Gameware Development", "Creatures 1", "1.0");
    char path[MAX_PATH];
    registry.GetString(FALSE, "Main Directory", path, MAX_PATH, "");
    strcat(path, name);
    if (!file.Open(path, CFile::modeCreate | CFile::modeWrite, &e)) {
        if (!e.ReportError(MB_OK, 0)) {
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        }
        return FALSE;
    }
    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    CString text;
    int count = m_themeCombo.GetCount();
    ar << (WORD)count;
    for (int i = 0; i < count; i++) {
        m_themeCombo.GetLBText(i, text);
        ar << text;
        ar << m_themeData.m_pData[i];
    }
    text.Empty();
    ar.Close();
    file.Close();
    return TRUE;
}

// Puts the four chemical drop-downs into an array for easy looping.
// 0x004045f0
BOOL CMonitorPage::InitComboPointers()
{
    m_combos[0] = &m_chemCombo0;
    m_combos[1] = &m_chemCombo1;
    m_combos[2] = &m_chemCombo2;
    m_combos[3] = &m_chemCombo3;
    return TRUE;
}

// Creates the four solid line pens (2 pixels, line colours) and the thin black axis pen.
// 0x00404630
BOOL CMonitorPage::CreatePens()
{
    for (int i = 0; i < 4; i++) {
        HPEN hPen = CreatePen(PS_SOLID, m_penWidth, m_colours[i]);   // m_penWidth at +0xd8 (name inferred)
        if (!m_pens[i].Attach(hPen)) {                               // m_pens at +0xa8, stride 8
            return 0;
        }
    }

    HPEN hAxisPen = CreatePen(PS_SOLID, 0, 0);
    return m_axisPen.Attach(hAxisPen) != 0;                          // m_axisPen at +0xa0
}

// Prepares the off-screen graph: a memory surface with a bitmap the size of
// the frame (width rounded up to 8, plus 8), filled with white, then draws the axes.
// 0x004046a0
BOOL CMonitorPage::InitBitmap()
{
    ::GetClientRect(m_frame.m_hWnd, &m_rect);

    CClientDC dc(&m_frame);

    if (m_memDC.Attach(::CreateCompatibleDC(dc.m_hDC))) {
        int height = m_rect.bottom - m_rect.top;
        int width = ((m_rect.right - m_rect.left + 7) & ~7) + 8;

        if (m_bitmap.Attach(::CreateCompatibleBitmap(dc.m_hDC, width, height))) {
            BITMAP bm;
            if (m_bitmap.GetBitmap(&bm)) {
                // (Over-sized buffer: bits per pixel is used as if it were bytes; see the
                // ORIGINAL QUIRK in the header. 0xff bytes = white.)
                UINT size = bm.bmBitsPixel * height * width;
                BYTE* bits = new BYTE[size];
                if (bits != NULL) {
                    memset(bits, 0xff, size);

                    if (::SetBitmapBits((HBITMAP)m_bitmap.m_hObject, size, bits) == 0) {
                        delete bits;
                    } else {
                        delete bits;
                        m_pOldBitmap = m_memDC.SelectObject(&m_bitmap);
                        if (m_pOldBitmap != NULL) {
                            DrawGrid();
                            return TRUE;
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

// ---- queue 23 (CMonitorPage C) / queue 24 (CMonitorPage D) members follow here ----

// Fills the four drop-downs with the names from chemicals.str (written just
// before by MakeChemicalsFile).
// 0x00404840
BOOL CMonitorPage::LoadChemicals()
{
    for (int k = 0; k < 4; k++)
        ::SendMessage(m_combos[k]->m_hWnd, CB_RESETCONTENT, 0, 0);

    char name[] = "chemicals.str";
    CFile file;
    CFileException e;
    CRegistryHandler registry;
    registry.Open("Gameware Development", "Creatures 1", "1.0");

    char path[MAX_PATH];
    registry.GetString(FALSE, "Main Directory", path, MAX_PATH, "");
    strcat(path, name);

    if (!file.Open(path, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not open data file.", MB_OK, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    CString text;

    int count = m_chemCount;
    for (int i = 0; i < count; i++) {
        ar >> text;
        for (int k = 0; k < 4; k++) {
            if ((int)::SendMessage(m_combos[k]->m_hWnd, CB_INSERTSTRING, i, (LPARAM)(LPCSTR)text) != i)
                return FALSE;
        }
    }

    text.Empty();
    return TRUE;
}

// Reads the theme list (themes.str) into the theme drop-down and m_themeData,
// and selects theme 0. Note: opened from the current directory, while
// SaveThemes writes to the "Main Directory" (both are the game folder in
// practice).
// 0x00404b00
BOOL CMonitorPage::LoadThemes()
{
    ::SendMessage(m_themeCombo.m_hWnd, CB_RESETCONTENT, 0, 0);

    char name[] = "themes.str";
    CFile file;
    CFileException e;
    if (!file.Open(name, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not open data file.", MB_OK, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    CString text;
    WORD count;
    ar >> count;
    int n = count;
    for (int i = 0; i < n; i++) {
        ar >> text;
        if ((int)::SendMessage(m_themeCombo.m_hWnd, CB_INSERTSTRING, (WPARAM)i, (LPARAM)(LPCSTR)text) != i)
            return FALSE;
        DWORD data;
        ar >> data;
        m_themeData.SetAtGrow(i, data);
    }
    text.Empty();
    m_theme = 0;
    return TRUE;
}

// Works out the plotting area and the table level -> y: level 0 at the bottom,
// level 255 near the top, linear in between.
// 0x00404d50
BOOL CMonitorPage::InitTraceTable()
{
    m_plotLeft = m_traceRect.left + m_penWidth;
    m_plotBottom = m_traceRect.bottom - m_penWidth;
    m_plotRight = m_traceRect.right - m_margin - m_penWidth - 4;
    m_plotTop = m_traceRect.top + m_penWidth;

    int height = m_plotBottom - m_plotTop;
    for (int i = 0; i < 0x100; i++)
        m_traceTable[i] = m_plotBottom - i * height / 0x100;

    return TRUE;
}

// Clears the graph to white, shows it, and starts the lines again at the left.
// 0x00404de0
BOOL CMonitorPage::ClearTrace()
{
    m_scrollX = m_cursorX = m_plotLeft;
    FillBackground(NULL, 0);
    CClientDC dc(&m_frame);
    dc.BitBlt(m_rect.left, m_rect.top, m_rect.right - m_rect.left, m_rect.bottom - m_rect.top, &m_memDC, m_rect.left, m_rect.top, SRCCOPY);
    m_redraw = TRUE;
    return TRUE;
}

// Paints the given rectangle of the off-screen graph white. With lpRect NULL:
// the whole plot area, or only its right nWidth pixels if nWidth is not 0
// (used after scrolling).
// 0x00404ec0
BOOL CMonitorPage::FillBackground(LPCRECT lpRect, int nWidth)
{
    CBrush brush;
    brush.m_hObject = ::GetStockObject(WHITE_BRUSH);

    RECT rect;
    if (lpRect != NULL) {
        ::CopyRect(&rect, lpRect);
    } else {
        ::CopyRect(&rect, &m_traceRect);
        if (nWidth != 0)
            rect.left = rect.right - nWidth;
    }

    m_memDC.FillRect(&rect, &brush);
    // Deletes a stock brush (already flagged as an ORIGINAL QUIRK; Windows ignores it).
    brush.DeleteObject();
    return TRUE;
}

// Selects the four chemicals of the current theme in the drop-downs, reloads
// the game script and clears the graph. A chemical not found in the list is
// skipped (its drop-down keeps its old choice).
// 0x00404fc0
BOOL CMonitorPage::ApplyTheme()
{
    BYTE shift = 0;
    int remaining = 4;
    int k = 0;
    // No check that m_theme is a valid theme number (ORIGINAL BUG in the header):
    // with an empty theme list (themes.str missing or empty) this reads through a
    // NULL data pointer and the kit crashes.
    DWORD data = m_themeData.m_pData[m_theme];
    do {
        // Byte k of the theme's DWORD is the chemical of line k.
        UINT chem = data >> (shift & 0x1f) & 0xff;
        // Chemical 236 (0xec, "unknown toxin" in allchemicals.str) in a saved theme
        // is replaced by chemical 59 (0x3b, "Glycogen"); presumably a fix-up for an
        // old theme file. Note that MakeChemicalsFile lists 236 anyway.
        if (chem == 0xec)
            chem = 0x3b;
        UINT i = 0;
        if (0 < m_chemCount) {
            do {
                if ((UINT)m_chemMap[i] == chem) {
                    m_selection[k] = chem;
                    m_combos[k]->SetCurSel(i);
                    break;
                }
                i++;
            } while ((int)i < m_chemCount);
        }
        k++;
        shift += 8;
        remaining--;
        if (remaining == 0) {
            LoadMonitorScript(0);
            ResetTrace();
            return TRUE;
        }
    } while (true);
}

// Reads the four chosen chemicals from the drop-downs (list position ->
// chemical number), reloads the game script and clears the graph.
// 0x00405070
BOOL CMonitorPage::ReadSelections()
{
    for (int k = 0; k < 4; k++)
        // No check for CB_ERR (-1, "nothing selected"): m_chemMap[-1] would read the
        // integer stored just before the table.
        m_selection[k] = m_chemMap[m_combos[k]->GetCurSel()];
    LoadMonitorScript(0);
    ResetTrace();
    return TRUE;
}

// Clears the graph (wrapper).
// 0x004050d0
BOOL CMonitorPage::ResetTrace()
{
    ClearTrace();
    return TRUE;
}

// One update: gets the four new levels from the game, scrolls if needed, and
// draws each line from its previous point to the new one, 4 pixels further
// right. Then copies the changed strip (or the whole graph after a scroll)
// to the screen.
// 0x004050e0
void CMonitorPage::UpdateTrace()
{
    if (!ReadReply())
        return;

    CClientDC dc(&m_frame);
    BOOL scrolled = ScrollTrace();

    if (m_redraw == 0) {
        CPen* pen = &m_pens[0];
        CPen* oldPen = NULL;
        int* pY = &m_y[0];
        int* pLastY = &m_lastY[0];
        int remaining = 4;
        m_cursorX = m_scrollX + 4;
        do {
            if (oldPen == NULL) {
                oldPen = m_memDC.SelectObject(pen);
            } else {
                m_memDC.SelectObject(pen);
            }
            pen++;
            m_memDC.MoveTo(m_scrollX, *pY);
            m_memDC.LineTo(m_cursorX, *pLastY);
            remaining--;
            pY++;
            pLastY++;
        } while (remaining != 0);
        m_memDC.SelectObject(oldPen);
    } else {
        m_redraw = FALSE;
    }

    CDC* pMemDC = &m_memDC;
    if (scrolled) {
        int x = m_traceRect.left;
        int y = m_traceRect.top;
        int cy = m_traceRect.bottom - y;
        int cx = m_traceRect.right - x;
        HDC hdcSrc = NULL;
        if (pMemDC != NULL)
            hdcSrc = pMemDC->m_hDC;
        ::BitBlt(dc.m_hDC, x, y, cx, cy, hdcSrc, x, y, SRCCOPY);
    } else {
        int y = m_traceRect.top;
        int x = m_scrollX;
        int cy = m_traceRect.bottom - y;
        int cx = m_cursorX - x;
        HDC hdcSrc;
        if (pMemDC == NULL)
            hdcSrc = NULL;
        else
            hdcSrc = pMemDC->m_hDC;
        ::BitBlt(dc.m_hDC, x, y, cx, cy, hdcSrc, x, y, SRCCOPY);
    }

    m_scrollX = m_cursorX;
    int n = 4;
    int* dst = &m_y[0];
    int* src = &m_lastY[0];
    do {
        n--;
        *dst = *src;
        dst++;
        src++;
    } while (n != 0);
}

// Runs the loaded script in the game and turns the reply "a|b|c|d" into the
// four lines' new y positions. ParseNumber reads each number; length + 1
// skips it and the '|' after it.
// 0x004052e0
BOOL CMonitorPage::ReadReply()
{
    if (m_scriptLoaded == 0)
        return FALSE;
    if (!m_pSheet->RequestReply(m_macro))
        return FALSE;

    const char* p = (const char*)m_pSheet->m_reply;
    for (int k = 0; k < 4; k++) {
        int length;
        m_lastY[k] = m_traceTable[ParseNumber(p, &length)];
        p += length + 1;
    }
    return TRUE;
}

// When the lines pass the right edge, shifts the graph 50 pixels to the left
// and whitens the strip that became free. TRUE if it scrolled.
// 0x00405360
BOOL CMonitorPage::ScrollTrace()
{
    if (m_scrollX <= m_plotRight)
        return FALSE;
    m_memDC.ScrollDC(-m_scrollStep, 0, &m_traceRect, &m_traceRect, NULL, NULL);
    FillBackground(NULL, m_scrollStep);
    m_scrollX -= m_scrollStep;
    return TRUE;
}

// Draws the axes into the off-screen graph: plot area = frame minus 28 pixels
// at the left, 6 at the top and right, 20 at the bottom; tick marks every 16
// pixels; the labels "Time" (string 0x193) under the x axis, "MAX" (string
// 0x68) at the top and "0" at the bottom of the y axis.
// 0x004053c0
BOOL CMonitorPage::DrawGrid()
{
    int x;
    int y;

    ::SetRect(&m_traceRect, m_rect.left + 0x1c, m_rect.top + 6, m_rect.right - 6, m_rect.bottom - 0x14);

    CPen* oldPen = m_memDC.SelectObject(&m_axisPen);

    m_memDC.MoveTo(m_traceRect.left, m_traceRect.bottom);
    m_memDC.LineTo(m_traceRect.right, m_traceRect.bottom);
    x = m_traceRect.left;
    if (m_traceRect.left < m_traceRect.right) {
        do {
            m_memDC.MoveTo(x, m_traceRect.bottom);
            int next = x + 0x10;
            m_memDC.LineTo(x, m_traceRect.bottom + 2);
            x = next;
        } while (x < m_traceRect.right);
    }

    CFont* oldFont = m_memDC.SelectObject(m_pFont);

    CString time;
    time.LoadString(0x193);
    m_memDC.SetTextAlign(TA_CENTER | TA_BOTTOM);
    m_memDC.TextOut((m_rect.right - m_rect.left) >> 1, m_rect.bottom - 2, (LPCSTR)time, time.GetLength());

    m_memDC.MoveTo(m_traceRect.left, m_traceRect.bottom);
    m_memDC.LineTo(m_traceRect.left, m_traceRect.top);
    y = m_traceRect.bottom;
    if (m_traceRect.top < m_traceRect.bottom) {
        do {
            m_memDC.MoveTo(m_traceRect.left, y);
            int next = y - 0x10;
            m_memDC.LineTo(m_traceRect.left - 2, y);
            y = next;
        } while (m_traceRect.top < y);
    }

    CString maxText;
    maxText.LoadString(0x68);
    CString max(maxText);
    m_memDC.SetTextAlign(TA_LEFT | TA_TOP);
    m_memDC.TextOut(m_rect.left + 2, m_traceRect.top, (LPCSTR)max, max.GetLength());

    CString zero("0");
    m_memDC.SetTextAlign(TA_BASELINE);
    m_memDC.TextOut(m_rect.left + 2, m_traceRect.bottom, (LPCSTR)zero, zero.GetLength());

    m_memDC.SelectObject(oldFont);
    m_memDC.SelectObject(oldPen);

    ::InflateRect(&m_traceRect, -1, -1);

    time.Empty();
    max.Empty();
    zero.Empty();
    return TRUE;
}

// A chemical drop-down was changed by hand: switch to the custom theme 0 and
// re-read all four choices.
// 0x00405760
void CMonitorPage::OnChemSelChange(int nCombo)
{
    m_theme = 0;
    m_themeCombo.SetCurSel(0);
    m_lastTheme = m_theme;
    m_selection[nCombo] = m_combos[m_chemMap[nCombo]]->GetCurSel();
    ReadSelections();
}

// Builds and loads the game script that reads the four chosen chemicals:
// "inst," (run at once) + "dde: putv chem N," for each line + "endm".
// The reply is the four levels separated by '|'.
// 0x004057d0
BOOL CMonitorPage::LoadMonitorScript(int)
{
    if (m_macro == 0) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }

    char line[0x60] = "";
    char script[0x1000] = "";

    wsprintf(script, "inst,");
    for (int k = 0; k < 4; k++) {
        wsprintf(line, "dde: putv chem %d,", m_selection[k]);
        strcat(script, line);
    }
    strcat(script, "endm");

    m_scriptLoaded = m_pSheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Leaving the page: default behaviour.
// 0x004058f0
BOOL CMonitorPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the page: default behaviour.
// 0x00405900
BOOL CMonitorPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: the 1-second timer updates the graph unless the kit is paused.
// The "this == NULL" test is a defensive leftover that can never be true.
// 0x00405910
void CMonitorPage::OnTimer(UINT nIDEvent)
{
    if (this == NULL || m_hWnd == NULL) {
        StopTimer();
        return;
    }
    if (m_timer != nIDEvent) {
        Default();
        return;
    }
    if (m_paused == 0)
        UpdateTrace();
}

// A theme was chosen in the theme drop-down. If we are leaving theme 0 (the
// custom set), first store the current four chemicals into it, so the hand
// picked set is remembered. Then apply the new theme.
// 0x00405950
void CMonitorPage::OnThemeSelChange()
{
    if (m_lastTheme == 0 && m_initialising == 0) {
        // Packs the four chemical numbers one per byte, first line in the lowest byte.
        m_themeData.m_pData[0] =
            (((DWORD)m_selection[3] << 0x10 | (DWORD)m_selection[1]) << 8) |
            ((DWORD)m_selection[2] << 0x10) | (DWORD)m_selection[0];
    }
    m_initialising = FALSE;
    LRESULT sel = ::SendMessage(m_themeCombo.m_hWnd, CB_GETCURSEL, 0, 0);
    m_theme = (int)sel;
    m_lastTheme = (int)sel;
    ApplyTheme();
}

// Drop-down 1 changed.
// 0x00405a50
void CMonitorPage::OnSelChangeChem0()
{
    OnChemSelChange(0);
}

// Drop-down 2 changed.
// 0x00405ad0
void CMonitorPage::OnSelChangeChem1()
{
    OnChemSelChange(1);
}

// Drop-down 3 changed.
// 0x00405ae0
void CMonitorPage::OnSelChangeChem2()
{
    OnChemSelChange(2);
}

// Drop-down 4 changed.
// 0x00405af0
void CMonitorPage::OnSelChangeChem3()
{
    OnChemSelChange(3);
}

// "Reset" button (not present in the dialog): clears the graph.
// 0x00405b00
void CMonitorPage::OnReset()
{
    ResetTrace();
}

// "Add" button: asks for a name (CAddThemeDlg) and inserts a new theme with the
// four current chemicals just after the selected one. Ignored while paused.
// 0x00405b10
void CMonitorPage::OnAdd()
{
    if (m_paused)
        return;

    CString caption;
    caption.LoadString(0x6e);
    CAddThemeDlg dlg(caption, this);
    // DoModal's result is ignored, but on Cancel MFC never copies the edit box
    // into m_name (only OK runs UpdateData), so m_name stays "" and nothing is
    // added: the header's "a cancelled dialog's text counts too" cannot happen.
    dlg.DoModal();

    char name[0x60];
    // 96-byte buffer; the dialog limits the name to 32 characters.
    strcpy(name, dlg.m_name);

    CString text(name);
    if (text != "") {
        // The new theme goes just after the selected one.
        m_theme++;
        if ((int)::SendMessage(m_themeCombo.m_hWnd, CB_INSERTSTRING, m_theme, (LPARAM)name) == m_theme) {
            m_themeData.InsertAt(m_theme,
                                 (DWORD)m_selection[0] | ((DWORD)m_selection[1] << 8) |
                                 ((DWORD)m_selection[2] << 16) | ((DWORD)m_selection[3] << 24),
                                 1);
            ::SendMessage(m_themeCombo.m_hWnd, CB_SETCURSEL, m_theme, 0);
        }
    }
}

// "Remove" button: after a Yes/No question, deletes the selected theme (the
// last remaining one cannot be removed) and applies the theme now selected.
// Ignored while paused.
// REVIEW-QUIRK R-SCI-15: nothing stops the user removing theme 0, the custom
// slot. The next theme then becomes slot 0 and is silently overwritten with
// the hand-picked chemicals the next time the user leaves it.
// 0x00405d20
void CMonitorPage::OnRemove()
{
    if (m_paused)
        return;
    if (m_themeData.GetSize() < 2)
        return;

    char name[0x60];
    m_themeCombo.GetLBText(m_theme, name);

    CString question;
    question.LoadString(0x69);

    char text[0x60];
    wsprintf(text, " %s ", name);
    question += text;

    CString end;
    end.LoadString(0x6a);
    question += end;

    if (AfxMessageBox(question, MB_YESNO | MB_ICONQUESTION, 0) == IDYES) {
        m_themeCombo.DeleteString(m_theme);
        m_themeData.RemoveAt(m_theme, 1);

        int theme = m_theme + 1;
        if (m_themeData.GetSize() - 1 <= theme)
            theme = m_themeData.GetSize() - 1;
        m_theme = theme;

        m_themeCombo.SetCurSel(m_theme);
        ApplyTheme();
    }
}

// The page's Close button: closes the whole kit.
// 0x00405ea0
void CMonitorPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
