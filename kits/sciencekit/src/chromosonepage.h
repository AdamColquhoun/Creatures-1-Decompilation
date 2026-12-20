// ---- Overview (plain English) ----
// The "Genetics" tab (the class keeps the original misspelling "Chromosone").
// It summarises the selected norn's genome, the string of genes that builds
// its brain, chemistry and body (see the game's genome.cpp): its sex, its
// moniker (the unique 4-letter id that also names its genome file), how many
// genes of each kind it has, a rough brain size, and a "fingerprint" number.
// A "Next" button steps through the gene kinds. A small animation (Gene.spr)
// plays in a picture drawn in the game's own palette.
// The data come from three CAOS requests: "dde: getb monk" (moniker),
// "dde: putv gend" (sex) and "dde: gene" (14 gene counts).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Genetics" page CChromosonePage (reconstruction; members in src/chromosonepage.cpp;
// the class name is the program's own, from its runtime-class record "CChromosonePage" 0x00416760 / 0x00416770). CScienceSheet holds it
// as m_chromosonePage (+0x8cec; CScienceSheet::AddPages 0x004084d0 adds it second with Setup(this, string 0x18e "Genetics" / German
// "Genetik"), WITHOUT a font): dialog template IDD 143 (0x8f, caption "Genetic Summary") with the heading 0x476 "GENETIC INFORMATION",
// the labels Gender: 0x488 / Species: 0x487 / Moniker: 0x465 / Fingerprint: 0x486 and their values 0x483 (the gender) / 0x489 ("NORN",
// fixed) / 0x466 (the moniker) / 0x46a (gene 13's count); the "Brain Anatomy" group 0x479 (labels Neurons 0x46c / Lobes 0x46f / Dendrites
// 0x46d, values 0x470 / 0x472 / 0x471); the "Genetic Breakdown" group 0x481 (column heads 0x48b / 0x48c / 0x48d, values Gene Type 0x47a /
// Number 0x47b / Nucleotides 0x47c, Total Genes 0x485 / 0x484, the "Next" button 0x478); a sunken frame 0x477 (the picture: a CDIBStatic
// with a six-frame animated sprite from "Gene.spr" in the 256-colour palette of <Palette Directory>\palette.dta); the Close button 0x48a
// (ON_COMMAND 0x48a -> OnCmdClose). The message map also has ON_COMMAND(0x47d) (no such control in dialog 143) -> the empty OnPrev.
// Reload (CScienceSheet::OnNewSubject) asks the game for the subject's moniker ("dde: getb monk" in a NEW macro each time, decoded by
// CPropSheet::DecodeMoniker), its gender ("dde: putv gend": '1' male, string 0x181 / else female 0x182) and fourteen gene counts ("dde:
// gene,endm" in m_geneMacro, ParseNumber x 14 into m_genes), then shows the brain (m_genes[0] lobes, 106 neurons per lobe, "%d - %d"
// dendrites = 5x / 7x the neurons), the total of genes 1..3 and 8..12, and gene 1 (OnNext steps through the genes 2, 3, 8..12, 1, ...).
// FULL DECLARATION (queues 25 / 26, queue groups 25-26 prep 2026-12-19, checked against ScienceKit.exe's bytes:
// archive/match/verify_ported_g25_26.py -> archive/logs/verify-ported-g25-26.log). Replaces the minimal declaration of the queue groups
// 12-14 prep (backup archive/backups/chromosonepage.h.pre-g25prep): sizeof 0x8bc and the signatures of the constructor, destructor, Setup,
// StopTimer and Reload are kept (src/sciencesheet.{h,cpp} and the locked sciencesheet / sciencekitapp suites use them).
// Member names are INVENTED unless marked (the siblings' page names: Setup, StopTimer, OnCmdClose; Health Kit's CStatePage::LoadPalette,
// Health Kit's CScannerPage::LoadSpriteFile, Health Kit's CAddObjectPage::RunScript; MFC's message-handler names).
// IMPLEMENT_DYNCREATE(CChromosonePage, CPropertyPage) and the message map are written out in src/chromosonepage.cpp.
// Constructor 0x0040e480 (EH states 0..0x53): CPropertyPage(0x8f, 0) (MFC40 439), CString m_title (486), CDIBStatic m_picture
// (0x0040c440), CPhasedSprite m_sprite (0x0040d9f0), three CWeightFont (0x00401b40), CStringArray m_geneNames (487), the two CBitmapButton
// (inline: CWnd() 509 + vptr, four CBitmap each: inline CObject / CGdiObject / CBitmap vptrs, the second and fourth through the
// out-of-line CGdiObject() copy 0x00407af0), the 21 CStatic m_heading..m_genderLabel in offset order (CWnd() + vptr each, no vector
// constructor), the six CStrings m_moniker..m_dendrites (486), CStatic m_unusedStatic, then vptr 0x004137e0 and the body (m_pSheet,
// m_pFont, m_geneMacro, m_macro, m_unused188 = 0, m_unused184 = 0x80, m_timerId = 1, the six CStrings = "" (762), the ints = 0).
// Everything else (m_unused180, m_genes, m_scriptLoaded, m_spriteSize, m_spriteData, m_timer, m_spriteFrame, m_controls, m_geneIndex,
// m_lobeIndex, m_timerRunning) is left unset by the constructor.
// Destructor 0x0040ef20 (EMPTY body): ~CStatic m_unusedStatic (701), ~CString x 6 (706), ~CStatic x 21 (701), ~CBitmapButton x 2 (the
// out-of-line copy 0x00410900), ~CStringArray (707), ~CWeightFont x 3 (0x00401c10), ~CPhasedSprite (0x0040daa0), ~CDIBStatic
// (0x0040c500), ~CString m_title (706), ~CPropertyPage (675).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont, which nothing sets: Setup has no font); OnCreate overwrites m_macro and
// m_geneMacro with InitMacro's results; OnInitDialog returns TRUE when LoadPicture fails (no fonts, sprite, names, timer or Reload),
// ignores m_smallFont's Create and its helpers' results, and gives m_font only to m_controls[0], [10] and [11] (the heading and the two
// group boxes; index 12 is skipped explicitly, the others by the test); m_smallFont, m_unusedFont, the two CBitmapButtons,
// m_unusedStatic, m_unused180..m_unused188, m_staticUnused1 / 2 and m_lobeIndex (written, never read) are never used; OnPrev (command
// 0x47d, no such control) is empty; OnNext shows gene ++m_geneIndex BEFORE its wrap tests (3 -> 7, 12 -> 0), so it shows 2, 3, 8, 9,
// 10, 11, 12, 1, 2, ... (genes 0 and 4..7 are never shown); UpdateBrain adds to m_totalGenes without clearing it (Reload
// clears it first); ReadMoniker makes a NEW macro each call (never destroyed), returns -1 when the registry does not open and reads
// "Genetics Directory" into a buffer it never uses; ReadGender calls UpdateData(FALSE) and returns TRUE also when the script fails;
// LoadPalette returns -1 (not FALSE) when the registry does not open (LoadPicture takes it as success: the colours stay uninitialised);
// LoadSpriteFile reports a missing "Gene.spr" with "Can not create data file."; OnTimer's GetSafeHwnd test also covers this == NULL.
// ORIGINAL BUGs: LoadPicture leaks its colour table when m_picture.Create fails; LoadSpriteFile does not free an older m_spriteData;
// ShowGene / ShowLobe index m_geneNames (and m_genes) unchecked (before LoadGeneNames, or with a failed one, the array is empty).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "phasedsprite.h"
#include "weightfont.h"

