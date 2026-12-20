// ---- Overview (plain English) ----
// CRegistryHandler: a small helper for the Windows registry. Open / OpenUser build the key name
// "SOFTWARE\<company>\<product>\<version>" and open it under HKEY_CURRENT_USER (per user, writable)
// and, for Open, also under HKEY_LOCAL_MACHINE (machine-wide, read-only). The accessors then read or
// write strings, integers and points in one of the two keys (machine = TRUE picks HKLM). The Get*
// calls write the default value back when a value is missing. Used for the game's install folder and
// palette folder (HKLM ...\Creatures 1\1.0), the kit's toolbar registration (Tool7) and the kit's own
// window settings (HKCU ...\Creatures 1\Injector Kit\1.0).
// The long loops in Open / OpenUser are the compiler's inlined strlen / strcpy / strcat, written out
// instruction by instruction: copy the three names, then build the key name.
// Injector.exe (Creatures 1 applet "Object Injector") registry settings (reconstruction; the same source as Score Kit's and
// Hatchery's, ported from applets/scorekit src/registryhandler.cpp, re-keyed). Class declaration: src/registryhandler.h.
// Expanded from IMPLEMENT_DYNAMIC(CRegistryHandler, CObject) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00405920 scalar deleting destructor, 0x00405890 the AFX_CLASSINIT
// initializer (static object below; thunk 0x00405880), EH funclets 0x00405910 / 0x004059de (the implicit CObject::~CObject
// 0x00401340), the inline strcpy / strcat / strlen (rep movs / scas).
#include <windows.h>
#include <string.h>
#include "registryhandler.h"

// RE_CLASS(CRegistryHandler)
// RE_HOOK(GetRuntimeClass, 0x004058a0)
// RE_HOOK(CRegistryHandler, 0x004058b0)
// RE_HOOK(~CRegistryHandler, 0x00405940)
// RE_HOOK(Open, 0x004059f0)
// RE_HOOK(OpenUser, 0x00405c70)
// RE_HOOK(Query, 0x00405ee0)
// RE_HOOK(QueryInt, 0x00405f40)
// RE_HOOK(QueryPoint, 0x00405f70)
// RE_HOOK(GetString, 0x00405fa0)
// RE_HOOK(GetInt, 0x00406010)
// RE_HOOK(GetPoint, 0x00406050)
// RE_HOOK(SetString, 0x004060a0)
// RE_HOOK(SetInt, 0x004060f0)
// RE_HOOK(SetPoint, 0x00406130)

// MFC plumbing (IMPLEMENT_DYNAMIC): base class and run-time class record.
static CRuntimeClass* __stdcall CRegistryHandler_GetBaseClass()  // 0x00405870
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CRegistryHandler::classCRegistryHandler = {
    "CRegistryHandler", sizeof(CRegistryHandler), 0xFFFF, NULL, &CRegistryHandler_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CRegistryHandler(RUNTIME_CLASS(CRegistryHandler));

// MFC run-time type information: says "I am a CRegistryHandler".
// 0x004058a0
CRuntimeClass* CRegistryHandler::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CRegistryHandler::classCRegistryHandler;
}

// Constructor: not open, no names.
// 0x004058b0
CRegistryHandler::CRegistryHandler()
{
    // CObject::CObject() vtable store (0x0040b018) and SEH frame are compiler-generated
    m_valid = FALSE;    // +0x04
    // CRegistryHandler_vftable (0x0040b8d0) store is compiler-generated here
    m_company = NULL;   // +0x08
    m_product = NULL;   // +0x0c
    m_version = NULL;   // +0x10
    // m_hMachine (+0x14) and m_hUser (+0x18) are not initialised by the binary
}

// Destructor: closes both keys and frees the name copies.
// 0x00405940
CRegistryHandler::~CRegistryHandler()
{
    // REVIEW-BUG R-INJ-32: the key handles are never initialised. After OpenUser (which never opens the HKLM
    // key, as for the sheet's own settings), after a failed Open, or with no Open at all, this passes
    // stack or heap garbage to RegCloseKey. Usually Windows just returns an error, but a garbage value that
    // happens to be a real handle closes someone else's key.
    RegCloseKey(m_hMachine);    // +0x14
    RegCloseKey(m_hUser);       // +0x18
    if (m_company != NULL) {    // +0x08
        delete[] m_company;
    }
    if (m_product != NULL) {    // +0x0c
        delete[] m_product;
    }
    if (m_version != NULL) {    // +0x10
        delete[] m_version;
    }
}

