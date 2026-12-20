// ---- Overview (plain English) ----
// Tiny helper used by the pages to read the numbers in the game's text replies
// (which look like "12|0|255|"). It reads the decimal digits at the start of a
// string and also says how many characters it consumed, so the caller can skip
// past the number and the '|' after it.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") ParseNumber (queue 6 Sprite, queue groups 4-6 prep 2026-12-13; definition in
// src/parsenumber.cpp): a free __cdecl function alone in its file 0x004030d0..0x0040310f (right after the sound file). Breeder's Kit's
// ParseNumber (applets/breederskit src/sprite.h; Health Kit's in src/strhelpers.h, Score Kit's as CScorePage::ParseNumber), identical
// (masked) to Health Kit's 0x0040a0c0 (archive/logs/verify-ported-g4-6.log). Callers: CMonitorPage 0x004052e0, CDecisionPage
// 0x00407520, CChromosonePage 0x0040ff80 (6 calls).
#pragma once
#include "mfc_app.h"

int __cdecl ParseNumber(LPCSTR psz, int* length);  // 0x004030d0 leading decimal digits + their count
