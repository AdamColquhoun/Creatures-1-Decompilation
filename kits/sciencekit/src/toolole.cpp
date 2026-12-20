// ---- Overview (plain English) ----
// Implementation of the kit's "Science.OLE" automation object (see toolole.h):
// the MFC tables that publish the one method "Communicate" to OLE, the class
// factory that lets the game create the object, and the method itself.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") OLE automation server "Science.OLE" (reconstruction; queue groups 1-3 scaffold
// (queue 1), ported from applets/healthkit refs/toolole/ref.cpp / src/toolole.cpp (read-only; there from Owner's Kit's), re-keyed from
// this exe's bytes (archive/logs/verify-ported-g1-3.log); the same source as Health Kit's, Owner's Kit's, Breeder's Kit's, Funeral
// Kit's, Injector's, Score Kit's and Hatchery's CToolOLE; ProgID and GUIDs are Science Kit's: IID and CLSID are the SAME GUID here,
// ORIGINAL QUIRK, src/toolole.h).
// Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "Science.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x004098f0 _GetBaseClass, 0x00409930 / 0x00409950 / 0x00409970 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x00409900 / 0x00409910 the AFX_CLASSINIT initializer (static object
// 0x00416974), 0x00409990 / 0x004099a0 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x00416928), 0x004099c0 / 0x004099d0 its atexit registration and destructor (guard bit 0x00416920),
// 0x00409a60 scalar deleting destructor, EH funclets 0x004098e2 (CreateObject: operator delete 0x00401ab0) / 0x00409a51 /
// 0x00409ad3 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "sciencekitapp.h"
#include "propsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x00409880)
// RE_HOOK(GetRuntimeClass, 0x00409920)
// RE_HOOK(GetMessageMap, 0x00409940)
// RE_HOOK(GetDispatchMap, 0x00409960)
// RE_HOOK(GetInterfaceMap, 0x00409980)
// RE_HOOK(CToolOLE, 0x004099f0)
// RE_HOOK(~CToolOLE, 0x00409a80)
// RE_HOOK(OnFinalRelease, 0x00409ae0)
// RE_HOOK(Communicate, 0x00409b10)

// MFC run-time type plumbing: the base class is CCmdTarget.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x004098f0
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

// No window messages: the message table is empty.
static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x00409930
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x00412dd0 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

// Base automation table: CCmdTarget's.
static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x00409950
{
    return &CCmdTarget::dispatchMap;
}

// The automation table: one method, "Communicate", returning a BOOL and taking
// two VARIANT pointers. Dispatch id -1 means "numbered by position" (so 1).
// 0x00412df8: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x004164d0
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

// Interface id of the automation interface (same value as the class id below).
const GUID IID_IToolOLE = {0xd7885c00, 0x9f7d, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x00412e38

// Base interface table: CCmdTarget's.
static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x00409970
{
    return &CCmdTarget::interfaceMap;
}

// The interface table: the object answers to IID_IToolOLE with its IDispatch.
// 0x00412e50: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

// ORIGINAL QUIRK: the same GUID as IID_IToolOLE
// Class id under which Windows knows "Science.OLE". The factory object
// registers it; FALSE = a new kit object for every creation request.
const GUID CToolOLE::guid = {0xd7885c00, 0x9f7d, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x00412e60
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "Science.OLE");  // 0x00416928

// Lets the factory create a new CToolOLE (DYNCREATE boilerplate).
// 0x00409880
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// Returns the run-time class record (MFC boilerplate).
// 0x00409920
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// Returns the (empty) message table.
// 0x00409940
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// Returns the automation table.
// 0x00409960
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// Returns the interface table.
// 0x00409980
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Constructor: turns on OLE automation and keeps the application alive while
// the game holds this object.
// 0x004099f0
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: releases that "keep alive" lock.
// 0x00409a80
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// The game released its last reference to us: close the kit's main window
// (asynchronously, by posting WM_CLOSE), then let MFC delete the object.
// 0x00409ae0
void CToolOLE::OnFinalRelease()
{
    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    if (wnd != NULL) {
        ::PostMessage(wnd->m_hWnd, WM_CLOSE, 0, 0);
    }
    CCmdTarget::OnFinalRelease();
}

// The game's notification entry point: hands the event to the main window.
// 0x00409b10
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    return ((CScienceKitApp*)AfxGetApp())->m_sheet->OnCommunicate(event, argument);
}
