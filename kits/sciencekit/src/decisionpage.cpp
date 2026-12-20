// ---- Overview (plain English) ----
// The Decisions page (see decisionpage.h). It loads one CAOS script into its
// macro and runs it every second:
//   inst,                 run the whole script at once
//   dde: putv _it_,       reply: the object the creature is attending to
//                         (an object pointer as a number, 0 = nothing)
//   dde: putv chem 54,    reply: level of chemical 54 (Reward Echo)
//   dde: putv chem 55,    reply: level of chemical 55 (Punish Echo)
//   setv var0 0,          VAR0 = 0
//   reps 16,              repeat 16 times:
//   dde: cell 6 var0 0,     reply: 7 numbers about neuron VAR0 of lobe 6
//   addv var0 1,            VAR0 = VAR0 + 1
//   repe,                 end of repeat
//   endm
// All numbers come back in one string separated by '|'. "cell" returns
// output|state|dendrite count|sum of susceptibility|sum of STW|sum of
// LTW|sum of strength for dendrite type 0 of that neuron (CBrain::GetNeuronInfo).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Decisions" page CDecisionPage (reconstruction; queue groups 19-20 = queues 19 / 20,
// CDecisionPage A / B, prep 2026-12-13). Class declaration: src/decisionpage.h (members, layout, constructor / destructor, quirks and
// bugs). Written from ScienceKit.exe's own bytes, with the siblings' texts where the member is the same (Health Kit's CStatePage /
// CScannerPage / CAddObjectPage, Breeder's Kit's CPregnancyPage::OnToggle; read-only) (archive/match/verify_ported_g19_20.py ->
// archive/logs/verify-ported-g19-20.log).
// ORIGINAL QUIRKs / BUGs to reproduce (see the header and the reference): OnSetFont ignores its argument; OnCreate overwrites m_macro;
// OnInitDialog ignores its helpers' results; InitInterval / SaveSettings test &m_registry; ReadReply clamps above only and steps past the
// reply's NUL; OnTimer's GetSafeHwnd test covers this == NULL.
// IMPLEMENT_DYNCREATE(CDecisionPage, CPropertyPage) and the message map are written out below (not hooked).
#include <windows.h>
#include <string.h>
#include "decisionpage.h"
#include "sciencesheet.h"
#include "parsenumber.h"

// RE_CLASS(CDecisionPage)
// RE_HOOK(CreateObject, 0x004062a0)
// RE_HOOK(GetRuntimeClass, 0x00406340)
// RE_HOOK(GetMessageMap, 0x00406360)
// RE_HOOK(CDecisionPage, 0x00406370)
// RE_HOOK(~CDecisionPage, 0x00406b40)
// RE_HOOK(DoDataExchange, 0x00406e40)
// RE_HOOK(OnCreate, 0x00407030)
// RE_HOOK(OnDestroy, 0x004070c0)
// RE_HOOK(OnSetFont, 0x00407130)
// RE_HOOK(OnInitDialog, 0x00407140)
// RE_HOOK(OnPaint, 0x004071d0)
// RE_HOOK(OnPaletteChanged, 0x004071e0)
// RE_HOOK(OnQueryNewPalette, 0x004071f0)
// RE_HOOK(Setup, 0x00407200)
// RE_HOOK(InitInterval, 0x00407260)
// RE_HOOK(SaveSettings, 0x00407280)
// RE_HOOK(CreateBrushes, 0x004072a0)
// RE_HOOK(InitPage, 0x004072e0)
// RE_HOOK(PrepareValues, 0x004072f0)
// RE_HOOK(UpdateDisplay, 0x00407300)
// RE_HOOK(ReadReply, 0x00407520)
// RE_HOOK(InitControls, 0x00407650)
// RE_HOOK(InitBarTable, 0x00407790)
// RE_HOOK(TogglePause, 0x004077f0)
// RE_HOOK(StopTimer, 0x00407810)
// RE_HOOK(LoadDecisionScript, 0x00407840)
// RE_HOOK(OnKillActive, 0x00407a80)
// RE_HOOK(OnSetActive, 0x00407a90)
// RE_HOOK(OnTimer, 0x00407aa0)
// RE_HOOK(OnCmdClose, 0x00407ae0)

static CRuntimeClass* __stdcall CDecisionPage_GetBaseClass()  // 0x00406310
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CDecisionPage::classCDecisionPage = {
    "CDecisionPage", sizeof(CDecisionPage), 0xFFFF, &CDecisionPage::CreateObject, &CDecisionPage_GetBaseClass, NULL};  // 0x004162a0
static const AFX_CLASSINIT _init_CDecisionPage(RUNTIME_CLASS(CDecisionPage));

