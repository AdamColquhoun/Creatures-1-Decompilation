// ---- Overview (plain English) ----
// CWeightFont is a font helper: a Windows font whose boldness is picked by a small number
// (0 light .. 4 bold) instead of the raw weight value. The pages use it for their labels.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") font with a weight table (reconstruction; queue 10, queue group 10 prep 2026-12-12;
// members in src/weightfont.cpp). CWeightFont is an invented name: a CFont subclass (vtable 0x00412b90, no runtime class of its own:
// slot 0 is CFont::GetRuntimeClass, MFC40 3153) whose constructor fills a five-entry table of font weights (FW_LIGHT 300 .. FW_BOLD 700)
// and whose Create picks the weight by index from it. Ported from applets/ownerskit src/weightfont.h (read-only, its FINAL version; =
// Breeder's Kit's / Injector's / Score Kit's), every address re-keyed from archive/match/verify_ported_g10.py's segment map (the three
// members identical (masked) to Owner's Kit's 0x004073c0..0x0040756f), plus the NEW CreateBySize 0x004082e0 (unreferenced; invented
// name). Users here (direct calls found in HealthKit.exe's bytes, archive/logs/verify-ported-g10.log section 4): members constructed
// by 0x00402d30 (CStatePage) and 0x00404320 (CAddObjectPage, two), created by 0x00403330 and 0x00404ce0; the destructor is reached by
// jumps from those pages' EH funclets. The plain-CFont scalar deleting destructor / out-of-line ~CFont copy are the app file's
// 0x00406cc0 / 0x00406d30 here (Owner's Kit had them at its CWeightFont file's end); ~CWeightFont ends by calling 0x00406d30.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// A CFont with a five-entry table of weights (300..700).
class CWeightFont : public CFont {  // 0x1c bytes, vtable 0x00412b90 (5 slots: CFont::GetRuntimeClass thunk 0x00410b52, scalar deleting
                                    // destructor 0x00408250, CObject's Serialize / AssertValid / Dump 0x004013a0 / 0x004013c0 / 0x004013d0)
public:
    CWeightFont();            // 0x004081a0 (inline CObject / CGdiObject (m_hObject = NULL) / CFont constructors first)
    virtual ~CWeightFont();   // 0x00408270 (scalar deleting destructor 0x00408250, vtable +0x04; then ~CFont 0x00406d30)
    // 0x00408380: Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], style & 2, style & 4, style & 8, ANSI_CHARSET,
    // OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, pitch | family | 4, face)); style bits 2 / 4 / 8 = italic / underline / strike-out
    BOOL Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face);
    // 0x004082e0 (NEW, invented name; unreferenced): size 1: Attach(::CreateFont(24, 12, 0, 0, m_weights[4], 0, 0, 0, ANSI_CHARSET,
    // OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, FF_SWISS | VARIABLE_PITCH | 4, "MS Sans Serif")); size 2: (16, 8, m_weights[3]);
    // any other size: (12, 6, m_weights[1])
    BOOL CreateBySize(BYTE size);

    int m_weights[5];  // +0x08 FW_LIGHT, FW_NORMAL, FW_MEDIUM, FW_SEMIBOLD, FW_BOLD (300, 400, 500, 600, 700)
};
#pragma pack(pop)
VALIDATE_SIZE(CWeightFont, 0x1c);
VALIDATE_OFFSET(CWeightFont, m_weights, 0x08);
