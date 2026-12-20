// ---- Overview (plain English) ----
// CompoundObject is a machine-like object made of several sprites ("parts") that move together, e.g. a
// vending machine, the incubator or the teleporter. Part 0 is the main body; the others sit at fixed offsets
// from it. It has up to 6 "hotspots" (clickable rectangles, such as buttons) and a table saying which
// hotspot performs which function, separately for creatures (functions 0-2) and for the hand (3-5).
// Vehicles and lifts are built on top of it.
//
// Creatures.exe (Creatures 1) compound object (reconstruction). Class declaration: src/compoundobject.h.
// Expanded from IMPLEMENT_SERIAL(CompoundObject, Object, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040efa0 scalar deleting destructor, 0x0040aca0 / 0x0040acb0 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets (0x0040f04d, 0x0040f0cf, 0x0040f17a), MFC's
// out-of-line CRect::CRect() 0x0040ef90 (the binary's hotspots are CRects; RECT has the same layout).
#include <windows.h>
#include "compoundobject.h"
#include "entity.h"
#include "gallery.h"
#include "display.h"

// RE_CLASS(CompoundObject)
// RE_HOOK(CreateObject, 0x0040ac20)
// RE_HOOK(GetRuntimeClass, 0x0040acc0)
// RE_HOOK(Serialize, 0x0040b670)
// RE_HOOK(Init, 0x0040ee50)
// RE_HOOK(CompoundObject, 0x0040eea0)
// RE_HOOK(Update, 0x0040ef20)
// RE_HOOK(GetX, 0x0040ef30)
// RE_HOOK(GetY, 0x0040ef40)
// RE_HOOK(GetWidth, 0x0040ef50)
// RE_HOOK(GetHeight, 0x0040ef70)
// RE_HOOK(CompoundObject, 0x0040efc0)
// RE_HOOK(~CompoundObject, 0x0040f060)
// RE_HOOK(AddPart, 0x0040f0e0)
// RE_HOOK(MoveBy, 0x0040f190)
// RE_HOOK(MoveTo, 0x0040f1e0)
// RE_HOOK(MoveByAndRedraw, 0x0040f230)
// RE_HOOK(MoveToAndRedraw, 0x0040f2f0)
// RE_HOOK(Redraw, 0x0040f3d0)
// RE_HOOK(HandleActivate1, 0x0040f440)
// RE_HOOK(HandleActivate2, 0x0040f4e0)
// RE_HOOK(HandleDeactivate, 0x0040f580)
// RE_HOOK(HandleHit, 0x0040f620)
// RE_HOOK(UpdateSound, 0x0040f650)
// RE_HOOK(GetRect, 0x0040f6b0)
// RE_HOOK(GetPlane, 0x0040f6c0)
// RE_HOOK(GetActivePose, 0x0040f6d0)
// RE_HOOK(GetCenter, 0x0040f760)
// RE_HOOK(SetAnimation, 0x0040f830)
// RE_HOOK(IsAnimationDone, 0x0040f850)
// RE_HOOK(SetPose, 0x0040f870)
// RE_HOOK(GetPose, 0x0040f890)
// RE_HOOK(TouchAnimation, 0x0040f8b0)
// RE_HOOK(SetBasePose, 0x0040f8d0)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall CompoundObject_GetBaseClass()  // 0x0040ac90
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass CompoundObject::classCompoundObject = {
    "CompoundObject", sizeof(CompoundObject), 1, &CompoundObject::CreateObject, &CompoundObject_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CompoundObject(RUNTIME_CLASS(CompoundObject));

// Factory used by MFC when loading a CompoundObject from a save file.
// 0x0040ac20
CObject* __stdcall CompoundObject::CreateObject()
{
    return new CompoundObject;
}

// Returns the MFC run-time type information for CompoundObject.
// 0x0040acc0
CRuntimeClass* CompoundObject::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCompoundObject;
}

