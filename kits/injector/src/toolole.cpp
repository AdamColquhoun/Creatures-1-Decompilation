// ---- Overview (plain English) ----
// The kit's own OLE automation object, "ObjectInjector.OLE". When the player clicks the Injector
// button, Creatures.exe asks Windows for this object (which starts Injector.exe if needed) and keeps
// it for as long as the kit is open. The game calls its single method, Communicate, to send short
// event notifications (see CPropSheet::OnCommunicate), and releases it to close the kit. Messages in
// the other direction (kit to game) go through SfcDispatch instead.
// Injector.exe (Creatures 1 applet "Object Injector") OLE automation server "ObjectInjector.OLE" (reconstruction; the same source
// as Score Kit's and Hatchery's CToolOLE, ported from applets/scorekit src/toolole.cpp, re-keyed; ProgID and GUIDs are Injector's).
// Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "ObjectInjector.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x00408110 _GetBaseClass, 0x00408150 / 0x00408170 / 0x00408190 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x00408120 / 0x00408130 the AFX_CLASSINIT initializer (static object
// 0x0040e80c), 0x004081b0 / 0x004081c0 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x0040e7c0), 0x004081e0 / 0x004081f0 its atexit registration and destructor (guard bit 0x0040e7b8),
// 0x00408280 scalar deleting destructor, EH funclets 0x00408102 (CreateObject: operator delete 0x00401360) / 0x00408271 /
// 0x004082f3 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "injectorapp.h"
#include "propsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x004080a0)
// RE_HOOK(GetRuntimeClass, 0x00408140)
// RE_HOOK(GetMessageMap, 0x00408160)
// RE_HOOK(GetDispatchMap, 0x00408180)
// RE_HOOK(GetInterfaceMap, 0x004081a0)
// RE_HOOK(CToolOLE, 0x00408210)
// RE_HOOK(~CToolOLE, 0x004082a0)
// RE_HOOK(OnFinalRelease, 0x00408300)
// RE_HOOK(Communicate, 0x00408330)

// MFC plumbing: the base class (CCmdTarget), run-time class record, empty message map, the dispatch
// map listing the one method, the interface map, and the class factory that registers the ProgID.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x00408110
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x00408150
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x0040b998 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x00408170
{
    return &CCmdTarget::dispatchMap;
}

// 0x0040b9c0: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x0040e538
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

const GUID IID_IToolOLE = {0xad841020, 0x2cf4, 0x11d0, {0xab, 0x39, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040ba00

static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x00408190
{
    return &CCmdTarget::interfaceMap;
}

// 0x0040ba18: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

const GUID CToolOLE::guid = {0xb07c9809, 0x2ce6, 0x11d0, {0xab, 0x39, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};  // 0x0040ba28
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "ObjectInjector.OLE");  // 0x0040e7c0

// Factory function: MFC / OLE call it to create a new CToolOLE.
// 0x004080a0
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// MFC run-time type information: says "I am a CToolOLE".
// 0x00408140
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// Returns the (empty) message table.
// 0x00408160
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// Returns the automation method table (just "Communicate").
// 0x00408180
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// Returns the COM interface table (IDispatch only).
// 0x004081a0
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Constructor: turns on OLE automation and keeps the program alive while the game holds the object.
// 0x00408210
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: lets the program exit again.
// 0x004082a0
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// The game let go of the kit (it closed it): ask the main window to close.
// 0x00408300
void CToolOLE::OnFinalRelease()
{
    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    if (wnd != NULL)
        PostMessage(wnd->m_hWnd, WM_CLOSE, 0, 0);
    CCmdTarget::OnFinalRelease();
}

// The game's event call: passed straight to the main window (CPropSheet::OnCommunicate).
// 0x00408330
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    // m_sheet is not tested for NULL; safe in practice because OLE calls are only served from the message
    // loop, which starts after InitInstance has created the sheet (or the program has already quit).
    return ((CInjectorApp*)AfxGetApp())->m_sheet->OnCommunicate(event, argument);
}
