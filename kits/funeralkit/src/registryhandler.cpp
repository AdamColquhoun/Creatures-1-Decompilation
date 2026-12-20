// ---- Overview (plain English) ----
// Registry access for the kit. Open builds "SOFTWARE\<company>\<product>\<version>" and opens it under both
// HKEY_CURRENT_USER and HKEY_LOCAL_MACHINE; the accessors read or write one named value in either key
// (machine = TRUE: HKEY_LOCAL_MACHINE). Values: strings (REG_SZ), ints (REG_DWORD) and points (8-byte binary).
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") registry settings (reconstruction; the same source as Injector's, Score Kit's and
// Hatchery's, ported from applets/injector src/registryhandler.cpp, re-keyed by archive/match/rekey_g9_12.py; + the 4 NEW CString-name
// members). Class declaration: src/registryhandler.h.
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040aac0 scalar deleting destructor, 0x0040aa30 the AFX_CLASSINIT
// initializer (static object below; thunk 0x0040aa20), EH funclets 0x0040aab0 / 0x0040ab7e (the implicit CObject::~CObject
// 0x00401650), the inline strcpy / strcat / strlen (rep movs / scas); the NEW members' SEH frames and ~CString funclets (MFC40
// ordinal 706 on the by-value name: 0x0040b17a, 0x0040b25b, 0x0040b40f, 0x0040b590; on the copy made for the inner call: 0x0040b249,
// 0x0040b3f5, 0x0040b3fd) and the copies themselves (CString(const CString&), ordinal 481).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x0040aa40)
// RE_HOOK(CRegistryHandler, 0x0040aa50)
// RE_HOOK(~CRegistryHandler, 0x0040aae0)
// RE_HOOK(Open, 0x0040ab90)
// RE_HOOK(OpenUser, 0x0040ae10)
// RE_HOOK(Query, 0x0040b080)
// RE_HOOK(QueryByName, 0x0040b0e0)
// RE_HOOK(QueryInt, 0x0040b190)
// RE_HOOK(QueryIntByName, 0x0040b1c0)
// RE_HOOK(QueryPoint, 0x0040b270)
// RE_HOOK(GetString, 0x0040b2a0)
// RE_HOOK(GetInt, 0x0040b310)
// RE_HOOK(GetIntByName, 0x0040b350)
// RE_HOOK(GetPoint, 0x0040b420)
// RE_HOOK(SetString, 0x0040b470)
// RE_HOOK(SetInt, 0x0040b4c0)
// RE_HOOK(SetIntByName, 0x0040b500)
// RE_HOOK(SetPoint, 0x0040b5a0)

// MFC run-time type information: CRegistryHandler derives from CObject.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x0040aa10
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// Returns the run-time class record ("CRegistryHandler").
// 0x0040aa40
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Constructor: not open, no names. (The two key handles are left uninitialised.)
// 0x0040aa50
CRegistryHandler::CRegistryHandler()
{
    m_valid = FALSE;
    m_company = NULL;
    m_product = NULL;
    m_version = NULL;
}

// Destructor: closes both keys and frees the name copies.
// 0x0040aae0
CRegistryHandler::~CRegistryHandler()
{
    // REVIEW-BUG R-FUN-17: the handles are closed even if they were never opened. The constructor does not set
    // them, OpenUser never sets m_hMachine, and a failed Open may set neither, so RegCloseKey gets stack or heap
    // garbage. Usually it just fails, but a garbage value that happens to be another open key's handle would
    // close that key.
    RegCloseKey(m_hMachine);
    RegCloseKey(m_hUser);
    if (m_company != NULL) {
        delete m_company;
    }
    if (m_product != NULL) {
        delete m_product;
    }
    if (m_version != NULL) {
        delete m_version;
    }
}

