// ---- Overview (plain English) ----
// Two compile-time checks used all over the headers: VALIDATE_SIZE(T, n) fails the build if class
// T is not exactly n bytes, and VALIDATE_OFFSET(T, f, n) if member f is not at byte offset n. They
// guarantee that the rebuilt classes have the same memory layout as the original program's.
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
