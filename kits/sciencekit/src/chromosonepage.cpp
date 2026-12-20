// ---- Overview (plain English) ----
// The Genetics page (see chromosonepage.h). On start-up it draws a blank
// picture in the game palette, loads the gene animation and the gene kind
// names, starts an 85 ms animation timer and asks the game about the current
// creature (Reload, also called when another creature is selected). The
// numbers are shown through MFC's dialog data exchange (UpdateData(FALSE)
// copies the member variables into the text fields).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Genetics" page CChromosonePage (reconstruction; queue groups 25-26 = queues 25 / 26,
// CChromosonePage A / B, prep 2026-12-19). Class declaration: src/chromosonepage.h (members, layout, constructor / destructor, quirks and
// bugs). Written from ScienceKit.exe's own bytes, with the siblings' texts where the member is the same (Health Kit's CStatePage /
// CScannerPage / CFitnessPage / CAddObjectPage, Science Kit's CInjectPage; read-only) (archive/match/verify_ported_g25_26.py ->
// archive/logs/verify-ported-g25-26.log).
// ORIGINAL QUIRKs / BUGs to reproduce (see the header and the reference): OnSetFont ignores its argument; OnNext shows genes 2, 3, 8..12,
// 1 (genes 0 and 4..7 are never shown); OnPrev is empty; ShowGene / ShowLobe do not check their index; LoadPicture leaks its palette when
// m_picture.Create fails; ReadMoniker / LoadPalette return -1 when the registry key does not open; ReadMoniker's directory is never used;
// LoadSpriteFile reports "Can not create data file." for a file it reads; ReadGender updates the controls also when the script fails.
// IMPLEMENT_DYNCREATE(CChromosonePage, CPropertyPage) and the message map are written out below (not hooked).
#include <windows.h>
#include <string.h>
#include "chromosonepage.h"
#include "sciencesheet.h"
#include "parsenumber.h"
#include "registryhandler.h"

// RE_CLASS(CChromosonePage)
// RE_HOOK(CreateObject, 0x0040e3b0)
// RE_HOOK(GetRuntimeClass, 0x0040e450)
// RE_HOOK(GetMessageMap, 0x0040e470)
// RE_HOOK(CChromosonePage, 0x0040e480)
// RE_HOOK(~CChromosonePage, 0x0040ef20)
// RE_HOOK(DoDataExchange, 0x0040f2d0)
// RE_HOOK(OnCreate, 0x0040f4f0)
// RE_HOOK(OnDestroy, 0x0040f5b0)
// RE_HOOK(LoadGeneNames, 0x0040f600)
// RE_HOOK(UpdateBrain, 0x0040f8e0)
// RE_HOOK(ShowGene, 0x0040fa50)
// RE_HOOK(ShowLobe, 0x0040faa0)
// RE_HOOK(OnSetFont, 0x0040fbf0)
// RE_HOOK(OnInitDialog, 0x0040fc00)
// RE_HOOK(StopTimer, 0x0040fd10)
// RE_HOOK(OnPaint, 0x0040fd40)
// RE_HOOK(OnPaletteChanged, 0x0040fd50)
// RE_HOOK(OnQueryNewPalette, 0x0040fd60)
// RE_HOOK(Setup, 0x0040fd70)
// RE_HOOK(Reload, 0x0040fdc0)
// RE_HOOK(InitControls, 0x0040fe40)
// RE_HOOK(RunScript, 0x0040ff30)
// RE_HOOK(ReadGenes, 0x0040ff80)
// RE_HOOK(LoadPicture, 0x0040fff0)
// RE_HOOK(ReadGender, 0x004100c0)
// RE_HOOK(ReadMoniker, 0x00410130)
// RE_HOOK(LoadPalette, 0x00410280)
// RE_HOOK(OnKillActive, 0x00410530)
// RE_HOOK(OnSetActive, 0x00410540)
// RE_HOOK(OnTimer, 0x00410550)
// RE_HOOK(LoadSpriteFile, 0x004105e0)
// RE_HOOK(OnPrev, 0x004107e0)
// RE_HOOK(OnNext, 0x004107f0)
// RE_HOOK(OnCmdClose, 0x00410830)

