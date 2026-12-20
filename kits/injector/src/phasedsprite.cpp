// ---- Overview (plain English) ----
// CPhasedSprite: an animation made of several CSprite frames that share one block of pixels. Copied
// from the Score Kit along with the other picture classes; the Injector never animates anything, so
// only the constructor / destructor and the MFC plumbing survived in the program.
// Injector.exe (Creatures 1 applet "Object Injector") animated sprite (reconstruction; queue 9 scaffold, the reference bodies are refs/sprite/phasedsprite_ref.cpp). Class declaration: src/phasedsprite.h.
// Expanded from IMPLEMENT_SERIAL(CPhasedSprite, CObject, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CPhasedSprite*&) is
// not in the program: nothing referenced it). Compiler-generated, not reconstructed as source: 0x00406580 _GetBaseClass (the static
// function below), 0x00406590 / 0x004065a0 the AFX_CLASSINIT initializer (static object 0x0040e7b0), 0x00406650 the scalar deleting
// destructor, the EH funclets 0x00406572 (CreateObject: CObject::operator delete 0x00401360), 0x0040662d / 0x00406642 (constructor:
// ~CObArray / ~CObject 0x00401340), 0x00406717 / 0x0040672c (destructor: ~CObArray / ~CObject). SerializeFrames / Draw (Score Kit's, with the
// funclet of SerializeFrames) are absent from Injector.exe (/OPT:REF).
#include <windows.h>
#include "phasedsprite.h"
#include "sprite.h"

// RE_CLASS(CPhasedSprite)
// RE_HOOK(CreateObject, 0x00406510)
// RE_HOOK(GetRuntimeClass, 0x004065b0)
// RE_HOOK(CPhasedSprite, 0x004065c0)
// RE_HOOK(~CPhasedSprite, 0x00406670)

// MFC plumbing (IMPLEMENT_SERIAL): base class and run-time class record, schema 0.
static CRuntimeClass* __stdcall CPhasedSprite_GetBaseClass()  // 0x00406580
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass CPhasedSprite::classCPhasedSprite = {"CPhasedSprite", sizeof(CPhasedSprite), 0, &CPhasedSprite::CreateObject,
                                                         &CPhasedSprite_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhasedSprite(RUNTIME_CLASS(CPhasedSprite));  // 0x0040e7b0

// Factory function used by MFC's run-time class system (the only reason the class is still here).
// 0x00406510
CObject* __stdcall CPhasedSprite::CreateObject()
{
    return new CPhasedSprite;
}

// MFC run-time type information: says "I am a CPhasedSprite".
// 0x004065b0
CRuntimeClass* CPhasedSprite::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhasedSprite::classCPhasedSprite;
}

// Constructor: no frames, owns no pixels yet, next frame 0.
// 0x004065c0
CPhasedSprite::CPhasedSprite()
{
    m_bMyBits = TRUE;
    m_phase = 0;
    m_pBits = NULL;
}

// Destructor: deletes every frame, then the shared pixel block if this object owns it.
// 0x00406670
CPhasedSprite::~CPhasedSprite()
{
    if (0 < m_frames.GetSize()) {
        int i = 0;
        do {
            CSprite* pFrame = (CSprite*)m_frames[i];
            i++;
            if (pFrame != NULL) {
                delete pFrame;
            }
        } while (i < m_frames.GetSize());
    }
    m_frames.SetSize(0, -1);
    if (m_bMyBits != 0) {
        if (m_pBits != NULL) {
            delete m_pBits;
            m_pBits = NULL;
        }
    }
}

