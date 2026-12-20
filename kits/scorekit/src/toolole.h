// ---- Overview (plain English) ----
// Declares CToolOLE, the "Score.OLE" object that the game creates when it starts Score Kit. The game
// calls its one method, Communicate, to send events (score changed, pause, close, new creature...).
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) OLE automation server "Score.OLE" (reconstruction; members in
// src/toolole.cpp): the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("Score.OLE")) and
// calls with its applet events (AppletDispatch::Notify: DISPID 1, two VARIANT*). Score Kit's copy of Hatchery's CToolOLE (same
// AppWizard CCmdTarget source) with two differences: Communicate forwards the events to the main window
// (CPropSheet::OnCommunicate, src/propsheet.h) instead of answering TRUE, and OnFinalRelease only closes the main window (no
// flag store). The other direction (Score Kit sending CAOS macros to "SFC.OLE") is SfcDispatch (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {3DC4BDA0-B95B-11CF-BBF2-0020AF71E433} the dispatch interface (0x0040a0d0)
extern const GUID IID_IToolOLE;

// The OLE object the game talks to (events from the game to the kit).
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x0040a108 (21 slots), CRuntimeClass 0x0040c090
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x004014f0
    static const CRuntimeClass classCToolOLE;           // 0x0040c090 ("CToolOLE" 0x0040c080, schema 0xffff; its _GetBaseClass,
                                                        // 0x00401560, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00401590

    CToolOLE();                                         // 0x00401660
    virtual ~CToolOLE();                                // 0x004016f0 (scalar deleting destructor 0x004016d0, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00401750
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x004015b0
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x004015d0
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x004015f0

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00401780

    static const AFX_MSGMAP messageMap;                 // 0x0040a060 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x0040a080
    static const AFX_INTERFACEMAP interfaceMap;         // 0x0040a0e0
    static COleObjectFactory factory;                   // 0x0040c5f8 IMPLEMENT_OLECREATE(CToolOLE, "Score.OLE", ...)
    static const GUID guid;                             // 0x0040a0f8 {3DC4BDA1-B95B-11CF-BBF2-0020AF71E433}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
