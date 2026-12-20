// ---- Overview (plain English) ----
// This is the CAOS interpreter: the little scripting language that makes every object in the world behave.
// Each object (a toy, a lift, a creature...) has "event scripts" (what to do when activated, hit, picked up,
// on a timer, ...) stored in a global dictionary (g_scripts), keyed by a 32-bit classifier:
//   family << 24 | genus << 16 | species << 8 | event number.
// When an event happens, Fire() looks up the best matching script and starts a Macro: one running copy of the
// script with its own instruction pointer, small stack, ten variables (VAR0-VAR9) and object registers
// (OWNR = the object the script belongs to, FROM = who caused the event, TARG = the object commands act on, ...).
// Every game tick RunAll() lets each running macro execute until it hits a command that takes time (a wait,
// an animation, walking), so many scripts run "in parallel".
// Script text is pre-tokenised: every command and keyword is exactly four characters followed by one separator
// character, so the interpreter reads a token as one 32-bit integer and steps 5 bytes. That is why the switch
// cases below are written backwards ('tiuq' is "quit"): a little-endian read of "quit" gives that constant.
// The same Macro class also answers DDE requests from the external "kit" applets (ExecuteToBuffer), writing
// text replies into a buffer instead of acting on the world.
//
// Creatures.exe (Creatures 1) CAOS macro (reconstruction). Class declaration: src/macro.h.
// Expanded from IMPLEMENT_SERIAL(Macro, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00416e20 scalar deleting destructor, 0x004164e0 / 0x004164f0 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x004164c5 / 0x0041681a / 0x00416adc /
// 0x00416d19 / 0x00416e12 / 0x00416ec7 / 0x00416f2a / 0x0041717a / 0x00417345 / 0x004174d1 / 0x004175d0 / 0x004176b6.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "macro.h"
#include "mainframe.h"
#include "display.h"
#include "blackboard.h"
#include "creature.h"
#include "vehicle.h"
#include "sfcdoc.h"
#include "mapdata.h"
#include "sfcapp.h"
#include "scenery.h"
#include "simpleobject.h"
#include "lift.h"
#include "genome.h"
#include "eventbar.h"
#include "soundmanager.h"
#include "brain.h"
#include "score.h"

// RE_CLASS(Macro)
// RE_HOOK(CreateObject, 0x00416460)
// RE_HOOK(GetRuntimeClass, 0x00416500)
// RE_HOOK(Serialize, 0x00416570)
// RE_HOOK(RunAll, 0x00416af0)
// RE_HOOK(KillAll, 0x00416b20)
// RE_HOOK(KillOwnedBy, 0x00416b80)
// RE_HOOK(Fire, 0x00416bc0)
// RE_HOOK(ExecuteToBuffer, 0x00416d40)
// RE_HOOK(Macro, 0x00416d90)
// RE_HOOK(Macro, 0x00416e40)
// RE_HOOK(~Macro, 0x00416ed0)
// RE_HOOK(Reset, 0x00416f40)
// RE_HOOK(Kill, 0x00416fc0)
// RE_HOOK(SetScript, 0x00416fd0)
// RE_HOOK(Start, 0x004170b0)
// RE_HOOK(AddToRunning, 0x004170d0)
// RE_HOOK(RemoveFromRunning, 0x00417190)
// RE_HOOK(FindScript, 0x00417200)
// RE_HOOK(AddScript, 0x00417240)
// RE_HOOK(RemoveScript, 0x00417350)
// RE_HOOK(WriteScripts, 0x004173c0)
// RE_HOOK(SaveScripts, 0x004174f0)
// RE_HOOK(LoadScripts, 0x004175f0)
// RE_HOOK(ReadString, 0x00418590)
// RE_HOOK(UsesObject, 0x0041bcc0)
// RE_HOOK(PurgeMacros, 0x0041bd10)
// RE_HOOK(ForgetObject, 0x0041bd40)
// RE_HOOK(Censor, 0x0041bda0)
// RE_HOOK(AppCommand, 0x00419200)
// RE_HOOK(BlackboardCommand, 0x00419740)
// RE_HOOK(SyntaxError, 0x00419850)
// RE_HOOK(SetVariable, 0x004183a0)
// RE_HOOK(SystemCommand, 0x00418f10)
// RE_HOOK(NewCommand, 0x00419230)
// RE_HOOK(DdeCommand, 0x004185d0)
// RE_HOOK(ReadValue, 0x004176c0)
// RE_HOOK(Run, 0x00419910)
// RE_HOOK(ScriptException, 0x0041bc10)

// The list of macros currently running (at most 320), and the number of event scripts in the dictionary.
Macro* g_macros[320];   // 0x0043c3a8
int g_macroCount;       // 0x004394a0
int g_scriptCount;      // 0x004394a4
// Default EXEC register for new macros (EXEC is the object that "executes" a script; rarely used).
Object* g_defaultExec;  // 0x004394a8

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate): lets the save-file loader create a Macro by name.
static CRuntimeClass* __stdcall Macro_GetBaseClass()  // 0x004164d0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Macro::classMacro = {
    "Macro", sizeof(Macro), 1, &Macro::CreateObject, &Macro_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Macro(RUNTIME_CLASS(Macro));

// Factory used by MFC when loading a Macro from a save file.
// 0x00416460
CObject* __stdcall Macro::CreateObject()
{
    return new Macro;
}

// Returns the MFC run-time type information for Macro.
// 0x00416500
CRuntimeClass* Macro::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classMacro;
}

// Reads a Macro pointer from a save file (creating the object if it is not already loaded).
// 0x00416510 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, Macro*& pOb)
{
    pOb = (Macro*)ar.ReadObject(RUNTIME_CLASS(Macro));
    return ar;
}

// Saves or loads one running macro to / from the world file, so scripts that were in the middle of running
// carry on after a reload. The instruction pointer, stack pointer and loop start are stored as offsets from
// the start of the script text, because the text is reallocated on load.
// Layout (all 4-byte values): deleteWhenDone, toBuffer, scriptSize, script text (CString), ip offset,
// 20 stack words, sp offset, 10 variables, owner, from, exec, targ, it (object references), part,
// loopCount, loopStart offset, wait counter.
// 0x00416570
void Macro::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        // The repeated "if buffer full, Flush(); write 4 bytes" pattern is MFC's inlined CArchive << DWORD.
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_deleteWhenDone;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_toBuffer;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_scriptSize;
        ar.m_lpBufCur += 4;

        CString script(m_script);
        ar << script;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)(m_ip - m_script);
        ar.m_lpBufCur += 4;

        int i = 20;
        int* stack = m_stack;
        do {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
            *(DWORD*)ar.m_lpBufCur = *stack++;
            ar.m_lpBufCur += 4;
            i--;
        } while (i != 0);

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)(m_sp - m_stack);
        ar.m_lpBufCur += 4;

        i = 10;
        int* vars = m_vars;
        do {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
            *(DWORD*)ar.m_lpBufCur = *vars++;
            ar.m_lpBufCur += 4;
            i--;
        } while (i != 0);

        // Object pointers go through MFC's object-reference mechanism, so each object is saved only once.
        ar << m_owner;
        ar << m_from;
        ar << m_exec;
        ar << m_targ;
        ar << m_it;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_part;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_loopCount;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)(m_loopStart - m_script);
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_unknownB4;
        ar.m_lpBufCur += 4;
    }
    else {
        // Loading mirrors the save order exactly; FillBuffer is the inlined CArchive >> DWORD.
        CArchive& chained = ar >> (LONG&)m_deleteWhenDone;

        if (chained.m_lpBufCur + 4 > chained.m_lpBufMax)
            chained.FillBuffer(4 - (UINT)(chained.m_lpBufMax - chained.m_lpBufCur));
        m_toBuffer = *(DWORD*)chained.m_lpBufCur;
        chained.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_scriptSize = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        CString script;
        ar >> script;

        // +4 gives room for the ",endm" that SetScript may append (only matters if the macro is reused later).
        m_script = new char[m_scriptSize + 4];
        strcpy(m_script, script);

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        int offset = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        m_ip = m_script + offset;

        int i = 20;
        int* stack = m_stack;
        do {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            *stack = *(DWORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            i--;
            stack++;
        } while (i != 0);

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        int spOffset = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        m_sp = m_stack + spOffset;

        i = 10;
        int* vars = m_vars;
        do {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            *vars = *(DWORD*)ar.m_lpBufCur;
            i--;
            ar.m_lpBufCur += 4;
            vars++;
        } while (i != 0);

        ar >> m_owner >> m_from >> m_exec >> m_targ >> m_it;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_part = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_loopCount = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        int loopOffset = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        m_loopStart = m_script + loopOffset;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_unknownB4 = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
    }
}

// Called once per game tick: gives every running macro a turn to execute its script.
// REVIEW-QUIRK R-GC-01: the loop index is not adjusted when a macro finishes and removes itself from
// g_macros during its turn; the list shifts down, so the macro that moved into its slot is skipped this tick.
// 0x00416af0
void Macro::RunAll()
{
    int i = 0;
    if (0 < g_macroCount) {
        do {
            Macro* macro = g_macros[i];
            i++;
            macro->Run();
        } while (i < g_macroCount);
    }
}

// Stops every running macro and empties the script dictionary (used when a new world is loaded).
// 0x00416b20
void Macro::KillAll()
{
    // Kill() removes the macro from g_macros (and deletes it), so entry 0 is always the next one.
    while (g_macroCount != 0) {
        g_macros[0]->Kill();
    }
    int i = 0;
    g_macroCount = 0;
    if (0 < g_scriptCount) {
        ScriptEntry* entry = g_scripts;
        do {
            i = i + 1;
            operator delete(entry->text);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
            entry->text = NULL;
            entry->id = 0;
            entry = entry + 1;
        } while (i < g_scriptCount);
    }
    g_scriptCount = 0;
}

// Stops every event script (macros marked deleteWhenDone) belonging to the given object, e.g. when the
// object is removed from the world.
// 0x00416b80
void Macro::KillOwnedBy(Object* owner)
{
    int i = 0;
    if (0 < g_macroCount) {
        do {
            Macro* macro = g_macros[i];
            if (macro->m_owner == owner && macro->m_deleteWhenDone != 0) {
                // Kill() removed this entry and shifted the list down; step back so the next macro is not skipped.
                i--;
                macro->Kill();
            }
            i++;
        } while (i < g_macroCount);
    }
}

// Fires an event on an object: finds the event script for the classifier (family, genus, species, event
// number) and starts it with OWNR = owner and FROM = from. Returns TRUE if a script was found.
// The lookup falls back from an exact match to "any species of this genus" to "any genus of this family".
// If the object is already running a script, that macro is reused (its script is replaced), unless force is
// set; a timer event (event 9) never interrupts a script that is already running.
// 0x00416bc0
BOOL Macro::Fire(Object* owner, Object* from, DWORD classifier, BOOL force)
{
    Macro* macro = NULL;
    int script;
    int exact = -1;
    int genus = -1;
    int family = -1;
    int result;
    int i = 0;

    if (0 < g_scriptCount) {
        do {
            // Low byte = event number. Masking out the species (0xffff00ff) or genus+species (0xff0000ff) lets a script
            // registered with species / genus 0 act as a wildcard.
            DWORD id = g_scripts[i].id;
            if (id == classifier) {
                exact = i;
                break;
            }
            if ((classifier & 0xffff00ff) == id)
                genus = i;
            if ((classifier & 0xff0000ff) == id)
                family = i;
            i++;
        } while (i < g_scriptCount);
    }

    if (exact < 0) {
        if (genus < 0) {
            if (family < 0) {
                result = 0;
                goto done;
            }
            script = family;
        } else {
            script = genus;
        }
    } else {
        script = exact;
    }

    i = 0;
    if (0 < g_macroCount) {
        do {
            if (g_macros[i]->m_owner == owner) {
                macro = g_macros[i];
                // Event 9 is the timer: if the object is busy with another script, the timer tick is simply dropped.
                if ((char)classifier == 9) {
                    result = 1;
                    goto done;
                }
                goto found;
            }
            i++;
        } while (i < g_macroCount);
        macro = NULL;
    }
found:
    // No existing macro for this owner (or forced): make a new event macro that deletes itself when it ends.
    if (macro == NULL || force != 0) {
        macro = NULL;
        Macro* memory = (Macro*)::operator new(sizeof(Macro));
        if (memory != NULL)
            macro = new (memory) Macro(TRUE);
    }

    // Scripts fired by nobody in particular run as if owned by the selected creature (g_pointer).
    macro->m_owner = owner;
    if (owner == NULL)
        macro->m_owner = g_pointer;
    macro->m_from = from;
    macro->SetScript(g_scripts[script].text);
    // REVIEW-BUG R-GC-02: if g_macros is full (320 entries), Start() shows a message and does not add the
    // macro, which was just created with new: nothing ever deletes it, so it leaks (with its script copy).
    macro->Start();
    result = 1;
done:
    return result;
}

