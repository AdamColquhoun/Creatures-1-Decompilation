// ---- Overview (plain English) ----
// CToolOLE: the OLE object "ObjectInjector.OLE" that Creatures.exe creates to open the kit and calls
// to send it events. No data of its own; everything is forwarded to the main window.
// Injector.exe (Creatures 1 applet "Object Injector") OLE automation server "ObjectInjector.OLE" (reconstruction; members in
// src/toolole.cpp): the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("ObjectInjector.OLE"))
// and calls with its applet events (AppletDispatch::Notify: DISPID 1, two VARIANT*). The same source as Score Kit's CToolOLE
// (ported from applets/scorekit src/toolole.h, re-keyed; all 9 members and the 14 library functions identical instruction for
// instruction modulo addresses; only the ProgID and the two GUIDs differ): Communicate forwards the events to the main window
// (CPropSheet::OnCommunicate, src/propsheet.h), OnFinalRelease closes the main window. The other direction (Injector sending CAOS
// macros to "SFC.OLE") is SfcDispatch (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {AD841020-2CF4-11D0-AB39-0020AF71E433} the dispatch interface (0x0040ba00; Score Kit: {3DC4BDA0-B95B-11CF-BBF2-...})
extern const GUID IID_IToolOLE;

// The kit's OLE entry point for the game (game-to-kit direction).
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x0040ba38 (21 slots), CRuntimeClass 0x0040e520
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x004080a0
    static const CRuntimeClass classCToolOLE;           // 0x0040e520 ("CToolOLE" 0x0040e510, schema 0xffff; its _GetBaseClass,
                                                        // 0x00408110, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00408140

    CToolOLE();                                         // 0x00408210
    virtual ~CToolOLE();                                // 0x004082a0 (scalar deleting destructor 0x00408280, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00408300
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x00408160
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x00408180
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x004081a0

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00408330

    static const AFX_MSGMAP messageMap;                 // 0x0040b990 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x0040b9b0
    static const AFX_INTERFACEMAP interfaceMap;         // 0x0040ba10
    static COleObjectFactory factory;                   // 0x0040e7c0 IMPLEMENT_OLECREATE(CToolOLE, "ObjectInjector.OLE", ...)
    static const GUID guid;                             // 0x0040ba28 {B07C9809-2CE6-11D0-AB39-0020AF71E433}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
