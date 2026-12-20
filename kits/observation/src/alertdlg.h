// ---- Overview (plain English) ----
// The alert box of the Observation Kit: a line of text and a picture by alert kind, always on top.
// observation.exe (Creatures 1 applet "Observation Kit") alert box (reconstruction; tick 7-9 prep, queue 8; members in src/alertdlg.cpp):
// CAlertDlg (invented name), a ClassWizard CDialog of its own source file (0x00404be0..0x0040506f), template IDD 0x90: the alert text
// m_text (DDX_Text control 0x3fa) and a picture by alert kind painted with its own palette at (7, 7) (CPaletteBitmap 0x93 for kind 0,
// 0x95 for kind 1, 0x94 for any other kind; src/palettebitmap.h); topmost. CDetailsPage's list refresh 0x00405b00 shows it as a local
// three times: kind 0 with string 0x6f, kind 1 with 0x70, kind 2 with 0x71 (the creature's name + the alert text), pParent NULL.
// No DECLARE_DYNAMIC. No counterpart in the siblings.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CPaletteBitmap;  // src/palettebitmap.h

// Alert box. m_text: the message; m_kind: 0 pregnancy, 1 birth, other near death; m_bitmap: the
// picture (made in OnInitDialog); m_unknown6C: unused.
class CAlertDlg : public CDialog {  // 0x70 bytes, vtable 0x00408a68
public:
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00404de0 (first virtual: owns the vtable)
    enum { IDD = 0x90 };                                // the dialog template
    CAlertDlg(CString text, int kind, CWnd* pParent = NULL);  // 0x00404be0 (text BY VALUE: the callee destroys it, funclet 0x00404c9d)
    virtual ~CAlertDlg();                               // 0x00404cd0 (scalar deleting destructor 0x00404cb0, vtable +0x04; deletes
                                                        // m_bitmap, then ~CString m_unknown6C / m_text, ~CDialog)
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00404db0
    virtual BOOL OnInitDialog();                        // vtable +0xc0, 0x00404df0

    // message handler (message map 0x00408a30, entries 0x00408a38)
    void OnPaint();                                     // 0x00404f50 WM_PAINT

    CString m_text;            // +0x60 the alert text (DDX_Text, control 0x3fa)
    CPaletteBitmap* m_bitmap;  // +0x64 the picture (OnInitDialog; NOT initialised by the constructor; deleted by the destructor)
    int m_kind;                // +0x68 the alert kind (0 / 1 / other: the picture 0x93 / 0x95 / 0x94)
    CString m_unknown6C;       // +0x6c constructed and destroyed only

    static const AFX_MSGMAP messageMap;  // 0x00408a30
};
VALIDATE_SIZE(CAlertDlg, 0x70);
VALIDATE_OFFSET(CAlertDlg, m_text, 0x60);
VALIDATE_OFFSET(CAlertDlg, m_bitmap, 0x64);
VALIDATE_OFFSET(CAlertDlg, m_kind, 0x68);
VALIDATE_OFFSET(CAlertDlg, m_unknown6C, 0x6c);
