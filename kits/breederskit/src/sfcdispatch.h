// ---- Overview (plain English) ----
// The kit's "telephone" to the game. Creatures.exe publishes an OLE automation object named "SFC.OLE";
// this wrapper calls its five methods. Together they let the kit send CAOS (the game's scripting
// language) to the game and read back answers:
//   CreateMacro  - ask the game for a private script runner ("macro holder") and get a handle to it;
//   LoadMacro    - give that holder a CAOS script;
//   RequestMacro - run it and receive its text output in a string;
//   ExecuteMacro - load and run in one go, no reply;
//   DestroyMacro - free the holder.
// CPropSheet (propsheet.cpp) is the only user; it hides these calls behind friendlier helpers.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") automation client of Creatures.exe's "SFC.OLE" server (reconstruction;
// members in src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class)
// embedded in CPropSheet at +0x8c. The same source as Funeral Kit's / Injector's / Score Kit's / Observation's SfcDispatch (ported from
// applets/funeralkit src/sfcdispatch.h in the tick 1-2 prep (queue 1), re-keyed by hand; all 5 wrappers identical modulo addresses,
// archive/logs/pair-sfcdispatch.log; here the file sits between the CPregnancyPage and CCoverPage files). The methods are named after
// the server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3, DestroyMacro 4, LoadMacro 5); each
// is one InvokeHelper call. Callers (CPropSheet): 0x00406640 DestroyMacro + CreateMacro, 0x004066c0 DestroyMacro, 0x00406740
// LoadMacro, 0x004067d0 ExecuteMacro, 0x00406890 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Thin wrapper over an IDispatch pointer to the game's SFC.OLE object: one method per OLE method.
// Each returns the game's BOOL answer (TRUE = success).
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x00403aa0 DISPID 1 (parameter info 0x00412214)
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x00403ad0 DISPID 2 (parameter info 0x00412218)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x00403b00 DISPID 3 (parameter info 0x0041221c)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x00403b30 DISPID 4 (parameter info 0x00412220)
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x00403b60 DISPID 5 (parameter info 0x00412224)
};
VALIDATE_SIZE(SfcDispatch, 8);
