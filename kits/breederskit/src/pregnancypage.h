// ---- Overview (plain English) ----
// CPregnancyPage is a leftover, unfinished tab: the main window builds it but never adds it, so the
// player never sees it. It looks like a developer's test bench for the pregnancy artwork: on opening
// it converts the "Preg_0.bmp".."Preg_9.bmp" pictures into the "Preg1.spr" / "Pregnancy.spr" animation
// files (the latter is what the real Fertility page uses), then animates a baby picture and a gauge by
// sweeping a test level from 0 to 255 and back, with a button to start/stop the sweep. It does send a
// CAOS query to the game (pregnancy chemical 66 and health chemical 59) but never reads the answer.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") pregnancy-monitoring property page CPregnancyPage (reconstruction; members in
// src/pregnancypage.cpp). CSexSheet holds it as m_pregnancyPage (+0x2664: constructed and destroyed only, CSexSheet::AddPages never adds
// it, src/sexsheet.h): dialog template IDD 141 (0x8d) with two static frames (0x457 m_pictureFrame, 0x45a m_gaugeFrame), a push button
// 0x458 (m_toggleButton, BN_CLICKED -> OnToggle) and an int edit 0x459 (m_levelValue, DDX_Text + DDV_MinMaxInt 0..255). OnInitDialog
// loads the "Preg" bitmaps / "Preg1.spr" / "Pregnancy.spr" sprite files (and writes them back), creates a CDIBStatic picture in each frame
// (the pregnancy picture m_picture[0] and the CGauge m_gauge), fills the 256-entry frame table and starts a 100 ms timer; each tick
// (OnTimer -> Tick) asks the sheet for a reply (CPropSheet::RequestReply of the macro set up in OnCreate / RunScript), moves the level
// up / down while m_running (the page's statics 0x00412138 / 0x0041213c hold the directions), redraws the pregnancy frame and the gauge.
// FULL DECLARATION (queues 16 / 17, ticks 16-17 prep 2026-12-06, written from BreedersKit.exe's bytes: archive/match/
// verify_pregnancypage_g16.py -> archive/logs/verify-pregnancypage-bytes-g16.log). Replaces the minimal declaration of the tick 13-14
// prep (sizeof 0xb0c and the constructor / destructor signatures kept: src/sexsheet.h and the locked sexsheet / breederskitapp suites
// include this header).
// IMPLEMENT_DYNCREATE(CPregnancyPage, CPropertyPage) and the message map are written out in src/pregnancypage.cpp.
// Constructor 0x00402350 (EH states 0..0xb): CPropertyPage(0x8d, 0) (MFC40 439), CString m_title, CGauge m_gauge (0x00406d80),
// CDIBStatic m_picture[1] (__ehvec_ctor 0x0040e210, 0x64, 1, 0x00404820 / 0x004048e0), CPhasedSprite m_sprites[1] (__ehvec_ctor, 0x28, 1,
// 0x00407380 / 0x00407430), CRect m_rects[2] (inline CRect() copy 0x00403a20 in a two-pass loop), CWeightFont m_font (0x0040da90),
// CStatic m_pictureFrame / m_gaugeFrame (CWnd() MFC40 509 + vptr 0x0040f2e0), CButton m_toggleButton (CWnd() + vptr 0x0040f220), then
// vptr 0x0040f128 and m_pSheet = m_macro = m_scriptLoaded = m_pFont = m_pBits = m_running = m_levelValue = 0. Every other field is left
// unset (m_bitsSize, m_drawRect, m_drawPos, m_unused5f4, m_unknown618 / 61c, m_frame / m_drawnFrame, m_frameTable, m_level,
// m_gaugeValue, m_nextTimerId, m_timer).
// Destructor 0x004025a0 (empty body): ~CButton (MFC40 542), ~CStatic x2 (701), ~CWeightFont (0x0040db60), __ehvec_dtor 0x0040e0e0 of
// m_sprites (~CPhasedSprite 0x00407430) and m_picture (~CDIBStatic 0x004048e0), ~CGauge (0x00406e10), ~CString m_title, ~CPropertyPage
// (675).
// ORIGINAL BUG (DrawPictures 0x00403530): the loop draws TWO sprites over the one-element m_sprites: the second "sprite" is the object at
// this + 0x5b4 (m_bitsSize, m_pBits, m_rects, ... read as a CPhasedSprite), drawn into m_pictures[1] (the gauge's DIB).
// ORIGINAL BUG (SavePregSprites 0x004031f0 / SaveSpriteFile 0x00403360): a failed CFile::Open is reported, then the store CArchive is
// built on the unopened file anyway (SerializeFrames, Flush, Close).
// ORIGINAL QUIRKs: CreatePictures takes LoadPalette's -1 (registry not opened) as success, and leaks its 0x400-byte palette when a
// picture's Create fails; OnSetFont ignores its argument (m_pFont); LoadSprites ignores every result but LoadSpriteFile's; UpdateValues
// never reads the reply; OnCreate overwrites m_macro with InitMacro's result (0 fails the creation).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "gauge.h"
#include "phasedsprite.h"
#include "weightfont.h"

