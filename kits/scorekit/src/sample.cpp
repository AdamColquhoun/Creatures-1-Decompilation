// ---- Overview (plain English) ----
// One cached sound: its id, size, last use and the DirectSound buffer holding the decoded wave data.
// ScoreKit.exe (Creatures 1 applet) sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00405ac0, the inline CObject constructor
// (CObject vtable 0x0040a018 store) and destructor (0x00401300 through the EH funclets 0x00405ab3 (constructor) / 0x00405b3e
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x00405a50)
// RE_HOOK(~Sample, 0x00405ae0)

// Constructor: empty sample.
// 0x00405a50
Sample::Sample()
{
    m_id = 0;
    m_size = 0;
    m_lastUsed = 0;
    m_useCount = 0;
    m_buffer = NULL;
}

// Destructor.
// REVIEW-QUIRK R-SCO-32: the DirectSound buffer is a COM object and should be freed with Release, not
// C++ delete. In practice DeleteSample always releases it and clears the pointer first, so this delete
// never runs.
// 0x00405ae0
Sample::~Sample()
{
    if (m_buffer != NULL) {
        delete m_buffer;
    }
}
