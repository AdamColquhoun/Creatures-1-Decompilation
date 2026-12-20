// ---- Overview (plain English) ----
// Reads and writes settings in the Windows registry under SOFTWARE\<company>\<product>\<version>.
// Open uses both the per-user key (HKEY_CURRENT_USER, created if missing) and the machine-wide key
// (HKEY_LOCAL_MACHINE, read-only, written by the game's installer); OpenUser only the per-user one.
// The Get functions write the default back when a setting is missing. Much of OpenUser, GetString and
// SetString is the compiler's inlined strlen / strcpy / strcat, written out by the reconstruction.
// Hatchery.exe (Creatures 1 applet) registry settings (reconstruction). Class declaration: src/registryhandler.h.
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405820 scalar deleting destructor, 0x00405790 the AFX_CLASSINIT
// initializer (static object below), EH funclets 0x00405810 / 0x004058de (the implicit CObject::~CObject 0x00402880),
// the inline strcpy / strcat / strlen (rep movs / scas).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x004057a0)
// RE_HOOK(CRegistryHandler, 0x004057b0)
// RE_HOOK(~CRegistryHandler, 0x00405840)
// RE_HOOK(Open, 0x004058f0)
// RE_HOOK(OpenUser, 0x00405b70)
// RE_HOOK(Query, 0x00405de0)
// RE_HOOK(QueryPoint, 0x00405e40)
// RE_HOOK(GetString, 0x00405e70)
// RE_HOOK(GetPoint, 0x00405ee0)
// RE_HOOK(SetString, 0x00405f30)
// RE_HOOK(SetPoint, 0x00405f80)

// MFC run-time type info: the base class of CRegistryHandler is CObject.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x00405770
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// Returns the class descriptor above.
// 0x004057a0
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Constructor: not open yet. The key handles are left unset.
// 0x004057b0
CRegistryHandler::CRegistryHandler()
{
    m_valid = FALSE;
    m_company = NULL;
    m_product = NULL;
    m_version = NULL;
}

// Destructor: closes both keys and frees the name copies.
// 0x00405840
CRegistryHandler::~CRegistryHandler()
{
    // REVIEW-BUG R-HAT-22: m_hMachine and m_hUser are not initialised by the constructor, and OpenUser never
    // sets m_hMachine. So RegCloseKey is called on a random value whenever a key was not opened (every
    // OpenUser handler, and every failed Open). Usually that just fails, but it could close some unrelated
    // handle that happens to have that value.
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

// Opens the key under HKCU (created if needed, full access) and under HKLM (read only); both must
// succeed. Used for the game's key "Gameware Development\Creatures 1\1.0".
// 0x004058f0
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

    if (m_company != NULL && m_product != NULL && m_version != NULL)
    {
        char key[128];
        DWORD disposition;

        strcpy(key, "SOFTWARE\\");
        strcat(key, m_company);
        strcat(key, "\\");
        strcat(key, m_product);
        strcat(key, "\\");
        strcat(key, m_version);

        // REVIEW-QUIRK R-HAT-23: if the HKLM key is missing, the whole Open fails even though the HKCU key was
        // created and opened; the HKCU handle stays open until the destructor.
        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) == ERROR_SUCCESS &&
            RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_READ, &m_hMachine) == ERROR_SUCCESS)
        {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Like Open but only the per-user key; used for the Hatchery's own key
// "Creatures 1\Hatchery\1.0" (window position, egg set). Same steps as Open, with the string
// functions written out: copy the three names, then build "SOFTWARE\company\product\version".
// The 128-byte key buffer is enough for the fixed names used.
// 0x00405b70
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char key[128];
    DWORD disposition;
    unsigned int len;
    unsigned int cnt;
    char c;
    const char* s;
    const char* src;
    char* d;

    // m_company = new char[strlen(company) + 1]; strcpy(m_company, company);
    len = 0xffffffff;
    s = company;
    do {
        if (len == 0) break;
        len = len - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_company = (char*)operator new(~len);
    if (m_company != NULL) {
        d = m_company;
        len = 0xffffffff;
        do {
            s = company;
            if (len == 0) break;
            len = len - 1;
            s = company + 1;
            c = *company;
            company = s;
        } while (c != '\0');
        len = ~len;
        src = s - len;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }
    }

    // m_product
    len = 0xffffffff;
    s = product;
    do {
        if (len == 0) break;
        len = len - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_product = (char*)operator new(~len);
    if (m_product != NULL) {
        d = m_product;
        len = 0xffffffff;
        do {
            s = product;
            if (len == 0) break;
            len = len - 1;
            s = product + 1;
            c = *product;
            product = s;
        } while (c != '\0');
        len = ~len;
        src = s - len;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }
    }

    // m_version
    len = 0xffffffff;
    s = version;
    do {
        if (len == 0) break;
        len = len - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_version = (char*)operator new(~len);
    if (m_version != NULL) {
        d = m_version;
        len = 0xffffffff;
        do {
            s = version;
            if (len == 0) break;
            len = len - 1;
            s = version + 1;
            c = *version;
            version = s;
        } while (c != '\0');
        len = ~len;
        src = s - len;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }
    }

    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        const char* sep = "\\";
        const char* prefix = "SOFTWARE\\";
        const char* scan;
        int k;

        // strcpy(key, "SOFTWARE\\");
        len = 0xffffffff;
        s = prefix;
        do {
            scan = s;
            if (len == 0) break;
            len = len - 1;
            scan = s + 1;
            c = *s;
            s = scan;
        } while (c != '\0');
        len = ~len;
        src = scan - len;
        d = key;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }

        // strcat(key, m_company);
        len = 0xffffffff;
        s = m_company;
        do {
            scan = s;
            if (len == 0) break;
            len = len - 1;
            scan = s + 1;
            c = *s;
            s = scan;
        } while (c != '\0');
        len = ~len;
        k = -1;
        s = key;
        do {
            d = (char*)s;
            if (k == 0) break;
            k = k - 1;
            d = (char*)s + 1;
            c = *s;
            s = d;
        } while (c != '\0');
        src = scan - len;
        d = d - 1;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }

        // strcat(key, "\\");
        len = 0xffffffff;
        s = sep;
        do {
            scan = s;
            if (len == 0) break;
            len = len - 1;
            scan = s + 1;
            c = *s;
            s = scan;
        } while (c != '\0');
        len = ~len;
        k = -1;
        s = key;
        do {
            d = (char*)s;
            if (k == 0) break;
            k = k - 1;
            d = (char*)s + 1;
            c = *s;
            s = d;
        } while (c != '\0');
        src = scan - len;
        d = d - 1;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }

        // strcat(key, m_product);
        len = 0xffffffff;
        s = m_product;
        do {
            scan = s;
            if (len == 0) break;
            len = len - 1;
            scan = s + 1;
            c = *s;
            s = scan;
        } while (c != '\0');
        len = ~len;
        k = -1;
        s = key;
        do {
            d = (char*)s;
            if (k == 0) break;
            k = k - 1;
            d = (char*)s + 1;
            c = *s;
            s = d;
        } while (c != '\0');
        src = scan - len;
        d = d - 1;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }

        // strcat(key, "\\");
        len = 0xffffffff;
        s = sep;
        do {
            scan = s;
            if (len == 0) break;
            len = len - 1;
            scan = s + 1;
            c = *s;
            s = scan;
        } while (c != '\0');
        len = ~len;
        k = -1;
        s = key;
        do {
            d = (char*)s;
            if (k == 0) break;
            k = k - 1;
            d = (char*)s + 1;
            c = *s;
            s = d;
        } while (c != '\0');
        src = scan - len;
        d = d - 1;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
            d = d + 1;
        }

        // strcat(key, m_version);
        len = 0xffffffff;
        s = m_version;
        do {
            scan = s;
            if (len == 0) break;
            len = len - 1;
            scan = s + 1;
            c = *s;
            s = scan;
        } while (c != '\0');
        len = ~len;
        k = -1;
        s = key;
        do {
            d = (char*)s;
            if (k == 0) break;
            k = k - 1;
            d = (char*)s + 1;
            c = *s;
            s = d;
        } while (c != '\0');
        src = scan - len;
        d = d - 1;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)src;
            src = src + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *src;
            src = src + 1;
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