// Opens SOFTWARE\company\product\version in both hives (HKCU created if missing, HKLM read-only).
// TRUE only if both worked.
// 0x004059f0
BOOL CRegistryHandler::Open(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char acKey[128];
    DWORD disposition;
    unsigned int n;
    unsigned int w;
    int m;
    char c;
    const char* p;
    const char* s;
    const char* q;
    char* d;
    char* e;

    // (Calling Open twice on one object would leak the first copies; nothing does.)
    // --- m_company = copy of company ---
    n = 0xffffffff;
    p = company;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    d = (char*)operator new(~n);
    m_company = d;
    if (d != NULL) {
        n = 0xffffffff;
        do {
            s = company;
            if (n == 0) break;
            n = n - 1;
            s = company + 1;
            c = *company;
            company = s;
        } while (c != '\0');
        n = ~n;
        s = s - n;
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
    }

    // --- m_product = copy of product ---
    n = 0xffffffff;
    p = product;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    d = (char*)operator new(~n);
    m_product = d;
    if (d != NULL) {
        n = 0xffffffff;
        do {
            s = product;
            if (n == 0) break;
            n = n - 1;
            s = product + 1;
            c = *product;
            product = s;
        } while (c != '\0');
        n = ~n;
        s = s - n;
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
    }

    // --- m_version = copy of version ---
    n = 0xffffffff;
    p = version;
    do {
        if (n == 0) break;
        n = n - 1;
        c = *p;
        p = p + 1;
    } while (c != '\0');
    d = (char*)operator new(~n);
    m_version = d;
    if (d != NULL) {
        n = 0xffffffff;
        do {
            s = version;
            if (n == 0) break;
            n = n - 1;
            s = version + 1;
            c = *version;
            version = s;
        } while (c != '\0');
        n = ~n;
        s = s - n;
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
    }

    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // --- acKey = "SOFTWARE\\" ---
        n = 0xffffffff;
        p = "SOFTWARE\\";
        do {
            s = p;
            if (n == 0) break;
            n = n - 1;
            s = p + 1;
            c = *p;
            p = s;
        } while (c != '\0');
        n = ~n;
        s = s - n;
        d = acKey;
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

        // --- strcat(acKey, m_company) ---
        n = 0xffffffff;
        p = m_company;
        do {
            s = p;
            if (n == 0) break;
            n = n - 1;
            s = p + 1;
            c = *p;
            p = s;
        } while (c != '\0');
        n = ~n;
        m = -1;
        q = acKey;
        do {
            e = (char*)q;
            if (m == 0) break;
            m = m - 1;
            e = (char*)q + 1;
            c = *q;
            q = e;
        } while (c != '\0');
        s = s - n;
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

        // --- strcat(acKey, "\\") ---
        n = 0xffffffff;
        p = "\\";
        do {
            s = p;
            if (n == 0) break;
            n = n - 1;
            s = p + 1;
            c = *p;
            p = s;
        } while (c != '\0');
        n = ~n;
        m = -1;
        q = acKey;
        do {
            e = (char*)q;
            if (m == 0) break;
            m = m - 1;
            e = (char*)q + 1;
            c = *q;
            q = e;
        } while (c != '\0');
        s = s - n;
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

        // --- strcat(acKey, m_product) ---
        n = 0xffffffff;
        p = m_product;
        do {
            s = p;
            if (n == 0) break;
            n = n - 1;
            s = p + 1;
            c = *p;
            p = s;
        } while (c != '\0');
        n = ~n;
        m = -1;
        q = acKey;
        do {
            e = (char*)q;
            if (m == 0) break;
            m = m - 1;
            e = (char*)q + 1;
            c = *q;
            q = e;
        } while (c != '\0');
        s = s - n;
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

        // --- strcat(acKey, "\\") ---
        n = 0xffffffff;
        p = "\\";
        do {
            s = p;
            if (n == 0) break;
            n = n - 1;
            s = p + 1;
            c = *p;
            p = s;
        } while (c != '\0');
        n = ~n;
        m = -1;
        q = acKey;
        do {
            e = (char*)q;
            if (m == 0) break;
            m = m - 1;
            e = (char*)q + 1;
            c = *q;
            q = e;
        } while (c != '\0');
        s = s - n;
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

        // --- strcat(acKey, m_version) ---
        n = 0xffffffff;
        p = m_version;
        do {
            s = p;
            if (n == 0) break;
            n = n - 1;
            s = p + 1;
            c = *p;
            p = s;
        } while (c != '\0');
        n = ~n;
        m = -1;
        q = acKey;
        do {
            e = (char*)q;
            if (m == 0) break;
            m = m - 1;
            e = (char*)q + 1;
            c = *q;
            q = e;
        } while (c != '\0');
        s = s - n;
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

        // If the HKCU key opens but the HKLM one does not, FALSE is returned with the HKCU key left open (it
        // is closed by the destructor).
        if (RegCreateKeyExA(HKEY_CURRENT_USER, acKey, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                            KEY_ALL_ACCESS, NULL, &m_hUser, &disposition) == ERROR_SUCCESS &&
            RegOpenKeyExA(HKEY_LOCAL_MACHINE, acKey, 0, KEY_READ, &m_hMachine) == ERROR_SUCCESS) {
            m_valid = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

// Like Open, but only the per-user (HKCU) key, created if missing. Used for the kit's own settings.
// 0x00405c70
BOOL CRegistryHandler::OpenUser(LPCSTR company, LPCSTR product, LPCSTR version)
{
    char cVar1;
    char* pcVar2;
    unsigned int uVar4;
    unsigned int uVar5;
    int iVar6;
    const char* pcVar7;
    const char* pcVar8;
    char* pcDst;
    const char* pcSrc;
    DWORD disposition;
    char key[128];

    uVar4 = 0xffffffff;
    pcVar7 = company;
    do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar7 + 1;
    } while (cVar1 != '\0');
    pcDst = (char*)operator new(~uVar4);
    m_company = pcDst;
    if (pcDst != NULL) {
        uVar4 = 0xffffffff;
        do {
            pcVar8 = company;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar8 = company + 1;
            cVar1 = *company;
            company = pcVar8;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        pcSrc = pcVar8 - uVar4;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }
    }

    uVar4 = 0xffffffff;
    pcVar7 = product;
    do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar7 + 1;
    } while (cVar1 != '\0');
    pcDst = (char*)operator new(~uVar4);
    m_product = pcDst;
    if (pcDst != NULL) {
        uVar4 = 0xffffffff;
        do {
            pcVar8 = product;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar8 = product + 1;
            cVar1 = *product;
            product = pcVar8;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        pcSrc = pcVar8 - uVar4;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }
    }

    uVar4 = 0xffffffff;
    pcVar7 = version;
    do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar7 + 1;
    } while (cVar1 != '\0');
    pcDst = (char*)operator new(~uVar4);
    m_version = pcDst;
    if (pcDst != NULL) {
        uVar4 = 0xffffffff;
        do {
            pcVar8 = version;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar8 = version + 1;
            cVar1 = *version;
            version = pcVar8;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        pcSrc = pcVar8 - uVar4;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }
    }

    if (m_company != NULL && m_product != NULL && m_version != NULL) {
        // strcpy(key, "SOFTWARE\\")
        uVar4 = 0xffffffff;
        pcVar2 = "SOFTWARE\\";
        do {
            pcVar7 = pcVar2;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar7 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar7;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        pcSrc = pcVar7 - uVar4;
        pcDst = key;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }

        // strcat(key, m_company)
        uVar4 = 0xffffffff;
        pcVar2 = m_company;
        do {
            pcVar7 = pcVar2;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar7 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar7;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        iVar6 = -1;
        pcVar2 = key;
        do {
            pcVar8 = pcVar2;
            if (iVar6 == 0) break;
            iVar6 = iVar6 - 1;
            pcVar8 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar8;
        } while (cVar1 != '\0');
        pcSrc = pcVar7 - uVar4;
        pcDst = (char*)pcVar8 - 1;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }

        // strcat(key, "\\")
        uVar4 = 0xffffffff;
        pcVar2 = (char*)"\\";
        do {
            pcVar7 = pcVar2;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar7 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar7;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        iVar6 = -1;
        pcVar2 = key;
        do {
            pcVar8 = pcVar2;
            if (iVar6 == 0) break;
            iVar6 = iVar6 - 1;
            pcVar8 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar8;
        } while (cVar1 != '\0');
        pcSrc = pcVar7 - uVar4;
        pcDst = (char*)pcVar8 - 1;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }

        // strcat(key, m_product)
        uVar4 = 0xffffffff;
        pcVar2 = m_product;
        do {
            pcVar7 = pcVar2;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar7 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar7;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        iVar6 = -1;
        pcVar2 = key;
        do {
            pcVar8 = pcVar2;
            if (iVar6 == 0) break;
            iVar6 = iVar6 - 1;
            pcVar8 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar8;
        } while (cVar1 != '\0');
        pcSrc = pcVar7 - uVar4;
        pcDst = (char*)pcVar8 - 1;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }

        // strcat(key, "\\")
        uVar4 = 0xffffffff;
        pcVar2 = (char*)"\\";
        do {
            pcVar7 = pcVar2;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar7 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar7;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        iVar6 = -1;
        pcVar2 = key;
        do {
            pcVar8 = pcVar2;
            if (iVar6 == 0) break;
            iVar6 = iVar6 - 1;
            pcVar8 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar8;
        } while (cVar1 != '\0');
        pcSrc = pcVar7 - uVar4;
        pcDst = (char*)pcVar8 - 1;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
        }

        // strcat(key, m_version)
        uVar4 = 0xffffffff;
        pcVar2 = m_version;
        do {
            pcVar7 = pcVar2;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar7 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar7;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        iVar6 = -1;
        pcVar2 = key;
        do {
            pcVar8 = pcVar2;
            if (iVar6 == 0) break;
            iVar6 = iVar6 - 1;
            pcVar8 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar2 = (char*)pcVar8;
        } while (cVar1 != '\0');
        pcSrc = pcVar7 - uVar4;
        pcDst = (char*)pcVar8 - 1;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcDst = *(const unsigned int*)pcSrc;
            pcSrc = pcSrc + 4;
            pcDst = pcDst + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcDst = *pcSrc;
            pcSrc = pcSrc + 1;
            pcDst = pcDst + 1;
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
// 0x00405ee0
BOOL CRegistryHandler::Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size)
{
    if (!m_valid) {
        return FALSE;
    }
    DWORD cb = size;
    HKEY key;
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
    DWORD type;
    LONG result = RegQueryValueExA(key, name, NULL, &type, data, &cb);
    return result == ERROR_SUCCESS;
}

// Reads a 4-byte integer value.
// 0x00405f40
BOOL CRegistryHandler::QueryInt(BOOL machine, LPCSTR name, int* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 4);
}

