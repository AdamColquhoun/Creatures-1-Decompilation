// ---- Overview (plain English) ----
// Font helper for the pages' text (see weightfont.h).
//
// Queue 7 batch (2026-12-05, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") font with a weight table CWeightFont (reconstruction; queue 7, tick 7). Class
// declaration: src/weightfont.h. No runtime class (vtable 0x004102b0, slot 0 is CFont::GetRuntimeClass). Compiler-generated, not
// reconstructed as source: 0x0040db40 the scalar deleting destructor, the inline CObject / CGdiObject / CFont constructors at the start
// of the constructor (vtables 0x0040f018 / 0x0040f730 / 0x0040f820) and its EH funclets 0x0040db1b / 0x0040db23 / 0x0040db35 (~CObject
// copy 0x00402230, ~CGdiObject copy 0x004052e0, ~CFont copy 0x00405aa0; Ghidra's labels on 0x0040db1b / 0x0040db35 are swapped), the destructor's
// trailing ~CFont call (funclet 0x0040dbbd: the out-of-line ~CFont copy 0x00405aa0 -> ~CGdiObject 0x004052e0 (DeleteObject once more)
// -> ~CObject 0x00402230; indexed with the app group, queue 12: it is plain CFont's).
#include <windows.h>
#include "weightfont.h"

// RE_CLASS(CWeightFont)
// RE_HOOK(CWeightFont, 0x0040da90)
// RE_HOOK(~CWeightFont, 0x0040db60)
// RE_HOOK(Create, 0x0040dbd0)

// Constructor: fills the weight table light (300), normal (400), medium (500), semibold (600), bold (700).
// 0x0040da90
CWeightFont::CWeightFont()
{
    m_weights[0] = 300;
    m_weights[1] = 400;
    m_weights[2] = 500;
    m_weights[3] = 600;
    m_weights[4] = 700;
}

// Destructor: frees the Windows font. ("this != NULL" can never be false here; the base class then
// tries to delete the already-freed handle a second time, which does nothing.)
// 0x0040db60
CWeightFont::~CWeightFont()
{
    if (this != NULL && m_hObject != NULL)
        CGdiObject::DeleteObject();
}

// Makes the font: width = half the height; the weight comes from the table; style bit 2 = italic,
// bit 4 = underline, bit 8 = strike-out. An extra 4 is OR'ed into the pitch-and-family byte.
// 0x0040dbd0
BOOL CWeightFont::Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face)
{
    // REVIEW-QUIRK R-BRK-16: "weight" is not range-checked; a value above 4 would read past the end of
    // m_weights (garbage weight). The callers only pass 1 and 4.
    return Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], (BYTE)(style & 2), (BYTE)(style & 4), (BYTE)(style & 8), ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, (BYTE)(pitch | family | 4), face));
}
