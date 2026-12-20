// ---- Overview (plain English) ----
// CDIBPal: a Windows palette made from a CDIB's colours, so 256-colour pictures show correctly on the
// 256-colour displays common in 1996.
// Injector.exe (Creatures 1 applet "Object Injector") DIB palette (reconstruction; members in src/dibpal.cpp). A CPalette subclass in
// the style of Nigel Thompson's CDIBPal ("Animation Techniques in Win32"), reduced to an identity-style palette builder: Create(pDIB)
// takes entries 10..245 from the DIB's colour table (PC_NOCOLLAPSE) and fills the 20 static system-colour slots 0..9 / 246..255
// with PC_EXPLICIT indices. Users: CDIBStatic 0x004089f0 (new CDIBPal + Create(its CDIB), then a DIB section).
// The same source as Score Kit's CDIBPal (all 5 members identical modulo addresses).
// IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) is written out in src/dibpal.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifndef PC_EXPLICIT
#define PC_EXPLICIT 0x02  // wingdi.h (the fake windows.h of the behavior tests only defines PC_NOCOLLAPSE)
#endif

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// Palette built from a DIB's colour table.
class CDIBPal : public CPalette {  // 0xc bytes, vtable 0x0040b8e8 (5 slots), CRuntimeClass 0x0040e3e8 (schema 0)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBPal;          // 0x0040e3e8 (its _GetBaseClass, 0x004061e0, returns RUNTIME_CLASS(CPalette))
    static CObject* __stdcall CreateObject();         // 0x00406170
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x00406210

    LOGPALETTE* m_pLogPal;  // +0x08 the LOGPALETTE Create builds (deleted and NULL again when Create returns; NOT set by the constructor)

    CDIBPal();                // 0x00406220 (inline CObject / CGdiObject (m_hObject = NULL) / CPalette constructors first)
    virtual ~CDIBPal();       // 0x004062d0 (scalar deleting destructor 0x004062b0, vtable +0x04; then ~CPalette 0x004064c0)
    BOOL Create(CDIB* pDIB);  // 0x00406340 builds the 256-entry palette from pDIB's colour table, Attach(::CreatePalette(...))
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBPal, 0xc);
VALIDATE_OFFSET(CDIBPal, m_pLogPal, 0x08);