class CPropSheet;  // src/propsheet.h

// The unused pregnancy test tab (see the overview above).
class CPregnancyPage : public CPropertyPage {  // 0xb0c bytes, vtable 0x0040f128 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                               // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00412120
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPregnancyPage;    // 0x00412120 ("CPregnancyPage" 0x00412110; _GetBaseClass 0x004022f0 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x00402280
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00402320

    enum { IDD = 141 };                                // the dialog template (0x8d)
    CPregnancyPage();                                   // 0x00402350 (CSexSheet's constructor builds its member)
    virtual ~CPregnancyPage();                          // 0x004025a0 (scalar deleting destructor 0x00402580, vtable +0x04; CSexSheet's
                                                        // destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00402340
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x004026d0
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00402820
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00402810 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00403820 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00403810 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x0040f060, entries 0x0040f068)
    // Windows message handlers, including the start/stop button (OnToggle).
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00402740 WM_CREATE
    void OnDestroy();                                  // 0x004027c0 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x00403830 WM_TIMER
    void OnPaint();                                    // 0x004028f0 WM_PAINT (jmp CWnd::Default)
    void OnToggle();                                   // 0x00403850 ON_BN_CLICKED(0x458) (invented name)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00402900 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00402910 WM_QUERYNEWPALETTE

    // helpers (invented names; callers in the comments)
    // Internal helpers: set-up, loading / converting the art, drawing, and the demo value sweep.
    BOOL InitDisplay();                                // 0x00402950 (OnInitDialog): clears the level / frames, DrawPictures, RunScript
    void InitTables();                                 // 0x004029a0 (OnInitDialog): m_pictures / m_frames
    BOOL LoadSettings();                               // 0x004029e0 (OnInitDialog): &m_pSheet->m_registry != NULL
    BOOL SaveSettings();                               // 0x00402a00 (OnDestroy): the same body
    BOOL CreatePictures();                             // 0x00402a20 (OnInitDialog)
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x00402b40 (CreatePictures): "palette.dta" in the registry's palette directory
    BOOL LoadSprites();                                // 0x00402df0 (OnInitDialog)
    BOOL LoadBitmaps();                                // 0x00402e20 (LoadSprites): m_sprites[0].LoadFrames("Preg", 10)
    BOOL LoadPregSprites();                            // 0x00402e40 (LoadSprites): "Preg1.spr"
    BOOL LoadSpriteFile();                             // 0x00402fe0 (LoadSprites): "Pregnancy.spr" into m_pBits
    void SavePregSprites();                            // 0x004031f0 (LoadSprites): "Preg1.spr" written
    void SaveSpriteFile();                             // 0x00403360 (LoadSprites): "Pregnancy.spr" written
    void DrawPictures();                               // 0x00403530 (InitDisplay)
    void Tick();                                       // 0x00403580 (OnTimer)
    void DrawPregnancy();                              // 0x004035a0 (Tick)
    void RedrawPicture(RECT* pRect);                   // 0x00403690 (DrawPregnancy)
    void UpdateGauge();                                // 0x004036b0 (Tick): m_gauge.SetValue(m_gaugeValue)
    BOOL UpdateValues();                               // 0x004036d0 (Tick)
    BOOL RunScript(LPCSTR script);                     // 0x004037c0 (InitDisplay)

    static const AFX_MSGMAP messageMap;                // 0x0040f060 (entries 0x0040f068)

    // ---- Data ----
    CPropSheet* m_pSheet;          // +0x08c the owning sheet (0 from the constructor; no member of the page sets it)
    CString m_title;               // +0x090 (emptied by OnDestroy)
    CGauge m_gauge;                // +0x094 the gauge picture (m_pictures[1])
    CDIBStatic m_picture[1];       // +0x518 the pregnancy picture (m_pictures[0])
    CDIBStatic* m_pictures[2];     // +0x57c InitTables: &m_picture[0], &m_gauge
    CWnd* m_frames[2];             // +0x584 InitTables: &m_pictureFrame, &m_gaugeFrame (the pictures' parents)
    CPhasedSprite m_sprites[1];    // +0x58c the pregnancy sprite (frame 0 / 1: the two whole pictures, 2..: the overlay frames)
    DWORD m_bitsSize;              // +0x5b4 the sprites' bits size (LoadPregSprites sums it; LoadSpriteFile reads it)
    BYTE* m_pBits;                 // +0x5b8 LoadSpriteFile's bits block (freed by OnDestroy)
    CRect m_rects[2];              // +0x5bc the pictures' client rectangles (CreatePictures)
    RECT m_drawRect;               // +0x5dc the overlay rectangle (CreatePictures)
    POINT m_drawPos;               // +0x5ec the overlay position (0x1b, 0x44)
    DWORD m_unused5f4[2];          // +0x5f4 not used by the page's members
    CWeightFont m_font;            // +0x5fc created in OnInitDialog (16, 1, 0, VARIABLE_PITCH, FF_SWISS, NULL)
    int m_unknown618;              // +0x618 only zeroed (InitDisplay)
    int m_unknown61c;              // +0x61c only zeroed (InitDisplay)
    int m_frame;                   // +0x620 the overlay frame wanted (m_frameTable[m_level])
    int m_drawnFrame;              // +0x624 the overlay frame drawn
    BOOL m_running;                // +0x628 toggled by the button
    int m_frameTable[256];         // +0x62c level -> overlay frame (OnInitDialog)
    int m_level;                   // +0xa2c 0..255
    int m_gaugeValue;              // +0xa30 0..255
    LONG m_macro;                  // +0xa34 the sheet's macro (OnCreate: InitMacro)
    BOOL m_scriptLoaded;           // +0xa38 RunScript's result
    CFont* m_pFont;                // +0xa3c WM_SETFONT in OnCreate, OnSetFont (0 from the constructor; nothing sets it)
    UINT m_nextTimerId;            // +0xa40 1 from OnCreate; OnInitDialog's SetTimer uses it and increments it
    UINT m_timer;                  // +0xa44 SetTimer's result (OnTimer, OnDestroy)
    CStatic m_pictureFrame;        // +0xa48 control 0x457 (DDX_Control)
    CStatic m_gaugeFrame;          // +0xa88 control 0x45a (DDX_Control)
    CButton m_toggleButton;        // +0xac8 control 0x458 (DDX_Control)
    int m_levelValue;              // +0xb08 control 0x459 (DDX_Text, DDV_MinMaxInt 0..255; UpdateValues sets it to m_level)
};

