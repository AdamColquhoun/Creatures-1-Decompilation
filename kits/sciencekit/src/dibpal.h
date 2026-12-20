// ---- Overview (plain English) ----
// CDIBPal is a Windows palette made from a CDIB's colour table. On old
// 256-colour screens a program must tell Windows which 256 colours it wants;
// this class does that for the kit's pictures. The first and last 10 slots are
// left to the 20 fixed Windows system colours.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") DIB palette (queue 5 DIB, queue groups 4-6 prep 2026-12-13; members in
// src/dibpal.cpp). A CPalette subclass in the style of Nigel Thompson's CDIBPal ("Animation Techniques in Win32"): Create(pDIB) takes
// entries 10..245 from the DIB's colour table (PC_NOCOLLAPSE) and fills the 20 static system-colour slots 0..9 / 246..255 with
// PC_EXPLICIT indices. Used by CDIBStatic::MakeBitmap 0x0040ca10 (new CDIBPal + Create(its CDIB)). Ported from applets/healthkit
// src/dibpal.h (read-only; there from Owner's Kit's), cut to the five members this program has (every sibling's set; Health Kit's
// operator>> / GetNumColors / SetEntry164 are not here), every address re-keyed and checked by archive/match/verify_ported_g4_6.py
// (archive/logs/verify-ported-g4-6.log: the five members and the CPalette copies identical modulo addresses).
// IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) is written out in src/dibpal.cpp (no operator>> here).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#ifndef PC_EXPLICIT
#define PC_EXPLICIT 0x02  // wingdi.h (the fake windows.h of the behavior tests only defines PC_NOCOLLAPSE)
#endif

class CDIB;  // src/dib.h

#pragma pack(push, 1)
// A GDI palette built from a 256-colour bitmap's colour table.
class CDIBPal : public CPalette {  // 0xc bytes, vtable 0x00413500 (5 slots), runtime-class record 0x00416748
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDIBPal;          // 0x00416748 (its _GetBaseClass, 0x0040de40, returns RUNTIME_CLASS(CPalette))
    static CObject* __stdcall CreateObject();         // 0x0040ddd0
    virtual CRuntimeClass* GetRuntimeClass() const;   // vtable +0x00, 0x0040de70

    // Temporary buffer, only valid during Create.
    LOGPALETTE* m_pLogPal;  // +0x08 the LOGPALETTE Create builds (deleted and NULL again when Create returns; NOT set by the constructor)

    CDIBPal();                // 0x0040de80 (inline CObject / CGdiObject (m_hObject = NULL) / CPalette constructors first)
    virtual ~CDIBPal();       // 0x0040df30 (scalar deleting destructor 0x0040df10, vtable +0x04; then ~CPalette)
    BOOL Create(CDIB* pDIB);  // 0x0040dfa0 builds the 256-entry palette from pDIB's colour table, Attach(::CreatePalette(...))
};
#pragma pack(pop)
VALIDATE_SIZE(CDIBPal, 0xc);
VALIDATE_OFFSET(CDIBPal, m_pLogPal, 0x08);
