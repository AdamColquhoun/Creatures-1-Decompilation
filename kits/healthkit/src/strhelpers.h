// ---- Overview (plain English) ----
// Small string helpers. The OLECHAR (16-bit "wide" character) routines are copied from the other kits
// and are not used by the Health Kit (dead code). ParseNumber is used to read the decimal numbers in
// the game's replies.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") string helpers (queue 9 Sprite B, queue groups 8-9 prep 2026-12-12; definitions in
// src/strhelpers.cpp): the free __cdecl functions of the file 0x00409f40..0x0040a0ff, eight routines on 16-bit (OLECHAR) strings and
// Breeder's Kit's ParseNumber (applets/breederskit src/sprite.h, read-only; identical modulo nothing: archive/logs/verify-ported-g8-9.log).
// The eight wide routines are NEW (read end to end from the bytes; names invented) and unreferenced; they are not CRT code (MSVCRT40 is
// a DLL here, and their semantics differ from wcslen / wcscpy / ...: see the ORIGINAL QUIRKs in refs/strhelpers/ref.cpp). ParseNumber's
// callers: CStatePage 0x00403df0, CFitnessPage 0x0040d9b0.
#pragma once
#include "mfc_app.h"

int __cdecl WStrLen(const OLECHAR* psz);                            // 0x00409f40 NULL -> 0
OLECHAR* __cdecl WStrCpy(OLECHAR* dst, const OLECHAR* src);         // 0x00409f70
OLECHAR* __cdecl WStrFromAnsi(OLECHAR* dst, const char* src);       // 0x00409fa0 sign-extends each byte
char* __cdecl WStrToAnsi(char* dst, const OLECHAR* src);            // 0x00409fd0 low bytes, up to the first unit with a zero low byte
OLECHAR* __cdecl WStrNCpy(OLECHAR* dst, const OLECHAR* src, int n);  // 0x00409ff0 up to n + 1 units, unterminated when cut
OLECHAR* __cdecl WStrCat(OLECHAR* dst, const OLECHAR* src);         // 0x0040a020
OLECHAR* __cdecl WStrChr(const OLECHAR* psz, OLECHAR c);            // 0x0040a060 searches from psz + 1
int __cdecl WStrToInt(const OLECHAR* psz);                          // 0x0040a080 leading decimal digits
int __cdecl ParseNumber(LPCSTR psz, int* length);                   // 0x0040a0c0 leading decimal digits + their count
