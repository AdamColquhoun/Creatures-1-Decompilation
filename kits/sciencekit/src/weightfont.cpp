// ---- Overview (plain English) ----
// The weight-table font (see weightfont.h).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") font with a weight table CWeightFont (reconstruction; queue 7 DIBStatic +
// CWeightFont, queue groups 7-8 prep 2026-12-13). Class declaration: src/weightfont.h. Generated with
// refs/dibstatic/weightfont_ref.cpp from one table by archive/match/port_g7_8.py: Health Kit's reference (applets/healthkit
// refs/dibstatic/weightfont_ref.cpp, read-only; there Owner's Kit's three members verbatim) cut to the three members this program has
// (Owner's Kit's set; no CreateBySize here), bodies verbatim, every address re-keyed (archive/match/rekey_g7_8.py); every member
// identical (masked) to this program's bytes and to Owner's Kit's (archive/logs/verify-ported-g7-8.log). No runtime class (vtable
// 0x004122b0, slot 0 is CFont::GetRuntimeClass). Compiler-generated, not reconstructed as source: 0x00401bf0 the scalar deleting
// destructor, the inline CObject / CGdiObject / CFont constructors at the start of the constructor (their vtables 0x004122c8 /
// 0x004122f8 / 0x004122e0) and its EH funclets 0x00401bcb / 0x00401bd3 / 0x00401be5 (~CObject copy 0x00401d10, ~CGdiObject copy
// 0x00401da0, ~CFont copy 0x00401e70), the destructor's trailing ~CFont call (funclet 0x00401c6d: the out-of-line ~CFont copy
// 0x00401e70 -> ~CGdiObject 0x00401da0 (DeleteObject once more) -> ~CObject 0x00401d10). The inline MFC copies at this file's end are
// library (queue 7's Library line): the CObject / CGdiObject / CFont scalar deleting destructors 0x00401cf0 / 0x00401d20 / 0x00401e00
// (slot 1 of the plain vtables 0x004122c8 / 0x004122f8 / 0x004122e0) and ~CObject / ~CGdiObject / ~CFont 0x00401d10 / 0x00401da0 /
// 0x00401e70 with their funclets 0x00401d8b / 0x00401df3 / 0x00401e5f / 0x00401eb7 (Health Kit has the CObject / CGdiObject copies in
// its CDIBPal file and the CFont copies in its app file; Owner's Kit the CFont copies here too).
#include <windows.h>
#include "weightfont.h"

// RE_CLASS(CWeightFont)
// RE_HOOK(CWeightFont, 0x00401b40)
// RE_HOOK(~CWeightFont, 0x00401c10)
// RE_HOOK(Create, 0x00401c80)

// Constructor: fills the table index -> Windows weight (300 light ... 700 bold).
// 0x00401b40
CWeightFont::CWeightFont()
{
    m_weights[0] = FW_LIGHT;
    m_weights[1] = FW_NORMAL;
    m_weights[2] = FW_MEDIUM;
    m_weights[3] = FW_SEMIBOLD;
    m_weights[4] = FW_BOLD;
}

// Destructor: deletes the Windows font if one was created.
// 0x00401c10
CWeightFont::~CWeightFont()
{
    // "this != NULL" is a compiler artefact (always true here).
    if (this != NULL && m_hObject != NULL)
        DeleteObject();
}

// Creates the font: height in pixels, width = half of it, boldness from the
// table (weight must be 0-4, not checked), style bits 2 / 4 / 8 = italic /
// underline / strike-out, and the given pitch, family and face name. The
// extra 4 in the pitch-and-family byte asks for a TrueType font.
// 0x00401c80
BOOL CWeightFont::Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face)
{
    return Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], (BYTE)(style & 2), (BYTE)(style & 4), (BYTE)(style & 8), ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, (BYTE)(pitch | family | 4), face));
}
