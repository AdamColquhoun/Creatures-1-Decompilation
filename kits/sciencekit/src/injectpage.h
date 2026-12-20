// ---- Overview (plain English) ----
// The "Injections" tab: a syringe for giving the norn medicine. The user picks
// one of seven medicines (Energy, Adrenaline, Pain Killer, Cough Medicine,
// Sleeping Pill, Wake-up Pill, Anti-oxidant: chemicals 100-106 in
// allchemicals.str, which the norn's own genetic reactions turn into effects),
// drags a slider to fill the syringe, and presses "Go". The page then sends
// the game "inst,chem <number> <amount>,endm", which adds that amount of the
// chemical to the creature's bloodstream, and plays a little animation of
// the plunger going down and the syringe emptying. The syringe pictures are
// sprites from the game folder, a differently coloured liquid per medicine.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") "Injections" page CInjectPage (reconstruction; members in src/injectpage.cpp; the
// class name is the program's own, from its runtime-class record "CInjectPage" 0x004164d4 / 0x004164e0). CScienceSheet holds it as
// m_injectPage (+0x95a8; CScienceSheet::AddPages 0x004084d0 adds it fifth (last) with Setup, string 0x190 "Injections" / German
// "Injektionen"): dialog template IDD 144 (0x90, "Injector") with the dose slider (control 0x455, msctls_trackbar32, m_slider), the
// chemical combo box (0x456, m_combo, CBN_SELCHANGE -> OnSelChange), the "Go" button (0x457, BN_CLICKED -> OnGo), the picture frame
// (0x474, m_frame) and the close button (ON_COMMAND 0x488). OnCreate gets a macro from the sheet (InitMacro(1)); OnInitDialog sets the
// slider (range 0..255, tic frequency 32, position 255), creates the picture (a CDIBStatic showing "Dose.bmp", game/DOSE.bmp) in the
// frame, builds the 256-entry level table (m_levelTable[i] = i * the liquid rectangle's height / 256), loads the syringe sprites
// ("dosage.spr": a plunger sprite with six frames, m_sprites[0], and a liquid sprite, m_sprites[1]) and draws them, reads the chemical
// from the registry ("Chemical", 0..10), fills the combo box from "injections.str" (seven CArchive CStrings: Energy, Adrenaline, Pain
// Killer, Cough Medicine, Sleeping Pill, Wake-up Pill, Anti-oxidant) and selects it (OnSelChange loads the chemical's coloured sprite
// file: "ydosage.spr", "odosage.spr", ... by a 17-case switch). Dragging the slider (OnVScroll) sets the dose (m_amount = 255 - the
// slider position) and draws the liquid level (SetLevel); "Go" (OnGo) starts a 10 ms timer and sends the macro "inst," + "chem <chemical
// + 100> <amount / 8>," + "endm" (Inject -> LoadInjectScript -> RequestReply); each tick (OnTimer -> Animate) moves the plunger down
// (frames 0..5), empties the syringe 4 levels at a time, moves the plunger back, then resets the slider and kills the timer.
// FULL DECLARATION (queues 17 / 18, queue groups 17-18 prep 2026-12-13, checked against ScienceKit.exe's bytes:
// archive/match/verify_ported_g17_18.py -> archive/logs/verify-ported-g17-18.log). Replaces the minimal declaration of the queue groups
// 12-14 prep (backup archive/backups/injectpage.h.pre-g17prep): sizeof 0xaf8 and the signatures of the constructor, destructor, Setup,
// StopTimer and TogglePause are kept (src/sciencesheet.{h,cpp} and the locked sciencesheet / sciencekitapp suites use them).
// Member names are INVENTED unless marked (the siblings' page names: Setup, StopTimer, TogglePause, LoadSettings, SaveSettings, InitPage,
// OnCmdClose; Health Kit's CScannerPage names LoadSpriteFile; MFC's message-handler names).
// IMPLEMENT_DYNCREATE(CInjectPage, CPropertyPage) and the message map are written out in src/injectpage.cpp.
// Constructor 0x00409c00 (EH states 0..11): CPropertyPage(0x90, 0) (MFC40 439), CString m_title (486), CDIBStatic m_picture (0x0040c440),
// CStringArray m_names (487), __ehvec_ctor 0x004110a0 over m_sprites[2] and m_spareSprites[2] (CPhasedSprite 0x0040d9f0 / ~CPhasedSprite
// 0x0040daa0), m_slider (CWnd() MFC40 509 + vptr 0x004130d0), m_combo (CWnd() + vptr 0x004125d8), m_frame (CWnd() + vptr 0x004121f0),
// then vptr 0x00412fd8 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont, m_timer, m_pBits = 0; the plunger / liquid positions and
// rectangles; m_levelRect). Everything else is left unset by the constructor.
// Destructor 0x00409eb0 (empty body; Breeder's Kit's ~CPregnancyPage text): ~CStatic m_frame (701), ~CComboBox (548), ~CSliderCtrl (696),
// the vector destructor 0x00410f70 over m_spareSprites and m_sprites, ~CStringArray (707), ~CDIBStatic (0x0040c500), ~CString (706),
// ~CPropertyPage (675).
// ORIGINAL QUIRKs: OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; OnInitDialog returns TRUE
// when the picture's Create fails (no level table, sprites, settings or names) and ignores its helpers' results; LoadSettings and
// SaveSettings test &m_pSheet->m_registry (never NULL for a real sheet); LoadInjections ignores CheckPrivileges' result (and stops,
// FALSE, at the first CB_INSERTSTRING that does not answer the item's index); LoadSpriteFile ignores its second
// argument and reports a missing file with "Can not create data file."; m_running is written, never read (TogglePause leaves it);
// m_names, m_spareSprites and +0x548..+0x94b are never used; OnSelChange draws case 1's (odosage.spr) liquid before its plunger;
// InitPage / ApplySelection return TRUE, OnStateChange does nothing; OnVScroll does nothing (not even the base call) while an injection
// runs.
// ORIGINAL BUGs: LoadInjectScript shifts m_amount right by 3 IN PLACE (each Go divides the dose by 8 again); OnVScroll indexes
// m_levelTable with 255 - the slider position unchecked (a position outside 0..255 reads outside the table); OnSelChange deletes the
// sprites' frames without emptying the arrays (a failed LoadSpriteFile leaves dangling frames for the next Draw / OnSelChange) and reads 6
// / 2 frames whatever the arrays' sizes; LoadSpriteFile does not free an older m_pBits; OnTimer's GetSafeHwnd test also covers this ==
// NULL (StopTimer on NULL).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "phasedsprite.h"

