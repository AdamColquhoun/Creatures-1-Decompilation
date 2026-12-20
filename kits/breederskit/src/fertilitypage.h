// ---- Overview (plain English) ----
// The Fertility page: the main tab of Breeder's Kit. Once a second it asks the game for five chemical
// levels in the selected norn's bloodstream (CAOS "dde: putv chem <n>", one per chemical) and shows them as:
//   - a scrolling graph (a sex-hormone level, as far as can be told; for a pregnant female the graph
//     switches to another chemical and its label changes);
//   - three vertical bars with sliding markers (one of them a combined "fertility" estimate);
//   - a picture: a male symbol for males, and for a pregnant female a growing-baby animation whose
//     frame follows the pregnancy chemical (chemical 66, as in the game's own status line).
// It also shows a male/female icon, and notices when the player selects another creature.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") fertility property page CFertilityPage (reconstruction; members in
// src/fertilitypage.cpp). CSexSheet holds it as m_fertilityPage (+0x240; CSexSheet::AddPages adds it with Setup, string 0x70): dialog
// template IDD 138 (0x8a) with nine static frames / labels and the sex icon (DDX_Control 0x454 / 0x456 / 0x455 / 0x453 / 0x457 / 0x3fb /
// 0x3fc / 0x3fd / 0x439 / 0x447). OnInitDialog loads "Male.bmp" (m_maleSprite), "Fertility.spr" (four bar / graph sprites) and
// "Pregnancy.spr" (the pregnancy sprite), creates a CDIBStatic picture in each frame, builds the five 256-entry scale tables and the frame
// table and starts a 1000 ms timer; each tick (OnTimer -> Tick) asks the sheet for a reply (CPropSheet::RequestReply of the macro set up
// in OnCreate / RunScript: "putv chem" of five chemicals), parses five numbers (ParseNumber 0x0040c230), scrolls the graph and moves the
// three bar markers; a female shows the pregnancy picture.
// FULL DECLARATION (queues 18 / 19 / 20, ticks 18-20 prep 2026-12-06, written from BreedersKit.exe's bytes: archive/match/
// verify_fertilitypage_g18.py -> archive/logs/verify-fertilitypage-bytes-g18.log). Replaces the minimal declaration of the tick 13-14
// prep: sizeof 0x2424, m_initialized at +0x21a0 and the signatures of the constructor, destructor, Setup, StopTimer, Refresh and
// TogglePause are kept (src/sexsheet.{h,cpp} and the locked sexsheet / breederskitapp suites use them). Names kept from tick 13 although
// the bytes give their meaning: Refresh 0x0040a670 is `jmp DrawPregnancy` (CSexSheet::OnEventData's only page call); StopTimer kills
// both timer ids; TogglePause flips m_paused and sets m_running to its negation.
// IMPLEMENT_DYNCREATE(CFertilityPage, CPropertyPage) and the message map are written out in src/fertilitypage.cpp.
// Constructor 0x004085c0 (EH states 0..0x1c): CPropertyPage(0x8a, 0) (MFC40 439), CString m_title, CGauge m_gauge (0x00406d80),
// CDIBStatic m_picture[4] and m_pregPicture[1] (__ehvec_ctor 0x0040e210, 0x64, 0x00404820 / 0x004048e0), CPhasedSprite m_sprites[5] and
// m_pregSprites[1] (__ehvec_ctor, 0x28, 0x00407380 / 0x00407430), CRect m_pregRects[3] / m_rects[4] (inline CRect() 0x00403a20 loops),
// CWeightFont m_font (0x0040da90), CSprite m_maleSprite (0x0040bac0), ten CStatic (CWnd() MFC40 509 + vptr 0x0040f2e0), then vptr
// 0x0040fc40 and m_pSheet = m_macro = m_scriptLoaded = m_pFont = m_pBits = m_pPregBits = m_pregnant = 0, m_female = 1. Every other
// field is left unset (the tables, the values, the timer ids, m_timerOn, m_paused, m_running, m_initialized, ...).
// Destructor 0x00408a70 (empty body): the ten ~CStatic (701) in reverse, ~CSprite (0x0040bb50), ~CWeightFont (0x0040db60), __ehvec_dtor
// 0x0040e0e0 of m_pregSprites / m_sprites (~CPhasedSprite 0x00407430) and m_pregPicture / m_picture (~CDIBStatic 0x004048e0), ~CGauge
// (0x00406e10), ~CString m_title, ~CPropertyPage (675).
// ORIGINAL BUG (UpdateValues 0x0040a680): the five numbers are parsed past the end of a short reply (each step skips len + 1 chars) and
// used as unchecked indexes into the 256-entry tables (m_tables[k][value]; a value >= 256 reads the next table / field).
// ORIGINAL QUIRKs: m_gauge is never created (m_pictures[1] points at it; CreatePictures creates m_picture[0..3] and m_pictures[0]);
// OnQueryNewPalette invalidates m_picture[0..2] only; CreatePictures leaks its palette block when a picture's Create fails; LoadSprites
// ignores both results; LoadSpriteFiles reads "Pregnancy.spr" through the archive built on "Fertility.spr" (after Flush / Close /
// Open); StopTimer also kills m_nextTimerId; OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's
// result; m_extraLevel / m_sprites[4] / m_pregRects[1..2] / m_unused714 are never read.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "gauge.h"
#include "phasedsprite.h"
#include "weightfont.h"
#include "sprite.h"

