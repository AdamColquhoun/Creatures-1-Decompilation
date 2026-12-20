// ---- Overview (plain English) ----
// Compile-time checks that each reconstructed class has exactly the size and member offsets of the original
// program's class (VALIDATE_SIZE / VALIDATE_OFFSET become static_asserts). If a declaration drifts, the build
// fails instead of silently producing different code.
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
