// ---- Overview (plain English) ----
// The PointerTool is the player's hand: the mouse pointer inside the world. It is a simple object (classifier
// 2 1 1) that follows the mouse, picks objects up, activates them, and speaks: what the player types appears
// in a bubble next to the hand, and on Return it is "said" to the creatures that can see the hand, which is how
// norns are taught words. It also runs the hand's click scripts (events 50-54), so a world can react to the
// hand clicking on things.
//
// Creatures.exe (Creatures 1) pointer tool, the hand (reconstruction). Class declaration: src/simpleobject.h.
// Expanded from IMPLEMENT_SERIAL(PointerTool, SimpleObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040e2a0 scalar deleting destructor, 0x0040aa50 / 0x0040aa60 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets.
#include <windows.h>
#include "simpleobject.h"
#include "entity.h"
#include "display.h"
#include "macro.h"
#include "scenery.h"
#include "creature.h"
#include "mapdata.h"

// RE_CLASS(PointerTool)
// RE_HOOK(CreateObject, 0x0040a9d0)
// RE_HOOK(GetRuntimeClass, 0x0040aa70)
// RE_HOOK(Serialize, 0x0040b3c0)
// RE_HOOK(PointerTool, 0x0040e1e0)
// RE_HOOK(PointerTool, 0x0040e2c0)
// RE_HOOK(~PointerTool, 0x0040e330)
// RE_HOOK(HandlePickup, 0x0040e3b0)
// RE_HOOK(HandleDrop, 0x0040e400)
// RE_HOOK(SetText, 0x0040e450)
// RE_HOOK(Say, 0x0040e570)
// RE_HOOK(SetTextNoHistory, 0x0040e5c0)
// RE_HOOK(FireClickScript, 0x0040e630)
// RE_HOOK(FindObjectAtHotspot, 0x0040e6b0)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall PointerTool_GetBaseClass()  // 0x0040aa40
{
    return RUNTIME_CLASS(SimpleObject);
}

const CRuntimeClass PointerTool::classPointerTool = {
    "PointerTool", sizeof(PointerTool), 1, &PointerTool::CreateObject, &PointerTool_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_PointerTool(RUNTIME_CLASS(PointerTool));

// Factory used by MFC when loading the hand from a save file.
// 0x0040a9d0
CObject* __stdcall PointerTool::CreateObject()
{
    return new PointerTool;
}

// Returns the MFC run-time type information for PointerTool.
// 0x0040aa70
CRuntimeClass* PointerTool::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classPointerTool;
}

// Saves / loads the hand: the SimpleObject part, its hotspot x, y (4 + 4), its typing bubble (object ref) and
// the 25 bytes of its last spoken text. After loading it takes the keyboard again.
// 0x0040b3c0
void PointerTool::Serialize(CArchive& ar)
{
    SimpleObject::Serialize(ar);
    if (ar.IsStoring())
    {
        int i;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_hotspotX;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_hotspotY;
        ar.m_lpBufCur += 4;

        ar.WriteObject(m_bubble);

        i = 0;
        do
        {
            BYTE c = (BYTE)m_text[i];
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            i++;
            *ar.m_lpBufCur = c;
            ar.m_lpBufCur += 1;
        } while (i < 0x19);
        return;
    }

    int i;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_hotspotX = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_hotspotY = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    operator>>(ar, m_bubble);

    i = 0;
    do
    {
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_text[i] = (char)*ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        i++;
    } while (i < 0x19);

    if (m_movementStatus == 1)
        AttachToPointer();
    SetKeyboardFocus(this, 0x18, 0x2f);
}

// Creates the hand for a new world at (160, 100), drawn in front of everything (plane 9999), holding nothing,
// with its hotspot (the pixel that counts as the pointer's tip) at (2, 2), and gives it the keyboard.
// 0x0040e1e0
PointerTool::PointerTool(int fileId, int index, int count)
    : SimpleObject(fileId, index, count, FALSE, 160, 100, 9999, 0, 0x02010100, 0xff, 0xff, 0xff, 0)
{
    AttachToPointer();
    m_hotspotX = 2;
    m_hotspotY = 2;
    SetKeyboardFocus(this, 0x18, 0x2f);
    m_bubble = NULL;
    g_pointerTool = this;
}

