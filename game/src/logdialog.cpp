// ---- Overview (plain English) ----
// Button handlers of the unused developer log window (see logdialog.h): show the
// collected text, clear it, pause and resume the world, filter, stay on top, copy
// to the clipboard, and save to Log.txt (the title bar flashes every half second
// while saving). None of this runs in the shipped game.
// Creatures.exe (Creatures 1) debug log window (reconstruction). Class declaration: src/logdialog.h.
// Dead code: nothing in the image creates the dialog or returns its message map. Compiler-generated, not
// reconstructed as source: 0x004090f0 the atexit destructor of OnToggleSave's function-local static ofstream
// (0x0043be78, guard 0x0043bed0).
#include <windows.h>
#include <stdio.h>
#include "logdialog.h"
#include "sfcdoc.h"

// RE_CLASS(CLogDialog)
// RE_HOOK(Flush, 0x00408cf0)
// RE_HOOK(OnClear, 0x00408d90)
// RE_HOOK(OnResume, 0x00408dc0)
// RE_HOOK(OnTogglePause, 0x00408de0)
// RE_HOOK(OnFilterChange, 0x00408e40)
// RE_HOOK(OnClose, 0x00408e60)
// RE_HOOK(OnCloseButton, 0x00408ea0)
// RE_HOOK(OnToggleFilter, 0x00408eb0)
// RE_HOOK(OnToggleOnTop, 0x00408ef0)
// RE_HOOK(OnCopyAll, 0x00408f30)
// RE_HOOK(OnCopyLast, 0x00408f80)
// RE_HOOK(OnToggleSave, 0x00408ff0)
// RE_HOOK(OnTimer, 0x00409110)

// Debug switch: when bit 0 is set, the next "pause" toggle does not pause the world.
DWORD g_logPauseSkip = 0;  // 0x004391b0
// Id of the half-second timer that flashes the title bar while saving to disk.
UINT g_logTimer;           // 0x0043be70

// MFC plumbing: unhandled messages go on to the plain CDialog handlers.
static const AFX_MSGMAP* __stdcall CLogDialog_GetBaseMessageMap()  // 0x00408ce0
{
    return &CDialog::messageMap;
}

// Message table: the window's buttons, the filter box losing focus, close and timer.
// 0x00433000
static const AFX_MSGMAP_ENTRY CLogDialog_messageEntries[] = {
    {WM_COMMAND, BN_CLICKED, 0x3f8, 0x3f8, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnClear},
    {WM_COMMAND, BN_CLICKED, 0x3ff, 0x3ff, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnResume},
    {WM_COMMAND, BN_CLICKED, 0x3fe, 0x3fe, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnTogglePause},
    {WM_COMMAND, EN_KILLFOCUS, 0x401, 0x401, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnFilterChange},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnClose},
    {WM_COMMAND, BN_CLICKED, 0x402, 0x402, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnCloseButton},
    {WM_COMMAND, BN_CLICKED, 0x405, 0x405, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnToggleFilter},
    {WM_COMMAND, BN_CLICKED, 0x404, 0x404, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnToggleOnTop},
    {WM_COMMAND, BN_CLICKED, 0x406, 0x406, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnCopyAll},
    {WM_COMMAND, BN_CLICKED, 0x407, 0x407, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnCopyLast},
    {WM_COMMAND, BN_CLICKED, 0x409, 0x409, AfxSig_vv, (AFX_PMSG)&CLogDialog::OnToggleSave},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CWnd::*)(UINT))&CLogDialog::OnTimer},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CLogDialog::messageMap = {&CLogDialog_GetBaseMessageMap, CLogDialog_messageEntries};  // 0x00432ff8

// Copies the collected log text into the edit box if it changed. With scroll, scrolls
// down by the number of lines so the newest text is visible. If "pause on log" is
// ticked, pauses the world and enables the Resume button.
// 0x00408cf0
void CLogDialog::Flush(BOOL scroll)
{
    // m_dirty        +0x274
    // m_text         +0x268
    // m_logEdit      +0x220 (m_hWnd +0x240)
    // m_pauseCheck   +0x160 (m_hWnd +0x180)
    // m_resumeButton +0x1a0
    if (m_dirty) {
        m_logEdit.SetWindowText(m_text);
        if (scroll) {
            LRESULT lines = ::SendMessage(m_logEdit.m_hWnd, EM_GETLINECOUNT, 0, 0);
            ::SendMessage(m_logEdit.m_hWnd, EM_LINESCROLL, 0, lines);
        }
        if (::SendMessage(m_pauseCheck.m_hWnd, BM_GETCHECK, 0, 0) != 0) {
            g_doc->SetPaused(TRUE);
            m_resumeButton.EnableWindow(TRUE);
        }
        m_dirty = FALSE;
    }
}

// "Clear" button: empties the log and the edit box.
// 0x00408d90
void CLogDialog::OnClear()
{
    m_text.Empty();
    m_dirty = TRUE;
    Flush(TRUE);
}

