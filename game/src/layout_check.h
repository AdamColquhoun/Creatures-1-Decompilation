// ---- Overview (plain English) ----
// Two tiny macros used all over the headers to prove, at compile time, that each
// reconstructed class has exactly the same size and member offsets as in the
// original 1996 executable. If a member is added, removed or resized by mistake,
// the build stops with an error naming the class and member. They produce no code.
// Layout checks; ghidra-bridge `export source-types` also reads these as type evidence.
// Guarded so the native behavior tests, built with 64-bit pointers, can disable them.
#pragma once
#include <stddef.h>

#ifndef VALIDATE_SIZE
// VALIDATE_SIZE(T, n): fails the build unless sizeof(T) is exactly n bytes.
#define VALIDATE_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#endif
#ifndef VALIDATE_OFFSET
// VALIDATE_OFFSET(T, f, n): fails the build unless member f of T starts n bytes in.
#define VALIDATE_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")
#endif
