// ---- Overview (plain English) ----
// The other half of the conversation with the game. Besides calling the game (SfcDispatch), the kit is
// itself an OLE object, "Sex.OLE", which the game creates when the player opens Breeder's Kit. The game
// then calls its single method, Communicate, to tell the kit about events (game paused, resumed,
// creature selected, ...). Communicate simply passes them on to the main window. When the game lets go
// of the object, the kit closes itself.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") OLE automation server "Sex.OLE" (reconstruction; members in src/toolole.cpp):
// the object Creatures.exe creates when it opens the applet (ConnectApplet: CreateDispatch("Sex.OLE")) and calls with its applet
// events (AppletDispatch::Notify: DISPID 1, two VARIANT*). The same source as Funeral Kit's / Injector's / Score Kit's CToolOLE
// (ported from applets/funeralkit src/toolole.h in the tick 1-2 prep (queue 1), re-keyed by hand; all 9 members and the 14 library
// functions identical instruction for instruction modulo addresses, archive/logs/pair-toolole.log; only the ProgID and the two GUIDs
// differ): Communicate forwards the events to the main window (CPropSheet::OnCommunicate, src/propsheet.h) through the app's m_sheet,
// OnFinalRelease closes the main window (Funeral Kit's shapes; Observation's other-shaped pair does not apply). The other direction
// (Breeder's Kit sending CAOS macros to "SFC.OLE") is SfcDispatch (src/sfcdispatch.h).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

// {B4A467E0-AF33-11CF-BBF2-0020AF71E433} the dispatch interface (0x0040fda8; Funeral Kit: {D3BCF120-A4D8-11CF-BBF2-...})
extern const GUID IID_IToolOLE;

// The kit's OLE automation object, created by COM on the game's behalf. It holds no data of its own.
class CToolOLE : public CCmdTarget {  // 0x20 bytes (no data of its own), vtable 0x0040fde0 (21 slots), CRuntimeClass 0x00412610
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    // MFC dynamic-creation plumbing (lets the class factory build one of these by name).
    static CObject* __stdcall CreateObject();           // 0x0040a930
    static const CRuntimeClass classCToolOLE;           // 0x00412610 ("CToolOLE" 0x00412600, schema 0xffff; its _GetBaseClass,
                                                        // 0x0040a9a0, returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x0040a9d0

    // Constructor / destructor keep the program alive while the game holds the object.
    CToolOLE();                                         // 0x0040aaa0
    virtual ~CToolOLE();                                // 0x0040ab30 (scalar deleting destructor 0x0040ab10, vtable +0x04)
    virtual void OnFinalRelease();                      // vtable +0x18, 0x0040ab90
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x0040a9f0
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x0040aa10
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x0040aa30

    // dispatch method (DISP_FUNCTION "Communicate", DISPID_UNKNOWN -> 1, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    // The game calls this with an event code and an argument; forwarded to CPropSheet::OnCommunicate.
    BOOL Communicate(VARIANT* event, VARIANT* argument);  // 0x0040abc0

    static const AFX_MSGMAP messageMap;                 // 0x0040fd38 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x0040fd58
    static const AFX_INTERFACEMAP interfaceMap;         // 0x0040fdb8
    static COleObjectFactory factory;                   // 0x00412868 IMPLEMENT_OLECREATE(CToolOLE, "Sex.OLE", ...)
    static const GUID guid;                             // 0x0040fdd0 {B4A467E1-AF33-11CF-BBF2-0020AF71E433}
};
VALIDATE_SIZE(CToolOLE, 0x20);
VALIDATE_OFFSET(CToolOLE, m_xDispatch, 0x10);