// Saves / loads a compound object: the Object part, the part count (4), then for each part its sprite (object
// ref) and its dx, dy offset (4 + 4), the 6 hotspot rectangles (16 bytes each) and the 6 hotspot functions (4 each).
// 0x0040b670
void CompoundObject::Serialize(CArchive& ar)
{
    Object::Serialize(ar);

    if (ar.IsStoring())
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = (DWORD)m_partCount;
        ar.m_lpBufCur += 4;

        if (m_partCount > 0)
        {
            int i = 0;
            do
            {
                ar << m_parts[i].entity;

                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.Flush();
                *(DWORD*)ar.m_lpBufCur = (DWORD)m_parts[i].dx;
                ar.m_lpBufCur += 4;

                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.Flush();
                *(DWORD*)ar.m_lpBufCur = (DWORD)m_parts[i].dy;
                ar.m_lpBufCur += 4;

                i++;
            } while (i < m_partCount);
        }

        int h = 0;
        do
        {
            ar.Write(&m_hotspots[h], 16);
            h++;
        } while (h < 6);

        int f = 0;
        do
        {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.Flush();
            *(DWORD*)ar.m_lpBufCur = (DWORD)m_hotspotFunctions[f];
            ar.m_lpBufCur += 4;
            f++;
        } while (f < 6);
        return;
    }

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_partCount = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    // REVIEW-BUG R-GC-43: the part count read from the file is trusted; a count above 10 (a damaged or hand-made
    // file) writes past the m_parts array.
    if (m_partCount > 0)
    {
        int i = 0;
        do
        {
            ar >> m_parts[i].entity;

            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            m_parts[i].dx = *(int*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;

            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            m_parts[i].dy = *(int*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;

            i++;
        } while (i < m_partCount);
    }

    int h = 0;
    do
    {
        ar.Read(&m_hotspots[h], 16);
        h++;
    } while (h < 6);

    int f = 0;
    do
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_hotspotFunctions[f] = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        f++;
    } while (f < 6);
}

// Default members: classifier family 3, no parts, every hotspot and function unused.
// 0x0040ee50
void CompoundObject::Init()
{
    m_classifier = 0x03000000;
    int i = 0;
    do {
        m_parts[i].entity = NULL;
        i++;
    } while (i < 10);
    m_partCount = 0;
    int j = 0;
    do {
        m_hotspots[j].left = -1;
        j++;
    } while (j < 6);
    for (int k = 0; k < 6; k++)
        m_hotspotFunctions[k] = -1;
}

// Creates an empty compound object (used when loading a save file).
// 0x0040eea0
CompoundObject::CompoundObject()
{
    Init();
}

// Nothing to do each tick here: the per-tick work is in UpdateSound.
// 0x0040ef20
void CompoundObject::Update()
{
}

// Position and size are those of part 0 (the main body) and its current image.
// 0x0040ef30
int CompoundObject::GetX()
{
    return m_parts[0].entity->m_x;
}

// 0x0040ef40
int CompoundObject::GetY()
{
    return m_parts[0].entity->m_y;
}

// 0x0040ef50
int CompoundObject::GetWidth()
{
    return m_parts[0].entity->m_gallery->m_images[m_parts[0].entity->m_pose].m_width;
}

// 0x0040ef70
int CompoundObject::GetHeight()
{
    Entity* entity = m_parts[0].entity;
    return entity->m_gallery->m_images[entity->m_pose].m_height;
}

// Creates a compound object using sprite file fileId; its parts are added afterwards (CAOS NEW: PART).
// 0x0040efc0
CompoundObject::CompoundObject(int fileId, int index, int count, BOOL locked)
    : Object(fileId, index, count, locked)
{
    Init();
}

// Deletes every part's sprite.
// 0x0040f060
CompoundObject::~CompoundObject()
{
    for (int i = 0; i < 10; i++) {
        if (m_parts[i].entity != NULL) {
            delete m_parts[i].entity;
        }
        m_parts[i].entity = NULL;
    }
}

// Adds (or replaces) part number index: a new sprite at offset dx, dy from part 0, showing image pose, drawn
// on the given plane. Its real position is set by the next MoveTo.
// 0x0040f0e0
void CompoundObject::AddPart(int index, int dx, int dy, BYTE pose, int plane)
{
    // REVIEW-BUG R-GC-44: index is not range-checked (there are 10 slots), and adding a part over an existing one
    // overwrites its sprite pointer without deleting it (a leak, and the old sprite stays on screen).
    m_parts[index].dx = dx;
    m_parts[index].dy = dy;
    m_parts[index].entity = new Entity(plane, 0, 0, m_gallery, pose);
    if (m_partCount < index + 1) {
        m_partCount = index + 1;
    }
}

// Moves every part by dx, dy (no redraw).
// 0x0040f190
void CompoundObject::MoveBy(int dx, int dy)
{
    int i = 0;
    if (0 < m_partCount) {
        CompoundPart* part = m_parts;
        do {
            Entity* entity = part->entity;
            if (entity != NULL) {
                entity->SetPosition(entity->m_x + dx, entity->m_y + dy);
            }
            part = part + 1;
            i = i + 1;
        } while (i < m_partCount);
    }
}

