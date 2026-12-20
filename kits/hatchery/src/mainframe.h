// ---- Overview (plain English) ----
// Declares the Hatchery's main window frame: a fixed-size window around the 320 x 240 scene that
// remembers its position and, when closed, asks the game to unload the Hatchery.
// Hatchery.exe (Creatures 1 applet) main window (reconstruction; members in src/mainframe.cpp): the AppWizard SDI frame
// window. It keeps its position in the registry ("Location" under HKCU\Software\Gameware Development\Creatures 1\Hatchery\1.0:
// read by OnCreate, written by OnDestroy), is not resizable (PreCreateWindow), passes the palette messages to the view and
// its descendants, and on WM_CLOSE asks Creatures.exe to quit the tool (the document's "inst,app: quit %d,endm" macro)
// while m_notifyGameOnClose is set (CToolOLE::OnFinalRelease clears it before it posts WM_CLOSE).
#pragma once
#include "mfc_app.h"
#include "registryhandler.h"
#include "layout_check.h"

// The Hatchery's main window.
class CMainFrame : public CFrameWnd {  // 0xe0 bytes, vtable 0x004083a8, CRuntimeClass 0x0040a180 (IMPLEMENT_DYNCREATE)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x00401b10
    static const CRuntimeClass classCMainFrame;        // 0x0040a180 (schema 0xffff; its _GetBaseClass, 0x00401b80, returns
                                                       // RUNTIME_CLASS(CFrameWnd))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00401bb0

    CRegistryHandler m_registry;  // +0xc0 (constructed by 0x004057b0 in the constructor)
    BOOL m_notifyGameOnClose;     // +0xdc TRUE after construction; OnClose (0x00401f30) sends the document's
                                  // "inst,app: quit %d,endm" macro (0x00405580) to Creatures.exe only while it is set;
                                  // CToolOLE::OnFinalRelease clears it (the game released the tool: it is closing it)

    CMainFrame();                                      // 0x00401be0
    virtual ~CMainFrame();                             // 0x00401c90 (scalar deleting destructor 0x00401c70, vtable +0x04)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401bd0
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);    // vtable +0x60, 0x00401d00

    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00401d20 WM_CREATE
    void OnDestroy();                                  // 0x00401e20 WM_DESTROY
    BOOL OnQueryNewPalette();                          // 0x00401ea0 WM_QUERYNEWPALETTE
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00401f00 WM_PALETTECHANGED
    void OnClose();                                    // 0x00401f30 WM_CLOSE

    static const AFX_MSGMAP messageMap;                // 0x00408310
};
VALIDATE_SIZE(CMainFrame, 0xe0);
VALIDATE_OFFSET(CMainFrame, m_registry, 0xc0);
VALIDATE_OFFSET(CMainFrame, m_notifyGameOnClose, 0xdc);
