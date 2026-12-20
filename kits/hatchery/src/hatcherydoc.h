// ---- Overview (plain English) ----
// Declares the Hatchery's document. It holds no data of its own; it is where the link to the running
// game lives: one "macro holder" in the game through which CAOS scripts are run.
// Hatchery.exe (Creatures 1 applet) document (reconstruction; members in src/hatcherydoc.cpp): the AppWizard SDI document
// with OLE automation enabled (empty dispatch map, interface IID_IHatchery). It holds the automation link to Creatures.exe:
// the view's timer calls Connect("SFC.OLE") (0x00404d10), which creates the SfcDispatch driver and a server-side macro
// (InitMacro); SendMacro then runs CAOS text in that macro (ExecuteMacro), SendQuit tells the game the applet is closing.
#pragma once
#include "mfc_app.h"
#include "sfcdispatch.h"
#include "layout_check.h"

// {BE01C582-66B3-11CF-8756-0020AF4B3441} the document's dispatch interface (0x00408740)
extern const GUID IID_IHatchery;

// The document: the OLE link to Creatures.exe.
class CHatcheryDoc : public CDocument {  // 0x64 bytes, vtable 0x00408768, CRuntimeClass 0x0040a5a0
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();           // 0x004050b0
    static const CRuntimeClass classCHatcheryDoc;       // 0x0040a5a0 (schema 0xffff; its _GetBaseClass, 0x00405120,
                                                        // returns RUNTIME_CLASS(CDocument))
    virtual CRuntimeClass* GetRuntimeClass() const;     // vtable +0x00, 0x00405150

    CHatcheryDoc();                                     // 0x004051c0
    virtual ~CHatcheryDoc();                            // 0x004052d0 (scalar deleting destructor 0x00405260, vtable +0x04)
    virtual void Serialize(CArchive& ar);               // vtable +0x08, 0x004054d0
    virtual const AFX_MSGMAP* GetMessageMap() const;    // vtable +0x30, 0x00405170
    virtual const AFX_DISPMAP* GetDispatchMap() const;  // vtable +0x34, 0x00405190
    virtual const AFX_INTERFACEMAP* GetInterfaceMap() const;  // vtable +0x3c, 0x004051b0
    virtual BOOL OnNewDocument();                       // vtable +0x74, 0x00405340

    BOOL Connect(LPCSTR progId);                        // 0x00405380
    BOOL InitMacro();                                   // 0x00405450
    BOOL SendMacro(LPCSTR script);                      // 0x004054e0
    void SendQuit();                                    // 0x00405580

    SfcDispatch m_sfc;   // +0x54 the "SFC.OLE" automation driver (Creatures.exe)
    LONG m_macro;        // +0x5c the server's macro handle (CreateMacro's reply, VT_I4); 0 = none
    BOOL m_unknown60;    // +0x60 cleared by Connect and InitMacro, never read (not initialised by the constructor)

    static const AFX_MSGMAP messageMap;                 // 0x004086f0 (no entries)
    static const AFX_DISPMAP dispatchMap;               // 0x00408710 (no entries)
    static const AFX_INTERFACEMAP interfaceMap;         // 0x00408750
};
VALIDATE_SIZE(CHatcheryDoc, 0x64);
VALIDATE_OFFSET(CHatcheryDoc, m_xDispatch, 0x10);
VALIDATE_OFFSET(CHatcheryDoc, m_sfc, 0x54);
VALIDATE_OFFSET(CHatcheryDoc, m_macro, 0x5c);
VALIDATE_OFFSET(CHatcheryDoc, m_unknown60, 0x60);