class CPropSheet;  // src/propsheet.h (CScienceSheet's base)

// The Genetics tab of the Science Kit.
class CChromosonePage : public CPropertyPage {  // 0x8bc bytes, vtable 0x004137e0 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30
                                                // / +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass
                                                // 0x00416770
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCChromosonePage;   // 0x00416770 ("CChromosonePage" 0x00416760; _GetBaseClass 0x0040e420 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x0040e3b0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040e450

    enum { IDD = 143 };                                // the dialog template (0x8f)
    CChromosonePage();                                 // 0x0040e480 (CScienceSheet's constructor 0x00408220 builds its member)
    virtual ~CChromosonePage();                        // 0x0040ef20 (scalar deleting destructor 0x0040ef00, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040e470
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x0040f2d0 (DDX_Control: 19 statics; DDX_Text: 10 values)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x0040fc00
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x0040fbf0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00410540 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00410530 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x004136e8, entries 0x004136f0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040f4f0 WM_CREATE
    void OnDestroy();                                  // 0x0040f5b0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x00410550 WM_TIMER (ret 4): the sprite's next frame
    void OnPaint();                                    // 0x0040fd40 WM_PAINT (jmp CWnd::Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040fd50 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040fd60 WM_QUERYNEWPALETTE: return TRUE
    void OnPrev();                                     // 0x004107e0 ON_COMMAND(0x47d) (no control 0x47d in dialog 143): empty
    void OnNext();                                     // 0x004107f0 ON_COMMAND(0x478) "Next": the next gene name
    void OnCmdClose();                                 // 0x00410830 ON_COMMAND(0x48a) "Close": m_pSheet->OnClose()