// MFC run-time type plumbing: the base class is CPropertyPage.
static CRuntimeClass* __stdcall CChromosonePage_GetBaseClass()  // 0x0040e420
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CChromosonePage::classCChromosonePage = {
    "CChromosonePage", sizeof(CChromosonePage), 0xFFFF, &CChromosonePage::CreateObject, &CChromosonePage_GetBaseClass, NULL};  // 0x00416770
static const AFX_CLASSINIT _init_CChromosonePage(RUNTIME_CLASS(CChromosonePage));

// Messages not handled here go on to CPropertyPage's table.
static const AFX_MSGMAP* __stdcall CChromosonePage_GetBaseMessageMap()  // 0x0040e460
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// Window messages handled by the page: timer, Next, Close...
// message map 0x004136e8 (entries 0x004136f0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_PAINT, ON_WM_PALETTECHANGED,
// ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x47d, OnPrev), ON_COMMAND(0x478, OnNext), ON_COMMAND(0x48a, OnCmdClose)
static const AFX_MSGMAP_ENTRY CChromosonePage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CChromosonePage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CChromosonePage::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CChromosonePage::OnTimer},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CChromosonePage::OnPaint},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CChromosonePage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CChromosonePage::OnQueryNewPalette},
    {WM_COMMAND, 0, 0x47d, 0x47d, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CChromosonePage::OnPrev},
    {WM_COMMAND, 0, 0x478, 0x478, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CChromosonePage::OnNext},
    {WM_COMMAND, 0, 0x48a, 0x48a, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CChromosonePage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CChromosonePage::messageMap = {&CChromosonePage_GetBaseMessageMap, CChromosonePage_messageEntries};

// Lets MFC create the page from its class record (DYNCREATE boilerplate).
// 0x0040e3b0
CObject* __stdcall CChromosonePage::CreateObject()
{
    return new CChromosonePage;
}

// Returns the run-time class record (MFC boilerplate).
// 0x0040e450
CRuntimeClass* CChromosonePage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CChromosonePage::classCChromosonePage;
}

// Returns the message table (MFC boilerplate).
// 0x0040e470
const AFX_MSGMAP* CChromosonePage::GetMessageMap() const
{
    return &CChromosonePage::messageMap;
}

// Constructor: dialog template 143, nothing connected yet, all values empty / 0.
// 0x0040e480
CChromosonePage::CChromosonePage() : CPropertyPage(CChromosonePage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
    m_geneMacro = 0;
    m_macro = 0;
    m_unused188 = 0;
    m_unused184 = 0x80;
    m_timerId = 1;
    m_moniker = "";
    m_nucleotides = 0;
    m_fingerprint = 0;
    m_lobeName = "";
    m_lobeNeurons = 0;
    m_geneType = "";
    m_lobeDendrites = "";
    m_gender = "";
    m_geneCount = 0;
    m_dendrites = "";
    m_totalGenes = 0;
    m_lobes = 0;
    m_neurons = 0;
}

// Destructor: nothing to do by hand.
// 0x0040ef20
CChromosonePage::~CChromosonePage()
{
}

// Connects the labels to members, and the value fields to the member variables
// they display (DDX_Text).
// 0x0040f2d0
void CChromosonePage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x488, m_genderLabel);
    DDX_Control(pDX, 0x46c, m_neuronsLabel);
    DDX_Control(pDX, 0x46f, m_lobesLabel);
    DDX_Control(pDX, 0x46d, m_dendritesLabel);
    DDX_Control(pDX, 0x471, m_dendritesValue);
    DDX_Control(pDX, 0x472, m_lobesValue);
    DDX_Control(pDX, 0x470, m_neuronsValue);
    DDX_Control(pDX, 0x483, m_genderValue);
    DDX_Control(pDX, 0x479, m_brainGroup);
    DDX_Control(pDX, 0x466, m_monikerValue);
    DDX_Control(pDX, 0x481, m_geneticGroup);
    DDX_Control(pDX, 0x46a, m_fingerprintValue);
    DDX_Control(pDX, 0x484, m_totalGenesValue);
    DDX_Control(pDX, 0x465, m_monikerLabel);
    DDX_Control(pDX, 0x486, m_fingerprintLabel);
    DDX_Control(pDX, 0x487, m_speciesLabel);
    DDX_Control(pDX, 0x485, m_totalGenesLabel);
    DDX_Control(pDX, 0x477, m_frame);
    DDX_Control(pDX, 0x476, m_heading);
    DDX_Text(pDX, 0x466, m_moniker);
    DDX_Text(pDX, 0x47c, m_nucleotides);
    DDX_Text(pDX, 0x46a, m_fingerprint);
    DDX_Text(pDX, 0x47a, m_geneType);
    DDX_Text(pDX, 0x483, m_gender);
    DDX_Text(pDX, 0x47b, m_geneCount);
    DDX_Text(pDX, 0x471, m_dendrites);
    DDX_Text(pDX, 0x484, m_totalGenes);
    DDX_Text(pDX, 0x472, m_lobes);
    DDX_Text(pDX, 0x470, m_neurons);
}

