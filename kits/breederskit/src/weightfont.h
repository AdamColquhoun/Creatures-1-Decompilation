// ---- Overview (plain English) ----
// CWeightFont is a small font helper used by the kit's pages for their labels: Create takes a
// height, a weight chosen by number from a table (0 = light .. 4 = bold), style flags (italic,
// underline, strike-out) and a typeface name, and makes the matching Windows font.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") font with a weight table (reconstruction; members in src/weightfont.cpp).
// CWeightFont is an invented name (ported from applets/injector src/weightfont.h, = Score Kit's; all three members identical to
// Injector's 0x0040a520 / 0x0040a5f0 / 0x0040a660 instruction for instruction modulo addresses, BreedersKit.exe's Ghidra export checked
// against Injector's): a CFont subclass (vtable 0x004102b0, no runtime class of its own: slot 0 is CFont::GetRuntimeClass, MFC40 3153)
// whose constructor fills a five-entry table of font weights (FW_LIGHT 300 .. FW_BOLD 700) and whose Create picks the weight by index
// from it. Users (Breeder's Kit callers): members constructed by the page constructors 0x00402350 (CPregnancyPage, +0x5fc),
// 0x004085c0 (CFertilityPage, +0xd24) and 0x0040c340 (CAddObjectPage, +0x12c / +0x148), created by 0x00402820 (Create(16, 1, 0,
// VARIABLE_PITCH, FF_SWISS, NULL)), 0x00408e50 (Create(14, 4, ...)) and 0x0040cd00 (Create(17, 4, ...) / Create(14, 4, ...)).
// The application's own font is a plain CFont (vtable 0x0040f820): its scalar deleting destructor 0x00405a30 and the out-of-line
// ~CFont copy 0x00405aa0 (indexed with the app group, queue 12) are that class's; ~CWeightFont ends by calling 0x00405aa0.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// A CFont with an easy "weight by index" Create.
class CWeightFont : public CFont {  // 0x1c bytes, vtable 0x004102b0 (5 slots: CFont::GetRuntimeClass thunk 0x0040df86, scalar deleting
                                    // destructor 0x0040db40, CObject's Serialize / AssertValid / Dump 0x00402240 / 0x00402260 / 0x00402270)
public:
    CWeightFont();            // 0x0040da90 (inline CObject / CGdiObject (m_hObject = NULL) / CFont constructors first)
    virtual ~CWeightFont();   // 0x0040db60 (scalar deleting destructor 0x0040db40, vtable +0x04; then ~CFont 0x00405aa0)
    // 0x0040dbd0: Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], style & 2, style & 4, style & 8, ANSI_CHARSET,
    // OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, pitch | family | 4, face)); style bits 2 / 4 / 8 = italic / underline / strike-out
    BOOL Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face);

    int m_weights[5];  // +0x08 FW_LIGHT, FW_NORMAL, FW_MEDIUM, FW_SEMIBOLD, FW_BOLD (300, 400, 500, 600, 700)
};
#pragma pack(pop)
VALIDATE_SIZE(CWeightFont, 0x1c);
VALIDATE_OFFSET(CWeightFont, m_weights, 0x08);