// Runs this macro's whole script immediately, in one go, collecting the DDE command replies into buffer
// (used to answer requests from the kit applets). Returns the reply length.
// 0x00416d40
int Macro::ExecuteToBuffer(char* buffer)
{
    Reset();
    m_toBuffer = TRUE;
    m_deleteWhenDone = FALSE;
    m_output = buffer;
    Run();
    if (m_outputLength < 1) {
        return 0;
    }
    // The last character written is the reply's final separator: it becomes the string terminator.
    buffer[m_outputLength - 1] = '\0';
    return m_outputLength;
}

// Creates an idle macro owned by the selected creature (g_pointer); it is not deleted when it ends.
// 0x00416d90
Macro::Macro()
{
    m_script = NULL;
    m_scriptSize = 0;
    m_deleteWhenDone = FALSE;
    m_from = NULL;
    m_owner = g_pointer;
    m_exec = g_defaultExec;
    Reset();
}

// Creates a macro; deleteWhenDone = TRUE for event scripts, which free themselves when they finish.
// 0x00416e40
Macro::Macro(BOOL deleteWhenDone)
{
    m_script = NULL;
    m_scriptSize = 0;
    m_deleteWhenDone = deleteWhenDone;
    m_owner = g_pointer;
    m_from = NULL;
    m_exec = g_defaultExec;
    Reset();
}

// Frees the macro's private copy of the script text.
// 0x00416ed0
Macro::~Macro()
{
    operator delete(m_script);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
}

// Rewinds the macro to the start of its script and clears its registers, stack, variables and output state.
// TARG starts as the owner; _IT_ is the owner's current object of attention when the owner is a creature.
// 0x00416f40
void Macro::Reset()
{
    m_ip = m_script;
    m_targ = m_owner;
    m_unknownB4 = 0;
    m_sp = m_stack;
    // Family 4 = creatures. Only creatures have an attention target.
    if (m_owner == NULL || (m_owner->m_classifier & 0xff000000) != 0x04000000) {
        m_it = NULL;
    } else {
        m_it = ((Creature*)m_owner)->m_target;
    }
    m_part = 0;
    m_loopCount = 0;
    for (int i = 0; i < 10; i++) {
        m_vars[i] = 0;
    }
    m_output = NULL;
    m_outputLength = 0;
    m_toBuffer = FALSE;
}

// Stops the macro for good: removes it from the running list and deletes it.
// 0x00416fc0
void Macro::Kill()
{
    // Forcing deleteWhenDone means even a macro that is not an event script gets deleted here (see the end of Run).
    m_deleteWhenDone = TRUE;
    RemoveFromRunning();
}

// Gives the macro a new script: copies the text into its own buffer (reallocated only if too small) and
// makes sure the text ends with "endm" (end of macro), appending ",endm" if it does not.
// 0x00416fd0
void Macro::SetScript(const char* text)
{
    // The loops below are the compiler's inlined strlen / memcpy (x86 "repne scasb" and "rep movsd/movsb");
    // len counts down from 0xffffffff, so ~len is the length including the terminator.
    unsigned int len = 0xffffffff;
    const char* p = text;
    char c;
    do {
        if (len == 0) break;
        len = len - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    // length + 1 terminator + 5 spare bytes for ",endm" (5 characters; the old terminator is overwritten).
    int newSize = ~len + 5;
    if (m_scriptSize < newSize) {
        operator delete(m_script);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
        char* buffer = new char[newSize];
        m_ip = buffer;
        m_script = buffer;
        m_scriptSize = newSize;
    }

    unsigned int copyLen = 0xffffffff;
    const char* scan = text;
    const char* end;
    do {
        end = scan;
        if (copyLen == 0) break;
        copyLen = copyLen - 1;
        end = scan + 1;
        c = *scan;
        scan = end;
    } while (c != '\0');
    copyLen = ~copyLen;
    const char* src = end - copyLen;
    char* dst = m_script;
    for (unsigned int n = copyLen >> 2; n != 0; n = n - 1) {
        *(unsigned int*)dst = *(const unsigned int*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (unsigned int n = copyLen & 3; n != 0; n = n - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    char* script = m_script;
    if (*script != '\0') {
        // 0x6d646e65 is "endm" read as a little-endian int: are the last four characters "endm"?
        // REVIEW-BUG R-GC-03: for a script of 1 to 3 characters this reads up to 3 bytes before the start of the
        // buffer (heap memory that does not belong to it). Harmless in practice, but an out-of-bounds read.
        if (*(int*)(script + (~len - 5)) != 0x6d646e65) {
            unsigned int litLen = 0xffffffff;
            const char* lit = ",endm";
            const char* litEnd;
            do {
                litEnd = lit;
                if (litLen == 0) break;
                litLen = litLen - 1;
                litEnd = lit + 1;
                c = *lit;
                lit = litEnd;
            } while (c != '\0');
            litLen = ~litLen;
            int remaining = -1;
            char* tail;
            do {
                tail = script;
                if (remaining == 0) break;
                remaining = remaining - 1;
                tail = script + 1;
                c = *script;
                script = tail;
            } while (c != '\0');
            const char* from = litEnd - litLen;
            char* to = tail - 1;
            for (unsigned int n = litLen >> 2; n != 0; n = n - 1) {
                *(unsigned int*)to = *(const unsigned int*)from;
                from = from + 4;
                to = to + 4;
            }
            for (unsigned int n = litLen & 3; n != 0; n = n - 1) {
                *to = *from;
                from = from + 1;
                to = to + 1;
            }
        }
        return;
    }

    // Empty script: it becomes just "endm".
    unsigned int endLen = 0xffffffff;
    const char* endLit = "endm";
    const char* endLitEnd;
    do {
        endLitEnd = endLit;
        if (endLen == 0) break;
        endLen = endLen - 1;
        endLitEnd = endLit + 1;
        c = *endLit;
        endLit = endLitEnd;
    } while (c != '\0');
    endLen = ~endLen;
    const char* from = endLitEnd - endLen;
    for (unsigned int n = endLen >> 2; n != 0; n = n - 1) {
        *(unsigned int*)script = *(const unsigned int*)from;
        from = from + 4;
        script = script + 4;
    }
    for (unsigned int n = endLen & 3; n != 0; n = n - 1) {
        *script = *from;
        from = from + 1;
        script = script + 1;
    }
}

// Starts (or restarts) the macro from the top: resets it, puts it on the running list and runs its first
// commands straight away.
// 0x004170b0
void Macro::Start()
{
    Reset();
    if (AddToRunning()) {
        Run();
    }
}

// Adds this macro to the list of running macros, if it is not there already. Fails with a message box
// (string resource 0xef33) if 320 (0x140) macros are already running.
// 0x004170d0
BOOL Macro::AddToRunning()
{
    int i = 0;
    if (0 < g_macroCount) {
        Macro** p = g_macros;
        do {
            if (*p == this) {
                goto found;
            }
            p++;
            i++;
        } while (i < g_macroCount);
    }
    if (g_macroCount < 0x140) {
        g_macros[g_macroCount] = this;
        g_macroCount = g_macroCount + 1;
found:
        return TRUE;
    }
    else {
        CString message;
        message.LoadString(0xef33);
        AfxMessageBox(message, 0, 0);
        return FALSE;
    }
}

// Takes this macro off the running list (closing the gap), and deletes it if it is an event macro.
// 0x00417190
void Macro::RemoveFromRunning()
{
    int i = 0;
    if (0 < g_macroCount) {
        Macro** p = g_macros;
        do {
            if (*p == this) {
                g_macroCount = g_macroCount - 1;
                if (i < g_macroCount) {
                    int n = g_macroCount - i;
                    Macro** q = &g_macros[i];
                    do {
                        n = n - 1;
                        *q = q[1];
                        q = q + 1;
                    } while (n != 0);
                }
                break;
            }
            p++;
            i++;
        } while (i < g_macroCount);
    }
    // "this != NULL" is always true here; it is the compiler's guard from "delete this".
    if (m_deleteWhenDone != 0 && this != NULL) {
        delete this;
    }
}

// Looks up the script text for an exact classifier + event id; NULL if there is none.
// 0x00417200
char* Macro::FindScript(DWORD id)
{
    int i = 0;
    if (0 < g_scriptCount) {
        do {
            if (g_scripts[i].id == id) {
                break;
            }
            i++;
        } while (i < g_scriptCount);
        if (i < g_scriptCount) {
            return g_scripts[i].text;
        }
    }
    return NULL;
}

// Adds an event script to the dictionary, or replaces the existing script with the same id.
// The dictionary holds at most 600 scripts (message box, string resource 0xef34, when full).
// 0x00417240
void Macro::AddScript(DWORD id, const char* text)
{
    int i = 0;
    if (0 < g_scriptCount) {
        do {
            if (g_scripts[i].id == id) {
                break;
            }
            i++;
        } while (i < g_scriptCount);
    }
    if (i < g_scriptCount) {
        delete g_scripts[i].text;
    }
    else {
        if (599 < g_scriptCount) {
            CString message;
            message.LoadString(0xef34);
            AfxMessageBox(message, 0, 0);
            return;
        }
        g_scriptCount = g_scriptCount + 1;
    }

    // inline strlen (repne scasb): length including the terminator
    UINT count = 0xffffffff;
    const char* scan = text;
    char c;
    do {
        if (count == 0) {
            break;
        }
        count = count - 1;
        c = *scan;
        scan = scan + 1;
    } while (c != '\0');

    g_scripts[i].id = id;
    g_scripts[i].text = new char[~count];

    // second scan to get the length again for the copy
    count = 0xffffffff;
    scan = text;
    do {
        if (count == 0) {
            break;
        }
        count = count - 1;
        c = *scan;
        scan = scan + 1;
    } while (c != '\0');

    UINT length = ~count;
    const char* from = scan - length;
    char* to = g_scripts[i].text;

    // inline copy (rep movsd then rep movsb)
    for (UINT dwords = length >> 2; dwords != 0; dwords = dwords - 1) {
        *(DWORD*)to = *(const DWORD*)from;
        from = from + 4;
        to = to + 4;
    }
    for (UINT bytes = length & 3; bytes != 0; bytes = bytes - 1) {
        *to = *from;
        from = from + 1;
        to = to + 1;
    }
}

// 0x00417350
void Macro::RemoveScript(DWORD id)
{
    int i = 0;
    if (0 < g_scriptCount) {
        ScriptEntry* entry = g_scripts;
        do {
            if (entry->id == id) {
                break;
            }
            entry++;
            i++;
        } while (i < g_scriptCount);
        if (i < g_scriptCount) {
            int next = i + 1;
            delete g_scripts[i].text;
            if (next < g_scriptCount) {
                int remaining = g_scriptCount - next;
                ScriptEntry* dst = &g_scripts[i];
                do {
                    remaining--;
                    dst->id = dst[1].id;
                    dst->text = dst[1].text;
                    dst++;
                } while (remaining != 0);
            }
            g_scriptCount = g_scriptCount - 1;
        }
    }
}

// Saves the scripts of one object type: every script whose family, genus and species match the classifier
// (the event byte is ignored). Used when exporting an object (e.g. a COB-style object file).
// Layout: count, then for each script its id and its text (CString).
// 0x004173c0
void Macro::WriteScripts(CArchive& ar, DWORD classifier)
{
    int count = 0;
    if (0 < g_scriptCount) {
        ScriptEntry* entry = g_scripts;
        int remaining = g_scriptCount;
        do {
            if (((entry->id ^ classifier) & 0xffffff00) == 0) {
                count++;
            }
            entry++;
            remaining--;
        } while (remaining != 0);
    }

    if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
        ar.Flush();
    }
    *(DWORD*)ar.m_lpBufCur = count;
    ar.m_lpBufCur += 4;

    int i = 0;
    if (0 < g_scriptCount) {
        ScriptEntry* entry = g_scripts;
        do {
            DWORD id = entry->id;
            if (((classifier ^ id) & 0xffffff00) == 0) {
                if (ar.m_lpBufMax < ar.m_lpBufCur + 4) {
                    ar.Flush();
                }
                *(DWORD*)ar.m_lpBufCur = id;
                ar.m_lpBufCur += 4;

                CString text(entry->text);
                ar << text;
            }
            entry++;
            i++;
        } while (i < g_scriptCount);
    }
}

// Saves the whole script dictionary into the world file: count, then id + text for each script.
// 0x004174f0
void Macro::SaveScripts(CArchive& ar)
{
    DWORD count = g_scriptCount;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
        ar.Flush();
    }
    *(DWORD*)ar.m_lpBufCur = count;
    ar.m_lpBufCur += 4;

    int i = 0;
    if (0 < g_scriptCount) {
        ScriptEntry* entry = g_scripts;
        do {
            DWORD id = entry->id;
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
                ar.Flush();
            }
            *(DWORD*)ar.m_lpBufCur = id;
            ar.m_lpBufCur += 4;

            CString text(entry->text);
            ar << text;

            entry++;
            i++;
        } while (i < g_scriptCount);
    }
}

// Loads scripts from a file (count, then id + text each) and adds them to the dictionary, replacing any
// existing script with the same id.
// 0x004175f0
void Macro::LoadScripts(CArchive& ar)
{
    CString text;
    int count;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    }
    count = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (0 < count) {
        do {
            DWORD id;

            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            }
            id = *(DWORD*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;

            ar >> text;
            AddScript(id, text);
            count--;
        } while (count != 0);
    }
}

