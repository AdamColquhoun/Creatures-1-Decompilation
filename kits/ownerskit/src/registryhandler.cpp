// ---- Overview (plain English) ----
// The registry helper's code (see registryhandler.h). Open / OpenUser are long because every string
// copy and concatenation was inlined by the compiler: each "len = 0xffffffff ... ~len" block is a
// strlen, and each pair of "4 bytes at a time, then the rest" loops is a memcpy.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") registry settings (reconstruction; ticks 1-2 scaffold (queue 2); the same source as
// Breeder's Kit's, Funeral Kit's, Injector's, Score Kit's, Observation's and Hatchery's, ported from applets/breederskit
// src/registryhandler.cpp (read-only; its tick 1-2 scaffold archive/refinstall-g1-2/src-scaffold/registryhandler.cpp there), re-keyed
// from this exe's bytes (archive/logs/verify-ported-g1.log); the reference bodies are refs/registry/ref.cpp). Class declaration:
// src/registryhandler.h (ORIGINAL BUG / QUIRK notes there).
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040b970 scalar deleting destructor, 0x0040b8e0 the AFX_CLASSINIT
// initializer (static object below, 0x00412924; thunk 0x0040b8d0), EH funclets 0x0040b960 / 0x0040ba2e (the implicit CObject::~CObject,
// COwnerSheet's file's inline copy 0x00402320), the inline strcpy / strcat / strlen (rep movs / scas).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x0040b8f0)
// RE_HOOK(CRegistryHandler, 0x0040b900)
// RE_HOOK(~CRegistryHandler, 0x0040b990)
// RE_HOOK(Open, 0x0040ba40)
// RE_HOOK(OpenUser, 0x0040bcc0)
// RE_HOOK(Query, 0x0040bf30)
// RE_HOOK(QueryInt, 0x0040bf90)
// RE_HOOK(QueryPoint, 0x0040bfc0)
// RE_HOOK(GetString, 0x0040bff0)
// RE_HOOK(GetInt, 0x0040c060)
// RE_HOOK(GetPoint, 0x0040c0a0)
// RE_HOOK(SetString, 0x0040c0f0)
// RE_HOOK(SetInt, 0x0040c140)
// RE_HOOK(SetPoint, 0x0040c180)

// MFC helper: tells the runtime-class system that CRegistryHandler derives from CObject.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x0040b8c0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// MFC boilerplate: returns this class's runtime-class record.
// 0x0040b8f0
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Not opened yet. (The two key handles are left unset: see the ORIGINAL BUG in the header.)
// 0x0040b900
CRegistryHandler::CRegistryHandler()
{
    m_valid = FALSE;
    m_company = NULL;
    m_product = NULL;
    m_version = NULL;
}

