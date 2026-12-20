// ---- Overview (plain English) ----
// CDIBStatic is a picture control: a child window that shows a 256-colour
// bitmap, either loaded from a .bmp file or blank in a given colour table. The
// pages draw into its pixels (the brain scanner paints neurons, the injection
// and gene pages draw their pictures) and then call Draw to copy the changed
// part to the screen. It keeps the picture in a "DIB section", a bitmap whose
// pixels the program can write to directly and that Windows can also blit fast.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") bitmap control (reconstruction; queue 7 DIBStatic + CWeightFont, queue groups 7-8
// prep 2026-12-13; members in src/dibstatic.cpp). CDIBStatic is a CStatic (SS_BITMAP style) that shows a CDIB: Create(...) stores the
// file name, the style flags and an optional colour table and creates the child window; WM_CREATE (OnCreate) loads the .bmp (or makes
// a blank DIB of the client size from the colour table), builds a CDIBPal and an 8-bit DIB section over WORD palette indices
// (MakeBitmap: the DIB's pixels are copied into the section and the CDIB then points at the section's bits, m_bMyBits = FALSE, so
// drawing into the CDIB draws into the section), then centres the image (style bit 0) and / or sizes the control and its parent to the
// image (bit 1). Draw(pRect, x, y) blits the section to the window (CClientDC, palette selected), OnPaint draws everything, the
// palette messages realise the palette.
// Users here (direct calls / jumps found in ScienceKit.exe's bytes, archive/logs/verify-ported-g7-8.log section 3): constructed as
// members by 0x004010d0 (CScannerPage's constructor, queue 15), 0x00408a50 (CCoverPage, queue 8), 0x00409c00 (CInjectPage, queue 17),
// 0x0040e480 (CChromosonePage, queue 25) and CreateObject; Draw from the pages (0x00401900, 0x0040a880, 0x0040a9a0, 0x0040aca0,
// 0x0040fff0, 0x00410550) and OnPaint; OnQueryNewPalette from OnPaletteChanged, CCoverPage::OnQueryNewPalette 0x00408d60 and the
// pages' adjustor stubs 0x004014e0 / 0x0040a310.
// Ported from applets/healthkit src/dibstatic.h (read-only; there from Owner's Kit's FINAL version), cut to the 16 members this
// program has (Owner's Kit's set: Health Kit's FillBackground / SetPaletteEntry164 and its GetWindowDC fake declaration are not here),
// every address re-keyed (archive/match/rekey_g7_8.py) and checked by archive/match/verify_ported_g7_8.py
// (archive/logs/verify-ported-g7-8.log: the 16 members identical (masked) to Health Kit's 0x0040a100..0x0040aaef (+0x2270) and to
// Owner's Kit's 0x0040a5e0..0x0040afcf).
// CWeightFont (src/weightfont.h) is in the same queue 7. IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and the message map are written out
// in src/dibstatic.cpp. No ORIGINAL BUG in the 16 members (Health Kit's tags belonged to FillBackground / SetPaletteEntry164).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CDIBPal;  // src/dibpal.h

#pragma pack(push, 1)
// Picture control showing a 256-colour bitmap the program can draw into.
class CDIBStatic : public CStatic {  // 0x64 bytes, vtable 0x00413408 (49 slots = CStatic's 47 (vtable 0x004121f0) + Create +0xbc +
                                     // OnCreate +0xc0, then 0; CRegistryHandler's vtable 0x004134d0 follows), CRuntimeClass
                                     // 0x004166b8 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBStatic;        // 0x004166b8 (its _GetBaseClass, 0x0040c3e0, returns RUNTIME_CLASS(CStatic))
    static CObject* __stdcall CreateObject();          // 0x0040c370
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040c410

    CDIBStatic();                                      // 0x0040c440 (inline CStatic constructor: CWnd() + vtable 0x004121f0)
    virtual ~CDIBStatic();                             // 0x0040c500 (scalar deleting destructor 0x0040c4e0, vtable +0x04; then
                                                       // ~CString m_fileName and ~CStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040c430
    // new virtuals
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors);  // +0xbc,
                                                       // 0x0040c870 (fileName "" = a blank DIB of the client size in pColors' colours)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x0040c580 (WM_CREATE, reached through the vcall thunk 0x0040cd60)

    // message handlers (message map 0x00413358, entries 0x00413360)
    void OnDestroy();                                  // 0x0040c700 WM_DESTROY
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040c770 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040c7a0 WM_QUERYNEWPALETTE (the pages' adjustor stubs jump to it)
    void OnPaint();                                    // 0x0040c840 WM_PAINT
    BOOL OnEraseBkgnd(CDC* pDC);                       // 0x0040c860 WM_ERASEBKGND

    BOOL LoadDIB();                                    // 0x0040c8b0 (invented name) new CDIB: Load(m_fileName) or CreateDIB, then MakeBitmap
    BOOL CreateDIB();                                  // 0x0040c9c0 (invented name) blank DIB of the client size (needs m_pColors)
    BOOL MakeBitmap();                                 // 0x0040ca10 (invented name) CDIBPal + the DIB section the CDIB then draws into
    void Draw(RECT* pRect, int x, int y);              // 0x0040cc00 blits the part of the image inside *pRect (NULL: the client
                                                       // rectangle), source offset (x, y), to the window at (m_x, m_y) + that part

    static const AFX_MSGMAP messageMap;                // 0x00413358 (entries 0x00413360)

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