    // called by CScienceSheet (the siblings' names, kept: src/sciencesheet.cpp calls them)
    // CScienceSheet::AddPages 0x004084d0: (this sheet, string 0x18e) WITHOUT the font; RET 8; second page added
    BOOL Setup(CPropSheet* sheet, LPCSTR title);       // 0x0040fd70
    void StopTimer();                                  // 0x0040fd10 (CScienceSheet::OnShutdown 0x00408820, 1st; OnTimer)
    BOOL Reload();                                     // 0x0040fdc0 (CScienceSheet::OnNewSubject 0x004087f0, 2nd; OnInitDialog; result
                                                       // ignored): without a window TRUE; else the subject's data shown

    // helpers (callers in the comments)
    void LoadGeneNames();                              // 0x0040f600 (OnInitDialog): the 13 gene names (strings 0x184..0x18d, "Unused")
    void UpdateBrain();                                // 0x0040f8e0 (Reload): the brain values from m_genes (0x2008 bytes of locals)
    void ShowGene(int nGene);                          // 0x0040fa50 (Reload, OnNext; ret 4): gene nGene's name, count, nucleotides
    void ShowLobe(int nLobe);                          // 0x0040faa0 (Reload; ret 4): m_lobeName / m_lobeNeurons / m_lobeDendrites
    void InitControls();                               // 0x0040fe40 (OnInitDialog): m_controls -> 19 of the statics
    BOOL RunScript(LPCSTR script);                     // 0x0040ff30 (ReadGenes; ret 4): LoadScript(m_geneMacro, script)
    void ReadGenes();                                  // 0x0040ff80 (Reload): "dde: gene,endm" -> m_genes[14]
    BOOL LoadPicture();                                // 0x0040fff0 (OnInitDialog): the palette, m_picture in m_frame, the sprite
    BOOL ReadGender();                                 // 0x004100c0 (Reload): "dde: putv gend" -> m_gender
    BOOL ReadMoniker();                                // 0x00410130 (Reload): "dde: getb monk" -> m_moniker
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x00410280 (LoadPicture; ret 4): <Palette Directory>\palette.dta (Injector's
                                                       // CObjectInjectorDlg::LoadPalette 0x00402230 text, identical masked;
                                                       // Health Kit's CStatePage::LoadPalette has ESI / EDI swapped)
    BOOL LoadSpriteFile();                             // 0x004105e0 (OnInitDialog): "Gene.spr" -> m_spriteData, m_sprite

    static const AFX_MSGMAP messageMap;                // 0x004136e8

    // The main window.
    CPropSheet* m_pSheet;          // +0x08c the owning sheet (Setup; 0 from the constructor)
    // Tab text.
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    // The animation picture (blank, in the game palette).
    CDIBStatic m_picture;          // +0x094 the picture in m_frame (LoadPicture: Create with the palette; its m_pDIB +0xdc is the sprite's
                                   // target)
    // The gene animation (6 frames).
    CPhasedSprite m_sprite;        // +0x0f8 the gene animation (six frames; LoadSpriteFile; OnTimer draws m_spriteFrame)
    // Handle of the macro used for the gene counts.
    LONG m_geneMacro;              // +0x120 the genes' macro (OnCreate: the 2nd InitMacro(1); RunScript / ReadGenes; 0 from the constructor)
    // Handle of the macro used for the sex query.
    LONG m_macro;                  // +0x124 the gender's macro (OnCreate: the 1st InitMacro(1); ReadGender; 0 from the constructor and Setup)
    // Never set: stays NULL.
    CFont* m_pFont;                // +0x128 WM_SETFONT in OnCreate, OnSetFont (0 from the constructor; nothing sets it)
    // Bold-ish 15-pixel font for the heading and the two group boxes.
    CWeightFont m_font;            // +0x12c OnCreate: Create(15, 4, 0, 2, 0x20, NULL); OnInitDialog gives it to three statics
    // Created but never used.
    CWeightFont m_smallFont;       // +0x148 OnInitDialog: Create(14, 4, 0, 2, 0x20, NULL) (never used)
    // Never created or used.
    CWeightFont m_unusedFont;      // +0x164 never created
    int m_unused180;               // +0x180 never used
    int m_unused184;               // +0x184 0x80 from the constructor, never read
    int m_unused188;               // +0x188 0 from the constructor, never read
    // The 14 numbers from "dde: gene": counts of each gene kind ([0] lobe genes,
    // [1]-[5] biochemistry: receptors, emitters, reactions, half-lives, initial
    // concentrations, [6]-[12] creature: stimulus, genus, appearance, pose, gait,
    // instinct, pigment) and [13] the summed strength of the pigment genes.
    int m_genes[14];               // +0x18c the gene counts (ReadGenes; OnInitDialog zeroes them): [0] the brain lobes, [13] the value of 0x46a
    // TRUE if the gene-count script was accepted by the game.
    BOOL m_scriptLoaded;           // +0x1c4 RunScript's result (FALSE without a macro or script)
    // Size of the animation's pixel block.
    DWORD m_spriteSize;            // +0x1c8 the sprite file's pixel block size (LoadSpriteFile)
    // The animation's pixel block.
    BYTE* m_spriteData;            // +0x1cc the sprite's pixel block (LoadSpriteFile; OnDestroy deletes it)
    // Timer id requested (1).
    UINT m_timerId;                // +0x1d0 the timer's id (1 from the constructor; OnInitDialog: SetTimer(m_timerId, 85 ms))
    // Id of the 85 ms animation timer.
    UINT m_timer;                  // +0x1d4 SetTimer's result (OnInitDialog; OnTimer's id; StopTimer / OnDestroy kill it)
    // Next animation frame to show (0-5).
    int m_spriteFrame;             // +0x1d8 the sprite's frame (OnInitDialog: 1; OnTimer: 0..5)
    // The labels and value fields, as an array.
    CStatic* m_controls[19];       // +0x1dc 19 of the statics (InitControls; OnInitDialog sets [0] / [10] / [11]'s font)
    // Display names of the 13 gene kinds (index = position in m_genes).
    CStringArray m_geneNames;      // +0x228 the 13 gene names (LoadGeneNames)
    // Gene kind shown in the "Genetic Breakdown" box.
    int m_geneIndex;               // +0x23c the gene shown (OnInitDialog / Reload: 1; OnNext)
    int m_lobeIndex;               // +0x240 OnInitDialog / Reload: 0 (never read; provisional name)
    // Unused.
    CBitmapButton m_bitmapButton1; // +0x244 never used (constructed / destroyed only)
    // Unused.
    CBitmapButton m_bitmapButton2; // +0x2a4 never used (constructed / destroyed only)
    // TRUE while the animation timer exists.
    BOOL m_timerRunning;           // +0x304 OnInitDialog: TRUE; StopTimer: FALSE (Setup: FALSE)
    // the statics (separate members, in offset order; DoDataExchange's DDX_Control ids; m_controls' index in brackets)
    CStatic m_genderLabel;         // +0x308 control 0x488 "Gender:" [2]
    CStatic m_neuronsLabel;        // +0x348 control 0x46c "Neurons" [14]
    CStatic m_staticUnused1;       // +0x388 no DDX_Control [12]
    CStatic m_lobesLabel;          // +0x3c8 control 0x46f "Lobes" [18]
    CStatic m_dendritesLabel;      // +0x408 control 0x46d "Dendrites" [16]
    CStatic m_dendritesValue;      // +0x448 control 0x471 (m_dendrites) [15]
    CStatic m_lobesValue;          // +0x488 control 0x472 (m_lobes) [17]
    CStatic m_neuronsValue;        // +0x4c8 control 0x470 (m_neurons) [13]
    CStatic m_genderValue;         // +0x508 control 0x483 (m_gender) [1]
    CStatic m_staticUnused2;       // +0x548 no DDX_Control, not in m_controls
    CStatic m_brainGroup;          // +0x588 control 0x479 "Brain Anatomy" (a group box) [11]
    CStatic m_monikerValue;        // +0x5c8 control 0x466 (m_moniker) [4]
    CStatic m_geneticGroup;        // +0x608 control 0x481 "Genetic Breakdown" (a group box) [10]
    CStatic m_fingerprintValue;    // +0x648 control 0x46a (m_fingerprint) [9]
    CStatic m_totalGenesValue;     // +0x688 control 0x484 (m_totalGenes) [7]
    CStatic m_monikerLabel;        // +0x6c8 control 0x465 "Moniker:" [3]
    CStatic m_fingerprintLabel;    // +0x708 control 0x486 "Fingerprint:" [8]
    CStatic m_speciesLabel;        // +0x748 control 0x487 "Species:" [5]
    CStatic m_totalGenesLabel;     // +0x788 control 0x485 "Total Genes :" [6]
    CStatic m_frame;               // +0x7c8 control 0x477 (the picture's parent; not in m_controls)
    CStatic m_heading;             // +0x808 control 0x476 "GENETIC INFORMATION" [0]
    // the dialog data (DoDataExchange's DDX_Text ids; the constructor: "" / 0)
    // The creature's moniker, as 4 letters.
    CString m_moniker;             // +0x848 control 0x466 (ReadMoniker)
    // Nucleotides of the shown gene kind (estimated as 8 per gene).
    int m_nucleotides;             // +0x84c control 0x47c (ShowGene: 8 x the gene's count)
    // "Fingerprint": sum of the pigment genes' amounts (m_genes[13]).
    int m_fingerprint;             // +0x850 control 0x46a (UpdateBrain: m_genes[13]; Reload: 0; provisional name)
    // Not displayed.
    CString m_lobeName;            // +0x854 no DDX (ShowLobe: the gene name nLobe; provisional name)
    // Not displayed.
    int m_lobeNeurons;             // +0x858 no DDX (ShowLobe: 106 x m_lobes; provisional name)
    // Name of the shown gene kind.
    CString m_geneType;            // +0x85c control 0x47a (ShowGene: the gene's name)
    // Not displayed.
    CString m_lobeDendrites;       // +0x860 no DDX (ShowLobe: "%d - %d" of 5 / 7 x m_lobeNeurons; provisional name)
    // "Male" or "Female".
    CString m_gender;              // +0x864 control 0x483 (ReadGender: string 0x181 / 0x182)
    // Number of genes of the shown kind.
    int m_geneCount;               // +0x868 control 0x47b (ShowGene: the gene's count)
    // Estimated dendrite range, "min - max".
    CString m_dendrites;           // +0x86c control 0x471 (UpdateBrain: "%d - %d" of 5 / 7 x m_neurons)
    // "Total genes" (only some kinds are counted, see UpdateBrain).
    int m_totalGenes;              // +0x870 control 0x484 (UpdateBrain adds genes 1..3 and 8..12; Reload: 0)
    // Number of brain lobes (= number of lobe genes).
    int m_lobes;                   // +0x874 control 0x472 (UpdateBrain: m_genes[0])
    // Estimated neuron count (106 per lobe).
    int m_neurons;                 // +0x878 control 0x470 (UpdateBrain: 106 x m_genes[0]; Reload: 0)
    // Unused.
    CStatic m_unusedStatic;        // +0x87c never used (constructed / destroyed only)
};
VALIDATE_SIZE(CChromosonePage, 0x8bc);
VALIDATE_OFFSET(CChromosonePage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CChromosonePage, m_title, 0x90);
VALIDATE_OFFSET(CChromosonePage, m_picture, 0x94);
VALIDATE_OFFSET(CChromosonePage, m_sprite, 0xf8);
VALIDATE_OFFSET(CChromosonePage, m_geneMacro, 0x120);
VALIDATE_OFFSET(CChromosonePage, m_macro, 0x124);
VALIDATE_OFFSET(CChromosonePage, m_pFont, 0x128);
VALIDATE_OFFSET(CChromosonePage, m_font, 0x12c);
VALIDATE_OFFSET(CChromosonePage, m_smallFont, 0x148);
VALIDATE_OFFSET(CChromosonePage, m_unusedFont, 0x164);
VALIDATE_OFFSET(CChromosonePage, m_unused180, 0x180);
VALIDATE_OFFSET(CChromosonePage, m_unused184, 0x184);
VALIDATE_OFFSET(CChromosonePage, m_unused188, 0x188);
VALIDATE_OFFSET(CChromosonePage, m_genes, 0x18c);
VALIDATE_OFFSET(CChromosonePage, m_scriptLoaded, 0x1c4);
VALIDATE_OFFSET(CChromosonePage, m_spriteSize, 0x1c8);
VALIDATE_OFFSET(CChromosonePage, m_spriteData, 0x1cc);
VALIDATE_OFFSET(CChromosonePage, m_timerId, 0x1d0);
VALIDATE_OFFSET(CChromosonePage, m_timer, 0x1d4);
VALIDATE_OFFSET(CChromosonePage, m_spriteFrame, 0x1d8);
VALIDATE_OFFSET(CChromosonePage, m_controls, 0x1dc);
VALIDATE_OFFSET(CChromosonePage, m_geneNames, 0x228);
VALIDATE_OFFSET(CChromosonePage, m_geneIndex, 0x23c);
VALIDATE_OFFSET(CChromosonePage, m_lobeIndex, 0x240);
VALIDATE_OFFSET(CChromosonePage, m_bitmapButton1, 0x244);
VALIDATE_OFFSET(CChromosonePage, m_bitmapButton2, 0x2a4);
VALIDATE_OFFSET(CChromosonePage, m_timerRunning, 0x304);
VALIDATE_OFFSET(CChromosonePage, m_genderLabel, 0x308);
VALIDATE_OFFSET(CChromosonePage, m_staticUnused1, 0x388);
VALIDATE_OFFSET(CChromosonePage, m_genderValue, 0x508);
VALIDATE_OFFSET(CChromosonePage, m_staticUnused2, 0x548);
VALIDATE_OFFSET(CChromosonePage, m_brainGroup, 0x588);
VALIDATE_OFFSET(CChromosonePage, m_geneticGroup, 0x608);
VALIDATE_OFFSET(CChromosonePage, m_frame, 0x7c8);
VALIDATE_OFFSET(CChromosonePage, m_heading, 0x808);
VALIDATE_OFFSET(CChromosonePage, m_moniker, 0x848);
VALIDATE_OFFSET(CChromosonePage, m_nucleotides, 0x84c);
VALIDATE_OFFSET(CChromosonePage, m_fingerprint, 0x850);
VALIDATE_OFFSET(CChromosonePage, m_lobeName, 0x854);
VALIDATE_OFFSET(CChromosonePage, m_lobeNeurons, 0x858);
VALIDATE_OFFSET(CChromosonePage, m_geneType, 0x85c);
VALIDATE_OFFSET(CChromosonePage, m_lobeDendrites, 0x860);
VALIDATE_OFFSET(CChromosonePage, m_gender, 0x864);
VALIDATE_OFFSET(CChromosonePage, m_geneCount, 0x868);
VALIDATE_OFFSET(CChromosonePage, m_dendrites, 0x86c);
VALIDATE_OFFSET(CChromosonePage, m_totalGenes, 0x870);
VALIDATE_OFFSET(CChromosonePage, m_lobes, 0x874);
VALIDATE_OFFSET(CChromosonePage, m_neurons, 0x878);
VALIDATE_OFFSET(CChromosonePage, m_unusedStatic, 0x87c);
