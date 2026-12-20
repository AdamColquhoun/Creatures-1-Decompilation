// ---- Overview (plain English) ----
// CWeightFont: a CFont with a small table that turns a weight number 0..4 into a Windows font weight.
// Injector.exe (Creatures 1 applet "Object Injector") font with a weight table (reconstruction; members in src/weightfont.cpp).
// CWeightFont is an invented name: a CFont subclass (vtable 0x0040bde8, no runtime class of its own: slot 0 is CFont::GetRuntimeClass,
// MFC40 3153) whose constructor fills a five-entry table of font weights (FW_LIGHT 300 .. FW_BOLD 700) and whose Create picks the
// weight by index from it. Its only user is CObjectInjectorDlg: the member at +0x7bc (constructed by its constructor
// 0x00401460, destroyed by its destructor / unwind funclets 0x00401d2b / 0x0040186c) and Create(12, 4, 0, VARIABLE_PITCH, FF_SWISS,
// NULL) in its OnInitDialog 0x00402060 (a 12-pixel bold Swiss font; Score Kit's CScorePage: 16 pixels).
// The application's own font (CInjectorApp::m_font) is a plain CFont (vtable 0x0040b750): CFont's scalar deleting destructor 0x00405120
// and the out-of-line ~CFont copy 0x00405190 (indexed with the app group) are that class's; ~CWeightFont ends by calling 0x00405190.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

#pragma pack(push, 1)
// A font created by weight index.
class CWeightFont : public CFont {  // 0x1c bytes, vtable 0x0040bde8 (5 slots: CFont::GetRuntimeClass 0x0040aa5e, scalar deleting
                                    // destructor 0x0040a5d0, CObject's Serialize / AssertValid / Dump 0x00401350 / 0x00401370 / 0x00401380)
public:
    CWeightFont();            // 0x0040a520 (inline CObject / CGdiObject (m_hObject = NULL) / CFont constructors first)
    virtual ~CWeightFont();   // 0x0040a5f0 (scalar deleting destructor 0x0040a5d0, vtable +0x04; then ~CFont 0x00405190)
    // 0x0040a660: Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], style & 2, style & 4, style & 8, ANSI_CHARSET,
    // OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, pitch | family | 4, face)); style bits 2 / 4 / 8 = italic / underline / strike-out
    BOOL Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face);

    int m_weights[5];  // +0x08 FW_LIGHT, FW_NORMAL, FW_MEDIUM, FW_SEMIBOLD, FW_BOLD (300, 400, 500, 600, 700)
};
#pragma pack(pop)
VALIDATE_SIZE(CWeightFont, 0x1c);
VALIDATE_OFFSET(CWeightFont, m_weights, 0x08);
