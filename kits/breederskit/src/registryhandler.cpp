// ---- Overview (plain English) ----
// The kit's registry helper (see registryhandler.h). Open's body looks long because the compiler's
// inline string copies (strlen / strcpy / strcat done with "rep movs") are written out by hand to
// match the original machine code; it just copies the three names and builds the key path.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") registry settings (reconstruction; tick 1-2 scaffold (queue 2); the same source as
// Funeral Kit's, Injector's, Score Kit's, Observation's and Hatchery's, ported from applets/observation src/registryhandler.cpp (=
// applets/funeralkit's minus its 4 CString-name members), re-keyed by hand from archive/logs/pair-registry.log; the reference bodies
// are refs/registry/ref.cpp). Class declaration: src/registryhandler.h.
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00407ca0 scalar deleting destructor, 0x00407c10 the AFX_CLASSINIT
// initializer (static object below, 0x00412854; thunk 0x00407c00), EH funclets 0x00407c90 / 0x00407d5e (the implicit CObject::~CObject,
// the sound file's inline copy 0x00402230), the inline strcpy / strcat / strlen (rep movs / scas).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x00407c20)
// RE_HOOK(CRegistryHandler, 0x00407c30)
// RE_HOOK(~CRegistryHandler, 0x00407cc0)
// RE_HOOK(Open, 0x00407d70)
// RE_HOOK(OpenUser, 0x00407ff0)
// RE_HOOK(Query, 0x00408260)
// RE_HOOK(QueryInt, 0x004082c0)
// RE_HOOK(QueryPoint, 0x004082f0)
// RE_HOOK(GetString, 0x00408320)
// RE_HOOK(GetInt, 0x00408390)
// RE_HOOK(GetPoint, 0x004083d0)
// RE_HOOK(SetString, 0x00408420)
// RE_HOOK(SetInt, 0x00408470)
// RE_HOOK(SetPoint, 0x004084b0)

// Runtime-type plumbing: the parent class is CObject.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x00407bf0
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// MFC boilerplate: runtime type record.
// 0x00407c20
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Constructor: not open yet, no names stored.
// 0x00407c30
CRegistryHandler::CRegistryHandler()
{
    m_valid = FALSE;
    m_company = NULL;
    m_product = NULL;
    m_version = NULL;
}

