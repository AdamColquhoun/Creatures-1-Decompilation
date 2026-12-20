// ---- Overview (plain English) ----
// The "Owner.OLE" automation server that the game talks to. Most of this file is MFC boilerplate
// written out by hand (runtime class, message map, dispatch map, interface map and the class
// factory that registers "Owner.OLE" with Windows). The interesting parts are at the end:
// the constructor / destructor keep the program alive while the game holds the object,
// OnFinalRelease closes the kit when the game drops it, and Communicate forwards game events.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") OLE automation server "Owner.OLE" (reconstruction; ticks 1-2 scaffold (queue 1),
// ported from applets/breederskit src/toolole.cpp (read-only; its tick 1-2 scaffold archive/refinstall-g1-2/src-scaffold/toolole.cpp
// there), re-keyed from this exe's bytes (archive/logs/verify-ported-g1.log, archive/logs/pair-toolole-g1.log); the same source as
// Breeder's Kit's, Funeral Kit's, Injector's, Score Kit's and Hatchery's CToolOLE; ProgID and GUIDs are Owner's Kit's).
// Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "Owner.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x00404f20 _GetBaseClass, 0x00404f60 / 0x00404f80 / 0x00404fa0 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x00404f30 / 0x00404f40 the AFX_CLASSINIT initializer (static object
// 0x0041282c), 0x00404fc0 / 0x00404fd0 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x004127e0), 0x00404ff0 / 0x00405000 its atexit registration and destructor (guard bit 0x004127d8),
// 0x00405090 scalar deleting destructor, EH funclets 0x00404f12 (CreateObject: operator delete 0x004022a0) / 0x00405081 /
// 0x00405103 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "ownerskitapp.h"
#include "propsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x00404eb0)
// RE_HOOK(GetRuntimeClass, 0x00404f50)
// RE_HOOK(GetMessageMap, 0x00404f70)
// RE_HOOK(GetDispatchMap, 0x00404f90)
// RE_HOOK(GetInterfaceMap, 0x00404fb0)
// RE_HOOK(CToolOLE, 0x00405020)
// RE_HOOK(~CToolOLE, 0x004050b0)
// RE_HOOK(OnFinalRelease, 0x00405110)
// RE_HOOK(Communicate, 0x00405140)

// MFC helper: tells the runtime-class system that CToolOLE derives from CCmdTarget.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x00404f20
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x00404f60
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x0040e8f0 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x00404f80
{
    return &CCmdTarget::dispatchMap;
}

// The dispatch map: one method, "Communicate", that the game calls with dispatch id 1. The second
// row is the end-of-table marker.
// 0x0040e918: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x00412298
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

const GUID IID_IToolOLE = {0x4388ef00, 0xa35c, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040e958

static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x00404fa0
{
    return &CCmdTarget::interfaceMap;
}

// The interface map: answers QueryInterface for IID_IToolOLE with the IDispatch part of the object.
// 0x0040e970: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

// The class id under which Windows knows "Owner.OLE"; the factory object creates a CToolOLE on demand.
const GUID CToolOLE::guid = {0x4388ef01, 0xa35c, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040e980
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "Owner.OLE");  // 0x004127e0

// MFC factory function: makes a new CToolOLE when the game asks Windows for an "Owner.OLE" object.
// 0x00404eb0
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x00404f50
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// MFC boilerplate: returns this class's (empty) message map.
// 0x00404f70
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// MFC boilerplate: returns the dispatch map, so MFC knows "Communicate" exists.
// 0x00404f90
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// MFC boilerplate: returns the interface map used by QueryInterface.
// 0x00404fb0
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Turns on OLE automation for this object and locks the application in memory, so the kit does not
// quit while the game still holds the object.
// 0x00405020
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Undoes the lock taken by the constructor.
// 0x004050b0
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// Called when the game releases its last reference (normally because the game is closing the
// kit or shutting down): asks the kit's main window to close, then lets MFC free the object.
// 0x00405110
void CToolOLE::OnFinalRelease()
{
    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    if (wnd != NULL)
        PostMessage(wnd->m_hWnd, WM_CLOSE, 0, 0);
    CCmdTarget::OnFinalRelease();
}

// The single method the game calls. "event" packs an event code (see CPropSheet::OnCommunicate);
// "argument" is extra data. Everything is handed to the main window, which does the real work.
// 0x00405140
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    return ((COwnersKitApp*)AfxGetApp())->m_sheet->OnCommunicate(event, argument);
}
