// ---- Overview (plain English) ----
// CWeightFont: a font whose Create takes a weight number 0..4 (light .. bold) instead of a Windows
// weight value. The injector page uses it for its labels (12 pixels, bold).
// Injector.exe (Creatures 1 applet "Object Injector") font with a weight table CWeightFont (reconstruction; queue 10 scaffold = Score Kit's tick 9 one, re-keyed: every hooked
// member starts as the placeholder body, the reference bodies are in refs/dibstatic/weightfont_ref.cpp). Class declaration: src/weightfont.h. No runtime class (vtable slot 0 is
// CFont::GetRuntimeClass). Compiler-generated, not reconstructed as source: 0x0040a5d0 the scalar deleting destructor, the inline
// CObject / CGdiObject / CFont constructors at the start of the constructor and its EH funclets 0x0040a5ab / 0x0040a5b3 / 0x0040a5c5
// (~CObject 0x00401340, ~CGdiObject 0x00403d60, ~CFont 0x00405190), the destructor's trailing ~CFont call (funclet 0x0040a64d: the
// out-of-line ~CFont copy 0x00405190, indexed with the app group: it is plain CFont's).
#include <windows.h>
#include "weightfont.h"

// RE_CLASS(CWeightFont)
// RE_HOOK(CWeightFont, 0x0040a520)
// RE_HOOK(~CWeightFont, 0x0040a5f0)
// RE_HOOK(Create, 0x0040a660)

// Constructor: fills the table of five font weights (300 light .. 700 bold).
// 0x0040a520
CWeightFont::CWeightFont()
{
    m_weights[0] = FW_LIGHT;
    m_weights[1] = FW_NORMAL;
    m_weights[2] = FW_MEDIUM;
    m_weights[3] = FW_SEMIBOLD;
    m_weights[4] = FW_BOLD;
}

// Destructor: deletes the Windows font if one was created.
// 0x0040a5f0
CWeightFont::~CWeightFont()
{
    if (GetSafeHandle() != NULL)
        DeleteObject();
}

// Creates the font: height in pixels, width half the height, weight from the table, style bits 2 / 4 /
// 8 = italic / underline / strike-out, TrueType preferred.
// 0x0040a660
BOOL CWeightFont::Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face)
{
    // weight is not range-checked (a value above 4 reads past the table; the only caller passes 4). The
    // extra 4 in the pitch-and-family byte has no meaning for CreateFont (4 means "TrueType" only in a
    // TEXTMETRIC); Windows ignores it.
    return Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], (BYTE)(style & 2), (BYTE)(style & 4), (BYTE)(style & 8), ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, (BYTE)(pitch | family | 4), face));
}
