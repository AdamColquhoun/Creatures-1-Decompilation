// ---- Overview (plain English) ----
// The box that was meant to draw a norn's family tree on the (unfinished) pedigree page. It is a
// plain bordered static control whose handlers only do the default thing, so it would show
// nothing but its border and the text "Pedigree". Nothing in the running kit ever creates it.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") pedigree box CPedigreeStatic (reconstruction; members in src/pedigreestatic.cpp;
// queue 12, tick 12 prep 2026-12-06). A ClassWizard CStatic subclass of its own source file (0x00407250..0x004073bf) with no runtime
// class record (vtable slot 0 is CStatic::GetRuntimeClass, MFC40 3242): the class name is INVENTED from what it does here.
// Its only user is CPedigreePage (src file 0x00404820.., queue 16): member +0x94 (constructor 0x004048f0 calls CPedigreeStatic() at
// 0x00404937; the page destructor 0x00404a10 calls DestroyWindow through the vtable (+0x5c) when its m_hWnd (page +0xb4) is set, and
// ~CPedigreeStatic through the funclets 0x004049ca / 0x00404abd). CPedigreePage::OnInitDialog 0x00404ba0 creates it at run time through
// the new virtual (vtable +0xbc): Create("Pedigree" 0x00412220, rect (20, 20, 200, 100), the page, style 0, nID 0xffff). It subclasses
// no dialog control (no DDX_Control for +0x94; the page's DDX_Control 0x00404af0 binds a plain CStatic +0xf4 to control 0x456), and the
// page's dialog template 0x8e (142) is not in the program's resources (only dialogs 136 / 137 / 140 / 141): CPedigreePage is reached only
// through its CRuntimeClass's CreateObject 0x00404820, which nothing references, so this box is never shown. Its three message handlers
// are ClassWizard stubs that only pass the message on (CWnd::Default): the unfinished pedigree display.
// The ported part (constructor 0x00407250, destructor 0x004072f0, GetMessageMap 0x00407350) is masked-identical to applets/observation's
// CNumEdit (0x004066d0 / 0x00406770 / 0x004067d0; archive/logs/verify-ported-g12.log) EXCEPT for the base class: Observation's derives
// from CEdit (vtable another exe: one of BreedersKit.exe / Injector.exe / observation.exe / Creatures.exe 0x00408e40, ~CEdit MFC40 582), this one from CStatic (vtable 0x0040e590, ~CStatic MFC40 701). Observation's OnChar
// (digits-only filter) is absent, so "CNumEdit" (Observation's invented name) does not fit. NEW here (written from the bytes): Create
// 0x00407360, OnCreate 0x00407390, OnLButtonDblClk 0x004073a0, OnPaint 0x004073b0.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The unfinished family-tree box; see the overview above.
class CPedigreeStatic : public CStatic {  // 0x40 bytes (CStatic adds no data), vtable 0x0040edf0 (48 slots = CStatic's 47 (vtable
                                          // 0x0040e590) with +0x04 / +0x30 replaced, + Create +0xbc)
public:
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x00407350 (first virtual: owns the vtable)
    CPedigreeStatic();                                // 0x00407250 (the inline CStatic(): CWnd::CWnd + the CStatic vtable; empty body)
    virtual ~CPedigreeStatic();                       // 0x004072f0 (scalar deleting destructor 0x004072d0, vtable +0x04; empty body)
    // new virtual (CStatic's vtable ends at +0xb8)
    virtual BOOL Create(LPCSTR lpszText, const RECT& rect, CWnd* pParentWnd, DWORD dwStyle, UINT nID);  // +0xbc, 0x00407360:
                                                      // CStatic::Create(lpszText, dwStyle | WS_CHILD | WS_VISIBLE | WS_BORDER, ...)

    // message handlers (message map 0x0040ed88, entries 0x0040ed90)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);      // 0x00407390 WM_CREATE (AfxSig_is)
    void OnLButtonDblClk(UINT nFlags, CPoint point);  // 0x004073a0 WM_LBUTTONDBLCLK (AfxSig_vwp)
    void OnPaint();                                   // 0x004073b0 WM_PAINT (AfxSig_vv; jmp CWnd::Default)

    static const AFX_MSGMAP messageMap;  // 0x0040ed88
};
VALIDATE_SIZE(CPedigreeStatic, 0x40);
