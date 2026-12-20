// ---- Overview (plain English) ----
// Reads and writes settings in the Windows registry under SOFTWARE\<company>\<product>\<version>.
// Open uses both the per-user (HKEY_CURRENT_USER, created if missing) and the machine-wide
// (HKEY_LOCAL_MACHINE, read-only) key; OpenUser only the per-user one. The Get functions write the
// default value back when a setting is missing, so the registry fills itself in on first run.
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) registry settings (reconstruction; the same source as Hatchery's,
// plus QueryInt / GetInt / SetInt). Class declaration: src/registryhandler.h.
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405050 scalar deleting destructor, 0x00404fc0 the AFX_CLASSINIT
// initializer (static object below; thunk 0x00404fb0), EH funclets 0x00405040 / 0x0040510e (the implicit CObject::~CObject
// 0x00401300), the inline strcpy / strcat / strlen (rep movs / scas).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x00404fd0)
// RE_HOOK(CRegistryHandler, 0x00404fe0)
// RE_HOOK(~CRegistryHandler, 0x00405070)
// RE_HOOK(Open, 0x00405120)
// RE_HOOK(OpenUser, 0x004053a0)
// RE_HOOK(Query, 0x00405610)
// RE_HOOK(QueryInt, 0x00405670)
// RE_HOOK(QueryPoint, 0x004056a0)
// RE_HOOK(GetString, 0x004056d0)
// RE_HOOK(GetInt, 0x00405740)
// RE_HOOK(GetPoint, 0x00405780)
// RE_HOOK(SetString, 0x004057d0)
// RE_HOOK(SetInt, 0x00405820)
// RE_HOOK(SetPoint, 0x00405860)

// MFC run-time type info: the base class of CRegistryHandler is CObject.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x00404fa0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// Returns the class descriptor above.
// 0x00404fd0
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Constructor: not open yet. The two key handles are left unset.
// 0x00404fe0
CRegistryHandler::CRegistryHandler()
{
    m_valid = FALSE;
    m_company = NULL;
    m_product = NULL;
    m_version = NULL;
}

// Destructor: closes both keys and frees the name copies.
// 0x00405070
CRegistryHandler::~CRegistryHandler()
{
    // CObject base (vtable +0x00), m_company +0x08, m_product +0x0c, m_version +0x10,
    // m_hMachine +0x14, m_hUser +0x18. The vtable store, SEH frame and the
    // ~CObject() call (funclet 0x0040510e) are compiler-generated.
    // REVIEW-BUG R-SCO-29: m_hMachine and m_hUser are never initialised by the constructor, and OpenUser never
    // sets m_hMachine. Whenever a key was not opened, RegCloseKey is called on a random value. Usually that
    // just fails, but it could close an unrelated handle that happens to have that value.
    RegCloseKey(m_hMachine);
    RegCloseKey(m_hUser);
    if (m_company != NULL) {
        operator delete(m_company);   // Ordinal_731
    }
    if (m_product != NULL) {
        operator delete(m_product);   // Ordinal_731
    }
    if (m_version != NULL) {
        operator delete(m_version);   // Ordinal_731
    }
}

// Opens the key under HKCU (creating it if needed, full access) and under HKLM (read only). Both must
// succeed. Used for the game's own key "Gameware Development\Creatures 1\1.0".
// The 128-byte key buffer is enough for the fixed names used by the kit.
// 0x00405120
BOOL CRegistryHandler::Open(LPCSTR company, LPCSTR product, LPCSTR version)
{
    m_company = new char[strlen(company) + 1];
    if (m_company != NULL)
        strcpy(m_company, company);
    m_product = new char[strlen(product) + 1];
    if (m_product != NULL)
        strcpy(m_product, product);
    m_version = new char[strlen(version) + 1];
    if (m_version != NULL)
        strcpy(m_version, version);
    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        char key[128];
        DWORD disposition;
        strcpy(key, "SOFTWARE\\");
        strcat(key, m_company);
        strcat(key, "\\");
        strcat(key, m_product);
        strcat(key, "\\");
        strcat(key, m_version);
        // REVIEW-QUIRK R-SCO-30: if HKCU works but HKLM does not (the game was never installed for the machine),
        // the whole Open fails, so even the per-user settings are unavailable; the HKCU handle stays open until
        // the destructor.
        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &m_hUser,
                            &disposition) == ERROR_SUCCESS &&
            RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_READ, &m_hMachine) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Like Open, but only the per-user key (the kit's own settings, "Creatures 1\Score Kit\1.0").
// 0x004053a0
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
{
    DWORD disposition;
    char key[128];

    m_company = new char[strlen(company) + 1];
    if (m_company != NULL) {
        strcpy(m_company, company);
    }
    m_product = new char[strlen(product) + 1];
    if (m_product != NULL) {
        strcpy(m_product, product);
    }
    m_version = new char[strlen(version) + 1];
    if (m_version != NULL) {
        strcpy(m_version, version);
    }

    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        strcpy(key, "SOFTWARE\\");
        strcat(key, m_company);
        strcat(key, "\\");
        strcat(key, m_product);
        strcat(key, "\\");
        strcat(key, m_version);

        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Reads a raw value of up to `size` bytes from the HKLM (machine nonzero) or HKCU key. The value's type is
// not checked.
// 0x00405610
BOOL CRegistryHandler::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    if (!m_valid) {
        return FALSE;
    }
    DWORD cb = size;
    HKEY key = machine ? m_hMachine : m_hUser;
    DWORD type;
    return RegQueryValueExA(key, name, NULL, &type, data, &cb) == ERROR_SUCCESS;
}

// Reads a 4-byte integer.
// 0x00405670
BOOL CRegistryHandler::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 4);
}