class CScienceSheet;  // src/sciencesheet.h

// The Injections tab of the Science Kit.
class CInjectPage : public CPropertyPage {  // 0xaf8 bytes, vtable 0x00412fd8 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                            // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x004164e0
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCInjectPage;       // 0x004164e0 ("CInjectPage" 0x004164d4; _GetBaseClass 0x00409ba0 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x00409b30
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00409bd0

    enum { IDD = 144 };                                // the dialog template (0x90)
    CInjectPage();                                     // 0x00409c00 (CScienceSheet's constructor 0x00408220 builds its member)
    virtual ~CInjectPage();                            // 0x00409eb0 (scalar deleting destructor 0x00409e90, vtable +0x04;
                                                       // CScienceSheet's destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00409bf0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00409fe0 (DDX_Control 0x455 m_slider, 0x456 m_combo, 0x474
                                                       // m_frame)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x0040a100
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x0040a0f0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x0040ac60 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x0040ac50 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x00412ec8, entries 0x00412ed0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040a020 WM_CREATE
    void OnDestroy();                                  // 0x0040a0a0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x0040ac70 WM_TIMER
    void OnPaint();                                    // 0x0040a2f0 WM_PAINT (jmp CWnd::Default)
    void OnSelChange();                                // 0x0040aca0 ON_CBN_SELCHANGE(0x456) (invented name)
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // 0x0040af90 WM_VSCROLL (ret 0xc)
    void OnGo();                                       // 0x0040b000 ON_BN_CLICKED(0x457) (invented name)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040a300 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040a310 WM_QUERYNEWPALETTE (jmp m_picture.OnQueryNewPalette)
    void OnCmdClose();                                 // 0x0040b070 ON_COMMAND(0x488): m_pSheet->OnClose()

    // called by CScienceSheet (the siblings' names, kept: src/sciencesheet.cpp calls them)
    BOOL Setup(CScienceSheet* sheet, LPCSTR title, CFont* font);  // 0x0040a320 (ret 0xc; CScienceSheet::AddPages 0x004084d0: string 0x190)
    void StopTimer();                                  // 0x0040a2c0 (CScienceSheet::OnShutdown 0x00408820, OnTimer)
    void TogglePause();                                // 0x0040a2a0 (CScienceSheet::OnPauseChange 0x00408890)

