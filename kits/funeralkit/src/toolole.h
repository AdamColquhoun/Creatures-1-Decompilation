// ---- Overview (plain English) ----
// The kit's "inbox" from the game. The game creates this OLE object by its name "Funeral.OLE" (registered by
// the kit) when it opens the kit, and then calls its one method, Communicate, whenever something happens that
// the kit should know about (here mainly: "creature X died"). When the game lets go of the object, the kit's
// window is closed.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") OLE automation server "Funeral.OLE" (reconstruction; members in src/toolole.cpp):
// the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("Funeral.OLE")) and calls with its applet
// events (AppletDispatch::Notify: DISPID 1, two VARIANT*). The same source as Injector's / Score Kit's CToolOLE (ported from
// applets/injector src/toolole.h, re-keyed by archive/match/rekey_g5_8.py; all 9 members and the 14 library functions identical
// instruction for instruction modulo addresses, archive/logs/pair-toolole.log; only the ProgID and the two GUIDs differ): Communicate
// forwards the events to the main window (CPropSheet::OnCommunicate, src/propsheet.h), OnFinalRelease closes the main window. The
// other direction (Funeral Kit sending CAOS macros to "SFC.OLE") is SfcDispatch (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {D3BCF120-A4D8-11CF-BBF2-0020AF71E433} the dispatch interface (0x0040eb00; Injector: {AD841020-2CF4-11D0-AB39-...})
extern const GUID IID_IToolOLE;

// The automation object the game talks to (see the overview above). It has no data of its own.
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x0040eb38 (21 slots), CRuntimeClass 0x00411380
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x00405d90
    static const CRuntimeClass classCToolOLE;           // 0x00411380 ("CToolOLE" 0x00411370, schema 0xffff; its _GetBaseClass,
                                                        // 0x00405e00, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00405e30

    CToolOLE();                                         // 0x00405f00
    virtual ~CToolOLE();                                // 0x00405f90 (scalar deleting destructor 0x00405f70, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00405ff0
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x00405e50
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x00405e70
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x00405e90

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00406020

    static const AFX_MSGMAP messageMap;                 // 0x0040ea90 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x0040eab0
    static const AFX_INTERFACEMAP interfaceMap;         // 0x0040eb10
    static COleObjectFactory factory;                   // 0x004116c8 IMPLEMENT_OLECREATE(CToolOLE, "Funeral.OLE", ...)
    static const GUID guid;                             // 0x0040eb28 {D3BCF121-A4D8-11CF-BBF2-0020AF71E433}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
