// ---- Overview (plain English) ----
// CCoverPage: the picture-only first page of the kit's window (Jigsaw.bmp in the Injector).
// Injector.exe (Creatures 1 applet "Object Injector") cover page of the property sheet (reconstruction; members in src/coverpage.cpp).
// CCoverPage is the first page of CPropSheet (its member m_coverPage at +0xb0, set up and added by CPropSheet::CreateSheet 0x00409160):
// dialog template IDD 140 with a static control 0x474 (m_frame, DDX_Control) in which OnInitDialog creates a CDIBStatic (m_picture)
// showing the sheet's .bmp (m_text: "Jigsaw.bmp", from CInjectorSheet's +0xf8 virtual 0x00405490); Setup gives the page its sheet, its tab title, the picture file name, the
// sheet's font (WM_SETFONT in OnCreate, CDialog::OnSetFont) and the application icon (PSP_USEHICON). The palette messages are passed
// to the picture. No Hatchery counterpart.
// FULL DECLARATION (queue 11; Score Kit's src/coverpage.h, re-keyed by archive/match/rekey_dibstatic_coverpage.py): replaces the tick-5
// minimal one (moved to archive/backups/coverpage.h.minimal-tick5); ctor / dtor / Setup signatures unchanged.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and the message map are written out in src/coverpage.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;  // src/propsheet.h

// The cover page: one picture in a frame.
class CCoverPage : public CPropertyPage {  // 0x148 bytes, vtable 0x0040b568 (61 slots), CRuntimeClass 0x0040e210 (schema 0xffff,
                                           // CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCoverPage;        // 0x0040e210 (its _GetBaseClass, 0x00404120, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x004040b0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00404150

    enum { IDD = 140 };                                // the dialog template (0x8c)
    CCoverPage();                                      // 0x00404180 (CPropSheet's constructor builds its member)
    virtual ~CCoverPage();                             // 0x004042a0 (scalar deleting destructor 0x00404280, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
                                                       // ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00404170
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00404360
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00404410
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00404400 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00404530
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00404520

    // 0x004044a0 (provisional name; thiscall, 4 arguments, returns TRUE; caller CPropSheet::CreateSheet with (this sheet, NULL,
    // text, m_font)): stores the sheet, title and text, sets the page's PSP_USETITLE | PSP_USEHICON flags, its title (m_title) and
    // icon (resource 128), and the font
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font);

    // message handlers (message map 0x0040b4b8, entries 0x0040b4c0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00404380 WM_CREATE
    void OnDestroy();                                  // 0x004043d0 WM_DESTROY
    void OnPaint();                                    // 0x00404470 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00404540 WM_TIMER
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00404480 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00404490 WM_QUERYNEWPALETTE

    static const AFX_MSGMAP messageMap;                // 0x0040b4b8 (entries 0x0040b4c0)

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
