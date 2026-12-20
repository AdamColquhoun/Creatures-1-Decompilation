// ---- Overview (plain English) ----
// CDIBStatic is a picture control: a static window that shows a CDIB picture with its own palette.
// The picture's pixels are moved into a Windows "DIB section" so that the kit can draw straight into
// the pixels (via m_pDIB) and then copy any changed rectangle to the screen with Draw. The pages' body,
// brain and item pictures and every gauge are CDIBStatic windows.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") bitmap control (reconstruction; queue 10, queue group 10 prep 2026-12-12; members
// in src/dibstatic.cpp). CDIBStatic is a CStatic (SS_BITMAP style) that shows a CDIB: Create(...) stores the file name, the style flags
// and an optional colour table and creates the child window; WM_CREATE (OnCreate) loads the .bmp (or makes a blank DIB of the client
// size from the colour table), builds a CDIBPal and an 8-bit DIB section over WORD palette indices (MakeBitmap: the DIB's pixels are
// copied into the section and the CDIB then points at the section's bits, m_bMyBits = FALSE, so drawing into the CDIB draws into the
// section), then centres the image (style bit 0) and / or sizes the control and its parent to the image (bit 1). Draw(pRect, x, y)
// blits the section to the window (CClientDC, palette selected), OnPaint draws everything, the palette messages realise the palette.
// Users here (direct calls / jumps found in HealthKit.exe's bytes, archive/logs/verify-ported-g10.log section 4): constructed as
// members by the page constructors 0x00401650 (CCoverPage), 0x00404320 (CAddObjectPage), 0x0040ae20 (CScannerPage), 0x0040c1a0
// (CFitnessPage) and as the base of CGauge (0x0040ddb0, queue 15; CGauge's OnCreate 0x0040de90 / Create 0x0040e000 call the base
// members); Draw from the pages and CGauge; OnQueryNewPalette from OnPaletteChanged and the pages' adjustor stubs.
// Ported from applets/ownerskit src/dibstatic.h (read-only, its FINAL version; = Breeder's Kit's / Funeral Kit's / Injector's / Score
// Kit's), every address re-keyed from archive/match/verify_ported_g10.py's segment map (the 16 members identical (masked) to Owner's
// Kit's 0x0040a5e0..0x0040afcf, -0x4e0), plus Breeder's Kit's FillBackground (0x0040aaf0 here; identical (masked) to its 0x00405140;
// unreferenced here) and the NEW SetPaletteEntry164 0x0040ac00 (unreferenced; invented name). CWeightFont (src/weightfont.h) is in the
// same queue 10. IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and the message map are written out in src/dibstatic.cpp.
// ORIGINAL BUG (FillBackground, Breeder's Kit's): the fill size comes from a stack RECT the code never writes (modelled as all zero).
// ORIGINAL QUIRK (SetPaletteEntry164): the old palette is selected back BEFORE RealizePalette, so the realize runs with the old palette
// selected; m_pPal is not tested for NULL.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifdef KIT_FAKE_WIN
// winuser.h's GetWindowDC (USER32): the behavior tests' fake windows.h declares GetDC / ReleaseDC only; declared here instead of
// changing the shared fake header (the dibstatic suite's driver defines it)
HDC GetWindowDC(HWND hwnd);
#endif

class CDIB;     // src/dib.h
class CDIBPal;  // src/dibpal.h

#pragma pack(push, 1)
// A static control showing a picture that the program can draw into.
class CDIBStatic : public CStatic {  // 0x64 bytes, vtable 0x00412db8 (49 slots = CStatic's 47 (vtable 0x00412260) + Create +0xbc +
                                     // OnCreate +0xc0; the CBrush vtable 0x00412e80 follows), CRuntimeClass 0x00416538 (schema 0xffff,
                                     // CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBStatic;        // 0x00416538 (its _GetBaseClass, 0x0040a170, returns RUNTIME_CLASS(CStatic))
    static CObject* __stdcall CreateObject();          // 0x0040a100
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040a1a0

