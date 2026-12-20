// ---- Overview (plain English) ----
// SfcDispatch is the kit's handle on the game's automation object "SFC.OLE". Each method calls one
// of the game's methods by number with two VARIANT pointers and returns its TRUE / FALSE answer:
// 1 RequestMacro (run a holder's script, reply text into the string given), 2 ExecuteMacro (load and
// run a script, no reply), 3 CreateMacro (new holder in a mode, handle returned), 4 DestroyMacro
// (free a holder and kill its script), 5 LoadMacro (give a holder its script). The VARIANTs are
// passed by reference, so the game can write results back into them.
// observation.exe (Creatures 1 applet "Observation Kit") automation client of Creatures.exe's "SFC.OLE" (reconstruction; tick 1-3
// scaffold (queue 1), ported from applets/funeralkit src/sfcdispatch.cpp; the same source as Funeral Kit's / Injector's / Score Kit's
// SfcDispatch; the reference bodies are refs/toolole/sfcdispatch_ref.cpp). Class declaration: src/sfcdispatch.h. ClassWizard
// COleDispatchDriver wrapper: each method is one InvokeHelper call with its own static parameter-info string
// (VTS_PVARIANT VTS_PVARIANT at 0x0040a384 / 0x0040a388 / 0x0040a38c / 0x0040a390 / 0x0040a394).
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x004065e0)
// RE_HOOK(ExecuteMacro, 0x00406610)
// RE_HOOK(CreateMacro, 0x00406640)
// RE_HOOK(DestroyMacro, 0x00406670)
// RE_HOOK(LoadMacro, 0x004066a0)

// Game method 1: run the holder's script and write its reply text into request's string.
// 0x004065e0
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Game method 2: load the script into the holder and run it (no reply).
// 0x00406610
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Game method 3: make a holder in the given mode; its handle comes back in 'macro'.
// 0x00406640
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Game method 4: free the holder (its script is killed). An unknown handle just gives FALSE.
// 0x00406670
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Game method 5: give the holder its CAOS script text.
// 0x004066a0
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}
