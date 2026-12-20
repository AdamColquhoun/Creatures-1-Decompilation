// ---- Overview (plain English) ----
// String helpers (see strhelpers.h). Only ParseNumber is called in the Health Kit; all the wide-string
// routines below are dead code here.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") string helpers (reconstruction; queue 9 Sprite B, queue groups 8-9 prep 2026-12-12).
// Declarations: src/strhelpers.h. Generated with refs/strhelpers/ref.cpp from one table by archive/match/gen_sprite_g8_9.py. Free
// __cdecl functions (no class: hooks.csv's Class column is empty for them). The eight 16-bit string routines are NEW (from the
// disassembly, archive/logs/verify-ported-g8-9.log section 3; names invented); ParseNumber is Breeder's Kit's (applets/breederskit
// refs/sprite/ref.cpp, read-only, its FINAL version) verbatim, identical (masked).
#include <windows.h>
#include "strhelpers.h"

// RE_HOOK(WStrLen, 0x00409f40)
// RE_HOOK(WStrCpy, 0x00409f70)
// RE_HOOK(WStrFromAnsi, 0x00409fa0)
// RE_HOOK(WStrToAnsi, 0x00409fd0)
// RE_HOOK(WStrNCpy, 0x00409ff0)
// RE_HOOK(WStrCat, 0x0040a020)
// RE_HOOK(WStrChr, 0x0040a060)
// RE_HOOK(WStrToInt, 0x0040a080)
// RE_HOOK(ParseNumber, 0x0040a0c0)

// Length of a wide string (0 for NULL). Dead code.
// 0x00409f40
int __cdecl WStrLen(const OLECHAR* psz)
{
    if (psz == NULL) {
        return 0;
    }
    int count = 0;
    OLECHAR c = *psz;
    while (c != 0) {
        psz = psz + 1;
        count = count + 1;
        c = *psz;
    }
    return count;
}

// Copies a wide string. Dead code.
// 0x00409f70
OLECHAR* __cdecl WStrCpy(OLECHAR* dst, const OLECHAR* src)
{
    OLECHAR* start = dst;
    OLECHAR c;
    do {
        c = *src;
        *dst = c;
        dst++;
        src++;
    } while (c != 0);
    return start;
}

// Widens an 8-bit string. Dead code.
// 0x00409fa0
OLECHAR* __cdecl WStrFromAnsi(OLECHAR* dst, const char* src)
{
    OLECHAR* start = dst;
    short c;
    do {
        c = (short)*src;
        *dst = (OLECHAR)c;
        dst = dst + 1;
        src = src + 1;
    } while (c != 0);
    return start;
}

// Narrows a wide string. Dead code.
// 0x00409fd0
char* __cdecl WStrToAnsi(char* dst, const OLECHAR* src)
{
    char* p = dst;
    char c;
    do {
        OLECHAR w = *src++;
        c = (char)w;
        *p++ = c;
    } while (c != '\0');
    return dst;
}

// Copies at most n + 1 wide characters. Dead code.
// 0x00409ff0
OLECHAR* __cdecl WStrNCpy(OLECHAR* dst, const OLECHAR* src, int n)
{
    OLECHAR* start = dst;
    for (;;) {
        OLECHAR c = *src;
        *dst = c;
        dst++;
        src++;
        if (c == 0) {
            return start;
        }
        bool notZero = (n != 0);
        n = n - 1;
        if (!notZero) {
            break;
        }
    }
    return start;
}

// Appends a wide string. Dead code.
// 0x0040a020
OLECHAR* __cdecl WStrCat(OLECHAR* dst, const OLECHAR* src)
{
    OLECHAR* start = dst;
    while (*dst != 0) {
        dst++;
    }
    OLECHAR c;
    do {
        c = *src;
        *dst = c;
        dst++;
        src++;
    } while (c != 0);
    return start;
}

// Finds a wide character (starting one past the first). Dead code.
// 0x0040a060
OLECHAR* __cdecl WStrChr(const OLECHAR* psz, OLECHAR c)
{
    const OLECHAR* p;

    for (;;)
    {
        p = psz++;
        if (*p == 0)
            return NULL;
        if (*psz == c)
            return (OLECHAR*)psz;
    }
}

// Reads leading decimal digits of a wide string. Dead code.
// 0x0040a080
int __cdecl WStrToInt(const OLECHAR* psz)
{
    unsigned short c;
    bool isDigit;
    int value;

    value = 0;
    while (true) {
        c = *psz;
        if ((c < 0x30) || (isDigit = true, 0x39 < c)) {
            isDigit = false;
        }
        if (!isDigit) {
            break;
        }
        psz = psz + 1;
        value = (c - 0x30) + value * 10;
    }
    return value;
}

// Reads the leading decimal digits of psz as a number and returns how many characters it used in
// *length (0 if psz does not start with a digit). No sign, no overflow check. Used on the game's
// "n|n|n|" replies.
// 0x0040a0c0
int __cdecl ParseNumber(LPCSTR psz, int* length)
{
    int value = 0;
    LPCSTR p = psz;
    for (;;) {
        char c = *p;
        bool isDigit = true;
        if (c < '0' || '9' < c) {
            isDigit = false;
        }
        if (!isDigit) {
            break;
        }
        p++;
        value = c - '0' + value * 10;
    }
    *length = (int)(p - psz);
    return value;
}