// Copies the three name parts, builds "SOFTWARE\company\product\version", creates / opens it under
// HKEY_CURRENT_USER and opens it read-only under HKEY_LOCAL_MACHINE. TRUE (and m_valid) only if both worked.
// 0x0040ab90
BOOL CRegistryHandler::Open(LPCSTR company, LPCSTR product, LPCSTR version)
{
    unsigned int n;
    unsigned int w;
    int m;
    char c;
    const char* s;
    const char* sEnd;
    char* d;
    char* e;
    char* p;
    char key[128];
    DWORD disposition;

    // Each block below is an inlined strlen + new + strcpy, the compiler's "repne scasb" / "rep movsd" idiom:
    // count the characters (n counts down from 0xffffffff, so ~n is the length including the NUL), then copy 4
    // bytes at a time and the last 0..3 bytes one by one.
    // m_company = copy of company
    n = 0xffffffff;
    s = company;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    p = (char*)operator new(~n);
    m_company = p;
    if (p != NULL) {
        n = 0xffffffff;
        do {
            sEnd = company;
            if (n == 0) break;
            n = n - 1;
            sEnd = company + 1;
            c = *company;
            company = sEnd;
        } while (c != '\0');
        n = ~n;
        s = sEnd - n;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)p = *(const DWORD*)s;
            s = s + 4;
            p = p + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *p = *s;
            s = s + 1;
            p = p + 1;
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
    p = (char*)operator new(~n);
    m_product = p;
    if (p != NULL) {
        n = 0xffffffff;
        do {
            sEnd = product;
            if (n == 0) break;
            n = n - 1;
            sEnd = product + 1;
            c = *product;
            product = sEnd;
        } while (c != '\0');
        n = ~n;
        s = sEnd - n;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)p = *(const DWORD*)s;
            s = s + 4;
            p = p + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *p = *s;
            s = s + 1;
            p = p + 1;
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
    p = (char*)operator new(~n);
    m_version = p;
    if (p != NULL) {
        n = 0xffffffff;
        do {
            sEnd = version;
            if (n == 0) break;
            n = n - 1;
            sEnd = version + 1;
            c = *version;
            version = sEnd;
        } while (c != '\0');
        n = ~n;
        s = sEnd - n;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)p = *(const DWORD*)s;
            s = s + 4;
            p = p + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *p = *s;
            s = s + 1;
            p = p + 1;
        }
    }

    // Then the key path is built in key[128] the same way (strcpy + four strcat, inlined).
    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        n = 0xffffffff;
        s = "SOFTWARE\\";
        do {
            sEnd = s;
            if (n == 0) break;
            n = n - 1;
            sEnd = s + 1;
            c = *s;
            s = sEnd;
        } while (c != '\0');
        n = ~n;
        s = sEnd - n;
        d = key;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_company)
        n = 0xffffffff;
        s = m_company;
        do {
            sEnd = s;
            if (n == 0) break;
            n = n - 1;
            sEnd = s + 1;
            c = *s;
            s = sEnd;
        } while (c != '\0');
        n = ~n;
        m = -1;
        d = key;
        do {
            e = d;
            if (m == 0) break;
            m = m - 1;
            e = d + 1;
            c = *d;
            d = e;
        } while (c != '\0');
        s = sEnd - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        s = "\\";
        do {
            sEnd = s;
            if (n == 0) break;
            n = n - 1;
            sEnd = s + 1;
            c = *s;
            s = sEnd;
        } while (c != '\0');
        n = ~n;
        m = -1;
        d = key;
        do {
            e = d;
            if (m == 0) break;
            m = m - 1;
            e = d + 1;
            c = *d;
            d = e;
        } while (c != '\0');
        s = sEnd - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_product)
        n = 0xffffffff;
        s = m_product;
        do {
            sEnd = s;
            if (n == 0) break;
            n = n - 1;
            sEnd = s + 1;
            c = *s;
            s = sEnd;
        } while (c != '\0');
        n = ~n;
        m = -1;
        d = key;
        do {
            e = d;
            if (m == 0) break;
            m = m - 1;
            e = d + 1;
            c = *d;
            d = e;
        } while (c != '\0');
        s = sEnd - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        s = "\\";
        do {
            sEnd = s;
            if (n == 0) break;
            n = n - 1;
            sEnd = s + 1;
            c = *s;
            s = sEnd;
        } while (c != '\0');
        n = ~n;
        m = -1;
        d = key;
        do {
            e = d;
            if (m == 0) break;
            m = m - 1;
            e = d + 1;
            c = *d;
            d = e;
        } while (c != '\0');
        s = sEnd - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

        // strcat(key, m_version)
        n = 0xffffffff;
        s = m_version;
        do {
            sEnd = s;
            if (n == 0) break;
            n = n - 1;
            sEnd = s + 1;
            c = *s;
            s = sEnd;
        } while (c != '\0');
        n = ~n;
        m = -1;
        d = key;
        do {
            e = d;
            if (m == 0) break;
            m = m - 1;
            e = d + 1;
            c = *d;
            d = e;
        } while (c != '\0');
        s = sEnd - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(DWORD*)d = *(const DWORD*)s;
            s = s + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *s;
            s = s + 1;
            d = d + 1;
        }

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

