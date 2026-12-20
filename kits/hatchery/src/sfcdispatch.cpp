// ---- Overview (plain English) ----
// The client side of the game's "SFC.OLE" object (the three methods the Hatchery uses). Each method passes
// two VARIANT pointers to the game method with the same dispatch number and returns its TRUE / FALSE:
//   2 ExecuteMacro  load a CAOS script into a holder and start it;
//   3 CreateMacro   make a macro holder in the given mode and return its handle;
//   4 DestroyMacro  free a holder.
// Hatchery.exe (Creatures 1 applet) automation client of Creatures.exe's "SFC.OLE" (reconstruction). Class declaration:
// src/sfcdispatch.h. ClassWizard COleDispatchDriver wrapper: each method is one InvokeHelper call with its own static
// parameter-info string (VTS_PVARIANT VTS_PVARIANT at 0x0040a57c / 0x0040a580 / 0x0040a584).
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(ExecuteMacro, 0x00405020)
// RE_HOOK(CreateMacro, 0x00405050)
// RE_HOOK(DestroyMacro, 0x00405080)

// Calls the game's ExecuteMacro (dispatch id 2).
// 0x00405020
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Calls the game's CreateMacro (dispatch id 3).
// 0x00405050
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Calls the game's DestroyMacro (dispatch id 4).
// 0x00405080
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}
