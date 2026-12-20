// ---- Overview (plain English) ----
// Two small helpers used all over the simulation (chemical half-lives, reaction speeds, neuron and dendrite
// relaxation). A "rate" byte 0..255 is turned into a step 0..31 (rate / 8). Low steps (0..7) act every tick but by
// a different fraction; higher steps all use the same fraction (about 97.5% kept) but act only every 2, 4, 8, ...
// ticks, so each step up roughly doubles the half-life. Rate 0 empties a value at once; rate 248..255 almost never
// changes it. Values are scaled with 16.16 fixed-point arithmetic: x * factor >> 16 keeps factor/65536 of x.
// Creatures.exe (Creatures 1) rate helpers (reconstruction): a rate byte (0..255) picks one of 32 steps; the value only
// changes on ticks where (tick & mask) == mask, by a 16.16 factor. Declarations: src/brain.h. Free functions only.
#include <windows.h>
#include <stdlib.h>
#include "brain.h"

// RE_HOOK(Decay, 0x0041d1f0)
// RE_HOOK(RelaxToward, 0x0041d240)

// Tick mask per step: the helpers only act when (tick & mask) == mask, i.e. once every mask + 1 ticks.
static const DWORD s_rateMasks[32] = {  // 0x004398e0 rate >> 3 -> act every 2^(n-7) ticks
    0, 0, 0, 0, 0, 0, 0, 0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff,
    0x7fff, 0xffff, 0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff};
// Fraction of the value kept each time the helper acts, out of 65536 (0x32a5 ~ 20%, 0xf999 ~ 97.5%, 0xffff ~ 100%).
static const DWORD s_rateFactors[32] = {  // 0x00439860 the 16.16 fraction kept per step
    0, 0x32a5, 0x71dd, 0xaabb, 0xd110, 0xe758, 0xf35c, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999,
    0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999, 0xf999,
    0xf999, 0xf999, 0xffff};

// Exponential decay: on ticks chosen by the rate, shrinks *value by the rate's fraction. Writes the result back into
// *value and also returns it.
// 0x0041d1f0
BYTE Decay(BYTE* value, BYTE rate, DWORD tick)
{
    DWORD mask = s_rateMasks[rate >> 3];
    if ((mask & tick) == mask) {
        *value = (BYTE)((*value * s_rateFactors[rate >> 3]) >> 16);
    }
    return *value;
}

// Moves a value back towards a resting level (like Decay, but towards rest instead of 0): the distance to rest
// shrinks by the rate's fraction. Unlike Decay it does NOT store the result; the caller must assign the return value.
// REVIEW-QUIRK R-GA-01: Decay writes *value but RelaxToward only returns the new value; the two look alike, so a
// caller that forgot to assign RelaxToward's result would silently get no relaxation. Harmless as long as callers assign.
// 0x0041d240
BYTE RelaxToward(BYTE* value, BYTE rate, BYTE rest, DWORD tick)
{
    DWORD mask = s_rateMasks[rate >> 3];
    if ((mask & tick) != mask) {
        return *value;
    }
    // step = the part of the distance to rest that is kept this time
    BYTE step = (BYTE)(((DWORD)abs((int)*value - (int)rest) * s_rateFactors[rate >> 3]) >> 16);
    if (rest < *value) {
        return step + rest;
    }
    return rest - step;
}
