// ---- Overview (plain English) ----
// A Bubble is a speech bubble: a small simple object showing up to 24 characters of text. It is placed beside
// the creature (or the hand) that speaks, on the side facing the middle of the screen, follows the speaker
// every tick, and deletes itself after m_timer ticks (0 = stays until replaced). Style 2 bubbles sit in the
// middle of the view instead. The text is drawn straight into the bubble's own private copy of its picture.
//
// Creatures.exe (Creatures 1) speech bubble (reconstruction). Class declaration: src/simpleobject.h.
// Expanded from IMPLEMENT_SERIAL(Bubble, SimpleObject, 1) (MFC 4.0, _AFXDLL); its operator>>(CArchive&, Bubble*&)
// 0x0040ac00 is the macro's (written out below).
// Compiler-generated, not reconstructed as source: 0x0040ea40 scalar deleting destructor, 0x0040abd0 / 0x0040abe0 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets (0x0040ea2c, 0x0040eb20, 0x0040eb77).
#include <windows.h>
#include <mbstring.h>
#include "simpleobject.h"
#include "entity.h"
#include "gallery.h"
#include "display.h"

// RE_CLASS(Bubble)
// RE_HOOK(CreateObject, 0x0040ab50)
// RE_HOOK(GetRuntimeClass, 0x0040abf0)
// RE_HOOK(Serialize, 0x0040b590)
// RE_HOOK(Init, 0x0040e9c0)
// RE_HOOK(Bubble, 0x0040e9d0)
// RE_HOOK(Bubble, 0x0040ea60)
// RE_HOOK(~Bubble, 0x0040eb30)
// RE_HOOK(Kill, 0x0040eb80)
// RE_HOOK(ChangeText, 0x0040ec00)
// RE_HOOK(UpdateSound, 0x0040ed70)
// RE_HOOK(ForgetReferences, 0x0040ee30)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall Bubble_GetBaseClass()  // 0x0040abc0
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass Bubble::classBubble = {
    "Bubble", sizeof(Bubble), 1, &Bubble::CreateObject, &Bubble_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Bubble(RUNTIME_CLASS(Bubble));

// Factory used by MFC when loading a Bubble from a save file.
// 0x0040ab50
CObject* __stdcall Bubble::CreateObject()
{
    return new Bubble;
}

// Returns the MFC run-time type information for Bubble.
// 0x0040abf0
CRuntimeClass* Bubble::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classBubble;
}

// Reads a Bubble pointer from a save file.
// 0x0040ac00 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, Bubble*& pOb)
{
    pOb = (Bubble*)ar.ReadObject(RUNTIME_CLASS(Bubble));
    return ar;
}

// Saves / loads a bubble: the SimpleObject part, then the timer (1), the speaker (object ref) and the 25
// bytes of text.
// 0x0040b590
void Bubble::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (ar.IsStoring())
    {
        BYTE timer = m_timer;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *ar.m_lpBufCur++ = timer;
        ar.WriteObject(m_owner);
        int i = 0;
        do
        {
            char c = m_text[i];
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            i++;
            *ar.m_lpBufCur++ = c;
        } while (i < 0x19);
        return;
    }
    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_timer = *ar.m_lpBufCur++;
    ar >> m_owner;
    int i = 0;
    int next;
    do
    {
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        next = i + 1;
        m_text[i] = *ar.m_lpBufCur++;
        i = next;
    } while (next < 0x19);
}

// Default members: no speaker, no timer, drawn on the left.
// 0x0040e9c0
void Bubble::Init()
{
    m_owner = NULL;
    m_timer = 0;
    m_onRight = 0;
}

// Creates an empty bubble (used when loading a save file).
// 0x0040e9d0
Bubble::Bubble()
{
    Init();
}

// Creates a bubble for a speaker: picture from the system sprite file "syst" (images 9 / 10 for the left /
// right versions, + 2 per style for styles other than 2), with its own private copy (locked) so text can be
// drawn on it; placed off-world (-99, -99) on plane 9000 (in front of almost everything), attribute 0x10, and
// classifier 2 1 2. It is then moved next to the speaker and given its text.
// 0x0040ea60
Bubble::Bubble(Object* owner, int timer, char* text, int style, BOOL onRight)
    : SimpleObject(0x74737973, style == 2 ? onRight + 9 : onRight + 9 + style * 2, 1, TRUE, -99, -99, 9000, 0x10, 0x02010200,
                   0xff, 0xff, 0xff, 0)
{
    Init();
    m_onRight = (BYTE)onRight;
    m_owner = owner;
    m_style = (BYTE)style;
    m_timer = (BYTE)timer;
    UpdateSound();
    ChangeText(text);
}

// Nothing extra to free.
// 0x0040eb30
Bubble::~Bubble()
{
}

