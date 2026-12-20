// ---- Overview (plain English) ----
// One cached sound: its id, size, last use and the DirectSound buffer holding the wave data.
// Hatchery.exe (Creatures 1 applet) sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00406030, the inline CObject constructor
// (CObject vtable 0x004084b8 store) and destructor (0x00402880 through the EH funclets 0x00406023 (constructor) / 0x004060ae
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x00405fc0)
// RE_HOOK(~Sample, 0x00406050)

// Constructor: empty sample.
// 0x00405fc0
Sample::Sample()
{
    m_id = 0;
    m_size = 0;
    m_lastUsed = 0;
    m_useCount = 0;
    m_buffer = NULL;
}

// Destructor.
// REVIEW-QUIRK R-HAT-30: the DirectSound buffer is a COM object and should be freed with Release, not
// C++ delete. DeleteSample always releases it and clears the pointer first, so this delete never runs.
// 0x00406050
Sample::~Sample()
{
    if (m_buffer != NULL)
        delete m_buffer;
}
