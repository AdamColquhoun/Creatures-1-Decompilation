// ---- Overview (plain English) ----
// Implementation of "Sex.OLE", the OLE object through which Creatures.exe notifies Breeder's Kit of
// game events. Most of this file is MFC table boilerplate (runtime class, dispatch map listing the one
// method "Communicate", interface map, class factory with the two GUIDs). The real work is in
// Communicate (forward to the main window) and OnFinalRelease (game disconnected: close the kit).
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") OLE automation server "Sex.OLE" (reconstruction; tick 1-2 scaffold (queue 1),
// ported from applets/funeralkit src/toolole.cpp, re-keyed by hand from archive/logs/pair-toolole.log; the same source as Funeral Kit's,
// Injector's, Score Kit's and Hatchery's CToolOLE; ProgID and GUIDs are Breeder's Kit's; the reference bodies are refs/toolole/ref.cpp).
// Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "Sex.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x0040a9a0 _GetBaseClass, 0x0040a9e0 / 0x0040aa00 / 0x0040aa20 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x0040a9b0 / 0x0040a9c0 the AFX_CLASSINIT initializer (static object
// 0x004128b4), 0x0040aa40 / 0x0040aa50 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x00412868), 0x0040aa70 / 0x0040aa80 its atexit registration and destructor (guard bit 0x00412860),
// 0x0040ab10 scalar deleting destructor, EH funclets 0x0040a992 (CreateObject: operator delete 0x00402250) / 0x0040ab01 /
// 0x0040ab83 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "breederskitapp.h"
#include "propsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x0040a930)
// RE_HOOK(GetRuntimeClass, 0x0040a9d0)
// RE_HOOK(GetMessageMap, 0x0040a9f0)
// RE_HOOK(GetDispatchMap, 0x0040aa10)
// RE_HOOK(GetInterfaceMap, 0x0040aa30)
// RE_HOOK(CToolOLE, 0x0040aaa0)
// RE_HOOK(~CToolOLE, 0x0040ab30)
// RE_HOOK(OnFinalRelease, 0x0040ab90)
// RE_HOOK(Communicate, 0x0040abc0)

// Runtime-type plumbing: CToolOLE's parent class is CCmdTarget.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x0040a9a0
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x0040a9e0
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x0040fd40 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x0040aa00
{
    return &CCmdTarget::dispatchMap;
}

// 0x0040fd68: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
// The automation method table: one method, "Communicate", taking two VARIANT pointers, returning BOOL.
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x00412628
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

// The interface ID the game asks for, and below it the class ID registered for "Sex.OLE".
const GUID IID_IToolOLE = {0xb4a467e0, 0xaf33, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040fda8

static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x0040aa20
{
    return &CCmdTarget::interfaceMap;
}

// 0x0040fdc0: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

const GUID CToolOLE::guid = {0xb4a467e1, 0xaf33, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040fdd0
// The class factory: lets COM create a CToolOLE when the game asks for "Sex.OLE". FALSE = one exe
// instance can serve several objects.
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "Sex.OLE");  // 0x00412868

// Builds a new CToolOLE (called by the class factory).
// 0x0040a930
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// MFC boilerplate: this object's runtime class record.
// 0x0040a9d0
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// MFC boilerplate: the (empty) Windows message table.
// 0x0040a9f0
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// MFC boilerplate: the automation method table.
// 0x0040aa10
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// MFC boilerplate: the COM interface table.
// 0x0040aa30
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Constructor: turns on automation and adds a lock so the program will not exit while the game holds us.
// 0x0040aaa0
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: releases that lock.
// 0x0040ab30
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// Called when the game releases its last reference to us (the player closed the kit from the game,
// or the game quit): posts WM_CLOSE to the main window so the kit shuts down.
// 0x0040ab90
void CToolOLE::OnFinalRelease()
{
    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    if (wnd != NULL)
        PostMessage(wnd->m_hWnd, WM_CLOSE, 0, 0);
    CCmdTarget::OnFinalRelease();
}

// The game's notification entry point: hands the event code and argument to the main window.
// 0x0040abc0
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    // REVIEW-BUG R-BRK-02: m_sheet is not tested. If the game calls Communicate before InitInstance has
    // created the sheet, or after ExitInstance deleted it (m_sheet is left dangling), this calls through a
    // NULL or freed pointer and crashes the kit.
    return ((CBreedersKitApp*)AfxGetApp())->m_sheet->OnCommunicate(event, argument);
}
