// ---- Overview (plain English) ----
// CRegistryHandler: reads and writes settings under SOFTWARE\<company>\<product>\<version> in the
// per-user (HKCU) and machine-wide (HKLM) registry hives.
// Injector.exe (Creatures 1 applet "Object Injector") registry settings (reconstruction; members in src/registryhandler.cpp). The
// same source as Score Kit's CRegistryHandler (ported from applets/scorekit src/registryhandler.h, re-keyed; all 14 members and the
// 6 library functions identical instruction for instruction modulo addresses), itself Hatchery's class plus the REG_DWORD members
// QueryInt / GetInt / SetInt. Users: CPropSheet (member +0x94: ctor 0x00408e90, OnInitDialog 0x00409390 GetInt / GetPoint,
// OnDestroy 0x00409210 SetInt / SetPoint; GetMainDirectory 0x004096c0 local), CInjectorSheet::OnCreate 0x004054a0 (OpenUser), the
// app's RegisterTool 0x00404f70 and CObjectInjectorDlg::LoadPalette 0x00402230 (locals).
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded. The Get* accessors write the default back when the value is missing.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// Registry access for one key, in two hives.
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x0040b8d0, CRuntimeClass 0x0040e3b0 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x0040e3b0 (its _GetBaseClass, 0x00405870, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004058a0

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    CRegistryHandler();                                                          // 0x004058b0
    virtual ~CRegistryHandler();                                                 // 0x00405940 (scalar deleting destructor 0x00405920, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x004059f0 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x00405c70 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x00405ee0
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x00405f40 (Query, 4 bytes) (Score Kit's, not in Hatchery)
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x00405f70 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x00405fa0
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                 // 0x00406010 (def by value) (Score Kit's, not in Hatchery)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);    // 0x00406050
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                     // 0x004060a0 REG_SZ
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                           // 0x004060f0 REG_DWORD, 4 bytes (Score Kit's, not in Hatchery)
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                // 0x00406130 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
