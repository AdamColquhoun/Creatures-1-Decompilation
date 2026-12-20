// ---- Overview (plain English) ----
// Declares Macro, one running CAOS script (the game's object scripting language), and ScriptEntry, one entry
// of the global script dictionary. Every object's behaviour (what happens when it is clicked, hit, picked up,
// or its timer fires) is a CAOS script stored in g_scripts; when the event happens, a Macro is started to run
// it a little each game tick. See macro.cpp for the interpreter itself.
//
// Creatures.exe (Creatures 1) CAOS macro (reconstruction): one running script with its program counter, stack,
// variables and object registers, the list of running macros (g_macros) and the script dictionary (g_scripts, the
// event scripts by classifier). Members are in src/macro.cpp (ScriptEntry in src/scriptentry.cpp); the
// DECLARE_SERIAL members are written out. The interpreter (Run 0x00419910 and its helpers 0x004176c0 - 0x00419850)
// needs the object model (classes 20-31) and is declared only until then.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "object.h"

#pragma pack(push, 1)
// Macro: one running script with its own position in the script text, a small stack (for GSUB, loops and
// ENUM), ten variables VAR0-VAR9 and the object "registers" the commands work with.
class Macro : public CObject {  // 0xc0 bytes, vtable 0x00433d10, CRuntimeClass 0x00439488
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00416460
    static const CRuntimeClass classMacro;           // 0x00439488 (its _GetBaseClass, 0x004164d0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00416500

    // TRUE for event scripts: the macro deletes itself when the script ends.
    BOOL m_deleteWhenDone;  // +0x04 deleted when it ends or is killed (event scripts)
    // TRUE while answering a DDE request, and also after INST / DBUG: run to the end without yielding.
    BOOL m_toBuffer;        // +0x08 output goes to m_output (ExecuteToBuffer)
    char* m_script;         // +0x0c the script text (ends with "endm")
    char* m_ip;             // +0x10 next token
    // Bytes allocated for m_script (it is reused when a new script fits).
    int m_scriptSize;       // +0x14 size of the m_script allocation
    // Return positions and loop state, stored as offsets into m_script (20 entries, never bounds-checked).
    int m_stack[20];        // +0x18
    int* m_sp;              // +0x68
    int m_vars[10];         // +0x6c VAR0 - VAR9
    Object* m_owner;        // +0x94 OWNR
    Object* m_from;         // +0x98 FROM
    Object* m_exec;         // +0x9c EXEC
    Object* m_it;           // +0xa0 _IT_ (the owner creature's attention)
    Object* m_targ;         // +0xa4 TARG
    // Which part of a compound object (TARG) commands such as POSE and ANIM act on.
    int m_part;             // +0xa8 current part of TARG
    // Despite the names, m_loopCount / m_loopStart cache the label and position of the last GSUB target.
    int m_loopCount;        // +0xac
    char* m_loopStart;      // +0xb0
    // The WAIT command's countdown of ticks left (0 = not waiting).
    int m_unknownB4;        // +0xb4
    // DDE reply buffer: where the next reply text goes, and how many bytes were written so far.
    char* m_output;         // +0xb8
    int m_outputLength;     // +0xbc

