// ---- Overview (plain English) ----
// "Score.OLE", the object the game creates to start and talk to Score Kit. Creating it keeps the kit
// running (AfxOleLockApp); when the game lets go of it, the kit's window is closed. The game's events
// (score changed, pause, close, ...) arrive through its one method, Communicate, and go to the main
// window's OnCommunicate.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) OLE automation server "Score.OLE" (reconstruction; Score Kit's copy of
// Hatchery's CToolOLE). Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "Score.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x00401560 _GetBaseClass, 0x004015a0 / 0x004015c0 / 0x004015e0 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x00401570 / 0x00401580 the AFX_CLASSINIT initializer (static object
// 0x0040c644), 0x00401600 / 0x00401610 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x0040c5f8), 0x00401630 / 0x00401640 its atexit registration and destructor (guard bit 0x0040c5f0),
// 0x004016d0 scalar deleting destructor, EH funclets 0x00401552 (CreateObject: operator delete 0x00401320) / 0x004016c1 /
// 0x00401743 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "scorekitapp.h"
#include "propsheet.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x004014f0)
// RE_HOOK(GetRuntimeClass, 0x00401590)
// RE_HOOK(GetMessageMap, 0x004015b0)
// RE_HOOK(GetDispatchMap, 0x004015d0)
// RE_HOOK(GetInterfaceMap, 0x004015f0)
// RE_HOOK(CToolOLE, 0x00401660)
// RE_HOOK(~CToolOLE, 0x004016f0)
// RE_HOOK(OnFinalRelease, 0x00401750)
// RE_HOOK(Communicate, 0x00401780)

// MFC run-time type info: the base class of CToolOLE is CCmdTarget.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x00401560
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

// MFC message routing (no window messages of its own).
static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x004015a0
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x0040a068 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

// MFC automation routing: the base dispatch table.
static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x004015c0
{
    return &CCmdTarget::dispatchMap;
}

// The automation method table: one method, "Communicate".
// 0x0040a090: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x0040c0a8
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

// The id of the interface the game calls through.
const GUID IID_IToolOLE = {0x3dc4bda0, 0xb95b, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};

// MFC COM routing: the base interface table.
static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x004015e0
{
    return &CCmdTarget::interfaceMap;
}

// The COM interface table: IToolOLE answered by the dispatch part.
// 0x0040a0e8: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

// The class id and the factory that lets COM create a CToolOLE when the game asks for "Score.OLE".
// FALSE = a new object per request.
const GUID CToolOLE::guid = {0x3dc4bda1, 0xb95b, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "Score.OLE");  // 0x0040c5f8

// Factory used by MFC / COM.
// 0x004014f0
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// Returns the class descriptor above.
// 0x00401590
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// Returns the (empty) message table.
// 0x004015b0
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// Returns the automation method table.
// 0x004015d0
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// Returns the COM interface table.
// 0x004015f0
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Constructor: turns on automation and keeps the program alive while the game holds the object.
// 0x00401660
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: allows the program to exit again.
// 0x004016f0
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// The game released the object (it closed the kit, or quit): close the main window too.
// 0x00401750
void CToolOLE::OnFinalRelease()
{
    CWnd* wnd = AfxGetApp()->m_pMainWnd;
    if (wnd != NULL)
        PostMessage(wnd->m_hWnd, WM_CLOSE, 0, 0);
    CCmdTarget::OnFinalRelease();
}

// The game's applet event: forwarded to the main window, whose answer goes back to the game.
// REVIEW-QUIRK R-SCO-21: m_sheet is used without a NULL check. It is set before the window is created,
// so this only matters for an event arriving before InitInstance finishes or after ExitInstance; but
// an event arriving after OpenLink failed (no score tab) still reaches CScorePage::Refresh, which then
// works on a page that was never created (the sprite and picture code mostly stops on NULL pointers).
// 0x00401780
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    return ((CScoreKitApp*)AfxGetApp())->m_sheet->OnCommunicate(event, argument);
}