static const AFX_MSGMAP* __stdcall CDecisionPage_GetBaseMessageMap()  // 0x00406350
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// Window messages handled by the page.
// message map 0x004127f0 (entries 0x004127f8): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_PAINT, ON_WM_PALETTECHANGED,
// ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x488, OnCmdClose)
static const AFX_MSGMAP_ENTRY CDecisionPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CDecisionPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDecisionPage::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CDecisionPage::OnTimer},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDecisionPage::OnPaint},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CDecisionPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CDecisionPage::OnQueryNewPalette},
    {WM_COMMAND, 0, 0x488, 0x488, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDecisionPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDecisionPage::messageMap = {&CDecisionPage_GetBaseMessageMap, CDecisionPage_messageEntries};

// Lets MFC create the page from its class record (DYNCREATE boilerplate).
// 0x004062a0
CObject* __stdcall CDecisionPage::CreateObject()
{
    return new CDecisionPage;
}

// Returns the run-time class record (MFC boilerplate).
// 0x00406340
CRuntimeClass* CDecisionPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDecisionPage::classCDecisionPage;
}

// Returns the message table (MFC boilerplate).
// 0x00406360
const AFX_MSGMAP* CDecisionPage::GetMessageMap() const
{
    return &CDecisionPage::messageMap;
}

// Constructor: dialog template 135, nothing connected yet, dark red bars.
// 0x00406370
CDecisionPage::CDecisionPage() : CPropertyPage(CDecisionPage::IDD)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptLoaded = FALSE;
    m_pFont = NULL;
    m_barColour = 0x80;
}

// Destructor: nothing to do by hand.
// 0x00406b40
CDecisionPage::~CDecisionPage()
{
}

// Connects the 14 bar frames and 12 labels of the dialog to the members.
// 0x00406e40
void CDecisionPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x416, m_barFrame0);
    DDX_Control(pDX, 0x419, m_barFrame1);
    DDX_Control(pDX, 0x41b, m_barFrame2);
    DDX_Control(pDX, 0x41d, m_barFrame3);
    DDX_Control(pDX, 0x41f, m_barFrame4);
    DDX_Control(pDX, 0x421, m_barFrame5);
    DDX_Control(pDX, 0x423, m_barFrame6);
    DDX_Control(pDX, 0x425, m_barFrame7);
    DDX_Control(pDX, 0x427, m_barFrame8);
    DDX_Control(pDX, 0x429, m_barFrame9);
    DDX_Control(pDX, 0x42b, m_barFrame10);
    DDX_Control(pDX, 0x42d, m_barFrame11);
    DDX_Control(pDX, 0x437, m_barFrame12);
    DDX_Control(pDX, 0x439, m_barFrame13);
    DDX_Control(pDX, 0x415, m_labelText0);
    DDX_Control(pDX, 0x41a, m_labelText1);
    DDX_Control(pDX, 0x41c, m_labelText2);
    DDX_Control(pDX, 0x41e, m_labelText3);
    DDX_Control(pDX, 0x420, m_labelText4);
    DDX_Control(pDX, 0x422, m_labelText5);
    DDX_Control(pDX, 0x424, m_labelText6);
    DDX_Control(pDX, 0x426, m_labelText7);
    DDX_Control(pDX, 0x428, m_labelText8);
    DDX_Control(pDX, 0x42a, m_labelText9);
    DDX_Control(pDX, 0x42c, m_labelText10);
    DDX_Control(pDX, 0x42e, m_labelText11);
}

// WM_CREATE: refuses to exist without a sheet, gets a mode-1 macro ("run and
// return text") from the game, applies the font and makes the brushes.
// 0x00407030
int CDecisionPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if ((int)Default() == -1)
        return -1;
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0)
        return -1;
    m_nextTimerId = 0;
    if (m_pFont != NULL)
        ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return CreateBrushes() ? 0 : -1;
}

// WM_DESTROY: stops the timer and frees the brushes.
// 0x004070c0
void CDecisionPage::OnDestroy()
{
    if (m_timer != 0)
        KillTimer(m_timer);
    if (m_barBrush.GetSafeHandle() != NULL)
        m_barBrush.DeleteObject();
    if (m_backBrush.GetSafeHandle() != NULL)
        m_backBrush.DeleteObject();
    SaveSettings();
    m_title.Empty();
    Default();
}