// Copies a bracketed string argument, e.g. [hello], from the script into out and steps past it.
// On entry m_ip points at '['; afterwards it points past the closing ']' and the separator after it.
// REVIEW-BUG R-GC-04: there is no length limit: a string longer than the caller's buffer (32 to 256 bytes,
// all on the stack) overflows it, and a missing ']' runs on through memory. Script authors are trusted.
// 0x00418590
void Macro::ReadString(char* out)
{
    m_ip++;
    while (*m_ip != ']') {
        *out = *m_ip;
        m_ip++;
        out++;
    }
    *out = '\0';
    m_ip += 2;
}

// TRUE if any of this macro's object registers (OWNR, FROM, EXEC, _IT_, TARG) refers to the object.
// 0x0041bcc0
BOOL Macro::UsesObject(Object* object)
{
    return m_owner == object || m_from == object || m_exec == object || m_it == object || m_targ == object;
}

// Called when an object is deleted: clears every running macro's references to it so no script keeps a
// dangling pointer.
// 0x0041bd10
void PurgeMacros(Object* object)
{
    for (int i = 0; i < g_macroCount; i++)
        g_macros[i]->ForgetObject(object);
}

// Forgets an object that is being deleted: FROM, EXEC, _IT_ and TARG pointing at it become NULL.
// OWNR is left alone: the owner's own scripts are killed separately (KillOwnedBy).
// 0x0041bd40
void Macro::ForgetObject(Object* object)
{
    if (m_from == object) {
        m_from = NULL;
    }
    if (m_exec == object) {
        m_exec = NULL;
    }
    if (m_it == object) {
        m_it = NULL;
    }
    if (m_targ == object) {
        m_targ = NULL;
    }
}

// Replaces the rude word "f**k" with "mate" in this macro's copy of the script before any part of it is
// shown in an error message box. (The game really does accept "f**k" as a synonym of the MATE command.)
// 0x0041bda0
void Macro::Censor()
{
    char* found = m_script;
    while ((found = strstr(found, "f**k")) != NULL) {
        strncpy(found, "mate", 4);
        // Intentionally +5, not +4: this mirrors the original binary, so a
        // directly following occurrence is skipped (and a match at the very
        // end of the string steps one byte past the terminator).
        found += 5;
    }
}

// APP: commands. Only APP: QUIT exists: it closes the kit applet whose number follows.
// 0x00419200
void Macro::AppCommand()
{
    DWORD token = *(DWORD*)m_ip;
    m_ip += 5;
    if (token == 'tiuq') {
        CloseApplet(ReadValue());
        return;
    }
    SyntaxError("'app:' command");
}

// BBD: commands, acting on TARG, which must be a Blackboard (the talking blackboard that teaches words):
// EDIT turns editing on / off, WORD sets one of its words, EMIT says a word to nearby creatures, SHOW redraws.
// 0x00419740
void Macro::BlackboardCommand()
{
    // REVIEW-BUG R-GC-05: nothing checks that TARG really is a Blackboard (or is not NULL); on any other
    // object these commands write into or call through unrelated memory.
    Blackboard* board = (Blackboard*)m_targ;
    DWORD token = *(DWORD*)m_ip;
    m_ip += 5;
    switch (token) {
    case 'tide': {  // edit
        board->SetEditing(ReadValue());
        return;
    }
    case 'drow': {  // word: index, id, text
        int index = ReadValue();
        int id = ReadValue();
        char text[100];
        ReadString(text);
        // REVIEW-BUG R-GC-06: index is not range-checked (the board has 16 words), and the text may be up to the
        // 99 characters ReadString allows, but each word slot is only 11 bytes: a long word overwrites the next
        // words and then the word ids.
        strcpy(board->m_words[index], text);
        board->m_wordIds[index] = id;
        return;
    }
    case 'time': {  // emit
        board->TellCreatures(ReadValue());
        return;
    }
    case 'wohs': {  // show
        board->Draw(ReadValue());
        return;
    }
    }
    SyntaxError("'bbd:' command");
}

// Shows the "syntax error" message box for this macro: the last token read, what kind of thing was expected,
// the owner's family / genus / species, and about 48 characters of script around the error. The world clock
// is paused while the box is open.
// REVIEW-QUIRK R-GC-07: despite the text "will be aborted", only an unknown command (the "Instruction" case
// at the end of Run) kills the macro. Errors raised inside sub-commands (sys:, new:, dde:, bbd:, app:) or by
// a bad value / variable name just return, and the script carries on with whatever comes next.
// 0x00419850
void Macro::SyntaxError(const char* type)
{
    DWORD classifier = 0;
    if (m_owner != NULL) {
        classifier = m_owner->m_classifier;
    }
    Censor();
    // Start the excerpt 20 (0x14) characters before the current position, but not before the script start.
    char* start = m_ip - 0x14;
    if (start < m_script) {
        start = m_script;
    }
    char portion[50] = "";
    strncpy(portion, start, 0x30);
    portion[49] = 0;
    char text[200];
    wsprintf(text,
             "A macro script contains a syntax error and will be aborted!\nToken: %c%c%c%c, Type: %s. Owning obj: %2.2d %2.2d %2.2d\nPortion of script: %s\n",
             // m_ip has already moved past the bad token, so the token's four characters are at m_ip-5 .. m_ip-2.
             (int)m_ip[-5], (int)m_ip[-4], (int)m_ip[-3], (int)m_ip[-2],
             type,
             classifier >> 24,
             (classifier & 0xff0000) >> 16,
             (classifier >> 8) & 0xff,
             portion);
    StopWorldTimer();
    AfxMessageBox(text, MB_ICONEXCLAMATION, 0);
    StartWorldTimer();
}

// In plain words: stores a value into a writable CAOS name (SETV, ADDV, ...): one of the macro's VAR0-VAR9,
// one of TARG's OBV0-OBV2 object variables, or a writable property (window size, vehicle speed, the
// selected creature, the classifier, attributes, ...).
// 0x004183a0: assigns a CAOS lvalue. VARn and OBVn are matched on their first three characters (n is the top byte);
// the rest are whole four-character tokens.
void Macro::SetVariable(DWORD token, int value) {
    // REVIEW-BUG R-GC-08: the digit is not checked: VAR followed by anything other than 0-9 writes outside the
    // ten variables, and OBVn writes outside TARG's three object variables. Unlike ReadValue, OBVn here does not
    // check that TARG is not NULL.
    if ((token & 0xffffff) == 0x726176) {  // "var"
        m_vars[(token >> 24) - '0'] = value;
        return;
    }
    if ((token & 0xffffff) == 0x76626f) {  // "obv"
        m_targ->m_objectVars[(token >> 24) - '0'] = value;
        return;
    }
    switch (token) {
    // REVIEW-QUIRK R-GC-09: the window limits clamp oddly: values up to 1199 (0x4b0 - 1) are taken as they are,
    // but 1200 or more becomes 1184 (0x4a0), smaller than 1199. Same for the width: below 8352 as is, else 8336.
    case 0x686e6977:  // "winh"
        g_view->m_worldWnd->m_maxViewSize.cy = value < 0x4b0 ? value : 0x4a0;
        break;
    case 0x776e6977:  // "winw"
        g_view->m_worldWnd->m_maxViewSize.cx = value < 0x20a0 ? value : 0x2090;
        break;
    case 0x63657678:  // "xvec"
        ((Vehicle*)m_targ)->m_velocityX = value;
        break;
    case 0x63657679:  // "yvec"
        ((Vehicle*)m_targ)->m_velocityY = value;
        break;
    // OBJP is stored on the OWNER, not on TARG (it is a spare object-pointer slot per object).
    case 0x706a626f:  // "objp"
        m_owner->m_value1e = (Object*)value;
        break;
    // NORN makes the given creature the selected one (the creature the player is looking after).
    case 0x6e726f6e:  // "norn"
        g_doc->SelectCreature((Object*)value, TRUE);
        break;
    case 0x73616c63:  // "clas"
        m_targ->m_classifier = value;
        break;
    case 0x72747461:  // "attr"
        m_targ->m_attributes = (BYTE)value;
        break;
    case 0x76746361:  // "actv"
        m_targ->m_value22 = (BYTE)value;
        break;
    case 0x73766f6d:  // "movs"
        m_targ->m_movementStatus = (BYTE)value;
        break;
    case 0x79626162:  // "baby"
        ((Creature*)m_targ)->m_child = value;
        break;
    default:
        SyntaxError("Lvalue");
        break;
    }
}

