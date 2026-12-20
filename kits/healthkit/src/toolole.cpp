// ---- Overview (plain English) ----
// The "Health.OLE" automation object written out by hand (what MFC's DECLARE / IMPLEMENT macros would
// produce): its class record, its (empty) message map, a dispatch map with one method "Communicate",
// its interface map and the class factory that lets OLE create it by name. Creating the object keeps
// the program alive (AfxOleLockApp); when the game lets go of it, the main window is told to close.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") OLE automation server "Health.OLE" (reconstruction; queue groups 1-2 scaffold
// (queue 1), ported from applets/ownerskit src/toolole.cpp (read-only; its ticks 1-2 scaffold archive/refinstall-g1/src-scaffold/toolole.cpp
// there), re-keyed from this exe's bytes (archive/logs/verify-ported-g1.log); the same source as Owner's Kit's, Breeder's Kit's,
// Funeral Kit's, Injector's, Score Kit's and Hatchery's CToolOLE; ProgID and GUIDs are Health Kit's).
// Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "Health.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x00408980 _GetBaseClass, 0x004089c0 / 0x004089e0 / 0x00408a00 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x00408990 / 0x004089a0 the AFX_CLASSINIT initializer (static object
// 0x0041697c), 0x00408a20 / 0x00408a30 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x00416930), 0x00408a50 / 0x00408a60 its atexit registration and destructor (guard bit 0x00416928),
// 0x00408af0 scalar deleting destructor, EH funclets 0x00408972 (CreateObject: operator delete 0x004013b0) / 0x00408ae1 /
// 0x00408b63 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "healthkitapp.h"
#include "propsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x00408910)
// RE_HOOK(GetRuntimeClass, 0x004089b0)
// RE_HOOK(GetMessageMap, 0x004089d0)
// RE_HOOK(GetDispatchMap, 0x004089f0)
// RE_HOOK(GetInterfaceMap, 0x00408a10)
// RE_HOOK(CToolOLE, 0x00408a80)
// RE_HOOK(~CToolOLE, 0x00408b10)
// RE_HOOK(OnFinalRelease, 0x00408b70)
// RE_HOOK(Communicate, 0x00408ba0)

// MFC plumbing: the run-time type record and the base-class tables below are what the MFC macros
// DECLARE_DYNCREATE / BEGIN_MESSAGE_MAP / BEGIN_DISPATCH_MAP / BEGIN_INTERFACE_MAP would generate.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x00408980
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x004089c0
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x00412bc8 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x004089e0
{
    return &CCmdTarget::dispatchMap;
}

// The dispatch map: the only method OLE clients can call is "Communicate" (dispatch id 1), which takes
// two VARIANT pointers (the event code and an argument) and returns a BOOL.
// 0x00412bf0: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x00416470
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

const GUID IID_IToolOLE = {0x7ccffec0, 0xa43d, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x00412c30

static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x00408a00
{
    return &CCmdTarget::interfaceMap;
}

// 0x00412c48: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

// The class factory: registers "Health.OLE" with this class id so that the game's CreateDispatch
// ("Health.OLE") can create a CToolOLE (starting HealthKit.exe with /Automation if needed).
const GUID CToolOLE::guid = {0x7ccffec1, 0xa43d, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x00412c58
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "Health.OLE");  // 0x00416930

// MFC plumbing: makes a new object for the class factory.
// 0x00408910
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// MFC plumbing: run-time type information.
// 0x004089b0
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// MFC plumbing: this class's (empty) message table.
// 0x004089d0
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// MFC plumbing: this class's OLE method table.
// 0x004089f0
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// MFC plumbing: this class's COM interface table.
// 0x00408a10
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Constructor: switches OLE automation on and keeps the program running while the game holds the object.
// 0x00408a80
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: lets the program end again once no OLE object is alive.
// 0x00408b10
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// Called when the game releases its last reference (the game closed the kit or quit): asks the main
// window to close, which ends the program.
// 0x00408b70
void CToolOLE::OnFinalRelease()
{
    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    if (wnd != NULL)
    {
        ::PostMessage(wnd->m_hWnd, WM_CLOSE, 0, 0);
    }
    CCmdTarget::OnFinalRelease();
}

// The one OLE method: the game's event notification. Hands it to the main window, whose answer
// (TRUE / FALSE) goes back to the game. There is no NULL test of m_sheet: an event arriving before the
// main window exists (or after ExitInstance deleted it) would crash. In practice OLE delivers the
// game's calls through the kit's message loop, which only starts after InitInstance built the window.
// 0x00408ba0
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    return ((CHealthKitApp*)AfxGetApp())->m_sheet->OnCommunicate(event, argument);
}