    // helpers (callers in the comments)
    BOOL LoadSettings();                               // 0x0040a380 (OnInitDialog): m_chemical = the registry's "Chemical" (0..10, else 0)
    BOOL SaveSettings();                               // 0x0040a400 (OnDestroy): "Chemical" = m_chemical
    BOOL InitPage();                                   // 0x0040a450 (OnInitDialog): return TRUE
    BOOL LoadInjections();                             // 0x0040a460 (OnInitDialog): the combo box's seven names from "injections.str"
    BOOL ApplySelection();                             // 0x0040a680 (OnSelChange): return TRUE (InitPage's text)
    BOOL LoadSprites();                                // 0x0040a690 (OnInitDialog): LoadSpriteFile("dosage.spr", TRUE)
    BOOL LoadSpriteFile(LPCSTR fileName, BOOL unused); // 0x0040a6a0 (LoadSprites, OnSelChange; ret 8): m_pBits and the two sprites
    void SetLevel(int level);                          // 0x0040a880 (OnVScroll, Animate, OnSelChange; ret 4): draws the liquid level
    void OnStateChange(BOOL filling);                  // 0x0040a990 (Animate; ret 4): empty
    void Animate();                                    // 0x0040a9a0 (OnTimer): the injection's step
    BOOL LoadInjectScript(int unused);                 // 0x0040aaf0 (Inject; ret 4): 0x1060 bytes of locals (__chkstk)
    BOOL Inject();                                     // 0x0040ac20 (OnGo): LoadInjectScript, RequestReply

    static const AFX_MSGMAP messageMap;                // 0x00412ec8

