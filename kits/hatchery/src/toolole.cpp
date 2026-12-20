// ---- Overview (plain English) ----
// "Hatchery.OLE", the object the game creates to start the Hatchery. While the game holds it, the program
// stays alive. The game's events (Communicate) are all ignored. When the game lets go of it (it closed
// the Hatchery, or quit), the main window is told to close, this time without asking the game again.
// Hatchery.exe (Creatures 1 applet) OLE automation server "Hatchery.OLE" (reconstruction). Class declaration: src/toolole.h.
// IMPLEMENT_DYNCREATE(CToolOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CToolOLE, "Hatchery.OLE", ...) written out (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed
// as source: 0x004018d0 _GetBaseClass, 0x00401910 / 0x00401930 / 0x00401950 _GetBaseMessageMap / _GetBaseDispatchMap /
// _GetBaseInterfaceMap (the static functions below), 0x004018e0 / 0x004018f0 the AFX_CLASSINIT initializer (static object
// 0x0040a894), 0x00401970 / 0x00401980 the dynamic initializer of the class factory (COleObjectFactory constructor,
// object 0x0040a848), 0x004019a0 / 0x004019b0 its atexit registration and destructor (guard bit 0x0040a840),
// 0x00401a40 scalar deleting destructor, EH funclets 0x004018c2 (CreateObject: operator delete 0x00401810) / 0x00401a31 /
// 0x00401ab3 (~CCmdTarget).
#include <windows.h>
#include "toolole.h"
#include "mainframe.h"

// RE_CLASS(CToolOLE)
// RE_HOOK(CreateObject, 0x00401860)
// RE_HOOK(GetRuntimeClass, 0x00401900)
// RE_HOOK(GetMessageMap, 0x00401920)
// RE_HOOK(GetDispatchMap, 0x00401940)
// RE_HOOK(GetInterfaceMap, 0x00401960)
// RE_HOOK(CToolOLE, 0x004019d0)
// RE_HOOK(~CToolOLE, 0x00401a60)
// RE_HOOK(OnFinalRelease, 0x00401ac0)
// RE_HOOK(Communicate, 0x00401b00)

// MFC run-time type info: the base class of CToolOLE is CCmdTarget.
static CRuntimeClass* __stdcall CToolOLE_GetBaseClass()  // 0x004018d0
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CToolOLE::classCToolOLE = {
    "CToolOLE", sizeof(CToolOLE), 0xFFFF, &CToolOLE::CreateObject, &CToolOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CToolOLE(RUNTIME_CLASS(CToolOLE));

// MFC message routing (no window messages of its own).
static const AFX_MSGMAP* __stdcall CToolOLE_GetBaseMessageMap()  // 0x00401910
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CToolOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x00408218 (empty)
const AFX_MSGMAP CToolOLE::messageMap = {&CToolOLE_GetBaseMessageMap, CToolOLE_messageEntries};

// MFC automation routing: the base dispatch table.
static const AFX_DISPMAP* __stdcall CToolOLE_GetBaseDispatchMap()  // 0x00401930
{
    return &CCmdTarget::dispatchMap;
}

// The automation method table: one method, "Communicate".
// 0x00408240: DISP_FUNCTION(CToolOLE, "Communicate", Communicate, VT_BOOL, VTS_PVARIANT VTS_PVARIANT)
static const AFX_DISPMAP_ENTRY CToolOLE_dispatchEntries[] = {
    {"Communicate", -1, VTS_PVARIANT VTS_PVARIANT, VT_BOOL, (AFX_PMSG)(void (CToolOLE::*)(void))&CToolOLE::Communicate,
     (AFX_PMSG)0, 0, afxDispCustom},
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CToolOLE_dispatchEntryCount = (UINT)-1;  // 0x0040a170
const AFX_DISPMAP CToolOLE::dispatchMap = {&CToolOLE_GetBaseDispatchMap, CToolOLE_dispatchEntries,
                                           &CToolOLE_dispatchEntryCount, NULL};

// The id of the interface the game calls through.
const GUID IID_IToolOLE = {0xf10d5ca0, 0xa8b7, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};

// MFC COM routing: the base interface table.
static const AFX_INTERFACEMAP* __stdcall CToolOLE_GetBaseInterfaceMap()  // 0x00401950
{
    return &CCmdTarget::interfaceMap;
}

// The COM interface table: IToolOLE answered by the dispatch part.
// 0x00408298: INTERFACE_PART(CToolOLE, IID_IToolOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CToolOLE_interfaceEntries[] = {
    {&IID_IToolOLE, offsetof(CToolOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CToolOLE::interfaceMap = {&CToolOLE_GetBaseInterfaceMap, CToolOLE_interfaceEntries};

// The class id and the factory that lets COM create a CToolOLE when the game asks for "Hatchery.OLE".
const GUID CToolOLE::guid = {0xf10d5ca1, 0xa8b7, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};
COleObjectFactory CToolOLE::factory(CToolOLE::guid, RUNTIME_CLASS(CToolOLE), FALSE, "Hatchery.OLE");  // 0x0040a848

// Factory used by MFC / COM.
// 0x00401860
CObject* __stdcall CToolOLE::CreateObject()
{
    return new CToolOLE;
}

// Returns the class descriptor above.
// 0x00401900
CRuntimeClass* CToolOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CToolOLE::classCToolOLE;
}

// Returns the (empty) message table.
// 0x00401920
const AFX_MSGMAP* CToolOLE::GetMessageMap() const
{
    return &CToolOLE::messageMap;
}

// Returns the automation method table.
// 0x00401940
const AFX_DISPMAP* CToolOLE::GetDispatchMap() const
{
    return &CToolOLE::dispatchMap;
}

// Returns the COM interface table.
// 0x00401960
const AFX_INTERFACEMAP* CToolOLE::GetInterfaceMap() const
{
    return &CToolOLE::interfaceMap;
}

// Constructor: turns on automation and keeps the program alive while the game holds the object.
// 0x004019d0
CToolOLE::CToolOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor: allows the program to exit again.
// 0x00401a60
CToolOLE::~CToolOLE()
{
    AfxOleUnlockApp();
}

// The game released the object: post WM_CLOSE to the main window and clear its "ask the game first" flag,
// so the close really happens (the message is handled later, after the flag is cleared).
// 0x00401ac0
void CToolOLE::OnFinalRelease()
{
    // Ordinal_1035 = AfxGetModuleState(); +0x04 = m_pCurrentWinApp; +0x20 = CWinThread::m_pMainWnd
    CMainFrame* frame = (CMainFrame*)AfxGetModuleState()->m_pCurrentWinApp->m_pMainWnd;
    if (frame != NULL) {
        PostMessage(frame->m_hWnd, WM_CLOSE, 0, 0);
    }
    // Faithful to the original: this store is outside the null check, so it
    // dereferences frame even when it is NULL (possible null dereference).
    frame->m_notifyGameOnClose = FALSE;
    // Ordinal_4096
    CCmdTarget::OnFinalRelease();
}

// The game's applet events: the Hatchery does not need any of them, so it just answers TRUE.
// 0x00401b00
BOOL CToolOLE::Communicate(VARIANT* event, VARIANT* argument)
{
    return TRUE;
}
