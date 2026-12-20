// ---- Overview (plain English) ----
// Constructor and destructor of Sample, one cached sound (see soundmanager.h). The inline assembly
// below is only used by a special test build that patches this one function into the original exe.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") sound manager: Sample, a sound loaded into a DirectSound buffer (reconstruction).
// Declarations: src/soundmanager.h.
// Compiler-generated, not reconstructed as source: the scalar deleting destructor 0x00401070, the inline CObject constructor
// (CObject vtable 0x0040f018 store) and destructor (0x00402230 through the EH funclets 0x00401063 (constructor) / 0x004010ee
// (destructor)).
#include <windows.h>
#include "soundmanager.h"

// RE_CLASS(Sample)
// RE_HOOK(Sample, 0x00401000)
// RE_HOOK(~Sample, 0x00401090)

// Constructor: an empty sample (no id, no buffer).
// 0x00401000
Sample::Sample()
{
#ifdef _WIN32
    static_assert(offsetof(Sample, m_id) == 0x04 &&
                  offsetof(Sample, m_size) == 0x0c &&
                  offsetof(Sample, m_lastUsed) == 0x08 &&
                  offsetof(Sample, m_useCount) == 0x10 &&
                  offsetof(Sample, m_buffer) == 0x14 &&
                  sizeof(m_buffer) == 4, "Sample Win32 member layout");
#endif

#ifdef BREEDERSKIT_SAMPLE_PE_ENTRY
    // Assemble for i686 Win32. Place only the .sample section at RVA 0x1000
    // in the original image, using its existing HIGHLOW fixups.
    __asm__(R"(
        .pushsection .sample,"xr"
        movl %fs:0, %eax
        pushl %ebp
        .byte 0x8b, 0xec                  # movl %esp, %ebp
        pushl $-1
        pushl $0x00401059                 # Sample EH handler
        pushl %eax
        movl %esp, %fs:0

        .byte 0x33, 0xc0                  # xorl %eax, %eax
        subl $4, %esp
        movl %eax, -4(%ebp)               # EH state 0
        pushl %esi
        movl %ecx, -16(%ebp)              # this, used by the unwind funclet
        movl $0x0040f018, (%ecx)          # CObject vptr
        movl %eax, 0x04(%ecx)             # m_id
        movl $0x0040f000, (%ecx)          # Sample vptr
        movl %eax, 0x0c(%ecx)             # m_size
        movl %eax, 0x08(%ecx)             # m_lastUsed
        movl %eax, 0x10(%ecx)             # m_useCount
        movl %eax, 0x14(%ecx)             # m_buffer

        .byte 0x8b, 0xf1                  # movl %ecx, %esi
        movl $-1, -4(%ebp)                # EH state -1
        .byte 0x8b, 0xc6                  # movl %esi, %eax
        movl -12(%ebp), %ecx
        movl %ecx, %fs:0
        popl %esi
        .byte 0x8b, 0xe5                  # movl %ebp, %esp
        popl %ebp
        retl
        .popsection
    )");
#endif

    m_id = 0;
    m_size = 0;
    m_lastUsed = 0;
    m_useCount = 0;
    m_buffer = nullptr;
}

// Destructor: frees the buffer pointer if one is still attached.
// 0x00401090
Sample::~Sample()
{
#ifdef _WIN32
    static_assert(sizeof(Sample) == 0x18 &&
                  offsetof(Sample, m_buffer) == 0x14 &&
                  sizeof(m_buffer) == 4, "Sample Win32 buffer layout");
#endif

    IDirectSoundBuffer* const buffer = m_buffer;
    // REVIEW-QUIRK R-BRK-25: a DirectSound buffer is a COM object and should be freed with Release(),
    // not with operator delete. This never matters in practice: SoundManager::DeleteSample, the only
    // place samples are destroyed, releases the buffer and clears m_buffer first, so it is always NULL here.
    if (buffer != nullptr) {
        ::operator delete(buffer);
    }
}
