// ---- Overview (plain English) ----
// Sample: one sound in SoundManager's cache (its four-letter id, size, last use and DirectSound buffer).
// Injector.exe (Creatures 1 applet "Object Injector") sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x004067b0, the inline CObject constructor
// (CObject vtable 0x0040b018 store) and destructor (0x00401340 through the EH funclets 0x004067a3 (constructor) / 0x0040682e
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x00406740)
// RE_HOOK(~Sample, 0x004067d0)

// Constructor: an empty sample.
// 0x00406740
Sample::Sample()
{
    m_id = 0;
    m_size = 0;
    m_lastUsed = 0;
    m_useCount = 0;
    m_buffer = NULL;
}

// Destructor: deletes the buffer pointer if still set.
// 0x004067d0
Sample::~Sample()
{
    if (m_buffer != NULL) {
        // REVIEW-QUIRK R-INJ-36: m_buffer is a COM interface (IDirectSoundBuffer), which must be freed with
        // Release(), not C++ delete. Never reached in practice: SoundManager::DeleteSample releases the buffer
        // and sets m_buffer to NULL before deleting the sample.
        delete m_buffer;
    }
}