// Always uses the sheet's font, whatever Windows suggests.
// 0x00407130
void CDecisionPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Dialog ready: finds the bar controls, works out the bar scale, starts the
// 1-second timer and loads the script into the game macro. Shows the state
// field (row 1) of each decision neuron.
// 0x00407140
BOOL CDecisionPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_paused = m_pSheet->IsSheetPaused();
    m_running = !m_paused;
    InitControls();
    InitPage();
    InitBarTable();
    InitInterval();
    m_timer = SetTimer(++m_nextTimerId, m_interval, NULL);
    m_timerRunning = TRUE;
    LoadDecisionScript();
    m_row = 1;
    return TRUE;
}

// WM_PAINT: default painting (the bars are repainted at the next tick).
// 0x004071d0
void CDecisionPage::OnPaint()
{
    Default();
}

// Another window changed the palette: re-check ours.
// 0x004071e0
void CDecisionPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// Palette query: default handling.
// 0x004071f0
BOOL CDecisionPage::OnQueryNewPalette()
{
    return (BOOL)Default();
}

// Prepares the page before it is added to the sheet: owner, tab text (no
// icon), font.
// 0x00407200
BOOL CDecisionPage::Setup(CScienceSheet* sheet, LPCSTR title, CFont* font)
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

// Sets the refresh period to 1 second (the registry test can never fail).
// 0x00407260
BOOL CDecisionPage::InitInterval()
{
    if (&m_pSheet->m_registry == NULL)
        return FALSE;
    m_interval = 1000;
    return TRUE;
}

// Would save settings; does nothing useful (always TRUE).
// 0x00407280
BOOL CDecisionPage::SaveSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// Makes the dark red bar brush and takes the stock white brush for the background.
// 0x004072a0
BOOL CDecisionPage::CreateBrushes()
{
    if (!m_barBrush.Attach(::CreateSolidBrush(m_barColour)))
        return FALSE;
    m_backBrush.m_hObject = ::GetStockObject(WHITE_BRUSH);
    return m_backBrush.m_hObject != NULL;
}

// Placeholder for page set-up; does nothing.
// 0x004072e0
BOOL CDecisionPage::InitPage()
{
    return TRUE;
}

// Placeholder called before reading a reply; does nothing.
// 0x004072f0
BOOL CDecisionPage::PrepareValues()
{
    return TRUE;
}

// One refresh: reads the reply, then for each bar paints it white and fills
// the left part, as long as its value, dark red. Bars 0-11 show the decision
// neurons, bar 12 Reward Echo, bar 13 Punish Echo.
// 0x00407300
void CDecisionPage::UpdateDisplay()
{
    if (ReadReply()) {
        for (int i = 0; i < 12; i++) {
            CClientDC dc(m_bars[i]);
            HBRUSH hBrush = NULL;
            if (&m_backBrush != NULL)
                hBrush = (HBRUSH)m_backBrush.m_hObject;
            ::FillRect(dc.m_hDC, &m_barRect, hBrush);
            RECT rect;
            ::CopyRect(&rect, &m_barRect);
            rect.right = m_values[m_row][i];
            hBrush = NULL;
            if (&m_barBrush != NULL)
                hBrush = (HBRUSH)m_barBrush.m_hObject;
            ::FillRect(dc.m_hDC, &rect, hBrush);
        }
        CClientDC dc55(m_bars[13]);
        HBRUSH hBrush55 = NULL;
        if (&m_backBrush != NULL)
            hBrush55 = (HBRUSH)m_backBrush.m_hObject;
        ::FillRect(dc55.m_hDC, &m_barRect, hBrush55);
        RECT rect55;
        ::CopyRect(&rect55, &m_barRect);
        rect55.right = m_bar55;
        hBrush55 = NULL;
        if (&m_barBrush != NULL)
            hBrush55 = (HBRUSH)m_barBrush.m_hObject;
        ::FillRect(dc55.m_hDC, &rect55, hBrush55);
        CClientDC dc54(m_bars[12]);
        HBRUSH hBrush54 = NULL;
        if (&m_backBrush != NULL)
            hBrush54 = (HBRUSH)m_backBrush.m_hObject;
        ::FillRect(dc54.m_hDC, &m_barRect, hBrush54);
        RECT rect54;
        ::CopyRect(&rect54, &m_barRect);
        rect54.right = m_bar54;
        hBrush54 = NULL;
        if (&m_barBrush != NULL)
            hBrush54 = (HBRUSH)m_barBrush.m_hObject;
        ::FillRect(dc54.m_hDC, &rect54, hBrush54);
    }
}

