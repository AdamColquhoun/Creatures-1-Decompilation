// ---- Overview (plain English) ----
// Declares CWeightFont, a font that is created by size and a weight number 0..4 (light .. bold).
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) font with a weight table (reconstruction; members in src/weightfont.cpp).
// CWeightFont is an invented name: a CFont subclass (vtable 0x0040a9e8, no runtime class of its own: slot 0 is CFont::GetRuntimeClass,
// MFC40 3153) whose constructor fills a five-entry table of font weights (FW_LIGHT 300 .. FW_BOLD 700) and whose Create picks the
// weight by index from it. Its only user is CScorePage: the member at +0x5dc (constructed by CScorePage's constructor 0x004073a0,
// destroyed by its destructor / unwind funclets 0x0040787c / 0x00407b91) and Create(16, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL) in its
// WM_CREATE handler 0x00407d80 (a 16-pixel bold Swiss font).
// The application's own font (CScoreKitApp::m_font) is a plain CFont (vtable 0x0040a9b8): CFont's scalar deleting destructor 0x00404ee0
// and the out-of-line ~CFont copy 0x00404f50 (indexed with the app group) are that class's; ~CWeightFont ends by calling 0x00404f50.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// A CFont made by height and weight index (see Create).
class CWeightFont : public CFont {  // 0x1c bytes, vtable 0x0040a9e8 (5 slots: CFont::GetRuntimeClass 0x00409880, scalar deleting
                                    // destructor 0x00405950, CObject's Serialize / AssertValid / Dump 0x00401310 / 0x00401330 / 0x00401340)
public:
    CWeightFont();            // 0x004058a0 (inline CObject / CGdiObject (m_hObject = NULL) / CFont constructors first)
    virtual ~CWeightFont();   // 0x00405970 (scalar deleting destructor 0x00405950, vtable +0x04; then ~CFont 0x00404f50)
    // 0x004059e0: Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], style & 2, style & 4, style & 8, ANSI_CHARSET,
    // OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, pitch | family | 4, face)); style bits 2 / 4 / 8 = italic / underline / strike-out
    BOOL Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face);

    int m_weights[5];  // +0x08 FW_LIGHT, FW_NORMAL, FW_MEDIUM, FW_SEMIBOLD, FW_BOLD (300, 400, 500, 600, 700)
};
#pragma pack(pop)
VALIDATE_SIZE(CWeightFont, 0x1c);
VALIDATE_OFFSET(CWeightFont, m_weights, 0x08);
