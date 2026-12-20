// ---- Overview (plain English) ----
// Declares the score tab of the Score Kit window (CScorePage). It reads Creatures' five score counters
// through OLE (a CAOS "dde: putv scor n" script per counter) and draws them as digit boards, a combined
// total, the game clock and a bar graph. See scorepage.cpp for the details.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) score page of the property sheet (reconstruction; members in src/scorepage.cpp; tick 12).
// CScorePage is the second page of the main window CScoreSheet (its member m_scorePage +0x240; CScoreSheet::AddScorePage calls Setup and
// adds it once the OLE link to Creatures.exe is open). Dialog template 0x8a with 13 static controls and a scroll bar (DDX_Control). On
// WM_INITDIALOG it builds its pictures (CDIBStatic): a 700-pixel wide graph (blank, in the colours of the game's palette.dta, scrolled
// by the scroll bar), four score boards (Scorebgd.bmp) and two total / clock boards (Brdscore.bmp); it loads three sprite files
// (Score.spr: the graph bars, AllNumbers.spr: the digits, Time.spr: the blinking clock indicator) and starts a one-second timer. Every
// 50 ticks (and on CScoreSheet::OnEventData -> Refresh) UpdateScores asks the game through the sheet's macro ("dde: putv scor 0..4",
// "dde: putv hour", "dde: putv mins") and draws the numbers and the bars; each tick blinks the indicator. No Hatchery counterpart.
// 0x9a8 bytes, vtable 0x0040ab40 (61 slots), CRuntimeClass 0x0040c4b0 (schema 0xffff, CreateObject 0x004072d0).
// IMPLEMENT_DYNCREATE(CScorePage, CPropertyPage) and the message map are written out in src/scorepage.cpp.
// Names: StopTimer / TogglePause / Setup / Refresh are the tick 11 provisional names (CScoreSheet's calls); the other non-MFC member
// names and the data member names are invented from what the bodies do.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "phasedsprite.h"
#include "weightfont.h"

class CPropSheet;  // src/propsheet.h

// The score tab: a property page with seven bitmap pictures and the sprites drawn into them.
class CScorePage : public CPropertyPage {  // 0x9a8 bytes, vtable 0x0040ab40 (61 slots), CRuntimeClass 0x0040c4b0 (schema 0xffff,
                                           // CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCScorePage;        // 0x0040c4b0 (its _GetBaseClass, 0x00407340, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x004072d0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00407370

    enum { IDD = 0x8a };                               // the dialog template
    CScorePage();                                      // 0x004073a0 (CScoreSheet's constructor builds its member)
    virtual ~CScorePage();                             // 0x00407980 (scalar deleting destructor 0x00407960, vtable +0x04; then the
                                                       // members' destructors in reverse order and ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00407390
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00407c70
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00407f10
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00407e80 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00409290
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00409280

    // called by CScoreSheet (tick 11 provisional names)
    void StopTimer();                                  // 0x00407fe0 (CScoreSheet::OnShutdown)
    void TogglePause();                                // 0x00408010 (CScoreSheet::OnPauseChange)
    BOOL Setup(CPropSheet* sheet, LPCSTR title, CFont* font);  // 0x00408060 (CScoreSheet::AddScorePage)
    BOOL Refresh();                                    // 0x00408110 (CScoreSheet::OnEventData)

