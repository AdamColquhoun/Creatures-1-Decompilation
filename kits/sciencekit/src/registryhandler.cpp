// ---- Overview (plain English) ----
// Implementation of the registry helper (see registryhandler.h). Most of the
// length of Open / OpenUser is the compiler's inlined string functions
// (strlen, strcpy, strcat) written out as loops: they only copy the three
// names and glue them into "SOFTWARE\company\product\version".
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") registry settings (reconstruction; queue groups 1-3 scaffold (queue 2, Registry);
// the same source as Health Kit's, Owner's Kit's, Breeder's Kit's, Funeral Kit's, Injector's, Score Kit's, Observation's and
// Hatchery's, ported from applets/healthkit refs/registry/ref.cpp / src/registryhandler.cpp (read-only; there from Owner's Kit's plus
// Funeral Kit's CString-name members), cut to this program's 18 members and re-keyed from this exe's bytes
// (archive/logs/verify-ported-g1-3.log); the reference bodies are refs/registry/ref.cpp). Class declaration: src/registryhandler.h
// (ORIGINAL BUG / QUIRK notes there).
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040ce20 scalar deleting destructor, 0x0040cd90 the AFX_CLASSINIT
// initializer (static object below, 0x00416984; thunk 0x0040cd80), EH funclets 0x0040ce10 / 0x0040cede (the implicit CObject::~CObject,
// CWeightFont's file's inline copy 0x00401d10, queue 7), the inline strcpy / strcat / strlen (rep movs / scas); the CString-name members' SEH frames
// and ~CString funclets (MFC40 ordinal 706 on the by-value name: 0x0040d4da, 0x0040d5bb, 0x0040d76f, 0x0040d8f0; on the copies made for
// the inner calls: 0x0040d5a9, 0x0040d755, 0x0040d75d) and the copy itself (CString(const CString&), ordinal 481, thunk 0x00410c56).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x0040cda0)
// RE_HOOK(CRegistryHandler, 0x0040cdb0)
// RE_HOOK(~CRegistryHandler, 0x0040ce40)
// RE_HOOK(Open, 0x0040cef0)
// RE_HOOK(OpenUser, 0x0040d170)
// RE_HOOK(Query, 0x0040d3e0)
// RE_HOOK(QueryByName, 0x0040d440)
// RE_HOOK(QueryInt, 0x0040d4f0)
// RE_HOOK(QueryIntByName, 0x0040d520)
// RE_HOOK(QueryPoint, 0x0040d5d0)
// RE_HOOK(GetString, 0x0040d600)
// RE_HOOK(GetInt, 0x0040d670)
// RE_HOOK(GetIntByName, 0x0040d6b0)
// RE_HOOK(GetPoint, 0x0040d780)
// RE_HOOK(SetString, 0x0040d7d0)
// RE_HOOK(SetInt, 0x0040d820)
// RE_HOOK(SetIntByName, 0x0040d860)
// RE_HOOK(SetPoint, 0x0040d900)

