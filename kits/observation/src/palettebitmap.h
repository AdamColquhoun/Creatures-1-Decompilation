// ---- Overview (plain English) ----
// A bitmap resource plus its own palette, for drawing 256-colour pictures correctly (used by the
// cover page and the alert box).
// observation.exe (Creatures 1 applet "Observation Kit") palette bitmap (reconstruction; tick 7-9 prep, queue 9; the constructor in
// src/palettebitmap.cpp): CPaletteBitmap (invented name), a small helper class of its own source file (0x00402800..0x00402b9f) that loads
// a bitmap resource as a DIB section (LoadImage, LR_CREATEDIBSECTION) into its CBitmap member and keeps a copy of the resource's
// BITMAPINFO header + colour table (m_hDib / m_pDib) and a CPalette made from that colour table, for the pages / dialogs that paint the
// bitmap with its own palette: CCoverPage (bitmap 0x88, src/coverpage.h) and CAlertDlg (0x93 / 0x94 / 0x95, src/alertdlg.h).
// NOT a CObject: new / delete are the global operators (CCoverPage::OnInitDialog's unwind funclet 0x00402ec0 and both destructors call
// the global operator delete; a CObject-derived class uses CObject's copy 0x00401750), and the object's first dword is the CBitmap vtable
// 0x00408728 (its member m_bitmap), no vtable of its own. Its destructor is inline (it has no out-of-line copy; CCoverPage::~CCoverPage
// 0x00402d10 and CAlertDlg::~CAlertDlg 0x00404cd0 expand it: delete m_palette through its virtual destructor, GlobalUnlock / GlobalFree
// m_hDib, then ~CBitmap (the inline copy 0x00402ae0)). No counterpart in Funeral Kit / Injector / Score Kit (they use CDIB / CDIBPal).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Bitmap with palette. m_bitmap: the picture; m_hDib / m_pDib / m_dibSize: a copy of its header and
// colour table; m_palette / m_hasPalette: the palette made from it; m_width / m_height: its size.
class CPaletteBitmap {  // 0x28 bytes (CCoverPage::OnInitDialog / CAlertDlg::OnInitDialog: new 0x28)
public:
    CPaletteBitmap(UINT nIDResource);  // 0x00402800
    ~CPaletteBitmap()                  // inline (expanded in CCoverPage::~CCoverPage 0x00402d10 and CAlertDlg::~CAlertDlg 0x00404cd0)
    {
        if (m_palette != NULL)
            delete m_palette;
        if (m_hDib != NULL) {
            ::GlobalUnlock(m_hDib);
            ::GlobalFree(m_hDib);
        }
    }

    CBitmap m_bitmap;      // +0x00 the DIB section (LoadImage + Attach; its vtable 0x00408728 is the object's first dword)
    DWORD m_unknown08;     // +0x08 never written or read in the program
    HGLOBAL m_hDib;        // +0x0c GHND block: a copy of the resource's BITMAPINFO header + colour table (m_dibSize bytes)
    LPVOID m_pDib;         // +0x10 the block, locked (never unlocked before the destructor's GlobalUnlock)
    DWORD m_dibSize;       // +0x14 sizeof(BITMAPINFO) + 4 * the colour count (0x2c + 4 * n)
    CPalette* m_palette;   // +0x18 created from the colour table (new CPalette + CreatePalette); NULL without a palette
    BOOL m_hasPalette;     // +0x1c TRUE once m_palette is made
    LONG m_width;          // +0x20 biWidth of the resource
    LONG m_height;         // +0x24 biHeight of the resource
};
VALIDATE_SIZE(CPaletteBitmap, 0x28);
VALIDATE_OFFSET(CPaletteBitmap, m_bitmap, 0x00);
VALIDATE_OFFSET(CPaletteBitmap, m_unknown08, 0x08);
VALIDATE_OFFSET(CPaletteBitmap, m_hDib, 0x0c);
VALIDATE_OFFSET(CPaletteBitmap, m_pDib, 0x10);
VALIDATE_OFFSET(CPaletteBitmap, m_dibSize, 0x14);
VALIDATE_OFFSET(CPaletteBitmap, m_palette, 0x18);
VALIDATE_OFFSET(CPaletteBitmap, m_hasPalette, 0x1c);
VALIDATE_OFFSET(CPaletteBitmap, m_width, 0x20);
VALIDATE_OFFSET(CPaletteBitmap, m_height, 0x24);
