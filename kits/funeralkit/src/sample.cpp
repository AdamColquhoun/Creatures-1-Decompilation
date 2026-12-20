// ---- Overview (plain English) ----
// A cached sound: its id, size, last use, how many duplicates are playing, and its DirectSound buffer.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x0040b650, the inline CObject constructor
// (CObject vtable 0x0040e018 store) and destructor (0x00401650 through the EH funclets 0x0040b643 (constructor) / 0x0040b6ce
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x0040b5e0)
// RE_HOOK(~Sample, 0x0040b670)

// Constructor: empty sample.
// 0x0040b5e0
Sample::Sample()
{
    m_id = 0;        // +0x04
    m_size = 0;      // +0x0c
    m_lastUsed = 0;  // +0x08
    m_useCount = 0;  // +0x10
    m_buffer = NULL; // +0x14
}

// Destructor: frees the buffer if it is still set.
// 0x0040b670
Sample::~Sample()
{
    if (m_buffer != NULL) {
        // REVIEW-QUIRK R-FUN-24: a DirectSound buffer is a COM object and must be freed with Release(), not
        // delete. Never reached in practice: SoundManager::DeleteSample releases the buffer and clears the pointer
        // before deleting the sample.
        delete m_buffer;
    }
}
