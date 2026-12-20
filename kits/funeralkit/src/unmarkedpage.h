// ---- Overview (plain English) ----
// The tab shown for a dead creature that is not in the birth register (it was never registered with the
// Owner's Kit, so the kit knows no name or dates for it). It shows only the "Unknown.bmp" picture, under the
// tab title "No Record", and a Close button. It is never saved to the graveyard.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") "UnMarked Grave" page CUnMarkedPage (reconstruction; members in
// src/unmarkedpage.cpp; ticks 13-14 = queue 14). NEW class (no byte-identical counterpart): a small CPropertyPage built like CCoverPage
// (src/coverpage.h: a CDIBStatic picture created in OnInitDialog inside a static frame, DDX_Control, OnSetFont with the stored font,
// tail-jump OnKillActive / OnSetActive) with Score Kit CScorePage's Setup shape (sheet, title, font; PSP_USETITLE | PSP_USEHICON with
// hIcon NULL; here the title is string 0x68 "No Record") and its OnCmdClose (the "Close" button calls the sheet's OnClose).
// Dialog template IDD 183 (0xb7, "UnMarked Grave"): static 0x42f (m_frame), button 0x456 "Close". CFuneralSheet 0x00408430 creates the
// page (new 0x13c), calls Setup(this sheet, font) and AddPage.
// IMPLEMENT_DYNCREATE(CUnMarkedPage, CPropertyPage) and the message map are written out in src/unmarkedpage.cpp.
// Names: CUnMarkedPage is the runtime-class name; Setup, OnCmdClose and the member variable names are INVENTED (CCoverPage's / Score
// Kit's names for the same shapes).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;  // src/propsheet.h

// An "unmarked grave" tab (see the overview above).
class CUnMarkedPage : public CPropertyPage {  // 0x13c bytes, vtable 0x0040ee98 (61 slots), CRuntimeClass 0x004114f0 (schema 0xffff,
                                              // CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCUnMarkedPage;     // 0x004114f0 (its _GetBaseClass, 0x00408940, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x004088d0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00408970

    enum { IDD = 183 };                                // the dialog template (0xb7)
    CUnMarkedPage();                                   // 0x00408980 (m_pSheet / m_pFont are NOT initialised)
    virtual ~CUnMarkedPage();                          // 0x00408a80 (scalar deleting destructor 0x00408a60, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CString m_title, ~CDIBStatic m_picture, ~CPropertyPage)
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00408b20
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00408b50
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00408b60 (CDialog's virtual; ignores pFont)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00408b70
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00408c70
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00408c80

    // 0x00408bc0 (invented name; thiscall, 2 arguments, returns TRUE; caller CFuneralSheet 0x00408430): stores the sheet and the font,
    // loads the tab title (string 0x68) into m_title, sets m_psp's title, PSP_USETITLE | PSP_USEHICON and hIcon NULL
    BOOL Setup(CPropSheet* sheet, CFont* font);

    // message handler (message map 0x0040ee60, entries 0x0040ee68)
    void OnCmdClose();                                 // 0x00408c90 ON_COMMAND(0x456) (the "Close" button): the sheet's OnClose

    static const AFX_MSGMAP messageMap;                // 0x0040ee60 (entries 0x0040ee68)

    // m_pSheet: the owning window (for the Close button).
    CPropSheet* m_pSheet;      // +0x8c the owning sheet (Setup)
    // m_picture: the "Unknown.bmp" picture.
    CDIBStatic m_picture;      // +0x90 the picture ("Unknown.bmp", created in OnInitDialog inside m_frame)
    // m_title: the tab title (kept alive here because the tab points at it).
    CString m_title;           // +0xf4 the tab title (m_psp.pszTitle; string 0x68)
    // m_pFont: the kit's font.
    CFont* m_pFont;            // +0xf8 the sheet's font (OnSetFont)
    // m_frame: the dialog control the picture is placed in.
    CStatic m_frame;           // +0xfc the dialog's static control 0x42f (DDX_Control)
};
VALIDATE_SIZE(CUnMarkedPage, 0x13c);
VALIDATE_OFFSET(CUnMarkedPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CUnMarkedPage, m_picture, 0x90);
VALIDATE_OFFSET(CUnMarkedPage, m_title, 0xf4);
VALIDATE_OFFSET(CUnMarkedPage, m_pFont, 0xf8);
VALIDATE_OFFSET(CUnMarkedPage, m_frame, 0xfc);
