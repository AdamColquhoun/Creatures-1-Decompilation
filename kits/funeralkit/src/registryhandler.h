// ---- Overview (plain English) ----
// A small helper for the Windows registry key SOFTWARE\<company>\<product>\<version>. Open uses the key both
// under HKEY_CURRENT_USER (created if needed, read / write) and HKEY_LOCAL_MACHINE (read only); OpenUser only
// the per-user one. The kit uses "Gameware Development\Creatures 1\1.0" (the game's settings: "Main Directory",
// the kit menu entries) and "Gameware Development\Creatures 1\Funeral Kit\1.0" (window position, last tab...).
// The Get* calls write the default value back when the value is missing.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") registry settings (reconstruction; members in src/registryhandler.cpp). The
// same source as Injector's / Score Kit's CRegistryHandler (ported from applets/injector src/registryhandler.h, re-keyed by
// archive/match/rekey_g9_12.py; all 14 of Injector's members and the 6 library functions identical instruction for instruction modulo
// addresses, archive/logs/pair-registry.log), plus 4 NEW members whose value name is a CString passed BY VALUE (the callee destroys
// it: each has an EH frame and a ~CString funclet; invented names, Funeral Kit only): QueryByName, QueryIntByName, GetIntByName,
// SetIntByName (the CString counterparts of Query / QueryInt / GetInt / SetInt; called by CPhotoPage 0x00402640 (GetIntByName) /
// 0x00402700 (SetIntByName)).
// Users: CPropSheet (member +0x94: ctor 0x00403da0, OnInitDialog 0x004042a0 GetInt / GetPoint, OnDestroy 0x00404120 SetInt /
// SetPoint; GetMainDirectory 0x004045e0 local), CFuneralSheet::OnCreate 0x00407450 (OpenUser), the app's RegisterTool 0x00406e40 and
// locals in CPhotoPage 0x004027e6 / 0x00402a70, CFuneralSheet 0x00407670 / 0x00407950 / 0x00407d10 / 0x00407fb0, CGravePage
// 0x00409820 / 0x00409b20 (Open + GetString: the main directory).
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded. The Get* accessors write the default back when the value is missing.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// The registry helper (see the overview above).
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x0040f198, CRuntimeClass 0x004115a8 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x004115a8 (its _GetBaseClass, 0x0040aa10, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040aa40

    // m_valid: the key(s) are open; every call does nothing until then.
    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    // m_company / m_product / m_version: copies of the key's name parts.
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    // m_hMachine: the machine-wide key (read only); m_hUser: the per-user key.
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    CRegistryHandler();                                                          // 0x0040aa50
    virtual ~CRegistryHandler();                                                 // 0x0040aae0 (scalar deleting destructor 0x0040aac0, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x0040ab90 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x0040ae10 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x0040b080
    BOOL QueryByName(BOOL machine, CString name, BYTE* data, DWORD size);        // 0x0040b0e0 NEW: Query with a CString name (invented name)
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x0040b190 (Query, 4 bytes) (Score Kit's, not in Hatchery)
    BOOL QueryIntByName(BOOL machine, CString name, int* value);                 // 0x0040b1c0 NEW: QueryByName(machine, name (a copy), value, 4) (invented name)
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x0040b270 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x0040b2a0
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                 // 0x0040b310 (def by value) (Score Kit's, not in Hatchery)
    void GetIntByName(BOOL machine, CString name, int* value, int def);          // 0x0040b350 NEW: QueryIntByName, else SetIntByName + *value = def (invented name)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);    // 0x0040b420
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                     // 0x0040b470 REG_SZ
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                           // 0x0040b4c0 REG_DWORD, 4 bytes (Score Kit's, not in Hatchery)
    BOOL SetIntByName(BOOL machine, CString name, int value);                    // 0x0040b500 NEW: SetInt with a CString name (invented name)
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                // 0x0040b5a0 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
