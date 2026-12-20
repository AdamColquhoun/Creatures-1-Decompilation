// ---- Overview (plain English) ----
// An Entity is the basic drawable thing in the world: one sprite taken from a gallery (an image file holding all
// the poses of an object or body part), placed at a world position on a drawing plane, with an optional animation
// string that steps through poses. Objects, creatures' body parts and limbs are all built on Entity. Every entity
// registers itself in the global list g_entityList so the renderer can find it. The world is 0x20a0 (8352) pixels
// wide and wraps around horizontally, which is why x positions are wrapped and some tests correct by 0x20a0.
// Creatures.exe (Creatures 1) entity (reconstruction). Class declaration: src/entity.h.
// Expanded from IMPLEMENT_SERIAL(Entity, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0042fac0 scalar deleting destructor, 0x0042f670 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x0042f642 / 0x0042fab3 / 0x0042fb6c / 0x0042fbe2.
// Library code: 0x0040bff0 out-of-line CArchive::operator<<(LONG), 0x00402960 out-of-line CArchive::operator>>(LONG&).
#include <windows.h>
#include "entity.h"
#include "gallery.h"
#include "display.h"

// RE_CLASS(Entity)
// RE_HOOK(CreateObject, 0x0042f5e0)
// RE_HOOK(GetRuntimeClass, 0x0042f680)
// RE_HOOK(Entity, 0x0042fa40)
// RE_HOOK(Entity, 0x0042fae0)
// RE_HOOK(~Entity, 0x0042fb80)
// RE_HOOK(Serialize, 0x0042fbf0)
// RE_HOOK(SetPosition, 0x0042fea0)
// RE_HOOK(MoveBy, 0x0042fed0)
// RE_HOOK(HitTest, 0x0042ff00)
// RE_HOOK(Draw, 0x0042ff90)
// RE_HOOK(AddToList, 0x0042ffd0)
// RE_HOOK(RemoveFromList, 0x0042fff0)
// RE_HOOK(GetRect, 0x00430030)
// RE_HOOK(SetAnimation, 0x00430090)
// RE_HOOK(Animate, 0x004300f0)
// RE_HOOK(AnimateAndRedraw, 0x00430120)
// RE_HOOK(TouchAnimation, 0x00430200)
// RE_HOOK(IsAnimationDone, 0x00430250)
// RE_HOOK(SetPoseAndRedraw, 0x00430270)
// RE_HOOK(SetPose, 0x00430320)
// RE_HOOK(SetBasePose, 0x00430340)

// MFC run-time type information boilerplate (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall Entity_GetBaseClass()  // 0x0042f650
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass Entity::classEntity = {
    "Entity", sizeof(Entity), 1, &Entity::CreateObject, &Entity_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Entity(RUNTIME_CLASS(Entity));

// Factory used by MFC when loading an Entity from a save file.
// 0x0042f5e0
CObject* __stdcall Entity::CreateObject()
{
    return new Entity;
}

// Returns Entity's class descriptor.
// 0x0042f680
CRuntimeClass* Entity::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classEntity;
}

// Reads an Entity object (or a reference to one already read) from an archive.
// 0x0042f690 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, Entity*& pOb)
{
    pOb = (Entity*)ar.ReadObject(RUNTIME_CLASS(Entity));
    return ar;
}

// An empty entity (used before loading from a file); it is already added to the global entity list.
// 0x0042fa40
Entity::Entity()
{
    AddToList();
    m_plane = 0;
    m_y = 0;
    m_x = 0;
    m_gallery = NULL;
    m_pose = 0;
    m_basePose = 0;
    m_animCursor = NULL;
    m_anim = NULL;
}

// A new entity on a plane at (x, y), drawn from `gallery` starting at image `pose` (which is also its base pose).
// 0x0042fae0
Entity::Entity(int plane, int x, int y, CGallery* gallery, BYTE pose)
{
    AddToList();
    m_plane = plane;
    m_x = x;
    m_y = y;
    m_gallery = gallery;
    m_animCursor = NULL;
    m_anim = NULL;
    m_pose = pose;
    m_basePose = pose;
}

// Frees the animation string and takes the entity out of the global list.
// 0x0042fb80
Entity::~Entity()
{
    operator delete(m_anim);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
    RemoveFromList();
}

