// ---- Overview (plain English) ----
// A small helper for the Windows registry, shared by all the kits. Open("Gameware Development",
// "Creatures 1", "1.0") gives access to the key SOFTWARE\Gameware Development\Creatures 1\1.0 both
// under HKEY_CURRENT_USER (the user's own settings, created if missing) and HKEY_LOCAL_MACHINE (the
// installation's settings, read-only, such as "Main Directory", the Creatures folder). Every
// accessor takes a "machine" flag: TRUE = the HKLM key, FALSE = the HKCU key. The Get* functions
// return a default (and store it) when the value is missing.
// Owner's Kit keeps its own settings (window position, on-top, last tab, last photo) under
// HKCU\...\Creatures 1\Owners Kit\1.0 (OpenUser).
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") registry settings (reconstruction; members in src/registryhandler.cpp). The
// same source as Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's CRegistryHandler (ported from
// applets/breederskit src/registryhandler.h in the ticks 1-2 prep (queue 2), = applets/funeralkit's minus its 4 CString-name members
// (QueryByName / QueryIntByName / GetIntByName / SetIntByName), which this program does not have either): all 14 members and the 6
// library functions identical to Breeder's Kit's byte for byte modulo relocations / call targets, GetString included
// (archive/logs/verify-ported-g1.log, archive/logs/pair-registry-g1.log).
// Users: CPropSheet (member +0x94: ctor 0x00405ad0, OnInitDialog 0x00405fd0 GetInt x2 / GetPoint, OnDestroy 0x00405e50 SetInt x2 /
// SetPoint), COwnerSheet::OnCreate 0x004012d0 (OpenUser "Gameware Development" 0x00412094 / "Creatures 1\Owners Kit" 0x004120ac /
// "1.0" 0x004120c4), and locals: Open + GetString ("Main Directory" 0x004120e8) in 0x00401630 / 0x00401b90 (COwnerSheet's file),
// 0x004031a0 (CPhotoPage's) and CPropSheet::GetMainDirectory 0x00406300, GetInt / SetInt in 0x00403110 / 0x00403160 (CPhotoPage's),
// Open + SetString in the app's RegisterTool 0x0040a2f0.
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded. The Get* accessors write the default back when the value is missing.
// ORIGINAL BUG: the constructor never initialises m_hMachine / m_hUser, and the destructor closes both unconditionally: a handler that
// was never opened, opened with OpenUser only (m_hMachine) or whose Open failed passes an uninitialised HKEY to RegCloseKey.
// ORIGINAL QUIRK: Open / OpenUser build the key in a char[128] with unchecked strcpy / strcat, do not free the previous name copies
// when called again, and Open fails (m_valid stays FALSE) when the HKLM key cannot be opened although the HKCU key was created;
// GetString copies the default with strcpy, ignoring the buffer size (refs/registry/ref.cpp).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// The registry helper; see the overview above.
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x0040f380, CRuntimeClass 0x004126e0 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x004126e0 (its _GetBaseClass, 0x0040b8c0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040b8f0

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    CRegistryHandler();                                                          // 0x0040b900
    virtual ~CRegistryHandler();                                                 // 0x0040b990 (scalar deleting destructor 0x0040b970, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x0040ba40 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x0040bcc0 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x0040bf30
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x0040bf90 (Query, 4 bytes)
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x0040bfc0 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x0040bff0
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                 // 0x0040c060 (def by value)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);    // 0x0040c0a0
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                     // 0x0040c0f0 REG_SZ
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                           // 0x0040c140 REG_DWORD, 4 bytes
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                // 0x0040c180 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
