// ---- Overview (plain English) ----
// CRegistryHandler reads and writes the kit's settings in the Windows registry. Open uses the game's
// key "SOFTWARE\Gameware Development\Creatures 1\1.0" (HKCU for read / write, HKLM read-only for the
// game's install details such as "Main Directory" and "Palette Directory"); OpenUser uses the kit's own
// key "...\Creatures 1\Health Kit\1.0" under HKCU. Accessors exist for numbers, strings, points,
// rectangles and raw bytes; the Get* forms fall back to (and store) a default value.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") registry settings (reconstruction; members in src/registryhandler.cpp). The same
// source as Owner's Kit's / Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's CRegistryHandler, with Funeral
// Kit's CString-name members and more overloads: Health Kit's file 0x00401a70..0x00402c5f is split into two queue groups sharing this
// header, src/registryhandler.cpp, behavior-test/registry and refs/registry:
//   queue 2, Registry A (0x00401a70..0x0040232f, prepared in the queue groups 1-2 prep): GetRuntimeClass, the constructor /
//     destructor, Open, OpenUser, Query, QueryByName, QueryInt, QueryIntByName, QueryRect (NEW), QueryPoint;
//   queue 3, Registry B (0x00402330..0x00402c5f, prepared in the queue groups 3-5 prep): the Get* / Set* accessors (Owner's Kit's
//     GetString / GetInt / GetPoint / SetString / SetInt / SetPoint, Funeral Kit's GetIntByName / SetIntByName, all identical (masked),
//     archive/logs/verify-ported-g3-5.log) and Health Kit's further by-name / RECT / raw variants: QueryPointByName (Funeral Kit's
//     QueryIntByName with size 8), SetRect (Owner's Kit's SetPoint with size 0x10), and NEW GetStringByName, GetRect, GetPointByName,
//     Set (REG_BINARY data / size), SetByName, SetStringByName, SetRectByName, SetPointByName (invented names, Funeral Kit's by-name
//     pattern; read end to end). Unreferenced (dead): GetStringByName, GetIntByName, GetRect, GetPointByName, Set, SetByName,
//     SetRectByName; QueryPointByName / SetStringByName / SetRect / SetPointByName are called only by those. Its declarations are the
//     marked block below (a shared-header change for the locked registryhandler.cpp and its driver only), its RE_HOOK lines and bodies
//     follow queue 2's in src/registryhandler.cpp.
// Ported from applets/ownerskit src/registryhandler.h (14 members) and applets/funeralkit src/registryhandler.h (the CString-name
// members), both read-only. Queue 2's members, verified against this exe's bytes (archive/logs/verify-ported-g1.log, masked byte
// compare): GetRuntimeClass / ctor / dtor / Open / OpenUser / Query / QueryInt / QueryPoint identical to Owner's Kit's, QueryByName /
// QueryIntByName identical to Funeral Kit's (the CString passed BY VALUE: the callee destroys it, each has an EH frame and a ~CString
// funclet; invented names, Funeral Kit's), QueryRect NEW (QueryInt's text with size 0x10; invented name; only caller 0x00402650,
// queue 3's dead GetRect shape).
// Users (queue 2's members): CPropSheet (member +0x94: ctor 0x00407000 at 0x00407053), CHealthSheet 0x00410020 (OpenUser "Gameware
// Development" 0x00416180 / "Creatures 1\Health Kit" 0x004167bc / "1.0" 0x004161a4), and locals (Open + GetString "Main Directory"
// 0x004163c0): 0x004038e0, 0x00404fe0, 0x00405610, 0x00407880, CPropSheet::GetMainDirectory 0x00407970, 0x0040c9b0; Open + SetString in the
// app's RegisterTool 0x00406ac0.
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded.
// ORIGINAL BUG: the constructor never initialises m_hMachine / m_hUser, and the destructor closes both unconditionally: a handler that
// was never opened, opened with OpenUser only (m_hMachine) or whose Open failed passes an uninitialised HKEY to RegCloseKey.
// ORIGINAL QUIRK: Open / OpenUser build the key in a char[128] with unchecked strcpy / strcat, do not free the previous name copies
// when called again, and Open fails (m_valid stays FALSE) when the HKLM key cannot be opened although the HKCU key was created
// (refs/registry/ref.cpp).
// ORIGINAL QUIRK (queue 3): GetString / GetStringByName copy the default with strcpy, ignoring the buffer size; the Get* members write
// the default back (Set*) and copy it only when the query fails, so a stored value longer than the buffer (ERROR_MORE_DATA) is
// replaced by the default; the Set* members' result is ignored there. Set / SetByName (REG_BINARY) pass the caller's size unchecked.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// One open registry key pair (HKLM read-only + HKCU) plus a "valid" flag.
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x00412320, CRuntimeClass 0x004160c0 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x004160c0 (its _GetBaseClass, 0x00401a70, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00401aa0

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    // ---- queue 2 (Registry A) ----
    CRegistryHandler();                                                          // 0x00401ab0
    virtual ~CRegistryHandler();                                                 // 0x00401b40 (scalar deleting destructor 0x00401b20, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x00401bf0 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x00401e70 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x004020e0
    BOOL QueryByName(BOOL machine, CString name, BYTE* data, DWORD size);        // 0x00402140 Query with a CString name (Funeral Kit's; invented name)
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x004021f0 (Query, 4 bytes)
    BOOL QueryIntByName(BOOL machine, CString name, int* value);                 // 0x00402220 QueryByName(machine, name (a copy), value, 4) (Funeral Kit's; invented name)
    BOOL QueryRect(BOOL machine, LPCSTR name, RECT* value);                      // 0x004022d0 NEW (Query, 0x10 bytes; invented name)
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x00402300 (Query, 8 bytes)
    // ---- queue 3 (Registry B, 0x00402330..0x00402c5f; queue groups 3-5 prep) ----
    BOOL QueryPointByName(BOOL machine, CString name, POINT* value);                        // 0x00402330 QueryByName(machine, name (a copy), value, 8) (invented name)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);        // 0x004023e0 Query, else SetString + strcpy(buffer, def)
    void GetStringByName(BOOL machine, CString name, char* buffer, DWORD size, LPCSTR def); // 0x00402450 NEW: QueryByName, else SetStringByName + strcpy (invented name)
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                            // 0x00402540 QueryInt, else SetInt + *value = def
    void GetIntByName(BOOL machine, CString name, int* value, int def);                     // 0x00402580 QueryIntByName, else SetIntByName + *value = def (Funeral Kit's; invented name)
    void GetRect(BOOL machine, LPCSTR name, RECT* value, const RECT* def);                  // 0x00402650 NEW: QueryRect, else SetRect + *value = *def (invented name)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);               // 0x004026b0 QueryPoint, else SetPoint + *value = *def
    void GetPointByName(BOOL machine, CString name, POINT* value, const POINT* def);        // 0x00402700 NEW: QueryPointByName, else SetPointByName + *value = *def (invented name)
    BOOL Set(BOOL machine, LPCSTR name, const BYTE* data, DWORD size);                      // 0x004027e0 NEW: REG_BINARY, size bytes (invented name)
    BOOL SetByName(BOOL machine, CString name, const BYTE* data, DWORD size);               // 0x00402820 NEW: Set with a CString name (invented name)
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                                // 0x004028c0 REG_SZ, strlen + 1
    BOOL SetStringByName(BOOL machine, CString name, LPCSTR value);                         // 0x00402910 NEW: SetString with a CString name (invented name)
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                                      // 0x004029c0 REG_DWORD
    BOOL SetIntByName(BOOL machine, CString name, int value);                               // 0x00402a00 SetInt with a CString name (Funeral Kit's; invented name)
    BOOL SetRect(BOOL machine, LPCSTR name, const RECT* value);                             // 0x00402aa0 NEW: REG_BINARY, 0x10 bytes (invented name)
    BOOL SetRectByName(BOOL machine, CString name, const RECT* value);                      // 0x00402ae0 NEW: SetRect with a CString name (invented name)
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                           // 0x00402b80 REG_BINARY, 8 bytes
    BOOL SetPointByName(BOOL machine, CString name, const POINT* value);                    // 0x00402bc0 NEW: SetPoint with a CString name (invented name)
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
