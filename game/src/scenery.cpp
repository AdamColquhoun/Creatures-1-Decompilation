// ---- Overview (plain English) ----
// Scenery objects are pieces of decoration drawn on top of the background picture (classifier family 1).
// They have a single sprite, never move by themselves, run no timer and are invisible to creatures (attribute
// 0x10). To keep them out of the per-tick object processing, each one removes itself from g_objects as soon
// as it is created and goes into g_sceneryList instead (the hand still finds them, see FindObjectAtHotspot).
//
// Creatures.exe (Creatures 1) scenery (reconstruction). Class declaration: src/scenery.h.
// Expanded from IMPLEMENT_SERIAL(Scenery, Object, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x0040ce00 scalar deleting destructor, 0x0040a8d0 / 0x0040a8e0 the
// AFX_CLASSINIT initializer (static object below), EH unwind funclets.
#include <windows.h>
#include "scenery.h"
#include "entity.h"
#include "gallery.h"
#include "display.h"

// RE_CLASS(Scenery)
// RE_HOOK(CreateObject, 0x0040a850)
// RE_HOOK(GetRuntimeClass, 0x0040a8f0)
// RE_HOOK(Serialize, 0x0040b1e0)
// RE_HOOK(Init, 0x0040ccf0)
// RE_HOOK(Scenery, 0x0040cd30)
// RE_HOOK(Scenery, 0x0040ce20)
// RE_HOOK(~Scenery, 0x0040cee0)
// RE_HOOK(MoveTo, 0x0040cf80)
// RE_HOOK(MoveBy, 0x0040cfa0)
// RE_HOOK(MoveToAndRedraw, 0x0040cfc0)
// RE_HOOK(GetRect, 0x0040d090)
// RE_HOOK(GetPlane, 0x0040d0a0)
// RE_HOOK(GetX, 0x0040cda0)
// RE_HOOK(GetY, 0x0040cdb0)
// RE_HOOK(GetWidth, 0x0040cdc0)
// RE_HOOK(GetHeight, 0x0040cde0)

// MFC run-time type plumbing (IMPLEMENT_SERIAL boilerplate).
static CRuntimeClass* __stdcall Scenery_GetBaseClass()  // 0x0040a8c0
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass Scenery::classScenery = {
    "Scenery", sizeof(Scenery), 1, &Scenery::CreateObject, &Scenery_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Scenery(RUNTIME_CLASS(Scenery));

// Factory used by MFC when loading a Scenery object from a save file.
// 0x0040a850
CObject* __stdcall Scenery::CreateObject()
{
    return new Scenery;
}

// Returns the MFC run-time type information for Scenery.
// 0x0040a8f0
CRuntimeClass* Scenery::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classScenery;
}

// Saves / loads scenery: the Object part, then its sprite (object ref).
// 0x0040b1e0
void Scenery::Serialize(CArchive& ar)
{
    Object::Serialize(ar);
    if (ar.IsStoring()) {
        ar << m_entity;
        return;
    }
    ar >> m_entity;
    return;
}

// Default members: family 1, invisible to creatures, not "alive", and moved from g_objects to g_sceneryList.
// 0x0040ccf0
void Scenery::Init()
{
    m_classifier = 0x01000000;                  // Object +0x04
    m_attributes = 0x10;                        // Object +0x09 (BYTE)
    m_entity = NULL;                            // Scenery +0x48 (Entity*, 4 bytes)
    Object::RecalcLimits();                     // 0x0040ca70
    m_alive = 0;                                // Object +0x47 (BYTE)
    Object::RemoveFromList();                   // 0x0040c320, removes from g_objects
    // Ordinal_5191 (MFC40) is CObArray::SetAtGrow(int nIndex, CObject* newElement).
    // ECX is g_sceneryList (0x0043a7c0) and the first stack argument, DAT_0043a7c8, is
    // g_sceneryList.m_nSize (+0x8), so this is the inlined CObArray::Add(this).
    g_sceneryList.SetAtGrow(g_sceneryList.GetSize(), this);
}

// Creates an empty scenery object (used when loading a save file).
// 0x0040cd30
Scenery::Scenery()
{
    Init();
}

// Creates a scenery object (CAOS NEW: SCEN): count images of sprite file fileId, showing image pose, at x, y on
// the given plane (drawing depth).
// 0x0040ce20
Scenery::Scenery(int fileId, int count, BYTE pose, int x, int y, int plane)
    : Object(fileId, 0, count, FALSE)
{
    Init();
    m_entity = new Entity(plane, x, y, m_gallery, pose);
}

// Deletes the sprite and removes the object from g_sceneryList.
// 0x0040cee0
Scenery::~Scenery()
{
    if (m_entity != NULL) {
        delete m_entity;
    }
    m_entity = NULL;
    int i = 0;
    if (0 < g_sceneryList.GetSize()) {
        // (After RemoveAt the index is not stepped back, so a duplicate entry right after would be missed; there is
        // never more than one entry per object, so this does not matter.)
        do {
            if (g_sceneryList[i] == this) {
                g_sceneryList.RemoveAt(i, 1);
            }
            i++;
        } while (i < g_sceneryList.GetSize());
    }
}

// Moves the sprite (no repaint).
// 0x0040cf80
void Scenery::MoveTo(int x, int y)
{
    m_entity->SetPosition(x, y);
}

// 0x0040cfa0
void Scenery::MoveBy(int dx, int dy)
{
    m_entity->MoveBy(dx, dy);
}

// Moves the scenery and repaints its old and new areas.
// 0x0040cfc0
void Scenery::MoveToAndRedraw(int x, int y)
{
    RECT before;
    RECT after;

    GetRect(&before);
    m_entity->SetPosition(x, y);
    GetRect(&after);
    g_view->m_worldWnd->RedrawRect(before.left, before.top, before.right, before.bottom);
    g_view->m_worldWnd->RedrawRect(after.left, after.top, after.right, after.bottom);
}

// Position, size and plane come from the sprite and its current image.
// 0x0040d090
void Scenery::GetRect(RECT* rect)
{
    m_entity->GetRect(rect);
}

// 0x0040d0a0
int Scenery::GetPlane()
{
    return m_entity->m_plane;
}

// 0x0040cda0
int Scenery::GetX()
{
    return m_entity->m_x;
}

// 0x0040cdb0
int Scenery::GetY()
{
    return m_entity->m_y;
}

// 0x0040cdc0
int Scenery::GetWidth()
{
    return m_entity->m_gallery->m_images[m_entity->m_pose].m_width;
}

// 0x0040cde0
int Scenery::GetHeight()
{
    return m_entity->m_gallery->m_images[m_entity->m_pose].m_height;
}
