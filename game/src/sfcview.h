// ---- Overview (plain English) ----
// Declarations of the world's on-screen side: CWorldWnd, which keeps an off-screen 8-bit picture of
// the visible part of the world, draws the background, objects and creatures into it and copies
// it to the window (worldwnd.cpp); and SFCView, the MFC view that owns it and handles the mouse,
// keyboard, scroll bars and sound focus (sfcview.cpp).
//
// Creatures.exe (Creatures 1) world view (reconstruction): the single SFCView (g_view) is the document's CView. It owns
// the CWorldWnd that draws the world, keeps the mouse position and clicks for the hand, follows the selected creature
// and mutes the sounds while the game is in the background. Members are in src/sfcview.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

struct GamePalette;
class Object;
class CGallery;

// Not a real window: a helper object that renders the world for SFCView. The world is a strip
// 8352 pixels wide (it wraps around: walking off the right edge brings you back on the left) and
// 1200 pixels high; m_viewRect says which part is currently on screen.
class CWorldWnd {  // 0x498 bytes, the window part that draws the world (no RTTI, no vtable; members 0x0041ea90-0x004200e1)
public:
    BOOL m_smoothScrolling;           // +0x000 the view scrolls smoothly after the selected creature (registry "SmoothScrolling")
    RECT m_viewRect;                  // +0x004 the part of the world on screen (the world is 0x20a0 wide and wraps, 0x4b0 high)
    SIZE m_maxViewSize;               // +0x014 the constructor's cx, cy (registry "MaxViewSize")
    RECT m_dirty;                     // +0x01c Render outlines it with a dotted pen while .right != 0 (SetRectEmpty at start)
    CWnd* m_view;                     // +0x02c the SFCView that owns it
    BOOL m_ready;                     // +0x030 0 while SFCDoc::OnOpenDocument loads a world; Draw sets it
    HDC m_dc;                         // +0x034 memory DC holding the world bitmap
    HBITMAP m_bitmap;                 // +0x038 the 8-bit top-down DIB section
    BITMAPINFOHEADER m_bmiHeader;     // +0x03c
    RGBQUAD m_bmiColors[256];         // +0x064 the game palette (SyncPalette)
    HBITMAP m_oldBitmap;              // +0x464 the DC's bitmap before the first DIB
    int m_unknown468;                 // +0x468 cleared with the surface
    BYTE* m_bits;                     // +0x46c the DIB's pixels (the game draws straight into them)
    GamePalette* m_palette;           // +0x470 its first dword is the HPALETTE
    POINT m_scrollLeft;               // +0x474 smooth scroll: the distance still to go
    POINT m_scrolled;                 // +0x47c smooth scroll: the distance gone so far
    POINT m_scrollSpeed;              // +0x484 smooth scroll / follow speed
    Object* m_followed;               // +0x48c the g_pointer FollowPointer last followed
    int m_overlayFile;                // +0x490 the gallery file drawn over the view (0: none)
    CGallery* m_overlay;              // +0x494 its gallery (CGallery::Get on first use)

    CWorldWnd(CWnd* view, int x, int y, int cx, int cy, GamePalette* palette, BOOL smooth, int overlayFile);  // 0x0041ea90
    ~CWorldWnd();                                               // 0x0041eb40
    void Draw(CDC* dc);                                         // 0x0041eb70 m_ready = TRUE, paints the whole view
    void Resize(UINT type, int cx, int cy);                     // 0x0041eba0 the client area changed
    void OnPaletteChanged(CWnd* focus);                         // 0x0041ec00
    BOOL RealizePalette();                                      // 0x0041ec20 (WM_QUERYNEWPALETTE)
    void RedrawRect(int left, int top, int right, int bottom);  // 0x0041eca0 a world rectangle, through a CClientDC
    void PaintRect(CDC* dc, RECT rect);                         // 0x0041ed80 a world rectangle clipped to the view
    void Render(CDC* dc, RECT clip, RECT view);                 // 0x0041ee20 draw into the DIB and blit it
    void RenderWorld(RECT clip, RECT view);                     // 0x0041f0f0 background tiles, entities by plane, overlay
    RECT* WorldToView(RECT* out, const RECT* rect);             // 0x0041f300
    void ViewToWorld(POINT* world, const POINT* view);          // 0x0041f390
    void Scroll(int dx, int dy);                                // 0x0041f3d0 ScrollBy when either is non-zero
    int ScrollX(int dx);                                        // 0x0041f3f0 scrolls (wrapped), returns the distance
    int ScrollY(int dy);                                        // 0x0041f420 scrolls (clamped), returns the distance
    void ScrollBy(int* dx, int* dy);                            // 0x0041f450 wrap / clamp, move the view, repaint
    void StopScrolling();                                       // 0x0041f5d0 clears the smooth-scroll state
    BOOL IsPointerInView();                                     // 0x0041f630 g_pointer is in the middle part of the view
    void ScrollTo(int x, int y);                                // 0x0041f710 smooth target (near) or JumpTo
    void SmoothToPointer();                                     // 0x0041f820 ScrollTo g_pointer (view 5/8 down)
    void JumpToPointer();                                       // 0x0041f8e0 JumpTo g_pointer (view 5/8 down)
    void JumpToObject(Object* object);                          // 0x0041f9a0 JumpTo the object (view centre)
    void FollowPointer();                                       // 0x0041fa50 one step after g_pointer (smooth or not)
    BOOL SmoothScrollStep();                                    // 0x0041fc50 one smooth-scroll step; FALSE when still
    void JumpTo(int x, int y);                                  // 0x0041fe00 the view's top left (clamped, no wrap)
    void CreateSurface();                                       // 0x0041fee0 the memory DC and an 8 x 8 DIB
    void ReleaseSurface();                                      // 0x0041ff40
    HBITMAP CreateBitmap(int cx, int cy);                       // 0x0041ffa0 a new DIB selected in; returns the old bitmap
    void SyncPalette();                                         // 0x00420070 the DIB's colour table from m_palette
};

