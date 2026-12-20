// ---- Overview (plain English) ----
// Declares CToolOLE, the "Hatchery.OLE" object the game creates to start the Hatchery. The Hatchery
// ignores the game's events; when the game lets go of the object, the Hatchery closes.
// Hatchery.exe (Creatures 1 applet) OLE automation server "Hatchery.OLE" (reconstruction; members in src/toolole.cpp):
// the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("Hatchery.OLE")) and calls
// with its applet events (AppletDispatch::Notify: DISPID 1, two VARIANT*). An AppWizard CCmdTarget with automation;
// Communicate ignores the events and answers TRUE; when the game releases the object (closing the applet) OnFinalRelease
// closes the Hatchery main window. The other direction (Hatchery sending CAOS macros to "SFC.OLE") is SfcDispatch
// (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {F10D5CA0-A8B7-11CF-BBF2-0020AF71E433} the dispatch interface (0x00408280)
extern const GUID IID_IToolOLE;

// The OLE object the game talks to (its events are ignored).
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x004082b8, CRuntimeClass 0x0040a158
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x00401860
    static const CRuntimeClass classCToolOLE;           // 0x0040a158 (schema 0xffff; its _GetBaseClass, 0x004018d0,
                                                        // returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00401900

    CToolOLE();                                         // 0x004019d0
    virtual ~CToolOLE();                                // 0x00401a60 (scalar deleting destructor 0x00401a40, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00401ac0
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x00401920
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x00401940
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x00401960

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00401b00

    static const AFX_MSGMAP messageMap;                 // 0x00408210 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x00408230
    static const AFX_INTERFACEMAP interfaceMap;         // 0x00408290
    static COleObjectFactory factory;                   // 0x0040a848 IMPLEMENT_OLECREATE(CToolOLE, "Hatchery.OLE", ...)
    static const GUID guid;                             // 0x004082a8 {F10D5CA1-A8B7-11CF-BBF2-0020AF71E433}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
