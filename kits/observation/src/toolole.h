// ---- Overview (plain English) ----
// The Observation Kit's OLE automation object "OVERVIEW.OLE": the game creates it to open the kit,
// calls Communicate with event codes, and releases it to close the kit.
// observation.exe (Creatures 1 applet "Observation Kit") OLE automation server "OVERVIEW.OLE" (reconstruction; members in
// src/toolole.cpp): the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch of the ProgID) and calls
// with its applet events (AppletDispatch::Notify: DISPID 1, two VARIANT*). The same source as Funeral Kit's / Injector's / Score Kit's
// CToolOLE (ported from applets/funeralkit src/toolole.h in the tick 1-3 prep (queue 3); 7 of the 9 members and all 14 library
// functions identical instruction for instruction modulo addresses, archive/logs/pair-toolole.log; ProgID "OVERVIEW.OLE" and both
// GUIDs differ) with two members of another shape: OnFinalRelease only calls the base (no WM_CLOSE post: a bare jmp), and
// Communicate forwards the events to the main window through the app's out-of-line GetSheet (src/observationapp.h) to
// COverviewSheet::OnCommunicate (src/overviewsheet.h). The other direction (Observation sending CAOS macros to "SFC.OLE") is
// SfcDispatch (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {82720CE0-C6E4-11D0-A8BB-00A0C9008A48} the dispatch interface (0x00408308; Funeral Kit: {D3BCF120-A4D8-11CF-BBF2-...})
extern const GUID IID_IToolOLE;

// The object the game talks to. No data of its own; Communicate forwards to the main window.
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x00408340 (21 slots), CRuntimeClass 0x0040a088
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x004017d0
    static const CRuntimeClass classCToolOLE;           // 0x0040a088 ("CToolOLE" 0x0040a078, schema 0xffff; its _GetBaseClass,
                                                        // 0x00401840, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00401870

    CToolOLE();                                         // 0x00401880
    virtual ~CToolOLE();                                // 0x00401910 (scalar deleting destructor 0x004018f0, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x00401970 (a jmp to CCmdTarget::OnFinalRelease, 4096)
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x00401990
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x004019b0
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x004019d0

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x00401a40

    static const AFX_MSGMAP messageMap;                 // 0x00408298 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x004082b8
    static const AFX_INTERFACEMAP interfaceMap;         // 0x00408318
    static COleObjectFactory factory;                   // 0x0040a3c8 IMPLEMENT_OLECREATE(CToolOLE, "OVERVIEW.OLE", ...)
    static const GUID guid;                             // 0x00408330 {82720CE1-C6E4-11D0-A8BB-00A0C9008A48}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