// UpdateValues' two direction flags (file statics in the program, data 0x00412138 / 0x0041213c, both initialised TRUE; defined with
// external linkage in pregnancypage.cpp so the behavior test can set and read them)
extern BOOL s_levelRising;  // 0x00412138 m_level counts up (TRUE) or down
extern BOOL s_gaugeRising;  // 0x0041213c m_gaugeValue counts up (TRUE) or down
VALIDATE_SIZE(CPregnancyPage, 0xb0c);
VALIDATE_OFFSET(CPregnancyPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CPregnancyPage, m_title, 0x90);
VALIDATE_OFFSET(CPregnancyPage, m_gauge, 0x94);
VALIDATE_OFFSET(CPregnancyPage, m_picture, 0x518);
VALIDATE_OFFSET(CPregnancyPage, m_pictures, 0x57c);
VALIDATE_OFFSET(CPregnancyPage, m_frames, 0x584);
VALIDATE_OFFSET(CPregnancyPage, m_sprites, 0x58c);
VALIDATE_OFFSET(CPregnancyPage, m_bitsSize, 0x5b4);
VALIDATE_OFFSET(CPregnancyPage, m_pBits, 0x5b8);
VALIDATE_OFFSET(CPregnancyPage, m_rects, 0x5bc);
VALIDATE_OFFSET(CPregnancyPage, m_drawRect, 0x5dc);
VALIDATE_OFFSET(CPregnancyPage, m_drawPos, 0x5ec);
VALIDATE_OFFSET(CPregnancyPage, m_font, 0x5fc);
VALIDATE_OFFSET(CPregnancyPage, m_unknown618, 0x618);
VALIDATE_OFFSET(CPregnancyPage, m_frame, 0x620);
VALIDATE_OFFSET(CPregnancyPage, m_drawnFrame, 0x624);
VALIDATE_OFFSET(CPregnancyPage, m_running, 0x628);
VALIDATE_OFFSET(CPregnancyPage, m_frameTable, 0x62c);
VALIDATE_OFFSET(CPregnancyPage, m_level, 0xa2c);
VALIDATE_OFFSET(CPregnancyPage, m_gaugeValue, 0xa30);
VALIDATE_OFFSET(CPregnancyPage, m_macro, 0xa34);
VALIDATE_OFFSET(CPregnancyPage, m_scriptLoaded, 0xa38);
VALIDATE_OFFSET(CPregnancyPage, m_pFont, 0xa3c);
VALIDATE_OFFSET(CPregnancyPage, m_nextTimerId, 0xa40);
VALIDATE_OFFSET(CPregnancyPage, m_timer, 0xa44);
VALIDATE_OFFSET(CPregnancyPage, m_pictureFrame, 0xa48);
VALIDATE_OFFSET(CPregnancyPage, m_gaugeFrame, 0xa88);
VALIDATE_OFFSET(CPregnancyPage, m_toggleButton, 0xac8);
VALIDATE_OFFSET(CPregnancyPage, m_levelValue, 0xb08);
