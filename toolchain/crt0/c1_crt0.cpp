// Start-up code for the standalone link of Creatures.exe (xpvalidate/standalone/build.sh, 2026-12-19).
//
// LINK SCAFFOLDING, NOT RECONSTRUCTED CODE. Creatures.exe was linked with Visual C++ 4.x's static start-up code
// (crtexe / appmodul, Microsoft's), which no reconstructed source contains. Adapted from Creatures 2's
// C2SOURCE/cmake/runtime/c2_crt0.cpp (read only). It does what the original's WinMainCRTStartup 0x00431750 does, in
// the same order (disassembled 2026-12-19, see ../NOTES-data.md "Start-up"):
//   __set_app_type(_GUI_APP); *__p__fmode() = [0x0043a7b8] (0); *__p__commode() = [0x0043a7b4] (0);
//   _adjust_fdiv read; 0x00431950 (_setdefaultprecision: a bare ret); [0x0043a7b0] is 1, so __setusermatherr is NOT
//   called; 0x00431920 _controlfp(_PC_53, _MCW_PC); _initterm(C table 0x0043819c..0x004381a0: empty);
//   __getmainargs(&argc, &argv, &envp, _dowildcard [0x0043a7a8] = 0, &{_newmode [0x0043a7ac] = 0});
//   _initterm(C++ table 0x00438000..0x00438198); the command line after the program name; GetStartupInfoA;
//   WinMain(GetModuleHandleA(NULL), NULL, cmd, STARTF_USESHOWWINDOW ? wShowWindow : SW_SHOWDEFAULT);
//   exit(result) (the original's `call [exit]` is the DRM wrapper's `nop; call 0x004ead0c`).
// Left out: the original's SEH frame around it (_except_handler3 / _XcptFilter, which turns an unhandled exception
// into _exit(code)); an unhandled exception ends the process here too, through the system's default handler.
// WinMain 0x00431994 only calls AfxWinMain (MFC40.DLL #1368, thunk 0x004319fc).
// The C++ initialiser table's first entry is MFC's own (0x004319ed -> 0x004319da, the static object 0x0043e9fc):
// AfxInitialize(FALSE, 0x400) 0x004319ad, i.e. module state m_bDLL (+0x14) = FALSE, version (+0x1040) = 0x0400 and
// _setmbcp(-3); placed here in .CRT$XCL, before the program's own initialisers (.CRT$XCU).
//
// Also supplied, for what clang emits and Visual C++ 4 did not:
// - ___CxxFrameHandler3 (clang's version-3 FuncInfo downgraded to version 0 for MSVCRT's __CxxFrameHandler);
// - __chkstk (the original's own copy 0x00431710, byte for byte the same algorithm), _fltused, ___std_terminate;
// - the type_info vtable;
// - the /lldmingw import fix-ups: the code takes the address of variables MFC40.DLL exports (CObject::classCObject,
//   message maps) directly, where the original reads them through its IAT (e.g. 0x0040a210 `mov eax, [IAT]`); each
//   such use is patched before anything runs.
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern "C" {
__declspec(dllimport) void __cdecl __set_app_type(int);
__declspec(dllimport) int* __cdecl __p__fmode(void);
__declspec(dllimport) int* __cdecl __p__commode(void);
__declspec(dllimport) unsigned int __cdecl _controlfp(unsigned int, unsigned int);
__declspec(dllimport) void __cdecl _initterm(void(__cdecl**)(void), void(__cdecl**)(void));
__declspec(dllimport) int __cdecl __getmainargs(int*, char***, char***, int, int*);
__declspec(dllimport) void __cdecl exit(int);
__declspec(dllimport) char** __cdecl __p__acmdln(void);
__declspec(dllimport) int __cdecl _setmbcp(int);
__declspec(dllimport) int _adjust_fdiv;

extern char __RUNTIME_PSEUDO_RELOC_LIST__[];
extern char __RUNTIME_PSEUDO_RELOC_LIST_END__[];
extern IMAGE_DOS_HEADER __ImageBase;

int _fltused = 0x9875;
}

int __stdcall AfxWinMain(HINSTANCE, HINSTANCE, LPSTR, int);  // MFC40.DLL #1368 (extra_imports.tsv)
void __cdecl terminate();                                   // MSVCRT40.DLL ?terminate@@YAXXZ

typedef void(__cdecl* Initializer)(void);
#pragma section(".CRT$XIA", read)
#pragma section(".CRT$XIZ", read)
#pragma section(".CRT$XCA", read)
#pragma section(".CRT$XCZ", read)
extern "C" {
__declspec(allocate(".CRT$XIA")) Initializer __xi_a[] = {0};
__declspec(allocate(".CRT$XIZ")) Initializer __xi_z[] = {0};
__declspec(allocate(".CRT$XCA")) Initializer __xc_a[] = {0};
__declspec(allocate(".CRT$XCZ")) Initializer __xc_z[] = {0};
}

