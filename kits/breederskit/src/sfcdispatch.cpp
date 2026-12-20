// ---- Overview (plain English) ----
// Bodies of the SFC.OLE wrapper methods (see sfcdispatch.h). Each one packs its two VARIANT pointers
// and calls the game's automation method by number (DISPID 1..5) through MFC's InvokeHelper. The
// game side is CSfcOLE in game/src/sfcole.cpp.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") automation client of Creatures.exe's "SFC.OLE" (reconstruction; tick 1-2
// scaffold (queue 1), ported from applets/funeralkit src/sfcdispatch.cpp, re-keyed by hand from archive/logs/pair-sfcdispatch.log; the
// same source as Funeral Kit's / Injector's / Score Kit's / Observation's SfcDispatch; the reference bodies are
// refs/toolole/sfcdispatch_ref.cpp). Class declaration: src/sfcdispatch.h. ClassWizard COleDispatchDriver wrapper: each method is one
// InvokeHelper call with its own static parameter-info string (VTS_PVARIANT VTS_PVARIANT at 0x00412214 / 0x00412218 / 0x0041221c /
// 0x00412220 / 0x00412224). No library function in the span.
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x00403aa0)
// RE_HOOK(ExecuteMacro, 0x00403ad0)
// RE_HOOK(CreateMacro, 0x00403b00)
// RE_HOOK(DestroyMacro, 0x00403b30)
// RE_HOOK(LoadMacro, 0x00403b60)

// Runs the holder's script and lets the game write its text output into the caller's string
// ("request"). Method number 1 on the game side.
// 0x00403aa0
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Gives the holder a script and runs it without collecting any output. Method number 2.
// 0x00403ad0
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Asks the game for a new script holder. "mode" (a 16-bit int) chooses how it runs requests (0 = start
// the script in the world, 1 = run now and return text output, 2 = brain/neuron query); the
// holder's handle comes back in "macro". Method number 3.
// 0x00403b00
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Frees the game-side holder named by "macro". Method number 4.
// 0x00403b30
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Stores a CAOS script in the holder without running it. Method number 5.
// 0x00403b60
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}