    CDIBStatic();                                      // 0x0040a1d0 (inline CStatic constructor: CWnd() + vtable 0x00412260)
    virtual ~CDIBStatic();                             // 0x0040a290 (scalar deleting destructor 0x0040a270, vtable +0x04; then
                                                       // ~CString m_fileName and ~CStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040a1c0
    // new virtuals
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors);  // +0xbc,
                                                       // 0x0040a600 (fileName "" = a blank DIB of the client size in pColors' colours)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x0040a310 (WM_CREATE, reached through the vcall thunk 0x0040ac80)

    // message handlers (message map 0x00412d08, entries 0x00412d10)
    void OnDestroy();                                  // 0x0040a490 WM_DESTROY
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040a500 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040a530 WM_QUERYNEWPALETTE (the pages' adjustor stubs jump to it)
    void OnPaint();                                    // 0x0040a5d0 WM_PAINT
    BOOL OnEraseBkgnd(CDC* pDC);                       // 0x0040a5f0 WM_ERASEBKGND

    BOOL LoadDIB();                                    // 0x0040a640 (invented name) new CDIB: Load(m_fileName) or CreateDIB, then MakeBitmap
    BOOL CreateDIB();                                  // 0x0040a750 (invented name) blank DIB of the client size (needs m_pColors)
    BOOL MakeBitmap();                                 // 0x0040a7a0 (invented name) CDIBPal + the DIB section the CDIB then draws into
    void Draw(RECT* pRect, int x, int y);              // 0x0040a990 blits the part of the image inside *pRect (NULL: the client
                                                       // rectangle), source offset (x, y), to the window at (m_x, m_y) + that part
    void FillBackground();                             // 0x0040aaf0 (Breeder's Kit's inferred name; unreferenced here) m_pDIB != NULL:
                                                       // fills a CWindowDC with the LTGRAY_BRUSH stock brush (a CBrush local,
                                                       // explicitly DeleteObject'ed); the fill rect's size comes from a RECT the
                                                       // original never writes (ORIGINAL BUG)
    void SetPaletteEntry164(BYTE red, BYTE green, BYTE blue);  // 0x0040ac00 (NEW, invented name; unreferenced) m_pPal->SetEntry164
                                                       // ({red, green, blue, PC_NOCOLLAPSE}) on a window DC, select / reselect, realize

    static const AFX_MSGMAP messageMap;                // 0x00412d08 (entries 0x00412d10)

    CString m_fileName;   // +0x40 the .bmp to load ("" = CreateDIB)
    RGBQUAD* m_pColors;   // +0x44 colour table of the blank DIB (CreateDIB); NOT set by the constructor
    CDIB* m_pDIB;         // +0x48 the image (its bits are the DIB section's after MakeBitmap)
    CDIBPal* m_pPal;      // +0x4c its palette
    BITMAPINFO* m_pBMI;   // +0x50 0x228-byte block: the CDIB's header (biClrUsed = 0) + 256 WORD palette indices 0..255 (DIB_PAL_COLORS)
    HBITMAP m_hBitmap;    // +0x54 the DIB section
    DWORD m_style;        // +0x58 bit 0: centre the image in the client area; bit 1: size the control and its parent to the image;
                          // NOT set by the constructor
    int m_x;              // +0x5c where the image's left edge is drawn (client coordinates); NOT set by the constructor
    int m_y;              // +0x60 its top edge; NOT set by the constructor
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBStatic, 0x64);
VALIDATE_OFFSET(CDIBStatic, m_fileName, 0x40);
VALIDATE_OFFSET(CDIBStatic, m_pColors, 0x44);
VALIDATE_OFFSET(CDIBStatic, m_pDIB, 0x48);
VALIDATE_OFFSET(CDIBStatic, m_pPal, 0x4c);
VALIDATE_OFFSET(CDIBStatic, m_pBMI, 0x50);
VALIDATE_OFFSET(CDIBStatic, m_hBitmap, 0x54);
VALIDATE_OFFSET(CDIBStatic, m_style, 0x58);
VALIDATE_OFFSET(CDIBStatic, m_x, 0x5c);
VALIDATE_OFFSET(CDIBStatic, m_y, 0x60);
