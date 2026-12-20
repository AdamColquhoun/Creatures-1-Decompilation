// ---- Overview (plain English) ----
// CMacroHolder wraps a Macro used to answer requests from the kit applets (separate programs that talk to the
// game over DDE). Each holder is created in one of five modes that pick how a request is handled: start the
// script normally, run it at once and return its text reply, ask the selected creature's brain a question,
// or ignore the request.
//
// Creatures.exe (Creatures 1) DDE macro holder (reconstruction): runs CAOS for a DDE (OnMacro) request through one
// of five handlers chosen at construction. Members are in src/macroholder.cpp; the DECLARE_DYNCREATE members are
// written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "macro.h"

#pragma pack(push, 1)
// MacroRequest: what the handlers receive; only the text / reply buffer pointer is known.
struct MacroRequest {      // a DDE OnMacro request (placeholder: only what the handlers use)
    BYTE m_unknown00[8];
    char* m_text;          // +0x08 the macro output buffer / the brain request text
};

// CMacroHolder: one Macro plus a table of handler functions; m_mode picks the one used by Handle().
class CMacroHolder : public CObject {  // 0x24 bytes, vtable 0x00432b00, CRuntimeClass 0x00438d08 (schema 0xffff)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00405eb0
    static const CRuntimeClass classCMacroHolder;    // 0x00438d08 (its _GetBaseClass, 0x00405f20, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00405f50

    typedef BOOL (CMacroHolder::*Handler)(MacroRequest* request);
    DWORD m_unknown04;     // +0x04 not touched by any CMacroHolder member
    // The macro that runs the request's script (deleted through Kill() in the destructor).
    Macro* m_macro;        // +0x08
    int m_mode;            // +0x0c index into m_handlers
    Handler m_handlers[5]; // +0x10

    CMacroHolder(int mode);                       // 0x00405f60
    virtual ~CMacroHolder();                      // 0x00406050 (scalar deleting destructor 0x00406030, vtable +0x04)
    BOOL Handle(MacroRequest* request);           // 0x004060c0
    BOOL Run(MacroRequest* request);              // 0x004060e0 handler 0
    BOOL Execute(MacroRequest* request);          // 0x004060f0 handler 1
    BOOL AskBrain(MacroRequest* request);         // 0x00406180 handler 2
    BOOL Ignore3(MacroRequest* request);          // 0x004061c0 handler 3
    BOOL Ignore4(MacroRequest* request);          // 0x004061d0 handler 4
};
#pragma pack(pop)
#ifdef _MSC_VER  // MSVC: a pointer to a member of a single-inheritance class is 4 bytes (GCC / clang: 8 or 16)
VALIDATE_SIZE(CMacroHolder, 0x24);
#endif
VALIDATE_OFFSET(CMacroHolder, m_handlers, 0x10);
