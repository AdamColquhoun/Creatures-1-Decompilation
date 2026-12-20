// ---- Overview (plain English) ----
// The cover page: the first tab of the kit's window, showing a full-page picture ("Owner.bmp"
// for this kit) with the kit's icon on the tab. It is visible on its own while the kit connects
// to the game, and stays as the first tab afterwards.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") cover page of the property sheet (reconstruction; members in src/coverpage.cpp).
// CCoverPage is the first page of CPropSheet (its member m_coverPage at +0xb0, set up and added by CPropSheet::CreateSheet 0x00405da0):
// dialog template IDD 140 with a static control 0x474 (m_frame, DDX_Control) in which OnInitDialog creates a CDIBStatic (m_picture)
// showing the sheet's .bmp (m_text: "Owner.bmp" 0x00412088, from COwnerSheet's +0xf8 virtual 0x004012c0); Setup gives the page its sheet,
// its tab title, the picture file name, the sheet's font (WM_SETFONT in OnCreate, CDialog::OnSetFont) and the application icon
// (PSP_USEHICON, icon group 128). The palette messages are passed to the picture.
// FULL DECLARATION (queue 8, tick 8 prep 2026-12-06; ported from applets/breederskit src/coverpage.h (read-only, its FINAL version; =
// Funeral Kit's / Injector's / Score Kit's), every address re-keyed by archive/match/rekey_coverpage_g8.py and checked against this
// program's bytes (archive/logs/verify-ported-g8.log, archive/logs/pair-coverpage-g8.log): the 16 hooked members are byte-identical to
// Breeder's Kit's 0x00403b90..0x00404010 (+0x2f90) modulo relocations / call targets.
// OnTimer: Breeder's Kit's 17th member (its 0x00404020) has no copy in this file's span. The message map still has ON_WM_TIMER (entry 3
// of 0x0040ebd0), but its handler is 0x00404c40 at the end of CPedigreePage's span, the one body (CWnd::Default; ret 4, byte-identical to
// Breeder's Kit's CCoverPage::OnTimer) that CPedigreePage's message map 0x0040e740 also points at: the linker kept one copy of the two
// identical functions. OnTimer stays declared and defined (src/coverpage.cpp, no RE_HOOK); 0x00404c40 is left to CPedigreePage
// (queue 16), not here.
// IMPLEMENT_DYNCREATE(CCoverPage, CPropertyPage) and the message map are written out in src/coverpage.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;  // src/propsheet.h

// The picture-only first tab; see the overview above.
class CCoverPage : public CPropertyPage {  // 0x148 bytes, vtable 0x0040ec78 (61 slots), CRuntimeClass 0x00412458 (schema 0xffff,
                                           // CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCCoverPage;        // 0x00412458 (its _GetBaseClass, 0x00406b90, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00406b20
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00406bc0

    enum { IDD = 140 };                                // the dialog template (0x8c)
    CCoverPage();                                      // 0x00406bf0 (CPropSheet's constructor builds its member)
    virtual ~CCoverPage();                             // 0x00406d10 (scalar deleting destructor 0x00406cf0, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CDIBStatic m_picture, ~CString m_text / m_title,
                                                       // ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00406be0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00406dd0
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00406e80
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00406e70 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00406fa0
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00406f90

    // 0x00406f10 (provisional name; thiscall, 4 arguments, returns TRUE; caller CPropSheet::CreateSheet 0x00405da0 with (this sheet,
    // NULL, text, m_font)): stores the sheet, title and text, sets the page's PSP_USETITLE | PSP_USEHICON flags, its title (m_title) and
    // icon (resource 128), and the font
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font);

    // message handlers (message map 0x0040ebc8, entries 0x0040ebd0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00406df0 WM_CREATE
    void OnDestroy();                                  // 0x00406e40 WM_DESTROY
    void OnPaint();                                    // 0x00406ee0 WM_PAINT
    void OnTimer(UINT nIDEvent);                       // WM_TIMER; not hooked here: its code is the folded body 0x00404c40
                                                       // (CPedigreePage's span, queue 16; see the file header)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00406ef0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00406f00 WM_QUERYNEWPALETTE

    static const AFX_MSGMAP messageMap;                // 0x0040ebc8 (entries 0x0040ebd0)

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
