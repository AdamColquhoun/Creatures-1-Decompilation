// ---- Overview (plain English) ----
// The Hatchery's document. It stores nothing; it owns the OLE link to the game. Connect creates the
// game's "SFC.OLE" object and one macro holder in mode 0 (scripts run in the game world like any other
// script); SendMacro runs a CAOS script in that holder; SendQuit asks the game to close the Hatchery.
// Hatchery.exe (Creatures 1 applet) document (reconstruction). Class declaration: src/hatcherydoc.h.
// IMPLEMENT_DYNCREATE(CHatcheryDoc, CDocument), its (empty) message map, (empty) dispatch map and interface map written out
// (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x00405120 _GetBaseClass,
// 0x00405160 / 0x00405180 / 0x004051a0 _GetBaseMessageMap / _GetBaseDispatchMap / _GetBaseInterfaceMap (the static functions
// below), 0x00405130 / 0x00405140 the AFX_CLASSINIT initializer (static object 0x005d93ec), 0x00405260 scalar deleting
// destructor, 0x00405280 SfcDispatch's implicit destructor (inline ~COleDispatchDriver: ReleaseDispatch, reached through the
// jump 0x00405760), 0x00405680 / 0x00405690 the inline CDocument::IsModified / SetModifiedFlag copies of the vtable, the
// COleException / CException destructors of Connect's local exception (0x00405710 / 0x004055c0, scalar deleting 0x004056a0 /
// 0x00405610) and the EH funclets 0x00405112 (CreateObject: operator delete 0x00401810), 0x0040522e / 0x00405239 / 0x0040524e
// (constructor), 0x004052c1 / 0x00405322 / 0x00405337 (destructor), 0x0040542f / 0x00405441 (Connect), 0x00405607 /
// 0x0040566f / 0x004056ff / 0x00405757 (exception destructors).
#include <windows.h>
#include "hatcherydoc.h"

// RE_CLASS(CHatcheryDoc)
// RE_HOOK(CreateObject, 0x004050b0)
// RE_HOOK(GetRuntimeClass, 0x00405150)
// RE_HOOK(GetMessageMap, 0x00405170)
// RE_HOOK(GetDispatchMap, 0x00405190)
// RE_HOOK(GetInterfaceMap, 0x004051b0)
// RE_HOOK(CHatcheryDoc, 0x004051c0)
// RE_HOOK(~CHatcheryDoc, 0x004052d0)
// RE_HOOK(OnNewDocument, 0x00405340)
// RE_HOOK(Connect, 0x00405380)
// RE_HOOK(InitMacro, 0x00405450)
// RE_HOOK(Serialize, 0x004054d0)
// RE_HOOK(SendMacro, 0x004054e0)
// RE_HOOK(SendQuit, 0x00405580)

// MFC run-time type info: the base class of CHatcheryDoc is CDocument.
static CRuntimeClass* __stdcall CHatcheryDoc_GetBaseClass()  // 0x00405120
{
    return RUNTIME_CLASS(CDocument);
}

const CRuntimeClass CHatcheryDoc::classCHatcheryDoc = {
    "CHatcheryDoc", sizeof(CHatcheryDoc), 0xFFFF, &CHatcheryDoc::CreateObject, &CHatcheryDoc_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CHatcheryDoc(RUNTIME_CLASS(CHatcheryDoc));

// MFC message routing: unhandled messages go to CDocument's table.
static const AFX_MSGMAP* __stdcall CHatcheryDoc_GetBaseMessageMap()  // 0x00405160
{
    return &CDocument::messageMap;
}

// No messages of its own.
static const AFX_MSGMAP_ENTRY CHatcheryDoc_messageEntries[] = {{0, 0, 0, 0, 0, (AFX_PMSG)0}};  // 0x004086f8 (empty)
const AFX_MSGMAP CHatcheryDoc::messageMap = {&CHatcheryDoc_GetBaseMessageMap, CHatcheryDoc_messageEntries};

// MFC automation routing: the base dispatch table.
static const AFX_DISPMAP* __stdcall CHatcheryDoc_GetBaseDispatchMap()  // 0x00405180
{
    return &CCmdTarget::dispatchMap;
}

// No automation methods of its own (AppWizard left it empty).
static const AFX_DISPMAP_ENTRY CHatcheryDoc_dispatchEntries[] = {  // 0x00408720 (empty)
    {NULL, -1, NULL, 24 /* VT_VOID */, (AFX_PMSG)0, (AFX_PMSG)0, (size_t)-1, afxDispCustom}};
static UINT CHatcheryDoc_dispatchEntryCount = (UINT)-1;  // 0x0040a5b8
const AFX_DISPMAP CHatcheryDoc::dispatchMap = {&CHatcheryDoc_GetBaseDispatchMap, CHatcheryDoc_dispatchEntries,
                                               &CHatcheryDoc_dispatchEntryCount, NULL};

// The id of the document's (empty) automation interface.
const GUID IID_IHatchery = {0xbe01c582, 0x66b3, 0x11cf, {0x87, 0x56, 0x00, 0x20, 0xaf, 0x4b, 0x34, 0x41}};

// MFC COM routing: the base interface table.
static const AFX_INTERFACEMAP* __stdcall CHatcheryDoc_GetBaseInterfaceMap()  // 0x004051a0
{
    return &CCmdTarget::interfaceMap;
}

// The COM interface table: IHatchery answered by the dispatch part.
// 0x00408758: INTERFACE_PART(CHatcheryDoc, IID_IHatchery, Dispatch)
static const AFX_INTERFACEMAP_ENTRY CHatcheryDoc_interfaceEntries[] = {
    {&IID_IHatchery, offsetof(CHatcheryDoc, m_xDispatch)},
    {NULL, (size_t)-1}};
const AFX_INTERFACEMAP CHatcheryDoc::interfaceMap = {&CHatcheryDoc_GetBaseInterfaceMap, CHatcheryDoc_interfaceEntries};

// MFC factory: the document template creates the document through this.
// 0x004050b0
CObject* __stdcall CHatcheryDoc::CreateObject()
{
    return new CHatcheryDoc;
}

// Returns the class descriptor above.
// 0x00405150
CRuntimeClass* CHatcheryDoc::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CHatcheryDoc::classCHatcheryDoc;
}

