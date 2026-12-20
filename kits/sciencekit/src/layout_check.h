// ---- Overview (plain English) ----
// Compile-time checks used by the reconstruction: VALIDATE_SIZE and
// VALIDATE_OFFSET make the build fail if a class's size or a member's position
// differs from the original program's, so the memory layout stays faithful.
//
// Layout checks; ghidra-bridge `export source-types` also reads these as type evidence.
// Guarded so the native behavior tests, built with 64-bit pointers, can disable them.
#pragma once
#include <stddef.h>

#ifndef VALIDATE_SIZE
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#endif
#ifndef VALIDATE_OFFSET
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")
#endif