// WM_CREATE: refuses to exist without a sheet, gets two mode-1 macros from the
// game (one for the sex, one for the gene counts) and creates the heading font
// (15 pixels, weight index 4 = bold, variable pitch, sans-serif).
// 0x0040f4f0
int CChromosonePage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if ((int)Default() == -1)
        return -1;
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0)
        return -1;
    if (m_pFont != NULL)
        ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    if (!m_font.Create(15, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL))
        return -1;
    m_geneMacro = m_pSheet->InitMacro(1, m_geneMacro);
    return m_geneMacro != 0 ? 0 : -1;
}

// WM_DESTROY: frees the animation pixels and stops the timer.
// 0x0040f5b0
void CChromosonePage::OnDestroy()
{
    m_title.Empty();
    if (m_spriteData != NULL) {
        delete m_spriteData;
        m_spriteData = NULL;
    }
    if (m_timer != 0)
        KillTimer(m_timer);
    Default();
}

// Fills m_geneNames with the 13 gene kind names, in the order of the game's
// gene counts: lobes, receptors, emitters, reactions, half-lives (string
// 0x187), three "Unused" (initial concentrations, stimulus and genus genes),
// appearance, pose, gait, instincts, pigmentation.
// 0x0040f600
void CChromosonePage::LoadGeneNames()
{
    CString lobes;
    lobes.LoadString(0x184);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)lobes);

    CString receptors;
    receptors.LoadString(0x185);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)receptors);

    CString emitters;
    emitters.LoadString(0x186);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)emitters);

    CString reactions;
    reactions.LoadString(0x18d);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)reactions);

    CString definitions;
    definitions.LoadString(0x187);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)definitions);

    m_geneNames.SetAtGrow(m_geneNames.GetSize(), "Unused");
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), "Unused");
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), "Unused");

    CString appearance;
    appearance.LoadString(0x188);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)appearance);

    CString pose;
    pose.LoadString(0x189);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)pose);

    CString gait;
    gait.LoadString(0x18a);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)gait);

    CString instincts;
    instincts.LoadString(0x18b);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)instincts);

    CString pigmentation;
    pigmentation.LoadString(0x18c);
    m_geneNames.SetAtGrow(m_geneNames.GetSize(), (LPCSTR)pigmentation);
}

// Works out the brain summary from the gene counts: one lobe per lobe gene,
// a fixed guess of 106 neurons per lobe and 5 to 7 dendrites per neuron, the
// total gene count and the fingerprint.
// 0x0040f8e0
void CChromosonePage::UpdateBrain()
{
    m_lobes = m_genes[0];
    // REVIEW-QUIRK R-SCI-18: "Total genes" only adds receptors, emitters,
    // reactions (1-3) and appearance..pigment (8-12). Lobe, half-life,
    // initial-concentration, stimulus and genus genes are left out, so the total
    // shown is lower than the creature's real number of genes.
    for (int i = 1; i < 4; i++)
        m_totalGenes += m_genes[i];
    for (int i = 8; i < 13; i++)
        m_totalGenes += m_genes[i];
    m_neurons = m_genes[0] * 106;
    char text[0x1000] = "";
    char range[0x1000] = "";
    wsprintf(text, "%d - %d", m_neurons * 5, m_neurons * 7);
    strcat(range, text);
    m_dendrites = CString(range);
    m_fingerprint = m_genes[13];
}

