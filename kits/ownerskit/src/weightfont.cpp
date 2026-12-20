// ---- Overview (plain English) ----
// The weight-table font's three functions: fill the table, delete the font, create the font.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") font with a weight table CWeightFont (reconstruction; queue 7, ticks 6-7 prep
// 2026-12-06). Class declaration: src/weightfont.h. Ported from applets/breederskit refs/dibstatic/weightfont_ref.cpp (read-only, its
// FINAL version; = Injector's / Score Kit's), every address re-keyed by archive/match/rekey_g6_7.py (checked:
// archive/logs/verify-ported-g6.log; the three members byte-identical to Breeder's Kit's modulo relocations / call targets).
// No runtime class (vtable 0x0040eeb0, slot 0 is CFont::GetRuntimeClass). Compiler-generated, not reconstructed as source: 0x00407470
// the scalar deleting destructor, the inline CObject / CGdiObject / CFont constructors at the start of the constructor (their
// vtables 0x0040e1c0 / 0x0040e728 / 0x0040eec8) and its EH funclets 0x0040744b / 0x00407453 / 0x00407465 (~CObject copy 0x00402320,
// ~CGdiObject copy 0x00404250, ~CFont copy 0x004075e0), the destructor's trailing ~CFont call (funclet 0x004074ed: the out-of-line
// ~CFont copy 0x004075e0 -> ~CGdiObject 0x00404250 (DeleteObject once more) -> ~CObject 0x00402320; indexed in queue 7's Library line
// with plain CFont's scalar deleting destructor 0x00407570: they are plain CFont's).
#include <windows.h>
#include "weightfont.h"

// RE_CLASS(CWeightFont)
// RE_HOOK(CWeightFont, 0x004073c0)
// RE_HOOK(~CWeightFont, 0x00407490)
// RE_HOOK(Create, 0x00407500)

// Fills the weight table: light, normal, medium, semi-bold, bold.
// 0x004073c0
CWeightFont::CWeightFont()
{
    m_weights[0] = 300;
    m_weights[1] = 400;
    m_weights[2] = 500;
    m_weights[3] = 600;
    m_weights[4] = 700;
}

// Deletes the Windows font object if one was created.
// 0x00407490
CWeightFont::~CWeightFont()
{
    if (GetSafeHandle() != NULL)
        DeleteObject();
}

// Creates the font: "height" pixels high and half that wide, weight m_weights[weight] (the index is
// not range-checked; callers pass 1 or 4), italic / underline / strike-out from style bits 1 / 2 / 3,
// TrueType preferred. Returns FALSE if Windows could not create it.
// 0x00407500
BOOL CWeightFont::Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face)
{
    return Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight],
                               (BYTE)(style & 2), (BYTE)(style & 4), (BYTE)(style & 8),
                               ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY,
                               // (The extra 4 OR-ed into pitch-and-family has no documented meaning
                               // for CreateFont; the kits always add it.)
                               (BYTE)(family | pitch) | 4, face));
}