// Destructor: closes both keys and frees the stored names.
// 0x00407cc0
CRegistryHandler::~CRegistryHandler()
{
    // REVIEW-BUG R-BRK-23: the constructor never sets m_hMachine / m_hUser. If Open was never called or
    // failed early, or (the CSexSheet case) only OpenUser was used, the destructor closes uninitialised,
    // random handle values. Usually Windows just returns an error, but it could close an unrelated
    // registry handle of this process.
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

// Opens "SOFTWARE\<company>\<product>\<version>" under both the current user (created if needed,
// full access) and the local machine (read-only). Succeeds only if both open.
// 0x00407d70
BOOL CRegistryHandler::Open(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char key[128];
    DWORD disposition;
    unsigned int len;
    unsigned int n;
    int scan;
    const char* src;
    const char* p;
    char* dst;

    // m_company = copy of company
    // Inline strlen: count down from -1 until the 0 byte; "~len" is then the length plus one.
    len = 0xffffffff;
    p = company;
    do {
        if (len == 0) break;
        len = len - 1;
    } while (*p++ != '\0');
    dst = (char*)operator new(~len);
    m_company = dst;
    if (dst != NULL) {
        len = 0xffffffff;
        src = company;
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        src = src - len;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }
    }

    // m_product = copy of product
    len = 0xffffffff;
    p = product;
    do {
        if (len == 0) break;
        len = len - 1;
    } while (*p++ != '\0');
    dst = (char*)operator new(~len);
    m_product = dst;
    if (dst != NULL) {
        len = 0xffffffff;
        src = product;
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        src = src - len;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }
    }

    // m_version = copy of version
    len = 0xffffffff;
    p = version;
    do {
        if (len == 0) break;
        len = len - 1;
    } while (*p++ != '\0');
    dst = (char*)operator new(~len);
    m_version = dst;
    if (dst != NULL) {
        len = 0xffffffff;
        src = version;
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        src = src - len;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }
    }

    // Build the key path in a 128-byte buffer: "SOFTWARE\" + company + "\" + product + "\" + version.
    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        len = 0xffffffff;
        src = "SOFTWARE\\";
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        src = src - len;
        dst = key;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }

        // strcat(key, m_company)
        len = 0xffffffff;
        src = m_company;
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        scan = -1;
        p = key;
        do {
            if (scan == 0) break;
            scan = scan - 1;
        } while (*p++ != '\0');
        src = src - len;
        dst = (char*)p - 1;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }

        // strcat(key, "\\")
        len = 0xffffffff;
        src = "\\";
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        scan = -1;
        p = key;
        do {
            if (scan == 0) break;
            scan = scan - 1;
        } while (*p++ != '\0');
        src = src - len;
        dst = (char*)p - 1;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }

        // strcat(key, m_product)
        len = 0xffffffff;
        src = m_product;
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        scan = -1;
        p = key;
        do {
            if (scan == 0) break;
            scan = scan - 1;
        } while (*p++ != '\0');
        src = src - len;
        dst = (char*)p - 1;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }

        // strcat(key, "\\")
        len = 0xffffffff;
        src = "\\";
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        scan = -1;
        p = key;
        do {
            if (scan == 0) break;
            scan = scan - 1;
        } while (*p++ != '\0');
        src = src - len;
        dst = (char*)p - 1;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }

        // strcat(key, m_version)
        len = 0xffffffff;
        src = m_version;
        do {
            if (len == 0) break;
            len = len - 1;
        } while (*src++ != '\0');
        len = ~len;
        scan = -1;
        p = key;
        do {
            if (scan == 0) break;
            scan = scan - 1;
        } while (*p++ != '\0');
        src = src - len;
        dst = (char*)p - 1;
        for (n = len >> 2; n != 0; n = n - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (n = len & 3; n != 0; n = n - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }

        // REVIEW-QUIRK R-BRK-24: if the user key opens but the machine key does not (game not installed
        // for this machine), FALSE is returned with m_hUser left open and never used.
        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) == ERROR_SUCCESS &&
            RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_READ, &m_hMachine) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Like Open, but only the current-user key (used for the kit's own settings).
// 0x00407ff0
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char key[128];
    DWORD disposition;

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

// Reads a raw value of at most "size" bytes into data. TRUE on success.
// 0x00408260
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
// 0x004082c0
BOOL CRegistryHandler::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 4);
}

// Reads an 8-byte (x, y) point value.
// 0x004082f0
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string value; if it is missing (or does not fit in "size" bytes), writes the default back to
// the registry and copies the default into the buffer instead.
// 0x00408320
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    char cVar1;
    int iVar2;
    DWORD uVar3;
    DWORD uVar4;
    const char* pcVar5;

    if (m_valid != 0) {
        iVar2 = Query(machine, name, (BYTE*)buffer, size);
        if (iVar2 == 0) {
            SetString(machine, name, def);
            // Inline strcpy(buffer, def). Note: the default is copied without checking "size".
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
            pcVar5 = pcVar5 + -(int)uVar3;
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

// Reads an integer; if missing, stores and returns the default.
// 0x00408390
void CRegistryHandler::GetInt(BOOL machine, LPCSTR name, int* value, int def)
{
    if (m_valid) {
        if (!QueryInt(machine, name, value)) {
            SetInt(machine, name, def);
            *value = def;
        }
    }
}

// Reads a point; if missing, stores and returns the default.
// 0x004083d0
void CRegistryHandler::GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def)
{
    if (m_valid) {
        if (!QueryPoint(machine, name, value)) {
            SetPoint(machine, name, def);
            *value = *def;
        }
    }
}

// Writes a text value (REG_SZ, including its terminating zero).
// 0x00408420
BOOL CRegistryHandler::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, strlen(value) + 1) == ERROR_SUCCESS;
}

// Writes a 4-byte integer value (REG_DWORD).
// 0x00408470
BOOL CRegistryHandler::SetInt(BOOL machine, LPCSTR name, int value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes a point as 8 raw bytes (REG_BINARY).
// 0x004084b0
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}
