// ---- Overview (plain English) ----
// CRegistryHandler: a small helper for the Windows registry, shared by all the Creatures 1 kits.
// Open / OpenUser build the key name "SOFTWARE\<company>\<product>\<version>" and open it under
// HKEY_CURRENT_USER (per user, writable, created if missing) and, for Open only, also under
// HKEY_LOCAL_MACHINE (machine-wide, read-only). The accessors then read or write strings, integers
// and points in one of the two keys (machine = TRUE picks HKLM). The Get* calls write the default
// back when a value is missing. In the Observation Kit: the game folder (HKLM "...\Creatures 1\1.0"
// "Main Directory"), the toolbar entry "Tool6" (HKCU, same key) and the kit's own settings (HKCU
// "...\Creatures 1\Overview Kit\1.0").
// The long loops in OpenUser and GetString are the compiler's inlined strlen / strcpy / strcat,
// written out instruction by instruction.
// observation.exe (Creatures 1 applet "Observation Kit") registry settings (reconstruction; tick 1-3 scaffold (queue 2); the same source as
// Funeral Kit's, Injector's, Score Kit's and Hatchery's, ported from applets/funeralkit src/registryhandler.cpp minus its 4 CString-name
// members; the reference bodies are refs/registry/ref.cpp). Class declaration: src/registryhandler.h.
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00404390 scalar deleting destructor, 0x00404300 the AFX_CLASSINIT
// initializer (static object below, 0x0040a500; thunk 0x004042f0), EH funclets 0x00404380 / 0x0040444e (the implicit CObject::~CObject,
// the app file's inline copy 0x004021a0), the inline strcpy / strcat / strlen (rep movs / scas).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x00404310)
// RE_HOOK(CRegistryHandler, 0x00404320)
// RE_HOOK(~CRegistryHandler, 0x004043b0)
// RE_HOOK(Open, 0x00404460)
// RE_HOOK(OpenUser, 0x004046e0)
// RE_HOOK(Query, 0x00404950)
// RE_HOOK(QueryInt, 0x004049b0)
// RE_HOOK(QueryPoint, 0x004049e0)
// RE_HOOK(GetString, 0x00404a10)
// RE_HOOK(GetInt, 0x00404a80)
// RE_HOOK(GetPoint, 0x00404ac0)
// RE_HOOK(SetString, 0x00404b10)
// RE_HOOK(SetInt, 0x00404b60)
// RE_HOOK(SetPoint, 0x00404ba0)

// MFC plumbing (IMPLEMENT_DYNAMIC): base class and run-time class record.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x004042e0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// MFC run-time type information: says "I am a CRegistryHandler".
// 0x00404310
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Constructor: not open, no names.
// 0x00404320
CRegistryHandler::CRegistryHandler()
{
    m_valid = FALSE;
    m_company = NULL;
    m_product = NULL;
    m_version = NULL;
}

// Destructor: closes both keys and frees the name copies.
// 0x004043b0
CRegistryHandler::~CRegistryHandler()
{
    // REVIEW-BUG R-OBS-08: the key handles are never initialised. The sheet's settings object only uses
    // OpenUser, which never opens the HKLM key, so its destructor passes heap garbage to RegCloseKey (and
    // the app's local objects pass stack garbage when Open fails). Usually Windows just returns an error,
    // but a garbage value that happens to be a real handle closes some other key. Same as R-INJ-32.
    RegCloseKey(m_hMachine);
    RegCloseKey(m_hUser);
    if (m_company != NULL) {
        delete[] m_company;
    }
    if (m_product != NULL) {
        delete[] m_product;
    }
    if (m_version != NULL) {
        delete[] m_version;
    }
}

// Opens SOFTWARE\company\product\version in both hives (HKCU created if missing, HKLM read-only).
// TRUE only if both worked.
// 0x00404460
BOOL CRegistryHandler::Open(LPCSTR company, LPCSTR product, LPCSTR version)
{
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
        char key[128];
        DWORD disposition;

        strcpy(key, "SOFTWARE\\");
        strcat(key, m_company);
        strcat(key, "\\");
        strcat(key, m_product);
        strcat(key, "\\");
        strcat(key, m_version);

        // If the HKCU key opens but the HKLM one does not, FALSE is returned with the HKCU key left open (the
        // destructor closes it). key is 128 bytes; the names used here are short.
        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) == ERROR_SUCCESS &&
            RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_READ, &m_hMachine) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Like Open, but only the per-user (HKCU) key, created if missing. Used for the kit's own settings.