// Shows gene kind nGene in the "Genetic Breakdown" box: name, count and
// nucleotides (8 per gene, a rough figure).
// 0x0040fa50
void CChromosonePage::ShowGene(int nGene)
{
    m_geneType = m_geneNames[nGene];
    m_geneCount = m_genes[nGene];
    m_nucleotides = m_genes[nGene] * 8;
    UpdateData(FALSE);
}

// Fills the (undisplayed) lobe fields: lobe name, neurons and dendrite range
// (530 = 106 * 5, 742 = 106 * 7 per lobe).
// 0x0040faa0
void CChromosonePage::ShowLobe(int nLobe)
{
    m_lobeName = m_geneNames[nLobe];
    m_lobeNeurons = m_lobes * 106;

    char text[0x1000] = "";
    char range[0x1000] = "";
    wsprintf(text, "%d - %d", m_lobes * 530, m_lobes * 742);
    strcat(range, text);
    m_lobeDendrites = CString(range);
    UpdateData(FALSE);
}

// Always uses m_pFont (never set, so NULL), whatever Windows suggests.
// 0x0040fbf0
void CChromosonePage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Dialog ready: draws the picture, sets fonts, loads the animation and the
// gene names, starts the 85 ms animation timer and reads the creature.
// 0x0040fc00
BOOL CChromosonePage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_spriteFrame = 1;
    m_lobeIndex = 0;
    m_geneIndex = 1;
    for (int n = 0; n < 14; n++)
        m_genes[n] = 0;
    InitControls();
    if (!LoadPicture())
        return TRUE;
    m_smallFont.Create(14, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL);
    // Gives the heading (0) and the two group boxes (10, 11) the bigger font.
    for (int i = 0; i < 19; i++)
    {
        if (i != 12)
        {
            if (i == 0 || i == 10 || i == 11)
                m_controls[i]->SetFont(&m_font);
        }
    }
    LoadSpriteFile();
    LoadGeneNames();
    m_timer = SetTimer(m_timerId, 85, NULL);
    m_timerRunning = TRUE;
    Reload();
    return TRUE;
}

// Stops the animation timer (window closing).
// 0x0040fd10
void CChromosonePage::StopTimer()
{
    if (m_timerRunning) {
        KillTimer(m_timer);
        m_timerRunning = FALSE;
    }
}

// WM_PAINT: default painting (the picture control paints itself).
// 0x0040fd40
void CChromosonePage::OnPaint()
{
    Default();
}

// Another window changed the palette: re-check ours (does nothing here).
// 0x0040fd50
void CChromosonePage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// Palette query: claims success without realising any palette.
// 0x0040fd60
BOOL CChromosonePage::OnQueryNewPalette()
{
    return TRUE;
}

// Prepares the page before it is added to the sheet: owner and tab text (no
// icon). Unlike the other pages it gets no font.
// 0x0040fd70
BOOL CChromosonePage::Setup(CPropSheet* sheet, LPCSTR title)
{
    m_pSheet = sheet;
    m_title = title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USEHICON;
    m_psp.hIcon = NULL;
    m_macro = 0;
    m_timerRunning = FALSE;
    return TRUE;
}

// Reads everything about the selected creature again and shows it: moniker,
// sex, gene counts, brain summary, and gene kind 1 (receptors) in the
// breakdown box. Does nothing before the page window exists.
// 0x0040fdc0
BOOL CChromosonePage::Reload()
{
    if (GetSafeHwnd() == NULL)
        return TRUE;
    m_fingerprint = 0;
    m_neurons = 0;
    m_totalGenes = 0;
    ReadMoniker();
    ReadGender();
    ReadGenes();
    UpdateBrain();
    m_geneIndex = 1;
    m_lobeIndex = 0;
    ShowLobe(0);
    ShowGene(m_geneIndex);
    UpdateData(FALSE);
    return TRUE;
}

