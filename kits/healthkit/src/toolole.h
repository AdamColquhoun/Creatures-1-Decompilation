// ---- Overview (plain English) ----
// The other direction of the link: the game talking to the kit. Health Kit registers an OLE object
// called "Health.OLE". When the player opens the kit, Creatures.exe creates this object (which starts
// HealthKit.exe if needed) and from then on calls its one method, Communicate, with short event codes
// such as "the selected creature changed" or "the game was paused". CToolOLE just passes each event on
// to the main window (CPropSheet::OnCommunicate).
//
// HealthKit.exe (Creatures 1 applet "Health Kit") OLE automation server "Health.OLE" (reconstruction; members in src/toolole.cpp):
// the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("Health.OLE")) and calls with its applet
// events (AppletDispatch::Notify: DISPID 1, two VARIANT*). The same source as Owner's Kit's / Breeder's Kit's / Funeral Kit's /
// Injector's / Score Kit's CToolOLE (ported from applets/ownerskit src/toolole.h in the queue groups 1-2 prep (queue 1), re-keyed from
// this exe's bytes; all 9 members and the 14 library functions identical to Owner's Kit's byte for byte modulo relocations / call
// targets, archive/logs/verify-ported-g1.log; only the ProgID and the two GUIDs differ): Communicate forwards the events to the main
// window (CPropSheet::OnCommunicate 0x00407de0, src/propsheet.h) through the app's m_sheet (+0xc4, src/healthkitapp.h), OnFinalRelease
// closes the main window (Funeral Kit's shapes). The other direction (Health Kit sending CAOS macros to "SFC.OLE") is SfcDispatch
// (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {7CCFFEC0-A43D-11CF-BBF2-0020AF71E433} the dispatch interface (0x00412c30; Owner's Kit: {4388EF00-A35C-11CF-BBF2-...})
extern const GUID IID_IToolOLE;

// The OLE object the game creates and calls. It has no data of its own; everything is in the maps.
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x00412c68 (21 slots), CRuntimeClass 0x00416458
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x00408910
    static const CRuntimeClass classCToolOLE;           // 0x00416458 ("CToolOLE" 0x00416448, schema 0xffff; its _GetBaseClass,
                                                        // 0x00408980, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x004089b0

    CToolOLE();                                         // 0x00408a80
    virtual ~CToolOLE();                                // 0x00408b10 (scalar deleting destructor 0x00408af0, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00408b70
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x004089d0
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x004089f0
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x00408a10

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00408ba0

    static const AFX_MSGMAP messageMap;                 // 0x00412bc0 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x00412be0
    static const AFX_INTERFACEMAP interfaceMap;         // 0x00412c40
    static COleObjectFactory factory;                   // 0x00416930 IMPLEMENT_OLECREATE(CToolOLE, "Health.OLE", ...)
    static const GUID guid;                             // 0x00412c58 {7CCFFEC1-A43D-11CF-BBF2-0020AF71E433}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