// Removes the bubble at once: unlike other objects it is deleted immediately (not moved to g_deadObjects),
// then the place where it was is repainted.
// REVIEW-BUG R-GC-56: deleting directly skips the usual "is anything still referring to it" wait. A script
// whose TARG is the bubble, or the hand's m_bubble pointer, can be left pointing at freed memory. It also
// happens in the middle of the per-tick pass over g_objects, so the object after it is skipped that tick.
// 0x0040eb80
void Bubble::Kill()
{
    RECT rect;
    m_entity->GetRect(&rect);
    delete this;
    g_view->m_worldWnd->RedrawRect(rect.left, rect.top, rect.right, rect.bottom);
}

// Replaces the bubble's text (cut to 24 characters, multi-byte safe) and redraws it: clears the text area of
// the picture and draws the text centred in it.
// 0x0040ec00
void Bubble::ChangeText(char* text)
{
    char cVar1;
    unsigned int uVar4;
    unsigned int uVar5;
    char* pcVar6;
    char* pcVar7;

    // Inline strlen (repne scasb); ~uVar4 - 1 is the length of text.
    uVar4 = 0xffffffff;
    pcVar6 = text;
    do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        cVar1 = *pcVar6;
        pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    if (~uVar4 - 1 < 0x18) {
        uVar4 = 0xffffffff;
        pcVar6 = text;
        do {
            pcVar7 = pcVar6;
            if (uVar4 == 0) break;
            uVar4 = uVar4 - 1;
            pcVar7 = pcVar6 + 1;
            cVar1 = *pcVar6;
            pcVar6 = pcVar7;
        } while (cVar1 != '\0');
        uVar4 = ~uVar4;
        pcVar6 = pcVar7 - uVar4;
        pcVar7 = m_text;
        for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(unsigned int*)pcVar7 = *(unsigned int*)pcVar6;
            pcVar6 = pcVar6 + 4;
            pcVar7 = pcVar7 + 4;
        }
        for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *pcVar7 = *pcVar6;
            pcVar6 = pcVar6 + 1;
            pcVar7 = pcVar7 + 1;
        }
    } else {
        // 24 characters or more: copy at most 24 bytes without splitting a double-byte (e.g. Japanese) character.
        _mbsnbcpy((unsigned char*)m_text, (unsigned char*)text, 0x18);
        m_text[0x18] = '\0';
    }
    // REVIEW-QUIRK R-GC-57: the centring uses the width of the whole original text, not the cut version, so a
    // long text is drawn too far to the left (its start can fall outside the bubble's text area).
    unsigned short width = (unsigned short)CImage::TextWidth((const unsigned char*)text);
    CImage* image = &m_entity->m_gallery->m_images[m_entity->m_pose];
    // Clear the text area, from (6, 3) to (150, 15), with colour 0xf2 (the bubble's background).
    image->Fill(6, 3, 0x96, 0xf, 0xf2);
    image = &m_entity->m_gallery->m_images[m_entity->m_pose];
    image->DrawString((0x90 - (int)width) / 2 + 6, 3, m_text, 0xf2, 0xb, 0xc2);
    RECT rect;
    m_entity->GetRect(&rect);
    g_view->m_worldWnd->RedrawRect(rect.left, rect.top, rect.right, rect.bottom);
}

// Called every tick: keeps the bubble next to its speaker (160 pixels to its left, or just right of it, and
// 25 pixels above its top) or in the middle of the view for style 2, then counts the timer down and removes
// the bubble when it runs out.
// 0x0040ed70
void Bubble::UpdateSound()
{
    int x;
    int y;

    Object::UpdateSound();

    if (m_style == 2) {
        RECT* view = &g_view->m_worldWnd->m_viewRect;
        x = (view->left + view->right) / 2;
        y = (view->top + view->bottom) / 2;
        if (GetX() == x && GetY() == y)
            goto timer;
    } else {
        if (m_owner == NULL)
            goto timer;
        if (m_onRight == 0) {
            x = m_owner->GetX() - 0xa0;
        } else {
            int a = m_owner->GetX();
            int b = m_owner->GetWidth();
            x = a + b;
        }
        y = m_owner->GetY() - 0x19;
        if (GetX() == x && GetY() == y)
            goto timer;
    }
    MoveToAndRedraw(x, y);

timer:
    if (m_timer != 0 && --m_timer == 0) {
        Kill();
    }
}

// The speaker is being deleted: the bubble stays where it is from now on.
// 0x0040ee30
// (Unlike other overrides it does not call the base version, which would also clear the carrier / OBJP.)
void Bubble::ForgetReferences(Object* object)
{
    if (m_owner == object) {
        m_owner = NULL;
    }
}