// Creates an empty hand (used when loading a save file); it becomes g_pointerTool.
// 0x0040e2c0
PointerTool::PointerTool()
{
    m_hotspotX = 2;
    m_hotspotY = 2;
    m_bubble = NULL;
    g_pointerTool = this;
}

// Deletes the hand's sprite and forgets the global pointer to it.
// 0x0040e330
PointerTool::~PointerTool()
{
    if (m_entity != NULL)
        delete m_entity;
    m_entity = NULL;
    g_pointerTool = NULL;
}

// For the hand the pick-up and drop messages are used the other way round: a pick-up message (4) from an
// object means "you have let go of me / I was taken from you", so the hand is empty again: it follows the mouse
// itself, runs the click script for event 54 (0x36) and becomes visible to creatures again (attribute 0x10
// cleared). A creature trying to pick up the hand just gets a neutral stimulus.
// 0x0040e3b0
void PointerTool::HandlePickup(Message* message)
{
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
        StimulateCreature(this, message->m_from, 0);
        return;
    }
    AttachToPointer();
    FireClickScript(message->m_from, 4);
    m_attributes = m_attributes & 0xef;
}

// Drop message (5), sent by an object the hand has just picked up: the hand is now holding something. The held
// object drives the movement (status 0 for the hand), the click script for event 53 (0x35) runs, the hand
// becomes invisible to creatures (attribute 0x10), and every creature stops paying attention to it.
// 0x0040e400
void PointerTool::HandleDrop(Message* message)
{
    int i = 0;
    m_movementStatus = 0;
    FireClickScript(message->m_from, 5);
    m_attributes |= 0x10;
    if (0 < g_creatures.GetSize()) {
        do {
            Creature* creature = (Creature*)g_creatures[i];
            i++;
            creature->ForgetObject(this);
        } while (i < g_creatures.GetSize());
    }
}

