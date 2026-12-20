// Force-included first by replay_recon.compile_unit (2026-12-18, F18). Clang 23 marks atoi `memory(read)` from its
// name even under -fno-builtin-atoi, so a call whose result is unused is deleted and equal calls are merged
// (InjectorKit's CAnalysisPage::FindWarnings reads and ignores the enum's family: MSVC 5 calls atoi three times,
// clang called it twice). The asm label gives the same symbol (_atoi) under a name LLVM does not know.
// Of the other NO_BUILTIN functions, none gets such attributes (checked with -emit-llvm).
#ifdef __cplusplus
extern "C" {
#endif
int __cdecl atoi(const char*) __asm__("_atoi");
#ifdef __cplusplus
}
#endif
