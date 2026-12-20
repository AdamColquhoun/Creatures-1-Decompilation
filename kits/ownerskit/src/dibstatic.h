// ---- Overview (plain English) ----
// CDIBStatic is a picture control: a child window that shows an 8-bit bitmap (a .bmp file, or a
// blank bitmap of the window's size) with its own palette. The trick is that the bitmap's pixels
// live in a Windows "DIB section", so other code (photos, the certificate text, sprites) can draw
// straight into m_pDIB's pixels and then call Draw to copy the changed area to the screen.
// Every page with a picture (cover, certificate, photo album) has one.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") bitmap control (reconstruction; queue 7, ticks 6-7 prep 2026-12-06; members in
// src/dibstatic.cpp). CDIBStatic is a CStatic (SS_BITMAP style) that shows a CDIB: Create(...) stores the file name, the style flags and
// an optional colour table and creates the child window; WM_CREATE (OnCreate) loads the .bmp (or makes a blank DIB of the client size
// from the colour table), builds a CDIBPal and an 8-bit DIB section over WORD palette indices (MakeBitmap: the DIB's pixels are copied
// into the section and the CDIB then points at the section's bits, m_bMyBits = FALSE, so drawing into the CDIB draws into the section),
// then centres the image (style bit 0) and / or sizes the control and its parent to the image (bit 1). Draw(pRect, x, y) blits the
// section to the window (CClientDC, palette selected), OnPaint draws everything, the palette messages realise the palette.
// Users here (direct calls / jumps found in OwnersKit.exe's bytes): constructed as members by the page constructors 0x004025b0
// (CPhotoPage), 0x00406bf0 (CCoverPage) and 0x0040c630 (CCertificatePage); Draw from CPhotoPage code (0x00403680 / 0x00403760 /
// 0x00403aa0); OnQueryNewPalette from OnPaletteChanged and the pages' adjustor stubs (0x00403060, CCoverPage's jump at 0x00406f06,
// 0x0040ca30); Create only through the vtable (+0xbc).
// Ported from applets/breederskit src/dibstatic.h (read-only, its FINAL version; = Funeral Kit's / Injector's / Score Kit's), every
// address re-keyed by archive/match/rekey_g6_7.py and checked against this program's bytes by archive/match/verify_ported_g6.py
// (archive/logs/verify-ported-g6.log: the 16 members byte-identical to Breeder's Kit's 0x00404750..0x0040513f modulo relocations / call
// targets). Breeder's Kit's FillBackground (0x00405140) is absent from this program and dropped. CWeightFont (src/weightfont.h) is in
// the same queue 7. IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and the message map are written out in src/dibstatic.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CDIBPal;  // src/dibpal.h

#pragma pack(push, 1)
// The picture control; see the overview above.
class CDIBStatic : public CStatic {  // 0x64 bytes, vtable 0x0040f2a0 (49 slots = CStatic's 47 (vtable 0x0040e590) + Create +0xbc +
                                     // OnCreate +0xc0), CRuntimeClass 0x00412678 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBStatic;        // 0x00412678 (its _GetBaseClass, 0x0040a650, returns RUNTIME_CLASS(CStatic))
    static CObject* __stdcall CreateObject();          // 0x0040a5e0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040a680

    CDIBStatic();                                      // 0x0040a6b0 (inline CStatic constructor: CWnd() + vtable 0x0040e590)
    virtual ~CDIBStatic();                             // 0x0040a770 (scalar deleting destructor 0x0040a750, vtable +0x04; then
                                                       // ~CString m_fileName and ~CStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040a6a0
    // new virtuals
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors);  // +0xbc,
                                                       // 0x0040aae0 (fileName "" = a blank DIB of the client size in pColors' colours)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x0040a7f0 (WM_CREATE, reached through the vcall thunk 0x0040afd0)

    // message handlers (message map 0x0040f1f0, entries 0x0040f1f8)
    void OnDestroy();                                  // 0x0040a970 WM_DESTROY
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040a9e0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040aa10 WM_QUERYNEWPALETTE (the pages' adjustor stubs jump to it)
    void OnPaint();                                    // 0x0040aab0 WM_PAINT
    BOOL OnEraseBkgnd(CDC* pDC);                       // 0x0040aad0 WM_ERASEBKGND

    BOOL LoadDIB();                                    // 0x0040ab20 (invented name) new CDIB: Load(m_fileName) or CreateDIB, then MakeBitmap
    BOOL CreateDIB();                                  // 0x0040ac30 (invented name) blank DIB of the client size (needs m_pColors)
    BOOL MakeBitmap();                                 // 0x0040ac80 (invented name) CDIBPal + the DIB section the CDIB then draws into
    void Draw(RECT* pRect, int x, int y);              // 0x0040ae70 blits the part of the image inside *pRect (NULL: the client
                                                       // rectangle), source offset (x, y), to the window at (m_x, m_y) + that part

    static const AFX_MSGMAP messageMap;                // 0x0040f1f0 (entries 0x0040f1f8)

// ---- data ----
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
