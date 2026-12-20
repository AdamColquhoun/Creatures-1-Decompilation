// ---- Overview (plain English) ----
// The cover page: the first tab of the kit's window, which simply shows a full-page picture
// ("Sex.bmp" for Breeder's Kit) while the kit is connecting to the game. Once connected, the real
// pages are added as further tabs.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") cover page of the property sheet (reconstruction; members in src/coverpage.cpp).
// CCoverPage is the first page of CPropSheet (its member m_coverPage at +0xb0, set up and added by CPropSheet::CreateSheet 0x00405f20):
// dialog template IDD 140 with a static control 0x474 (m_frame, DDX_Control) in which OnInitDialog creates a CDIBStatic (m_picture)
// showing the sheet's .bmp (m_text: "Sex.bmp" 0x00412650, from CSexSheet's +0xf8 virtual 0x0040ae50); Setup gives the page its sheet,
// its tab title, the picture file name, the sheet's font (WM_SETFONT in OnCreate, CDialog::OnSetFont) and the application icon
// (PSP_USEHICON, icon group 128). The palette messages are passed to the picture.
// FULL DECLARATION (queue 8, tick 8 prep 2026-12-05; ported from applets/funeralkit src/coverpage.h, re-keyed to BreedersKit.exe: all 17
// members identical to Funeral Kit's 0x004058f0..0x00405d80 byte for byte modulo relocations / call targets, archive/logs/pair-coverpage-g8.log
// and archive/logs/verify-coverpage-bytes-g8.log).
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and the message map are written out in src/coverpage.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;  // src/propsheet.h

// A property-sheet tab that displays one bitmap file, with palette handling for 256-colour screens.
class CCoverPage : public CPropertyPage {  // 0x148 bytes, vtable 0x0040f490 (61 slots), CRuntimeClass 0x00412238 (schema 0xffff,
                                           // CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCoverPage;        // 0x00412238 (its _GetBaseClass, 0x00403c00, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00403b90
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00403c30

    enum { IDD = 140 };                                // the dialog template (0x8c)
    CCoverPage();                                      // 0x00403c60 (CPropSheet's constructor builds its member)
    virtual ~CCoverPage();                             // 0x00403d80 (scalar deleting destructor 0x00403d60, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
                                                       // ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00403c50
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00403e40
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00403ef0
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00403ee0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00404010
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00404000

    // 0x00403f80 (provisional name; thiscall, 4 arguments, returns TRUE; caller CPropSheet::CreateSheet 0x00405f20 with (this sheet,
    // NULL, text, m_font)): stores the sheet, title and text, sets the page's PSP_USETITLE | PSP_USEHICON flags, its title (m_title) and
    // icon (resource 128), and the font
    // Setup: called before the page is added; "text" is the picture's file name.
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font);

    // message handlers (message map 0x0040f3e0, entries 0x0040f3e8)
    // Window message handlers (the palette ones let the picture keep its colours on 256-colour displays).
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00403e60 WM_CREATE
    void OnDestroy();                                  // 0x00403eb0 WM_DESTROY
    void OnPaint();                                    // 0x00403f50 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00404020 WM_TIMER
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00403f60 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00403f70 WM_QUERYNEWPALETTE

    static const AFX_MSGMAP messageMap;                // 0x0040f3e0 (entries 0x0040f3e8)

    CPropSheet* m_pSheet;      // +0x8c the owning sheet (Setup); OnCreate fails without it
    CString m_title;           // +0x90 the tab title (m_psp.pszTitle)
    CString m_text;            // +0x94 the picture's .bmp file name (m_picture's Create)
    DWORD m_unknown98[2];      // +0x98 not used by the page's members (nor by the constructor)
    CFont* m_pFont;            // +0xa0 the sheet's font (WM_SETFONT in OnCreate, OnSetFont)
    CDIBStatic m_picture;      // +0xa4 the picture (created in OnInitDialog inside m_frame)
    CStatic m_frame;           // +0x108 the dialog's static control 0x474 (DDX_Control)
};
VALIDATE_SIZE(CCoverPage, 0x148);
VALIDATE_OFFSET(CCoverPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CCoverPage, m_title, 0x90);
VALIDATE_OFFSET(CCoverPage, m_text, 0x94);
VALIDATE_OFFSET(CCoverPage, m_pFont, 0xa0);
VALIDATE_OFFSET(CCoverPage, m_picture, 0xa4);
VALIDATE_OFFSET(CCoverPage, m_frame, 0x108);