// Saves or loads the entity. Layout: gallery (as an MFC object reference), pose, base pose (bytes), plane, x,
// y (ints), then an "animating" byte; if 1, the cursor position inside the animation (byte) and the 32-byte
// animation string follow.
// 0x0042fbf0
void Entity::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        ar.WriteObject(m_gallery);

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *(BYTE*)ar.m_lpBufCur = m_pose;
        ar.m_lpBufCur += 1;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *(BYTE*)ar.m_lpBufCur = m_basePose;
        ar.m_lpBufCur += 1;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_plane;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_x;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(LONG*)ar.m_lpBufCur = m_y;
        ar.m_lpBufCur += 4;

        if (m_anim == NULL) {
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            *(BYTE*)ar.m_lpBufCur = 0;
            ar.m_lpBufCur += 1;
            return;
        }

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *(BYTE*)ar.m_lpBufCur = 1;
        ar.m_lpBufCur += 1;

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.Flush();
        *(BYTE*)ar.m_lpBufCur = (BYTE)(m_animCursor - m_anim);
        ar.m_lpBufCur += 1;

        for (int i = 0; i < 32; i++) {
            char c = m_anim[i];
            if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
                ar.Flush();
            *(char*)ar.m_lpBufCur = c;
            ar.m_lpBufCur += 1;
        }
        return;
    }

    ar >> m_gallery;

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_pose = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_basePose = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_plane = *(LONG*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_x = *(LONG*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_y = *(LONG*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    BYTE flag = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;

    if (flag == 0) {
        m_animCursor = NULL;
        m_anim = NULL;
        return;
    }

    if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
        ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    BYTE offset = *(BYTE*)ar.m_lpBufCur;
    ar.m_lpBufCur += 1;

    // the cursor offset is not checked against the 32-byte buffer (a damaged file could point it outside)
    m_anim = new char[32];
    m_animCursor = m_anim + offset;

    for (int i = 0; i < 32; i++) {
        char* dst = m_anim + i;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax)
            ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        *dst = *(char*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
    }
}

// Moves the entity to (x, y), wrapping x around the world's width.
// 0x0042fea0
void Entity::SetPosition(int x, int y)
{
    WrapX(&x);
    m_x = x;
    m_y = y;
}

// Moves the entity by (dx, dy), wrapping x around the world's width.
// 0x0042fed0
void Entity::MoveBy(int dx, int dy)
{
    m_x += dx;
    WrapX(&m_x);
    m_y += dy;
}

// Does the entity's current image overlap `rect`? The x difference is first brought into -0x1050..0x1050 (half the
// world width), so overlaps across the left / right wrap-around seam are found too.
// 0x0042ff00
BOOL Entity::HitTest(RECT* rect)
{
    int dx = m_x - rect->left;
    if (dx > 0x1050) {
        dx -= 0x20a0;
    } else if (dx < -0x1050) {
        dx += 0x20a0;
    }
    CImage* image = &m_gallery->m_images[m_pose];
    if (rect->right - rect->left < dx || rect->bottom < m_y ||
        image->m_width + dx < 0 || image->m_height + m_y < rect->top) {
        return FALSE;
    }
    return TRUE;
}

// Draws the current image into `target` (an off-screen buffer), relative to the visible world rectangle `view`, clipped to `clip`.
// 0x0042ff90
void Entity::Draw(void* target, RECT* view, RECT* clip)
{
    m_gallery->m_images[m_pose].Draw(target, m_x, m_y, view, clip, 0);
}

// Registers the entity in the global entity list.
// 0x0042ffd0
void Entity::AddToList()
{
    g_entityList.Add(this);
}

// Removes the entity from the global entity list (does nothing if it is not there).
// 0x0042fff0
void Entity::RemoveFromList()
{
    // g_entityList is the CPtrArray at 0x0043b068 (project evidence):
    // m_pData = DAT_0043b06c, m_nSize = DAT_0043b070.
    // RemoveAt(i, 1) is MFC40 ordinal 4962 (0x004311a0).
    int i = 0;
    if (0 < g_entityList.m_nSize) {
        void** p = g_entityList.m_pData;
        while ((Entity*)*p != this) {
            p++;
            i++;
            if (g_entityList.m_nSize <= i) {
                return;
            }
        }
        g_entityList.RemoveAt(i, 1);
    }
}

// The world rectangle covered by the current image.
// 0x00430030
void Entity::GetRect(RECT* rect)
{
    rect->left = m_x;
    rect->top = m_y;
    rect->right = m_gallery->m_images[m_pose].m_width + m_x;
    rect->bottom = m_gallery->m_images[m_pose].m_height + m_y;
}

// Starts an animation from a script string like "[0123R]": copies the characters between '[' and ']' into the
// entity's 32-byte animation buffer and rewinds to the first one. Returns the script position after the "] ".
// Each character is a pose: '0'..'9' (and 'a'.. for 10.., see AnimateAndRedraw); 'R' loops back to the start.
// REVIEW-BUG R-GB-20: there is no length check. An animation string of more than 31 poses in an object script
// writes past the end of the 32-byte heap buffer. The loop also assumes a ']' is present.
// 0x00430090
char* Entity::SetAnimation(char* text)
{
    if (m_anim == NULL) {
        m_anim = new char[32];
    }
    m_animCursor = m_anim;
    char* p = text + 1;
    char c = text[1];
    while (c != ']') {
        c = *p;
        p++;
        *m_animCursor = c;
        m_animCursor++;
        c = *p;
    }
    *m_animCursor = '\0';
    m_animCursor = m_anim;
    return p + 2;
}

// Advances the animation by one frame without redrawing (used by simple objects and vehicles): 'R' jumps back
// to the start, otherwise the next character becomes the pose (base pose + character - '0').
// REVIEW-BUG R-GB-21: unlike AnimateAndRedraw this does not understand the letters 'a'.. for poses 10 and up:
// 'a' becomes pose base + 49 instead of base + 10, an image that may not exist in the gallery, so an object
// animated this way shows the wrong sprite or reads past its gallery's image table.
// 0x004300f0
void Entity::Animate()
{
    if (m_anim != NULL && *m_animCursor != '\0') {
        if (*m_animCursor == 'R') {
            m_animCursor = m_anim;
        }
        char c = *m_animCursor;
        m_animCursor = m_animCursor + 1;
        m_pose = (BYTE)((m_basePose + c) - 0x30);
    }
}

// Advances the animation by one frame and asks the world window to redraw the area covered by the old and the new
// image. Digits are poses 0..9, letters 'a'.. are poses 10.. ('a' - 87 = 10); 'R' loops back to the start.
// 0x00430120
void Entity::AnimateAndRedraw()
{
    if (m_anim != NULL && *m_animCursor != '\0') {
        RECT before;
        RECT after;
        RECT both;
        GetRect(&before);
        if (*m_animCursor == 'R') {
            m_animCursor = m_anim;
        }
        char c = *m_animCursor;
        if (c < 'a') {
            m_pose = (BYTE)((m_basePose + c) - 0x30);
        } else {
            m_pose = (BYTE)(m_basePose + c - 87);
        }
        m_animCursor = m_animCursor + 1;
        GetRect(&after);
        RECT r = *UnionWorldRect(&both, &before, &after);
        g_view->m_worldWnd->RedrawRect(r.left, r.top, r.right, r.bottom);
    }
}

// Preloads ("touches") every image an animation string will use, so the frames are in memory before playing.
// Returns the script position after the "] ".
// Same as R-GB-21: letters are treated as digits ('a' -> base + 49), and an 'R' touches image base + 34, so the
// wrong images are preloaded and an out-of-range index can be touched.
// 0x00430200
char* Entity::TouchAnimation(char* text)
{
    char* p = text + 1;
    while (*p != ']') {
        m_gallery->m_images[m_basePose + *p++ - 0x30].Touch();
    }
    return p + 2;
}

// TRUE when there is no animation or it has played to the end (an 'R' loop never ends).
// 0x00430250
BOOL Entity::IsAnimationDone()
{
    if (m_anim == NULL || *m_animCursor == '\0') {
        return TRUE;
    }
    return FALSE;
}

// Stops any animation, sets the pose (relative to the base pose) and redraws the affected area.
// 0x00430270
void Entity::SetPoseAndRedraw(char pose)
{
    RECT before;
    RECT after;
    RECT both;
    GetRect(&before);
    SetPose(pose);
    GetRect(&after);
    RECT r = *UnionWorldRect(&both, &before, &after);
    g_view->m_worldWnd->RedrawRect(r.left, r.top, r.right, r.bottom);
}

// Stops any animation (empties the string) and sets the pose relative to the base pose, without redrawing.
// 0x00430320
void Entity::SetPose(char pose)
{
    m_animCursor = m_anim;
    if (m_anim != NULL) {
        *m_anim = 0;
    }
    m_pose = m_basePose + pose;
}

// Changes the base pose (e.g. to switch an object to another set of images) and shows it, redrawing the area.
// 0x00430340
void Entity::SetBasePose(BYTE pose)
{
    RECT before;
    RECT after;
    RECT both;
    GetRect(&before);
    m_basePose = pose;
    m_pose = pose;
    GetRect(&after);
    RECT r = *UnionWorldRect(&both, &before, &after);
    g_view->m_worldWnd->RedrawRect(r.left, r.top, r.right, r.bottom);
}
