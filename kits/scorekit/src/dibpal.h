// ---- Overview (plain English) ----
// Declares CDIBPal, the Windows palette built from a bitmap's colour table so that the 256-colour pictures
// show their true colours on a 256-colour screen (the usual display mode in 1996).
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) DIB palette (reconstruction; members in src/dibpal.cpp). A CPalette subclass in
// the style of Nigel Thompson's CDIBPal ("Animation Techniques in Win32"), reduced to an identity-style palette builder: Create(pDIB)
// takes entries 10..245 from the DIB's colour table (PC_NOCOLLAPSE) and fills the 20 static system-colour slots 0..9 / 246..255
// with PC_EXPLICIT indices. Users: CDIBStatic 0x00404080 (new CDIBPal + Create(its CDIB), then a DIB section).
// IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) is written out in src/dibpal.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifndef PC_EXPLICIT
#define PC_EXPLICIT 0x02  // wingdi.h (the fake windows.h of the behavior tests only defines PC_NOCOLLAPSE)
#endif

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A palette made from a CDIB's colours, keeping Windows' 20 fixed system colours in place.
class CDIBPal : public CPalette {  // 0xc bytes, vtable 0x0040a000 (5 slots), CRuntimeClass 0x0040c058 (schema 0)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBPal;          // 0x0040c058 (its _GetBaseClass, 0x00401070, returns RUNTIME_CLASS(CPalette))
    static CObject* __stdcall CreateObject();         // 0x00401000
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004010a0

    LOGPALETTE* m_pLogPal;  // +0x08 the LOGPALETTE Create builds (deleted and NULL again when Create returns; NOT set by the constructor)

    CDIBPal();                // 0x004010b0 (inline CObject / CGdiObject (m_hObject = NULL) / CPalette constructors first)
    virtual ~CDIBPal();       // 0x00401160 (scalar deleting destructor 0x00401140, vtable +0x04; then ~CPalette 0x004014a0)
    BOOL Create(CDIB* pDIB);  // 0x004011d0 builds the 256-entry palette from pDIB's colour table, Attach(::CreatePalette(...))
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBPal, 0xc);
VALIDATE_OFFSET(CDIBPal, m_pLogPal, 0x08);
