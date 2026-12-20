// ---- Overview (plain English) ----
// CDIBPal is a Windows palette (the 256 screen colours available in 8-bit display modes) built from a
// CDIB picture's colour table, so that the picture shows in its real colours.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") DIB palette (queue 7 DIB B, queue groups 6-7 prep 2026-12-12; members in
// src/dibpal.cpp). A CPalette subclass in the style of Nigel Thompson's CDIBPal ("Animation Techniques in Win32"): Create(pDIB) takes
// entries 10..245 from the DIB's colour table (PC_NOCOLLAPSE) and fills the 20 static system-colour slots 0..9 / 246..255 with
// PC_EXPLICIT indices. Used by CDIBStatic::MakeBitmap 0x0040a7a0 (new CDIBPal + Create(its CDIB)) and CDIBStatic 0x0040ac00 (queue 10,
// NEW: SetEntry164 with a PC_RESERVED entry, palette animation). Ported from applets/ownerskit src/dibpal.h (read-only, its FINAL
// version), every address re-keyed and checked by archive/match/verify_ported_g6_7.py (archive/logs/verify-ported-g6-7.log: the 5
// ported members and the CPalette copies identical modulo addresses). NEW here: operator>> 0x004010b0 (IMPLEMENT_SERIAL's extraction
// operator, unreferenced), GetNumColors 0x00401300 (Thompson's name; unreferenced), SetEntry164 0x00401330 (invented name).
// IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) is written out in src/dibpal.cpp.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifndef PC_EXPLICIT
#define PC_EXPLICIT 0x02  // wingdi.h (the fake windows.h of the behavior tests only defines PC_NOCOLLAPSE)
#endif
#ifdef KIT_FAKE_WIN
// wingdi.h's SetPaletteEntries (GDI32): the behavior tests' fake windows.h declares GetPaletteEntries only; declared here instead of
// changing the shared fake header (the dib suite's driver defines it)
UINT SetPaletteEntries(HPALETTE palette, UINT start, UINT count, const PALETTEENTRY* entries);
#endif

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A Windows palette made from a picture's colour table.
class CDIBPal : public CPalette {  // 0xc bytes, vtable 0x00412058 (5 slots), runtime-class record 0x00416068
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBPal;          // 0x00416068 (its _GetBaseClass, 0x00401070, returns RUNTIME_CLASS(CPalette))
    static CObject* __stdcall CreateObject();         // 0x00401000
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x004010a0

    LOGPALETTE* m_pLogPal;  // +0x08 the LOGPALETTE Create builds (deleted and NULL again when Create returns; NOT set by the constructor)

    CDIBPal();                // 0x004010d0 (inline CObject / CGdiObject (m_hObject = NULL) / CPalette constructors first)
    virtual ~CDIBPal();       // 0x00401180 (scalar deleting destructor 0x00401160, vtable +0x04; then ~CPalette)
    BOOL Create(CDIB* pDIB);  // 0x004011f0 builds the 256-entry palette from pDIB's colour table, Attach(::CreatePalette(...))
    int GetNumColors();       // 0x00401300 NEW: GetObject(sizeof(int), &n) ? n : 0
    UINT SetEntry164(PALETTEENTRY* pe);  // 0x00401330 NEW: ::SetPaletteEntries(m_hObject, 164, 1, pe), then GetPaletteEntries back
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBPal, 0xc);
VALIDATE_OFFSET(CDIBPal, m_pLogPal, 0x08);

CArchive& AFXAPI operator>>(CArchive& ar, CDIBPal*& pOb);  // 0x004010b0 (IMPLEMENT_SERIAL; NEW, unreferenced)
