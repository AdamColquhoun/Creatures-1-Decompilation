// ---- Overview (plain English) ----
// Declaration of CSfcOLE, the "SFC.OLE" automation object that the applet kits use to send CAOS
// scripts into the running game (see sfcole.cpp for how the five methods are used).
//
// Creatures.exe (Creatures 1) OLE automation server (reconstruction): "SFC.OLE", the dispatch interface external tools
// use to create macro holders (CMacroHolder), load CAOS scripts into them and run them. Members are in src/sfcole.cpp.
#pragma once
#include "mfc_app.h"
#include "macroholder.h"
#include "layout_check.h"

// {77C733E0-6797-11CF-BBF2-0020AF71E433} the dispatch interface (0x00434568)
extern const GUID IID_ISfcOLE;

// One instance per connected kit. It owns the macro holders (script runners) that kit created and
// deletes any left over when the kit disconnects.
class CSfcOLE : public CCmdTarget {  // vtable 0x004345a0, CRuntimeClass 0x0043a440, 0x3c bytes
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x0042bf70
    static const CRuntimeClass classCSfcOLE;           // 0x0043a440 (schema 0xffff; its _GetBaseClass, 0x0042bfe0,
                                                       // returns RUNTIME_CLASS(CCmdTarget))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0042c010

    CObList m_macros;     // +0x20 the CMacroHolder objects this server created (owned)

    CSfcOLE();                                         // 0x0042c0e0
    virtual ~CSfcOLE();                                // 0x0042c190 (scalar deleting destructor 0x0042c170)
    virtual void OnFinalRelease();                     // vtable +0x18, 0x0042c240
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0042c030
    virtual const AFX_DISPMAP* GetDispatchMap() const; // vtable +0x34, 0x0042c050
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x0042c070

    BOOL AddMacro(CMacroHolder* holder);               // 0x0042c250
    BOOL RemoveMacro(CMacroHolder* holder);            // 0x0042c270 removes and deletes it

    // dispatch methods (DISP_FUNCTION, in dispatch map order; VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
    BOOL RequestMacro(VARIANT* macro, VARIANT* request);  // 0x0042c3a0
    BOOL ExecuteMacro(VARIANT* macro, VARIANT* script);   // 0x0042c3d0
    BOOL CreateMacro(VARIANT* mode, VARIANT* macro);      // 0x0042c2b0
    BOOL DestroyMacro(VARIANT* macro, VARIANT* unused);   // 0x0042c360
    BOOL LoadMacro(VARIANT* macro, VARIANT* script);      // 0x0042c370

    static const AFX_MSGMAP messageMap;                // 0x00434478 (no entries)
    static const AFX_DISPMAP dispatchMap;              // 0x00434498
    static const AFX_INTERFACEMAP interfaceMap;        // 0x00434578
    static COleObjectFactory factory;                  // 0x0043e828 IMPLEMENT_OLECREATE(CSfcOLE, "SFC.OLE", ...)
    static const GUID guid;                            // 0x00434590 {77C733E1-6797-11CF-BBF2-0020AF71E433}
};
VALIDATE_SIZE(CSfcOLE, 0x3c);
VALIDATE_OFFSET(CSfcOLE, m_macros, 0x20);
