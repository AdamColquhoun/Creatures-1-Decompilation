// ---- Overview (plain English) ----
// The Owner's Kit's "remote control" for the game. Creatures.exe publishes an OLE automation
// object called "SFC.OLE"; this class is the thin client-side wrapper around it. Each of the five
// methods sends one call to the game:
//   CreateMacro  - ask the game for a private script runner (a "macro holder") and get a handle;
//   LoadMacro    - hand that runner a CAOS script (the game's scripting language) as text;
//   RequestMacro - run the loaded script and have its text output written back into our buffer;
//   ExecuteMacro - load and run a script in one go, with no reply;
//   DestroyMacro - free the runner again.
// CPropSheet (propsheet.cpp) owns one of these and builds the higher-level helpers on top of it.
// The game's side of every call is CSfcOLE in game/src/sfcole.cpp.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") automation client of Creatures.exe's "SFC.OLE" server (reconstruction;
// members in src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class)
// embedded in CPropSheet at +0x8c. The same source as Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's
// SfcDispatch (ported from applets/breederskit src/sfcdispatch.h in the ticks 1-2 prep (queue 1), re-keyed from this exe's bytes:
// all 5 wrappers identical to Breeder's Kit's byte for byte modulo relocations / call targets, archive/logs/verify-ported-g1.log,
// archive/logs/pair-sfcdispatch-g1.log; here the file sits between the app's and CDIBStatic's files). The methods are named after the
// server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3, DestroyMacro 4, LoadMacro 5); each is
// one InvokeHelper call. Callers (CPropSheet, this = sheet +0x8c): 0x004064c0 DestroyMacro + CreateMacro, 0x00406540 DestroyMacro,
// 0x004065c0 LoadMacro, 0x00406650 ExecuteMacro, 0x00406710 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// A plain COleDispatchDriver: it just remembers the game's IDispatch pointer. Every argument is
// passed as a VARIANT pointer and every method returns the game's TRUE / FALSE answer.
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x0040a4f0 DISPID 1 (parameter info 0x00412650)
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x0040a520 DISPID 2 (parameter info 0x00412654)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x0040a550 DISPID 3 (parameter info 0x00412658)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x0040a580 DISPID 4 (parameter info 0x0041265c)
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x0040a5b0 DISPID 5 (parameter info 0x00412660)
};
VALIDATE_SIZE(SfcDispatch, 8);