// Puts part 0 at x, y and every other part at its offset from there (no redraw).
// 0x0040f1e0
void CompoundObject::MoveTo(int x, int y)
{
    int i = 0;
    if (0 < m_partCount) {
        CompoundPart* part = m_parts;
        do {
            if (part->entity != NULL) {
                part->entity->SetPosition(part->dx + x, part->dy + y);
            }
            part++;
            i++;
        } while (i < m_partCount);
    }
}

// Moves the object and repaints the area of part 0 before and after (enlarged a little by ExpandRedrawRect).
// REVIEW-QUIRK R-GC-45: only part 0's rectangle is repainted, here and in MoveToAndRedraw; parts that stick
// out beyond part 0 (beyond what ExpandRedrawRect adds) can leave trails on screen until something else
// repaints there.
// 0x0040f230
void CompoundObject::MoveByAndRedraw(int dx, int dy)
{
    RECT before;
    RECT after;
    RECT rect;

    m_parts[0].entity->GetRect(&before);
    MoveBy(dx, dy);
    m_parts[0].entity->GetRect(&after);
    rect = *UnionWorldRect(&rect, &after, &before);
    ExpandRedrawRect(&rect);
    g_view->m_worldWnd->RedrawRect(rect.left, rect.top, rect.right, rect.bottom);
}

// Moves the object to x, y and repaints part 0's old and new areas.
// 0x0040f2f0
void CompoundObject::MoveToAndRedraw(int x, int y)
{
    RECT before;
    RECT after;

    m_parts[0].entity->GetRect(&before);
    MoveTo(x, y);
    m_parts[0].entity->GetRect(&after);
    ExpandRedrawRect(&before);
    g_view->m_worldWnd->RedrawRect(before.left, before.top, before.right, before.bottom);
    ExpandRedrawRect(&after);
    g_view->m_worldWnd->RedrawRect(after.left, after.top, after.right, after.bottom);
}

// Repaints part 0's area.
// 0x0040f3d0
void CompoundObject::Redraw()
{
    RECT rect;
    m_parts[0].entity->GetRect(&rect);
    g_view->m_worldWnd->RedrawRect(rect.left, rect.top, rect.right, rect.bottom);
}

// Activate 1 message. Already in state 1: a creature just gets a neutral stimulus. Otherwise a creature may only
// do it if creature function 0 has a hotspot; the object goes to state 1 and runs event script 1, and if there
// is no such script the state is restored and the creature is told nothing happened.
// 0x0040f440
void CompoundObject::HandleActivate1(Message* message)
{
    BYTE state = m_value22;
    if (state == 1) {
        if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
            StimulateCreature(this, message->m_from, 0);
            return;
        }
    } else {
        if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 &&
            m_hotspotFunctions[0] == -1) {
            StimulateCreature(this, message->m_from, 0);
            return;
        }
        m_value22 = 1;
        if (FireScript(1, message->m_from, FALSE) == 0) {
            m_value22 = state;
            StimulateCreature(this, message->m_from, 0);
        }
    }
}

// Activate 2 message: the same with state 2, creature function 1 and event script 2.
// 0x0040f4e0
void CompoundObject::HandleActivate2(Message* message)
{
    BYTE state = m_value22;
    if (state == 2) {
        if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
            StimulateCreature(this, message->m_from, 0);
            return;
        }
    } else {
        if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 &&
            m_hotspotFunctions[1] == -1) {
            StimulateCreature(this, message->m_from, 0);
            return;
        }
        m_value22 = 2;
        if (!FireScript(2, message->m_from, FALSE)) {
            m_value22 = state;
            StimulateCreature(this, message->m_from, 0);
        }
    }
}

// Deactivate message: the same with state 0, creature function 2 and event script 0.
// 0x0040f580
void CompoundObject::HandleDeactivate(Message* message)
{
    BYTE state = m_value22;
    if (state == 0) {
        if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
            StimulateCreature(this, message->m_from, 0);
            return;
        }
    } else {
        if ((message->m_from->m_classifier & 0xff000000) == 0x04000000 && m_hotspotFunctions[2] == -1) {
            StimulateCreature(this, message->m_from, 0);
            return;
        }
        m_value22 = 0;
        if (FireScript(0, message->m_from, FALSE) == 0) {
            m_value22 = state;
            StimulateCreature(this, message->m_from, 0);
        }
    }
}

