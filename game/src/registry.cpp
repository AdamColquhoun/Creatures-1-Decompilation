// ---- Overview (plain English) ----
// Reading and writing the game's settings in the Windows registry. The key is
// SOFTWARE\Gameware Development\Creatures 1\1.0, under both the machine and the
// user branch. Query* read raw bytes, Get* read with a default (writing the default
// back when the value is missing), Set* write a value. Return values are mostly
// ignored by the callers, so registry errors pass silently.
// Creatures.exe (Creatures 1) registry settings (reconstruction). Class declaration: src/registry.h.
// Compiler-generated, not reconstructed as source: the g_registry construction / destruction 0x0042ae40 / 0x0042ae70
// and its atexit registration (the original defines g_registry in sfcapp.cpp's unit; see src/sfcapp.cpp), the inline
// strcpy / strcat / strlen (rep movs / scas).
#include <windows.h>
#include <string.h>
#include "registry.h"

// RE_CLASS(CRegistry)
// RE_HOOK(CRegistry, 0x00414d40)
// RE_HOOK(~CRegistry, 0x00414ed0)
// RE_HOOK(Query, 0x00414ef0)
// RE_HOOK(QueryInt, 0x00414f40)
// RE_HOOK(QueryRect, 0x00414f60)
// RE_HOOK(QuerySize, 0x00414f80)
// RE_HOOK(GetString, 0x00414fa0)
// RE_HOOK(GetInt, 0x00415010)
// RE_HOOK(GetRect, 0x00415050)
// RE_HOOK(GetSize, 0x004150b0)
// RE_HOOK(SetBinary, 0x00415100)
// RE_HOOK(SetString, 0x00415140)
// RE_HOOK(SetInt, 0x00415190)
// RE_HOOK(SetRect, 0x004151d0)
// RE_HOOK(SetSize, 0x00415210)

// Builds "SOFTWARE\<company>\<product>\<version>", creates (or opens) it under the
// current user with full access, and opens it read-only under the local machine.
// Errors are not checked: a failed open leaves that handle unusable and every
// later call on it just fails.
// 0x00414d40
CRegistry::CRegistry(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char path[200];
    DWORD disposition;

    strcpy(path, "SOFTWARE\\");
    strcat(path, company);
    strcat(path, "\\");
    strcat(path, product);
    strcat(path, "\\");
    strcat(path, version);

    RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, "", REG_OPTION_NON_VOLATILE,
                    KEY_ALL_ACCESS, NULL, &m_hUser, &disposition);
    RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &m_hMachine);
}

// Closes both registry keys (runs when the program exits, g_registry is global).
// 0x00414ed0
CRegistry::~CRegistry()
{
    RegCloseKey(m_hMachine);
    RegCloseKey(m_hUser);
}

// Reads up to size bytes of a value into data. TRUE on success. The value's type
// is not checked, and a value bigger than size fails (ERROR_MORE_DATA).
// 0x00414ef0
BOOL CRegistry::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    DWORD type;
    HKEY key;

    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
    return RegQueryValueExA(key, name, NULL, &type, data, &size) == ERROR_SUCCESS;
}

// Reads a 4-byte integer setting.
// 0x00414f40
BOOL CRegistry::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    return Query(machine, name, (BYTE*)value, 4);
}

// Reads a rectangle (4 ints, 16 bytes) stored as binary.
// 0x00414f60
BOOL CRegistry::QueryRect(BOOL machine, LPCSTR name, RECT* value)
{
    return Query(machine, name, (BYTE*)value, 16);
}

// Reads a width/height pair (2 ints, 8 bytes) stored as binary.
// 0x00414f80
BOOL CRegistry::QuerySize(BOOL machine, LPCSTR name, SIZE* value)
{
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a text setting; if it can't be read, writes def to the registry and returns it.
// REVIEW-BUG R-GE-04: "can't be read" includes "longer than the buffer". A setting
// longer than size (e.g. a long folder path typed into the registry) is treated as
// missing and silently overwritten with the default.
// 0x00414fa0
void CRegistry::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (!Query(machine, name, (BYTE*)buffer, size))
    {
        SetString(machine, name, def);
        strcpy(buffer, def);
    }
}

// Reads an integer setting, or stores and returns def if it is missing.
// 0x00415010
void CRegistry::GetInt(BOOL machine, LPCSTR name, int* value, int def)
{
    if (!QueryInt(machine, name, value)) {
        SetInt(machine, name, def);
        *value = def;
    }
}

// Reads a rectangle setting (used for the main window's position), or stores and
// returns def.
// 0x00415050
void CRegistry::GetRect(BOOL machine, LPCSTR name, RECT* value, RECT def)
{
    if (!QueryRect(machine, name, value)) {
        SetRect(machine, name, def);
        value->left = def.left;
        value->top = def.top;
        value->right = def.right;
        value->bottom = def.bottom;
    }
}

// Reads a size setting, or stores and returns (cx, cy).
// 0x004150b0
void CRegistry::GetSize(BOOL machine, LPCSTR name, SIZE* value, int cx, int cy)
{
    if (!QuerySize(machine, name, value)) {
        SIZE size = { cx, cy };
        SetSize(machine, name, size);
        value->cx = cx;
        value->cy = cy;
    }
}

// Writes raw bytes as a REG_BINARY value.
// REVIEW-QUIRK R-GE-05: the machine key was opened with KEY_READ only, so every
// write with machine != 0 fails silently. This includes the Get* functions'
// "store the default" step for machine settings: those defaults are never saved.
// 0x00415100
BOOL CRegistry::SetBinary(BOOL machine, LPCSTR name, const BYTE* data, DWORD size)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, data, size) == ERROR_SUCCESS;
}

// Writes a text value (REG_SZ), including its terminating zero.
// 0x00415140
BOOL CRegistry::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    HKEY key;
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
    return RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, strlen(value) + 1) == ERROR_SUCCESS;
}

// Writes an integer value (REG_DWORD).
// 0x00415190
BOOL CRegistry::SetInt(BOOL machine, LPCSTR name, int value)
{
    // this+0 = m_hMachine (HKEY_LOCAL_MACHINE), this+4 = m_hUser (HKEY_CURRENT_USER)
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes a rectangle as 16 binary bytes.
// 0x004151d0
BOOL CRegistry::SetRect(BOOL machine, LPCSTR name, RECT value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)&value, 16) == ERROR_SUCCESS;
}

// Writes a size as 8 binary bytes.
// 0x00415210
BOOL CRegistry::SetSize(BOOL machine, LPCSTR name, SIZE value)
{
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)&value, 8) == ERROR_SUCCESS;
}
