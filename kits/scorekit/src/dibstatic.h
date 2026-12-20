// ---- Overview (plain English) ----
// Declares CDIBStatic, a child window that shows a CDIB picture. The picture's pixels live in a Windows
// "DIB section", so code can draw into the CDIB and then call Draw to copy the result to the screen.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) bitmap control (reconstruction; members in src/dibstatic.cpp). CDIBStatic is a
// CStatic (SS_BITMAP style) that shows a CDIB: Create(...) stores the file name, the style flags and an optional colour table and
// creates the child window; WM_CREATE (OnCreate) loads the .bmp (or makes a blank DIB of the client size from the colour table),
// builds a CDIBPal and an 8-bit DIB section over WORD palette indices (MakeBitmap: the DIB's pixels are copied into the section and
// the CDIB then points at the section's bits, m_bMyBits = FALSE, so drawing into the CDIB draws into the section), then centres the
// image (style bit 0) and / or sizes the control and its parent to the image (bit 1). Draw(pRect, x, y) blits the section to the
// window (CClientDC, palette selected), OnPaint draws everything, the palette messages realise the palette.
// Users: CCoverPage (member +0xa4: Create(this + 0x108, &rect, m_text, 0x474, 1, NULL) in its OnInitDialog 0x00403880; its palette
// handler 0x00403900 calls OnQueryNewPalette 0x00403e10), CScorePage (seven members built by its constructor 0x004073a0, Create
// through the vtable +0xbc, Draw from 0x00408130 / 0x004084e0 / 0x00408980 / 0x00409300).
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and the message map are written out in src/dibstatic.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CDIBPal;  // src/dibpal.h

#pragma pack(push, 1)
// A picture control: a static window that owns a CDIB, its palette and a DIB section.
class CDIBStatic : public CStatic {  // 0x64 bytes, vtable 0x0040a800 (49 slots = CStatic's 47 (vtable 0x0040a690) + Create +0xbc +
                                     // OnCreate +0xc0), CRuntimeClass 0x0040c300 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBStatic;        // 0x0040c300 (its _GetBaseClass, 0x00403a50, returns RUNTIME_CLASS(CStatic))
    static CObject* __stdcall CreateObject();          // 0x004039e0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00403a80

    CDIBStatic();                                      // 0x00403ab0 (inline CStatic constructor: CWnd() + vtable 0x0040a690)
    virtual ~CDIBStatic();                             // 0x00403b70 (scalar deleting destructor 0x00403b50, vtable +0x04; then
                                                       // ~CString m_fileName and ~CStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00403aa0
    // new virtuals
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors);  // +0xbc,
                                                       // 0x00403ee0 (fileName "" = a blank DIB of the client size in pColors' colours)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x00403bf0 (WM_CREATE, reached through the vcall thunk 0x004043d0)

    // message handlers (message map 0x0040a750, entries 0x0040a758)
    void OnDestroy();                                  // 0x00403d70 WM_DESTROY
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00403de0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00403e10 WM_QUERYNEWPALETTE (CCoverPage calls it too)
    void OnPaint();                                    // 0x00403eb0 WM_PAINT
    BOOL OnEraseBkgnd(CDC* pDC);                       // 0x00403ed0 WM_ERASEBKGND

    BOOL LoadDIB();                                    // 0x00403f20 (invented name) new CDIB: Load(m_fileName) or CreateDIB, then MakeBitmap
    BOOL CreateDIB();                                  // 0x00404030 (invented name) blank DIB of the client size (needs m_pColors)
    BOOL MakeBitmap();                                 // 0x00404080 (invented name) CDIBPal + the DIB section the CDIB then draws into
    void Draw(RECT* pRect, int x, int y);              // 0x00404270 blits the part of the image inside *pRect (NULL: the client
                                                       // rectangle), source offset (x, y), to the window at (m_x, m_y) + that part

    static const AFX_MSGMAP messageMap;                // 0x0040a750 (entries 0x0040a758)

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
