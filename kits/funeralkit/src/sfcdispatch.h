// ---- Overview (plain English) ----
// The kit's "outbox" to the game: a thin wrapper around the game's "SFC.OLE" automation object. Each method
// calls the game's method of the same name by number (DISPID) with two VARIANT pointers. Through it a kit gets
// a script runner in the game (CreateMacro), gives it CAOS text (LoadMacro), runs it with or without a text
// reply (RequestMacro / ExecuteMacro) and frees it (DestroyMacro). CPropSheet uses it.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") automation client of Creatures.exe's "SFC.OLE" server (reconstruction;
// members in src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class)
// embedded in CPropSheet at +0x8c. The same source as Injector's / Score Kit's SfcDispatch (ported from applets/injector
// src/sfcdispatch.h, re-keyed by archive/match/rekey_g5_8.py; all 5 wrappers identical modulo addresses, archive/logs/
// pair-sfcdispatch.log; here the file sits between the CDIBStatic and CCoverPage files). The methods
// are named after the server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3, DestroyMacro
// 4, LoadMacro 5); each is one InvokeHelper call. Callers (CPropSheet): 0x004047a0 DestroyMacro + CreateMacro, 0x00404820
// DestroyMacro, 0x004048a0 LoadMacro, 0x00404930 ExecuteMacro, 0x004049f0 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// The OLE client wrapper for the game's "SFC.OLE" object (see the overview above).
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x00405800 DISPID 1 (parameter info 0x00411320)
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x00405830 DISPID 2 (parameter info 0x00411324)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x00405860 DISPID 3 (parameter info 0x00411328)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x00405890 DISPID 4 (parameter info 0x0041132c)
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x004058c0 DISPID 5 (parameter info 0x00411330)
};
VALIDATE_SIZE(SfcDispatch, 8);
