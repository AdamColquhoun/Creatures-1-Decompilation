// ---- Overview (plain English) ----
// On 256-colour displays (common in 1996) a program must give Windows a palette of the colours it wants.
// CDIBPal builds that palette from a bitmap's colour table: entries 10..245 are the picture's own colours, and
// the 20 colours Windows reserves for itself (0..9 and 246..255) are mapped straight to the system's entries.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") DIB palette (reconstruction; members in src/dibpal.cpp). A CPalette subclass in
// the style of Nigel Thompson's CDIBPal ("Animation Techniques in Win32"), reduced to an identity-style palette builder: Create(pDIB)
// takes entries 10..245 from the DIB's colour table (PC_NOCOLLAPSE) and fills the 20 static system-colour slots 0..9 / 246..255
// with PC_EXPLICIT indices. Users: CDIBStatic 0x004054a0 (new CDIBPal + Create(its CDIB), then a DIB section).
// The same source as Injector's / Score Kit's CDIBPal (ported from applets/injector src/dibpal.h, re-keyed by
// archive/match/rekey_g5_8.py; all 5 members and the CPalette copies identical modulo addresses, archive/logs/pair-dibpal.log).
// IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) is written out in src/dibpal.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifndef PC_EXPLICIT
#define PC_EXPLICIT 0x02  // wingdi.h (the fake windows.h of the behavior tests only defines PC_NOCOLLAPSE)
#endif

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A palette built from a bitmap (see the overview above).
class CDIBPal : public CPalette {  // 0xc bytes, vtable 0x0040eb90 (5 slots), CRuntimeClass 0x004113b0 (schema 0)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBPal;          // 0x004113b0 (its _GetBaseClass, 0x004060b0, returns RUNTIME_CLASS(CPalette))
    static CObject* __stdcall CreateObject();         // 0x00406040
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004060e0

    // m_pLogPal: temporary description used while creating the palette.
    LOGPALETTE* m_pLogPal;  // +0x08 the LOGPALETTE Create builds (deleted and NULL again when Create returns; NOT set by the constructor)

    CDIBPal();                // 0x004060f0 (inline CObject / CGdiObject (m_hObject = NULL) / CPalette constructors first)
    virtual ~CDIBPal();       // 0x004061a0 (scalar deleting destructor 0x00406180, vtable +0x04; then ~CPalette 0x00406390)
    BOOL Create(CDIB* pDIB);  // 0x00406210 builds the 256-entry palette from pDIB's colour table, Attach(::CreatePalette(...))
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBPal, 0xc);
VALIDATE_OFFSET(CDIBPal, m_pLogPal, 0x08);
