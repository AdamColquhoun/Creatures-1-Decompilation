// ---- Overview (plain English) ----
// CRegistryHandler is a small helper for the Windows registry, where the kit
// keeps its settings (window position, "On Top", last page, the chemical
// themes of the Biochemistry page) and where it reads the game's settings
// (installation folder, privilege level). One handler opens one key
// "SOFTWARE\<company>\<product>\<version>", both under HKEY_CURRENT_USER
// (per user, read/write) and, with Open, under HKEY_LOCAL_MACHINE (machine
// wide, read only). Every accessor's first argument picks which: TRUE = the
// machine key, FALSE = the user key. The Get* functions return a default (and
// try to store it) when a value is missing.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") registry settings (reconstruction; members in src/registryhandler.cpp). The same
// source as Health Kit's / Owner's Kit's / Breeder's Kit's / Funeral Kit's / Injector's / Score Kit's / Observation's CRegistryHandler,
// with Funeral Kit's CString-name members. Science Kit's file 0x0040cd70..0x0040d93f is one queue group (queue 2, prepared in the
// queue groups 1-3 prep): GetRuntimeClass, the constructor / destructor, Open, OpenUser, Query, QueryByName, QueryInt, QueryIntByName,
// QueryPoint, GetString, GetInt, GetIntByName, GetPoint, SetString, SetInt, SetIntByName, SetPoint (18 members).
// Ported from applets/healthkit src/registryhandler.h (read-only; there from applets/ownerskit's and applets/funeralkit's), cut to the
// members this program has: Health Kit's QueryRect, QueryPointByName, GetStringByName, GetRect, GetPointByName, Set, SetByName,
// SetStringByName, SetRect, SetRectByName and SetPointByName are not in this exe. Every member verified against this exe's bytes
// (archive/logs/verify-ported-g1-3.log, masked byte compare): all 18 identical to Health Kit's (= Owner's Kit's GetRuntimeClass / ctor /
// dtor / Open / OpenUser / Query / QueryInt / QueryPoint / GetString / GetInt / GetPoint / SetString / SetInt / SetPoint, Funeral Kit's
// QueryByName / QueryIntByName / GetIntByName / SetIntByName: the CString passed BY VALUE, the callee destroys it, each has an EH
// frame and a ~CString funclet; invented names, Funeral Kit's).
// Users: CPropSheet (member +0x94: ctor 0x0040b1e0 at 0x0040b233), CScienceSheet 0x00408420 (OpenUser "Gameware Development" 0x0041620c
// / "Creatures 1\Science Kit" 0x004163f4), locals with Open + GetString ("Main Directory" 0x004161f8 among others): 0x00404030,
// 0x00404330, 0x00404840, 0x0040ba50, CPropSheet::GetMainDirectory 0x0040bb40, 0x00410130, 0x00410280; Open + SetString in the app's
// RegisterTool 0x00409670; GetIntByName 0x00403cd0 and SetIntByName 0x00403da0 (unlike Health Kit, where the by-name Get / Set are dead).
// One key "SOFTWARE\<company>\<product>\<version>" created under HKEY_CURRENT_USER and (Open only) opened read-only under
// HKEY_LOCAL_MACHINE; every accessor takes `machine` (nonzero: the HKLM key, zero: the HKCU key) and does nothing (returns FALSE)
// until Open / OpenUser succeeded.
// ORIGINAL BUG: the constructor never initialises m_hMachine / m_hUser, and the destructor closes both unconditionally: a handler that
// was never opened, opened with OpenUser only (m_hMachine) or whose Open failed passes an uninitialised HKEY to RegCloseKey.
// ORIGINAL QUIRK: Open / OpenUser build the key in a char[128] with unchecked strcpy / strcat, do not free the previous name copies
// when called again, and Open fails (m_valid stays FALSE) when the HKLM key cannot be opened although the HKCU key was created
// (refs/registry/ref.cpp).
// ORIGINAL QUIRK: GetString copies the default with strcpy, ignoring the buffer size; the Get* members write the default back (Set*)
// and copy it only when the query fails, so a stored value longer than the buffer (ERROR_MORE_DATA) is replaced by the default; the
// Set* members' result is ignored there.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// Registry access for one company/product/version key.
class CRegistryHandler : public CObject {  // 0x1c bytes, vtable 0x004134d0, CRuntimeClass 0x004166e8 (schema 0xffff)
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCRegistryHandler;  // 0x004166e8 (its _GetBaseClass, 0x0040cd70, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040cda0