// Closes both keys (even if they were never opened) and frees the name copies.
// 0x0040b990
CRegistryHandler::~CRegistryHandler()
{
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

// Remembers copies of the three names, builds "SOFTWARE\<company>\<product>\<version>", creates /
// opens that key under HKEY_CURRENT_USER (full access) and opens it read-only under
// HKEY_LOCAL_MACHINE. Returns TRUE only if both worked.
// 0x0040ba40
BOOL CRegistryHandler::Open(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char key[128];
    DWORD disposition;
    const char* s;
    char* d;
    char c;
    unsigned int len;
    unsigned int cnt;
    int dl;

    // m_company = copy of company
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
        len = 0xffffffff;
        s = company;
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        s = company;
        d = m_company;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }
    }

    // m_product = copy of product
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
        len = 0xffffffff;
        s = product;
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        s = product;
        d = m_product;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }
    }

    // m_version = copy of version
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
        len = 0xffffffff;
        s = version;
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        s = version;
        d = m_version;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }
    }

    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        len = 0xffffffff;
        s = "SOFTWARE\\";
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        s = "SOFTWARE\\";
        d = key;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_company)
        len = 0xffffffff;
        s = m_company;
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        dl = -1;
        d = key;
        do {
            if (dl == 0) break;
            dl = dl - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        s = m_company;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        len = 0xffffffff;
        s = "\\";
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        dl = -1;
        d = key;
        do {
            if (dl == 0) break;
            dl = dl - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        s = "\\";
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_product)
        len = 0xffffffff;
        s = m_product;
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        dl = -1;
        d = key;
        do {
            if (dl == 0) break;
            dl = dl - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        s = m_product;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        len = 0xffffffff;
        s = "\\";
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        dl = -1;
        d = key;
        do {
            if (dl == 0) break;
            dl = dl - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        s = "\\";
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_version)
        len = 0xffffffff;
        s = m_version;
        do {
            if (len == 0) break;
            len = len - 1;
            c = *s;
            s = s + 1;
        } while (c != '\0');
        len = ~len;
        dl = -1;
        d = key;
        do {
            if (dl == 0) break;
            dl = dl - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        d = d - 1;
        s = m_version;
        for (cnt = len >> 2; cnt != 0; cnt = cnt - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (cnt = len & 3; cnt != 0; cnt = cnt - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // Both keys must open; if HKLM fails, the already-opened HKCU key is kept but unusable.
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

// Like Open, but only for HKEY_CURRENT_USER (the kit's own settings key).
// 0x0040bcc0
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char key[128];
    DWORD disposition;
    unsigned int n;
    unsigned int u;
    int i;
    const char* p;
    const char* s;
    char* d;
    char c;

    // m_company = copy of company
    n = 0xffffffff;
    p = company;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    m_company = (char*)operator new(~n);
    if (m_company != NULL) {
        n = 0xffffffff;
        p = company;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        s = p - n;
        d = m_company;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }
    }

    // m_product = copy of product
    n = 0xffffffff;
    p = product;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    m_product = (char*)operator new(~n);
    if (m_product != NULL) {
        n = 0xffffffff;
        p = product;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        s = p - n;
        d = m_product;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }
    }

    // m_version = copy of version
    n = 0xffffffff;
    p = version;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    m_version = (char*)operator new(~n);
    if (m_version != NULL) {
        n = 0xffffffff;
        p = version;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        s = p - n;
        d = m_version;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }
    }

    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        n = 0xffffffff;
        p = "SOFTWARE\\";
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        s = p - n;
        d = key;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_company)
        n = 0xffffffff;
        p = m_company;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        i = -1;
        d = key;
        do {
            if (i == 0) break;
            i = i - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        s = p - n;
        d = d - 1;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        p = "\\";
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        i = -1;
        d = key;
        do {
            if (i == 0) break;
            i = i - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        s = p - n;
        d = d - 1;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_product)
        n = 0xffffffff;
        p = m_product;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        i = -1;
        d = key;
        do {
            if (i == 0) break;
            i = i - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        s = p - n;
        d = d - 1;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        p = "\\";
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        i = -1;
        d = key;
        do {
            if (i == 0) break;
            i = i - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        s = p - n;
        d = d - 1;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_version)
        n = 0xffffffff;
        p = m_version;
        do {
            if (n == 0) break;
            n = n - 1;
            c = *p;
            p = p + 1;
        } while (c != '\0');
        n = ~n;
        i = -1;
        d = key;
        do {
            if (i == 0) break;
            i = i - 1;
            c = *d;
            d = d + 1;
        } while (c != '\0');
        s = p - n;
        d = d - 1;
        for (u = n >> 2; u != 0; u = u - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (u = n & 3; u != 0; u = u - 1) {
            *d = *s;
            s = s + 1;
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

// Reads a value of up to "size" bytes into "data". Returns FALSE if not open or not found.
// 0x0040bf30
BOOL CRegistryHandler::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    if (!m_valid)
        return FALSE;

    DWORD cb = size;
    HKEY key = machine ? m_hMachine : m_hUser;
    DWORD type;
    return RegQueryValueExA(key, name, NULL, &type, data, &cb) == ERROR_SUCCESS;
}

// Reads a 4-byte number.
// 0x0040bf90
BOOL CRegistryHandler::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 4);
}

// Reads an 8-byte point (x, y).
// 0x0040bfc0
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string; if it is missing, stores "def" as the value and returns that instead.
// (Does nothing at all, leaving "buffer" as it was, if the key was not opened.)
// 0x0040bff0
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (m_valid) {
        if (!Query(machine, name, (BYTE*)buffer, size)) {
            SetString(machine, name, def);
            strcpy(buffer, def);
        }
    }
}

// Reads a number; if it is missing, stores "def" and returns that instead.
// 0x0040c060
void CRegistryHandler::GetInt(BOOL machine, LPCSTR name, int* value, int def)
{
    if (m_valid) {
        if (!QueryInt(machine, name, value)) {
            SetInt(machine, name, def);
            *value = def;
        }
    }
}

// Reads a point; if it is missing, stores "def" and returns that instead.
// 0x0040c0a0
void CRegistryHandler::GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def)
{
    if (m_valid) {
        if (!QueryPoint(machine, name, value)) {
            SetPoint(machine, name, def);
            *value = *def;
        }
    }
}

// Stores a string value (REG_SZ), including its terminating zero.
// 0x0040c0f0
BOOL CRegistryHandler::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    char c;
    unsigned int count;
    const char* p;
    HKEY key;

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
        if (count == 0) {
            break;
        }
        count = count - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    return RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, ~count) == ERROR_SUCCESS;
}

// Stores a number (REG_DWORD).
// 0x0040c140
BOOL CRegistryHandler::SetInt(BOOL machine, LPCSTR name, int value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Stores a point as 8 raw bytes (REG_BINARY).
// 0x0040c180
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}
