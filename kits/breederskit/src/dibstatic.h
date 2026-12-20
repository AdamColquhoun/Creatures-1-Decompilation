// ---- Overview (plain English) ----
// CDIBStatic is a picture control: a child window that loads a .bmp file (or makes a blank 256-colour
// image) and paints it. The kit's pages use it for their backgrounds, the cover page for its full-page
// picture, and the gauge control is built on top of it. The image is kept in a Windows "DIB section"
// so the program can draw sprites straight into its pixels and then copy (blit) parts of it to the screen.
// It also handles the 256-colour palette messages so its colours look right on 8-bit displays.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") bitmap control (reconstruction; members in src/dibstatic.cpp). CDIBStatic is a
// CStatic (SS_BITMAP style) that shows a CDIB: Create(...) stores the file name, the style flags and an optional colour table and
// creates the child window; WM_CREATE (OnCreate) loads the .bmp (or makes a blank DIB of the client size from the colour table),
// builds a CDIBPal and an 8-bit DIB section over WORD palette indices (MakeBitmap: the DIB's pixels are copied into the section and
// the CDIB then points at the section's bits, m_bMyBits = FALSE, so drawing into the CDIB draws into the section), then centres the
// image (style bit 0) and / or sizes the control and its parent to the image (bit 1). Draw(pRect, x, y) blits the section to the
// window (CClientDC, palette selected), OnPaint draws everything, the palette messages realise the palette.
// Users (Breeder's Kit callers, checked in the Ghidra export): constructed as members by the page constructors 0x00402350
// (CPregnancyPage), 0x00403c60 (CCoverPage), 0x004085c0 (CFertilityPage), 0x0040c340 (CAddObjectPage) and as the base of CGauge
// (0x00406d80, queue 15; its 0x00406fd0 is Create's only caller); Draw from the pages and CGauge; OnQueryNewPalette from the pages'
// palette handlers; FillBackground only from 0x00409e80 (CFertilityPage, queue 19).
// The same source as Funeral Kit's / Injector's / Score Kit's CDIBStatic (ported from applets/funeralkit src/dibstatic.h, re-keyed to
// BreedersKit.exe's addresses and checked against its bytes; the 16 shared members are identical modulo addresses). Breeder's Kit
// adds FillBackground 0x00405140 (NEW, inferred name). CWeightFont (src/weightfont.h) is in the same queue group 7.
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and the message map are written out in src/dibstatic.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CDIBPal;  // src/dibpal.h

#pragma pack(push, 1)
// A static control that owns and paints a 256-colour bitmap.
class CDIBStatic : public CStatic {  // 0x64 bytes, vtable 0x0040f650 (49 slots = CStatic's 47 (vtable 0x0040f2e0) + Create +0xbc +
                                     // OnCreate +0xc0), CRuntimeClass 0x004122e0 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBStatic;        // 0x004122e0 (its _GetBaseClass, 0x004047c0, returns RUNTIME_CLASS(CStatic))
    static CObject* __stdcall CreateObject();          // 0x00404750
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004047f0

    CDIBStatic();                                      // 0x00404820 (inline CStatic constructor: CWnd() + vtable 0x0040f2e0)
    virtual ~CDIBStatic();                             // 0x004048e0 (scalar deleting destructor 0x004048c0, vtable +0x04; then
                                                       // ~CString m_fileName and ~CStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00404810
    // new virtuals
    // Create: remember the file name / style / colours and make the child window (loading happens in OnCreate).
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors);  // +0xbc,
                                                       // 0x00404c50 (fileName "" = a blank DIB of the client size in pColors' colours)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x00404960 (WM_CREATE, reached through the vcall thunk 0x00405250)

    // message handlers (message map 0x0040f5a0, entries 0x0040f5a8)
    // Window message handlers: clean-up, palette handling, painting.
    void OnDestroy();                                  // 0x00404ae0 WM_DESTROY
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00404b50 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00404b80 WM_QUERYNEWPALETTE (CCoverPage calls it too)
    void OnPaint();                                    // 0x00404c20 WM_PAINT
    BOOL OnEraseBkgnd(CDC* pDC);                       // 0x00404c40 WM_ERASEBKGND

    // Internal steps of loading, and the public drawing helpers used by the pages.
    BOOL LoadDIB();                                    // 0x00404c90 (invented name) new CDIB: Load(m_fileName) or CreateDIB, then MakeBitmap
    BOOL CreateDIB();                                  // 0x00404da0 (invented name) blank DIB of the client size (needs m_pColors)
    BOOL MakeBitmap();                                 // 0x00404df0 (invented name) CDIBPal + the DIB section the CDIB then draws into
    void Draw(RECT* pRect, int x, int y);              // 0x00404fe0 blits the part of the image inside *pRect (NULL: the client
                                                       // rectangle), source offset (x, y), to the window at (m_x, m_y) + that part
    void FillBackground();                             // 0x00405140 (inferred name, NEW) m_pDIB != NULL: fills a CWindowDC with the
                                                       // LTGRAY_BRUSH stock brush (a CBrush local, explicitly DeleteObject'ed);
                                                       // the fill rect's size comes from a RECT the original never writes

    static const AFX_MSGMAP messageMap;                // 0x0040f5a0 (entries 0x0040f5a8)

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
