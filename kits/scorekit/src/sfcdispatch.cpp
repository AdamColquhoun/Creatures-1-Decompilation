// ---- Overview (plain English) ----
// The client side of the game's "SFC.OLE" object. Each method forwards two VARIANT pointers to the game
// method with the same dispatch number and returns the game's TRUE / FALSE:
//   1 RequestMacro  run the holder's script and write its output into the request's string;
//   2 ExecuteMacro  load a script and run it without a reply;
//   3 CreateMacro   make a macro holder in the given mode, return its handle;
//   4 DestroyMacro  free a holder;
//   5 LoadMacro     give a holder its CAOS script.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) automation client of Creatures.exe's "SFC.OLE" (reconstruction; Score Kit's
// copy of Hatchery's SfcDispatch plus RequestMacro / LoadMacro). Class declaration: src/sfcdispatch.h. ClassWizard
// COleDispatchDriver wrapper: each method is one InvokeHelper call with its own static parameter-info string
// (VTS_PVARIANT VTS_PVARIANT at 0x0040c5b0 / 0x0040c5b4 / 0x0040c5b8 / 0x0040c5bc / 0x0040c5c0).
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x004093d0)
// RE_HOOK(ExecuteMacro, 0x00409400)
// RE_HOOK(CreateMacro, 0x00409430)
// RE_HOOK(DestroyMacro, 0x00409460)
// RE_HOOK(LoadMacro, 0x00409490)

// Calls the game's RequestMacro (dispatch id 1).
// 0x004093d0
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Calls the game's ExecuteMacro (dispatch id 2).
// 0x00409400
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Calls the game's CreateMacro (dispatch id 3).
// 0x00409430
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Calls the game's DestroyMacro (dispatch id 4).
// 0x00409460
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Calls the game's LoadMacro (dispatch id 5).
// 0x00409490
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(0x5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}
