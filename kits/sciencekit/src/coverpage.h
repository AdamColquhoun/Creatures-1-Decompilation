// ---- Overview (plain English) ----
// The cover page: the first tab of the kit's window, which just shows a
// picture (Science.bmp from the game folder) with the program's icon and no
// tab text. It handles the Windows palette messages so the 256-colour picture
// keeps its colours on old 8-bit displays.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") cover page of the property sheet (reconstruction; queue 8 CoverPage, queue
// groups 7-8 prep 2026-12-13; members in src/coverpage.cpp). CCoverPage is the first page of CPropSheet (its member m_coverPage at
// +0xb0, built by CPropSheet's constructor 0x0040b1e0, set up and added by CPropSheet::CreateSheet 0x0040b4b0): dialog template IDD
// 140 with a static control 0x474 (m_frame, DDX_Control) in which OnInitDialog creates a CDIBStatic (m_picture) showing the sheet's
// .bmp (m_text: "Science.bmp" 0x004163e8, from the sheet's +0xf8 virtual 0x00408410); Setup gives the page its sheet, its tab title,
// the picture file name, the sheet's font (+0x214; WM_SETFONT in OnCreate, CDialog::OnSetFont) and the application icon
// (PSP_USEHICON, icon group 128). The palette messages are passed to the picture.
// FULL DECLARATION ported from applets/healthkit src/coverpage.h (read-only; there Owner's Kit's FINAL version + Breeder's Kit's
// OnTimer), every address re-keyed (archive/match/rekey_g7_8.py) and checked against this program's bytes by
// archive/match/verify_ported_g7_8.py (archive/logs/verify-ported-g7-8.log): all 17 members byte-identical to Health Kit's
// 0x00401580..0x00401a1f (+0x7400) modulo relocations / call targets, the 16 Owner's Kit members also to its 0x00406b20..0x00406faf.
// OnTimer 0x00408e10 is this file's own member here (message map entry 3, WM_TIMER; CWnd::Default; RET 4), as in Health Kit / Breeder's
// Kit. IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and the message map are written out in src/coverpage.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;  // src/propsheet.h

// First tab of the sheet: a static picture.
class CCoverPage : public CPropertyPage {  // 0x148 bytes, vtable 0x00412be0 (61 slots + 0; CSprite's 0x00412cd8 follows), CRuntimeClass
                                           // 0x00416418 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCoverPage;        // 0x00416418 (its _GetBaseClass, 0x004089f0, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00408980
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00408a20

    enum { IDD = 140 };                                // the dialog template (0x8c)
    CCoverPage();                                      // 0x00408a50 (CPropSheet's constructor 0x0040b1e0 builds its member)
    virtual ~CCoverPage();                             // 0x00408b70 (scalar deleting destructor 0x00408b50, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
                                                       // ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00408a40
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00408c30
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00408ce0
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00408cd0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00408e00
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00408df0

    // 0x00408d70 (provisional name; thiscall, 4 arguments, returns TRUE; caller CPropSheet::CreateSheet 0x0040b4b0 with (this sheet,
    // NULL, text, m_font)): stores the sheet, title and text, sets the page's PSP_USETITLE | PSP_USEHICON flags, its title (m_title) and
    // icon (resource 128), and the font
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font);

    // message handlers (message map 0x00412b30, entries 0x00412b38)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00408c50 WM_CREATE
    void OnDestroy();                                  // 0x00408ca0 WM_DESTROY
    void OnPaint();                                    // 0x00408d40 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // 0x00408e10 WM_TIMER
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00408d50 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00408d60 WM_QUERYNEWPALETTE

    static const AFX_MSGMAP messageMap;                // 0x00412b30 (entries 0x00412b38)

    // The sheet this page belongs to.
    CPropSheet* m_pSheet;      // +0x8c the owning sheet (Setup); OnCreate fails without it
    // Tab text (empty for the cover page: CreateSheet passes NULL).
    CString m_title;           // +0x90 the tab title (m_psp.pszTitle)
    // File name of the picture to show.
    CString m_text;            // +0x94 the picture's .bmp file name (m_picture's Create)
    // Unused padding.
    DWORD m_unknown98[2];      // +0x98 not used by the page's members (nor by the constructor)
    // Font to use for the page.
    CFont* m_pFont;            // +0xa0 the sheet's font (WM_SETFONT in OnCreate, OnSetFont)
    // The picture control.
    CDIBStatic m_picture;      // +0xa4 the picture (created in OnInitDialog inside m_frame)
    // Placeholder control in the dialog template; the picture is created inside it.
    CStatic m_frame;           // +0x108 the dialog's static control 0x474 (DDX_Control)
};
VALIDATE_SIZE(CCoverPage, 0x148);
VALIDATE_OFFSET(CCoverPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CCoverPage, m_title, 0x90);
VALIDATE_OFFSET(CCoverPage, m_text, 0x94);
VALIDATE_OFFSET(CCoverPage, m_pFont, 0xa0);
VALIDATE_OFFSET(CCoverPage, m_picture, 0xa4);
VALIDATE_OFFSET(CCoverPage, m_frame, 0x108);
