// ---- Overview (plain English) ----
// The kit's "telephone line" to the game. Creatures.exe exposes an OLE automation object called
// "SFC.OLE"; this small wrapper calls its five methods. The game keeps "macro holders" (little private
// CAOS script runners): the kit creates one (CreateMacro), gives it a CAOS script as text (LoadMacro),
// runs it and gets the text reply back (RequestMacro), or runs a one-off script (ExecuteMacro), and
// finally frees it (DestroyMacro). CPropSheet (propsheet.cpp) is the only user.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") automation client of Creatures.exe's "SFC.OLE" server (reconstruction; members in
// src/sfcdispatch.cpp): a ClassWizard COleDispatchDriver wrapper (invented name; no vtable, no runtime class) embedded in CPropSheet at
// +0x8c. The same source as Owner's Kit's / Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's SfcDispatch
// (ported from applets/ownerskit src/sfcdispatch.h in the queue groups 1-2 prep (queue 1), re-keyed from this exe's bytes: the 5
// wrappers identical to Owner's Kit's byte for byte modulo relocations / call targets, archive/logs/verify-ported-g1.log; here the file
// sits between CWeightFont's and CItem's files) PLUS a sixth wrapper only Health Kit has, Method6 (DISPID 6, one VARIANT*; invented
// name: Creatures.exe's CSfcOLE dispatch map has DISPIDs 1-5 only; unreferenced: no call and no pointer anywhere in the image).
// The methods are named after the server's dispatch map (Creatures.exe CSfcOLE: RequestMacro 1, ExecuteMacro 2, CreateMacro 3,
// DestroyMacro 4, LoadMacro 5); each is one InvokeHelper call. Callers (CPropSheet, this = sheet +0x8c): 0x00407b30 DestroyMacro +
// CreateMacro, 0x00407bb0 DestroyMacro, 0x00407c30 LoadMacro, 0x00407cc0 ExecuteMacro, 0x00407d80 RequestMacro.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// Thin OLE wrapper: each method packs its VARIANT arguments and calls the game's method by number.
class SfcDispatch : public COleDispatchDriver {  // 8 bytes: m_lpDispatch +0x00, m_bAutoRelease +0x04
public:
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x004083f0 DISPID 1 (parameter info 0x004163fc)
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x00408420 DISPID 2 (parameter info 0x00416400)
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x00408450 DISPID 3 (parameter info 0x00416404)
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x00408480 DISPID 4 (parameter info 0x00416408)
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x004084b0 DISPID 5 (parameter info 0x0041640c)
    BOOL Method6(VARIANT* argument);                      // 0x004084e0 DISPID 6 (parameter info 0x00416410 VTS_PVARIANT; NEW, unreferenced)
};
VALIDATE_SIZE(SfcDispatch, 8);
