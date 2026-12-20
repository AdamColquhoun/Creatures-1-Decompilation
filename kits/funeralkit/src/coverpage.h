// ---- Overview (plain English) ----
// The first tab of every kit: just the kit's title picture (for the Funeral Kit, "Funeral.bmp") with the
// application icon on the tab. It owns no data beyond the picture control.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") cover page of the property sheet (reconstruction; members in src/coverpage.cpp).
// CCoverPage is the first page of CPropSheet (its member m_coverPage at +0xb0, set up and added by CPropSheet::CreateSheet 0x00404070):
// dialog template IDD 140 with a static control 0x474 (m_frame, DDX_Control) in which OnInitDialog creates a CDIBStatic (m_picture)
// showing the sheet's .bmp (m_text: "Funeral.bmp" 0x00411460, from CFuneralSheet's +0xf8 virtual 0x00407420); Setup gives the page its sheet, its tab title, the picture file name, the
// sheet's font (WM_SETFONT in OnCreate, CDialog::OnSetFont) and the application icon (PSP_USEHICON). The palette messages are passed
// to the picture. No Hatchery counterpart.
// FULL DECLARATION (ticks 5-8, queue 8; Injector's src/coverpage.h (itself Score Kit's), re-keyed by archive/match/rekey_g5_8.py; all 17
// members identical modulo addresses, archive/logs/pair-coverpage.log).
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and the message map are written out in src/coverpage.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;  // src/propsheet.h

// The title-picture tab (see the overview above).
class CCoverPage : public CPropertyPage {  // 0x148 bytes, vtable 0x0040e998 (61 slots), CRuntimeClass 0x00411348 (schema 0xffff,
                                           // CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCoverPage;        // 0x00411348 (its _GetBaseClass, 0x00405960, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x004058f0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00405990

    enum { IDD = 140 };                                // the dialog template (0x8c)
    CCoverPage();                                      // 0x004059c0 (CPropSheet's constructor builds its member)
    virtual ~CCoverPage();                             // 0x00405ae0 (scalar deleting destructor 0x00405ac0, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
                                                       // ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004059b0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00405ba0
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00405c50
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00405c40 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00405d70
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00405d60

    // 0x00405ce0 (provisional name; thiscall, 4 arguments, returns TRUE; caller CPropSheet::CreateSheet with (this sheet, NULL,
    // text, m_font)): stores the sheet, title and text, sets the page's PSP_USETITLE | PSP_USEHICON flags, its title (m_title) and
    // icon (resource 128), and the font
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font);

    // message handlers (message map 0x0040e8e8, entries 0x0040e8f0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00405bc0 WM_CREATE
    void OnDestroy();                                  // 0x00405c10 WM_DESTROY
    void OnPaint();                                    // 0x00405cb0 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00405d80 WM_TIMER
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00405cc0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00405cd0 WM_QUERYNEWPALETTE

    static const AFX_MSGMAP messageMap;                // 0x0040e8e8 (entries 0x0040e8f0)

    // m_pSheet: the owning window.
    CPropSheet* m_pSheet;      // +0x8c the owning sheet (Setup); OnCreate fails without it
    // m_title: the tab title (here NULL is passed, so it is empty).
    CString m_title;           // +0x90 the tab title (m_psp.pszTitle)
    // m_text: the picture's file name.
    CString m_text;            // +0x94 the picture's .bmp file name (m_picture's Create)
    // m_unknown98: unused.
    DWORD m_unknown98[2];      // +0x98 not used by the page's members (nor by the constructor)
    // m_pFont: the kit's font.
    CFont* m_pFont;            // +0xa0 the sheet's font (WM_SETFONT in OnCreate, OnSetFont)
    // m_picture: the title picture.
    CDIBStatic m_picture;      // +0xa4 the picture (created in OnInitDialog inside m_frame)
    // m_frame: the dialog control the picture is placed in.
    CStatic m_frame;           // +0x108 the dialog's static control 0x474 (DDX_Control)
};
VALIDATE_SIZE(CCoverPage, 0x148);
VALIDATE_OFFSET(CCoverPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CCoverPage, m_title, 0x90);
VALIDATE_OFFSET(CCoverPage, m_text, 0x94);
VALIDATE_OFFSET(CCoverPage, m_pFont, 0xa0);
VALIDATE_OFFSET(CCoverPage, m_picture, 0xa4);
VALIDATE_OFFSET(CCoverPage, m_frame, 0x108);
