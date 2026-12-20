// ---- Overview (plain English) ----
// A picture control for 256-colour images. It loads a .bmp, makes a palette for it and copies the pixels into a
// Windows "DIB section" (a bitmap whose pixel memory the program can write directly). After that the CDIB's
// pixel pointer points at the DIB section, so anything drawn into the CDIB (photos, sprites) appears on screen
// at the next Draw. The grave, photo-album, unmarked and cover tabs each use one.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") bitmap control (reconstruction; members in src/dibstatic.cpp). CDIBStatic is a
// CStatic (SS_BITMAP style) that shows a CDIB: Create(...) stores the file name, the style flags and an optional colour table and
// creates the child window; WM_CREATE (OnCreate) loads the .bmp (or makes a blank DIB of the client size from the colour table),
// builds a CDIBPal and an 8-bit DIB section over WORD palette indices (MakeBitmap: the DIB's pixels are copied into the section and
// the CDIB then points at the section's bits, m_bMyBits = FALSE, so drawing into the CDIB draws into the section), then centres the
// image (style bit 0) and / or sizes the control and its parent to the image (bit 1). Draw(pRect, x, y) blits the section to the
// window (CClientDC, palette selected), OnPaint draws everything, the palette messages realise the palette.
// Users: CCoverPage (member +0xa4: Create(this + 0x108, &rect, m_text, 0x474, 1, NULL) in its OnInitDialog 0x00405c50; its palette
// handler 0x00405cd0 calls OnQueryNewPalette 0x00405230) and Funeral Kit's own pages (queue 14-17): the constructors of CPhotoPage
// 0x00401920 (two members), CUnMarkedPage 0x00408980 and CGravePage 0x00408d70 build members; Draw from CPhotoPage 0x00402e00 /
// 0x00403110 and CGravePage 0x0040a2b0; OnQueryNewPalette from CPhotoPage 0x004025e0 and CGravePage 0x00409810.
// The same source as Injector's / Score Kit's CDIBStatic (ported from applets/injector src/dibstatic.h, re-keyed by
// archive/match/rekey_g5_8.py; all 16 members identical modulo addresses, archive/logs/pair-dibstatic.log; Injector's CWeightFont,
// declared in its own header, is absent from FuneralKit.exe).
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and the message map are written out in src/dibstatic.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CDIBPal;  // src/dibpal.h

#pragma pack(push, 1)
// A 256-colour picture control (see the overview above).
class CDIBStatic : public CStatic {  // 0x64 bytes, vtable 0x0040e820 (49 slots = CStatic's 47 (vtable 0x0040e3e0) + Create +0xbc +
                                     // OnCreate +0xc0), CRuntimeClass 0x00411308 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBStatic;        // 0x00411308 (its _GetBaseClass, 0x00404e70, returns RUNTIME_CLASS(CStatic))
    static CObject* __stdcall CreateObject();          // 0x00404e00
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00404ea0

    CDIBStatic();                                      // 0x00404ed0 (inline CStatic constructor: CWnd() + vtable 0x0040e3e0)
    virtual ~CDIBStatic();                             // 0x00404f90 (scalar deleting destructor 0x00404f70, vtable +0x04; then
                                                       // ~CString m_fileName and ~CStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00404ec0
    // new virtuals
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors);  // +0xbc,
                                                       // 0x00405300 (fileName "" = a blank DIB of the client size in pColors' colours)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x00405010 (WM_CREATE, reached through the vcall thunk 0x004057f0)

    // message handlers (message map 0x0040e770, entries 0x0040e778)
    void OnDestroy();                                  // 0x00405190 WM_DESTROY
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00405200 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00405230 WM_QUERYNEWPALETTE (CCoverPage calls it too)
    void OnPaint();                                    // 0x004052d0 WM_PAINT
    BOOL OnEraseBkgnd(CDC* pDC);                       // 0x004052f0 WM_ERASEBKGND

    BOOL LoadDIB();                                    // 0x00405340 (invented name) new CDIB: Load(m_fileName) or CreateDIB, then MakeBitmap
    BOOL CreateDIB();                                  // 0x00405450 (invented name) blank DIB of the client size (needs m_pColors)
    BOOL MakeBitmap();                                 // 0x004054a0 (invented name) CDIBPal + the DIB section the CDIB then draws into
    void Draw(RECT* pRect, int x, int y);              // 0x00405690 blits the part of the image inside *pRect (NULL: the client
                                                       // rectangle), source offset (x, y), to the window at (m_x, m_y) + that part

    static const AFX_MSGMAP messageMap;                // 0x0040e770 (entries 0x0040e778)

    // m_fileName: the .bmp to show.
    CString m_fileName;   // +0x40 the .bmp to load ("" = CreateDIB)
    // m_pColors: colours for a blank image when no file is given.
    RGBQUAD* m_pColors;   // +0x44 colour table of the blank DIB (CreateDIB); NOT set by the constructor
    // m_pDIB: the image (its pixels live in the DIB section).
    CDIB* m_pDIB;         // +0x48 the image (its bits are the DIB section's after MakeBitmap)
    // m_pPal: the image's palette.
    CDIBPal* m_pPal;      // +0x4c its palette
    // m_pBMI: the header used to create the DIB section (colours given as palette indices).
    BITMAPINFO* m_pBMI;   // +0x50 0x228-byte block: the CDIB's header (biClrUsed = 0) + 256 WORD palette indices 0..255 (DIB_PAL_COLORS)
    // m_hBitmap: the DIB section.
    HBITMAP m_hBitmap;    // +0x54 the DIB section
    // m_style: 1 = centre the image, 2 = resize the control and its parent to fit the image.
    DWORD m_style;        // +0x58 bit 0: centre the image in the client area; bit 1: size the control and its parent to the image;
                          // NOT set by the constructor
    // m_x / m_y: where the image's top-left corner is drawn inside the control.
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