// MFC run-time type plumbing: the base class is CObject.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x0040cd70
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// Returns the run-time class record (MFC boilerplate).
// 0x0040cda0
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Constructor: not opened yet, no names stored. (The key handles are NOT set,
// see the ORIGINAL BUG in the header.)
// 0x0040cdb0
CRegistryHandler::CRegistryHandler()
{
    m_valid = FALSE;
    m_company = NULL;
    m_product = NULL;
    m_version = NULL;
}

// Destructor: closes both key handles (even if they were never opened) and
// frees the name copies.
// 0x0040ce40
CRegistryHandler::~CRegistryHandler()
{
    RegCloseKey(m_hMachine);
    RegCloseKey(m_hUser);
    if (m_company != NULL)
        delete[] m_company;
    if (m_product != NULL)
        delete[] m_product;
    if (m_version != NULL)
        delete[] m_version;
}

// Opens the key under both roots: creates it under HKEY_CURRENT_USER (full
// access) and opens the existing one under HKEY_LOCAL_MACHINE (read only).
// Returns TRUE only if both worked; then the accessors become usable.
// 0x0040cef0
BOOL CRegistryHandler::Open(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char c;
    const char* s;
    const char* t;
    char* d;
    char* e;
    unsigned int n;
    unsigned int w;
    int k;
    char key[128];
    DWORD disposition;

    // Each of the three blocks below is an inlined "m_x = new char[strlen(x)+1];
    // strcpy(m_x, x)". The strlen loop counts n down from 0xffffffff, so ~n is
    // the length including the terminating zero; the copy then moves 4 bytes at a
    // time and finally the 0-3 remaining bytes.
    // ---- m_company ----
    n = 0xffffffff;
    s = company;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_company = new char[~n];
    d = m_company;
    if (d != NULL) {
        n = 0xffffffff;
        do {
            t = company;
            if (n == 0) break;
            n = n - 1;
            t = company + 1;
            c = *company;
            company = t;
        } while (c != '\0');
        n = ~n;
        t = t - n;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)t;
            t = t + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *t;
            t = t + 1;
            d = d + 1;
        }
    }

    // ---- m_product ----
    n = 0xffffffff;
    s = product;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_product = new char[~n];
    d = m_product;
    if (d != NULL) {
        n = 0xffffffff;
        do {
            t = product;
            if (n == 0) break;
            n = n - 1;
            t = product + 1;
            c = *product;
            product = t;
        } while (c != '\0');
        n = ~n;
        t = t - n;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)t;
            t = t + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *t;
            t = t + 1;
            d = d + 1;
        }
    }

    // ---- m_version ----
    n = 0xffffffff;
    s = version;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *s;
        s = s + 1;
    } while (c != '\0');
    m_version = new char[~n];
    d = m_version;
    if (d != NULL) {
        n = 0xffffffff;
        do {
            t = version;
            if (n == 0) break;
            n = n - 1;
            t = version + 1;
            c = *version;
            version = t;
        } while (c != '\0');
        n = ~n;
        t = t - n;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)t;
            t = t + 4;
            d = d + 4;
        }
        for (n = n & 3; n != 0; n = n - 1) {
            *d = *t;
            t = t + 1;
            d = d + 1;
        }
    }

    // Build "SOFTWARE\company\product\version" in key[128] (no length check:
    // see the ORIGINAL QUIRK in the header).
    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        n = 0xffffffff;
        s = "SOFTWARE\\";
        do {
            t = s;
            if (n == 0) break;
            n = n - 1;
            t = s + 1;
            c = *s;
            s = t;
        } while (c != '\0');
        n = ~n;
        s = t - n;
        d = key;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)s;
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
            t = s;
            if (n == 0) break;
            n = n - 1;
            t = s + 1;
            c = *s;
            s = t;
        } while (c != '\0');
        n = ~n;
        k = -1;
        s = key;
        do {
            e = (char*)s;
            if (k == 0) break;
            k = k - 1;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        s = t - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)s;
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
            t = s;
            if (n == 0) break;
            n = n - 1;
            t = s + 1;
            c = *s;
            s = t;
        } while (c != '\0');
        n = ~n;
        k = -1;
        s = key;
        do {
            e = (char*)s;
            if (k == 0) break;
            k = k - 1;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        s = t - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)s;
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
            t = s;
            if (n == 0) break;
            n = n - 1;
            t = s + 1;
            c = *s;
            s = t;
        } while (c != '\0');
        n = ~n;
        k = -1;
        s = key;
        do {
            e = (char*)s;
            if (k == 0) break;
            k = k - 1;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        s = t - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)s;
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
            t = s;
            if (n == 0) break;
            n = n - 1;
            t = s + 1;
            c = *s;
            s = t;
        } while (c != '\0');
        n = ~n;
        k = -1;
        s = key;
        do {
            e = (char*)s;
            if (k == 0) break;
            k = k - 1;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        s = t - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)s;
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
            t = s;
            if (n == 0) break;
            n = n - 1;
            t = s + 1;
            c = *s;
            s = t;
        } while (c != '\0');
        n = ~n;
        k = -1;
        s = key;
        do {
            e = (char*)s;
            if (k == 0) break;
            k = k - 1;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        s = t - n;
        d = e - 1;
        for (w = n >> 2; w != 0; w = w - 1) {
            *(unsigned int*)d = *(const unsigned int*)s;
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
            RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_READ, &m_hMachine) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Like Open, but only creates / opens the key under HKEY_CURRENT_USER. Used
// for the kit's own settings key, which has no machine-wide copy.
// 0x0040d170
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char key[128];
    DWORD disposition;
    char c;
    unsigned int n;
    unsigned int len;
    int m;
    const char* s;
    const char* src;
    char* dst;
    char* e;

    // Same inlined strlen + new + strcpy pattern as in Open, three times.
    // m_company = copy of company
    n = 0xffffffff;
    s = company;
    do {
        if (n == 0) break;
        n--;
        c = *s++;
    } while (c != '\0');
    dst = (char*)operator new(~n);
    m_company = dst;
    if (dst != NULL) {
        n = 0xffffffff;
        do {
            src = company;
            if (n == 0) break;
            n--;
            src = company + 1;
            c = *company;
            company = src;
        } while (c != '\0');
        len = ~n;
        src = src - len;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }
    }

    // m_product = copy of product
    n = 0xffffffff;
    s = product;
    do {
        if (n == 0) break;
        n--;
        c = *s++;
    } while (c != '\0');
    dst = (char*)operator new(~n);
    m_product = dst;
    if (dst != NULL) {
        n = 0xffffffff;
        do {
            src = product;
            if (n == 0) break;
            n--;
            src = product + 1;
            c = *product;
            product = src;
        } while (c != '\0');
        len = ~n;
        src = src - len;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }
    }

    // m_version = copy of version
    n = 0xffffffff;
    s = version;
    do {
        if (n == 0) break;
        n--;
        c = *s++;
    } while (c != '\0');
    dst = (char*)operator new(~n);
    m_version = dst;
    if (dst != NULL) {
        n = 0xffffffff;
        do {
            src = version;
            if (n == 0) break;
            n--;
            src = version + 1;
            c = *version;
            version = src;
        } while (c != '\0');
        len = ~n;
        src = src - len;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }
    }

    // Same "SOFTWARE\company\product\version" key building as in Open.
    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        n = 0xffffffff;
        s = "SOFTWARE\\";
        do {
            src = s;
            if (n == 0) break;
            n--;
            src = s + 1;
            c = *s;
            s = src;
        } while (c != '\0');
        len = ~n;
        src = src - len;
        dst = key;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }

        // strcat(key, m_company)
        n = 0xffffffff;
        s = m_company;
        do {
            src = s;
            if (n == 0) break;
            n--;
            src = s + 1;
            c = *s;
            s = src;
        } while (c != '\0');
        len = ~n;
        m = -1;
        s = key;
        do {
            e = (char*)s;
            if (m == 0) break;
            m--;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        src = src - len;
        dst = e - 1;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        s = "\\";
        do {
            src = s;
            if (n == 0) break;
            n--;
            src = s + 1;
            c = *s;
            s = src;
        } while (c != '\0');
        len = ~n;
        m = -1;
        s = key;
        do {
            e = (char*)s;
            if (m == 0) break;
            m--;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        src = src - len;
        dst = e - 1;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }

        // strcat(key, m_product)
        n = 0xffffffff;
        s = m_product;
        do {
            src = s;
            if (n == 0) break;
            n--;
            src = s + 1;
            c = *s;
            s = src;
        } while (c != '\0');
        len = ~n;
        m = -1;
        s = key;
        do {
            e = (char*)s;
            if (m == 0) break;
            m--;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        src = src - len;
        dst = e - 1;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }

        // strcat(key, "\\")
        n = 0xffffffff;
        s = "\\";
        do {
            src = s;
            if (n == 0) break;
            n--;
            src = s + 1;
            c = *s;
            s = src;
        } while (c != '\0');
        len = ~n;
        m = -1;
        s = key;
        do {
            e = (char*)s;
            if (m == 0) break;
            m--;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        src = src - len;
        dst = e - 1;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }

        // strcat(key, m_version)
        n = 0xffffffff;
        s = m_version;
        do {
            src = s;
            if (n == 0) break;
            n--;
            src = s + 1;
            c = *s;
            s = src;
        } while (c != '\0');
        len = ~n;
        m = -1;
        s = key;
        do {
            e = (char*)s;
            if (m == 0) break;
            m--;
            e = (char*)s + 1;
            c = *s;
            s = e;
        } while (c != '\0');
        src = src - len;
        dst = e - 1;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }

        if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Reads the raw value "name" (any type) into data, at most size bytes. FALSE
