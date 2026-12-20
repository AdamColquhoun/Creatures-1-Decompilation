// ---- Overview (plain English) ----
// A font created from a height and a weight number. Only the score page uses it (and then never uses
// the result, see R-SCO-01).
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) font with a weight table CWeightFont (reconstruction; tick 9 scaffold: every hooked
// member starts as the placeholder body, the reference bodies are in refs/dibstatic/weightfont_ref.cpp). Class declaration: src/weightfont.h. No runtime class (vtable slot 0 is
// CFont::GetRuntimeClass). Compiler-generated, not reconstructed as source: 0x00405950 the scalar deleting destructor, the inline
// CObject / CGdiObject / CFont constructors at the start of the constructor and its EH funclets 0x0040592b / 0x00405933 / 0x00405945
// (~CObject 0x00401300, ~CGdiObject 0x004013d0, ~CFont 0x00404f50), the destructor's trailing ~CFont call (funclet 0x004059cd: the
// out-of-line ~CFont copy 0x00404f50, indexed with the app group: it is plain CFont's).
#include <windows.h>
#include "weightfont.h"

// RE_CLASS(CWeightFont)
// RE_HOOK(CWeightFont, 0x004058a0)
// RE_HOOK(~CWeightFont, 0x00405970)
// RE_HOOK(Create, 0x004059e0)

// Constructor: the five weights Create can pick from, light to bold.
// 0x004058a0
CWeightFont::CWeightFont()
{
    m_weights[0] = FW_LIGHT;
    m_weights[1] = FW_NORMAL;
    m_weights[2] = FW_MEDIUM;
    m_weights[3] = FW_SEMIBOLD;
    m_weights[4] = FW_BOLD;
}

// Destructor: frees the Windows font, if one was created.
// 0x00405970
CWeightFont::~CWeightFont()
{
    // Compiler-generated around this body (not source statements):
    //   - CWeightFont_vftable (0x0040a9e8) stored at this+0 first
    //   - SEH frame: FS:[0] chain, handler 0x004059c3, state 0 during the body, -1 afterwards, FS:[0] restored at exit
    //   - ~CFont (_dtor_CFont, 0x004059cd) after the body
    // GetSafeHandle() is inline: this == NULL ? NULL : m_hObject (m_hObject at +4),
    // which gives the this != NULL / m_hObject != 0 guard branches.
    if (GetSafeHandle() != NULL)
        DeleteObject();  // Ordinal_2115, CGdiObject::DeleteObject, this only
}

// Creates the Windows font: the given height, half as wide, weight m_weights[weight], italic /
// underline / strike-out from style bits 2 / 4 / 8, TrueType preferred, the given face (NULL: any).
// The extra 4 in the pitch-and-family byte has no defined meaning there.
// REVIEW-QUIRK R-SCO-22: weight is not range-checked; a value above 4 reads past the table. The only
// caller passes 4.
// 0x004059e0
BOOL CWeightFont::Create(int height, BYTE weight, BYTE style, BYTE pitch, BYTE family, LPCSTR face)
{
    return Attach(::CreateFont(height, height >> 1, 0, 0, m_weights[weight], (BYTE)(style & 2), (BYTE)(style & 4), (BYTE)(style & 8), ANSI_CHARSET, OUT_TT_PRECIS, CLIP_TT_ALWAYS, PROOF_QUALITY, (BYTE)((family | pitch) | 4), face));
}
