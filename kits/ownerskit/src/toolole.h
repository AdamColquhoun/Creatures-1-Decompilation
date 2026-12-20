// ---- Overview (plain English) ----
// The other direction of the kit <-> game link. The game starts the kit as an OLE server and
// creates one "Owner.OLE" object (this class). Whenever something happens that the kit should know
// about (a new creature was selected, the game paused, the kit should close, ...) the game calls
// Communicate() on it. Communicate simply passes the event on to the main window
// (CPropSheet::OnCommunicate). When the game lets go of the object, the kit closes itself.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") OLE automation server "Owner.OLE" (reconstruction; members in src/toolole.cpp):
// the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("Owner.OLE")) and calls with its applet
// events (AppletDispatch::Notify: DISPID 1, two VARIANT*). The same source as Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's
// CToolOLE (ported from applets/breederskit src/toolole.h in the ticks 1-2 prep (queue 1), re-keyed from this exe's bytes; all 9
// members and the 14 library functions identical to Breeder's Kit's byte for byte modulo relocations / call targets,
// archive/logs/verify-ported-g1.log, archive/logs/pair-toolole-g1.log; only the ProgID and the two GUIDs differ): Communicate forwards
// the events to the main window (CPropSheet::OnCommunicate 0x00406770, src/propsheet.h) through the app's m_sheet (+0xc4,
// src/ownerskitapp.h), OnFinalRelease closes the main window (Funeral Kit's shapes). The other direction (Owner's Kit sending CAOS
// macros to "SFC.OLE") is SfcDispatch (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {4388EF00-A35C-11CF-BBF2-0020AF71E433} the dispatch interface (0x0040e958; Breeder's Kit: {B4A467E0-AF33-11CF-BBF2-...})
extern const GUID IID_IToolOLE;

// The "Owner.OLE" automation object. It has no data of its own; MFC's CCmdTarget supplies the
// IDispatch machinery, and the static maps below tell MFC which method the game may call.
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x0040e990 (21 slots), CRuntimeClass 0x00412280
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x00404eb0
    static const CRuntimeClass classCToolOLE;           // 0x00412280 ("CToolOLE" 0x00412270, schema 0xffff; its _GetBaseClass,
                                                        // 0x00404f20, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00404f50

    CToolOLE();                                         // 0x00405020
    virtual ~CToolOLE();                                // 0x004050b0 (scalar deleting destructor 0x00405090, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00405110
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x00404f70
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x00404f90
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x00404fb0

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00405140

    static const AFX_MSGMAP messageMap;                 // 0x0040e8e8 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x0040e908
    static const AFX_INTERFACEMAP interfaceMap;         // 0x0040e968
    static COleObjectFactory factory;                   // 0x004127e0 IMPLEMENT_OLECREATE(CToolOLE, "Owner.OLE", ...)
    static const GUID guid;                             // 0x0040e980 {4388EF01-A35C-11CF-BBF2-0020AF71E433}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