// "Resume" button: un-pauses the world after a pause-on-log.
// 0x00408dc0
void CLogDialog::OnResume()
{
    m_resumeButton.EnableWindow(FALSE);
    g_doc->SetPaused(FALSE);
}

// "Pause" button: toggles a manual pause of the world. When pausing, the debug switch
// g_logPauseSkip can make it skip one pause (and clears itself).
// 0x00408de0
void CLogDialog::OnTogglePause()
{
    m_paused = !m_paused;
    if (!m_paused) {
        m_resumeButton.EnableWindow(FALSE);
        g_doc->SetPaused(FALSE);
        return;
    }
    if (!(g_logPauseSkip & 1)) {
        m_resumeButton.EnableWindow(TRUE);
        g_doc->SetPaused(TRUE);
        return;
    }
    g_logPauseSkip &= ~1;
}

// The filter box lost focus: remembers its text as the filter (not used by any
// surviving code).
// 0x00408e40
void CLogDialog::OnFilterChange()
{
    m_filterEdit.GetWindowText(m_filter);
}

// Closing the window: should close Log.txt, then destroys the window.
// REVIEW-BUG R-GE-13: the test is the wrong way round. fd() == EOF means the file is
// NOT open, so an open Log.txt is left open (and the flash timer is not killed),
// while close() is called on a file that is already closed. Unreachable in the
// shipped game, since nothing opens the dialog.
// 0x00408e60
void CLogDialog::OnClose()
{
    if (m_file.rdbuf()->fd() == EOF) {
        m_file.close();
    }
    DestroyWindow();
}

// The window's Close button: same as closing the window.
// 0x00408ea0
void CLogDialog::OnCloseButton()
{
    OnClose();
}

// Turns the filter on or off, enabling or greying out the filter text box.
// 0x00408eb0
void CLogDialog::OnToggleFilter()
{
    m_filterOn = !m_filterOn;
    if (m_filterOn) {
        m_filterEdit.EnableWindow(TRUE);
    } else {
        m_filterEdit.EnableWindow(FALSE);
    }
}

// Toggles "always on top" for the log window.
// 0x00408ef0
void CLogDialog::OnToggleOnTop()
{
    m_onTop = !m_onTop;
    SetWindowPos(m_onTop ? &wndTopMost : &wndNoTopMost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}

// "Copy all": selects the whole log and copies it to the clipboard.
// 0x00408f30
void CLogDialog::OnCopyAll()
{
    ::SendMessage(m_logEdit.m_hWnd, EM_SETSEL, 0, -1);
    ::SendMessage(m_logEdit.m_hWnd, EM_SCROLLCARET, 0, 0);
    ::SendMessage(m_logEdit.m_hWnd, WM_COPY, 0, 0);
}

// "Copy last": selects from the first line visible in the box to the end and copies it.
// REVIEW-QUIRK R-GE-14: despite the name it starts at the first VISIBLE line
// (EM_GETFIRSTVISIBLELINE), not the last line of the log, so what is copied depends
// on how the box happens to be scrolled.
// 0x00408f80
void CLogDialog::OnCopyLast()
{
    LRESULT line = ::SendMessageA(m_logEdit.m_hWnd, EM_GETFIRSTVISIBLELINE, 0, 0);
    LRESULT start = ::SendMessageA(m_logEdit.m_hWnd, EM_LINEINDEX, line, 0);
    ::SendMessageA(m_logEdit.m_hWnd, EM_SETSEL, start, -1);
    ::SendMessageA(m_logEdit.m_hWnd, EM_SCROLLCARET, 0, 0);
    ::SendMessageA(m_logEdit.m_hWnd, WM_COPY, 0, 0);
}

// "Save to disk" toggle: opens Log.txt for writing (others may read it), ticks the
// box, changes the title and starts the half-second flash timer; or closes the file
// and undoes all that.
// 0x00408ff0
void CLogDialog::OnToggleSave()
{
    // QUIRK-2 (original quirk, kept): a function-local static ofstream (0x0043be78) is constructed on the first call (its atexit
    // destructor 0x004090f0) and never used.
    static ofstream unused;  // 0x0043be78: constructed on the first call, never used
    if (m_file.rdbuf()->fd() == EOF) {
        m_file.open("Log.txt", filebuf::sh_read | ios::out, filebuf::openprot);
        m_saveCheck.SetCheck(1);
        SetWindowText("Log information - saving to disk");
        g_logTimer = ::SetTimer(m_hWnd, 1, 500, NULL);
    } else {
        m_file.close();
        m_saveCheck.SetCheck(0);
        SetWindowText("Log information");
        if (g_logTimer) {
            ::KillTimer(m_hWnd, g_logTimer);
            g_logTimer = 0;
            ::FlashWindow(m_hWnd, FALSE);
        }
    }
}

// Timer: timer 1 flashes the title bar while the log is being saved.
// 0x00409110
void CLogDialog::OnTimer(UINT id)
{
    if (id == 1) {
        ::FlashWindow(m_hWnd, TRUE);
    }
    Default();
}
