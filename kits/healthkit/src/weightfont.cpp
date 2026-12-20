// ---- Overview (plain English) ----
// The font helper (see weightfont.h).
//
// HealthKit.exe (Creatures 1 applet "Health Kit") font with a weight table CWeightFont (reconstruction; queue 10, queue group 10 prep
// 2026-12-12). Class declaration: src/weightfont.h. Generated with refs/dibstatic/weightfont_ref.cpp from one table by
// archive/match/gen_dibstatic_g10.py. Owner's Kit's three members (applets/ownerskit refs/dibstatic/weightfont_ref.cpp, read-only, its
// FINAL version) copied verbatim, identical (masked) to this program's bytes (archive/logs/verify-ported-g10.log). NEW (from the
// disassembly, same log section 3): CreateBySize 0x004082e0.
// No runtime class (vtable 0x00412b90, slot 0 is CFont::GetRuntimeClass). Compiler-generated, not reconstructed as source: 0x00408250
// the scalar deleting destructor, the inline CObject / CGdiObject / CFont constructors at the start of the constructor (their
// vtables 0x00412070 / 0x004120a0 / 0x004129b0) and its EH funclets 0x0040822b / 0x00408233 / 0x00408245 (~CObject copy 0x00401390,
// ~CGdiObject copy 0x00401460, ~CFont copy 0x00406d30), the destructor's trailing ~CFont call (funclet 0x004082cd: the out-of-line
// ~CFont copy 0x00406d30 -> ~CGdiObject 0x00401460 (DeleteObject once more) -> ~CObject 0x00401390; the plain-CFont copies 0x00406cc0 /
// 0x00406d30 are the app file's, queue 17's Library line).
#include <windows.h>
#include "weightfont.h"

// RE_CLASS(CWeightFont)
// RE_HOOK(CWeightFont, 0x004081a0)
// RE_HOOK(~CWeightFont, 0x00408270)
// RE_HOOK(CreateBySize, 0x004082e0)
// RE_HOOK(Create, 0x00408380)

// Constructor: fills the weight table (light, normal, medium, semi-bold, bold).
// 0x004081a0
CWeightFont::CWeightFont()
{
    m_weights[0] = 300;
    m_weights[1] = 400;
    m_weights[2] = 500;
    m_weights[3] = 600;
    m_weights[4] = 700;
}

// Destructor: deletes the Windows font if one was created.
// 0x00408270
CWeightFont::~CWeightFont()
{
    if (this != NULL && m_hObject != NULL)
        CGdiObject::DeleteObject();
}

// Creates one of three preset "MS Sans Serif" sizes (1: 24 px bold, 2: 16 px semi-bold, else 12 px
// normal). Dead code: nothing calls it.
// 0x004082e0
BOOL CWeightFont::CreateBySize(BYTE size)
{
    if (size == 1)
        return Attach(::CreateFont(24, 12, 0, 0, m_weights[4], 0, 0, 0, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, FF_SWISS | VARIABLE_PITCH | 4, "MS Sans Serif"));
    if (size == 2)
        return Attach(::CreateFont(16, 8, 0, 0, m_weights[3], 0, 0, 0, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, FF_SWISS | VARIABLE_PITCH | 4, "MS Sans Serif"));
    return Attach(::CreateFont(12, 6, 0, 0, m_weights[1], 0, 0, 0, ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, FF_SWISS | VARIABLE_PITCH | 4, "MS Sans Serif"));
}

// Creates a font of the given height (width half of it) with weight number 0..4 (not range-checked)
// and style bits 2 / 4 / 8 = italic / underline / strike-out.
// 0x00408380
BOOL CWeightFont::Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face)
{
    return Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], (BYTE)(style & 2), (BYTE)(style & 4), (BYTE)(style & 8), ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, (BYTE)(pitch | family | 4), face));
}
