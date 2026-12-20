// ---- Overview (plain English) ----
// CToolOLE is the other direction of the kit <-> game link. When the game
// opens the Science Kit it creates this "Science.OLE" automation object inside
// the kit, and from then on calls its single method Communicate to tell the
// kit about events (new creature selected, pause, close...). Communicate just
// forwards to the main window. When the game lets go of the object, the kit
// closes itself.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") OLE automation server "Science.OLE" (reconstruction; members in src/toolole.cpp):
// the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("Science.OLE")) and calls with its applet
// events (AppletDispatch::Notify: DISPID 1, two VARIANT*). The same source as Health Kit's / Owner's Kit's / Breeder's Kit's / Funeral
// Kit's / Injector's / Score Kit's CToolOLE (ported from applets/healthkit src/toolole.h in the queue groups 1-3 prep (queue 1), re-keyed
// from this exe's bytes; all 9 members and the 14 library functions identical to Health Kit's byte for byte modulo relocations / call
// targets, archive/logs/verify-ported-g1-3.log; only the ProgID and the GUIDs differ): Communicate forwards the events to the main
// window (CPropSheet::OnCommunicate 0x0040bfb0, src/propsheet.h) through the app's m_sheet (+0xc4, src/sciencekitapp.h), OnFinalRelease
// closes the main window (Funeral Kit's shapes). The other direction (Science Kit sending CAOS macros to "SFC.OLE") is SfcDispatch
// (src/sfcdispatch.h).
// ORIGINAL QUIRK: the dispatch interface IID (0x00412e38) and the class factory's CLSID (0x00412e60) are the SAME GUID
// {D7885C00-9F7D-11CF-BBF2-0020AF71E433} (the siblings' differ in the first group's last digit, ...C0 / ...C1).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {D7885C00-9F7D-11CF-BBF2-0020AF71E433} the dispatch interface (0x00412e38; Health Kit: {7CCFFEC0-A43D-11CF-BBF2-...}); the
// ORIGINAL QUIRK above: the same GUID as CToolOLE::guid
extern const GUID IID_IToolOLE;

// The automation object the game creates in the kit ("Science.OLE").
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x00412e70 (21 slots), CRuntimeClass 0x004164b8
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x00409880
    static const CRuntimeClass classCToolOLE;           // 0x004164b8 ("CToolOLE" 0x004164a8, schema 0xffff; its _GetBaseClass,
                                                        // 0x004098f0, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00409920

    CToolOLE();                                         // 0x004099f0
    virtual ~CToolOLE();                                // 0x00409a80 (scalar deleting destructor 0x00409a60, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00409ae0
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x00409940
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x00409960
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x00409980

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    // Called by the game with an event code and an argument; see
    // CPropSheet::OnCommunicate.
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00409b10

    static const AFX_MSGMAP messageMap;                 // 0x00412dc8 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x00412de8
    static const AFX_INTERFACEMAP interfaceMap;         // 0x00412e48
    static COleObjectFactory factory;                   // 0x00416928 IMPLEMENT_OLECREATE(CToolOLE, "Science.OLE", ...)
    static const GUID guid;                             // 0x00412e60 {D7885C00-9F7D-11CF-BBF2-0020AF71E433} (= IID_IToolOLE: ORIGINAL QUIRK)
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
