// ---- Overview (plain English) ----
// A small wrapper around the Windows registry, where the game keeps its settings
// (folder paths, CD drive, window position, sound options, ...). Each setting can
// be read from the per-machine key (HKEY_LOCAL_MACHINE, written by the installer,
// read-only here) or the per-user key (HKEY_CURRENT_USER, read and write). The
// "Get" functions return a default, and store it, when a value is missing.
// There is one global instance, g_registry.
// Creatures.exe (Creatures 1) registry settings (reconstruction; members in src/registry.cpp): one key
// "SOFTWARE\<company>\<product>\<version>", created under HKEY_CURRENT_USER and opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key). The Get* accessors
// write the default back when the value is missing. No RTTI, no vtable (the same class as Creatures 2's CRegistry).
#pragma once
#include <windows.h>
#include "layout_check.h"

// The two open registry keys; every function's first argument picks one of them.
class CRegistry {  // 0x8 bytes
public:
    HKEY m_hMachine;  // +0x0 under HKEY_LOCAL_MACHINE (KEY_READ)
    HKEY m_hUser;     // +0x4 under HKEY_CURRENT_USER

    CRegistry(LPCSTR company, LPCSTR product, LPCSTR version);                 // 0x00414d40
    ~CRegistry();                                                              // 0x00414ed0
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);             // 0x00414ef0
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                     // 0x00414f40 (Query, 4 bytes)
    BOOL QueryRect(BOOL machine, LPCSTR name, RECT* value);                   // 0x00414f60 (Query, 16 bytes)
    BOOL QuerySize(BOOL machine, LPCSTR name, SIZE* value);                   // 0x00414f80 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x00414fa0
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);              // 0x00415010
    void GetRect(BOOL machine, LPCSTR name, RECT* value, RECT def);           // 0x00415050 (the main window position)
    void GetSize(BOOL machine, LPCSTR name, SIZE* value, int cx, int cy);     // 0x004150b0
    BOOL SetBinary(BOOL machine, LPCSTR name, const BYTE* data, DWORD size);  // 0x00415100 REG_BINARY
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                   // 0x00415140 REG_SZ
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                        // 0x00415190 REG_DWORD
    BOOL SetRect(BOOL machine, LPCSTR name, RECT value);                      // 0x004151d0 REG_BINARY, 16 bytes
    BOOL SetSize(BOOL machine, LPCSTR name, SIZE value);                      // 0x00415210 REG_BINARY, 8 bytes
};
#ifdef _MSC_VER
VALIDATE_SIZE(CRegistry, 0x8);
#endif
extern CRegistry g_registry;  // 0x0043def0 the game's settings ("Gameware Development", "Creatures 1", "1.0")