// if not opened, missing, or bigger than size.
// 0x0040d3e0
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

// Same as Query, with the name given as a CString (copied by value).
// 0x0040d440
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
// 0x0040d4f0
BOOL CRegistryHandler::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 4);
}

// Reads a 4-byte integer value, name given as a CString.
// 0x0040d520
BOOL CRegistryHandler::QueryIntByName(BOOL machine, CString name, int* value)
{
    if (!m_valid)
        return FALSE;
    return QueryByName(machine, name, (BYTE*)value, 4);
}

// Reads an 8-byte POINT (x, y) value, stored as binary.
// 0x0040d5d0
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string value into buffer. If it is missing (or too long for the
// buffer) the default is written to the registry and copied into buffer.
// REVIEW-QUIRK R-SCI-10: with machine = TRUE the "write the default back"
// step goes to the HKEY_LOCAL_MACHINE key, which Open opened read-only, so it
// always fails silently (only the copy into the buffer happens). This is the
// case for "Main Directory" in CPropSheet::GetMainDirectory.
// 0x0040d600
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (m_valid != 0) {
        if (Query(machine, name, (BYTE*)buffer, size) == 0) {
            SetString(machine, name, def);

            // Inlined strcpy(buffer, def): no check against "size".
            DWORD count = 0xffffffff;
            const char* src = def;
            const char* p;
            char c;
            do {
                p = src;
                if (count == 0) break;
                count = count - 1;
                p = src + 1;
                c = *src;
                src = p;
            } while (c != '\0');

            count = ~count;
            p = p - count;
            for (DWORD n = count >> 2; n != 0; n = n - 1) {
                *(DWORD*)buffer = *(const DWORD*)p;
                p = p + 4;
                buffer = buffer + 4;
            }
            for (count = count & 3; count != 0; count = count - 1) {
                *buffer = *p;
                p = p + 1;
                buffer = buffer + 1;
            }
        }
    }
}

