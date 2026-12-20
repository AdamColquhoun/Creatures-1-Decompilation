// ---- Overview (plain English) ----
// CRegistryHandler is a tiny wrapper around the Windows registry for the kit's settings. Open builds
// the key name "SOFTWARE\<company>\<product>\<version>" and opens it twice: read-write under
// HKEY_CURRENT_USER (created if missing) and read-only under HKEY_LOCAL_MACHINE (where the game's
// installer stored things like the game folder). Every Get/Set call takes a flag choosing which of the
// two to use. The Get functions fall back to a default (and try to save it) when a value is missing.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") registry settings (reconstruction; members in src/registryhandler.cpp). The
// same source as Funeral Kit's / Injector's / Score Kit's / Observation's CRegistryHandler (ported from applets/observation
// src/registryhandler.h in the tick 1-2 prep (queue 2), = applets/funeralkit's minus its 4 CString-name members (QueryByName /
// QueryIntByName / GetIntByName / SetIntByName), which this program does not have): all 14 members and the 6 library functions
// identical to Funeral Kit's instruction for instruction modulo addresses, GetString included (Funeral Kit's register allocation;
// Observation's copy swaps EBX / EBP) (archive/logs/pair-registry.log).
// Users: CPropSheet (member +0x94: ctor 0x00405c50, OnInitDialog 0x00406150 GetInt x2 / GetPoint, OnDestroy 0x00405fd0 SetInt x2 /
// SetPoint), CSexSheet::OnCreate 0x0040ae60 (OpenUser), and locals: Open + GetString in 0x00402b40 / 0x00409850 (the pages'
// LoadPalette shapes) and CPropSheet::GetMainDirectory 0x00406480, Open + SetString in the app's RegisterTool 0x00405830.
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded. The Get* accessors write the default back when the value is missing.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// Reads and writes named strings, integers and points (x, y) in one registry key.
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x0040fb60, CRuntimeClass 0x00412508 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x00412508 (its _GetBaseClass, 0x00407bf0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00407c20

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    CRegistryHandler();                                                          // 0x00407c30
    virtual ~CRegistryHandler();                                                 // 0x00407cc0 (scalar deleting destructor 0x00407ca0, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x00407d70 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x00407ff0 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x00408260
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x004082c0 (Query, 4 bytes)
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x004082f0 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);  // 0x00408320
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                 // 0x00408390 (def by value)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);    // 0x004083d0
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                     // 0x00408420 REG_SZ
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                           // 0x00408470 REG_DWORD, 4 bytes
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                // 0x004084b0 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