// The view: client area of the main window. One instance, reached through g_view.
class SFCView : public CView {  // 0x68 bytes, vtable 0x00432dd8, CRuntimeClass 0x00438e08 (schema 0xffff)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x004077e0
    static const CRuntimeClass classSFCView;           // 0x00438e08 (its _GetBaseClass, 0x00407850, returns RUNTIME_CLASS(CView))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00407880

    CPoint m_mouse;           // +0x44 the mouse position in the view (WM_MOUSEMOVE)
    // TRUE while the view has the keyboard focus (used to mute sound in the background).
    BOOL m_hasFocus;          // +0x4c
    int m_followState;        // +0x50 0 not following g_pointer, 1 suspended (until it stays in view), 2 following
    int m_followDelay;        // +0x54 ticks g_pointer has been in view while suspended
    BOOL m_soundOn;           // +0x58 CAOS SNDF ON / OFF
    BOOL m_soundAlways;       // +0x5c CAOS SNDF CONS (also in the background) / FORE
    CWorldWnd* m_worldWnd;    // +0x60
    DWORD m_clicks;           // +0x64 mouse clicks not handled yet (bit 0 left, 1 right, 2 shift-left in the editor), cleared by the held object

    static int s_scrollHeight;  // 0x00438e20 half the vertical scroll range (0xfa, or 0x4b0 for the big view)
    static int s_scrollWidth;   // 0x00438e24 half the horizontal scroll range (400, or 0x1050)

    SFCView();                                         // 0x004078b0
    virtual ~SFCView();                                // 0x00407a10 (scalar deleting destructor 0x004079f0)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004078a0
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);    // vtable +0x60, 0x00407ac0
    virtual void OnInitialUpdate();                    // vtable +0xe4, 0x00407b20
    virtual void OnDraw(CDC* dc);                      // vtable +0xf4, 0x00407b40

    void GetMouseWorldPos(int* x, int* y);             // 0x00407b50 the mouse position in world coordinates
    void OnPaletteChanged(CWnd* focus);                // 0x00407bc0 (the main frame passes WM_PALETTECHANGED on)
    BOOL OnQueryNewPalette();                          // 0x00407be0 (the main frame passes WM_QUERYNEWPALETTE on)
    void UpdateScrollRanges();                         // 0x00407cc0 the scroll ranges and the middle positions
    void SoundOn();                                    // 0x00407f40 CAOS SNDF ON
    void SoundOff();                                   // 0x00407f70 CAOS SNDF OFF
    void SoundAlways();                                // 0x00407f90 CAOS SNDF CONS
    void SoundForeground();                            // 0x00407fc0 CAOS SNDF FORE
    void SuspendFollowing(BOOL resume);                // 0x00408050 stops following g_pointer (resume: once it stays in view)
    void TickFollowing();                              // 0x004080a0 every world tick
    void FollowSelection();                            // 0x00408120 after a creature is selected

    // message-map handlers (address order)
    void OnSize(UINT nType, int cx, int cy);                          // 0x00407b90 WM_SIZE
    void OnMouseMove(UINT nFlags, CPoint point);                      // 0x00407c00 WM_MOUSEMOVE
    void OnLButtonDown(UINT nFlags, CPoint point);                    // 0x00407c40 WM_LBUTTONDOWN
    void OnRButtonDown(UINT nFlags, CPoint point);                    // 0x00407c80 WM_RBUTTONDOWN
    void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);               // 0x00407ca0 WM_CHAR
    void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // 0x00407d20 WM_HSCROLL
    void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);  // 0x00407df0 WM_VSCROLL
    void OnViewSize();                                                // 0x00407ec0 ON_COMMAND(32774) small / big view
    void OnUpdateViewSize(CCmdUI* pCmdUI);                            // 0x00407f00
    void OnSetFocus(CWnd* pOldWnd);                                   // 0x00407ff0 WM_SETFOCUS
    void OnKillFocus(CWnd* pNewWnd);                                  // 0x00408020 WM_KILLFOCUS
    void OnFollow();                                                  // 0x00408160 ON_COMMAND(32783) follow g_pointer
    void OnUpdateFollow(CCmdUI* pCmdUI);                              // 0x004081b0
    void OnSmoothScrolling();                                         // 0x00408200 ON_COMMAND(32866)
    void OnUpdateSmoothScrolling(CCmdUI* pCmdUI);                     // 0x00408260

    static const AFX_MSGMAP messageMap;                // 0x00432c50
};
#ifdef _MSC_VER
VALIDATE_SIZE(SFCView, 0x68);
VALIDATE_OFFSET(SFCView, m_mouse, 0x44);
VALIDATE_OFFSET(SFCView, m_worldWnd, 0x60);
#endif
extern SFCView* g_view;  // 0x0043a148 (the first SFCView sets it)
