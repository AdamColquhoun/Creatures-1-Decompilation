// ---- Overview (plain English) ----
// SfcDispatch is the kit's remote control for the game. The game
// (Creatures.exe) offers an OLE automation object called "SFC.OLE"; this
// wrapper turns calls such as CreateMacro(...) into OLE method calls on it.
// A "macro" here is a script runner the game creates for the kit: the kit
// loads CAOS script text into it and asks the game to run it, optionally
// getting a text reply. CPropSheet (propsheet.cpp) is the only user.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") automation client of Creatures.exe's "SFC.OLE" server (reconstruction; members in
// src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class) embedded in CPropSheet at
// +0x8c. The same source as Health Kit's / Owner's Kit's / Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's
// SfcDispatch (ported from applets/healthkit src/sfcdispatch.h in the queue groups 1-3 prep (queue 1), re-keyed from this exe's bytes:
// the 5 wrappers identical to Health Kit's byte for byte modulo relocations / call targets, archive/logs/verify-ported-g1-3.log; here
// the file sits between CMonitorPage's and CDecisionPage's files). Health Kit's sixth wrapper (Method6, DISPID 6) is not in this
// program; only its parameter string "L" remains, unreferenced, at 0x00416288 (the linker dropped the unreferenced wrapper).
// The methods are named after the server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3,
// DestroyMacro 4, LoadMacro 5); each is one InvokeHelper call. Callers (CPropSheet, this = sheet +0x8c): 0x0040bd00 DestroyMacro +
// CreateMacro, 0x0040bd80 DestroyMacro, 0x0040be00 LoadMacro, 0x0040be90 ExecuteMacro, 0x0040bf50 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Thin wrapper: each method calls the SFC.OLE method with the same name.
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    // Run the loaded script and write its reply into request's string.
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x004061b0 DISPID 1 (parameter info 0x00416274)
    // Load the script and run it, no reply.
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x004061e0 DISPID 2 (parameter info 0x00416278)
    // Create a new macro in the given mode; its handle comes back in "macro".
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x00406210 DISPID 3 (parameter info 0x0041627c)
    // Delete a macro.
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x00406240 DISPID 4 (parameter info 0x00416280)
    // Load script text into a macro without running it.
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x00406270 DISPID 5 (parameter info 0x00416284)
};
VALIDATE_SIZE(SfcDispatch, 8);
