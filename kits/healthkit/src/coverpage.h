// ---- Overview (plain English) ----
// CCoverPage is the first tab of the kit: just a picture ("Health.bmp" for the Health Kit) shown while
// the kit connects to the game and as a title page afterwards.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") cover page of the property sheet (reconstruction; members in src/coverpage.cpp).
// CCoverPage is the first page of CPropSheet (its member m_coverPage at +0xb0, set up and added by CPropSheet::CreateSheet 0x004072d0):
// dialog template IDD 140 with a static control 0x474 (m_frame, DDX_Control) in which OnInitDialog creates a CDIBStatic (m_picture)
// showing the sheet's .bmp (m_text: "Health.bmp" 0x004167b0, from CHealthSheet's +0xf8 virtual 0x00410010); Setup gives the page its
// sheet, its tab title, the picture file name, the sheet's font (WM_SETFONT in OnCreate, CDialog::OnSetFont) and the application icon
// (PSP_USEHICON, icon group 128). The palette messages are passed to the picture.
// FULL DECLARATION (queue 11, queue groups 11-12 prep 2026-12-12; ported from applets/ownerskit src/coverpage.h (read-only, its FINAL
// version; = Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's) with Breeder's Kit's OnTimer member restored (applets/breederskit
// src/coverpage.h, read-only), every address re-keyed and checked against this program's bytes by archive/match/verify_ported_g11_12.py
// (archive/logs/verify-ported-g11-12.log): the 16 Owner's Kit members are byte-identical to its 0x00406b20..0x00406fa0 (-0x55a0) and all
// 17 to Breeder's Kit's 0x00403b90..0x00404020 (-0x2610) modulo relocations / call targets.
// OnTimer 0x00401a10 is this file's own member here (message map entry 3, WM_TIMER; CWnd::Default; RET 4), as in Breeder's Kit; Owner's
// Kit had folded it with CPedigreePage's identical handler (its another exe: one of BreedersKit.exe / OwnersKit.exe 0x00404c40) and left it unhooked.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and the message map are written out in src/coverpage.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;  // src/propsheet.h

// A tab showing one picture.
class CCoverPage : public CPropertyPage {  // 0x148 bytes, vtable 0x00412168 (61 slots + 0; CStatic's 0x00412260 follows), CRuntimeClass
                                           // 0x00416090 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCoverPage;        // 0x00416090 (its _GetBaseClass, 0x004015f0, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00401580
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00401620

    enum { IDD = 140 };                                // the dialog template (0x8c)
    CCoverPage();                                      // 0x00401650 (CPropSheet's constructors 0x00406de0 / 0x00407000 build their member)
    virtual ~CCoverPage();                             // 0x00401770 (scalar deleting destructor 0x00401750, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
                                                       // ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401640
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00401830
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x004018e0
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x004018d0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00401a00
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x004019f0

    // 0x00401970 (provisional name; thiscall, 4 arguments, returns TRUE; caller CPropSheet::CreateSheet 0x004072d0 with (this sheet,
    // NULL, text, m_font)): stores the sheet, title and text, sets the page's PSP_USETITLE | PSP_USEHICON flags, its title (m_title) and
    // icon (resource 128), and the font
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font);

    // message handlers (message map 0x004120b8, entries 0x004120c0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00401850 WM_CREATE
    void OnDestroy();                                  // 0x004018a0 WM_DESTROY
    void OnPaint();                                    // 0x00401940 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00401a10 WM_TIMER
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00401950 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00401960 WM_QUERYNEWPALETTE

    static const AFX_MSGMAP messageMap;                // 0x004120b8 (entries 0x004120c0)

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
