// ---- Overview (plain English) ----
// A developer's debug window that showed a running log of messages from the game,
// with buttons to clear it, copy it, filter it, keep the window on top, pause the
// world whenever something is logged, and copy the log to Log.txt. It was left in
// the program but nothing ever opens it, so players never see it. Only the button
// handlers survive; member meanings come from what those handlers do.
// Creatures.exe (Creatures 1) debug log window (reconstruction): a modeless CDialog that showed the game's log text,
// with a filter, a pause-on-log check box and a "save to disk" toggle (Log.txt). Dead code in the shipped game:
// nothing creates it, and only its message map (0x00432ff8) and handlers survive (no constructor, vtable or
// DoDataExchange in the image), so the controls below are the ones the handlers touch. Members are in src/logdialog.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// The debug log dialog (unused in the shipped game).
class CLogDialog : public CDialog {  // at least 0x288 + sizeof(ofstream) bytes
public:
    CButton m_saveCheck;      // +0x060 "save to disk" check box (BM_SETCHECK from OnToggleSave)
    CWnd m_control0a0;        // +0x0a0 not touched by the surviving code
    CWnd m_control0e0;        // +0x0e0 not touched by the surviving code
    CWnd m_filterEdit;        // +0x120 the filter text (GetWindowText into m_filter, enabled by OnToggleFilter)
    CButton m_pauseCheck;     // +0x160 "pause on log" check box (BM_GETCHECK in Flush)
    CWnd m_resumeButton;      // +0x1a0 enabled while the world is paused by the log
    CWnd m_control1e0;        // +0x1e0 not touched by the surviving code
    CWnd m_logEdit;           // +0x220 the multi-line log edit
    DWORD m_unknown260[2];    // +0x260
    CString m_text;           // +0x268 the log text
    DWORD m_unknown26c[2];    // +0x26c
    BOOL m_dirty;             // +0x274 m_text changed since the last Flush
    CString m_filter;         // +0x278 the filter edit's text
    BOOL m_filterOn;          // +0x27c
    BOOL m_paused;            // +0x280
    BOOL m_onTop;             // +0x284 the window is topmost
    ofstream m_file;          // +0x288 Log.txt while saving

    void Flush(BOOL scroll);  // 0x00408cf0
    void OnClear();           // 0x00408d90 WM_COMMAND 0x3f8
    void OnResume();          // 0x00408dc0 WM_COMMAND 0x3ff
    void OnTogglePause();     // 0x00408de0 WM_COMMAND 0x3fe
    void OnFilterChange();    // 0x00408e40 EN_KILLFOCUS 0x401
    void OnClose();           // 0x00408e60 WM_CLOSE
    void OnCloseButton();     // 0x00408ea0 WM_COMMAND 0x402 (calls OnClose: compiled as a tail jump)
    void OnToggleFilter();    // 0x00408eb0 WM_COMMAND 0x405
    void OnToggleOnTop();     // 0x00408ef0 WM_COMMAND 0x404
    void OnCopyAll();         // 0x00408f30 WM_COMMAND 0x406
    void OnCopyLast();        // 0x00408f80 WM_COMMAND 0x407
    void OnToggleSave();      // 0x00408ff0 WM_COMMAND 0x409
    void OnTimer(UINT id);    // 0x00409110 WM_TIMER

    static const AFX_MSGMAP messageMap;  // 0x00432ff8 (entries 0x00433000; _GetBaseMessageMap 0x00408ce0)
};
#pragma pack(pop)
VALIDATE_OFFSET(CLogDialog, m_saveCheck, 0x60);
VALIDATE_OFFSET(CLogDialog, m_filterEdit, 0x120);
VALIDATE_OFFSET(CLogDialog, m_pauseCheck, 0x160);
VALIDATE_OFFSET(CLogDialog, m_resumeButton, 0x1a0);
VALIDATE_OFFSET(CLogDialog, m_logEdit, 0x220);
VALIDATE_OFFSET(CLogDialog, m_text, 0x268);
VALIDATE_OFFSET(CLogDialog, m_dirty, 0x274);
VALIDATE_OFFSET(CLogDialog, m_filter, 0x278);
VALIDATE_OFFSET(CLogDialog, m_onTop, 0x284);
VALIDATE_OFFSET(CLogDialog, m_file, 0x288);

extern DWORD g_logPauseSkip;  // 0x004391b0 bit 0: the next OnTogglePause pause is skipped (nothing sets it)
extern UINT g_logTimer;       // 0x0043be70 the flash timer while saving
