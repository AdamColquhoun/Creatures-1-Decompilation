// ---- Overview (plain English) ----
// A digits-only edit box (the Options page's warn-level field).
// observation.exe (Creatures 1 applet "Observation Kit") digits-only edit control (reconstruction; tick 7-9 prep, queue 7; members in
// src/numedit.cpp): CNumEdit (invented name), a ClassWizard CEdit subclass of its own source file (0x004066d0..0x0040688d) that accepts
// only '0'..'9' and backspace (anything else beeps). COptionsPage's member +0xdc (the warn-level field next to the spin button; its
// constructor 0x004010b0 builds it inline, its destructor / unwind funclets 0x00401161 / 0x0040121a destroy it; src/optionspage.h, queue
// 10). No DECLARE_DYNAMIC (vtable slot 0 is CEdit::GetRuntimeClass, MFC40 3145); one message-map entry. No counterpart in the siblings.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Edit control that only accepts 0-9 and Backspace. No data of its own.
class CNumEdit : public CEdit {  // 0x40 bytes (CEdit adds no data), vtable 0x00408d80 (47 slots, CEdit's 0x00408e40 with +0x04 / +0x30)
public:
    virtual const AFX_MSGMAP* GetMessageMap() const;  // vtable +0x30, 0x004067d0 (first virtual: owns the vtable)
    CNumEdit();                                       // 0x004066d0 (the inline CEdit(): CWnd::CWnd + the CEdit vtable; empty body)
    virtual ~CNumEdit();                              // 0x00406770 (scalar deleting destructor 0x00406750, vtable +0x04; empty body)

    // message handler (message map 0x00408d48, entries 0x00408d50)
    void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);  // 0x004067e0 WM_CHAR (AfxSig_vwww)

    static const AFX_MSGMAP messageMap;  // 0x00408d48
};
VALIDATE_SIZE(CNumEdit, 0x40);