// Reads an integer; if missing, stores and returns the default.
// 0x0040d670
void CRegistryHandler::GetInt(BOOL machine, LPCSTR name, int* value, int def)
{
    if (m_valid) {
        if (!QueryInt(machine, name, value)) {
            SetInt(machine, name, def);
            *value = def;
        }
    }
}

// Reads an integer by CString name; if missing, stores and returns the default.
// 0x0040d6b0
void CRegistryHandler::GetIntByName(BOOL machine, CString name, int* value, int def)
{
    if (m_valid) {
        if (!QueryIntByName(machine, CString(name), value)) {
            SetIntByName(machine, CString(name), def);
            *value = def;
        }
    }
}

// Reads a POINT; if missing, stores and returns the default.
// 0x0040d780
void CRegistryHandler::GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def)
{
    if (m_valid) {
        if (!QueryPoint(machine, name, value)) {
            SetPoint(machine, name, def);
            *value = *def;
        }
    }
}

// Writes a string value (REG_SZ), including its terminating zero.
// 0x0040d7d0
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
    // Inlined strlen: ~remaining is the length including the zero.
    DWORD remaining = 0xffffffff;
    const char* p = value;
    char c;
    do {
        if (remaining == 0) {
            break;
        }
        remaining = remaining - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    LONG status = RegSetValueExA(key, name, 0, REG_SZ, (const BYTE*)value, ~remaining);
    return status == ERROR_SUCCESS;
}

// Writes a 4-byte integer value (REG_DWORD).
// 0x0040d820
BOOL CRegistryHandler::SetInt(BOOL machine, LPCSTR name, int value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes a 4-byte integer value, name given as a CString.
// 0x0040d860
BOOL CRegistryHandler::SetIntByName(BOOL machine, CString name, int value)
{
    // `name` is a by-value CString: the compiler-generated unwind funclet
    // 0x0040d8f0 (_dtor_SetIntByName_name) destroys it on both return paths,
    // so no explicit destructor call is written here.
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, (LPCSTR)name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes a POINT as 8 bytes of binary data (REG_BINARY).
// 0x0040d900
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}