// Runs the script in the game and parses the reply: the attention object,
// the two chemical levels, then 7 numbers for each of the first 12 decision
// neurons (the other 4 neurons' numbers are ignored). Each number goes
// through m_barTable to become a bar length; values above 254 become 255.
// "p += length + 1" skips the number and the '|' after it.
// 0x00407520
BOOL CDecisionPage::ReadReply()
{
    if (m_scriptLoaded != 0)
    {
        if (m_pSheet->RequestReply(m_macro) != 0)
        {
            PrepareValues();

            const char* p = (const char*)m_pSheet->m_reply;
            int length;

            int v = ParseNumber(p, &length);
            m_itFlag = (v != 0) ? 1 : 0;
            p = p + length + 1;

            v = ParseNumber(p, &length);
            if (254 < v)
                v = 255;
            m_bar54 = m_barTable[v];
            p = p + length + 1;

            v = ParseNumber(p, &length);
            if (254 < v)
                v = 255;
            m_bar55 = m_barTable[v];
            p = p + length + 1;

            // The reply lists neuron by neuron (7 fields each), so the inner loop steps
            // down a column of m_values (cell += 12 moves to the next field row).
            int* column = &m_values[0][0];
            int colsLeft = 12;
            do
            {
                int* cell = column;
                int rowsLeft = 7;
                do
                {
                    v = ParseNumber(p, &length);
                    if (254 < v)
                        v = 255;
                    *cell = m_barTable[v];
                    cell += 12;
                    p = p + length + 1;
                    rowsLeft--;
                } while (rowsLeft != 0);
                column++;
                colsLeft--;
            } while (colsLeft != 0);
            return TRUE;
        }
    }
    return FALSE;
}

// Puts the 14 bar controls and 12 labels into arrays.
// 0x00407650
BOOL CDecisionPage::InitControls()
{
    m_bars[0] = &m_barFrame0;
    m_bars[1] = &m_barFrame1;
    m_bars[2] = &m_barFrame2;
    m_bars[3] = &m_barFrame3;
    m_bars[4] = &m_barFrame4;
    m_bars[5] = &m_barFrame5;
    m_bars[6] = &m_barFrame6;
    m_bars[7] = &m_barFrame7;
    m_bars[8] = &m_barFrame8;
    m_bars[9] = &m_barFrame9;
    m_bars[10] = &m_barFrame10;
    m_bars[11] = &m_barFrame11;
    m_bars[12] = &m_barFrame12;
    m_bars[13] = &m_barFrame13;
    m_labels[0] = &m_labelText0;
    m_labels[1] = &m_labelText1;
    m_labels[2] = &m_labelText2;
    m_labels[3] = &m_labelText3;
    m_labels[4] = &m_labelText4;
    m_labels[5] = &m_labelText5;
    m_labels[6] = &m_labelText6;
    m_labels[7] = &m_labelText7;
    m_labels[8] = &m_labelText8;
    m_labels[9] = &m_labelText9;
    m_labels[10] = &m_labelText10;
    m_labels[11] = &m_labelText11;
    return TRUE;
}

// Measures the first bar and builds the table level (0-255) -> length in
// pixels, so 255 nearly fills the bar.
// 0x00407790
BOOL CDecisionPage::InitBarTable()
{
    ::GetClientRect(m_bars[0]->m_hWnd, &m_barRect);
    int width = m_barRect.right - m_barRect.left;
    for (int i = 0; i < 256; i++)
        m_barTable[i] = i * width / 256;
    return TRUE;
}

// Pause state of the kit changed: flip the flag (OnTimer skips while paused).
// 0x004077f0
void CDecisionPage::TogglePause()
{
    m_paused = !m_paused;
}

// Stops the refresh timer (window closing).
// 0x00407810
void CDecisionPage::StopTimer()
{
    if (m_timerRunning) {
        ::KillTimer(m_hWnd, m_timer);
        m_timerRunning = FALSE;
    }
}

// Builds the CAOS script described at the top of this file and hands it to
// the game macro (it runs later, every time RequestReply is called).
// 0x00407840
BOOL CDecisionPage::LoadDecisionScript()
{
    if (m_macro == 0) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    char script[0x1000] = {0};
    wsprintf(script, "inst,");
    strcat(script, "dde: putv _it_,");
    strcat(script, "dde: putv chem 54,");
    strcat(script, "dde: putv chem 55,");
    strcat(script, "setv var0 0,");
    strcat(script, "reps 16,");
    strcat(script, "dde: cell 6 var0 0,");
    strcat(script, "addv var0 1,");
    strcat(script, "repe,");
    strcat(script, "endm");
    m_scriptLoaded = m_pSheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Leaving the page: default behaviour.
// 0x00407a80
BOOL CDecisionPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the page: default behaviour.
// 0x00407a90
BOOL CDecisionPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: the refresh timer updates the bars unless the kit is paused.
// 0x00407aa0
void CDecisionPage::OnTimer(UINT nIDEvent)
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

// The page's Close button: closes the whole kit.
// 0x00407ae0
void CDecisionPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
