// ---- Overview (plain English) ----
// CSfcOLE is the "SFC.OLE" automation object: the doorway through which the separate applet kit
// programs (Health Kit, Breeder's Kit, ...) send CAOS script to the running game. A kit asks COM for
// "SFC.OLE", which creates one CSfcOLE inside Creatures.exe. Through it the kit:
//   CreateMacro  - makes a "macro holder" (a private script runner) and gets back a handle to it;
//   LoadMacro    - gives the holder a CAOS script;
//   RequestMacro - runs it in the holder's mode, with a text buffer for the reply;
//   ExecuteMacro - LoadMacro + run without a reply buffer;
//   DestroyMacro - frees the holder.
// The "handle" is simply the holder's memory address, passed back and forth inside a VARIANT.
// Every CAOS script run this way acts on behalf of the currently selected creature.
//
// Creatures.exe (Creatures 1) OLE automation server (reconstruction). Class declaration: src/sfcole.h.
// IMPLEMENT_DYNCREATE(CSfcOLE, CCmdTarget), its (empty) message map, dispatch map, interface map and
// IMPLEMENT_OLECREATE(CSfcOLE, "SFC.OLE", ...) expanded (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed as
// source: 0x0042bff0 / 0x0042c000 the AFX_CLASSINIT initializer (static object below), 0x0042c080 / 0x0042c090 the
// dynamic initializer of the class factory (COleObjectFactory constructor), 0x0042c0b0 / 0x0042c0c0 its atexit
// destructor, 0x0042c170 scalar deleting destructor, EH funclets 0x0042bfd2, 0x0042c145, 0x0042c15a, 0x0042c219,
// 0x0042c22e, 0x0042c34f.
#include <windows.h>
#include "sfcole.h"

// RE_CLASS(CSfcOLE)
// RE_HOOK(CreateObject, 0x0042bf70)
// RE_HOOK(GetRuntimeClass, 0x0042c010)
// RE_HOOK(GetMessageMap, 0x0042c030)
// RE_HOOK(GetDispatchMap, 0x0042c050)
// RE_HOOK(GetInterfaceMap, 0x0042c070)
// RE_HOOK(CSfcOLE, 0x0042c0e0)
// RE_HOOK(~CSfcOLE, 0x0042c190)
// RE_HOOK(OnFinalRelease, 0x0042c240)
// RE_HOOK(AddMacro, 0x0042c250)
// RE_HOOK(RemoveMacro, 0x0042c270)
// RE_HOOK(CreateMacro, 0x0042c2b0)
// RE_HOOK(DestroyMacro, 0x0042c360)
// RE_HOOK(LoadMacro, 0x0042c370)
// RE_HOOK(RequestMacro, 0x0042c3a0)
// RE_HOOK(ExecuteMacro, 0x0042c3d0)

// MFC run-time class plumbing: CSfcOLE derives from CCmdTarget.
static CRuntimeClass* __stdcall CSfcOLE_GetBaseClass()  // 0x0042bfe0
{
    return RUNTIME_CLASS(CCmdTarget);
}

