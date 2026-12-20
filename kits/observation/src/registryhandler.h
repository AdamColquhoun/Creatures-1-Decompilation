// ---- Overview (plain English) ----
// CRegistryHandler: reads and writes settings under SOFTWARE\<company>\<product>\<version> in the
// per-user (HKCU) and machine-wide (HKLM) registry hives.
// observation.exe (Creatures 1 applet "Observation Kit") registry settings (reconstruction; members in src/registryhandler.cpp). The
// same source as Funeral Kit's / Injector's / Score Kit's CRegistryHandler (ported from applets/funeralkit src/registryhandler.h in the
// tick 1-3 prep (queue 2), minus Funeral Kit's 4 CString-name members (QueryByName / QueryIntByName / GetIntByName / SetIntByName),
// which this program does not have): 13 of the 14 members and the 6 library functions identical instruction for instruction modulo
// addresses, GetString identical except that its name / buffer argument registers are swapped (EBX / EBP; same calls, same
// arguments, same order) (archive/logs/pair-registry.log).
// Users: COverviewSheet (member +0xc8: ctor 0x004030b0, OpenUser wrapper 0x00403ac0, OnInitDialog 0x00403ae0 GetInt x7 / GetPoint,
// OnDestroy 0x00403980 SetInt x7 / SetPoint), the app's RegisterTool 0x00401f10 (local: Open + SetString) and the "Main Directory"
// reader 0x00402040 (local: Open + GetString).
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded. The Get* accessors write the default back when the value is missing.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// Registry access for one key, in two hives. m_valid: opened; m_company / m_product / m_version: the
// key name parts; m_hMachine / m_hUser: the two open keys (not initialised until opened, R-OBS-08).
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x00408a18, CRuntimeClass 0x0040a2f8 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x0040a2f8 (its _GetBaseClass, 0x004042e0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00404310

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    CRegistryHandler();                                                          // 0x00404320
    virtual ~CRegistryHandler();                                                 // 0x004043b0 (scalar deleting destructor 0x00404390, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x00404460 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x004046e0 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x00404950
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x004049b0 (Query, 4 bytes)
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x004049e0 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x00404a10
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                 // 0x00404a80 (def by value)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);    // 0x00404ac0
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                     // 0x00404b10 REG_SZ
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                           // 0x00404b60 REG_DWORD, 4 bytes
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                // 0x00404ba0 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