// AfxInitialize(FALSE, 0x400), the original's 0x004319ad (MFC 4.0's appmodul.cpp, statically linked)
class AFX_MODULE_STATE;
AFX_MODULE_STATE* __stdcall AfxGetModuleState();  // MFC40.DLL #1035
static void __cdecl AfxInitializeApp(void)
{
    char* state = (char*)AfxGetModuleState();
    state[0x14] = 0;                      // mov byte ptr [eax+0x14], dl (bDLL = FALSE)
    *(DWORD*)(state + 0x1040) = 0x400;    // mov [eax+0x1040], ecx (dwVersion = 0x0400)
    _setmbcp(-3);                         // bDLL == FALSE: _setmbcp(_MB_CP_ANSI)
}
#pragma section(".CRT$XCL", read)
__declspec(allocate(".CRT$XCL")) __attribute__((used)) static Initializer s_afxInitialize = AfxInitializeApp;

extern "C" void _pei386_runtime_relocator(void)
{
    char* p = __RUNTIME_PSEUDO_RELOC_LIST__;
    char* end = __RUNTIME_PSEUDO_RELOC_LIST_END__;
    if (end - p < 12) return;
    DWORD* header = (DWORD*)p;
    if (header[0] != 0 || header[1] != 0 || header[2] != 1) ExitProcess(255);
    char* base = (char*)&__ImageBase;
    for (p += 12; p + 12 <= end; p += 12) {
        DWORD* entry = (DWORD*)p;
        char* slot = base + entry[0];
        char* place = base + entry[1];
        if ((entry[2] & 0xff) != 32) ExitProcess(255);
        DWORD old;
        VirtualProtect(place, 4, PAGE_EXECUTE_READWRITE, &old);
        *(INT_PTR*)place = *(INT_PTR*)place - (INT_PTR)slot + *(INT_PTR*)slot;
        VirtualProtect(place, 4, old, &old);
    }
}

extern "C" int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show)
{
    return AfxWinMain(instance, previous, commandLine, show);
}

extern "C" void WinMainCRTStartup(void)
{
    _pei386_runtime_relocator();
    __set_app_type(2);
    *__p__fmode() = 0;
    *__p__commode() = 0;
    (void)_adjust_fdiv;
    _controlfp(0x10000, 0x30000);
    _initterm(__xi_a, __xi_z);
    int argc;
    char** argv;
    char** envp;
    int newmode = 0;
    __getmainargs(&argc, &argv, &envp, 0, &newmode);
    _initterm(__xc_a, __xc_z);
    unsigned char* cmd = (unsigned char*)*__p__acmdln();
    if (*cmd == '"') {
        while (*++cmd != '"' && *cmd != 0) {
        }
        if (*cmd == '"') cmd++;
    } else {
        while (*cmd > ' ') cmd++;
    }
    while (*cmd != 0 && *cmd <= ' ') cmd++;
    STARTUPINFOA si;
    si.dwFlags = 0;
    GetStartupInfoA(&si);
    int result = WinMain(GetModuleHandleA(NULL), NULL, (LPSTR)cmd,
                         (si.dwFlags & STARTF_USESHOWWINDOW) ? si.wShowWindow : SW_SHOWDEFAULT);
    exit(result);
}

extern "C" void __std_terminate(void) { terminate(); }

extern "C" void __cdecl c1_DowngradeFuncInfo(DWORD* funcInfo)
{
    DWORD old;
    VirtualProtect(funcInfo, 4, PAGE_READWRITE, &old);
    funcInfo[0] = 0x19930520;
    VirtualProtect(funcInfo, 4, old, &old);
}

__asm__(
    ".text\n"
    ".globl ___CxxFrameHandler3\n"
    "___CxxFrameHandler3:\n"
    "    cmpl $0x19930520, (%eax)\n"
    "    je 1f\n"
    "    pushl %eax\n"
    "    call _c1_DowngradeFuncInfo\n"
    "    popl %eax\n"
    "1:  jmp *__imp____CxxFrameHandler\n"
    "\n"
    ".globl __chkstk\n"
    "__chkstk:\n"
    "    pushl %ecx\n"
    "    cmpl $0x1000, %eax\n"
    "    leal 8(%esp), %ecx\n"
    "    jb 3f\n"
    "2:  subl $0x1000, %ecx\n"
    "    subl $0x1000, %eax\n"
    "    testl %eax, (%ecx)\n"
    "    cmpl $0x1000, %eax\n"
    "    jae 2b\n"
    "3:  subl %eax, %ecx\n"
    "    movl %esp, %eax\n"
    "    testl %eax, (%ecx)\n"
    "    movl %ecx, %esp\n"
    "    movl (%eax), %ecx\n"
    "    movl 4(%eax), %eax\n"
    "    pushl %eax\n"
    "    ret\n"
    "\n"
    "c1_type_info_dtor:\n"
    "    movl %ecx, %eax\n"
    "    ret $4\n"
    ".section .rdata,\"dr\"\n"
    ".globl \"??_7type_info@@6B@\"\n"
    "\"??_7type_info@@6B@\":\n"
    "    .long c1_type_info_dtor\n"
    ".text\n");
