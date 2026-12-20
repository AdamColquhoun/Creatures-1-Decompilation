// ---- Overview (plain English) ----
// Declares the Hatchery application object. Started by hand it only registers itself with Windows and
// with Creatures (kit "Tool0"); started by the game through OLE it opens the hatchery window.
// Hatchery.exe (Creatures 1 applet) application object (reconstruction; members in src/hatcheryapp.cpp): AppWizard's OLE
// automation SDI application, theApp. Its constructor makes Creatures' "Main Directory" (HKLM\Software\Gameware
// Development\Creatures 1\1.0) the current directory; InitInstance connects the document template (CHatcheryDoc in a
// CMainFrame with a CHatcheryView) to the OLE server "Hatchery.OLE" and creates the sound manager. Started by itself (not
// by Creatures.exe through OLE) it only registers the server and the tool entry ("Tool0") in Creatures' registry key and
// quits. No DECLARE_DYNAMIC (no runtime class record of its own).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The Hatchery application (one global object, theApp).
class CHatcheryApp : public CWinApp {  // 0x114 bytes, vtable 0x00408098 (40 slots), theApp 0x0040a728
public:
    COleTemplateServer m_server;  // +0xc4 (0x50 bytes in MFC40)

    CHatcheryApp();                                    // 0x00401020 (the destructor is implicit: scalar deleting
                                                       // destructor 0x004010f0, inline ~COleTemplateServer 0x00401170)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401010 (first virtual: owns the vtable)
    virtual BOOL InitInstance();                       // vtable +0x54, 0x00401250
    virtual int ExitInstance();                        // vtable +0x6c, 0x004016e0

    BOOL RegisterTool();                               // 0x00401440 "Tool0" = "Hatchery.OLE|The Hatchery|Hatch a new norn|0"
    void OnAppAbout();                                 // 0x00401630 ID_APP_ABOUT
    CString GetMainDirectory();                        // 0x00401710 the registry's "Main Directory" ("" without the key)

    static const AFX_MSGMAP messageMap;                // 0x00408000
};
VALIDATE_OFFSET(CHatcheryApp, m_server, 0xc4);
extern CHatcheryApp theApp;  // 0x0040a728