// Reads a raw value of up to `size` bytes from HKLM (machine nonzero) or HKCU. The type is not checked.
// 0x00405de0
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

// Reads an 8-byte POINT (x, y).
// 0x00405e40
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string; if it is missing (or longer than the buffer), writes the default to the registry and
// copies the default into the buffer. If the handler is not open, the buffer is left untouched.
// REVIEW-QUIRK R-HAT-24: a stored string too long for the buffer is treated as missing and overwritten by
// the default; writing to the read-only HKLM key fails silently.
// 0x00405e70
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    char cVar1;
    BOOL iVar2;
    DWORD uVar3;
    DWORD uVar4;
    LPCSTR pcVar5;

    if (m_valid != 0) {
        iVar2 = Query(machine, name, (BYTE*)buffer, size);
        if (iVar2 == 0) {
            SetString(machine, name, def);
            // The loops below are the compiler's inline strcpy(buffer, def).
            uVar3 = 0xffffffff;
            do {
                pcVar5 = def;
                if (uVar3 == 0) break;
                uVar3 = uVar3 - 1;
                pcVar5 = def + 1;
                cVar1 = *def;
                def = pcVar5;
            } while (cVar1 != '\0');
            uVar3 = ~uVar3;
            pcVar5 = pcVar5 - uVar3;
            for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
                *(DWORD*)buffer = *(const DWORD*)pcVar5;
                pcVar5 = pcVar5 + 4;
                buffer = buffer + 4;
            }
            for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
                *buffer = *pcVar5;
                pcVar5 = pcVar5 + 1;
                buffer = buffer + 1;
            }
        }
    }
}

// Reads a POINT; if missing, writes and returns the default.
// 0x00405ee0
void CRegistryHandler::GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def)
{
    if (m_valid != 0) {
        BOOL iVar2 = QueryPoint(machine, name, value);
        if (iVar2 == 0) {
            SetPoint(machine, name, def);
            *value = *def;
        }
    }
}

// Writes a string value (REG_SZ), length including the terminator.
// 0x00405f30
BOOL CRegistryHandler::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    char cVar1;
    LONG result;
    DWORD remaining;
    HKEY key;
    const char* p;

    if (m_valid == 0) {
        return FALSE;
    }
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
    remaining = 0xffffffff;
    p = value;
    do {
        if (remaining == 0) break;
        remaining = remaining - 1;
        cVar1 = *p;
        p = p + 1;
    } while (cVar1 != '\0');
    result = RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, ~remaining);
    return result == ERROR_SUCCESS;
}

// Writes an 8-byte POINT as binary data.
// 0x00405f80
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}

