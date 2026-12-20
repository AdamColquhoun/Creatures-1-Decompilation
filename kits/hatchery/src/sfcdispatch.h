// ---- Overview (plain English) ----
// Declares SfcDispatch, the client side of the game's "SFC.OLE" object. The Hatchery only needs three of
// its methods: create a macro holder, destroy it, and run a CAOS script in it.
// Hatchery.exe (Creatures 1 applet) automation client of Creatures.exe's "SFC.OLE" server (reconstruction; members in
// src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class) embedded in
// the document at +0x54 (CHatcheryDoc: connect 0x00405380, CreateDispatch("SFC.OLE") then 0x00405450; macros sent by
// 0x004054e0 through ExecuteMacro). The methods are named after the server's dispatch map (Creatures.exe CSfcOLE:
// RequestMacro 1, ExecuteMacro 2, CreateMacro 3, DestroyMacro 4, LoadMacro 5); each is one InvokeHelper call.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// OLE remote control for Creatures.exe (one InvokeHelper call per method).
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);  // 0x00405020 DISPID 2 (parameter info 0x0040a57c)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);     // 0x00405050 DISPID 3 (parameter info 0x0040a580)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);  // 0x00405080 DISPID 4 (parameter info 0x0040a584)
};
VALIDATE_SIZE(SfcDispatch, 8);