// Reads an 8-byte point value (x, y).
// 0x00405f70
BOOL CRegistryHandler::QueryPoint(BOOL machine, LPCSTR name, POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    return Query(machine, name, (BYTE*)value, 8);
}

// Reads a string value into buffer; if it is missing, writes def into the registry and into buffer.
// 0x00405fa0
void CRegistryHandler::GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def)
{
    if (m_valid) {
        // REVIEW-QUIRK R-INJ-33: "missing" also covers "longer than the buffer" (ERROR_MORE_DATA). A long value
        // is then replaced by the default: overwritten in HKCU, or (HKLM is read-only) just ignored in favour
        // of the default, e.g. a Main Directory path of 96+ characters becomes "C:\". The default is copied
        // into buffer without checking size either.
        if (!Query(machine, name, (BYTE*)buffer, size)) {
            SetString(machine, name, def);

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

// Reads an integer; if missing, stores def in the registry and in *value.
// 0x00406010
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
// 0x00406050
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
// 0x004060a0
BOOL CRegistryHandler::SetString(BOOL machine, LPCSTR name, LPCSTR value)
{
    if (m_valid == 0) {
        return FALSE;
    }
    HKEY key;
    if (machine == 0) {
        key = m_hUser;
    } else {
        key = m_hMachine;
    }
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

// Writes a 4-byte integer value (REG_DWORD).
// 0x004060f0
BOOL CRegistryHandler::SetInt(BOOL machine, LPCSTR name, int value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE*)&value, 4) == ERROR_SUCCESS;
}

// Writes a point as 8 raw bytes (REG_BINARY).
// 0x00406130
BOOL CRegistryHandler::SetPoint(BOOL machine, LPCSTR name, const POINT* value)
{
    if (!m_valid) {
        return FALSE;
    }
    HKEY key = machine ? m_hMachine : m_hUser;
    return RegSetValueExA(key, name, 0, REG_BINARY, (const BYTE*)value, 8) == ERROR_SUCCESS;
}