class CSexSheet;  // src/sexsheet.h

// The fertility / pregnancy monitor tab. Pictures are drawn into off-screen bitmaps (CDIBStatic) with
// sprites from "Fertility.spr" / "Pregnancy.spr", then blitted to the screen in small pieces.
class CFertilityPage : public CPropertyPage {  // 0x2424 bytes, vtable 0x0040fc40 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                               // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00412548
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCFertilityPage;    // 0x00412548 ("CFertilityPage"; _GetBaseClass 0x00408560 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x004084f0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00408590

    enum { IDD = 138 };                                // the dialog template (0x8a)
    CFertilityPage();                                   // 0x004085c0 (CSexSheet's constructor builds its member)
    virtual ~CFertilityPage();                          // 0x00408a70 (scalar deleting destructor 0x00408a50, vtable +0x04; CSexSheet's
                                                        // destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004085b0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00408c90
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00408e50 (sets m_initialized)
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00408e40 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x0040a830 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x0040a820 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x0040fb78)
    // Windows message handlers.
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00408d60 WM_CREATE
    void OnDestroy();                                  // 0x00408de0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x0040a8b0 WM_TIMER
    void OnPaint();                                    // 0x00409060 WM_PAINT
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00409080 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00409090 WM_QUERYNEWPALETTE
    void OnCmdClose();                                 // 0x0040a920 ON_COMMAND(0x463): m_pSheet->OnClose()

    // called by CSexSheet (names invented in tick 13, kept: src/sexsheet.cpp calls them)
    // Called by the main window: prepare before adding, stop the timer, redraw the baby picture, pause.
    BOOL Setup(CSexSheet* sheet, LPCSTR title, CFont* font);  // 0x004090e0 (ret 0xc; CSexSheet::AddPages: string 0x70)
    void StopTimer();                                   // 0x0040a840 (CSexSheet::OnShutdown; OnDestroy)
    void Refresh();                                     // 0x0040a670 (CSexSheet::OnEventData): jmp DrawPregnancy
    void TogglePause();                                 // 0x0040a890 (CSexSheet::OnPauseChange)

    // helpers (invented names; callers in the comments)
    // Internal helpers: (re)starting the display for the current creature, loading the art, drawing
    // each part, and reading the chemical values from the game.
    BOOL InitDisplay();                                // 0x00409140 (OnInitDialog, Reload): resets the values, sex labels / icon, RunScript
    BOOL QueryGender(int* pSex);                       // 0x00409440 (InitDisplay): "dde: putv gend", reply digit - '0'
    void InitTables();                                 // 0x004094b0 (OnInitDialog): m_pictures / m_frames / m_labels
    BOOL Reload();                                     // 0x00409540 (OnTimer after a subject change)
    BOOL LoadSettings();                               // 0x00409570 (OnInitDialog): &m_pSheet->m_registry != NULL
    BOOL SaveSettings();                               // 0x00409590 (OnDestroy): the same body
    BOOL CreatePictures();                             // 0x004095b0 (OnInitDialog)
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x00409850 (CreatePictures): = CPregnancyPage::LoadPalette
    BOOL LoadSprites();                                // 0x00409b00 (OnInitDialog)
    BOOL LoadBitmaps();                                // 0x00409b20 (LoadSprites): m_maleSprite.Load("Male.bmp")
    BOOL LoadSpriteFiles();                            // 0x00409b40 (LoadSprites): "Fertility.spr", "Pregnancy.spr"
    void DrawPictures();                               // 0x00409e80 (InitDisplay)
    void Tick();                                       // 0x00409f20 (OnTimer, Reload)
    void DrawPregnancy();                              // 0x00409f70 (Tick, Refresh)
    void RedrawPregnancy(RECT* pRect);                 // 0x0040a070 (DrawPregnancy): m_pictures[0]->Draw
    void DrawBar3();                                   // 0x0040a090 (Tick)
    void RedrawBar3(RECT* pRect);                      // 0x0040a1d0 (DrawBar3): m_picture[3].Draw
    void DrawGraph();                                  // 0x0040a1f0 (Tick)
    void RedrawGraph(RECT* pRect);                     // 0x0040a390 (DrawGraph): m_picture[0].Draw
    void DrawBar1();                                   // 0x0040a3b0 (Tick)
    void RedrawBar1(RECT* pRect);                      // 0x0040a4f0 (DrawBar1): m_picture[1].Draw
    void DrawBar2();                                   // 0x0040a510 (Tick)
    void RedrawBar2(RECT* pRect);                      // 0x0040a650 (DrawBar2): m_picture[2].Draw
    BOOL UpdateValues();                               // 0x0040a680 (Tick, Reload)
    BOOL RunScript(LPCSTR script);                     // 0x0040a7d0 (InitDisplay)

    static const AFX_MSGMAP messageMap;                // 0x0040fb78

    // ---- Data ----
    CSexSheet* m_pSheet;           // +0x08c the owning sheet (Setup; 0 from the constructor)
    CString m_title;               // +0x090 the tab title (Setup; emptied by OnDestroy)
    CGauge m_gauge;                // +0x094 never created (m_pictures[1] points at it; nothing reads m_pictures[1])
    CDIBStatic m_picture[4];       // +0x518 the graph (0) and the three bars (1..3)
    CDIBStatic m_pregPicture[1];   // +0x6a8 the pregnancy / sex picture (m_pictures[0])
    CDIBStatic* m_pictures[2];     // +0x70c InitTables: &m_pregPicture[0], &m_gauge
    DWORD m_unused714;             // +0x714 not used by the page's members
    CWnd* m_frames[5];             // +0x718 InitTables: &m_graphFrame, &m_bar1Frame, &m_bar2Frame, &m_bar3Frame, &m_pregFrame
    CPhasedSprite m_sprites[5];    // +0x72c the graph (0) and bar (1..3) sprites from "Fertility.spr" ([4] never used)
    CPhasedSprite m_pregSprites[1];  // +0x7f4 the pregnancy sprite from "Pregnancy.spr"
    DWORD m_bitsSize;              // +0x81c the sprite file's bits size (LoadSpriteFiles, both files)
    BYTE* m_pBits;                 // +0x820 "Fertility.spr"'s bits block (freed by OnDestroy)
    BYTE* m_pPregBits;             // +0x824 "Pregnancy.spr"'s bits block (freed by OnDestroy)
    CRect m_pregRects[3];          // +0x828 [0]: the pregnancy picture's client rectangle (CreatePictures); [1] / [2] never used
    RECT m_drawRect;               // +0x858 the pregnancy overlay rectangle (CreatePictures)
    POINT m_drawPos;               // +0x868 the overlay position (0x1b, 0x44)
    int m_extraLevel;              // +0x870 m_tables[3][m_values[3]] (UpdateValues); never read
    int m_unknown874;              // +0x874 only zeroed (OnInitDialog)
    int m_maxBar3;                 // +0x878 the highest bar 3 seen (1 from InitDisplay); a rise marks the creature pregnant
    int m_frame;                   // +0x87c the pregnancy frame wanted (m_frameTable[m_bar3])
    int m_drawnFrame;              // +0x880 the pregnancy frame drawn
    BOOL m_pregnant;               // +0x884 (UpdateValues; cleared by the constructor and for a male)
    int m_frameTable[256];         // +0x888 bar 3 -> pregnancy frame (OnInitDialog)
    int m_values[5];               // +0xc88 the five numbers of the reply
    int m_scale;                   // +0xc9c bar 2's height (m_rects[2])
    int m_graphX;                  // +0xca0 the graph's next column
    CRect m_rects[4];              // +0xca4 the graph's client rectangle (0) and the bars' marker tracks (1..3)
    RECT m_marker2;                // +0xce4 bar 2's marker size (frame 2 of m_sprites[2])
    RECT m_marker1;                // +0xcf4 bar 1's marker size
    RECT m_marker3;                // +0xd04 bar 3's marker size
    CStatic* m_labels[4];          // +0xd14 InitTables: &m_label0, &m_label1, &m_label2, &m_label3
    CWeightFont m_font;            // +0xd24 created in OnInitDialog (14, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL)
    int m_bar1;                    // +0xd40 bar 1's marker height wanted
    int m_drawnBar1;               // +0xd44 drawn
    int m_drawnBar3;               // +0xd48 bar 3 drawn
    int m_graphValue;              // +0xd4c the graph column's height
    int m_pregGraphValue;          // +0xd50 the graph height of a pregnant female (m_tables[4][m_values[4]])
    int m_bar2;                    // +0xd54 bar 2 wanted
    int m_drawnBar2;               // +0xd58 drawn
    int m_bar3;                    // +0xd5c bar 3 wanted
    int m_tables[5][256];          // +0xd60 value -> height scale tables (OnInitDialog)
    LONG m_macro;                  // +0x2160 the sheet's macro (OnCreate: InitMacro)
    BOOL m_scriptLoaded;           // +0x2164 RunScript's result
    CSprite m_maleSprite;          // +0x2168 "Male.bmp"
    BOOL m_timerOn;                // +0x2180 set by OnInitDialog, cleared by Setup / StopTimer
    int m_unknown2184;             // +0x2184 only zeroed (DrawPregnancy)
    CFont* m_pFont;                // +0x2188 WM_SETFONT in OnCreate, OnSetFont (Setup)
    UINT m_nextTimerId;            // +0x218c 1 from OnCreate; OnInitDialog's SetTimer uses it and increments it
    UINT m_timer;                  // +0x2190 SetTimer's result (OnTimer, StopTimer)
    BOOL m_female;                 // +0x2194 the gender reply was 2 (TRUE from the constructor)
    BOOL m_paused;                 // +0x2198 the sheet's pause state (OnInitDialog: IsPaused; TogglePause)
    BOOL m_running;                // +0x219c !m_paused after TogglePause (never read)
    BOOL m_initialized;            // +0x21a0 set by OnInitDialog (0x00408e5e), cleared by Setup (0x0040912f); CSexSheet::OnEvent2
                                   //         0x0040b060 reads it (sheet +0x23e0)
    CStatic m_bar3Frame;           // +0x21a4 control 0x439
    CStatic m_label1;              // +0x21e4 control 0x454
    CStatic m_label3;              // +0x2224 control 0x456
    CStatic m_label0;              // +0x2264 control 0x455
    CStatic m_label2;              // +0x22a4 control 0x453
    CStatic m_pregFrame;           // +0x22e4 control 0x457
    CStatic m_graphFrame;          // +0x2324 control 0x3fb
    CStatic m_bar1Frame;           // +0x2364 control 0x3fc
    CStatic m_bar2Frame;           // +0x23a4 control 0x3fd
    CStatic m_sexIcon;             // +0x23e4 control 0x447 (STM_SETICON)
};
VALIDATE_SIZE(CFertilityPage, 0x2424);
VALIDATE_OFFSET(CFertilityPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CFertilityPage, m_title, 0x90);
VALIDATE_OFFSET(CFertilityPage, m_gauge, 0x94);
VALIDATE_OFFSET(CFertilityPage, m_picture, 0x518);
VALIDATE_OFFSET(CFertilityPage, m_pregPicture, 0x6a8);
VALIDATE_OFFSET(CFertilityPage, m_pictures, 0x70c);
VALIDATE_OFFSET(CFertilityPage, m_unused714, 0x714);
VALIDATE_OFFSET(CFertilityPage, m_frames, 0x718);
VALIDATE_OFFSET(CFertilityPage, m_sprites, 0x72c);
VALIDATE_OFFSET(CFertilityPage, m_pregSprites, 0x7f4);
VALIDATE_OFFSET(CFertilityPage, m_bitsSize, 0x81c);
VALIDATE_OFFSET(CFertilityPage, m_pBits, 0x820);
VALIDATE_OFFSET(CFertilityPage, m_pPregBits, 0x824);
VALIDATE_OFFSET(CFertilityPage, m_pregRects, 0x828);
VALIDATE_OFFSET(CFertilityPage, m_drawRect, 0x858);
VALIDATE_OFFSET(CFertilityPage, m_drawPos, 0x868);
VALIDATE_OFFSET(CFertilityPage, m_extraLevel, 0x870);
VALIDATE_OFFSET(CFertilityPage, m_unknown874, 0x874);
VALIDATE_OFFSET(CFertilityPage, m_maxBar3, 0x878);
VALIDATE_OFFSET(CFertilityPage, m_frame, 0x87c);
VALIDATE_OFFSET(CFertilityPage, m_drawnFrame, 0x880);
VALIDATE_OFFSET(CFertilityPage, m_pregnant, 0x884);
VALIDATE_OFFSET(CFertilityPage, m_frameTable, 0x888);
VALIDATE_OFFSET(CFertilityPage, m_values, 0xc88);
VALIDATE_OFFSET(CFertilityPage, m_scale, 0xc9c);
VALIDATE_OFFSET(CFertilityPage, m_graphX, 0xca0);
VALIDATE_OFFSET(CFertilityPage, m_rects, 0xca4);
VALIDATE_OFFSET(CFertilityPage, m_marker2, 0xce4);
VALIDATE_OFFSET(CFertilityPage, m_marker1, 0xcf4);
VALIDATE_OFFSET(CFertilityPage, m_marker3, 0xd04);
VALIDATE_OFFSET(CFertilityPage, m_labels, 0xd14);
VALIDATE_OFFSET(CFertilityPage, m_font, 0xd24);
VALIDATE_OFFSET(CFertilityPage, m_bar1, 0xd40);
VALIDATE_OFFSET(CFertilityPage, m_drawnBar1, 0xd44);
VALIDATE_OFFSET(CFertilityPage, m_drawnBar3, 0xd48);
VALIDATE_OFFSET(CFertilityPage, m_graphValue, 0xd4c);
VALIDATE_OFFSET(CFertilityPage, m_pregGraphValue, 0xd50);
VALIDATE_OFFSET(CFertilityPage, m_bar2, 0xd54);
VALIDATE_OFFSET(CFertilityPage, m_drawnBar2, 0xd58);
VALIDATE_OFFSET(CFertilityPage, m_bar3, 0xd5c);
VALIDATE_OFFSET(CFertilityPage, m_tables, 0xd60);
VALIDATE_OFFSET(CFertilityPage, m_macro, 0x2160);
VALIDATE_OFFSET(CFertilityPage, m_scriptLoaded, 0x2164);
VALIDATE_OFFSET(CFertilityPage, m_maleSprite, 0x2168);
VALIDATE_OFFSET(CFertilityPage, m_timerOn, 0x2180);
VALIDATE_OFFSET(CFertilityPage, m_unknown2184, 0x2184);
VALIDATE_OFFSET(CFertilityPage, m_pFont, 0x2188);
VALIDATE_OFFSET(CFertilityPage, m_nextTimerId, 0x218c);
VALIDATE_OFFSET(CFertilityPage, m_timer, 0x2190);
VALIDATE_OFFSET(CFertilityPage, m_female, 0x2194);
VALIDATE_OFFSET(CFertilityPage, m_paused, 0x2198);
VALIDATE_OFFSET(CFertilityPage, m_running, 0x219c);
VALIDATE_OFFSET(CFertilityPage, m_initialized, 0x21a0);
VALIDATE_OFFSET(CFertilityPage, m_bar3Frame, 0x21a4);
VALIDATE_OFFSET(CFertilityPage, m_label1, 0x21e4);
VALIDATE_OFFSET(CFertilityPage, m_label3, 0x2224);
VALIDATE_OFFSET(CFertilityPage, m_label0, 0x2264);
VALIDATE_OFFSET(CFertilityPage, m_label2, 0x22a4);
VALIDATE_OFFSET(CFertilityPage, m_pregFrame, 0x22e4);
VALIDATE_OFFSET(CFertilityPage, m_graphFrame, 0x2324);
VALIDATE_OFFSET(CFertilityPage, m_bar1Frame, 0x2364);
VALIDATE_OFFSET(CFertilityPage, m_bar2Frame, 0x23a4);
VALIDATE_OFFSET(CFertilityPage, m_sexIcon, 0x23e4);
