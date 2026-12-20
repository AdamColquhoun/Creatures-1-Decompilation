// ---- Overview (plain English) ----
// CNumEdit is the warn-level field on the Options page: an edit box that accepts only the digits
// 0-9 and Backspace, and beeps at anything else.
// observation.exe (Creatures 1 applet "Observation Kit") digits-only edit control CNumEdit (reconstruction; tick 7-9 scaffold (queue 7):
// every hooked member starts as the placeholder body, the reference bodies are in refs/numedit/ref.cpp). Class declaration: src/numedit.h.
// Its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x004067c0
// _GetBaseMessageMap (the static function below: &CWnd::messageMap, which is CEdit's in MFC 4.0), 0x00406750 the scalar deleting
// destructor, the EH funclets 0x00406729 / 0x0040673b (constructor: ~CWnd / ~CEdit while the inline CEdit() runs), 0x004067b7
// (destructor: ~CEdit), 0x00406861 (OnChar: ~CString of its local) and the inline CEdit copy 0x00406870 (CEdit's scalar deleting
// destructor, slot 1 of the CEdit vtable 0x00408e40 that the inline constructor stores). CEdit::OnChar is CWnd's afxwin.inl inline
// Default().
#include <windows.h>
#include "numedit.h"

// RE_CLASS(CNumEdit)
// RE_HOOK(CNumEdit, 0x004066d0)
// RE_HOOK(~CNumEdit, 0x00406770)
// RE_HOOK(GetMessageMap, 0x004067d0)
// RE_HOOK(OnChar, 0x004067e0)

// MFC plumbing: the message map (WM_CHAR only).
static const AFX_MSGMAP* __stdcall CNumEdit_GetBaseMessageMap()  // 0x004067c0
{
    return &CWnd::messageMap;  // CEdit::messageMap = CWnd's (MFC40 data ordinal 3762)
}

// 0x00408d50: ON_WM_CHAR
static const AFX_MSGMAP_ENTRY CNumEdit_messageEntries[] = {
    {WM_CHAR, 0, 0, 0, AfxSig_vwww, (AFX_PMSG)(void (CCmdTarget::*)(UINT, UINT, UINT))&CNumEdit::OnChar},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CNumEdit::messageMap = {&CNumEdit_GetBaseMessageMap, CNumEdit_messageEntries};

// Constructor: nothing to set.
// 0x004066d0
CNumEdit::CNumEdit()
{
}

// Destructor: nothing to free.
// 0x00406770
CNumEdit::~CNumEdit()
{
}

// Returns the message table.
// 0x004067d0
const AFX_MSGMAP* CNumEdit::GetMessageMap() const
{
    return &CNumEdit::messageMap;
}

// WM_CHAR: lets digits and Backspace through, beeps for any other key. The text read into 'text'
// is never used. (Pasting with Ctrl+V or the context menu still gets other characters in.)
// 0x004067e0
void CNumEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    CString text;
    GetWindowText(text);
    if ((nChar < '0' || nChar > '9') && nChar != VK_BACK) {
        MessageBeep(MB_ICONASTERISK);
    }
    else {
        CEdit::OnChar(nChar, nRepCnt, nFlags);
    }
}