// Puts 19 of the labels and value fields into an array (for the font loop).
// 0x0040fe40
void CChromosonePage::InitControls()
{
    m_controls[0] = &m_heading;
    m_controls[1] = &m_genderValue;
    m_controls[2] = &m_genderLabel;
    m_controls[3] = &m_monikerLabel;
    m_controls[4] = &m_monikerValue;
    m_controls[5] = &m_speciesLabel;
    m_controls[6] = &m_totalGenesLabel;
    m_controls[7] = &m_totalGenesValue;
    m_controls[8] = &m_fingerprintLabel;
    m_controls[9] = &m_fingerprintValue;
    m_controls[10] = &m_geneticGroup;
    m_controls[11] = &m_brainGroup;
    m_controls[12] = &m_staticUnused1;
    m_controls[13] = &m_neuronsValue;
    m_controls[14] = &m_neuronsLabel;
    m_controls[15] = &m_dendritesValue;
    m_controls[16] = &m_dendritesLabel;
    m_controls[17] = &m_lobesValue;
    m_controls[18] = &m_lobesLabel;
}

// Gives the gene-count macro its script. FALSE if there is no macro or script.
// 0x0040ff30
BOOL CChromosonePage::RunScript(LPCSTR script)
{
    if (m_geneMacro == 0) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    if (script == NULL) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    m_scriptLoaded = m_pSheet->LoadScript(m_geneMacro, script);
    return m_scriptLoaded;
}

// Asks the game for the gene counts. "dde: gene" makes the game count the
// selected creature's genes by kind (Creature::GetGeneCounts) and reply with
// 14 numbers, each followed by '|'. ParseNumber reads each; length + 1 skips
// the '|'. If the request fails, the old counts stay.
// 0x0040ff80
void CChromosonePage::ReadGenes()
{
    if (RunScript("dde: gene,endm")) {
        if (m_pSheet->RequestReply(m_geneMacro)) {
            int remaining = 14;
            const char* psz = (const char*)m_pSheet->m_reply;
            int* pGene = m_genes;
            do {
                int length;
                *pGene = ParseNumber(psz, &length);
                psz = psz + length + 1;
                remaining = remaining - 1;
                pGene = pGene + 1;
            } while (remaining != 0);
        }
    }
}

// Makes the picture: loads the game palette, creates a blank picture of the
// frame's size in those colours and draws the first animation frame.
// REVIEW-QUIRK R-SCI-19: OnInitDialog calls this before LoadSpriteFile, so
// the animation has no frames yet and the Draw below draws nothing; the first
// frame only appears when the timer fires 85 ms later.
// 0x0040fff0
BOOL CChromosonePage::LoadPicture()
{
    POINT pt;
    pt.x = 0;
    pt.y = 0;
    RECT rect;
    ::GetClientRect(m_frame.m_hWnd, &rect);
    // 256 colours x 4 bytes.
    RGBQUAD* pColors = (RGBQUAD*)new BYTE[0x400];
    if (pColors == NULL)
        return FALSE;
    if (!LoadPalette(pColors)) {
        delete pColors;
        return FALSE;
    }
    if (!m_picture.Create(&m_frame, rect, NULL, 0x474, 1, pColors))
        return FALSE;
    m_sprite.Draw(m_picture.m_pDIB, TRUE, &pt, NULL, 0);
    m_picture.Draw(NULL, 0, 0);
    delete pColors;
    return TRUE;
}

// Asks the game for the creature's sex: "dde: putv gend" replies "1|" for a
// male and "2|" for a female (GEND reads OWNR's sex; in a kit's script OWNR
// is the selected creature). Shows string 0x181 ("Male") or 0x182 ("Female").
// 0x004100c0
BOOL CChromosonePage::ReadGender()
{
    if (m_pSheet->LoadScript(m_macro, "dde: putv gend") != 0)
    {
        if (m_pSheet->RequestReply(m_macro) != 0)
        {
            UINT nID;
            if (*(char*)m_pSheet->m_reply == '1')
            {
                nID = 0x181;
            }
            else
            {
                nID = 0x182;
            }
            m_gender.LoadString(nID);
        }
    }
    UpdateData(FALSE);
    return TRUE;
}

