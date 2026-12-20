// ---- Overview (plain English) ----
// CDIBStatic: a child window showing a 256-colour picture from a .bmp file; the program can draw into
// its CDIB and then call Draw to update the screen.
// Injector.exe (Creatures 1 applet "Object Injector") bitmap control (reconstruction; members in src/dibstatic.cpp). CDIBStatic is a
// CStatic (SS_BITMAP style) that shows a CDIB: Create(...) stores the file name, the style flags and an optional colour table and
// creates the child window; WM_CREATE (OnCreate) loads the .bmp (or makes a blank DIB of the client size from the colour table),
// builds a CDIBPal and an 8-bit DIB section over WORD palette indices (MakeBitmap: the DIB's pixels are copied into the section and
// the CDIB then points at the section's bits, m_bMyBits = FALSE, so drawing into the CDIB draws into the section), then centres the
// image (style bit 0) and / or sizes the control and its parent to the image (bit 1). Draw(pRect, x, y) blits the section to the
// window (CClientDC, palette selected), OnPaint draws everything, the palette messages realise the palette.
// Users: CCoverPage (member +0xa4: Create(this + 0x108, &rect, m_text, 0x474, 1, NULL) in its OnInitDialog 0x00404410; its palette
// handler 0x00404490 calls OnQueryNewPalette 0x00408780), CObjectInjectorDlg (nine members +0x324..+0x644, step 0x64, built by its
// constructor 0x00401460, Create through the vtable +0xbc from 0x00402b20, Draw from 0x00402b20 / 0x00403170 / 0x00403ab0;
// its palette handler 0x00402e60 jumps to OnQueryNewPalette).
// IMPLEMENT_DYNCREATE(CDIBStatic, CStatic) and the message map are written out in src/dibstatic.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CDIB;     // src/dib.h
class CDIBPal;  // src/dibpal.h

#pragma pack(push, 1)
// A picture control (static control showing a CDIB through a DIB section).
class CDIBStatic : public CStatic {  // 0x64 bytes, vtable 0x0040bb40 (49 slots = CStatic's 47 (vtable 0x0040b2c8) + Create +0xbc +
                                     // OnCreate +0xc0), CRuntimeClass 0x0040e548 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBStatic;        // 0x0040e548 (its _GetBaseClass, 0x004083c0, returns RUNTIME_CLASS(CStatic))
    static CObject* __stdcall CreateObject();          // 0x00408350
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004083f0

    CDIBStatic();                                      // 0x00408420 (inline CStatic constructor: CWnd() + vtable 0x0040b2c8)
    virtual ~CDIBStatic();                             // 0x004084e0 (scalar deleting destructor 0x004084c0, vtable +0x04; then
                                                       // ~CString m_fileName and ~CStatic)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00408410
    // new virtuals
    virtual BOOL Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors);  // +0xbc,
                                                       // 0x00408850 (fileName "" = a blank DIB of the client size in pColors' colours)
    virtual int OnCreate(LPCREATESTRUCT lpCreateStruct);  // +0xc0, 0x00408560 (WM_CREATE, reached through the vcall thunk 0x00408d40)

    // message handlers (message map 0x0040ba90, entries 0x0040ba98)
    void OnDestroy();                                  // 0x004086e0 WM_DESTROY
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00408750 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00408780 WM_QUERYNEWPALETTE (CCoverPage calls it too)
    void OnPaint();                                    // 0x00408820 WM_PAINT
    BOOL OnEraseBkgnd(CDC* pDC);                       // 0x00408840 WM_ERASEBKGND

    BOOL LoadDIB();                                    // 0x00408890 (invented name) new CDIB: Load(m_fileName) or CreateDIB, then MakeBitmap
    BOOL CreateDIB();                                  // 0x004089a0 (invented name) blank DIB of the client size (needs m_pColors)
    BOOL MakeBitmap();                                 // 0x004089f0 (invented name) CDIBPal + the DIB section the CDIB then draws into
    void Draw(RECT* pRect, int x, int y);              // 0x00408be0 blits the part of the image inside *pRect (NULL: the client
                                                       // rectangle), source offset (x, y), to the window at (m_x, m_y) + that part

    static const AFX_MSGMAP messageMap;                // 0x0040ba90 (entries 0x0040ba98)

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
