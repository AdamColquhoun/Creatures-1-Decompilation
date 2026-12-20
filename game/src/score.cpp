// ---- Overview (plain English) ----
// The score counters (hatched, laid, died, alive, population sum; see score.h):
// MFC save/load boilerplate, Add / Get, the save format, and Notify, which sends a
// "score changed" event to the applet in slot 8 if one is running.
// Creatures.exe (Creatures 1) score (reconstruction). Class declaration: src/score.h.
// Expanded from IMPLEMENT_SERIAL(CScore, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00406cc0 scalar deleting destructor, 0x00406c20 the
// AFX_CLASSINIT initializer (static object below), 0x00406bf2/0x00406cab/0x00406d1a EH unwind funclets.
#include <windows.h>
#include "score.h"
#include "mainframe.h"
#include "display.h"

// RE_CLASS(CScore)
// RE_HOOK(CreateObject, 0x00406b90)
// RE_HOOK(GetRuntimeClass, 0x00406c30)
// RE_HOOK(CScore, 0x00406c40)
// RE_HOOK(Add, 0x00406d30)
// RE_HOOK(Get, 0x00406d60)
// RE_HOOK(Notify, 0x00406d80)
// RE_HOOK(Serialize, 0x00406de0)

CScore* theScore;  // 0x0043a158

// MFC run-time type info: the base class of CScore is CObject.
static CRuntimeClass* __stdcall CScore_GetBaseClass()  // 0x00406c00
{
    return RUNTIME_CLASS(CObject);
}

// Class descriptor MFC uses to recreate a CScore by name when loading (schema 1).
const CRuntimeClass CScore::classCScore = {
    "CScore", sizeof(CScore), 1, &CScore::CreateObject, &CScore_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CScore(RUNTIME_CLASS(CScore));

// Factory used by MFC when loading.
// 0x00406b90
CObject* __stdcall CScore::CreateObject()
{
    return new CScore;
}

// Returns the class descriptor above.
// 0x00406c30
CRuntimeClass* CScore::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCScore;
}

// New score: all counters zero; registers itself as the global theScore.
// 0x00406c40
CScore::CScore()
{
    theScore = this;
    m_values[0] = 0;
    m_values[1] = 0;
    m_values[2] = 0;
    m_values[3] = 0;
    m_values[4] = 0;
}

// Adds amount to counter index. A death (index 2) also takes one off "alive" (3).
// No range check: index must be 0..4. Always returns TRUE.
// 0x00406d30
BOOL CScore::Add(int index, int amount)
{
    m_values[index] += amount;
    if (index == 2) {
        m_values[3]--;
    }
    return TRUE;
}

// Returns counter index.
// REVIEW-QUIRK R-GE-06: the index == 4 test is pointless, both branches return
// m_values[index]. Dead code, harmless.
// 0x00406d60
int CScore::Get(int index)
{
    if (index == 4) {
        return m_values[4];
    }
    return m_values[index];
}

// Save/load. File layout: the 5 counters as 32-bit ints, [0] first. The body is
// MFC's inline "ar << int" / "ar >> int" written out (flush or refill the archive
// buffer when fewer than 4 bytes are free, then copy 4 bytes directly).
// 0x00406de0
void CScore::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        int i = 5;
        int* p = m_values;
        do {
            int value = *p;
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
                ar.Flush();
            }
            *(int*)ar.m_lpBufCur = value;
            i--;
            ar.m_lpBufCur += 4;
            p++;
        } while (i != 0);
        return;
    }
    int i = 5;
    int* p = m_values;
    do {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        *p = *(int*)ar.m_lpBufCur;
        i--;
        ar.m_lpBufCur += 4;
        p++;
    } while (i != 0);
    return;
}

// Tells the applet in kit slot 8 (the score display kit, if loaded) that the score
// changed: event code 1 / 4 (see GetAppletEvent in applet.cpp), with a dummy
// "Dummy" string as the argument. Nothing happens when no applet is in that slot.
// 0x00406d80
void CScore::Notify()
{
    if (g_mainFrame->m_applets[8].m_dispatch.m_lpDispatch != NULL) {
        AppletArg event;
        AppletArg argument;
        event.m_value = GetAppletEvent(1, 4, 0, 0);
        event.m_type = VT_I4;
        argument.m_value = (long)"Dummy";  // the string's address passed as a plain integer (VT_I4)
        argument.m_type = VT_I4;
        g_mainFrame->m_applets[8].m_dispatch.Notify(&event, &argument);
    }
}