// Asks the game for the creature's moniker: "dde: getb monk" replies with the
// moniker as a hexadecimal number (wsprintf "%lx"), which DecodeMoniker turns
// back into its 4 letters.
// 0x00410130
BOOL CChromosonePage::ReadMoniker()
{
    // (A brand-new macro every time, never destroyed: the existing ORIGINAL QUIRK.
    // Each creature change leaves one more unused script runner in the game until
    // the kit closes and the game frees them all.)
    LONG macro = m_pSheet->InitMacro(1, 0);
    if (macro == 0)
        return FALSE;
    if (!m_pSheet->LoadScript(macro, "dde: getb monk"))
        return FALSE;
    if (!m_pSheet->RequestReply(macro))
        return FALSE;

    CString reply;
    reply = (const char*)m_pSheet->m_reply;

    char moniker[0x20];
    m_pSheet->DecodeMoniker(reply, moniker);
    m_moniker = moniker;

    // The rest is dead work: the "Genetics Directory" setting is read (from the
    // machine-wide key) into a buffer that is never used.
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return -1;

    char directory[0x60];
    registry.GetString(TRUE, "Genetics Directory", directory, sizeof(directory), "");
    return TRUE;
}

// Reads the game's 256-colour palette from <Palette Directory>\palette.dta:
// 256 entries of 3 bytes (red, green, blue) in the old VGA 0-63 range, so
// each is multiplied by 4 (<< 2) to give 0-252.
// 0x00410280
BOOL CChromosonePage::LoadPalette(RGBQUAD* pColors)
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return -1;

    char path[0x60];
    registry.GetString(TRUE, "Palette Directory", path, sizeof(path), "");

    char name[12];
    // 12 bytes = "palette.dta" plus its terminating zero.
    memcpy(name, "palette.dta", sizeof(name));
    strcat(path, name);

    CFile file;
    CFileException e;
    if (!file.Open(path, CFile::modeRead, &e))
    {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not open data file.", MB_OK, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    for (int i = 0; i < 256; i++)
    {
        BYTE c;
        ar >> c;
        pColors[i].rgbRed = c << 2;
        ar >> c;
        pColors[i].rgbGreen = c << 2;
        ar >> c;
        pColors[i].rgbBlue = c << 2;
        pColors[i].rgbReserved = 0;
    }
    return TRUE;
}

// Leaving the page: default behaviour.
// 0x00410530
BOOL CChromosonePage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the page: default behaviour.
// 0x00410540
BOOL CChromosonePage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// WM_TIMER: draws the next frame of the gene animation (transparently, at the
// top-left of the picture), shows it, and steps through frames 0-5.
// 0x00410550
void CChromosonePage::OnTimer(UINT nIDEvent)
{
    if (GetSafeHwnd() == NULL) {
        StopTimer();
        return;
    }
    if (m_timer == nIDEvent) {
        POINT pt;
        pt.x = 0;
        pt.y = 0;
        m_sprite.Draw(m_picture.m_pDIB, TRUE, &pt, NULL, m_spriteFrame);
        m_picture.Draw(NULL, 0, 0);
        if (++m_spriteFrame == 6)
            m_spriteFrame = 0;
    }
    Default();
}

// Reads the gene animation from Gene.spr (game folder): a 2-byte count
// (ignored), the size of the pixel block, then the frames.
// 0x004105e0
BOOL CChromosonePage::LoadSpriteFile()
{
    CFile file;
    CFileException e;
    char name[64] = "Gene.spr";
    if (!file.Open(name, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        return FALSE;
    }
    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    WORD count;
    ar >> count;
    ar >> m_spriteSize;
    m_spriteData = new BYTE[m_spriteSize];
    if (m_spriteData == NULL)
        return FALSE;
    m_sprite.SerializeFrames(ar, m_spriteData);
    ar.Flush();
    file.Close();
    return TRUE;
}

// Handler for a "Previous" command (no such button exists); empty.
// 0x004107e0
void CChromosonePage::OnPrev()
{
}

// "Next" button: shows the next gene kind (see the header's QUIRK note for the
// order: 2, 3, 8, 9, 10, 11, 12, 1, 2, ...).
// 0x004107f0
void CChromosonePage::OnNext()
{
    ShowGene(++m_geneIndex);
    if (m_geneIndex == 3)
        m_geneIndex = 7;
    if (m_geneIndex == 12)
        m_geneIndex = 0;
}

// The page's Close button: closes the whole kit.
// 0x00410830
void CChromosonePage::OnCmdClose()
{
    m_pSheet->OnClose();
}