const CRuntimeClass CSfcOLE::classCSfcOLE = {
    "CSfcOLE", sizeof(CSfcOLE), 0xFFFF, &CSfcOLE::CreateObject, &CSfcOLE_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CSfcOLE(RUNTIME_CLASS(CSfcOLE));

static const AFX_MSGMAP* __stdcall CSfcOLE_GetBaseMessageMap()  // 0x0042c020
{
    return &CCmdTarget::messageMap;
}

static const AFX_MSGMAP_ENTRY CSfcOLE_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x00434480 (empty)
const AFX_MSGMAP CSfcOLE::messageMap = {&CSfcOLE_GetBaseMessageMap, CSfcOLE_messageEntries};

// MFC automation plumbing: the table below lists the five methods by name. Each takes two VARIANT
// pointers and returns a BOOL, as seen by the calling kit.
static const AFX_DISPMAP* __stdcall CSfcOLE_GetBaseDispatchMap()  // 0x0042c040
{
    return &CCmdTarget::dispatchMap;
}

#define SFC_DISP_FUNCTION(name, member, vtRet, params) \
    {name, -1, params, vtRet, (AFX_PMSG)(void (CSfcOLE::*)(void))&CSfcOLE::member, (AFX_PMSG)0, 0, afxDispCustom}

// 0x004344a8
static const AFX_DISPMAP_ENTRY CSfcOLE_dispatchEntries[] = {
    SFC_DISP_FUNCTION("RequestMacro", RequestMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("ExecuteMacro", ExecuteMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("CreateMacro", CreateMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("DestroyMacro", DestroyMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    SFC_DISP_FUNCTION("LoadMacro", LoadMacro, VT_BOOL, VTS_PVARIANT VTS_PVARIANT),
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CSfcOLE_dispatchEntryCount = (UINT)-1;  // 0x0043a458
const AFX_DISPMAP CSfcOLE::dispatchMap = {&CSfcOLE_GetBaseDispatchMap, CSfcOLE_dispatchEntries,
                                          &CSfcOLE_dispatchEntryCount, NULL};

// The interface id of the dispatch interface, and below the class id of the "SFC.OLE" factory.
const GUID IID_ISfcOLE = {0x77c733e0, 0x6797, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};

static const AFX_INTERFACEMAP* __stdcall CSfcOLE_GetBaseInterfaceMap()  // 0x0042c060
{
    return &CCmdTarget::interfaceMap;
}

// 0x00434580: INTERFACE_PART(CSfcOLE, IID_ISfcOLE, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CSfcOLE_interfaceEntries[] = {
    {&IID_ISfcOLE, offsetof(CSfcOLE, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CSfcOLE::interfaceMap = {&CSfcOLE_GetBaseInterfaceMap, CSfcOLE_interfaceEntries};

const GUID CSfcOLE::guid = {0x77c733e1, 0x6797, 0x11cf, {0xbb, 0xf2, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33}};
// The class factory: lets COM create a CSfcOLE when a kit asks for "SFC.OLE". FALSE = one object
// per request (not one shared instance).
COleObjectFactory CSfcOLE::factory(CSfcOLE::guid, RUNTIME_CLASS(CSfcOLE), FALSE, "SFC.OLE");  // 0x0043e828

// Factory used by MFC / COM to create a new CSfcOLE.
// 0x0042bf70
CObject* __stdcall CSfcOLE::CreateObject()
{
    CSfcOLE* p = new CSfcOLE;
    return p;
}

// Returns CSfcOLE's run-time class description.
// 0x0042c010
CRuntimeClass* CSfcOLE::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CSfcOLE::classCSfcOLE;
}

// Returns the (empty) message table.
// 0x0042c030
const AFX_MSGMAP* CSfcOLE::GetMessageMap() const
{
    return &CSfcOLE::messageMap;
}

// Returns the automation method table.
// 0x0042c050
const AFX_DISPMAP* CSfcOLE::GetDispatchMap() const
{
    return &CSfcOLE::dispatchMap;
}

// Returns the COM interface table (IDispatch only).
// 0x0042c070
const AFX_INTERFACEMAP* CSfcOLE::GetInterfaceMap() const
{
    return &CSfcOLE::interfaceMap;
}

// Constructor: turns on automation and keeps the game running while a kit holds this object.
// 0x0042c0e0
CSfcOLE::CSfcOLE()
{
    EnableAutomation();
    AfxOleLockApp();
}

// Destructor (the kit let go of the object): deletes every macro holder the kit left behind and
// releases the application lock.
// 0x0042c190
CSfcOLE::~CSfcOLE()
{
    POSITION pos = m_macros.GetHeadPosition();
    while (pos != NULL) {
        CMacroHolder* holder = (CMacroHolder*)m_macros.GetNext(pos);
        delete holder;
    }
    m_macros.RemoveAll();
    AfxOleUnlockApp();
}

// Called when the last COM reference goes; MFC's default then deletes the object.
// 0x0042c240
void CSfcOLE::OnFinalRelease()
{
    CCmdTarget::OnFinalRelease();
}

// Remembers a new holder in this object's list. Always succeeds.
// 0x0042c250
BOOL CSfcOLE::AddMacro(CMacroHolder* holder)
{
    m_macros.AddHead(holder);
    return TRUE;
}

// Forgets and deletes a holder, if it belongs to this object; FALSE if it is unknown.
// 0x0042c270
BOOL CSfcOLE::RemoveMacro(CMacroHolder* holder)
{
    POSITION pos = m_macros.Find(holder);
    if (pos == NULL)
        return FALSE;
    m_macros.RemoveAt(pos);
    delete holder;
    return TRUE;
}

// CreateMacro(mode, out handle): mode (a 16-bit integer) picks how the holder handles requests:
// 0 start the script running in the world, 1 run it at once and write its output into the reply
// buffer, 2 ask a creature's brain for a neuron description, 3 / 4 do nothing.
// 0x0042c2b0
BOOL CSfcOLE::CreateMacro(VARIANT* mode, VARIANT* macro)
{
    if (mode->vt == VT_I2) {
        // REVIEW-BUG R-GD-26: the mode is not range-checked. CMacroHolder::Handle uses it as an index
        // into its 5-entry handler table, so a mode outside 0..4 later calls through a garbage
        // pointer. Also, if the holder has no macro, it is neither stored nor deleted (a leak).
        CMacroHolder* holder = new CMacroHolder(mode->iVal);
        // (This test is what is left of the compiler's check that "new" did not fail; it does nothing.)
        if (holder == NULL) {
            holder = NULL;
        }
        if (holder != NULL && holder->m_macro != NULL) {
            if (AddMacro(holder)) {
                // The holder's address is handed out as the handle. Only the 4-byte value is set; the
                // VARIANT's type field is left as the caller sent it.
                macro->byref = holder;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// DestroyMacro(handle, unused): frees a holder. Safe: an unknown handle just returns FALSE.
// 0x0042c360
BOOL CSfcOLE::DestroyMacro(VARIANT* macro, VARIANT* unused)
{
    return RemoveMacro((CMacroHolder*)macro->byref);
}

// LoadMacro(handle, script): gives the holder a CAOS script.
// 0x0042c370
BOOL CSfcOLE::LoadMacro(VARIANT* macro, VARIANT* script)
{
    if (script->vt == VT_BSTR && script->bstrVal != NULL) {
        // REVIEW-BUG R-GD-27: the handle is trusted blindly (unlike DestroyMacro, it is not looked up
        // in m_macros). A stale handle from a destroyed holder, or a wrong number, makes the game use
        // freed or random memory. The same applies to RequestMacro and ExecuteMacro.
        // Note also that a BSTR is a wide (UTF-16) string but is read here as plain 8-bit text; this
        // only works because the kits pack 8-bit text into the BSTR.
        ((CMacroHolder*)macro->byref)->m_macro->SetScript((const char*)script->bstrVal);
        return TRUE;
    }
    return FALSE;
}

// RequestMacro(handle, request): runs the holder's script in its mode. The request VARIANT itself
// is passed on as the request record: at offset 8 a VARIANT holds its string pointer, which is
// exactly where MacroRequest keeps its reply buffer, so the reply is written into the kit's string.
// 0x0042c3a0
BOOL CSfcOLE::RequestMacro(VARIANT* macro, VARIANT* request)
{
    if (request->vt == VT_BSTR && request->bstrVal != NULL)
        return ((CMacroHolder*)macro->byref)->Handle((MacroRequest*)request);
    return FALSE;
}

// ExecuteMacro(handle, script): loads the script and runs it with no reply buffer.
// 0x0042c3d0
BOOL CSfcOLE::ExecuteMacro(VARIANT* macro, VARIANT* script)
{
    if (!LoadMacro(macro, script)) {
        return FALSE;
    }
    // REVIEW-BUG R-GD-28: the request is NULL here. For a holder in mode 1 (run with output) or 2
    // (ask the brain), the handler reads request->m_text through the NULL pointer and the game
    // crashes. ExecuteMacro is only safe with mode 0, 3 or 4 holders.
    return ((CMacroHolder*)macro->byref)->Handle(NULL);
}
