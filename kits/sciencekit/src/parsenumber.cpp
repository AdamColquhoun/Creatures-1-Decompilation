// ---- Overview (plain English) ----
// ParseNumber: reads an unsigned decimal number at the start of a string (see
// parsenumber.h).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") ParseNumber (reconstruction; queue 6 Sprite, queue groups 4-6 prep 2026-12-13).
// Declaration: src/parsenumber.h. Generated with refs/parsenumber/ref.cpp from one table by archive/match/port_g5_6.py: Health Kit's
// ParseNumber (applets/healthkit refs/strhelpers/ref.cpp, read-only; there Breeder's Kit's verbatim) alone, verbatim; identical
// (masked) to this program's bytes (archive/logs/verify-ported-g4-6.log). A free __cdecl function (hooks.csv's Class column is empty),
// alone in its file 0x004030d0..0x0040310f right after the sound file; Health Kit's eight 16-bit string helpers are not in this
// program.
#include <windows.h>
#include "parsenumber.h"

// RE_HOOK(ParseNumber, 0x004030d0)

// Reads the leading digits of psz as a decimal number and returns it; *length
// receives the number of digits read (0 if psz does not start with a digit,
// in which case the value is 0). No sign, no overflow check.
// 0x004030d0
int __cdecl ParseNumber(LPCSTR psz, int* length)
{
    int value = 0;
    LPCSTR p = psz;
    while (true) {
        // Odd-looking but equivalent to: isDigit = (c >= '0' && c <= '9').
        char c = *p;
        bool isDigit;
        if (c < '0' || (isDigit = true, '9' < c)) {
            isDigit = false;
        }
        if (!isDigit) {
            break;
        }
        p = p + 1;
        value = c - '0' + value * 10;
    }
    *length = (int)(p - psz);
    return value;
}
