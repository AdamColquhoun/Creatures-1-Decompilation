// ---- Overview (plain English) ----
// One word a creature knows. A norn has 80 word slots (verbs, nouns for object categories, drives, ...). For each it
// remembers the real word (as the player taught it) and its own, possibly baby-talk, pronunciation, plus how well it
// knows the word.
// Creatures.exe (Creatures 1) vocabulary word (reconstruction): a word of a creature's vocabulary (Creature +0xab6
// [80]). Declaration: src/creature.h. Its members sit in Creature's unit (0x00421350 / 0x00421360).
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "creature.h"

// RE_CLASS(VocabWord)
// RE_HOOK(VocabWord, 0x00421350)
// RE_HOOK(Set, 0x00421360)

// An empty, unknown word.
// 0x00421350
VocabWord::VocabWord()
{
    m_word[0] = 0;
    m_spoken[0] = 0;
    m_strength = 0;
}


// Sets both the word and its pronunciation to the text, and gives it a starting strength of 30..50. The code below is
// two inlined strcpy calls (strlen by scanning, then copy 4 bytes at a time, then the last 0..3 bytes).
// REVIEW-BUG R-GA-15: as the note below says, the copies are unbounded. A text of 25 characters or more does not
// fit (with its terminating zero) and the second copy spills past m_spoken: 25..28 characters only hit m_strength,
// which is then reset, but 29 or more overwrite the start of the next VocabWord (or memory after the array). Callers pass
// built-in words and the creature's name (Creature: GetBuffer(25)), so a long name is the realistic way to hit it.
// 0x00421360
void VocabWord::Set(const char* text)
{
    // Layout (pack 1, size 0x36): m_word +0x00 [25], m_spoken +0x19 [25], m_strength +0x32.
    // Copies are unbounded (strlen + 1 bytes), as in the binary.
    const char* scan = text;
    unsigned int remaining = 0xffffffff;
    char ch;
    do {
        if (remaining == 0) break;
        remaining = remaining - 1;
        ch = *scan++;
    } while (ch != '\0');
    unsigned int length = ~remaining;

    // m_word = text
    const char* src = scan - length;
    char* dst = m_word;
    for (unsigned int words = length >> 2; words != 0; words = words - 1) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    for (unsigned int bytes = length & 3; bytes != 0; bytes = bytes - 1) {
        *dst++ = *src++;
    }

    scan = text;
    remaining = 0xffffffff;
    do {
        if (remaining == 0) break;
        remaining = remaining - 1;
        ch = *scan++;
    } while (ch != '\0');
    length = ~remaining;

    // m_spoken = text
    src = scan - length;
    dst = m_spoken;
    for (unsigned int words = length >> 2; words != 0; words = words - 1) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    for (unsigned int bytes = length & 3; bytes != 0; bytes = bytes - 1) {
        *dst++ = *src++;
    }

    // Ghidra's "return iVar2 / 0x15" is leftover EAX from the idiv; the function is void.
    m_strength = rand() % 21 + 30;
}