    // The main window.
    CScienceSheet* m_pSheet;       // +0x08c the owning sheet (Setup; 0 from the constructor)
    // Handle of this page's macro in the game.
    LONG m_macro;                  // +0x090 the sheet's macro (OnCreate: InitMacro(1); 0 from the constructor)
    // TRUE if the last injection script was accepted by the game.
    BOOL m_scriptLoaded;           // +0x094 LoadInjectScript's result (0 from the constructor)
    // Font for the page.
    CFont* m_pFont;                // +0x098 WM_SETFONT in OnCreate, OnSetFont (Setup; 0 from the constructor)
    // Counter used to make timer ids.
    UINT m_nextTimerId;            // +0x09c the last timer id (OnGo: SetTimer(++m_nextTimerId)); never initialised
    // Id of the 10 ms animation timer (0 = none).
    UINT m_timer;                  // +0x0a0 the timer (OnGo; OnTimer's id; StopTimer / Animate / OnDestroy kill it; 0 from the constructor)
    // Animation step: 0 idle, 1 plunger going down, 2 syringe emptying, 3 plunger
    // coming back.
    int m_state;                   // +0x0a4 the injection's stage: 0 idle, 1 plunger down, 2 emptying, 3 plunger back (OnGo, Animate)
    // Which plunger picture (0-5) is shown.
    int m_plungerFrame;            // +0x0a8 the plunger sprite's frame (Animate 0..6; SetLevel: 0 or 5)
    // TRUE while the level is being changed by hand (slider) rather than by the animation.
    BOOL m_dragging;               // +0x0ac TRUE while the level follows the slider / is emptied by OnSelChange (SetLevel resets it)
    // Tab text.
    CString m_title;               // +0x0b0 the tab title (Setup; emptied by OnDestroy)
    // The syringe picture; the sprites are drawn into its pixels.
    CDIBStatic m_picture;          // +0x0b4 the picture ("Dose.bmp"; OnInitDialog: Create; its m_pDIB +0xfc is the sprites' target)
    // Selected medicine: list position 0-6 (the chemical number is this + 100).
    int m_chemical;                // +0x118 the selected chemical (LoadSettings, OnSelChange; LoadInjectScript adds / subtracts 100)
    // Dose chosen with the slider, 0-255 (255 - slider position).
    int m_amount;                  // +0x11c the dose, 255 - the slider position (OnVScroll; LoadInjectScript shifts it right by 3)
    // Height in pixels of the liquid currently drawn.
    int m_level;                   // +0x120 the liquid level drawn (SetLevel)
    // Dose (0-255) -> liquid height in pixels.
    int m_levelTable[256];         // +0x124 the level of each dose (OnInitDialog: i * m_levelRect's height / 256)
    // The area the liquid can fill.
    RECT m_levelRect;              // +0x524 the liquid's full rectangle (the constructor: m_liquidRect down to 0xdf)
    // Unused.
    CStringArray m_names;          // +0x534 never used (constructed / destroyed only)
    // Unused.
    BYTE m_unused548[0x404];       // +0x548 never used
    // Last valid choice in the medicine list (restored if changed during an injection).
    int m_lastSel;                 // +0x94c the combo box's last selection (LoadInjections, OnSelChange)
    // TRUE while the plunger animation runs.
    BOOL m_busy;                   // +0x950 TRUE while the plunger moves (Animate; OnSelChange restores the selection while set)
    // [0] the plunger animation, [1] the liquid picture.
    CPhasedSprite m_sprites[2];    // +0x954 [0] the plunger (six frames), [1] the liquid (LoadSpriteFile; OnSelChange deletes the frames)
    // Unused.
    CPhasedSprite m_spareSprites[2];  // +0x9a4 never used (constructed / destroyed only)
    // Size of the sprites' shared pixel block.
    DWORD m_bitsSize;              // +0x9f4 the sprite file's pixel block size (LoadSpriteFile)
    // The sprites' shared pixel block.
    BYTE* m_pBits;                 // +0x9f8 the sprites' pixel block (LoadSpriteFile; OnSelChange / OnDestroy delete it; 0 from the
                                   // constructor)
    // Where the plunger sprite is drawn.
    POINT m_plungerPos;            // +0x9fc the plunger sprite's position (0x50, 0xbe)
    // The plunger's area in the picture (for redrawing).
    RECT m_plungerRect;            // +0xa04 the plunger's rectangle in the picture (0x50, 0xbe, 0x6d, 0xf1)
    // Where the liquid sprite is drawn.
    POINT m_liquidPos;             // +0xa14 the liquid sprite's position (0x23, 0xa)
    // The liquid's area in the picture.
    RECT m_liquidRect;             // +0xa1c the liquid's rectangle (0x23, 0xa, 0x69, 0xdf)
    // TRUE while the kit is paused: "Go" does nothing.
    BOOL m_paused;                 // +0xa2c the sheet's pause state (OnInitDialog: IsSheetPaused; TogglePause); OnGo does nothing while set
    BOOL m_running;                // +0xa30 !m_paused (OnInitDialog only; never read)
    // TRUE while the animation timer exists.
    BOOL m_timerRunning;           // +0xa34 OnGo: TRUE; StopTimer: FALSE (Setup: FALSE)
    // The dose slider.
    CSliderCtrl m_slider;          // +0xa38 control 0x455 (the dose)
    // The medicine list.
    CComboBox m_combo;             // +0xa78 control 0x456 (the chemical)
    // Placeholder control the picture is created in.
    CStatic m_frame;               // +0xab8 control 0x474 (the picture's parent)
};
VALIDATE_SIZE(CInjectPage, 0xaf8);
VALIDATE_OFFSET(CInjectPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CInjectPage, m_macro, 0x90);
VALIDATE_OFFSET(CInjectPage, m_scriptLoaded, 0x94);
VALIDATE_OFFSET(CInjectPage, m_pFont, 0x98);
VALIDATE_OFFSET(CInjectPage, m_nextTimerId, 0x9c);
VALIDATE_OFFSET(CInjectPage, m_timer, 0xa0);
VALIDATE_OFFSET(CInjectPage, m_state, 0xa4);
VALIDATE_OFFSET(CInjectPage, m_plungerFrame, 0xa8);
VALIDATE_OFFSET(CInjectPage, m_dragging, 0xac);
VALIDATE_OFFSET(CInjectPage, m_title, 0xb0);
VALIDATE_OFFSET(CInjectPage, m_picture, 0xb4);
VALIDATE_OFFSET(CInjectPage, m_chemical, 0x118);
VALIDATE_OFFSET(CInjectPage, m_amount, 0x11c);
VALIDATE_OFFSET(CInjectPage, m_level, 0x120);
VALIDATE_OFFSET(CInjectPage, m_levelTable, 0x124);
VALIDATE_OFFSET(CInjectPage, m_levelRect, 0x524);
VALIDATE_OFFSET(CInjectPage, m_names, 0x534);
VALIDATE_OFFSET(CInjectPage, m_unused548, 0x548);
VALIDATE_OFFSET(CInjectPage, m_lastSel, 0x94c);
VALIDATE_OFFSET(CInjectPage, m_busy, 0x950);
VALIDATE_OFFSET(CInjectPage, m_sprites, 0x954);
VALIDATE_OFFSET(CInjectPage, m_spareSprites, 0x9a4);
VALIDATE_OFFSET(CInjectPage, m_bitsSize, 0x9f4);
VALIDATE_OFFSET(CInjectPage, m_pBits, 0x9f8);
VALIDATE_OFFSET(CInjectPage, m_plungerPos, 0x9fc);
VALIDATE_OFFSET(CInjectPage, m_plungerRect, 0xa04);
VALIDATE_OFFSET(CInjectPage, m_liquidPos, 0xa14);
VALIDATE_OFFSET(CInjectPage, m_liquidRect, 0xa1c);
VALIDATE_OFFSET(CInjectPage, m_paused, 0xa2c);
VALIDATE_OFFSET(CInjectPage, m_running, 0xa30);
VALIDATE_OFFSET(CInjectPage, m_timerRunning, 0xa34);
VALIDATE_OFFSET(CInjectPage, m_slider, 0xa38);
VALIDATE_OFFSET(CInjectPage, m_combo, 0xa78);
VALIDATE_OFFSET(CInjectPage, m_frame, 0xab8);
