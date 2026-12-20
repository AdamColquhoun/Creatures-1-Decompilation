// ---- Overview (plain English) ----
// The five remote calls into the game's SFC.OLE object (see sfcdispatch.h).
// Each one packs its two arguments as pointers to VARIANTs (OLE's
// "any type" value), calls the method by number (1-5, the game's dispatch
// map order) and returns the game's TRUE/FALSE answer.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") automation client of Creatures.exe's "SFC.OLE" (reconstruction; queue groups 1-3
// scaffold (queue 1), ported from applets/healthkit refs/toolole/sfcdispatch_ref.cpp / src/sfcdispatch.cpp (read-only; there from Owner's
// Kit's), re-keyed from this exe's bytes (archive/logs/verify-ported-g1-3.log); the same source as Health Kit's / Owner's Kit's / Breeder's
// Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's SfcDispatch, without Health Kit's sixth wrapper Method6: its parameter
// string "L" (VTS_PVARIANT) is in this program, unreferenced, at 0x00416288 right after LoadMacro's, but no code: the linker dropped the
// unreferenced wrapper). Class declaration: src/sfcdispatch.h. ClassWizard COleDispatchDriver wrapper: each method is one InvokeHelper
// call with its own static parameter-info string (VTS_PVARIANT VTS_PVARIANT at 0x00416274 / 0x00416278 / 0x0041627c / 0x00416280 /
// 0x00416284). No library function in the span (0x004061b0..another exe: one of BreedersKit.exe / Hatchery.exe 0x0040629f, between CMonitorPage's and CDecisionPage's files).
#include <windows.h>
#include "sfcdispatch.h"

// RE_CLASS(SfcDispatch)
// RE_HOOK(RequestMacro, 0x004061b0)
// RE_HOOK(ExecuteMacro, 0x004061e0)
// RE_HOOK(CreateMacro, 0x00406210)
// RE_HOOK(DestroyMacro, 0x00406240)
// RE_HOOK(LoadMacro, 0x00406270)

// Method 1, RequestMacro(handle, buffer): the game runs the macro according to
// its mode and writes the reply text into the buffer string.
// 0x004061b0
BOOL SfcDispatch::RequestMacro(VARIANT* macro, VARIANT* request)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, request);
    return result;
}

// Method 2, ExecuteMacro(handle, script): load and run in one go, no reply.
// 0x004061e0
BOOL SfcDispatch::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(2, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}

// Method 3, CreateMacro(mode, out handle): creates a macro holder in the game.
// 0x00406210
BOOL SfcDispatch::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(3, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, mode, macro);
    return result;
}

// Method 4, DestroyMacro(handle, unused): deletes the macro holder.
// 0x00406240
BOOL SfcDispatch::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(4, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, unused);
    return result;
}

// Method 5, LoadMacro(handle, script): stores the script in the macro holder.
// 0x00406270
BOOL SfcDispatch::LoadMacro(VARIANT* macro, VARIANT* script)
{
    BOOL result;
    static BYTE parms[] = VTS_PVARIANT VTS_PVARIANT;
    InvokeHelper(5, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, macro, script);
    return result;
}
