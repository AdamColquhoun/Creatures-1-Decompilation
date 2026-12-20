// ---- Overview (plain English) ----
// A grab-bag header for code that draws or talks to the main window. The world is a horizontal strip 0x20a0 (8352)
// pixels wide that wraps around (walking off the right edge brings you back on the left), so rectangles need
// special union / overlap / clipping helpers. It also declares the "creature's eye" window that follows the selected
// creature, the applet (kit) notification helpers, the world timer and the small keyboard buffer used when the
// player types text (e.g. words to teach a norn).
// Creatures.exe (Creatures 1) world display helpers: the world-rectangle functions (src/worldrect.cpp) and what other
// classes use.
#pragma once
#include "mfc_app.h"

class Object;

// --- world-rectangle helpers (x wraps at 0x20a0) ---
void WrapX(int* x);                                           // 0x00411600: brings a world x into 0..0x209f
RECT* UnionWorldRect(RECT* out, const RECT* a, const RECT* b);  // 0x004118a0: union of two world rectangles
BOOL WorldRectsOverlap(const RECT* a, const RECT* b);           // 0x004116a0: the rectangles overlap (x wraps at 0x20a0)
BOOL PtInWorldRect(const RECT* rect, const POINT* pt);          // 0x00411630: PtInRect, also for a rect past x 0x20a0 (wrapped)
BOOL IntersectWorldRect(RECT* a, RECT* b);                      // 0x00411750: clips a to b (the case where only b wraps clips b instead)
void ExpandRedrawRect(RECT* rect);                              // 0x004119b0: 0x20 more on each side, wrapped / clamped to the world

#include "sfcview.h"  // CWorldWnd, SFCView (g_view)

#include "sfcapp.h"  // SFCApp (g_app 0x0043a138, theApp)
class CWorldWnd;
// Plain English: the small "creature's eye" window (see creaturedlg.cpp).
class CreatureDialog : public CWnd {  // 0x50 bytes, vtable 0x00433320 (scalar deleting destructor 0x00409bf0): the "creature's eye"
public:                               // window: a 128 x 96 view of the world that follows the selected creature (src/creaturedlg.cpp)
    CWorldWnd* m_worldWnd;  // +0x40
    BOOL m_tracking;        // +0x44 m_x / m_y follow the creature (FALSE: the next update jumps to it)
    int m_x;                // +0x48 the centre of the view (world coordinates)
    int m_y;                // +0x4c

    CreatureDialog();                                  // 0x00409b20
    virtual ~CreatureDialog();                         // 0x00409c10
    virtual BOOL Create_bc(LPCSTR title);              // 0x00409e00 vtable +0xbc: creates and shows the window
    void UpdateTitle();                                // 0x00409c80 "<title> - <creature name>"
    void Refresh();                                    // 0x00409d50 another creature was selected
    void Close();                                      // 0x00409f50 saves the position ("EyePosn") and destroys the window
    void Update_0040a000();                            // 0x0040a000 every world tick: moves the view towards the creature
    void OnPaint();                                    // 0x00409d90 ON_WM_PAINT
    void OnSize(UINT nType, int cx, int cy);           // 0x00409f90 ON_WM_SIZE
    void OnPaletteChanged(CWnd* focus);                // 0x00409fc0 ON_WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00409fe0 ON_WM_QUERYNEWPALETTE

    virtual const AFX_MSGMAP* GetMessageMap() const;   // 0x00409d80
    static const AFX_MSGMAP messageMap;                // 0x004332a0
};
extern CreatureDialog* g_creatureDialog;  // 0x0043a14c
// --- applets (the separate kit programs) ---
void NotifyApplets(int a, int b, int c, int d);  // 0x00414a80 (src/applet.cpp) Notify(event, 0) to every open applet
#include "mytoolbar.h"  // MyToolBar g_toolBar 0x0043a144 (the main toolbar)
void SetKeyboardFocus(Object* object, int maxLength, BYTE allowed);  // 0x00412160 (keyboard.cpp) the typed text goes to object

class SFCDoc;
extern SFCDoc* g_doc;  // 0x0043a13c the document (src/sfcdoc.h)
#include "mainframe.h"  // CMainFrame g_mainFrame 0x0043a140 (the main window), AppletArg / AppletDispatch
int ConnectApplet(const char* program, int unused, int slot);  // 0x00414810 (src/applet.cpp) run the program, or (NULL) create the slot's dispatch
BOOL ParseAppletEntry(char* text, AppletSlot* entry);     // 0x00414780 (src/applet.cpp) split "name|menu|prompt|digit" into entry
long GetAppletEvent(int a, int b, int c, int d);           // 0x00414a50 (src/applet.cpp) the four low bytes, a lowest
#include "eventbar.h"  // CEventBar (g_eventBar)
// --- the world timer (one game tick every 90 ms) and the keyboard ring buffer for typed text ---
void StartWorldTimer();  // 0x00412090 (keyboard.cpp) SetTimer(g_mainFrame->m_hWnd, 1, 90) when g_mainFrame is set
void StopWorldTimer();   // 0x004120b0 (keyboard.cpp) KillTimer of the same timer
BOOL HasKey();           // 0x004120d0 (keyboard.cpp) the keyboard ring buffer is not empty
int PopKey();            // 0x004120f0 (keyboard.cpp) the next typed character (0 when empty)
extern char g_keyBuffer[16];        // 0x0043c118 the keyboard ring buffer
extern char* g_keyHead;             // 0x004391a8 where the next key goes
extern char* g_keyTail;             // 0x004391ac the next key to read
extern Object* g_keyboardFocus;     // 0x0043c128
extern int g_keyboardMaxLength;     // 0x004391a0
extern int g_keyboardLength;        // 0x0043919c
extern BYTE g_keyboardAllowed;      // 0x004391a4 1 letters, 2 space, 4 '?', 8 '!', 0x10 punctuation, 0x20 digits
extern char g_keyboardText[96];     // 0x0043c1b0