// In plain words: SYS: commands that act on the game itself: open a world, move the camera, change the
// ground level, send a menu command, move / raise the main window, quit, outline a rectangle, follow TARG.
// 0x00418f10: SYS: commands (world file, camera, ground level, menu command, frame position, abort / quit).
void Macro::SystemCommand()
{
    DWORD token = *(DWORD*)m_ip;
    m_ip += 5;
    switch (token) {
    case 'dlrw': {  // wrld: open a world file
        char name[100];
        ReadString(name);
        g_app->OpenDocumentFile(name);
        return;
    }
    case 'armc': {  // cmra x y
        g_view->SuspendFollowing(TRUE);
        int x = ReadValue();
        int y = ReadValue();
        g_view->m_worldWnd->JumpTo(x, y);
        return;
    }
    case 'dnrg': {  // grnd column level
        int column = ReadValue();
        int level = ReadValue();
        // REVIEW-BUG R-GC-10: the column is not range-checked, so a bad value writes outside the ground table.
        g_mapData->m_ground[column] = level;
        return;
    }
    case 'dnmc':  // cmnd id: a menu command to the main frame
        SendMessage(g_mainFrame->m_hWnd, WM_COMMAND, ReadValue(), 0);
        return;
    // REVIEW-BUG R-GC-11: MoveWindow wants a width and a height, but it is given the right and bottom edges
    // (left + width, top + height). Whenever left or top is not 0, the window comes out larger than asked.
    case 'sopw': {  // wpos left top width height
        int left = ReadValue();
        int top = ReadValue();
        int right = left + ReadValue();
        int bottom = top + ReadValue();
        if (right > GetSystemMetrics(SM_CXSCREEN))
            right = GetSystemMetrics(SM_CXSCREEN);
        if (bottom > GetSystemMetrics(SM_CYSCREEN))
            bottom = GetSystemMetrics(SM_CYSCREEN);
        g_mainFrame->MoveWindow(left, top, right, bottom, TRUE);
        return;
    }
    case 'potw':  // wtop
        SetForegroundWindow(g_mainFrame->m_hWnd);
        return;
    case 'tiuq':  // quit
        SendMessage(g_mainFrame->m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
        return;
    case 'tide': {  // edit left top right bottom: the outlined rectangle
        int left = ReadValue();
        int top = ReadValue();
        int right = ReadValue();
        int bottom = ReadValue();
        CWorldWnd* world = g_view->m_worldWnd;
        world->m_dirty.left = left;
        world->m_dirty.top = top;
        world->m_dirty.right = right;
        world->m_dirty.bottom = bottom;
        RECT view = g_view->m_worldWnd->m_viewRect;
        g_view->m_worldWnd->RedrawRect(view.left, view.top, view.right, view.bottom);
        return;
    }
    case 'tmac':  // camt: the camera on TARG
        g_view->SuspendFollowing(TRUE);
        g_view->m_worldWnd->JumpToObject(m_targ);
        return;
    // REVIEW-QUIRK R-GC-12: ABRT (abort) does exactly the same as QUIT: it closes the whole game.
    case 'trba':  // abrt
        SendMessage(g_mainFrame->m_hWnd, WM_COMMAND, ID_APP_EXIT, 0);
        return;
    }
    SyntaxError("'sys:' command");
}

// In plain words: NEW: creates objects. The four characters after the kind name the sprite file
// (for example "toys"), stored as a raw 4-character token rather than a [string].
// 0x00419230: NEW: commands. The object kinds take the sprite file name (the four characters after the kind) and
// set TARG to the new object; GENE crosses two genomes into a variable; PART adds a part to TARG (a CompoundObject).
void Macro::NewCommand()
{
    DWORD token = *(DWORD*)m_ip;
    m_ip += 5;
    switch (token) {
    // Each case reads its numeric arguments with ReadValue in script order, then creates the object and makes
    // it TARG so the following commands can set it up.
    case 'dbkb': {  // bkbd file count index background colour1 colour2 textX textY
        int file = *(int*)m_ip;
        m_ip += 5;
        int count = ReadValue();
        int index = ReadValue();
        int background = ReadValue();
        int colour1 = ReadValue();
        int colour2 = ReadValue();
        int textX = ReadValue();
        int textY = ReadValue();
        // count = number of sprite images, index = the first image in the file.
        m_targ = new Blackboard(file, index, count, (BYTE)background, (BYTE)colour1, (BYTE)colour2, (BYTE)textX, (BYTE)textY);
        return;
    }
    case 'aerc': {  // crea moniker sex
        DWORD moniker = ReadValue();
        int sex = ReadValue();
        m_targ = new Creature(moniker, sex);
        return;
    }
    case 'lchv': {  // vhcl file count index
        int file = *(int*)m_ip;
        m_ip += 5;
        int count = ReadValue();
        int index = ReadValue();
        m_targ = new Vehicle(file, index, count);
        return;
    }
    case 'eneg': {  // gene mother father variable
        DWORD mother = ReadValue();
        DWORD father = ReadValue();
        DWORD variable = *(DWORD*)m_ip;
        m_ip += 5;
        SetVariable(variable, CGenome::Crossover(mother, father));
        return;
    }
    case 'ntbc': {  // cbtn file count index plane
        int file = *(int*)m_ip;
        m_ip += 5;
        int count = ReadValue();
        int index = ReadValue();
        int plane = ReadValue();
        m_targ = new CallButton(file, index, count, 0, 0, plane);
        return;
    }
    case 'necs': {  // scen file count pose plane
        int file = *(int*)m_ip;
        m_ip += 5;
        int count = ReadValue();
        int pose = ReadValue();
        int plane = ReadValue();
        m_targ = new Scenery(file, count, (BYTE)pose, 0, 0, plane);
        return;
    }
    case 'pmoc': {  // comp file count index locked
        int file = *(int*)m_ip;
        m_ip += 5;
        int count = ReadValue();
        int index = ReadValue();
        int locked = ReadValue();
        m_targ = new CompoundObject(file, index, count, locked);
        return;
    }
    case 'pmis': {  // simp file count index plane locked
        int file = *(int*)m_ip;
        m_ip += 5;
        int count = ReadValue();
        int index = ReadValue();
        int plane = ReadValue();
        int locked = ReadValue();
        // 0x2000000 = classifier family 2 (simple objects), and 0xff = default values; see SimpleObject.
        m_targ = new SimpleObject(file, index, count, locked, 0, 0, plane, 0, 0x2000000, 0xff, 0xff, 0xff, 0);
        return;
    }
    case 'tfil': {  // lift file count index
        int file = *(int*)m_ip;
        m_ip += 5;
        int count = ReadValue();
        int index = ReadValue();
        m_targ = new Lift(file, index, count);
        return;
    }
    // Adds part number `part` to TARG (a compound object) at offset dx, dy from part 0, and selects it.
    case 'trap': {  // part index dx dy pose plane
        int part = ReadValue();
        int dx = ReadValue();
        int dy = ReadValue();
        int pose = ReadValue();
        int plane = ReadValue();
        ((CompoundObject*)m_targ)->AddPart(part, dx, dy, (BYTE)pose, plane);
        m_part = part;
        return;
    }
    }
    SyntaxError("'new:' command");
}

// In plain words: DDE: commands, used by scripts that the kit applets send through DDE. They either change the
// game (PUTB, HATC / NEGG / DIED / LIVE score counters, PANC) or append a text reply to m_output.
// REVIEW-BUG R-GC-13: none of the replies checks the size of the output buffer (0x1000 bytes from
// DdeTopic::RunMacro). GETB OVVD with many creatures, SCRP with a long script, or several replies in one
// request can write past the end of the buffer.
// 0x004185d0: DDE: commands, the replies to a DDE request (ExecuteToBuffer). GETB fills m_output and sets
// m_outputLength to its length + 1; the others append "...|" at m_output and move it on.
void Macro::DdeCommand()
{
    DWORD token = *(DWORD*)m_ip;
    m_ip += 5;
    switch (token) {
    // PUTB [text] DATA stores the creature's register text; PUTB [text] CNAM sets its name (string 1).
    case 'btup': {  // putb [text] data / cnam
        char text[256];
        ReadString(text);
        DWORD what = *(DWORD*)m_ip;
        m_ip += 5;
        if (what == 'atad')
            ((Creature*)m_targ)->SetRegisterText(text);
        else if (what == 'manc')
            ((Creature*)m_targ)->m_register.m_strings[1] = text;
        return;
    }
    // GETB replaces the whole buffer with one block of data about TARG (or about every creature).
    case 'bteg': {  // getb ovvd / data / monk / cnam / ctim
        DWORD what = *(DWORD*)m_ip;
        m_ip += 5;
        switch (what) {
        case 'dvvo':  // every creature's status, '&' separated
            m_outputLength = 0;
            *m_output = '\0';
            for (int i = 0; i < g_population.GetSize(); i++) {
                if (m_outputLength != 0) {
                    strcat(m_output, "&");
                    m_outputLength++;
                }
                m_outputLength += ((Creature*)g_population[i])->GetStatusText(m_output);
            }
            m_outputLength = strlen(m_output) + 1;
            break;
        case 'atad': {  // the register strings, '|' terminated
            char* out = m_output;
            *out = '\0';
            for (int i = 0; i < 10; i++) {
                strcat(out, ((Creature*)m_targ)->m_register.m_strings[i]);
                strcat(out, "|");
            }
            m_outputLength = strlen(out) + 1;
            break;
        }
        case 'knom':
            wsprintf(m_output, "%lx", ((Creature*)m_targ)->m_moniker);
            m_outputLength = strlen(m_output) + 1;
            break;
        case 'manc':
            strcpy(m_output, ((Creature*)m_targ)->m_register.m_strings[1]);
            m_outputLength = strlen(m_output) + 1;
            break;
        // REVIEW-QUIRK R-GC-14: 600 ticks are one game MINUTE (see the HOUR and MINS values in ReadValue), so this
        // actually shows hours:minutes. Only the second field gets a leading zero (" 1:05"). It also adds
        // length + 2 to m_outputLength, where every other reply sets strlen + 1: the reply is one byte too long.
        case 'mitc': {  // the age as minutes:seconds
            int seconds = ((Creature*)m_targ)->m_ageTicks / 600;
            int length = wsprintf(m_output, "%2d:%2d", seconds / 60, seconds % 60);
            if (m_output[length - 2] == ' ')
                m_output[length - 2] = '0';
            m_outputLength += length + 2;
            break;
        }
        }
        return;
    }
    // Score counters (index 0 hatched, 1 eggs laid, 2 died, 3 alive), shown in the score window.
    case 'ctah':  // hatc
        theScore->Add(0, 1);
        theScore->Notify();
        return;
    case 'cnap':  // panc
        // PANC: the camera jumps to the selected creature.
        g_view->SuspendFollowing(TRUE);
        g_view->m_worldWnd->JumpToPointer();
        return;
    case 'drow': {  // word index: the blackboard word id and text
        Blackboard* board = (Blackboard*)m_targ;
        int index = ReadValue();
        int length = wsprintf(m_output, "%d|", board->m_wordIds[index]);
        m_output += length;
        m_outputLength += length;
        char* word = board->m_words[index];
        strcpy(m_output, word);
        length = strlen(word);
        m_output += length;
        *m_output = '|';
        m_output++;
        m_outputLength += length + 1;
        return;
    }
    case 'deid':  // died
        theScore->Add(2, 1);
        theScore->Notify();
        return;
    // The 14 numbers are the selected creature's gene counts by gene type, for the Genetics kit.
    // (g_pointer is assumed to be a creature here.)
    case 'eneg':  // gene: the selected creature's gene counts
        if (g_pointer != NULL) {
            int counts[14];
            ((Creature*)g_pointer)->GetGeneCounts(counts);
            for (int i = 0; i < 14; i++) {
                int length = wsprintf(m_output, "%d|", counts[i]);
                m_output += length;
                m_outputLength += length;
            }
        }
        return;
    // Used by the Science kit to draw the brain's lobes. Bytes are written raw, not as text.
    case 'ebol': {  // lobe: the count, then x, y, width, height and flags of each lobe as bytes, then 0xff (length count * 4 + 1)
        CBrain* brain = ((Creature*)m_targ)->m_brain;
        int count = brain->m_lobeCount;
        *m_output = (char)count;
        m_output++;
        for (int i = 0; i < count; i++) {
            Lobe* lobe = &brain->m_lobes[i];
            *m_output = (char)lobe->m_x;
            m_output++;
            *m_output = (char)lobe->m_y;
            m_output++;
            *m_output = (char)lobe->m_width;
            m_output++;
            *m_output = (char)lobe->m_height;
            m_output++;
            *m_output = (char)lobe->m_neuronGene.m_flags;
            m_output++;
        }
        *m_output = (char)0xff;
        // REVIEW-BUG R-GC-15: each lobe writes 5 bytes (x, y, width, height, flags), plus the count byte and the
        // 0xff end marker, but the reported length is count * 4 + 1. The reply is cut short, and ExecuteToBuffer then
        // overwrites the last byte it thinks belongs to the reply with a 0, inside the lobe data.
        m_outputLength = count * 4 + 1;
        return;
    }
    case 'ggen':  // negg
        theScore->Add(1, 1);
        theScore->Notify();
        return;
    case 'evil':  // live
        theScore->Add(3, 1);
        theScore->Notify();
        return;
    // Describes one neuron of the brain (the Science kit's neuron view).
    case 'llec': {  // cell lobe neuron type
        int lobe = ReadValue();
        int neuron = ReadValue();
        int type = ReadValue();
        ((Creature*)m_targ)->m_brain->GetNeuronInfo(lobe, neuron, type, m_output);
        int length = strlen(m_output);
        m_output += length;
        m_outputLength += length;
        return;
    }
    // Builds the script id from family, genus, species and event, and replies with that script's text.
    case 'prcs': {  // scrp family genus species event: the script text
        DWORD id = ReadValue() << 24;
        id |= ReadValue() << 16;
        id |= ReadValue() << 8;
        id |= ReadValue();
        char* text = FindScript(id);
        int length = 0;
        if (text != NULL) {
            strcpy(m_output, text);
            length = strlen(text);
            m_output += length;
        }
        *m_output = '|';
        m_output++;
        m_outputLength += length + 1;
        return;
    }
    case 'stup': {  // puts [text]
        char text[256];
        ReadString(text);
        strcpy(m_output, text);
        int length = strlen(text);
        m_output += length;
        *m_output = '|';
        m_output++;
        m_outputLength += length + 1;
        return;
    }
    // Width and height are single characters (bytes) in the script, each followed by a separator.
    // The picture is saved to temp.spr in the game folder so the kit can load it.
    case 'tcip': {  // pict w h: a picture of TARG saved as temp.spr; replies with its path
        BYTE width = *m_ip;
        m_ip += 2;
        BYTE height = *m_ip;
        m_ip += 2;
        CString path = g_app->GetPath(0, TRUE);
        path += "temp.spr";
        if (!g_doc->SaveObjectPicture(width, height, m_targ, path)) {
            *m_output = '\0';
            m_outputLength = 0;
        } else {
            strcpy(m_output, path);
            m_outputLength = strlen(m_output) + 1;
        }
        return;
    }
    case 'vtup': {  // putv value
        int length = wsprintf(m_output, "%d|", ReadValue());
        m_output += length;
        m_outputLength += length;
        return;
    }
    }
    SyntaxError("'dde:' command");
}

// In plain words: reads the next value from the script. It may be a literal number, a variable, or a
// four-letter name that asks the game for something (TARG's position, a creature's drive, the time of day,
// the number of objects of a kind...). Object references are returned as raw pointers cast to int.
// 0x004176c0: the next value of the script: a number (optionally negative; the character after it is consumed),
// a variable, or a four-character rvalue (object, creature, world and time properties; most are 0 without TARG).
int Macro::ReadValue()
{
    // Anything whose first character is at or below '9' is treated as a number (digits and '-').
    // REVIEW-QUIRK R-GC-16: the digit loops accept any character >= '0' (letters too) as a digit, and stop at
    // (and swallow) the first character below '0', normally the separator. "12ab" would parse as a strange number.
    if (*m_ip <= '9') {
        int value;
        int c;
        if (*m_ip == '-') {
            m_ip++;
            value = '0' - *m_ip++;
            while ((c = *m_ip++) >= '0')
                value = value * 10 - c + '0';
        } else {
            value = *m_ip++ - '0';
            while ((c = *m_ip++) >= '0')
                value = value * 10 + c - '0';
        }
        return value;
    }
    int token = *(int*)m_ip;
    m_ip += 5;
    // See R-GC-08: the variable digit is not checked here either.
    if ((token & 0xffffff) == 0x726176)  // "var"
        return m_vars[(token >> 24) - '0'];
    if ((token & 0xffffff) == 0x76626f) {  // "obv"
        if (m_targ == NULL)
            return 0;
        return m_targ->m_objectVars[(token >> 24) - '0'];
    }
    switch (token) {
    // GND# is the number of ground-level columns (0x105 = 261 entries); GNDW (below) is their spacing, 32 pixels.
    case '#dng':  // gnd#
        return 0x105;
    // DRV!: the number of TARG's strongest drive (the 16 drives are needs such as hunger, pain, boredom).
    case '!vrd':  // drv!
        {
        Creature* creature = (Creature*)m_targ;
        // Family 4 = creature.
        if (creature == NULL || (creature->m_classifier & 0xff000000) != 0x4000000)
            return 0;
        int best = 0;
        int highest = -1;
        for (int i = 0; i < 16; i++) {
            if (creature->m_drives[i] > highest) {
                best = i;
                highest = creature->m_drives[i];
            }
        }
        return best;
    }
    case '_ti_':  // _it_
        return (int)m_it;
    case '#smr':  // rms#
        return g_mapData->m_roomCount;
    case 'bsop':  // posb
        if (m_targ == NULL)
            return 0;
        return m_targ->GetY() + m_targ->GetHeight();
    case 'bmil':  // limb
        if (m_targ == NULL)
            return 0;
        return m_targ->m_limits.bottom;
    case 'cexe':  // exec
        return (int)m_exec;
    case 'cevx':  // xvec
        if (m_targ == NULL)
            return 0;
        return ((Vehicle*)m_targ)->m_velocityX;
    case 'cevy':  // yvec
        if (m_targ == NULL)
            return 0;
        return ((Vehicle*)m_targ)->m_velocityY;
    case 'daed':  // dead
        if (m_targ == NULL)
            return 0;
        return ((Creature*)m_targ)->m_dead;
    // TOUC obj1 obj2: 1 if the two objects' rectangles overlap.
    // REVIEW-BUG R-GC-17: neither object is checked for NULL (for example TOUC with an empty TARG or a 0
    // variable): GetRect is called through a NULL pointer and the script crashes.
    case 'cuot':  // touc
        {
        RECT a, b;
        ((Object*)ReadValue())->GetRect(&a);
        ((Object*)ReadValue())->GetRect(&b);
        return WorldRectsOverlap(&a, &b) != 0;
    }
    // REVIEW-BUG R-GC-18: GEND reads OWNR as a creature with no check that it is one (or that OWNR is not NULL);
    // in a script owned by any other object it returns an unrelated byte.
    case 'dneg':  // gend
        return ((Creature*)m_owner)->m_sex;
    case 'dien':  // neid
        if (m_targ == NULL)
            return 0;
        return m_targ->GetCategory();
    // See R-GC-10: the column is not range-checked here either.
    case 'dnrg':  // grnd
        return g_mapData->m_ground[ReadValue()];
    case 'dniw':  // wind
        if (m_targ == NULL)
            return 0;
        {
            int y = m_targ->GetY();
            return g_mapData->GetBandValue(m_targ->GetX(), y);
        }
    case 'esop':  // pose
        if (m_targ == NULL)
            return 0;
        return m_targ->GetPose(m_part);
    case 'egac':  // cage
        if (m_targ == NULL)
            return 0;
        return ((Creature*)m_targ)->m_age;
    case 'hniw':  // winh
        return g_view->m_worldWnd->m_maxViewSize.cy;
    case 'grat':  // targ
        return (int)m_targ;
    case 'lmil':  // liml
        if (m_targ == NULL)
            return 0;
        return m_targ->m_limits.left;
    case 'htdw':  // wdth
        if (m_targ == NULL)
            return 0;
        return m_targ->GetWidth();
    // TOTL family genus species: how many live objects match (0 means "any" for that part of the classifier).
    case 'ltot':  // totl
        {
        int family = ReadValue();
        int genus = ReadValue();
        int species = ReadValue();
        DWORD mask = 0;
        if (family != 0)
            mask = 0xff000000;
        if (genus != 0)
            mask |= 0xff0000;
        if (species != 0)
            mask |= 0xff00;
        int count = 0;
        for (int i = 0; i < g_objects.GetSize(); i++) {
            Object* object = (Object*)g_objects[i];
            if ((object->m_classifier & mask) == (DWORD)(family << 24 | genus << 16 | species << 8) && object->m_alive)
                count++;
        }
        return count;
    }
    case 'lsop':  // posl
        if (m_targ == NULL)
            return 0;
        return m_targ->GetX();
    // ROOM n what: one edge of room n (0 left, 1 top, 2 right, 3 bottom) or, for any other value, its type.
    case 'moor':  // room
        {
        int room = ReadValue();
        int what = ReadValue();
        // REVIEW-BUG R-GC-19: only the upper bound is checked; a negative room number reads before the room table.
        if (room >= g_mapData->m_roomCount)
            return 0;
        switch (what) {
        case 0:
            return g_mapData->m_rooms[room].m_rect.left;
        case 1:
            return g_mapData->m_rooms[room].m_rect.top;
        case 2:
            return g_mapData->m_rooms[room].m_rect.right;
        case 3:
            return g_mapData->m_rooms[room].m_rect.bottom;
        default:
            return g_mapData->m_rooms[room].m_type;
        }
    }
    // CHEM n: the level of chemical n in TARG's bloodstream. The biochemistry object keeps one 2-byte record per
    // chemical starting at offset 8; the first byte is the concentration (0-255).
    // REVIEW-BUG R-GC-20: n is not range-checked (there are 256 chemicals); this also applies to DRIV below.
    case 'mehc':  // chem
        {
        int chemical = ReadValue();
        Creature* creature = (Creature*)m_targ;
        if (creature == NULL || (creature->m_classifier & 0xff000000) != 0x4000000)
            return 0;
        return *((BYTE*)creature->m_biochemistry + 8 + chemical * 2);
    }
    // TOKN xxxx: the raw 4-character token itself as a number (used for sound or file names).
    case 'nkot':  // tokn
        {
        int value = *(int*)m_ip;
        m_ip += 5;
        return value;
    }
    case 'morf':  // from
        return (int)m_from;
    case 'nron':  // norn
        return (int)g_pointer;
    // CAMN: TARG's age in game minutes (600 ticks each).
    case 'nmac':  // camn
        if (m_targ == NULL)
            return 0;
        return ((Creature*)m_targ)->m_ageTicks / 600;
    case 'ntta':  // attn
        return (int)m_it;
    case 'nsrv':  // vrsn
        return g_0043b064;
    // ASLP: whether TARG (a creature, accessed as its Skeleton base) is asleep; no check that it is a creature.
    case 'plsa':  // aslp
        if (m_targ == NULL)
            return 0;
        return ((Skeleton*)m_targ)->m_value115;
    case 'pjbo':  // objp
        return (int)m_owner->m_value1e;
    case 'pmub':  // bump
        if (m_targ == NULL)
            return 0;
        return ((Vehicle*)m_targ)->m_bumps;
    case 'pmet':  // temp
        if (m_targ == NULL)
            return 0;
        {
            int y = m_targ->GetY();
            return g_mapData->GetAirValue(m_targ->GetX(), y);
        }
    case 'rmil':  // limr
        if (m_targ == NULL)
            return 0;
        return m_targ->m_limits.right;
    case 'ract':  // tcar
        if (m_targ == NULL)
            return 0;
        return (int)m_targ->m_carrier;
    case 'rocs':  // scor
        return theScore->Get(ReadValue());
    case 'rnwo':  // ownr
        return (int)m_owner;
    case 'rsop':  // posr
        if (m_targ == NULL)
            return 0;
        return m_targ->GetX() + m_targ->GetWidth();
    case 'rrac':  // carr
        return (int)m_owner->m_carrier;
    case 'rtta':  // attr
        if (m_targ == NULL)
            return 0;
        return m_targ->m_attributes;
    case 'rtnp':  // pntr
        return (int)g_pointerTool;
    case 'salc':  // clas
        if (m_targ == NULL)
            return 0;
        return m_targ->m_classifier;
    // 600 ticks = 1 game minute, 36000 ticks = 1 game hour.
    case 'ruoh':  // hour
        return g_tickCount / 36000;
    // SNDS: (sound on + sound always) * 2, so 0 means the sound is off and a larger value means it is on.
    case 'sdns':  // snds
        return (g_view->m_soundOn + g_view->m_soundAlways) * 2;
    case 'scps':  // spcs
        if (m_targ == NULL)
            return 0;
        return (m_targ->m_classifier >> 8) & 0xff;
    case 'sung':  // gnus
        if (m_targ == NULL)
            return 0;
        return (m_targ->m_classifier & 0xff0000) >> 16;
    case 'snim':  // mins
        return g_tickCount / 600 % 60;
    case 'thgh':  // hght
        if (m_targ == NULL)
            return 0;
        return m_targ->GetHeight();
    case 'svom':  // movs
        if (m_targ == NULL)
            return 0;
        return m_targ->m_movementStatus;
    case 'tmil':  // limt
        if (m_targ == NULL)
            return 0;
        return m_targ->m_limits.top;
    // EDIT: the object currently held for editing (the free / edit object).
    case 'tide':  // edit
        return (int)g_freeObject;
    case 'vird':  // driv
        {
        int drive = ReadValue();
        Creature* creature = (Creature*)m_targ;
        if (creature == NULL || (creature->m_classifier & 0xff000000) != 0x4000000)
            return 0;
        return creature->m_drives[drive];
    }
    case 'tsop':  // post
        if (m_targ == NULL)
            return 0;
        return m_targ->GetY();
    case 'wdng':  // gndw
        return 0x20;
    case 'vtca':  // actv
        if (m_targ == NULL)
            return 0;
        return m_targ->m_value22;
    case 'wniw':  // winw
        return g_view->m_worldWnd->m_maxViewSize.cx;
    case 'ybab':  // baby
        if (m_targ == NULL)
            return 0;
        return ((Creature*)m_targ)->m_child;
    case 'ylmf':  // fmly
        if (m_targ == NULL)
            return 0;
        return m_targ->m_classifier >> 24;
    }
    SyntaxError("Rvalue");
    return 0;
}

// In plain words: the interpreter loop. It reads one 4-character command at a time and executes it. Commands
// that finish at once ("instant": setting values, jumps, sending stimuli) let the loop continue; commands that
// take game time (WAIT, OVER, APPR, POSE, MVTO, ...) end this tick's turn, and the script resumes from that
// point next tick. Commands that must keep waiting step m_ip back by 5 so they run again next tick.
// m_toBuffer (set for DDE requests, and by INST) means "never yield": the script runs to the end in one go.
// The stack m_stack holds return positions and loop state as offsets into the script text.
// 0x00419910: the CAOS interpreter. It runs commands until one that takes time (or ends the script); with m_toBuffer
// it keeps going. Instant commands set `instant`. An exception aborts with ScriptException's message box.
void Macro::Run()
{
    try {
        for (;;) {
            BOOL instant = FALSE;
            DWORD token = *(DWORD*)m_ip;
            m_ip += 5;
            switch (token) {
            // SAY# n: TARG (a creature) speaks vocabulary word n.
            case '#yas':
                ((Creature*)m_targ)->SayWord(ReadValue());
                instant = TRUE;
                break;
            // SND# TACT/SIGN/WRIT/SHOU n: sends a simple stimulus n to creatures touching / hearing / one creature /
            // seeing OWNR. (Stimuli are what teach the creatures' brains and change their chemistry.)
            case '#mts': {
                DWORD kind = *(DWORD*)m_ip;
                m_ip += 5;
                switch (kind) {
                case 'tcat':
                    StimulateCreaturesTouching(m_owner, ReadValue());
                    break;
                case 'ngis':
                    StimulateCreaturesThatHear(m_owner, ReadValue());
                    break;
                case 'tirw': {
                    Object* creature = (Object*)ReadValue();
                    StimulateCreature(m_owner, creature, ReadValue());
                    break;
                }
                case 'uohs':
                    StimulateCreaturesThatSee(m_owner, ReadValue());
                    break;
                }
                instant = TRUE;
                break;
            }
            case ':dbb':
                BlackboardCommand();
                instant = TRUE;
                break;
            // SAY$ [text]: TARG speaks a free-form sentence in a speech bubble.
            case '$yas': {
                char text[32];
                ReadString(text);
                ((Creature*)m_targ)->Speak(text);
                instant = TRUE;
                break;
            }
            // AIM: n: which part of its target the creature reaches for.
            case ':mia':
                ((Creature*)m_targ)->m_targetPart = ReadValue();
                instant = TRUE;
                break;
            case ':edd':
                DdeCommand();
                break;
            case ':sys':
                SystemCommand();
                break;
            case ':ppa':
                AppCommand();
                break;
            case ':wen':
                NewCommand();
                break;
            // APPR / APPR (uppercase) is self-modifying code: the first time "appr" runs it starts the creature walking
            // and rewrites the token in the script to "APPR"; "APPR" then repeats every tick until the creature's foot is
            // within 55 (0x37) pixels of its target, and finally writes "appr" back so the script can run again later.
            case 'RPPA': {  // approach: until near the target, then appr (walk on)
                Creature* creature = (Creature*)m_targ;
                if (abs(creature->m_footX - creature->m_targetX) < 0x37) {
                    memcpy(m_ip - 5, "appr", 4);
                    creature->m_animation[0] = '\0';
                    creature->m_animCursor = creature->m_animation;
                } else {
                    m_ip -= 5;
                }
                break;
            }
            case 'rppa':
                ((Creature*)m_targ)->StartGait();
                m_ip -= 5;
                memcpy(m_ip, "APPR", 4);
                break;
            // KNOB n m: hotspot function n of TARG (a compound object, e.g. a machine with buttons) triggers event m.
            case 'bonk': {
                int function = ReadValue();
                ((CompoundObject*)m_targ)->m_hotspotFunctions[function] = ReadValue();
                instant = TRUE;
                break;
            }
            // DREA n: how many instincts the creature should process while dreaming (sleep).
            case 'aerd':
                ((Creature*)m_targ)->m_instinctsToProcess = ReadValue();
                instant = TRUE;
                break;
            // SNDC / SNDL: play a sound that follows the object (L = looping); SNDE: play once; SNDQ: play after a
            // delay; SNDV: the same as SNDE with the name given as a [string].
            case 'cdns': {
                DWORD id = *(DWORD*)m_ip;
                m_ip += 5;
                m_targ->PlayControlledSound(id, FALSE);
                instant = TRUE;
                break;
            }
            case 'ldns': {
                DWORD id = *(DWORD*)m_ip;
                m_ip += 5;
                m_targ->PlayControlledSound(id, TRUE);
                instant = TRUE;
                break;
            }
            case 'edns': {
                DWORD id = *(DWORD*)m_ip;
                m_ip += 5;
                m_targ->PlaySound(id, 0);
                instant = TRUE;
                break;
            }
            case 'qdns': {
                DWORD id = *(DWORD*)m_ip;
                m_ip += 5;
                m_targ->PlaySound(id, ReadValue());
                instant = TRUE;
                break;
            }
            case 'vdns': {  // the sound name as a string
                char text[32];
                ReadString(text);
                DWORD id = 0;
                // Packs the first four characters into a token, the same as the 4-character sound names elsewhere.
                // REVIEW-BUG R-GC-21: if the string is shorter than 3 characters, text[3] (and maybe text[2]) are
                // uninitialised stack bytes after the terminator; the sound id then contains garbage.
                for (int i = 3; i >= 0; i--)
                    id = id * 0x100 + text[i];
                m_targ->PlaySound(id, 0);
                instant = TRUE;
                break;
            }
            // STPC stops the object's controlled (looping) sound; FADE fades it out.
            case 'cpts':
                m_targ->StopSound(0);
                instant = TRUE;
                break;
            case 'edaf':
                m_targ->StopSound(1);
                instant = TRUE;
                break;
            // PLDS name: preload a sound so it plays without a delay later, but only if TARG is visible.
            // REVIEW-BUG R-GC-22: when TARG is not visible, the sound name is NOT skipped. The next loop then reads the
            // four-letter sound name as if it were a command: usually a "syntax error" box and the script is killed,
            // or a stray command if the name happens to match one.
            case 'sdlp':
                if (m_targ->GetVisibility()) {
                    DWORD id = *(DWORD*)m_ip;
                    m_ip += 5;
                    g_soundManager->Preload(id);
                }
                instant = TRUE;
                break;
            // GSUB label: call a subroutine. The return position goes on the stack; the matching "SUBR label" is found
            // by scanning the script from the top. m_loopCount / m_loopStart cache the last label found, so a repeated
            // call to the same subroutine skips the scan (these two fields are only used for this).
            // REVIEW-BUG R-GC-23: the stack (20 entries) is never checked: deep or runaway GSUB / LOOP / REPS / ENUM
            // nesting writes past m_stack into the macro's variables and registers, and RETN without GSUB reads below it.
            case 'busg': {
                *m_sp++ = m_ip + 5 - m_script;
                DWORD label = *(DWORD*)m_ip;
                m_ip += 5;
                if (m_loopCount == (int)label) {
                    m_ip = m_loopStart;
                } else {
                    m_ip = m_script;
                    DWORD found;
                    // REVIEW-BUG R-GC-24: if there is no SUBR with this label, the scan runs off the end of the script into
                    // whatever memory follows, until it crashes or finds the bytes "subr" somewhere.
                    do {
                        while (*(DWORD*)m_ip++ != 'rbus')
                            ;
                        m_ip += 4;
                        found = *(DWORD*)m_ip;
                        m_ip += 5;
                    } while (label != found);
                    m_loopCount = label;
                    m_loopStart = m_ip;
                }
                instant = TRUE;
                break;
            }
            // Reaching a SUBR label, ENDM or STOP ends the script. (So subroutines are written after the main code.)
            // m_ip is left on the token, so running the macro again just ends again.
            case 'rbus':
            case 'mdne':
            case 'pots':
                m_ip -= 5;
                RemoveFromRunning();
                return;
            // RETN: return from GSUB to the saved position.
            case 'nter':
                m_sp--;
                m_ip = m_script + *m_sp;
                instant = TRUE;
                break;
            // EXEC [a] [b]: the arguments are read and ignored; the command does nothing (but still uses up the tick).
            case 'cexe': {
                char a[32];
                char b[128];
                ReadString(a);
                ReadString(b);
                break;
            }
            // PRLD and ANIM pass the rest of the line to TARG, which parses the animation string itself and returns
            // where the script continues.
            case 'dlrp':
                m_ip = m_targ->TouchAnimation(m_ip, m_part);
                instant = TRUE;
                break;
            case 'mina':
                m_ip = m_targ->SetAnimation(m_ip, m_part);
                break;
            // TOUC: the creature reaches out to touch its target; 0 = still reaching (repeat next tick), -1 = gave up.
            case 'cuot': {
                int result = ((Skeleton*)m_targ)->ReachForTarget(FALSE);
                if (result == 0) {
                    m_ip -= 5;
                } else if (result == -1) {
                    ((Creature*)m_targ)->ClearAction();
                    RemoveFromRunning();
                    return;
                }
                break;
            }
            // POIN: like TOUC but only points at the target.
            case 'niop':
                if (((Skeleton*)m_targ)->ReachForTarget(TRUE) == 0)
                    m_ip -= 5;
                break;
            // DONE: the creature's current action has finished. If it was a voluntary action (chosen by its brain),
            // the decision neuron in lobe 6 is cleared so the brain picks again; an involuntary action is just ended.
            case 'enod': {
                Creature* creature = (Creature*)m_targ;
                if (creature->m_involuntary < 0) {
                    creature->m_brain->SetNeuronOutput(6, creature->m_action, 0);
                    creature->m_actionBoost = 0;
                } else {
                    creature->m_involuntary = -1;
                }
                instant = TRUE;
                break;
            }
            // IMPT n: how strongly the creature is pushed to keep doing the current action.
            case 'tpmi':
                ((Creature*)m_targ)->m_actionBoost = ReadValue();
                instant = TRUE;
                break;
            // TELE x y: teleports every creature that TARG (a vehicle such as a lift) is carrying.
            case 'elet': {  // moves the creatures TARG carries
                int x = ReadValue();
                int y = ReadValue();
                for (int i = 0; i < g_creatures.GetSize(); i++) {
                    Object* creature = (Object*)g_creatures[i];
                    if (creature->m_carrier == m_targ) {
                        // movementStatus 2 = being moved by a script, so the move ignores the room boundaries; 0 = free again.
                        creature->m_carrier = NULL;
                        creature->m_movementStatus = 2;
                        creature->RecalcLimits();
                        creature->MoveToAndRedraw(x, y);
                        creature->m_movementStatus = 0;
                        creature->RecalcLimits();
                        if (creature == g_pointer) {
                            g_view->m_worldWnd->SmoothToPointer();
                            if (g_creatureDialog != NULL)
                                g_creatureDialog->Refresh();
                        }
                    }
                }
                instant = TRUE;
                break;
            }
            // MCRT x y: teleports TARG itself.
            case 'trcm': {
                int x = ReadValue();
                int y = ReadValue();
                m_targ->m_carrier = NULL;
                m_targ->m_movementStatus = 2;
                m_targ->RecalcLimits();
                m_targ->MoveToAndRedraw(x, y);
                m_targ->m_movementStatus = 0;
                m_targ->RecalcLimits();
                instant = TRUE;
                break;
            }
            // MVTO x y and MVBY dx dy: move TARG to / by a position.
            case 'otvm': {
                int x = ReadValue();
                m_targ->MoveToAndRedraw(x, ReadValue());
                break;
            }
            case 'ybvm': {
                int dx = ReadValue();
                m_targ->MoveByAndRedraw(dx, ReadValue());
                break;
            }
            // FIRE x y n and TRIG lobe neuron n: poke values into the creature's brain directly.
            case 'erif': {
                int x = ReadValue();
                int y = ReadValue();
                int value = ReadValue();
                ((Creature*)m_targ)->m_brain->SetNeuronStateAt(x, y, value);
                instant = TRUE;
                break;
            }
            case 'girt': {
                int lobe = ReadValue();
                int neuron = ReadValue();
                int value = ReadValue();
                ((Creature*)m_targ)->m_brain->SetNeuronOutput(lobe, neuron, (BYTE)value);
                instant = TRUE;
                break;
            }
            // DOIF a op b: the two-letter operator is read as a 16-bit value (EQ NE GT LT GE LE, and BT / BF meaning
            // "these bits are set / clear"). If the condition is false, skip forward to the matching ELSE or ENDI,
            // counting nested DOIFs.
            // REVIEW-QUIRK R-GC-25: the skip searches byte by byte, not token by token, so the letters "endi", "else" or
            // "doif" inside a [string] or a 4-character name also match, and there is no end-of-script check: an
            // unterminated DOIF runs off the end of the script.
            case 'fiod': {
                int a = ReadValue();
                int op = *(short*)m_ip;
                m_ip += 3;
                int b = ReadValue();
                if (!((op == 'qe' && a == b) || (op == 'en' && a != b) || (op == 'tg' && a > b) || (op == 'tl' && a < b) || (op == 'eg' && a >= b) || (op == 'el' && a <= b) || (op == 'tb' && (a & b) != 0) || (op == 'fb' && (a & b) == 0))) {  // skip to the matching else / endi
                    int depth = 1;
                    do {
                        while (*(DWORD*)m_ip != 'idne' && *(DWORD*)m_ip != 'esle' && *(DWORD*)m_ip != 'fiod')
                            m_ip++;
                        DWORD found = *(DWORD*)m_ip;
                        if (found == 'fiod')
                            depth++;
                        else if (found == 'idne' || (depth == 1 && found == 'esle'))
                            depth--;
                        m_ip += 5;
                    } while (depth > 0);
                }
                instant = TRUE;
                break;
            }
            // Reaching ELSE means the DOIF branch ran: skip the else-branch to the matching ENDI.
            case 'esle': {  // the doif part ran: skip to the matching endi
                int depth = 1;
                do {
                    while (*(DWORD*)m_ip != 'idne' && *(DWORD*)m_ip != 'fiod')
                        m_ip++;
                    DWORD found = *(DWORD*)m_ip;
                    if (found == 'fiod')
                        depth++;
                    else if (found == 'idne')
                        depth--;
                    m_ip += 5;
                } while (depth > 0);
                instant = TRUE;
                break;
            }
            case 'idne':
                instant = TRUE;
                break;
            // LOOP ... UNTL a op b: remember the loop start; UNTL jumps back while the condition is false.
            case 'pool':
                *m_sp++ = m_ip - m_script;
                instant = TRUE;
                break;
            case 'ltnu': {
                int a = ReadValue();
                int op = *(short*)m_ip;
                m_ip += 3;
                int b = ReadValue();
                m_sp--;
                if (!((op == 'qe' && a == b) || (op == 'en' && a != b) || (op == 'tg' && a > b) || (op == 'tl' && a < b) || (op == 'eg' && a >= b) || (op == 'el' && a <= b) || (op == 'tb' && (a & b) != 0) || (op == 'fb' && (a & b) == 0))) {
                    m_ip = m_script + *m_sp;
                    *m_sp = m_ip - m_script;
                    m_sp++;
                }
                instant = TRUE;
                break;
            }
            // EVER: the end of LOOP ... EVER, an endless loop. It peeks the loop start and jumps back.
            case 'reve':
                m_sp--;
                m_ip = m_script + *m_sp;
                *m_sp = m_ip - m_script;
                m_sp++;
                instant = TRUE;
                break;
            // REPS n ... REPE: repeat n times. The stack holds the loop start and the remaining count.
            // (A REPS 0 loop still runs its body once: REPE only checks after the first pass.)
            case 'sper': {
                int count = ReadValue();
                *m_sp++ = m_ip - m_script;
                *m_sp++ = count;
                instant = TRUE;
                break;
            }
            case 'eper': {
                int count = *--m_sp - 1;
                m_sp--;
                if (count >= 1) {
                    m_ip = m_script + *m_sp;
                    *m_sp = m_ip - m_script;
                    m_sp++;
                    *m_sp++ = count;
                }
                instant = TRUE;
                break;
            }
            // BASE n: TARG's base sprite image; POSE n: show image base + n (retried next tick until it can).
            case 'esab':
                m_targ->SetBasePose(ReadValue(), m_part);
                instant = TRUE;
                break;
            case 'esop': {
                char* start = m_ip;
                if (!m_targ->SetPose(ReadValue(), m_part))
                    m_ip = start - 5;
                break;
            }
            // OVER: wait until TARG's current animation has finished.
            case 'revo':
                if (!m_targ->IsAnimationDone(m_part))
                    m_ip -= 5;
                break;
            // MATE: TARG (if a creature) mates. "f**k" is accepted as a synonym (see Censor).
            case 'etam':
            case 'k**f':
                if ((m_targ->m_classifier & 0xff000000) == 0x4000000)
                    ((Creature*)m_targ)->Mate();
                instant = TRUE;
                break;
            // SNDF OFF_/ON__/FORE/CONS: the game's sound setting.
            case 'fdns': {
                DWORD mode = *(DWORD*)m_ip;
                m_ip += 5;
                switch (mode) {
                case '_ffo':
                    g_view->SoundOff();
                    break;
                case '__no':
                    g_view->SoundOn();
                    break;
                case 'erof':
                    g_view->SoundForeground();
                    break;
                case 'snoc':
                    g_view->SoundAlways();
                    break;
                }
                instant = TRUE;
                break;
            }
            // TARG obj: change the target object (ignored if the value is 0 / NULL).
            case 'grat': {
                Object* object = (Object*)ReadValue();
                if (object != NULL)
                    m_targ = object;
                instant = TRUE;
                break;
            }
            // DBUG, DBGV and DBGM: debug output. The text is formatted but never shown (the output was removed from the
            // released game).
            // REVIEW-QUIRK R-GC-26: DBUG also sets m_toBuffer, which switches the rest of the script into "never
            // yield" mode, the same as INST, for the rest of this run. That changes the script's timing, and any
            // command that waits (WAIT, OVER, ...) then spins without the world advancing.
            case 'gubd': {
                char text[32];
                wsprintf(text, "Debug: %d\n", ReadValue());
                m_toBuffer = TRUE;
                break;
            }
            case 'vgbd': {
                char text[32];
                wsprintf(text, "Debug Value: %d\n", ReadValue());
                break;
            }
            case 'mgbd': {
                char text[32];
                ReadString(text);
                instant = TRUE;
                break;
            }
            // MESG TACT/SIGN/WRIT/SHOU n: posts message n (activate, deactivate, hit, ...) to the objects touching /
            // hearing / named / seeing OWNR. Messages are queued and delivered later (see messages.cpp).
            case 'gsem': {
                DWORD kind = *(DWORD*)m_ip;
                m_ip += 5;
                switch (kind) {
                case 'tcat':
                    PostMessageToTouchingCreatures(m_owner, ReadValue(), 0, 0, 0);
                    break;
                case 'ngis':
                    PostMessageToCreaturesInEarshot(m_owner, ReadValue(), 0, 0, 0);
                    break;
                case 'tirw': {
                    Object* to = (Object*)ReadValue();
                    PostObjectMessage(m_owner, to, ReadValue(), 0, 0, 0);
                    break;
                }
                case 'uohs':
                    PostMessageToCreatures(m_owner, ReadValue(), 0, 0, 0);
                    break;
                }
                instant = TRUE;
                break;
            }
            // SPAS vehicle creature: message 4 to the vehicle, asking it to pick up that passenger.
            case 'saps': {
                Object* from = (Object*)ReadValue();
                PostObjectMessage(from, (Object*)ReadValue(), 4, 0, 0, 0);
                instant = TRUE;
                break;
            }
            // WALK: the creature starts walking.
            case 'klaw':
                ((Creature*)m_targ)->StartGait();
                break;
            // TICK n: TARG's timer: fires its timer script (event 9) every n ticks; 0 = off.
            case 'kcit':
                m_targ->m_value43 = ReadValue();
                m_targ->m_value3f = m_targ->m_value43;
                instant = TRUE;
                break;
            // KILL obj: removes the object from the world. If it is this script's owner, this macro has been deleted
            // along with it (KillOwnedBy), so return at once without touching any member.
            case 'llik': {
                Object* object = (Object*)ReadValue();
                BOOL self = m_owner == object;
                if (object != NULL)
                    object->Kill();
                if (self)
                    return;
                break;
            }
            // TOOL [name] [a] [b] n: installs a kit applet in the menu.
            case 'loot': {
                char name[32];
                char a[32];
                char b[64];
                ReadString(name);
                ReadString(a);
                ReadString(b);
                InstallApplet(name, a, b, ReadValue());
                g_mainFrame->SetAppletState(name, 1);
                break;
            }
            // CHEM n amount: adds to chemical n in a creature's bloodstream, capped at 255. Chemical 0 is "none".
            // REVIEW-QUIRK R-GC-27: only the low byte of amount is added, so a negative amount cannot reduce a level:
            // -1 is added as 255 and fills the chemical to the maximum instead. TARG is also not checked for NULL.
            case 'mehc': {
                int chemical = ReadValue();
                int amount = ReadValue();
                if ((m_targ->m_classifier & 0xff000000) == 0x4000000 && chemical != 0) {
                    BYTE* level = (BYTE*)((Creature*)m_targ)->m_biochemistry + 8 + chemical * 2;
                    unsigned int value = *level + (amount & 0xff);
                    if (value > 0xfe)
                        value = 0xff;
                    *level = (BYTE)value;
                }
                instant = TRUE;
                break;
            }
            // SLIM: TARG goes back to normal movement inside its room limits.
            case 'mils':
                m_targ->m_movementStatus = 0;
                m_targ->RecalcLimits();
                instant = TRUE;
                break;
            // STIM TACT/SIGN/WRIT/SHOU [creature] significance input intensity features, then 4 chemical / amount pairs:
            // a full stimulus, as used for creature learning.
            case 'mits': {
                int kind = *(int*)m_ip;
                m_ip += 5;
                Object* to;
                if (kind == 'tirw')
                    to = (Object*)ReadValue();
                Stimulus stimulus;
                stimulus.m_significance = ReadValue();
                stimulus.m_input = ReadValue();
                stimulus.m_intensity = ReadValue();
                stimulus.m_features = ReadValue();
                for (int i = 0; i < 4; i++) {
                    stimulus.m_chemicals[i] = ReadValue();
                    stimulus.m_amounts[i] = ReadValue();
                }
                switch (kind) {
                case 'tcat':
                    stimulus.SendToCreaturesTouching(m_owner);
                    break;
                case 'ngis':
                    stimulus.SendToCreaturesThatHear(m_owner);
                    break;
                case 'tirw':
                    if (to != NULL)
                        stimulus.Post(m_owner, to);
                    break;
                case 'uohs':
                    stimulus.SendToCreaturesThatSee(m_owner);
                    break;
                }
                instant = TRUE;
                break;
            }
            // ENUM family genus species ... NEXT: run the body once for each matching object in the world, with TARG set
            // to it. The stack holds 4 entries: loop start, classifier, mask, index. 0 in a field means "any".
            // REVIEW-QUIRK R-GC-28: objects that are created or killed inside the body shift the global object list,
            // so the loop can skip an object or visit one twice.
            case 'mune': {
                int family = ReadValue();
                int genus = ReadValue();
                int species = ReadValue();
                DWORD classifier = family << 24 | genus << 16 | species << 8;
                DWORD mask = 0;
                if (family != 0)
                    mask = 0xff000000;
                if (genus != 0)
                    mask |= 0xff0000;
                if (species != 0)
                    mask |= 0xff00;
                int i;
                for (i = 0; i < g_objects.GetSize(); i++) {
                    Object* object = (Object*)g_objects[i];
                    if ((object->m_classifier & mask) == classifier && !object->IsBelowWorld())
                        break;
                }
                if (i < g_objects.GetSize()) {
                    m_targ = (Object*)g_objects[i];
                    *m_sp++ = m_ip - m_script;
                    *m_sp++ = classifier;
                    *m_sp++ = mask;
                    *m_sp++ = i;
                } else {
                    // No match: skip the body. REVIEW-QUIRK R-GC-29: this stops at the FIRST "next" found, byte by byte, so a
                    // nested ENUM inside the body makes it resume in the middle of the outer body.
                    while (*(DWORD*)m_ip != 'txen')
                        m_ip++;
                    m_ip += 5;
                }
                instant = TRUE;
                break;
            }
            // NEXT: move to the next matching object; when none is left, TARG goes back to OWNR.
            case 'txen': {
                int i = *--m_sp;
                DWORD mask = *--m_sp;
                DWORD classifier = *--m_sp;
                m_sp--;
                char* start = m_script + *m_sp;
                for (i++; i < g_objects.GetSize(); i++) {
                    Object* object = (Object*)g_objects[i];
                    if ((object->m_classifier & mask) == classifier && !object->IsBelowWorld())
                        break;
                }
                if (i < g_objects.GetSize()) {
                    m_targ = (Object*)g_objects[i];
                    m_ip = start;
                    *m_sp++ = start - m_script;
                    *m_sp++ = classifier;
                    *m_sp++ = mask;
                    *m_sp++ = i;
                } else {
                    m_targ = m_owner;
                }
                instant = TRUE;
                break;
            }
            // RTAR family genus species: TARG becomes a random matching object (NULL if none).
            case 'ratr': {  // a random object of the classifier
                int family = ReadValue();
                int genus = ReadValue();
                int species = ReadValue();
                DWORD classifier = family << 24 | genus << 16 | species << 8;
                DWORD mask = 0;
                if (family != 0)
                    mask = 0xff000000;
                if (genus != 0)
                    mask |= 0xff0000;
                if (species != 0)
                    mask |= 0xff00;
                int size = g_objects.GetSize();
                Object** found = new Object*[size];
                int count = 0;
                for (int i = 0; i < size; i++) {
                    Object* object = (Object*)g_objects[i];
                    if ((object->m_classifier & mask) == classifier && !object->IsBelowWorld())
                        found[count++] = (Object*)g_objects[i];
                }
                if (count != 0)
                    m_targ = found[rand() % count];
                else
                    m_targ = NULL;
                instant = TRUE;
                operator delete(found);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
                break;
            }
            // ROOM n left top right bottom type: defines (or redefines) a room of the world map.
            // REVIEW-BUG R-GC-30: n is not range-checked at all (only the room count is raised), so a large or negative
            // n writes outside the room table.
            case 'moor': {
                int room = ReadValue();
                int left = ReadValue();
                int top = ReadValue();
                int right = ReadValue();
                int bottom = ReadValue();
                RECT* rect = &g_mapData->m_rooms[room].m_rect;
                rect->left = left;
                rect->top = top;
                rect->right = right;
                rect->bottom = bottom;
                g_mapData->m_rooms[room].m_type = ReadValue();
                if (room >= g_mapData->m_roomCount)
                    g_mapData->m_roomCount = room + 1;
                break;
            }
            // CABN: the part of a vehicle where passengers ride.
            case 'nbac': {
                int left = ReadValue();
                int top = ReadValue();
                int right = ReadValue();
                int bottom = ReadValue();
                RECT* cabin = &((Vehicle*)m_targ)->m_cabin;
                cabin->left = left;
                cabin->top = top;
                cabin->right = right;
                cabin->bottom = bottom;
                instant = TRUE;
                break;
            }
            // SPOT n: hotspot rectangle n of a compound object (the areas you click to press its buttons).
            case 'tops': {
                int spot = ReadValue();
                int left = ReadValue();
                int top = ReadValue();
                int right = ReadValue();
                int bottom = ReadValue();
                RECT* rect = &((CompoundObject*)m_targ)->m_hotspots[spot];
                rect->left = left;
                rect->top = top;
                rect->right = right;
                rect->bottom = bottom;
                instant = TRUE;
                break;
            }
            // VRSN n: the script needs game version n (the minor version, 4 in this build); if this game is older,
            // warn and kill the script.
            case 'nsrv': {
                int version = ReadValue();
                if (version <= g_0043b064) {
                    instant = TRUE;
                    break;
                }
                char text[1024];
                wsprintf(text, "This version of Creatures (version %s.%s) needs to be updated to version %s.%d\n to run this macro script."
                               "Contact the CyberLife website for Creatures updates.\nThis script will be aborted and removed.\n",
                         g_versionMajor, g_versionMinor, g_versionMajor, version);
                StopWorldTimer();
                AfxMessageBox(text, MB_ICONEXCLAMATION, 0);
                StartWorldTimer();
                Kill();
                return;
            }
            // SAYN: the creature says what it needs.
            case 'nyas':
                ((Creature*)m_targ)->ExpressNeed();
                instant = TRUE;
                break;
            case 'plsa':
                ((Creature*)m_targ)->SetAsleep(ReadValue());
                instant = TRUE;
                break;
            case 'pord':
                ((Creature*)m_targ)->DropCarried();
                instant = TRUE;
                break;
            // SCRP family genus species event: everything after this command is the text of a new event script, which
            // is added to the dictionary. This is how object installers (COB-like scripts) add their scripts.
            case 'prcs': {  // installs the rest of the text as the event script
                DWORD id = ReadValue() << 24;
                id |= ReadValue() << 16;
                id |= ReadValue() << 8;
                id |= ReadValue();
                AddScript(id, m_ip);
                RemoveFromRunning();
                return;
            }
            // SCRX family genus species event: removes an event script.
            // REVIEW-QUIRK R-GC-31: unlike SCRP this does not end the macro; it only ends this tick's turn, and the
            // script carries on after the SCRX next tick.
            case 'xrcs': {
                DWORD id = ReadValue() << 24;
                id |= ReadValue() << 16;
                id |= ReadValue() << 8;
                id |= ReadValue();
                RemoveScript(id);
                return;
            }
            // BHVR set flags: which state poses a simple object uses (family 2 only).
            case 'rvhb': {
                int set = ReadValue();
                int flags = ReadValue();
                if ((m_targ->m_classifier & 0xff000000) == 0x2000000)
                    ((SimpleObject*)m_targ)->SetStatePoses(set, (BYTE)flags);
                instant = TRUE;
                break;
            }
            // GPAS / DPAS: a vehicle picks up / drops its passengers.
            case 'sapg':
                ((Vehicle*)m_targ)->PickUpPassengers();
                instant = TRUE;
                break;
            case 'sapd':
                ((Vehicle*)m_targ)->DropPassengers();
                instant = TRUE;
                break;
            // WAIT n: wait n ticks. m_unknownB4 is the countdown: loaded on the first visit, decremented each tick, and
            // the command repeats until it reaches 0.
            // REVIEW-BUG R-GC-32: WAIT 0 (or a negative value) loads 0 or less, the first decrement goes below 0 and it
            // never reaches 0 again for about 4 billion ticks: the script hangs for good.
            case 'tiaw':  // m_unknownB4 counts the ticks down
                if (m_unknownB4 == 0) {
                    char* start = m_ip;
                    m_unknownB4 = ReadValue();
                    m_ip = start;
                }
                m_ip -= 5;
                if (--m_unknownB4 == 0) {
                    m_ip += 5;
                    ReadValue();
                }
                break;
            // EDIT: makes TARG the object being edited (moved with the mouse) and brings the game window to the front.
            case 'tide':
                g_freeObject = m_targ;
                SetForegroundWindow(g_mainFrame->m_hWnd);
                break;
            // EVNT / RMEV: add / remove an object in the event bar (the row of icons for important events).
            case 'tnve':
                g_eventBar->AddObject((Object*)ReadValue());
                instant = TRUE;
                break;
            case 'vemr':
                g_eventBar->RemoveObject((Object*)ReadValue(), TRUE);
                instant = TRUE;
                break;
            // PART n: following commands act on part n of TARG (for compound objects).
            case 'trap':
                m_part = ReadValue();
                instant = TRUE;
                break;
            // INST: the rest of this script runs instantly, in one tick. There is no command to turn it off again.
            // REVIEW-QUIRK R-GC-33: in this mode any command that waits for the world (WAIT, OVER, APPR, TOUC, POSE that
            // cannot be shown yet) loops without the world ever advancing, so the game freezes. WAIT n is merely
            // counted down at once.
            case 'tsni':
                m_toBuffer = TRUE;
                break;
            // SETV var value, and the arithmetic below (ADDV, SUBV, MULV, DIVV, MODV, ANDV, ORRV, NEGV): the first
            // ReadValue in those reads the variable's current value (and steps past its name), the second the operand.
            // DIVV / MODV by 0 raise a CPU exception, caught by the catch(...) at the end of this function.
            case 'vtes': {
                DWORD variable = *(DWORD*)m_ip;
                m_ip += 5;
                SetVariable(variable, ReadValue());
                instant = TRUE;
                break;
            }
            case 'vdda': {  // the first ReadValue reads the variable itself
                DWORD variable = *(DWORD*)m_ip;
                int a = ReadValue();
                SetVariable(variable, a + ReadValue());
                instant = TRUE;
                break;
            }
            case 'vbus': {
                DWORD variable = *(DWORD*)m_ip;
                int a = ReadValue();
                SetVariable(variable, a - ReadValue());
                instant = TRUE;
                break;
            }
            case 'vlum': {
                DWORD variable = *(DWORD*)m_ip;
                int a = ReadValue();
                SetVariable(variable, ReadValue() * a);
                instant = TRUE;
                break;
            }
            case 'vvid': {
                DWORD variable = *(DWORD*)m_ip;
                int a = ReadValue();
                SetVariable(variable, a / ReadValue());
                instant = TRUE;
                break;
            }
            case 'vdom': {
                DWORD variable = *(DWORD*)m_ip;
                int a = ReadValue();
                SetVariable(variable, a % ReadValue());
                instant = TRUE;
                break;
            }
            case 'vdna': {
                DWORD variable = *(DWORD*)m_ip;
                int a = ReadValue();
                SetVariable(variable, ReadValue() & a);
                instant = TRUE;
                break;
            }
            case 'vrro': {
                DWORD variable = *(DWORD*)m_ip;
                int a = ReadValue();
                SetVariable(variable, ReadValue() | a);
                instant = TRUE;
                break;
            }
            case 'vgen': {
                DWORD variable = *(DWORD*)m_ip;
                SetVariable(variable, -ReadValue());
                instant = TRUE;
                break;
            }
            // RNDV var low high: a random number from low to high.
            // REVIEW-QUIRK R-GC-34: with high = low - 1 this is a modulo by 0 (an exception, caught below); with high
            // lower than that the result is outside the range. The same applies to LCTY.
            case 'vdnr': {
                DWORD variable = *(DWORD*)m_ip;
                m_ip += 5;
                int low = ReadValue();
                int high = ReadValue();
                SetVariable(variable, low + rand() % (high + 1 - low));
                instant = TRUE;
                break;
            }
            // LCTY locus low high: a random refractory period (rest time) for one of the creature's involuntary actions.
            case 'yctl': {
                int locus = ReadValue();
                int low = ReadValue();
                int high = ReadValue();
                ((Creature*)m_targ)->m_involuntaryLoci[locus].m_refractory = (BYTE)low + (BYTE)(rand() % (high + 1 - low));
                instant = TRUE;
                break;
            }
            // SNEZ: TARG (a creature) sneezes and spreads its bacteria (disease) to the creatures around it.
            case 'zens':
                if ((m_targ->m_classifier & 0xff000000) == 0x4000000)
                    ((Creature*)m_targ)->m_bacterium.Spread((Creature*)m_targ);
                instant = TRUE;
                break;
            // Unknown command: a syntax error, then the macro is killed.
            // REVIEW-BUG R-GC-35: Kill() deletes the macro even if it is not an event macro. The macros used for DDE
            // requests (DdeConversation::m_macro, CMacroHolder::m_macro) are kept and reused by their owners, so one
            // mistyped command from a kit leaves them pointing at freed memory: ExecuteToBuffer then reads
            // m_outputLength from the deleted object, and the owner later uses or Kill()s it again (double delete).
            // VRSN above has the same problem.
            default:
                SyntaxError("Instruction");
                Kill();
                return;
            }
            // Keep going if the command was instant or we are in "never yield" mode; otherwise this tick's turn is over.
            if (!m_toBuffer && !instant)
                return;
        }
    // Any crash inside a command (NULL TARG, wrong object type, division by zero...) lands here: VC++ of this era
    // also catches hardware exceptions with catch(...). The macro is left as it is and runs again next tick.
    } catch (...) {
        ScriptException();
    }
}

// Shows the "exception during a macro script" message box with the offending portion of the script, the
// token and the owner's classifier, pausing the world clock while it is open.
// 0x0041bc10
void Macro::ScriptException()
{
    DWORD classifier = 0;
    if (m_owner != NULL) {
        classifier = m_owner->m_classifier;
    }
    Censor();
    char* start = m_ip - 0x14;
    if (start < m_script) {
        start = m_script;
    }
    char portion[52];
    // REVIEW-BUG R-GC-36: strncpy copies 48 (0x30) characters without a terminator and only portion[49] is
    // cleared, so portion[48] is uninitialised stack data: a stray character can appear at the end of the
    // excerpt. (SyntaxError initialises its buffer, so it does not have this problem.)
    strncpy(portion, start, 0x30);
    portion[49] = 0;
    char text[1024];
    wsprintf(text,
             "Creatures encountered an exception during execution of a macro script,\nmost probably not due to a syntax error.\nOffending portion of the macro: %s\nToken: %c%c%c%c. Owning obj: %2.2d %2.2d %2.2d\nCross your fingers and continue for now....\n",
             portion, (int)m_ip[-5], (int)m_ip[-4], (int)m_ip[-3], (int)m_ip[-2],
             classifier >> 24, (classifier & 0xff0000) >> 16, (classifier >> 8) & 0xff);
    StopWorldTimer();
    AfxMessageBox(text, MB_ICONEXCLAMATION, 0);
    StartWorldTimer();
}
