// ---- Overview (plain English) ----
// CDIBPal builds a Windows colour palette from a 256-colour bitmap. On 256-colour screens (common in
// 1996) a program must "realise" a palette to get its own colours; this one copies the bitmap's colours
// 10..245 and leaves the 20 colours that Windows reserves for itself (0..9 and 246..255) pointing at the
// system's own entries, so the kit's pictures display with exact colours without disturbing the desktop.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") DIB palette (reconstruction; members in src/dibpal.cpp). A CPalette subclass in
// the style of Nigel Thompson's CDIBPal ("Animation Techniques in Win32"), reduced to an identity-style palette builder: Create(pDIB)
// takes entries 10..245 from the DIB's colour table (PC_NOCOLLAPSE) and fills the 20 static system-colour slots 0..9 / 246..255
// with PC_EXPLICIT indices. Used by CDIBStatic at 0x00404750 (new CDIBPal + Create(its CDIB), then a DIB section).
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
// A GDI palette made from a CDIB's colour table.
class CDIBPal : public CPalette {  // 0xc bytes, vtable 0x0040fb30 (5 slots), runtime-class symbol 0x004124d8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBPal;          // 0x004124d8 (its _GetBaseClass, 0x004078c0, returns RUNTIME_CLASS(CPalette))
    static CObject* __stdcall CreateObject();         // 0x00407850
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004078f0

    LOGPALETTE* m_pLogPal;  // +0x08 the LOGPALETTE Create builds (deleted and NULL again when Create returns; NOT set by the constructor)

    CDIBPal();                // 0x00407900 (inline CObject / CGdiObject (m_hObject = NULL) / CPalette constructors first)
    virtual ~CDIBPal();       // 0x004079b0 (scalar deleting destructor 0x00407990, vtable +0x04; then ~CPalette)
    BOOL Create(CDIB* pDIB);  // 0x00407a20 builds the 256-entry palette from pDIB's colour table, Attach(::CreatePalette(...))
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBPal, 0xc);
VALIDATE_OFFSET(CDIBPal, m_pLogPal, 0x08);