    Macro();                                   // 0x00416d90
    Macro(BOOL deleteWhenDone);                // 0x00416e40
    virtual ~Macro();                          // 0x00416ed0 (scalar deleting destructor 0x00416e20, vtable +0x04)
    virtual void Serialize(CArchive& ar);      // 0x00416570, vtable +0x08
    int ExecuteToBuffer(char* buffer);         // 0x00416d40
    void Reset();                              // 0x00416f40
    void Kill();                               // 0x00416fc0
    void SetScript(const char* text);          // 0x00416fd0
    void Start();                              // 0x004170b0
    BOOL AddToRunning();                       // 0x004170d0
    void RemoveFromRunning();                  // 0x00417190
    // The commands with their own sub-command sets (APP:, BBD:, DDE:, NEW:, SYS:) each have a helper below.
    void ReadString(char* out);                // 0x00418590 copies a [string] token
    int ReadValue();                           // 0x004176c0 the next value (number, variable or object property)
    void AppCommand();                         // 0x00419200 APP: QUIT closes an applet
    void BlackboardCommand();                  // 0x00419740 BBD: EDIT / WORD / EMIT / SHOW on TARG (a Blackboard)
    void DdeCommand();                         // 0x004185d0 DDE: PUTB GETB HATC NEGG DIED LIVE PANC WORD GENE LOBE CELL SCRP PUTS PICT PUTV
    void NewCommand();                         // 0x00419230 NEW: BKBD CREA VHCL GENE CBTN SCEN COMP SIMP LIFT PART
    void SystemCommand();                      // 0x00418f10 SYS: WRLD CMRA GRND CMND WPOS WTOP QUIT EDIT CAMT ABRT
    void SetVariable(DWORD token, int value);  // 0x004183a0 VAR0-9, OBV0-2 of TARG and the writable object / world properties
    void SyntaxError(const char* type);        // 0x00419850 a message box: token, type, owner classifier, script portion
    BOOL UsesObject(Object* object);           // 0x0041bcc0 OWNR, FROM, EXEC, _IT_ or TARG is the object
    void ForgetObject(Object* object);         // 0x0041bd40 FROM, EXEC, _IT_ and TARG that are the object become NULL
    void Censor();                             // 0x0041bda0 every "f**k" in the script becomes "mate"
    void Run();                                // 0x00419910 the interpreter
    void ScriptException();                    // 0x0041bc10 Run's catch (...) message box

    // Global operations on the running-macro list and the script dictionary.
    static void RunAll();                                       // 0x00416af0
    static void KillAll();                                      // 0x00416b20
    static void KillOwnedBy(Object* owner);                     // 0x00416b80
    static BOOL Fire(Object* owner, Object* from, DWORD classifier, BOOL force);  // 0x00416bc0
    static char* FindScript(DWORD id);                          // 0x00417200
    static void AddScript(DWORD id, const char* text);          // 0x00417240
    static void RemoveScript(DWORD id);                         // 0x00417350
    static void WriteScripts(CArchive& ar, DWORD classifier);   // 0x004173c0
    static void SaveScripts(CArchive& ar);                      // 0x004174f0
    static void LoadScripts(CArchive& ar);                      // 0x004175f0
};

// ScriptEntry: one event script in the dictionary: its classifier (family, genus, species, event) and text.
struct ScriptEntry {  // 8 bytes, g_scripts[600] 0x0043c8a8 (constructed at startup, 0x00416530 / 0x00416540)
    char* text;       // +0x00
    DWORD id;         // +0x04 classifier and event
    ScriptEntry();    // 0x00416560
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, Macro*& pOb);  // 0x00416510 (IMPLEMENT_SERIAL)

// The running macros and the script dictionary (global, shared by the whole game).
extern Macro* g_macros[320];       // 0x0043c3a8 running macros
extern int g_macroCount;           // 0x004394a0
extern ScriptEntry g_scripts[600]; // 0x0043c8a8
extern int g_scriptCount;          // 0x004394a4
extern Object* g_defaultExec;      // 0x004394a8 the EXEC of new macros
extern char g_versionMajor[];      // 0x00438c1c "1.0" (VRSN's message)
extern char g_versionMinor[];      // 0x00438250 "4" (g_0043b064 = atoi of it)
VALIDATE_SIZE(Macro, 0xc0);
VALIDATE_OFFSET(Macro, m_sp, 0x68);
VALIDATE_OFFSET(Macro, m_owner, 0x94);
VALIDATE_OFFSET(Macro, m_outputLength, 0xbc);
VALIDATE_SIZE(ScriptEntry, 8);
