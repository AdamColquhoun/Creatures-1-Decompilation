// ---- Overview (plain English) ----
// The bodies of the "SFC.OLE" wrapper: each one is a single InvokeHelper call that asks OLE to run
// method number 1..6 of the game's automation object with two (or one) VARIANT pointers, and returns
// the game's TRUE / FALSE answer. See the game's src/sfcole.cpp for what the game does with each call.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") automation client of Creatures.exe's "SFC.OLE" (reconstruction; queue groups 1-2
// scaffold (queue 1), ported from applets/ownerskit src/sfcdispatch.cpp (read-only; its ticks 1-2 scaffold
// archive/refinstall-g1/src-scaffold/sfcdispatch.cpp there), re-keyed from this exe's bytes (archive/logs/verify-ported-g1.log); the
// same source as Owner's Kit's / Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's SfcDispatch, plus the NEW
// sixth wrapper Method6). Class declaration: src/sfcdispatch.h. ClassWizard COleDispatchDriver wrapper: each method is one
// InvokeHelper call with its own static parameter-info string (VTS_PVARIANT VTS_PVARIANT at 0x004163fc / 0x00416400 / 0x00416404 /
// 0x00416408 / 0x0041640c; Method6's VTS_PVARIANT at 0x00416410). No library function in the span.
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x004083f0)
// RE_HOOK(ExecuteMacro, 0x00408420)
// RE_HOOK(CreateMacro, 0x00408450)
// RE_HOOK(DestroyMacro, 0x00408480)
// RE_HOOK(LoadMacro, 0x004084b0)
// RE_HOOK(Method6, 0x004084e0)

// Method 1: runs the holder's script in the holder's mode and lets the game write the reply text into
// the caller's string (request). This is how the kit reads values from the game.
// 0x004083f0
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Method 2: loads a script into the holder and runs it without a reply (one-off commands).
// 0x00408420
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Method 3: asks the game for a new macro holder working in the given mode (0 run in the world,
// 1 run at once and reply, 2 ask the brain); the holder's handle comes back in *macro.
// 0x00408450
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Method 4: frees a macro holder.
// 0x00408480
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Method 5: gives the holder a CAOS script (text) to keep, without running it yet.
// 0x004084b0
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Method 6: dead code. The game's SFC.OLE object has only methods 1-5 and nothing in the Health Kit
// calls this; calling it would just fail with an OLE "unknown member" error.
// 0x004084e0
BOOL SfcDispatch::Method6(VARIANT* argument)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT;
    InvokeHelper(6, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, argument);
    return result;
}
