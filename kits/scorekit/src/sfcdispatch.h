// ---- Overview (plain English) ----
// Declares SfcDispatch, the client side of the game's "SFC.OLE" object: five methods to create a macro
// holder in the game, load a CAOS script into it, run it (with or without a reply) and destroy it.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) automation client of Creatures.exe's "SFC.OLE" server (reconstruction;
// members in src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class)
// embedded in CPropSheet at +0x8c. Score Kit's copy of Hatchery's SfcDispatch plus the wrappers for DISPID 1 and 5. The methods
// are named after the server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3, DestroyMacro
// 4, LoadMacro 5); each is one InvokeHelper call. Callers (CPropSheet): 0x00402300 DestroyMacro + CreateMacro, 0x00402380
// DestroyMacro, 0x00402400 LoadMacro, 0x00402490 ExecuteMacro, 0x00402550 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// OLE remote control for Creatures.exe (one InvokeHelper call per method).
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x004093d0 DISPID 1 (parameter info 0x0040c5b0)
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x00409400 DISPID 2 (parameter info 0x0040c5b4)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x00409430 DISPID 3 (parameter info 0x0040c5b8)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x00409460 DISPID 4 (parameter info 0x0040c5bc)
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x00409490 DISPID 5 (parameter info 0x0040c5c0)
};
VALIDATE_SIZE(SfcDispatch, 8);