    // helpers (invented names)
    void MapLabels();                                  // 0x004080c0 m_labels[] = six of the static controls (not read anywhere)
    void DrawBlink();                                  // 0x00408130 the clock's indicator sprite, phase m_blink
    BOOL LoadSettings();                               // 0x00408180 TRUE unless &m_pSheet->m_registry is NULL (nothing is read)
    BOOL SaveSettings();                               // 0x004081a0 the same (OnDestroy's call)
    BOOL CreatePictures();                             // 0x004081c0 the seven pictures (OnInitDialog)
    BOOL UpdateScores();                               // 0x004084e0 asks the game for the numbers and draws them
    void DrawTime();                                   // 0x00408980 hours (5 digits) and minutes (2 digits) on the clock
    int GetCombinedScore();                            // 0x00408a60 m_scores[1] * 256 + m_scores[4], at most 99999
    void InitScrollBar();                              // 0x00408a80 scroll range 0..the graph's width, position 0
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x00408ae0 palette.dta (registry "Palette Directory") into 256 RGBQUADs
    BOOL LoadSprites();                                // 0x00408d90 LoadScoreSprite, then LoadDigitSprites (its result)
    BOOL LoadDigitSprites();                           // 0x00408db0 AllNumbers.spr -> m_digits, Time.spr -> m_blinkSprite
    BOOL LoadScoreSprite();                            // 0x004090c0 Score.spr -> m_bars
    BOOL RunScript(LPCSTR script);                     // 0x00409230 m_pSheet->LoadScript(m_macro, script) -> m_scriptLoaded
    static int __cdecl ParseNumber(const char* s, int* length);  // 0x00404870 (emitted after the CPhasedSprite span) the leading
                                                       // decimal digits of s; *length = their count

    // message handlers (message map 0x0040aa60, entries 0x0040aa68)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00407d80 WM_CREATE
    void OnTimer(UINT nIDEvent);                       // 0x00407e90 WM_TIMER
    void OnDestroy();                                  // 0x00407e10 WM_DESTROY
    void OnPaint();                                    // 0x00408030 WM_PAINT
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00408040 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00408050 WM_QUERYNEWPALETTE
    void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // 0x004092a0 WM_HSCROLL (scrolls the graph)
    void OnCmdClose();                                 // 0x004093a0 ON_COMMAND(0x469) (invented name): the sheet's OnClose

    static const AFX_MSGMAP messageMap;                // 0x0040aa60 (entries 0x0040aa68)