// The same, but only under HKEY_CURRENT_USER (for the kit's own settings, which have no machine-wide copy).
// 0x0040ae10
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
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
        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &m_hUser,
                            &disposition) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Reads a raw value of up to `size` bytes. TRUE if it exists and fits.
// 0x0040b080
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

// Query with the value name given as a CString.
// 0x0040b0e0
BOOL CRegistryHandler::QueryByName(BOOL machine, CString name, BYTE* data, DWORD size)
{
    if (!m_valid)
        return FALSE;

    DWORD cb = size;
    HKEY key = machine ? m_hMachine : m_hUser;
    DWORD type;
    return RegQueryValueExA(key, (LPCSTR)name, NULL, &type, data, &cb) == ERROR_SUCCESS;
}

// Reads a 4-byte integer value.
// 0x0040b190
BOOL CRegistryHandler::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 4);
}

// QueryInt with the value name given as a CString.
// 0x0040b1c0
BOOL CRegistryHandler::QueryIntByName(BOOL machine, CString name, int* value)
{
    if (!m_valid)
        return FALSE;
    return QueryByName(machine, name, (BYTE*)value, 4);
}

// Reads an 8-byte point value (x, y).
// 0x0040b270
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string; if it is missing, writes the default into the registry and returns the default.
// 0x0040b2a0
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    // REVIEW-QUIRK R-FUN-19: any failure counts as "missing", including a value too long for the buffer:
    // the user's real value is then overwritten with the default (for the HKEY_LOCAL_MACHINE key the write
    // fails, as that key is read-only, but the default is still returned). And when the handler is not
    // valid nothing at all is written into buffer (see R-FUN-18 in funeralsheet.cpp).
    if (m_valid && !Query(machine, name, (BYTE*)buffer, size)) {
        SetString(machine, name, def);
        strcpy(buffer, def);
    }
}

// Reads an integer, writing and returning the default if missing.
// 0x0040b310
void CRegistryHandler::GetInt(BOOL machine, LPCSTR name, int* value, int def)
{
    if (m_valid && !QueryInt(machine, name, value)) {
        SetInt(machine, name, def);
        *value = def;
    }
}

// GetInt with the value name given as a CString.
// 0x0040b350
void CRegistryHandler::GetIntByName(BOOL machine, CString name, int* value, int def)
{
    if (m_valid && !QueryIntByName(machine, name, value)) {
        SetIntByName(machine, name, def);
        *value = def;
    }
}

// Reads a point, writing and returning the default if missing.
// 0x0040b420
void CRegistryHandler::GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def)
{
    if (m_valid && !QueryPoint(machine, name, value)) {
        SetPoint(machine, name, def);
        *value = *def;
    }
}

// Writes a string value (REG_SZ, length including the NUL).
// 0x0040b470
BOOL CRegistryHandler::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    if (!m_valid) {
        return FALSE;
    }

    HKEY key;
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }

    // inlined strlen: ~count below is the length including the terminating NUL
    DWORD count = 0xffffffff;
    const char* p = value;
    char c;
    do {
        if (count == 0) {
            break;
        }
        count = count - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');

    LONG result = RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, ~count);
    return result == ERROR_SUCCESS;
}

// Writes an integer value (REG_DWORD).
// 0x0040b4c0
BOOL CRegistryHandler::SetInt(BOOL machine, LPCSTR name, int value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// SetInt with the value name given as a CString.
// 0x0040b500
BOOL CRegistryHandler::SetIntByName(BOOL machine, CString name, int value)
{
    // Layout: m_valid +0x04, m_hMachine +0x14 (HKLM, KEY_READ),
    // m_hUser +0x18 (HKCU, KEY_ALL_ACCESS), as assigned in Open().
    // machine == 0 -> m_hUser (+0x18), else m_hMachine (+0x14).
    // The SEH frame and ~CString of the by-value name (0x0040b590, on every
    // return path) are compiler-generated.
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, (LPCSTR)name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes a point value (8 bytes, REG_BINARY).
// 0x0040b5a0
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}