// Hit message: a creature that hits the object gets a neutral stimulus; nothing else happens.
// 0x0040f620
void CompoundObject::HandleHit(Message* message)
{
    if ((message->m_from->m_classifier & 0xff000000) == 0x04000000) {
        StimulateCreature(this, message->m_from, 0);
    }
}

// Called every tick: updates the sound, runs the timer script (event 9) when its countdown runs out, and
// animates every part.
// 0x0040f650
void CompoundObject::UpdateSound()
{
    Object::UpdateSound();
    if (m_value3f > 0 && --m_value43 < 1) {
        FireScript(9, this, FALSE);
        m_value43 = m_value3f;
    }
    int i = 0;
    if (0 < m_partCount) {
        CompoundPart* part = m_parts;
        do {
            if (part->entity != NULL) {
                part->entity->AnimateAndRedraw();
            }
            part++;
            i++;
        } while (i < m_partCount);
    }
}

// The rectangle and plane of part 0 are used for the whole object.
// 0x0040f6b0
void CompoundObject::GetRect(RECT* rect)
{
    m_parts[0].entity->GetRect(rect);
}

// 0x0040f6c0
int CompoundObject::GetPlane()
{
    return m_parts[0].entity->m_plane;
}

// Given a click position in the world, returns the message the hand's click sends: 0 activate 1, 1 activate 2,
// 2 deactivate, depending on which hand-function hotspot (functions 3-5) contains the point; -1 if none.
// 0x0040f6d0
int CompoundObject::GetActivePose(int x, int y)
{
    // Make the point relative to part 0 (wrapping around the world's width).
    x = x - m_parts[0].entity->m_x;
    WrapX(&x);
    y = y - m_parts[0].entity->m_y;
    for (int i = 3; i < 6; i++) {
        if (m_hotspotFunctions[i] != -1) {
            POINT pt;
            pt.x = x;
            pt.y = y;
            if (PtInWorldRect(&m_hotspots[m_hotspotFunctions[i]], &pt)) {
                return i - 3;
            }
        }
    }
    return -1;
}

// The point a creature aims for when using the object: the middle of the hotspot of the given function, or of
// part 0's picture if that function has no hotspot.
// 0x0040f760
void CompoundObject::GetCenter(int* x, int* y, int function)
{
    RECT rect;
    // The index is not range-checked: only 0-5 are valid functions.
    int hotspot = m_hotspotFunctions[function];
    if (hotspot == -1) {
        Entity* entity = m_parts[0].entity;
        rect.top = 0;
        rect.left = 0;
        CImage* image = &entity->m_gallery->m_images[entity->m_pose];
        rect.right = image->m_width;
        rect.bottom = image->m_height;
    } else {
        rect.left = m_hotspots[hotspot].left;
        rect.top = m_hotspots[hotspot].top;
        rect.bottom = m_hotspots[hotspot].bottom;
        rect.right = m_hotspots[hotspot].right;
    }
    *x = m_parts[0].entity->m_x + (rect.right - rect.left) / 2 + rect.left;
    WrapX(x);
    *y = m_parts[0].entity->m_y + (rect.bottom - rect.top) / 2 + rect.top;
}

// Animation and pose functions for one part (CAOS PART selects which).
// REVIEW-BUG R-GC-46: part is not checked: a PART number that was never added (or above 9) makes these
// call through a NULL or garbage sprite pointer, which crashes the script.
// 0x0040f830
char* CompoundObject::SetAnimation(char* text, int part)
{
    return m_parts[part].entity->SetAnimation(text);
}

// 0x0040f850
BOOL CompoundObject::IsAnimationDone(int part)
{
    return m_parts[part].entity->IsAnimationDone();
}

// 0x0040f870
BOOL CompoundObject::SetPose(BYTE pose, int part)
{
    m_parts[part].entity->SetPoseAndRedraw(pose);
    return TRUE;
}

// 0x0040f890
int CompoundObject::GetPose(int part)
{
    Entity* entity = m_parts[part].entity;
    return entity->m_pose - entity->m_basePose;
}

// 0x0040f8b0
char* CompoundObject::TouchAnimation(char* text, int part)
{
    return m_parts[part].entity->TouchAnimation(text);
}

// 0x0040f8d0
void CompoundObject::SetBasePose(BYTE pose, int part)
{
    m_parts[part].entity->SetBasePose(pose);
}