    CPropSheet* m_pSheet;          // +0x08c the owning sheet (Setup); OnCreate fails without it
    CString m_title;               // +0x090 the tab title (m_psp.pszTitle)
    CDIBStatic m_graph;            // +0x094 the graph: blank 700-pixel DIB in the game's colours, in m_graphFrame (scrolled)
    CDIBStatic m_score0;           // +0x0f8 Scorebgd.bmp in m_score0Frame: m_scores[0]
    CDIBStatic m_total;            // +0x15c Brdscore.bmp in m_totalFrame: GetCombinedScore()
    CDIBStatic m_clock;            // +0x1c0 Brdscore.bmp in m_clockFrame: hours / minutes and the blinking indicator
    CDIBStatic m_score1;           // +0x224 Scorebgd.bmp in m_score1Frame: m_scores[1]
    CDIBStatic m_score2;           // +0x288 Scorebgd.bmp in m_score2Frame: m_scores[2]
    CDIBStatic m_score3;           // +0x2ec Scorebgd.bmp in m_score3Frame: m_scores[3]
    CDIBStatic m_unused350[4];     // +0x350 constructed / destroyed only (__ehvec_ctor / __ehvec_dtor)
    CPhasedSprite m_bars;          // +0x4e0 Score.spr: one frame per graph row
    CPhasedSprite m_blinkSprite;   // +0x508 Time.spr: the clock's indicator (frame m_blink)
    CPhasedSprite m_unused530;     // +0x530 constructed / destroyed only
    // m_scores: [0] eggs hatched, [1] eggs laid, [2] creatures died, [3] creatures alive, [4] population sum
    // (the game's CScore counters, in the same order).
    int m_scores[5];               // +0x558 the five numbers of "dde: putv scor 0..4"
    int m_old[4];                  // +0x56c cleared by OnInitDialog; m_old[3] = the last m_scores[3] (a smaller one clears the graph)
    int m_rowY[4];                 // +0x57c 20, 69, 128, 186 (OnInitDialog; not read)
    int m_ticks;                   // +0x58c timer ticks since the last UpdateScores (50 -> update)
    CPhasedSprite m_digits;        // +0x590 AllNumbers.spr: the digits 0..9
    DWORD m_spriteSize;            // +0x5b8 the block size read from AllNumbers.spr, then Time.spr
    BYTE* m_digitBits;             // +0x5bc the block of m_digits (new; deleted by OnDestroy)
    BYTE* m_blinkBits;             // +0x5c0 the block of m_blinkSprite (new; deleted by OnDestroy)
    CStatic* m_labels[6];          // +0x5c4 MapLabels: &m_label452, &m_label453, &m_label454, &m_label455, &m_label459, &m_label461
    CWeightFont m_font;            // +0x5dc 16-pixel bold Swiss (OnCreate)
    LONG m_macro;                  // +0x5f8 the sheet's macro for this page (OnCreate: InitMacro(1, m_macro))
    BOOL m_scriptLoaded;           // +0x5fc RunScript's result
    BOOL m_blink;                  // +0x600 the indicator's phase (toggled every tick; Refresh sets it)
    BOOL m_paused;                 // +0x604 no ticks while set (OnInitDialog: the sheet's IsPaused; TogglePause)
    BOOL m_running;                // +0x608 !m_paused after TogglePause (not read)
    CFont* m_pFont;                // +0x60c the sheet's font (Setup; WM_SETFONT in OnCreate, OnSetFont)
    UINT m_timerId;                // +0x610 the timer id asked for (1)
    UINT m_timer;                  // +0x614 SetTimer's result
    int m_graphWidth;              // +0x618 the scroll range's maximum (InitScrollBar)
    int m_hours;                   // +0x61c "dde: putv hour"
    int m_minutes;                 // +0x620 "dde: putv mins"
    BOOL m_timerOn;                // +0x624 the timer runs (OnInitDialog; StopTimer / Setup clear it)
    CStatic m_score2Frame;         // +0x628 control 0x468
    CStatic m_score1Frame;         // +0x668 control 0x467
    CStatic m_score0Frame;         // +0x6a8 control 0x466
    CStatic m_score3Frame;         // +0x6e8 control 0x46a
    CStatic m_clockFrame;          // +0x728 control 0x464
    CStatic m_totalFrame;          // +0x768 control 0x463
    CStatic m_label455;            // +0x7a8 control 0x455
    CStatic m_label454;            // +0x7e8 control 0x454
    CStatic m_label452;            // +0x828 control 0x452
    CStatic m_label453;            // +0x868 control 0x453
    CStatic m_label459;            // +0x8a8 control 0x459
    CStatic m_graphFrame;          // +0x8e8 control 0x474
    CStatic m_label461;            // +0x928 control 0x461
    CScrollBar m_scroll;           // +0x968 control 0x45a (scrolls m_graph)
};
VALIDATE_SIZE(CScorePage, 0x9a8);
VALIDATE_OFFSET(CScorePage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CScorePage, m_title, 0x90);
VALIDATE_OFFSET(CScorePage, m_graph, 0x94);
VALIDATE_OFFSET(CScorePage, m_score3, 0x2ec);
VALIDATE_OFFSET(CScorePage, m_unused350, 0x350);
VALIDATE_OFFSET(CScorePage, m_bars, 0x4e0);
VALIDATE_OFFSET(CScorePage, m_scores, 0x558);
VALIDATE_OFFSET(CScorePage, m_old, 0x56c);
VALIDATE_OFFSET(CScorePage, m_rowY, 0x57c);
VALIDATE_OFFSET(CScorePage, m_digits, 0x590);
VALIDATE_OFFSET(CScorePage, m_spriteSize, 0x5b8);
VALIDATE_OFFSET(CScorePage, m_labels, 0x5c4);
VALIDATE_OFFSET(CScorePage, m_font, 0x5dc);
VALIDATE_OFFSET(CScorePage, m_macro, 0x5f8);
VALIDATE_OFFSET(CScorePage, m_pFont, 0x60c);
VALIDATE_OFFSET(CScorePage, m_timerOn, 0x624);
VALIDATE_OFFSET(CScorePage, m_score2Frame, 0x628);
VALIDATE_OFFSET(CScorePage, m_graphFrame, 0x8e8);
VALIDATE_OFFSET(CScorePage, m_scroll, 0x968);
