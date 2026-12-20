// ---- Overview (plain English) ----
// Declares the Hatchery's view: the animated hatchery scene with up to six eggs. The player hovers over
// an egg to see its sex and double-clicks it to send it into the game world, where it hatches into a
// new norn. See hatcheryview.cpp.
// Hatchery.exe (Creatures 1 applet) view (reconstruction; members in src/hatcheryview.cpp): the AppWizard SDI view that is
// the whole applet. It draws the hatchery scene (DrawScene) with Blitmap into the off-screen DibSurface m_dib and blits the
// changed rectangle to the window: the background, the fan, the flickering light, six eggs (wobbling after the mouse touched
// them), the gender spinner over the egg under the mouse, and the disk scanner until the eggs are known. OnCreate starts a
// 1 ms timer that connects to Creatures.exe (CHatcheryDoc::Connect("SFC.OLE")) and finds the eggs (InitEggs: the registry
// "Eggstra" string under HKCU\Software\Gameware Development\Creatures 1\Hatchery\1.0, one character per egg: '0' male,
// '1' female, anything else no egg; "xxxxxx" / "empty" deal a new set of six (three of each sex); users whose HKCU "Privileges" value
// is "doctor" or "skirty" get six random eggs and never run out); the first OnDraw loads the palette and starts the 75 ms
// animation timer. A double click on an egg hatches it (HatchEgg: from the registry set, or from the egg disk in drive A:
// whose genome files are copied into the game's "Genetics Directory") and sends Creatures.exe the CAOS macro that creates
// the egg (CHatcheryDoc::SendMacro), then asks the game to close the applet (SendQuit). Sounds go through g_soundManager.
#pragma once
#include "mfc_app.h"
#include "blitmap.h"
#include "dibsurface.h"
#include "soundmanager.h"
#include "registryhandler.h"
#include "hatcherydoc.h"
#include "layout_check.h"

// The hatchery scene and the egg-picking logic.
class CHatcheryView : public CView {  // 0x3bc bytes, vtable 0x004085b0, CRuntimeClass 0x0040a220 (IMPLEMENT_DYNCREATE)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x00402cc0
    static const CRuntimeClass classCHatcheryView;     // 0x0040a220 (schema 0xffff; its _GetBaseClass, 0x00402d30, returns
                                                       // RUNTIME_CLASS(CView))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00402d60

    UINT m_nextTimerId;       // +0x044 1 after construction; OnCreate / OnDraw take the next id for their SetTimer
    UINT m_connectTimer;      // +0x048 OnCreate's 1 ms timer (OnTimer: kill it, connect to the game, InitEggs)
    UINT m_animTimer;         // +0x04c the first OnDraw's 75 ms animation timer
    BOOL m_privileged;        // +0x050 registry "Privileges" (HKCU only: GetString(FALSE, ...)) is "doctor" or "skirty"
                              //        (not set when the registry cannot be opened)
    BOOL m_ready;             // +0x054 InitEggs ran (until then DrawScene shows the disk scanner)
    BOOL m_eggstra;           // +0x058 the eggs came from the "Eggstra" registry string (LoadEggstra), not the egg disk
    int m_frame;              // +0x05c animation frame (each animation tick adds 1)
    DibSurface m_dib;         // +0x060 the off-screen 320 x 240 surface Blitmap draws into
    Blitmap m_background;     // +0x080 Hatchery\hatchery.bmp (opaque), drawn at 0, 0
    Blitmap m_mask;           // +0x098 Hatchery\htchmask.bmp, drawn at 0, 169 over the eggs
    Blitmap m_scan[6];        // +0x0b0 Hatchery\scan0..5.bmp: the disk scanner frames, at 120, 80
    Blitmap m_eggs[6];        // +0x140 Hatchery\egg0..5.bmp
    BOOL m_eggPresent[6];     // +0x1d0
    CPoint m_eggPos[6];       // +0x1e8 (60, 158) (90, 149) (122, 162) (150, 159) (186, 152) (205, 155)
    int m_wobble[6];          // +0x218 ticks of wobble left (SetWobble: 5..9; each animation tick takes one)
    int m_eggPan[6];          // +0x230 the egg's stereo pan: (x * 5 - 800) * 1000 / 160
    int m_eggGender[6];       // +0x248 0 male, 1 female
    int m_hoverEgg;           // +0x260 the egg under the mouse, -1 none
    Blitmap m_spin[2];        // +0x264 Hatchery\genspin.bmp (the gender spinner: 6 frames of 29 x 25, row 0 female, row 1
                              //        male) and Hatchery\female.bmp (loaded, not drawn)
    Blitmap m_fan[4];         // +0x294 Hatchery\fan0..3.bmp, at 229, 54
    Blitmap m_lightOff;       // +0x2f4 Hatchery\lightoff.bmp, at 109, 0 (nine draws in ten: the light flickers)
    BOOL m_redrawAll;         // +0x30c DrawScene redraws the whole scene (else the dirty eggs' rectangles)
    BOOL m_eggDirty[6];       // +0x310
    char m_mumFile[6][9];     // +0x328 the egg disk's genome file names (8.3 names: "mumN.gen"?) for egg N; never written by
    char m_dadFile[6][9];     // +0x35e the program (uninitialised: CopyGenetics / HatchEgg read them as they are)
    CPalette* m_palette;      // +0x394 LoadPalette's palette (NULL after construction)
    BOOL m_lastForce;         // +0x398 DoRealizePalette's last bForceBackground (TRUE after construction; never read)
    int m_originX;            // +0x39c where the 320 x 240 scene is in the client area (OnSize: centred)
    int m_originY;            // +0x3a0
    int m_clientWidth;        // +0x3a4
    int m_clientHeight;       // +0x3a8
    BOOL m_firstDraw;         // +0x3ac
    int m_fanSound;           // +0x3b0 sound handles (-1: not playing): the fan loop "hfan"
    int m_scanSound;          // +0x3b4 the disk scanner loop "hdsk"
    int m_eggSound;           // +0x3b8 the egg's male / female loop "hmle" / "hfml"

