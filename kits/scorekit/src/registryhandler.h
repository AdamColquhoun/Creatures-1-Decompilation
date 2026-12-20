// ---- Overview (plain English) ----
// Declares CRegistryHandler, a small helper to read and write settings under
// SOFTWARE\Gameware Development\Creatures 1\... in the Windows registry (window position, "On Top",
// last tab, the game's directories, the kit's "Tool8" entry).
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) registry settings (reconstruction; members in src/registryhandler.cpp). The same
// source as Hatchery's CRegistryHandler (applets/hatchery src/registryhandler.h; all 11 members identical modulo addresses) plus
// three REG_DWORD members QueryInt / GetInt / SetInt (twins of the point members; CPropSheet stores "On Top" and "Page" with them).
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded. The Get* accessors write the default back when the value is missing.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// One registry key (per-user, and for Open also the machine-wide one) with typed getters and setters.
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x0040a9d0, CRuntimeClass 0x0040c3a0 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x0040c3a0 (its _GetBaseClass, 0x00404fa0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00404fd0

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    CRegistryHandler();                                                          // 0x00404fe0
    virtual ~CRegistryHandler();                                                 // 0x00405070 (scalar deleting destructor 0x00405050, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x00405120 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x004053a0 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x00405610
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x00405670 (Query, 4 bytes) NEW in Score Kit
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x004056a0 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x004056d0
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                 // 0x00405740 NEW in Score Kit (def by value)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);    // 0x00405780
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                     // 0x004057d0 REG_SZ
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                           // 0x00405820 REG_DWORD, 4 bytes NEW in Score Kit
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                // 0x00405860 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