// The player pressed Return: the hand says the text. It is kept in m_text, shown in a short-lived bubble
// (10 ticks), announced to the creatures that can see the hand (message 6, "I said something"), and added to
// the top of the toolbar's history list (at most 10 entries, no duplicates).
// 0x0040e450
void PointerTool::SetText(char* text)
{
    char c;
    // Inline strcpy into m_text (25 bytes); the keyboard limits the hand's text to 24 characters.
    unsigned int count = 0xffffffff;
    char* src = text;
    char* next;
    do {
        next = src;
        if (count == 0)
            break;
        count = count - 1;
        next = src + 1;
        c = *src;
        src = next;
    } while (c != '\0');
    count = ~count;
    src = next - count;
    char* dst = m_text;
    for (unsigned int n = count >> 2; n != 0; n = n - 1) {
        *(DWORD*)dst = *(DWORD*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (count = count & 3; count != 0; count = count - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }
    // The typing bubble is replaced by a normal, timed bubble that is not tracked (so m_bubble becomes NULL).
    if (m_bubble != NULL)
        m_bubble->Kill();
    ShowBubble(text, 10, 0);
    m_bubble = NULL;
    PostMessageToCreatures(this, 6, 0, 0, 0);
    WPARAM index = SendMessageA(g_toolBar->m_comboBox.m_hWnd, CB_FINDSTRINGEXACT, 0, (LPARAM)text);
    if (index != CB_ERR)
        SendMessageA(g_toolBar->m_comboBox.m_hWnd, CB_DELETESTRING, index, 0);
    SendMessageA(g_toolBar->m_comboBox.m_hWnd, CB_INSERTSTRING, 0, (LPARAM)text);
    SendMessageA(g_toolBar->m_comboBox.m_hWnd, CB_SETCURSEL, 0, 0);
    LRESULT total = SendMessageA(g_toolBar->m_comboBox.m_hWnd, CB_GETCOUNT, 0, 0);
    if (10 < total) {
        total = SendMessageA(g_toolBar->m_comboBox.m_hWnd, CB_GETCOUNT, 0, 0);
        SendMessageA(g_toolBar->m_comboBox.m_hWnd, CB_DELETESTRING, total - 1, 0);
    }
}

// Shows the text being typed in a bubble next to the hand (created on the first key, style 1, no timer);
// the bubble is removed when the text becomes empty.
// 0x0040e570
void PointerTool::Say(char* text)
{
    if (m_bubble == NULL) {
        // REVIEW-QUIRK R-GC-65: when there is no bubble yet, it is created even for an empty text (e.g. the first key
        // pressed is not allowed), leaving an empty bubble on screen until the next key.
        m_bubble = ShowBubble(text, 0, 1);
        return;
    }
    m_bubble->ChangeText(text);
    if (*text == 0) {
        m_bubble->Kill();
        m_bubble = NULL;
    }
}

// Like SetText, but without adding the text to the toolbar's history list.
// 0x0040e5c0
void PointerTool::SetTextNoHistory(char* text)
{
    unsigned int remaining = 0xffffffff;
    char* scan = text;
    char* end;
    char c;
    do {
        end = scan;
        if (remaining == 0) {
            break;
        }
        remaining = remaining - 1;
        end = scan + 1;
        c = *scan;
        scan = end;
    } while (c != '\0');
    remaining = ~remaining;

    char* src = end - remaining;
    // REVIEW-BUG R-GC-66: unlike the keyboard path, nothing limits the length of text here; anything longer than
    // 24 characters (the toolbar's speak button, SFCDoc::On59394, passes up to 127) overflows m_text (25 bytes)
    // into the rest of the object.
    char* dst = m_text;
    for (unsigned int words = remaining >> 2; words != 0; words = words - 1) {
        *(unsigned int*)dst = *(unsigned int*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (remaining = remaining & 3; remaining != 0; remaining = remaining - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    if (m_bubble != NULL) {
        m_bubble->Kill();
    }
    ShowBubble(text, 10, 0);
    m_bubble = NULL;
    PostMessageToCreatures(this, 6, 0, 0, 0);
}

// Runs the hand's click script for an action: 0 activate 1 (event 50), 1 activate 2 (51), 2 deactivate (52),
// 5 hand now holding (53), 4 hand empty again (54). The clicked object's own version of the script (its
// classifier + event) is tried first; if it has none, the hand's generic one runs. Action 3 (hit) has none.
// 0x0040e630
void PointerTool::FireClickScript(Object* target, int action)
{
    int event;

    if (action == 0) {
        event = 0x32;
    } else if (action == 1) {
        event = 0x33;
    } else if (action == 2) {
        event = 0x34;
    } else if (action == 4) {
        event = 0x36;
    } else {
        if (action != 5) {
            return;
        }
        event = 0x35;
    }

    if (target == NULL || !Macro::Fire(this, this, target->m_classifier + event, FALSE)) {
        Macro::Fire(this, this, m_classifier + event, FALSE);
    }
}

// The object under the hand's hotspot, for choosing the edit object: the first one found in g_objects, else
// the first scenery piece.
// REVIEW-QUIRK R-GC-67: "first in the list" is not "front-most on screen" (FindObjectUnder picks by plane),
// and plain PtInRect ignores the world's horizontal wrap, so behind / overlapping objects may be chosen.
// 0x0040e6b0
Object* PointerTool::FindObjectAtHotspot()
{
    int x = m_hotspotX + m_entity->m_x;
    int y = m_hotspotY + m_entity->m_y;

    int i = 0;
    if (g_objects.GetSize() > 0) {
        do {
            Object* object = (Object*)g_objects[i];
            if (object != this) {
                RECT rect;
                object->GetRect(&rect);
                POINT pt;
                pt.y = y;
                pt.x = x;
                if (PtInRect(&rect, pt)) {
                    return object;
                }
            }
            i++;
        } while (i < g_objects.GetSize());
    }

    i = 0;
    if (g_sceneryList.GetSize() > 0) {
        do {
            Object* object = (Object*)g_sceneryList[i];
            RECT rect;
            object->GetRect(&rect);
            POINT pt;
            pt.y = y;
            pt.x = x;
            if (PtInRect(&rect, pt)) {
                return object;
            }
            i++;
        } while (i < g_sceneryList.GetSize());
    }

    return NULL;
}
