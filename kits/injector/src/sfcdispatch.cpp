// ---- Overview (plain English) ----
// The kit-to-game half of the OLE link: thin wrappers that call the five methods of the game's
// "SFC.OLE" object by number. Each passes two VARIANTs (OLE's tagged value type) and gets a BOOL back.
// CPropSheet uses them to create script runners in the game, give them CAOS text and read replies.
// Injector.exe (Creatures 1 applet "Object Injector") automation client of Creatures.exe's "SFC.OLE" (reconstruction; the same
// source as Score Kit's SfcDispatch, ported from applets/scorekit src/sfcdispatch.cpp, re-keyed). Class declaration:
// src/sfcdispatch.h. ClassWizard
// COleDispatchDriver wrapper: each method is one InvokeHelper call with its own static parameter-info string
// (VTS_PVARIANT VTS_PVARIANT at 0x0040e324 / 0x0040e328 / 0x0040e32c / 0x0040e330 / 0x0040e334).
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x004051e0)
// RE_HOOK(ExecuteMacro, 0x00405210)
// RE_HOOK(CreateMacro, 0x00405240)
// RE_HOOK(DestroyMacro, 0x00405270)
// RE_HOOK(LoadMacro, 0x004052a0)

// Method 1: run the holder's stored script and let the game write its text reply into request's string.
// 0x004051e0
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Method 2: load a script into the holder and start it (no reply).
// 0x00405210
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Method 3: create a holder in the given mode; its handle comes back in macro.
// 0x00405240
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Method 4: free a holder.
// 0x00405270
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Method 5: give a holder a script to keep (run later by RequestMacro).
// 0x004052a0
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}
