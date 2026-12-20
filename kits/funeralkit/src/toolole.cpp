// ---- Overview (plain English) ----
// The automation object the game calls into. It exposes one method, "Communicate(event, argument)" (DISPID 1,
// two VARIANT pointers, returns BOOL), which the game's AppletDispatch::Notify invokes. The event is a 4-byte
// code (byte 0 class, byte 1 code, bytes 2-3 data) and the argument a number, e.g. a dead creature's moniker.
// Creating the object locks the application in memory; the last release closes the main window.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") OLE automation server "Funeral.OLE" (reconstruction; ticks 5-8 scaffold (queue 5),
// ported from applets/injector src/toolole.cpp, re-keyed by archive/match/rekey_g5_8.py; the same source as Injector's, Score Kit's and
// Hatchery's CToolOLE; ProgID and GUIDs are Funeral Kit's; the reference bodies are refs/toolole/ref.cpp). Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "Funeral.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x00405e00 _GetBaseClass, 0x00405e40 / 0x00405e60 / 0x00405e80 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x00405e10 / 0x00405e20 the AFX_CLASSINIT initializer (static object
// 0x00411714), 0x00405ea0 / 0x00405eb0 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x004116c8), 0x00405ed0 / 0x00405ee0 its atexit registration and destructor (guard bit 0x004116c0),
// 0x00405f70 scalar deleting destructor, EH funclets 0x00405df2 (CreateObject: operator delete 0x00401670) / 0x00405f61 /
// 0x00405fe3 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "funeralkitapp.h"
#include "propsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x00405d90)
// RE_HOOK(GetRuntimeClass, 0x00405e30)
// RE_HOOK(GetMessageMap, 0x00405e50)
// RE_HOOK(GetDispatchMap, 0x00405e70)
// RE_HOOK(GetInterfaceMap, 0x00405e90)
// RE_HOOK(CToolOLE, 0x00405f00)
// RE_HOOK(~CToolOLE, 0x00405f90)
// RE_HOOK(OnFinalRelease, 0x00405ff0)
// RE_HOOK(Communicate, 0x00406020)

// MFC run-time type information: CToolOLE derives from CCmdTarget.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x00405e00
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

// No window messages: an empty message map.
static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x00405e40
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x0040ea98 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

// The dispatch map: the methods OLE clients may call by name. Only "Communicate".
static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x00405e60
{
    return &CCmdTarget::dispatchMap;
}

// 0x0040eac0: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x00411398
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

// The interface id and class id under which the object is registered, and its class factory ("Funeral.OLE"),
// which COM uses to create a CToolOLE when the game asks for one.
const GUID IID_IToolOLE = {0xd3bcf120, 0xa4d8, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040eb00

static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x00405e80
{
    return &CCmdTarget::interfaceMap;
}

// 0x0040eb18: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

const GUID CToolOLE::guid = {0xd3bcf121, 0xa4d8, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040eb28
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "Funeral.OLE");  // 0x004116c8

// Factory function used by the class factory: makes a new CToolOLE.
// 0x00405d90
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// Returns the run-time class record ("CToolOLE").
// 0x00405e30
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// Returns the (empty) message map.
// 0x00405e50
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// Returns the dispatch map (the "Communicate" method).
// 0x00405e70
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// Returns the interface map (the dispatch interface IID_IToolOLE).
// 0x00405e90
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Constructor: turns on OLE automation for the object and keeps the program alive while the game holds it.
// 0x00405f00
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: releases that hold on the program.
// 0x00405f90
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// The game released its last reference (it closed the kit): close the main window.
// 0x00405ff0
void CToolOLE::OnFinalRelease()
{
    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    if (wnd != NULL)
        PostMessage(wnd->m_hWnd, WM_CLOSE, 0, 0);
    CCmdTarget::OnFinalRelease();
}

// The game's event call: forwards it to the main window (CPropSheet::OnCommunicate) and returns its answer.
// 0x00406020
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    // REVIEW-BUG R-FUN-10: m_sheet is not checked. The game's first call (the "connected, your slot is 9" event)
    // follows right after it creates this object, which it can do as soon as InitInstance has registered the
    // class factory, before the sheet exists. COM delivers that call whenever the kit's thread runs a message
    // loop, e.g. inside the "Unable to locate Creatures directory" message box shown by the sheet's constructor
    // (CPropSheet::Init); m_sheet is still NULL then and this line crashes.
    return ((CFuneralKitApp*)AfxGetApp())->m_sheet->OnCommunicate(event, argument);
}
