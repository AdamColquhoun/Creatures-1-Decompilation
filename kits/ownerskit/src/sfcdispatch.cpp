// ---- Overview (plain English) ----
// The five calls the Owner's Kit can make on the game's "SFC.OLE" automation object. Each one
// is the standard ClassWizard pattern: InvokeHelper(dispatch id, method call, returns a BOOL,
// two VARIANT* arguments). The dispatch ids 1..5 must match the order of the game's dispatch
// map (game/src/sfcole.cpp). The game reads the BSTR arguments as plain 8-bit text, which is why
// the kit stuffs ordinary char strings into them (see CPropSheet::LoadScript).
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") automation client of Creatures.exe's "SFC.OLE" (reconstruction; ticks 1-2
// scaffold (queue 1), ported from applets/breederskit src/sfcdispatch.cpp (read-only; its tick 1-2 scaffold
// archive/refinstall-g1-2/src-scaffold/sfcdispatch.cpp there), re-keyed from this exe's bytes (archive/logs/verify-ported-g1.log); the
// same source as Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's SfcDispatch). Class declaration:
// src/sfcdispatch.h. ClassWizard COleDispatchDriver wrapper: each method is one InvokeHelper call with its own static parameter-info
// string (VTS_PVARIANT VTS_PVARIANT at 0x00412650 / 0x00412654 / 0x00412658 / 0x0041265c / 0x00412660). No library function in the span.
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x0040a4f0)
// RE_HOOK(ExecuteMacro, 0x0040a520)
// RE_HOOK(CreateMacro, 0x0040a550)
// RE_HOOK(DestroyMacro, 0x0040a580)
// RE_HOOK(LoadMacro, 0x0040a5b0)

// Dispatch id 1: run the script already loaded into the macro holder "macro". "request" carries
// our text buffer; the game writes the script's output (the reply) into it.
// 0x0040a4f0
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Dispatch id 2: load "script" into the macro holder and run it straight away, with no reply.
// (The game crashes if the holder was created in a reply mode, so the kit only uses mode 0 here.)
// 0x0040a520
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Dispatch id 3: ask the game for a new macro holder working in "mode" (0 = run in the world,
// 1 = run at once and write the output into a reply buffer). The handle comes back in "macro".
// 0x0040a550
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Dispatch id 4: free the macro holder "macro". The second argument is not used by the game.
// 0x0040a580
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Dispatch id 5: give the macro holder "macro" a new CAOS script to run later.
// 0x0040a5b0
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}
