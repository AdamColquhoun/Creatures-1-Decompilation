// ---- Overview (plain English) ----
// A Windows palette built from a 256-colour bitmap, for 256-colour (8-bit) screens. Windows
// reserves 20 colours for itself (the first 10 and last 10 palette slots), so this palette points
// those slots straight at the system's own colours and takes the 236 colours in between from the
// bitmap. Drawing the bitmap with this palette then needs no colour translation.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") DIB palette (queue 5, tick 5 prep 2026-12-06; members in src/dibpal.cpp). A CPalette
// subclass in the style of Nigel Thompson's CDIBPal ("Animation Techniques in Win32"), reduced to an identity-style palette builder:
// Create(pDIB) takes entries 10..245 from the DIB's colour table (PC_NOCOLLAPSE) and fills the 20 static system-colour slots 0..9 /
// 246..255 with PC_EXPLICIT indices. Used by CDIBStatic::MakeBitmap 0x0040ac80 (new CDIBPal + Create(its CDIB), then a DIB section).
// Ported from applets/breederskit src/dibpal.h (read-only, its FINAL version; there from Injector's / Score Kit's / Funeral Kit's),
// every address re-keyed by archive/match/rekey_dib_g5.py and checked by archive/match/verify_ported_g5.py
// (archive/logs/verify-ported-g5.log: all 5 members and the CPalette copies byte-identical modulo addresses, delta +0x4970).
// IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) is written out in src/dibpal.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifndef PC_EXPLICIT
#define PC_EXPLICIT 0x02  // wingdi.h (the fake windows.h of the behavior tests only defines PC_NOCOLLAPSE)
#endif

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// The bitmap-based palette; see the overview above.
class CDIBPal : public CPalette {  // 0xc bytes, vtable 0x0040f398 (5 slots), runtime-class symbol 0x00412718
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBPal;          // 0x00412718 (its _GetBaseClass, 0x0040c230, returns RUNTIME_CLASS(CPalette))
    static CObject* __stdcall CreateObject();         // 0x0040c1c0
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040c260

    LOGPALETTE* m_pLogPal;  // +0x08 the LOGPALETTE Create builds (deleted and NULL again when Create returns; NOT set by the constructor)

    CDIBPal();                // 0x0040c270 (inline CObject / CGdiObject (m_hObject = NULL) / CPalette constructors first)
    virtual ~CDIBPal();       // 0x0040c320 (scalar deleting destructor 0x0040c300, vtable +0x04; then ~CPalette)
    BOOL Create(CDIB* pDIB);  // 0x0040c390 builds the 256-entry palette from pDIB's colour table, Attach(::CreatePalette(...))
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBPal, 0xc);
VALIDATE_OFFSET(CDIBPal, m_pLogPal, 0x08);