// Reads an 8-byte POINT (x, y).
// 0x004056a0
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string; if it is missing (or does not fit in the buffer), writes the default to the registry
// and copies the default into the buffer.
// REVIEW-QUIRK R-SCO-31: a stored string longer than the buffer counts as "missing", so it is replaced
// by the default in the registry. For the HKLM key (opened read-only) the write back fails silently.
// When the handler is not open the buffer is left untouched (callers must pre-fill it).
// 0x004056d0
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (m_valid != 0) {
        if (Query(machine, name, (BYTE*)buffer, size) == 0) {
            SetString(machine, name, def);

            // The two loops below are the compiler's inline strcpy(buffer, def): measure, then copy.
            // inlined strlen (repne scasb), length includes the terminator
            DWORD count = 0xffffffff;
            const char* scan = def;
            const char* next;
            char c;
            do {
                next = scan;
                if (count == 0) break;
                count = count - 1;
                next = scan + 1;
                c = *scan;
                scan = next;
            } while (c != '\0');
            count = ~count;

            // inlined strcpy (rep movsd, then rep movsb)
            const char* src = next - count;
            for (DWORD words = count >> 2; words != 0; words = words - 1) {
                *(DWORD*)buffer = *(const DWORD*)src;
                src = src + 4;
                buffer = buffer + 4;
            }
            for (DWORD rest = count & 3; rest != 0; rest = rest - 1) {
                *buffer = *src;
                src = src + 1;
                buffer = buffer + 1;
            }
        }
    }
}

// Reads an integer; if missing, writes and returns the default.
// 0x00405740
void CRegistryHandler::GetInt(BOOL machine, LPCSTR name, int* value, int def)
{
    if (m_valid) {
        if (!QueryInt(machine, name, value)) {
            SetInt(machine, name, def);
            *value = def;
        }
    }
}

// Reads a POINT; if missing, writes and returns the default.
// 0x00405780
void CRegistryHandler::GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def)
{
    if (m_valid) {
        if (!QueryPoint(machine, name, value)) {
            SetPoint(machine, name, def);
            *value = *def;
        }
    }
}

// Writes a string value (REG_SZ).
// 0x004057d0
BOOL CRegistryHandler::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    if (!m_valid)
        return FALSE;
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, strlen(value) + 1) == ERROR_SUCCESS;
}

// Writes a 4-byte integer (REG_DWORD).
// 0x00405820
BOOL CRegistryHandler::SetInt(BOOL machine, LPCSTR name, int value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes an 8-byte POINT as binary data.
// 0x00405860
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}
