// ---- Overview (plain English) ----
// The kit's own OLE automation object, "OVERVIEW.OLE". When the player presses the Observation
// button, Creatures.exe asks Windows for this object (which starts observation.exe if needed) and
// keeps it for as long as the kit is open. The game calls its one method, Communicate, with short
// event codes (see COverviewSheet::OnCommunicate), and releases it to close the kit. Messages in the
// other direction (kit to game) go through SfcDispatch instead.
// observation.exe (Creatures 1 applet "Observation Kit") OLE automation server "OVERVIEW.OLE" (reconstruction; tick 1-3 scaffold (queue
// 3), ported from applets/funeralkit src/toolole.cpp; the same source as Funeral Kit's, Injector's, Score Kit's and Hatchery's CToolOLE
// except OnFinalRelease (base call only) and Communicate (through the app's out-of-line GetSheet); ProgID and GUIDs are Observation's;
// the reference bodies are refs/toolole/ref.cpp). Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "OVERVIEW.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x00401840 _GetBaseClass, 0x00401980 / 0x004019a0 / 0x004019c0 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x00401850 / 0x00401860 the AFX_CLASSINIT initializer (static object
// 0x0040a414), 0x004019e0 / 0x004019f0 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x0040a3c8), 0x00401a10 / 0x00401a20 its atexit registration and destructor (guard bit 0x0040a3c0),
// 0x004018f0 scalar deleting destructor, EH funclets 0x00401832 (CreateObject: operator delete 0x00401750) / 0x004018e1 /
// 0x00401963 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "observationapp.h"
#include "overviewsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x004017d0)
// RE_HOOK(GetRuntimeClass, 0x00401870)
// RE_HOOK(CToolOLE, 0x00401880)
// RE_HOOK(~CToolOLE, 0x00401910)
// RE_HOOK(OnFinalRelease, 0x00401970)
// RE_HOOK(GetMessageMap, 0x00401990)
// RE_HOOK(GetDispatchMap, 0x004019b0)
// RE_HOOK(GetInterfaceMap, 0x004019d0)
// RE_HOOK(Communicate, 0x00401a40)

// MFC plumbing: the base class (CCmdTarget), run-time class record, empty message map, the dispatch
// map listing the one method, the interface map, and the class factory that registers the ProgID.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x00401840
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x00401980
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x004082a0 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x004019a0
{
    return &CCmdTarget::dispatchMap;
}

// 0x004082c8: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x0040a0a0
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

const GUID IID_IToolOLE = {0x82720ce0, 0xc6e4, 0x11d0, {0xa8, 0xbb, 0x00, 0xa0, 0xc9, 0x00, 0x8a, 0x48}};  // 0x00408308

static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x004019c0
{
    return &CCmdTarget::interfaceMap;
}

// 0x00408320: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

const GUID CToolOLE::guid = {0x82720ce1, 0xc6e4, 0x11d0, {0xa8, 0xbb, 0x00, 0xa0, 0xc9, 0x00, 0x8a, 0x48}};  // 0x00408330
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "OVERVIEW.OLE");  // 0x0040a3c8

// Factory function: MFC / OLE call it to create a new CToolOLE.
// 0x004017d0
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// MFC run-time type information: says "I am a CToolOLE".
// 0x00401870
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// Constructor: turns on OLE automation and keeps the program alive while the game holds the object.
// 0x00401880
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: lets the program exit again. When this was the last object, MFC destroys the main
// window (if it is enabled) and the program ends.
// 0x00401910
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// The game let go of the object. Unlike the sibling kits, no WM_CLOSE is posted: closing relies on
// MFC destroying the main window when the last object goes (see R-OBS-06 for when that fails).
// 0x00401970
void CToolOLE::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// Returns the (empty) message table.
// 0x00401990
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// Returns the automation method table (just "Communicate").
// 0x004019b0
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// Returns the COM interface table (IDispatch only).
// 0x004019d0
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// The game's event call: passed straight to the main window (COverviewSheet::OnCommunicate).
// 0x00401a40
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    CObservationApp* app = (CObservationApp*)AfxGetApp();
    // GetSheet() is not tested for NULL; safe in practice because OLE calls are only served from a
    // message loop, which runs after InitInstance has created the sheet.
    return app->GetSheet()->OnCommunicate(event, argument);
}
