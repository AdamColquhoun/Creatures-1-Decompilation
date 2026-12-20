// ---- Overview (plain English) ----
// SfcDispatch: the client side of the game's "SFC.OLE" automation object, through which the kit sends
// CAOS scripts to Creatures.exe (create / load / run / free a script runner, read its reply).
// Injector.exe (Creatures 1 applet "Object Injector") automation client of Creatures.exe's "SFC.OLE" server (reconstruction;
// members in src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class)
// embedded in CPropSheet at +0x8c. The same source as Score Kit's SfcDispatch (ported from applets/scorekit src/sfcdispatch.h,
// re-keyed; all 5 wrappers identical modulo addresses; here the file sits between the app's and CInjectorSheet's). The methods
// are named after the server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3, DestroyMacro
// 4, LoadMacro 5); each is one InvokeHelper call. Callers (CPropSheet): 0x00409880 DestroyMacro + CreateMacro, 0x00409900
// DestroyMacro, 0x00409980 LoadMacro, 0x00409a10 ExecuteMacro, 0x00409ad0 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The OLE connection to the game (kit-to-game direction); m_lpDispatch is NULL until connected.
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x004051e0 DISPID 1 (parameter info 0x0040e324)
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x00405210 DISPID 2 (parameter info 0x0040e328)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x00405240 DISPID 3 (parameter info 0x0040e32c)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x00405270 DISPID 4 (parameter info 0x0040e330)
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x004052a0 DISPID 5 (parameter info 0x0040e334)
};
VALIDATE_SIZE(SfcDispatch, 8);
