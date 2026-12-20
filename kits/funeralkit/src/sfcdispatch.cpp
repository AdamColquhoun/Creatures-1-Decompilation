// ---- Overview (plain English) ----
// The five calls into the game's "SFC.OLE" object (see sfcole.cpp in the game). Each one is a single
// InvokeHelper call: method number, "call a method", result type BOOL, and the two arguments passed as
// VARIANT pointers (so the game can write results back into them).
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") automation client of Creatures.exe's "SFC.OLE" (reconstruction; ticks 5-8
// scaffold (queue 5), ported from applets/injector src/sfcdispatch.cpp, re-keyed by archive/match/rekey_g5_8.py; the same source as
// Injector's / Score Kit's SfcDispatch; the reference bodies are refs/toolole/sfcdispatch_ref.cpp). Class declaration:
// src/sfcdispatch.h. ClassWizard
// COleDispatchDriver wrapper: each method is one InvokeHelper call with its own static parameter-info string
// (VTS_PVARIANT VTS_PVARIANT at 0x00411320 / 0x00411324 / 0x00411328 / 0x0041132c / 0x00411330).
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x00405800)
// RE_HOOK(ExecuteMacro, 0x00405830)
// RE_HOOK(CreateMacro, 0x00405860)
// RE_HOOK(DestroyMacro, 0x00405890)
// RE_HOOK(LoadMacro, 0x004058c0)

// Runs the loaded script in a runner; for mode-1 runners the game writes the text reply into the buffer the
// request VARIANT points at. (DISPID 1)
// 0x00405800
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Loads a script into a runner and runs it with no reply buffer. (DISPID 2; only safe with mode-0 runners,
// see R-GD-28 in the game's sfcole.cpp.)
// 0x00405830
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Asks the game for a new script runner in the given mode; the game writes its handle into the second VARIANT.
// (DISPID 3)
// 0x00405860
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Frees a script runner in the game. (DISPID 4)
// 0x00405890
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Gives a runner a CAOS script (8-bit text in a BSTR). (DISPID 5)
// 0x004058c0
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}
