// ---- Overview (plain English) ----
// CWeightFont is a font whose boldness is chosen by a small index (0 = light
// ... 4 = bold) instead of a raw Windows weight number. The Genetics page uses
// it for its text. The character width is always half the height.
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") font with a weight table (reconstruction; queue 7 DIBStatic + CWeightFont, queue
// groups 7-8 prep 2026-12-13; members in src/weightfont.cpp). CWeightFont is an invented name: a CFont subclass (vtable 0x004122b0, no
// runtime class of its own: slot 0 is CFont::GetRuntimeClass, MFC40 3153) whose constructor fills a five-entry table of font weights
// (FW_LIGHT 300 .. FW_BOLD 700) and whose Create picks the weight by index from it. Ported from applets/healthkit src/weightfont.h
// (read-only; there from Owner's Kit's FINAL version), cut to the three members this program has (Owner's Kit's set; Health Kit's
// CreateBySize is not here), every address re-keyed (archive/match/rekey_g7_8.py) and checked by archive/match/verify_ported_g7_8.py
// (archive/logs/verify-ported-g7-8.log: the three members identical (masked) to Health Kit's 0x004081a0.. / 0x00408380 and to Owner's
// Kit's 0x004073c0..OwnersKit.exe 0x0040756f). Users here (direct calls found in ScienceKit.exe's bytes, same log section 3): constructed by
// 0x0040e480 (CChromosonePage's constructor, queue 25), Create called by 0x0040f4f0 / 0x0040fc00 (CChromosonePage); the destructor is
// reached from that page's EH funclets. The plain-CFont scalar deleting destructor / out-of-line ~CFont copy follow the class in its
// file (0x00401e00 / 0x00401e70, with the CObject / CGdiObject copies 0x00401cf0..0x00401df3: queue 7's Library line), as in Owner's
// Kit; ~CWeightFont ends by calling 0x00401e70 (through its funclet 0x00401c6d).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// A font with a lookup table of five boldness levels.
class CWeightFont : public CFont {  // 0x1c bytes, vtable 0x004122b0 (5 slots: CFont::GetRuntimeClass thunk 0x00410b66, scalar deleting
                                    // destructor 0x00401bf0, CObject's Serialize / AssertValid / Dump 0x00401aa0 / 0x00401ac0 / 0x00401ad0)
public:
    CWeightFont();            // 0x00401b40 (inline CObject / CGdiObject (m_hObject = NULL) / CFont constructors first)
    virtual ~CWeightFont();   // 0x00401c10 (scalar deleting destructor 0x00401bf0, vtable +0x04; then ~CFont 0x00401e70 through
                              // the funclet 0x00401c6d)
    // 0x00401c80: Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], style & 2, style & 4, style & 8, ANSI_CHARSET,
    // OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, pitch | family | 4, face)); style bits 2 / 4 / 8 = italic / underline / strike-out
    BOOL Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face);

    int m_weights[5];  // +0x08 FW_LIGHT, FW_NORMAL, FW_MEDIUM, FW_SEMIBOLD, FW_BOLD (300, 400, 500, 600, 700)
};
#pragma pack(pop)
VALIDATE_SIZE(CWeightFont, 0x1c);
VALIDATE_OFFSET(CWeightFont, m_weights, 0x08);