    BOOL m_valid;       // +0x04 TRUE once Open / OpenUser succeeded
    char* m_company;    // +0x08 copies of the three key names (new char[])
    char* m_product;    // +0x0c
    char* m_version;    // +0x10
    HKEY m_hMachine;    // +0x14 under HKEY_LOCAL_MACHINE (KEY_READ; Open only)
    HKEY m_hUser;       // +0x18 under HKEY_CURRENT_USER (KEY_ALL_ACCESS)

    // Note: m_hMachine / m_hUser are left unset (the ORIGINAL BUG above).
    CRegistryHandler();                                                          // 0x0040cdb0
    virtual ~CRegistryHandler();                                                 // 0x0040ce40 (scalar deleting destructor 0x0040ce20, vtable +0x04)
    BOOL Open(LPCSTR company, LPCSTR product, LPCSTR version);                   // 0x0040cef0 HKCU (create) + HKLM (open)
    BOOL OpenUser(LPCSTR company, LPCSTR product, LPCSTR version);               // 0x0040d170 HKCU only
    BOOL Query(BOOL machine, LPCSTR name, BYTE* data, DWORD size);               // 0x0040d3e0
    BOOL QueryByName(BOOL machine, CString name, BYTE* data, DWORD size);        // 0x0040d440 Query with a CString name (Funeral Kit's; invented name)
    BOOL QueryInt(BOOL machine, LPCSTR name, int* value);                        // 0x0040d4f0 (Query, 4 bytes)
    BOOL QueryIntByName(BOOL machine, CString name, int* value);                 // 0x0040d520 QueryByName(machine, name (a copy), value, 4) (Funeral Kit's; invented name)
    BOOL QueryPoint(BOOL machine, LPCSTR name, POINT* value);                    // 0x0040d5d0 (Query, 8 bytes)
    void GetString(BOOL machine, LPCSTR name, char* buffer, DWORD size, LPCSTR def);        // 0x0040d600 Query, else SetString + strcpy(buffer, def)
    void GetInt(BOOL machine, LPCSTR name, int* value, int def);                            // 0x0040d670 QueryInt, else SetInt + *value = def
    void GetIntByName(BOOL machine, CString name, int* value, int def);                     // 0x0040d6b0 QueryIntByName, else SetIntByName + *value = def (Funeral Kit's; invented name)
    void GetPoint(BOOL machine, LPCSTR name, POINT* value, const POINT* def);               // 0x0040d780 QueryPoint, else SetPoint + *value = *def
    BOOL SetString(BOOL machine, LPCSTR name, LPCSTR value);                                // 0x0040d7d0 REG_SZ, strlen + 1
    BOOL SetInt(BOOL machine, LPCSTR name, int value);                                      // 0x0040d820 REG_DWORD
    BOOL SetIntByName(BOOL machine, CString name, int value);                               // 0x0040d860 SetInt with a CString name (Funeral Kit's; invented name)
    BOOL SetPoint(BOOL machine, LPCSTR name, const POINT* value);                           // 0x0040d900 REG_BINARY, 8 bytes
};
#pragma pack(pop)
VALIDATE_SIZE(CRegistryHandler, 0x1c);
VALIDATE_OFFSET(CRegistryHandler, m_valid, 0x04);
VALIDATE_OFFSET(CRegistryHandler, m_company, 0x08);
VALIDATE_OFFSET(CRegistryHandler, m_hMachine, 0x14);
VALIDATE_OFFSET(CRegistryHandler, m_hUser, 0x18);