// Returns the (empty) message table.
// 0x00405170
const AFX_MSGMAP* CHatcheryDoc::GetMessageMap() const
{
    return &CHatcheryDoc::messageMap;
}

// Returns the (empty) automation method table.
// 0x00405190
const AFX_DISPMAP* CHatcheryDoc::GetDispatchMap() const
{
    return &CHatcheryDoc::dispatchMap;
}

// Returns the COM interface table.
// 0x004051b0
const AFX_INTERFACEMAP* CHatcheryDoc::GetInterfaceMap() const
{
    return &CHatcheryDoc::interfaceMap;
}

// Constructor: turns on automation and keeps the program alive while the document exists; no link yet.
// 0x004051c0
CHatcheryDoc::CHatcheryDoc()
{
    EnableAutomation();
    AfxOleLockApp();
    m_macro = 0;
}

// Destructor: allows the program to exit again.
// 0x004052d0
CHatcheryDoc::~CHatcheryDoc()
{
    AfxOleUnlockApp();
}

// A new (empty) document. The view lookup's result is not used.
// 0x00405340
BOOL CHatcheryDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;

    POSITION pos = GetFirstViewPosition();
    GetNextView(pos);
    return TRUE;
}

// Connects to the game: creates the "SFC.OLE" automation object (starting or attaching to Creatures.exe)
// and a macro holder. On failure shows the COM error (or a generic message) and returns FALSE.
// 0x00405380
BOOL CHatcheryDoc::Connect(LPCSTR progId)
{
    m_unknown60 = FALSE;
    m_macro = 0;
    COleException e;
    if (!m_sfc.CreateDispatch(progId, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not communicate with application", MB_OK, 0);
        return FALSE;
    }
    if (!InitMacro())
        return FALSE;
    return TRUE;
}

// Replaces the macro holder: destroys the old one (if any) and asks the game for a new one in mode 0
// (scripts started in this holder run in the world). Keeps its handle (the holder's address in the game).
// 0x00405450
BOOL CHatcheryDoc::InitMacro()
{
    VARIANT mode;
    VARIANT macro;

    mode.vt = VT_I2;
    macro.vt = VT_I4;
    mode.iVal = 0;
    m_unknown60 = FALSE;
    if (m_macro != 0) {
        macro.lVal = m_macro;
        if (!m_sfc.DestroyMacro(&macro, &macro))
            return FALSE;
    }
    if (!m_sfc.CreateMacro(&mode, &macro))
        return FALSE;
    m_macro = macro.lVal;
    return TRUE;
}

// Documents are never saved or loaded.
// 0x004054d0
void CHatcheryDoc::Serialize(CArchive& ar)
{
}

// Runs a CAOS script in the game: the text is copied into an OLE string (8-bit bytes, as the game
// expects) and passed to ExecuteMacro, which loads it into the holder and starts it at once.
// 0x004054e0
BOOL CHatcheryDoc::SendMacro(LPCSTR script)
{
    if (m_macro == 0)
        return FALSE;

    BSTR text = SysAllocStringByteLen(script, strlen(script));
    if (text == NULL)
        return FALSE;

    VARIANT macro;
    VARIANT arg;
    macro.vt = VT_I4;
    macro.lVal = m_macro;
    arg.vt = VT_BSTR;
    arg.bstrVal = text;

    if (!m_sfc.ExecuteMacro(&macro, &arg))
    {
        SysFreeString(text);
        return FALSE;
    }

    SysFreeString(text);
    return TRUE;
}

// Asks the game to close the Hatchery: "inst,app: quit 0,endm" (APP: QUIT closes applet 0, the
// Hatchery's slot). The game then releases "Hatchery.OLE", and CToolOLE::OnFinalRelease closes the window.
// The same holder is reused; the egg script sent just before has already run in full, because an INST
// script started through ExecuteMacro runs to the end immediately.
// 0x00405580
void CHatcheryDoc::SendQuit()
{
    char macro[128];
    wsprintf(macro, "inst,app: quit %d,endm", 0);
    SendMacro(macro);
}
