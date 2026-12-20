// ---- Overview (plain English) ----
// A "Pedigree" (family tree) tab that was started but never finished. The class is compiled into
// the program, but nothing ever creates it: its dialog layout (142) is missing from the program's
// resources and the main window never adds it. If it were shown, it would place an (also
// unfinished) CPedigreeStatic box on the page; see pedigreestatic.h.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") pedigree page CPedigreePage (reconstruction; members in src/pedigreepage.cpp;
// queue 16, tick 16 prep 2026-12-11). A NEW page class of its own source file (0x00404820..0x00404c4f) with a DYNCREATE runtime class
// ("CPedigreePage"); no sibling kit has it. Its frame is the siblings' page frame (Funeral Kit's CPhotoPage / CUnMarkedPage, this exe's
// locked CCoverPage: archive/logs/verify-ported-g16.log, the 7 one-line members masked-identical to Funeral Kit's, the 6 adapted ones
// diffed line by line), everything else read from OwnersKit.exe's bytes.
// The page is never shown: its dialog template 0x8e (142) is not in the program's resources (dialogs 136 / 137 / 140 / 141), nothing
// but its CRuntimeClass references CreateObject 0x00404820, no code calls the constructor (other than CreateObject) and no code sets
// m_pSheet (+0x8c), so OnCreate would fail anyway: the unfinished pedigree display (its box CPedigreeStatic, queue 12, likewise only
// passes messages on). COwnerSheet holds three pages (COwnerPage / CCertificatePage / CPhotoPage), not this one (tick 14 notes).
// Members: m_pedigree (CPedigreeStatic, src/pedigreestatic.h, locked queue 12) is created at run time by OnInitDialog through its new
// virtual Create (vtable +0xbc); m_font (CWeightFont, src/weightfont.h, locked queue 7) is created by OnCreate (18 px, weight index 1 =
// FW_NORMAL, VARIABLE_PITCH | FF_ROMAN, face NULL) but never selected anywhere; m_frame is the dialog's static control 0x456
// (DDX_Control). The page has NO CDIBStatic member (the queue entry's "needs src/dibstatic.h" does not hold).
// IMPLEMENT_DYNCREATE(CPedigreePage, CPropertyPage) and the message map are written out in src/pedigreepage.cpp.
// OnTimer 0x00404c40 is also CCoverPage's WM_TIMER handler (CCoverPage's map 0x0040ebc8 entry 3 points at it: the linker kept one copy
// of the two identical bodies); it is hooked here (src/coverpage.cpp defines CCoverPage::OnTimer without a RE_HOOK).
// ORIGINAL QUIRKs (reproduced, tested as such): OnSetFont ignores its argument and forwards m_pFont; OnInitDialog ignores the results
// of CDialog::OnInitDialog and m_pedigree.Create; OnCreate's result is 0 / -1 from m_font.Create's BOOL (any nonzero -> 0); the
// destructor destroys the box window itself (DestroyWindow, virtual +0x5c) when its m_hWnd is set. No ORIGINAL BUG; no uninitialised
// read (m_title is constructed but never assigned or read by the page's members).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "pedigreestatic.h"
#include "weightfont.h"

class CPropSheet;  // src/propsheet.h

// The unused pedigree page; see the overview above.
class CPedigreePage : public CPropertyPage {  // 0x134 bytes, vtable 0x0040e7d8 (61 slots, CCoverPage's layout), CRuntimeClass
                                              // 0x00412208 (schema 0xffff, CreateObject), AFX_CLASSINIT object 0x004127d0
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPedigreePage;     // 0x00412208 (its _GetBaseClass, 0x00404890, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00404820
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004048c0

    enum { IDD = 142 };                                // the dialog template (0x8e; not in the resources)
    CPedigreePage();                                   // 0x004048f0 (only caller: CreateObject)
    virtual ~CPedigreePage();                          // 0x00404a10 (scalar deleting destructor 0x004049f0, vtable +0x04; then
                                                       // ~CStatic m_frame, ~CWeightFont m_font, ~CPedigreeStatic m_pedigree, ~CString
                                                       // m_title, ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004048e0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00404af0
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00404ba0
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00404b90 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00404c20
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00404c10

    // message handlers (message map 0x0040e740, entries 0x0040e748)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00404b10 WM_CREATE (AfxSig_is)
    void OnDestroy();                                  // 0x00404b80 WM_DESTROY (AfxSig_vv; jmp CWnd::Default)
    void OnPaint();                                    // 0x00404c00 WM_PAINT (AfxSig_vv; jmp CWnd::Default)
    void OnTimer(UINT nIDEvent);                       // 0x00404c40 WM_TIMER (AfxSig_vw; also CCoverPage's handler, see above)
    void OnLButtonDblClk(UINT nFlags, CPoint point);   // 0x00404c30 WM_LBUTTONDBLCLK (AfxSig_vwp)

    static const AFX_MSGMAP messageMap;                // 0x0040e740 (entries 0x0040e748)

    CPropSheet* m_pSheet;          // +0x8c the owning sheet (CCoverPage's name and use: OnCreate fails without it); never set in
                                   // OwnersKit.exe (the constructor clears it)
    CString m_title;               // +0x90 constructed / destroyed only (CCoverPage's tab-title slot; no Setup member here)
    CPedigreeStatic m_pedigree;    // +0x94 the pedigree box (created in OnInitDialog; destroyed in the destructor)
    CFont* m_pFont;                // +0xd4 the sheet's font (WM_SETFONT in OnCreate, OnSetFont); never set in OwnersKit.exe
    CWeightFont m_font;            // +0xd8 the page's own font (created in OnCreate, never used)
    CStatic m_frame;               // +0xf4 the dialog's static control 0x456 (DDX_Control)
};
VALIDATE_SIZE(CPedigreePage, 0x134);
VALIDATE_OFFSET(CPedigreePage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CPedigreePage, m_title, 0x90);
VALIDATE_OFFSET(CPedigreePage, m_pedigree, 0x94);
VALIDATE_OFFSET(CPedigreePage, m_pFont, 0xd4);
VALIDATE_OFFSET(CPedigreePage, m_font, 0xd8);
VALIDATE_OFFSET(CPedigreePage, m_frame, 0xf4);
