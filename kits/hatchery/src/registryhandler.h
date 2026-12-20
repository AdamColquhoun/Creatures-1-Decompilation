// ---- Overview (plain English) ----
// Declares CRegistryHandler, a helper for reading and writing settings under
// SOFTWARE\Gameware Development\Creatures 1\... in the Windows registry (the game's folders, the
// Hatchery's window position and egg set, the "Tool0" kit entry).
// Hatchery.exe (Creatures 1 applet) registry settings (reconstruction; members in src/registryhandler.cpp): one key
// "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing
// (returns FALSE) until Open / OpenUser succeeded. The Get* accessors write the default back when the value is missing.
// A later version of Creatures.exe's CRegistry: a CObject with DECLARE_DYNAMIC that keeps copies of the three names.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// One registry key (per-user, and for Open also the machine-wide one) with getters and setters.
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x00408860, CRuntimeClass 0x0040a610 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x0040a610 (its _GetBaseClass, 0x00405770, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004057a0

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    CRegistryHandler();                                                          // 0x004057b0
    virtual ~CRegistryHandler();                                                 // 0x00405840 (scalar deleting destructor 0x00405820, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x004058f0 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x00405b70 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x00405de0
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x00405e40 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x00405e70
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);    // 0x00405ee0
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                     // 0x00405f30 REG_SZ
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                // 0x00405f80 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
