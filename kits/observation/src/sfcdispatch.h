// ---- Overview (plain English) ----
// The kit's client for the game's "SFC.OLE" automation object: five methods for making macro holders,
// loading CAOS scripts into them, running them and reading their replies.
// observation.exe (Creatures 1 applet "Observation Kit") automation client of Creatures.exe's "SFC.OLE" server (reconstruction;
// members in src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class)
// embedded in COverviewSheet at +0xac (its destructor copy 0x00403060). The same source as Funeral Kit's / Injector's / Score Kit's
// SfcDispatch (ported from applets/funeralkit src/sfcdispatch.h in the tick 1-3 prep (queue 1); all 5 wrappers identical modulo
// addresses, archive/logs/pair-sfcdispatch.log; here the file sits between the CDetailsPage file and the CEdit subclass's).
// The methods are named after the server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3,
// DestroyMacro 4, LoadMacro 5); each is one InvokeHelper call. Callers (COverviewSheet): 0x004033f0 DestroyMacro + CreateMacro,
// 0x00403470 DestroyMacro, 0x004034c0 LoadMacro, 0x00403540 ExecuteMacro, 0x00403600 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Driver for SFC.OLE; m_lpDispatch (from COleDispatchDriver) is the game object, NULL when not
// connected.
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x004065e0 DISPID 1 (parameter info 0x0040a384)
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x00406610 DISPID 2 (parameter info 0x0040a388)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x00406640 DISPID 3 (parameter info 0x0040a38c)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x00406670 DISPID 4 (parameter info 0x0040a390)
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x004066a0 DISPID 5 (parameter info 0x0040a394)
};
VALIDATE_SIZE(SfcDispatch, 8);