    CHatcheryView();                                       // 0x00402d90
    virtual ~CHatcheryView();                              // 0x00403400 (scalar deleting destructor 0x004033e0, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;       // vtable +0x30, 0x00402d80
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);        // vtable +0x60, 0x00403550
    virtual void OnDraw(CDC* pDC);                         // vtable +0xf4, 0x00403560

    void DrawScene();                                      // 0x004035e0
    void LoadPalette(LPCSTR path);                         // 0x004039c0 the .BMP's colour table (the 20 system colours kept on 8-bit displays)
    BOOL FileExists(LPCSTR path);                          // 0x00404170
    BOOL RemoveFile(LPCSTR path);                          // 0x00404190
    BOOL InitEggs();                                       // 0x00404240
    BOOL CopyGenetics(int egg);                            // 0x004042d0 egg disk -> Genetics Directory
    BOOL LoadEggstra();                                    // 0x004045b0
    void SaveEggstra(int egg);                             // 0x00404780 the egg is gone: rewrite "Eggstra"
    void ClearEggstra();                                   // 0x00404850 "Eggstra" = "xxxxxx"
    BOOL HatchEgg(int egg);                                // 0x004048e0
    void SetWobble(int egg);                               // 0x00404b60
    UINT DoRealizePalette(BOOL bForceBackground);          // 0x00404df0

    void OnSize(UINT nType, int cx, int cy);               // 0x00403be0 WM_SIZE
    void OnLButtonDblClk(UINT nFlags, CPoint point);       // 0x00403c30 WM_LBUTTONDBLCLK
    void OnMouseMove(UINT nFlags, CPoint point);           // 0x00404b90 WM_MOUSEMOVE
    void OnTimer(UINT nIDEvent);                           // 0x00404d10 WM_TIMER
    int OnCreate(LPCREATESTRUCT lpCreateStruct);           // 0x00404db0 WM_CREATE
    void OnPaletteChanged(CWnd* pFocusWnd);                // 0x00404e80 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                              // 0x00404ea0 WM_QUERYNEWPALETTE

    static const AFX_MSGMAP messageMap;                    // 0x004084e8
};
VALIDATE_SIZE(CHatcheryView, 0x3bc);
VALIDATE_OFFSET(CHatcheryView, m_nextTimerId, 0x44);
VALIDATE_OFFSET(CHatcheryView, m_frame, 0x5c);
VALIDATE_OFFSET(CHatcheryView, m_dib, 0x60);
VALIDATE_OFFSET(CHatcheryView, m_background, 0x80);
VALIDATE_OFFSET(CHatcheryView, m_mask, 0x98);
VALIDATE_OFFSET(CHatcheryView, m_scan, 0xb0);
VALIDATE_OFFSET(CHatcheryView, m_eggs, 0x140);
VALIDATE_OFFSET(CHatcheryView, m_eggPresent, 0x1d0);
VALIDATE_OFFSET(CHatcheryView, m_eggPos, 0x1e8);
VALIDATE_OFFSET(CHatcheryView, m_wobble, 0x218);
VALIDATE_OFFSET(CHatcheryView, m_eggPan, 0x230);
VALIDATE_OFFSET(CHatcheryView, m_eggGender, 0x248);
VALIDATE_OFFSET(CHatcheryView, m_hoverEgg, 0x260);
VALIDATE_OFFSET(CHatcheryView, m_spin, 0x264);
VALIDATE_OFFSET(CHatcheryView, m_fan, 0x294);
VALIDATE_OFFSET(CHatcheryView, m_lightOff, 0x2f4);
VALIDATE_OFFSET(CHatcheryView, m_redrawAll, 0x30c);
VALIDATE_OFFSET(CHatcheryView, m_eggDirty, 0x310);
VALIDATE_OFFSET(CHatcheryView, m_mumFile, 0x328);
VALIDATE_OFFSET(CHatcheryView, m_dadFile, 0x35e);
VALIDATE_OFFSET(CHatcheryView, m_palette, 0x394);
VALIDATE_OFFSET(CHatcheryView, m_lastForce, 0x398);
VALIDATE_OFFSET(CHatcheryView, m_originX, 0x39c);
VALIDATE_OFFSET(CHatcheryView, m_firstDraw, 0x3ac);
VALIDATE_OFFSET(CHatcheryView, m_eggSound, 0x3b8);