// 0x004046e0
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char key[128];
    DWORD disposition;
    unsigned int n;
    unsigned int w;
    int k;
    char c;
    const char* s;
    const char* ss;
    char* d;

    // The loops below copy the three names (as Open does) and build the key name.
    // m_company = copy of company
    n = 0xffffffff;
    s = company;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_company = (char*)operator new(~n);
    if (m_company != NULL) {
        n = 0xffffffff;
        s = company;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        d = m_company;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }
    }

    // m_product = copy of product
    n = 0xffffffff;
    s = product;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_product = (char*)operator new(~n);
    if (m_product != NULL) {
        n = 0xffffffff;
        s = product;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        d = m_product;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }
    }

    // m_version = copy of version
    n = 0xffffffff;
    s = version;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_version = (char*)operator new(~n);
    if (m_version != NULL) {
        n = 0xffffffff;
        s = version;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        d = m_version;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }
    }

    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        n = 0xffffffff;
        s = "SOFTWARE\\";
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        d = key;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }

        // strcat(key, m_company)
        n = 0xffffffff;
        s = m_company;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        k = -1;
        d = key;
        do {
            if (k == 0) break;
            k = k - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        s = "\\";
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        k = -1;
        d = key;
        do {
            if (k == 0) break;
            k = k - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }

        // strcat(key, m_product)
        n = 0xffffffff;
        s = m_product;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        k = -1;
        d = key;
        do {
            if (k == 0) break;
            k = k - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        s = "\\";
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        k = -1;
        d = key;
        do {
            if (k == 0) break;
            k = k - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }

        // strcat(key, m_version)
        n = 0xffffffff;
        s = m_version;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        n = ~n;
        ss = s - n;
        k = -1;
        d = key;
        do {
            if (k == 0) break;
            k = k - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)ss;
            ss = ss + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *ss;
            ss = ss + 1;
            d = d + 1;
        }

        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Reads a raw value of at most size bytes from the chosen key; TRUE on success.
// 0x00404950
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

// Reads a 4-byte integer value.
// 0x004049b0
BOOL CRegistryHandler::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 4);
}

// Reads an 8-byte point value (x, y).
// 0x004049e0
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string value into buffer; if it is missing, writes def into the registry and into buffer.
// 0x00404a10
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (m_valid != 0) {
        // REVIEW-QUIRK R-OBS-21: "missing" also covers "longer than the buffer" (ERROR_MORE_DATA). A long value
        // is then replaced by the default: overwritten in HKCU, or (HKLM is read-only) just ignored in favour
        // of the default, e.g. a Main Directory path of 96 or more characters becomes "C:\". The default is
        // copied into buffer without checking size either. Same as R-INJ-33.
        if (Query(machine, name, (BYTE*)buffer, size) == 0) {
            SetString(machine, name, def);

            DWORD len = 0xffffffff;
            const char* p;
            char c;
            do {
                p = def;
                if (len == 0) break;
                len = len - 1;
                p = def + 1;
                c = *def;
                def = p;
            } while (c != '\0');

            len = ~len;
            p = p - len;
            for (DWORD n = len >> 2; n != 0; n = n - 1) {
                *(DWORD*)buffer = *(const DWORD*)p;
                p = p + 4;
                buffer = buffer + 4;
            }
            for (len = len & 3; len != 0; len = len - 1) {
                *buffer = *p;
                p = p + 1;
                buffer = buffer + 1;
            }
        }
    }
}

// Reads an integer; if missing, stores def in the registry and in *value.
// 0x00404a80
void CRegistryHandler::GetInt(BOOL machine, LPCSTR name, int* value, int def)
{
    if (m_valid) {
        if (!QueryInt(machine, name, value)) {
            SetInt(machine, name, def);
            *value = def;
        }
    }
}

// Reads a point; if missing, stores *def in the registry and in *value.
// 0x00404ac0
void CRegistryHandler::GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def)
{
    if (m_valid) {
        if (!QueryPoint(machine, name, value)) {
            SetPoint(machine, name, def);
            *value = *def;
        }
    }
}

// Writes a string value (REG_SZ, length including the terminating zero).
// 0x00404b10
BOOL CRegistryHandler::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    HKEY key;
    DWORD count;
    const char* p;
    char c;

    if (!m_valid) {
        return FALSE;
    }
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
    count = 0xffffffff;
    p = value;
    do {
        if (count == 0) break;
        count = count - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    return RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, ~count) == ERROR_SUCCESS;
}

// Writes a 4-byte integer value (REG_DWORD).
// 0x00404b60
BOOL CRegistryHandler::SetInt(BOOL machine, LPCSTR name, int value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes a point as 8 raw bytes (REG_BINARY).
// 0x00404ba0
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}
