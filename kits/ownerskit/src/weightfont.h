// ---- Overview (plain English) ----
// A font helper: a CFont whose Create takes a weight as a small index (0 = light .. 4 = bold)
// instead of a raw Windows weight number, and derives the character width from the height.
// The certificate page uses it for the certificate text (the unused pedigree page too).
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") font with a weight table (reconstruction; queue 7, ticks 6-7 prep 2026-12-06;
// members in src/weightfont.cpp). CWeightFont is an invented name: a CFont subclass (vtable 0x0040eeb0, no runtime class of its own:
// slot 0 is CFont::GetRuntimeClass, MFC40 3153) whose constructor fills a five-entry table of font weights (FW_LIGHT 300 .. FW_BOLD 700)
// and whose Create picks the weight by index from it. Ported from applets/breederskit src/weightfont.h (read-only, its FINAL version; =
// Injector's / Score Kit's), every address re-keyed by archive/match/rekey_g6_7.py and checked against this program's bytes
// (archive/logs/verify-ported-g6.log: the three members byte-identical to Breeder's Kit's 0x0040da90..0x0040dc3d modulo relocations /
// call targets). Users here (direct calls found in OwnersKit.exe's bytes): members constructed by 0x004048f0 (CPedigreePage) and
// 0x0040c630 (CCertificatePage), created by 0x00404b10 and 0x0040c890; the destructor is reached by jumps from those pages' EH funclets.
// The application's own font is a plain CFont (vtable 0x0040eec8): its scalar deleting destructor 0x00407570 and the out-of-line ~CFont
// copy 0x004075e0 sit at the end of this file's span (indexed in queue 7's Library line: they are plain CFont's); ~CWeightFont ends by
// calling 0x004075e0.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// A CFont with a weight-index table; see the overview above.
class CWeightFont : public CFont {  // 0x1c bytes, vtable 0x0040eeb0 (5 slots: CFont::GetRuntimeClass thunk 0x0040d358, scalar deleting
                                    // destructor 0x00407470, CObject's Serialize / AssertValid / Dump 0x00402290 / 0x004022b0 / 0x004022c0)
public:
    CWeightFont();            // 0x004073c0 (inline CObject / CGdiObject (m_hObject = NULL) / CFont constructors first)
    virtual ~CWeightFont();   // 0x00407490 (scalar deleting destructor 0x00407470, vtable +0x04; then ~CFont 0x004075e0)
    // 0x00407500: Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], style & 2, style & 4, style & 8, ANSI_CHARSET,
    // OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, pitch | family | 4, face)); style bits 2 / 4 / 8 = italic / underline / strike-out
    BOOL Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face);

    int m_weights[5];  // +0x08 FW_LIGHT, FW_NORMAL, FW_MEDIUM, FW_SEMIBOLD, FW_BOLD (300, 400, 500, 600, 700)
};
#pragma pack(pop)
VALIDATE_SIZE(CWeightFont, 0x1c);
VALIDATE_OFFSET(CWeightFont, m_weights, 0x08);
