// ---- Overview (plain English) ----
// The DDE "macro holder": a small object that owns one Macro and runs the CAOS sent by a kit applet in one of
// five ways (see macroholder.h). Modes 3 and 4 are empty placeholders that accept the request and do nothing.
//
// Creatures.exe (Creatures 1) DDE macro holder (reconstruction). Class declaration: src/macroholder.h.
// Expanded from IMPLEMENT_DYNCREATE(CMacroHolder, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00406030 scalar deleting destructor, 0x00405f30 / 0x00405f40 the
// AFX_CLASSINIT initializer (static object below), EH funclets 0x00405f14 / 0x00406008 / 0x0040601c / 0x004060aa, the
// catch block 0x0040614e of Execute.
#include <windows.h>
#include "macroholder.h"
#include "creature.h"
#include "brain.h"

// RE_CLASS(CMacroHolder)
// RE_HOOK(CreateObject, 0x00405eb0)
// RE_HOOK(GetRuntimeClass, 0x00405f50)
// RE_HOOK(CMacroHolder, 0x00405f60)
// RE_HOOK(~CMacroHolder, 0x00406050)
// RE_HOOK(Handle, 0x004060c0)
// RE_HOOK(Run, 0x004060e0)
// RE_HOOK(Execute, 0x004060f0)
// RE_HOOK(AskBrain, 0x00406180)
// RE_HOOK(Ignore3, 0x004061c0)
// RE_HOOK(Ignore4, 0x004061d0)

// MFC run-time type plumbing (IMPLEMENT_DYNCREATE boilerplate).
static CRuntimeClass* __stdcall CMacroHolder_GetBaseClass()  // 0x00405f20
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CMacroHolder::classCMacroHolder = {
    "CMacroHolder", sizeof(CMacroHolder), 0xFFFF, &CMacroHolder::CreateObject, &CMacroHolder_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CMacroHolder(RUNTIME_CLASS(CMacroHolder));

// Factory used by MFC: a holder in mode 0 (run the script normally).
// 0x00405eb0
CObject* __stdcall CMacroHolder::CreateObject()
{
    return new CMacroHolder(0);
}

// Returns the MFC run-time type information for CMacroHolder.
// 0x00405f50
CRuntimeClass* CMacroHolder::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CMacroHolder::classCMacroHolder;
}

// Creates a holder in the given mode with its own idle macro and fills in the handler table.
// 0x00405f60
CMacroHolder::CMacroHolder(int mode)
{
    m_mode = mode;
    Macro* macro = new Macro(FALSE);
    m_handlers[0] = &CMacroHolder::Run;
    m_handlers[1] = &CMacroHolder::Execute;
    m_handlers[2] = &CMacroHolder::AskBrain;
    m_handlers[3] = &CMacroHolder::Ignore3;
    m_macro = macro;
    m_handlers[4] = &CMacroHolder::Ignore4;
}

// Destroys the holder's macro.
// 0x00406050
CMacroHolder::~CMacroHolder()
{
    if (m_macro != NULL) {
        m_macro->Kill();
    }
}

// Handles one request: the script runs as owned by the selected creature, through the mode's handler.
// 0x004060c0
BOOL CMacroHolder::Handle(MacroRequest* request)
{
    m_macro->m_owner = g_pointer;
    return (this->*m_handlers[m_mode])(request);
}

// Mode 0: starts the macro as an ordinary running script (it continues over the next ticks).
// 0x004060e0
BOOL CMacroHolder::Run(MacroRequest* request)
{
    m_macro->Start();
    return TRUE;
}

// Mode 1: runs the whole script at once and writes its DDE reply text into the request's buffer.
// 0x004060f0
BOOL CMacroHolder::Execute(MacroRequest* request)
{
    // m_macro: this+0x08; request->m_text: request+0x08
    if (m_macro == NULL) {
        return FALSE;
    }
    try {
        // Macro::ExecuteToBuffer (0x00416d40), result unused
        m_macro->ExecuteToBuffer(request->m_text);
    } catch (...) {
        // catch funclet at 0x0040614e: Ordinal_1061 (AfxMessageBox), then return FALSE
        AfxMessageBox("An exception was encountered during a DDE (OnMacro) command.\n You are advised to exit Creatures now and restart it.\n", 0x30, 0);
        return FALSE;
    }
    return TRUE;
}

// Mode 2: asks the brain of TARG (assumed to be a creature) for a description of neurons, using VAR0 and VAR1
// as the parameters, into the request's buffer.
// 0x00406180
BOOL CMacroHolder::AskBrain(MacroRequest* request)
{
    if (m_macro == NULL) {
        return FALSE;
    }
    // REVIEW-QUIRK R-GC-37: TARG is not checked to be a creature (or not NULL), and Query's int result is
    // compared with NULL, i.e. "returned something non-zero".
    return ((Creature*)m_macro->m_targ)->m_brain->Query(request->m_text, m_macro->m_vars[0], m_macro->m_vars[1]) != NULL;
}

// Mode 3: does nothing.
// 0x004061c0
BOOL CMacroHolder::Ignore3(MacroRequest* request)
{
    return TRUE;
}

// Mode 4: does nothing.
// 0x004061d0
BOOL CMacroHolder::Ignore4(MacroRequest* request)
{
    return TRUE;
}
