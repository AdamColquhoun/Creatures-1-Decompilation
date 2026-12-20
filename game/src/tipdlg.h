// ---- Overview (plain English) ----
// The "Tip of the Day" window shown at start-up (and from the Help menu). It is the
// sample dialog that came with Visual C++ 4, adapted to keep its settings in the
// game's registry key instead of an INI file. Tips are read one line at a time from
// tips.txt; the file position is remembered so each run shows the next tip.
// Creatures.exe (Creatures 1) Tip of the Day dialog (reconstruction): the Visual C++ 4 component gallery's CTipDlg
// (tipdlg.cpp), with the INI profile replaced by the game registry (g_registry: "TipStartup", "TipFilePos",
// "TipTimeStamp"). Members are in src/tipdlg.cpp.
#pragma once
#include <stdio.h>
#include "mfc_app.h"

#pragma pack(push, 1)
// Tip of the Day dialog: the tip text, the "show at start-up" box and the open tips file.
class CTipDlg : public CDialog {  // 0x6c bytes, template 0x6a (IDD_TIP), vtable 0x00433b60
public:
    BOOL m_bStartup;   // +0x60 the "Show tips on startup" check box (IDC_STARTUP 0x3e9)
    CString m_strTip;  // +0x64 the tip text (IDC_TIPSTRING 0x3ec)
    FILE* m_pStream;   // +0x68 tips.txt (NULL when it is missing)

    CTipDlg(CWnd* pParent = NULL);                       // 0x00410ed0
    virtual ~CTipDlg();                                  // 0x004110d0 (scalar deleting destructor 0x004110b0)
    virtual void DoDataExchange(CDataExchange* pDX);     // 0x00411170
    virtual BOOL OnInitDialog();                         // 0x004112c0
    virtual void OnOK();                                 // 0x004112a0
    void OnNextTip();                                    // 0x004111c0 IDC_NEXTTIP 0x3ea
    void GetNextTipString(CString& strNext);             // 0x004111e0
    HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);  // 0x00411260 ON_WM_CTLCOLOR
    void OnPaint();                                      // 0x004112f0 ON_WM_PAINT (the light bulb and "Did you know...")

    virtual const AFX_MSGMAP* GetMessageMap() const;          // 0x004111b0
    static const AFX_MSGMAP messageMap;                       // 0x00433ae0
};
#pragma pack(pop)
