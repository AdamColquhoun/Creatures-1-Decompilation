// ---- Overview (plain English) ----
// The Skeleton is the animated puppet that every creature is drawn as: one Body sprite and six chains of Limb
// sprites (head, left leg, right leg, left arm, right arm, tail). It is posed with 15-digit pose strings (see
// skeleton.h) and animated by stepping every joint one notch per tick towards a target pose. Walking works by
// keeping one foot planted at (m_footX, m_footY) and hanging the whole body from it; when the other foot swings
// down below the floor the feet swap (ChangeFoot), which moves the creature along. This file also builds a
// creature's look from its genome: it picks the sprite and attachment (.ATT joint position) files for each body
// part by genus, sex, age and breed, recolours them with the pigment genes, writes them into one personal sprite
// file for the creature, and creates the Body and Limbs. Creature (creature.cpp) derives from Skeleton.
// Creatures.exe (Creatures 1) skeleton (reconstruction). Class declaration: src/skeleton.h.
// Expanded from IMPLEMENT_SERIAL(Skeleton, Object, 1) (MFC 4.0, _AFXDLL); the linker dropped its unused operator>>.
// The inline virtuals GetRect / GetPlane / GetX / GetY / GetWidth / GetHeight were emitted at 0x00422690-0x00422700.
// Compiler-generated, not reconstructed as source: 0x0042c520 scalar deleting destructor, the AFX_CLASSINIT
// initializer 0x0042c480 / 0x0042c490 (static object below), EH unwind funclets 0x0042c465 / 0x0042c50c / 0x0042c5a4 /
// 0x0042c603 / 0x0042ca93 / 0x0042ca9b / 0x0042caa3 / 0x0042ce00.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "skeleton.h"
#include "body.h"
#include "limb.h"
#include "gallery.h"
#include "display.h"
#include "mapdata.h"
#include "genome.h"

// RE_CLASS(Skeleton)
// RE_HOOK(CreateObject, 0x0042c400)
// RE_HOOK(GetRuntimeClass, 0x0042c4a0)
// RE_HOOK(Skeleton, 0x0042c4b0)
// RE_HOOK(Skeleton, 0x0042c540)
// RE_HOOK(~Skeleton, 0x0042c5b0)
// RE_HOOK(Init, 0x0042c610)
// RE_HOOK(SetLimbPlanes, 0x0042d1d0)
// RE_HOOK(Arrange, 0x0042d220)
// RE_HOOK(ApplyPose, 0x0042d240)
// RE_HOOK(SetTargetPose, 0x0042d590)
// RE_HOOK(IsPoseReached, 0x0042d600)
// RE_HOOK(Animate, 0x0042d630)
// RE_HOOK(StartAnimation, 0x0042d6c0)
// RE_HOOK(SetAnimation, 0x0042d740)
// RE_HOOK(IsAnimationDone, 0x0042d790)
// RE_HOOK(SetPose, 0x0042d7a0)
// RE_HOOK(ReachForTarget, 0x0042d7d0)
// RE_HOOK(RedrawChanged, 0x0042d8e0)
// RE_HOOK(MoveTo, 0x0042d950)
// RE_HOOK(MoveBy, 0x0042d980)
// RE_HOOK(MoveToAndRedraw, 0x0042dae0)
// RE_HOOK(MoveByAndRedraw, 0x0042dbb0)
// RE_HOOK(SetTarget, 0x0042dc10)
// RE_HOOK(UpdateTargetPosition, 0x0042dc30)
// RE_HOOK(ChooseFreePlane, 0x0042dfd0)
// RE_HOOK(DestroyParts, 0x0042ead0)
// RE_HOOK(References, 0x0042eb50)
// RE_HOOK(ForgetReferences, 0x0042eba0)
// RE_HOOK(GetWidth, 0x00422690)
// RE_HOOK(GetHeight, 0x004226a0)
// RE_HOOK(GetRect, 0x004226b0)
// RE_HOOK(GetPlane, 0x004226e0)
// RE_HOOK(GetX, 0x004226f0)
// RE_HOOK(GetY, 0x00422700)
// RE_HOOK(UpdateGeometry, 0x0042ce10)
// RE_HOOK(ChangeFoot, 0x0042d0f0)
// RE_HOOK(KeepInLimits, 0x0042d150)
// RE_HOOK(ApproachTargetPose, 0x0042d2e0)
// RE_HOOK(DeleteSpriteFile, 0x0042eb80)
// RE_HOOK(Serialize, 0x0042c7a0)
// RE_HOOK(FindPartFile, 0x0042dca0)
// RE_HOOK(LoadBodyData, 0x0042ddc0)
// RE_HOOK(LoadLimbData, 0x0042dec0)
// RE_HOOK(BuildFromGenome, 0x0042e060)

// default pose: facing right (2), head 4 (looking at the viewer), standing; default gait: poses 13, 14, 15, 16
// repeated (a walk cycle)
static const char s_defaultPose[] = "242212212011200";  // 0x0043a488
static const char s_defaultGait[] = "13141516R";        // 0x0043a600
// per direction: how many planes in front of (+) or behind (-) the body each chain is drawn, e.g. facing right
// (row 2) the left leg and left arm are behind the body and the right ones in front; each further segment of a
// chain goes one more step the same way
const signed char g_limbPlaneOffsets[4][6] = {           // 0x0043a498
    {3, 1, 1, 1, 1, 1}, {3, 1, 1, 1, 1, -1}, {3, -1, 1, -1, 1, 0}, {3, 1, -1, 1, -1, 0}};
const int g_limbPoseCounts[6] = {1, 3, 3, 2, 2, 2};     // 0x0043a4b0
const int g_limbPoseOffsets[6] = {1, 3, 6, 9, 11, 13};  // 0x0043a4c8

// MFC run-time type information boilerplate (what IMPLEMENT_SERIAL would generate).
static CRuntimeClass* __stdcall Skeleton_GetBaseClass()  // 0x0042c470
{
    return RUNTIME_CLASS(Object);
}

const CRuntimeClass Skeleton::classSkeleton = {
    "Skeleton", sizeof(Skeleton), 1, &Skeleton::CreateObject, &Skeleton_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_Skeleton(RUNTIME_CLASS(Skeleton));

// Factory used by MFC when loading a Skeleton from a save file.
// 0x0042c400
CObject* __stdcall Skeleton::CreateObject()
{
    return new Skeleton;
}

// Returns Skeleton's class descriptor.
// 0x0042c4a0
CRuntimeClass* Skeleton::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classSkeleton;
}

// An empty skeleton with default settings (used before loading).
// 0x0042c4b0
Skeleton::Skeleton()
{
    Init();
}

// An empty skeleton for the creature with genome `moniker`; the parts are made later by BuildFromGenome.
// 0x0042c540
Skeleton::Skeleton(DWORD moniker)
{
    Init();
    m_moniker = moniker;
}

// Deletes the body, the limbs and the sprite gallery.
// 0x0042c5b0
Skeleton::~Skeleton()
{
    DestroyParts();
}

// Resets every field: no parts, foot at (0, 0), facing right, right foot down, all 100 stored poses and the current
// / target pose set to the default standing pose, gait 0 = the default walk, the other 7 gaits empty, no target.
// The long loops are the compiler's inlined strcpy (count the length, copy 4 bytes at a time, then the rest).
// 0x0042c610
void Skeleton::Init()
{
    BYTE attributes;
    char c;
    unsigned int len;
    unsigned int n;
    const char* src;
    const char* end;
    char* dst;
    Limb** limbPtr;
    char (*poseRow)[16];
    char (*gaitRow)[18];
    int count;

    m_moniker = 0;
    m_body = NULL;
    limbPtr = m_limbs;
    for (count = 6; count != 0; count--) {
        *limbPtr = NULL;
        limbPtr++;
    }
    count = 100;
    m_footX = 0;
    m_footY = 0;
    m_value7a = 100;
    m_atLimit = 0;
    m_rect.bottom = 0;
    m_rect.top = 0;
    m_direction = 2;
    m_rect.right = 0;
    m_rect.left = 0;
    m_foot = 1;
    m_oldRect.left = m_rect.left;
    m_oldRect.top = m_rect.top;
    m_oldRect.right = m_rect.right;
    m_oldRect.bottom = m_rect.bottom;

    // strcpy(m_pose, s_defaultPose)
    len = 0xffffffff;
    src = s_defaultPose;
    do {
        end = src;
        if (len == 0) break;
        len--;
        end = src + 1;
        c = *src;
        src = end;
    } while (c != '\0');
    len = ~len;
    src = end - len;
    dst = m_pose;
    for (n = len >> 2; n != 0; n--) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    for (n = len & 3; n != 0; n--) {
        *dst = *src;
        src++;
        dst++;
    }

    // strcpy(m_targetPose, s_defaultPose)
    len = 0xffffffff;
    src = s_defaultPose;
    do {
        end = src;
        if (len == 0) break;
        len--;
        end = src + 1;
        c = *src;
        src = end;
    } while (c != '\0');
    len = ~len;
    src = end - len;
    dst = m_targetPose;
    for (n = len >> 2; n != 0; n--) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    poseRow = m_poses;
    for (n = len & 3; n != 0; n--) {
        *dst = *src;
        src++;
        dst++;
    }

    // strcpy(m_poses[i], s_defaultPose) for i < 100
    do {
        len = 0xffffffff;
        src = s_defaultPose;
        do {
            end = src;
            if (len == 0) break;
            len--;
            end = src + 1;
            c = *src;
            src = end;
        } while (c != '\0');
        len = ~len;
        src = end - len;
        dst = *poseRow;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        poseRow++;
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }
        count--;
    } while (count != 0);

    SetLimbPlanes();

    // object attribute bits 4 and 0x40 (see object.h); the first store is overwritten by the second (compiler
    // artefact, no effect)
    attributes = m_attributes;
    m_target = NULL;
    m_targetPart = 0;
    m_attributes = attributes | 4;
    m_expression = 0;
    m_attributes = attributes | 0x44;
    m_animation[0] = '\0';
    m_value115 = 0;
    m_animCursor = m_animation;
    len = 0xffffffff;
    m_eyesOpen = 1;

    // strcpy(m_gaits[0], s_defaultGait)
    src = s_defaultGait;
    do {
        end = src;
        if (len == 0) break;
        len--;
        end = src + 1;
        c = *src;
        src = end;
    } while (c != '\0');
    len = ~len;
    src = end - len;
    dst = m_gaits[0];
    for (n = len >> 2; n != 0; n--) {
        *(DWORD*)dst = *(const DWORD*)src;
        src += 4;
        dst += 4;
    }
    for (n = len & 3; n != 0; n--) {
        *dst = *src;
        src++;
        dst++;
    }

    gaitRow = m_gaits;
    count = 7;
    do {
        gaitRow++;
        (*gaitRow)[0] = '\0';
        count--;
    } while (count != 0);

    m_value50 = 0;
    m_value4c = 0;
    m_moniker = 0;
    m_poseSteps = 0;
}

// Gives every limb segment its drawing plane relative to the body's, using g_limbPlaneOffsets for the current
// direction, so that e.g. the far arm is drawn behind the body and the near arm in front of it.
// 0x0042d1d0
void Skeleton::SetLimbPlanes()
{
    int i = 0;
    do {
        int step = 1;
        int offset = (int)(char)g_limbPlaneOffsets[m_direction][i];
        if (offset < 0) {
            step = -1;
        }
        for (Limb* limb = m_limbs[i]; limb != NULL; limb = limb->m_next) {
            int plane = m_body->m_plane + offset;
            offset = offset + step;
            limb->m_plane = plane;
        }
        i = i + 1;
    } while (i < 6);
}

// Re-places all parts from the planted foot, swaps feet if needed, and keeps the creature inside its room.
// 0x0042d220
void Skeleton::Arrange()
{
    UpdateGeometry();
    ChangeFoot();
    KeepInLimits();
}

// Applies a pose string at once: direction, body angle and every limb angle (skipping 'X' digits and missing
// segments, e.g. no tail), re-arranges the parts, and records the applied digits in m_pose.
// 0x0042d240
void Skeleton::ApplyPose(char* pose)
{
    if (*pose != 'X') {
        m_direction = *pose - 0x30;
        SetLimbPlanes();
    }
    if (pose[2] != 'X') {
        m_body->m_angle = pose[2] - 0x30;
    }
    int chain = 0;
    Limb** chainHead = m_limbs;
    do {
        Limb* limb = *chainHead;
        int j = 0;
        if (0 < g_limbPoseCounts[chain]) {
            do {
                if (limb == NULL) {
                    break;
                }
                if (pose[g_limbPoseOffsets[chain] + j] != 'X') {
                    limb->m_angle = pose[g_limbPoseOffsets[chain] + j] - 0x30;
                }
                limb = limb->m_next;
                j = j + 1;
            } while (j < g_limbPoseCounts[chain]);
        }
        chain = chain + 1;
        chainHead = chainHead + 1;
        if (5 < chain) {
            Arrange();
            int i = 0;
            do {
                if (pose[i] != 'X') {
                    m_pose[i] = pose[i];
                }
                i = i + 1;
            } while (i < 15);
            return;
        }
    } while (true);
}

// Sets the pose the skeleton should move towards. If it is the same as the current target, returns whether it has
// been reached; otherwise stores it and returns FALSE. (The code is an inlined strcmp / strlen / strcpy.)
// The copy into the 16-byte m_targetPose is not length-checked (all callers pass 15-digit pose strings).
// 0x0042d590
BOOL Skeleton::SetTargetPose(char* pose)
{
    char* targetCursor = m_targetPose;
    BYTE* poseCursor = (BYTE*)pose;
    int compare;
    BYTE targetByte;
    BOOL less;

    // inlined strcmp(m_targetPose, pose), unrolled by two as in the binary
    do {
        targetByte = *targetCursor;
        less = targetByte < *poseCursor;
        if (targetByte != *poseCursor) {
            compare = (1 - (UINT)less) - (UINT)(less != 0);
            goto compared;
        }
        if (targetByte == 0) {
            break;
        }
        targetByte = targetCursor[1];
        less = targetByte < poseCursor[1];
        if (targetByte != poseCursor[1]) {
            compare = (1 - (UINT)less) - (UINT)(less != 0);
            goto compared;
        }
        targetCursor = targetCursor + 2;
        poseCursor = poseCursor + 2;
    } while (targetByte != 0);
    compare = 0;

compared:
    if (compare == 0) {
        return IsPoseReached();
    }

    // inlined strlen(pose) + 1
    UINT remaining = 0xffffffff;
    char* scan = pose;
    char* end;
    char ch;
    do {
        end = scan;
        if (remaining == 0) {
            break;
        }
        remaining = remaining - 1;
        end = scan + 1;
        ch = *scan;
        scan = end;
    } while (ch != '\0');
    UINT length = ~remaining;

    // inlined strcpy(m_targetPose, pose): dwords, then the tail bytes
    char* src = end - length;
    char* dst = m_targetPose;
    for (UINT words = length >> 2; words != 0; words = words - 1) {
        *(DWORD*)dst = *(DWORD*)src;
        src = src + 4;
        dst = dst + 4;
    }
    for (UINT tail = length & 3; tail != 0; tail = tail - 1) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }
    return FALSE;
}

// TRUE when every digit of the target pose matches the current pose; non-digits ('X', '?', '!') count as reached.
// 0x0042d600
BOOL Skeleton::IsPoseReached()
{
    int i = 0;
    while (m_targetPose[i] < '0' || '9' < m_targetPose[i] || m_pose[i] == m_targetPose[i]) {
        i++;
        if (0xe < i) {
            return TRUE;
        }
    }
    return FALSE;
}

// One animation tick: move every joint one step towards the target pose; once the target is reached, advance to
// the next two-digit pose number of the animation string ('R' loops back to the start) and make that stored pose
// the new target.
// REVIEW-QUIRK R-GB-25: the cursor is advanced BEFORE the next pose is read, so the first pose number of the
// string is only used if someone else made it the target (StartAnimation does; SetAnimation, used by the "anim"
// script command, does not). An animation set from a script therefore skips its first pose.
// 0x0042d630
void Skeleton::Animate()
{
    ApproachTargetPose();
    if (*m_animCursor != '\0') {
        if (IsPoseReached() != 0) {
            m_animCursor = m_animCursor + 2;
            if (*m_animCursor == 'R') {
                m_animCursor = m_animation;
            }
            char cVar1 = *m_animCursor;
            if (cVar1 != '\0') {
                UINT uVar4 = 0xffffffff;
                // two digits -> pose number 0..99; not validated, so a malformed string (odd length, letters) indexes outside
                // m_poses
                const char* src = m_poses[(m_animCursor[0] - 0x30) * 10 + m_animCursor[1] - 0x30];
                do {
                    if (uVar4 == 0) {
                        break;
                    }
                    uVar4 = uVar4 - 1;
                    cVar1 = *src++;
                } while (cVar1 != '\0');
                uVar4 = ~uVar4;
                src = src - uVar4;
                char* dst = m_targetPose;
                for (UINT uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
                    *(DWORD*)dst = *(const DWORD*)src;
                    src = src + 4;
                    dst = dst + 4;
                }
                for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
                    *dst = *src;
                    src = src + 1;
                    dst = dst + 1;
                }
            }
        }
    }
}

// Starts an animation (e.g. a walking gait) from a string of two-digit pose numbers and makes its first pose
// the target at once. The string is copied into the 32-byte m_animation without a length check (callers pass the
// gait strings, at most 17 characters).
// 0x0042d6c0
void Skeleton::StartAnimation(char* text)
{
    UINT uVar4 = 0xffffffff;
    char* dst = m_animation;
    const char* src = text;
    char cVar2;
    do {
        if (uVar4 == 0) {
            break;
        }
        uVar4 = uVar4 - 1;
        cVar2 = *src++;
    } while (cVar2 != '\0');
    uVar4 = ~uVar4;
    src = src - uVar4;
    char* p = dst;
    for (UINT n = uVar4 >> 2; n != 0; n = n - 1) {
        *(DWORD*)p = *(const DWORD*)src;
        src = src + 4;
        p = p + 4;
    }
    for (UINT n = uVar4 & 3; n != 0; n = n - 1) {
        *p = *src;
        src = src + 1;
        p = p + 1;
    }
    m_animCursor = m_animation;
    uVar4 = 0xffffffff;
    src = m_poses[(m_animation[0] - 0x30) * 10 + m_animation[1] - 0x30];
    do {
        if (uVar4 == 0) {
            break;
        }
        uVar4 = uVar4 - 1;
        cVar2 = *src++;
    } while (cVar2 != '\0');
    uVar4 = ~uVar4;
    src = src - uVar4;
    p = m_targetPose;
    for (UINT n = uVar4 >> 2; n != 0; n = n - 1) {
        *(DWORD*)p = *(const DWORD*)src;
        src = src + 4;
        p = p + 4;
    }
    for (UINT n = uVar4 & 3; n != 0; n = n - 1) {
        *p = *src;
        src = src + 1;
        p = p + 1;
    }
}

// The script command "anim [....]": copies the pose numbers between '[' and ']' into m_animation and rewinds.
// Returns the script position after the "] ". `part` is ignored (a skeleton animates as a whole).
// REVIEW-BUG R-GB-26: as in Entity::SetAnimation (R-GB-20) there is no length check: more than 31 characters
// between the brackets overrun m_animation into m_animCursor and the fields after it.
// 0x0042d740
char* Skeleton::SetAnimation(char* text, int part)
{
    char* p = text + 1;
    m_animCursor = m_animation;
    char c = *p;
    while (c != ']') {
        c = *p;
        p = p + 1;
        *m_animCursor = c;
        m_animCursor = m_animCursor + 1;
        c = *p;
    }
    *m_animCursor = '\0';
    m_animCursor = m_animation;
    return p + 2;
}

// TRUE when the animation string has been played to its end.
// 0x0042d790
BOOL Skeleton::IsAnimationDone(int part)
{
    return *m_animCursor == '\0';
}

// The script command "pose n": stops any animation and aims at stored pose n (0..99). Returns TRUE once reached.
// 0x0042d7a0
BOOL Skeleton::SetPose(BYTE pose, int part)
{
    m_animCursor = m_animation;
    m_animation[0] = '\0';
    return SetTargetPose(m_poses[pose]);
}

// Reaches towards the target object with a stored reach pose chosen by how far down (0..3, in steps of 18
// pixels below the feet) and across (0..2, steps of 18 pixels) the target is: pose number down + across * 4.
// With headDown the head digit is forced to '4'. Returns -1 when there is no target or it is lower than the feet,
// 1 when the skeleton is already carrying it, otherwise whether the reach pose has been reached (0 / 1).
// 0x0042d7d0
int Skeleton::ReachForTarget(BOOL headDown)
{
    if (m_target != NULL) {
        if (m_targetY <= m_footY) {
            if (m_target->m_carrier == this) {
                return 1;
            }
            int down = (m_footY - m_targetY) / 18;
            int across = (m_targetX - m_footX) / 18;
            if (across < 0) {
                across = -across;
            }
            if (2 < across) {
                across = 2;
            }
            // (cannot happen: the target is not below the feet here)
            if (down < 0) {
                down = 0;
            }
            if (3 < down) {
                down = 3;
            }
            m_animCursor = m_animation;
            m_animation[0] = '\0';
            if (headDown == 0) {
                int reached = SetTargetPose(m_poses[down + across * 4]);
                return reached != 0;
            }
            char pose[16];
            UINT len = 0xffffffff;
            const char* src = m_poses[down + across * 4];
            char c;
            do {
                if (len == 0) {
                    break;
                }
                len = len - 1;
                c = *src++;
            } while (c != '\0');
            len = ~len;
            src = src - len;
            char* dst = pose;
            for (UINT n = len >> 2; n != 0; n = n - 1) {
                *(DWORD*)dst = *(const DWORD*)src;
                src = src + 4;
                dst = dst + 4;
            }
            for (UINT n = len & 3; n != 0; n = n - 1) {
                *dst = *src;
                src = src + 1;
                dst = dst + 1;
            }
            pose[1] = '4';
            int reached = SetTargetPose(pose);
            return reached != 0;
        }
    }
    return -1;
}

// Asks the world window to redraw the area covered before and after the last change.
// 0x0042d8e0
void Skeleton::RedrawChanged()
{
    RECT r;
    UnionWorldRect(&r, &m_rect, &m_oldRect);
    g_view->m_worldWnd->RedrawRect(r.left, r.top, r.right, r.bottom);
}

// Moves the creature so its planted foot is at (x, y), recomputes its room limits, and re-arranges the parts.
// 0x0042d950
void Skeleton::MoveTo(int x, int y)
{
    m_footX = x;
    m_footY = y;
    UpdateGeometry();
    RecalcLimits();
    Arrange();
}

// Shifts every part, the planted foot, the limb ends and the bounding rectangle by (dx, dy), wrapping x around
// the world. Faster than re-arranging because nothing changes shape.
// 0x0042d980
void Skeleton::MoveBy(int dx, int dy)
{
    m_body->SetPosition(m_body->m_x + dx, m_body->m_y + dy);
    Limb** chain = m_limbs;
    int n = 6;
    do {
        for (Limb* limb = *chain; limb != NULL; limb = limb->m_next) {
            limb->SetPosition(limb->m_x + dx, limb->m_y + dy);
        }
        chain++;
        n--;
    } while (n != 0);
    m_footY = m_footY + dy;
    m_footX = m_footX + dx;
    WrapX(&m_footX);
    int* endX = m_limbEndX;
    int i = 6;
    do {
        *endX = *endX + dx;
        WrapX(endX);
        i--;
        // endX[6] is m_limbEndY[i]: the two arrays sit next to each other
        endX[6] = endX[6] + dy;
        endX++;
    } while (i != 0);
    m_oldRect = m_rect;
    int left = m_rect.left;
    int right = m_rect.right;
    int x = left + dx;
    m_rect.left = x;
    WrapX(&x);
    m_rect.left = x;
    m_rect.right = (right - left) + x;
    m_rect.top = m_rect.top + dy;
    m_rect.bottom = m_rect.bottom + dy;
}

// Moves the planted foot to (x, y), re-arranges, and redraws the old and new areas.
// 0x0042dae0
void Skeleton::MoveToAndRedraw(int x, int y)
{
    m_oldRect = m_rect;
    m_footX = x;
    m_footY = y;
    Arrange();
    g_view->m_worldWnd->RedrawRect(m_oldRect.left, m_oldRect.top, m_oldRect.right, m_oldRect.bottom);
    g_view->m_worldWnd->RedrawRect(m_rect.left, m_rect.top, m_rect.right, m_rect.bottom);
}

// Shifts the creature by (dx, dy) and redraws the area it left and the area it now covers.
// 0x0042dbb0
void Skeleton::MoveByAndRedraw(int dx, int dy)
{
    m_oldRect = m_rect;
    MoveBy(dx, dy);
    RedrawChanged();
}

// Chooses the object to look at / reach for and records where its centre is.
// 0x0042dc10
void Skeleton::SetTarget(Object* target)
{
    m_targetPart = 0;
    m_target = target;
    UpdateTargetPosition();
}

// Refreshes the target's centre position (the target may have moved).
// 0x0042dc30
void Skeleton::UpdateTargetPosition()
{
    if (m_target != NULL) {
        m_target->GetCenter(&m_targetX, &m_targetY, m_targetPart);
    }
}

// Picks a random drawing plane between 1000 and 3000 such that no other creature's plane lies in the 9 planes
// from it upwards, so each creature's body and limbs (which use planes near the body's) never interleave with
// another creature's. Tries again until it finds one (would loop forever if there were no room).
// 0x0042dfd0
int Skeleton::ChooseFreePlane()
{
    do {
        int i = 0;
        int r = rand();
        bool free = true;
        int plane = r % 2001 + 1000;
        if (0 < g_creatures.GetSize()) {
            do {
                Skeleton* creature = (Skeleton*)g_creatures[i];
                if (this != creature) {
                    if (plane <= creature->GetPlane()) {
                        if (creature->GetPlane() <= r % 2001 + 1008) {
                            free = false;
                            break;
                        }
                    }
                }
                i++;
            } while (i < g_creatures.GetSize());
        }
        if (free) {
            return plane;
        }
    } while (true);
}

// Deletes every limb chain, last segment first (the inner loop walks to the end of the chain each time), then the
// body, and releases the creature's sprite gallery.
// REVIEW-QUIRK R-GB-27: m_body is deleted but not set to NULL. BuildFromGenome calls this and only creates the new
// body near its end, so if anything in between fails (e.g. a part file is missing and CFile throws), the
// skeleton is left with a dangling m_body that the destructor would delete a second time.
// 0x0042ead0
void Skeleton::DestroyParts()
{
    Limb** chain = m_limbs;
    for (int i = 0; i < 6; i++) {
        Limb* limb = *chain;
        while (limb != NULL) {
            Limb* next = limb->m_next;
            Limb* prev = NULL;
            while (next != NULL) {
                next = limb->m_next->m_next;
                prev = limb;
                limb = limb->m_next;
            }
            if (prev == NULL) {
                *chain = NULL;
            } else {
                prev->m_next = NULL;
            }
            if (limb != NULL) {
                delete limb;
            }
            limb = *chain;
        }
        chain++;
    }
    if (m_body != NULL) {
        delete m_body;
    }
    if (m_gallery != NULL) {
        m_gallery->Release();
        m_gallery = NULL;
    }
}

// TRUE if this skeleton refers to `object` (as its target, or through Object's own references).
// 0x0042eb50
BOOL Skeleton::References(Object* object)
{
    if (m_target != object) {
        if (Object::References(object) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

// Drops every reference to `object` (it is being deleted).
// 0x0042eba0
void Skeleton::ForgetReferences(Object* object)
{
    if (m_target == object) {
        m_target = NULL;
    }
    Object::ForgetReferences(object);
}

// Small accessors: size, bounding rectangle, plane (the body's) and position (top-left of the bounding rectangle).
// 0x00422690
int Skeleton::GetWidth()
{
    return m_rect.right - m_rect.left;
}

// 0x004226a0
int Skeleton::GetHeight()
{
    return m_rect.bottom - m_rect.top;
}

// 0x004226b0
void Skeleton::GetRect(RECT* rect)
{
    rect->left = m_rect.left;
    rect->top = m_rect.top;
    rect->right = m_rect.right;
    rect->bottom = m_rect.bottom;
}

// 0x004226e0
int Skeleton::GetPlane()
{
    return m_body->m_plane;
}

// 0x004226f0
int Skeleton::GetX()
{
    return m_rect.left;
}

// 0x00422700
int Skeleton::GetY()
{
    return m_rect.top;
}

// ---- stage B ------------------------------------------------------------------------------------------------------
// a pose that changes nothing, used as the starting point of each step in ApproachTargetPose
static const char s_anyPose[16] = "XXXXXXXXXXXXXXX";  // 0x0043a60c
static char s_spriteExt[4] = "SPR";                   // 0x0043a620
static char s_attExt[4] = "ATT";                     // 0x0043a61c
static BodyData s_bodyData;                           // 0x0043e880 LoadBodyData's result
static LimbData s_limbData;                           // 0x0043e8f8 LoadLimbData's result
// Body part numbers used for files and images: 0 head, 1 body, 2..4 left thigh / shin / foot, 5..7 right thigh /
// shin / foot, 8 / 9 left upper / lower arm, 10 / 11 right upper / lower arm, 12 / 13 tail.
// Appearance gene regions: 0 head, 1 body, 2 legs, 3 arms, 4 tail.
static const int s_regionParts[5][6] = {             // 0x0043a578 the parts each appearance gene region sets
    {0, -1, -1, -1, -1, -1}, {1, -1, -1, -1, -1, -1}, {4, 3, 2, 7, 6, 5}, {9, 8, 11, 10, -1, -1}, {13, 12, -1, -1, -1, -1}};
// images per part: the head has 26 (views, expressions, closed eyes), every other part 10
static const BYTE s_partImages[14] = {26, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10};  // 0x0043a5f0
// 0x0043a4e0: the arm digit while reaching, by height row ((target y - body y) / 8 + 5, 0..9) and distance column
// (|dx| / 32, 0..3)
// Plain English: ApproachTargetPose uses this table for the HEAD digit (pose index 1) when the target pose says
// '?': the head tilts up or down to look at the target depending on its height and distance.
static const char s_reachDigits[10][4] = {
    {'3', '3', '3', '3'}, {'3', '3', '3', '2'}, {'3', '3', '2', '2'}, {'3', '2', '2', '2'}, {'2', '2', '2', '2'},
    {'1', '2', '2', '2'}, {'0', '1', '2', '2'}, {'0', '1', '1', '2'}, {'0', '0', '1', '1'}, {'0', '0', '1', '1'}};
// 0x0043a508: the direction and head digits when turning, by row (direction 2: 0, 3: 2, others 4; +1 with the head
// at '4' or more) and the wanted direction digit
static const char s_turnDigits[6][4][4] = {
    {"25", "24", "21", "24"}, {"05", "14", "21", "14"}, {"35", "34", "34", "31"},
    {"05", "14", "14", "31"}, {"05", "14", "21", "31"}, {"05", "14", "21", "31"}};

// Places every part. First every part picks its image for the current direction. Then, walking the planted leg's
// chain from the hip to the foot, it adds up the joint offsets to find where the body must be so that the foot
// end lands on (m_footX, m_footY). Then it hangs every chain from the body's attachment points, segment by
// segment, grows the bounding rectangle to cover each part, records where each chain ends, and finally sets the
// head's image (expression, eyes).
// 0x0042ce10
void Skeleton::UpdateGeometry()
{
    m_body->SetView(m_direction);
    int n = 6;
    Limb** chain = m_limbs;
    do {
        for (Limb* limb = *chain; limb != NULL; limb = limb->m_next) {
            limb->SetView(m_direction);
        }
        chain++;
        n--;
    } while (n != 0);

    // chain 1 (left leg) when foot 0 is down, chain 2 (right leg) when foot 1 is down
    int leg = 2 - (m_foot == 0);
    int dx = 0;
    int dy = 0;
    for (Limb* limb = m_limbs[leg]; limb != NULL; limb = limb->m_next) {
        int v = limb->m_view;
        dx = (dx - limb->m_data.startX[v]) + limb->m_data.endX[v];
        dy = (dy - limb->m_data.startY[v]) + limb->m_data.endY[v];
    }

    m_body->SetPosition((m_footX - m_body->m_data.x[leg][m_body->m_view]) - dx,
                        (m_footY - m_body->m_data.y[leg][m_body->m_view]) - dy);

    m_rect.left = m_body->m_x;
    m_rect.right = m_body->m_gallery->m_images[m_body->m_pose].m_width + m_body->m_x;
    m_rect.top = m_body->m_y;
    m_rect.bottom = m_body->m_gallery->m_images[m_body->m_pose].m_height + m_body->m_y;

    int i = 0;
    do {
        int x = m_body->m_data.x[i][m_body->m_view] + m_body->m_x;
        int y = m_body->m_data.y[i][m_body->m_view] + m_body->m_y;
        for (Limb* limb = m_limbs[i]; limb != NULL; limb = limb->m_next) {
            int v = limb->m_view;
            limb->SetPosition(x - limb->m_data.startX[v], y - limb->m_data.startY[v]);
            x = (x - limb->m_data.startX[v]) + limb->m_data.endX[v];
            y = (y - limb->m_data.startY[v]) + limb->m_data.endY[v];

            RECT r;
            r.left = limb->m_x;
            r.right = limb->m_gallery->m_images[limb->m_pose].m_width + limb->m_x;
            r.top = limb->m_y;
            r.bottom = limb->m_gallery->m_images[limb->m_pose].m_height + limb->m_y;

            RECT u;
            RECT* result = UnionWorldRect(&u, &m_rect, &r);
            m_rect.left = result->left;
            m_rect.top = result->top;
            m_rect.right = result->right;
            m_rect.bottom = result->bottom;
        }
        m_limbEndX[i] = x;
        m_limbEndY[i] = y;
        i++;
    } while (i < 6);

    m_limbs[0]->SetHeadPose(m_direction, m_expression, m_eyesOpen);
}

// Walking: if the free foot has swung below the floor (the bottom of the room limits), plant it there instead,
// swap feet, re-place the parts and play the footstep sound ('step', written backwards as a 4-character code).
// 0x0042d0f0
void Skeleton::ChangeFoot()
{
    int x;
    int y;
    if (m_foot == 0) {
        x = m_limbEndX[2];
        y = m_limbEndY[2];
    } else {
        x = m_limbEndX[1];
        y = m_limbEndY[1];
    }
    int bottom = m_limits.bottom;
    if (bottom < y) {
        m_footX = x;
        m_footY = bottom;
        m_foot = 1 - m_foot;
        UpdateGeometry();
        PlaySound(0x70657473, 0);
    }
}

// Keeps the skeleton horizontally inside its room limits by moving the planted foot: if it sticks out on the right
// it is pushed left (or vice versa) and m_atLimit is set so the creature knows it hit a wall; if it is wider than
// the room it is centred instead (and m_atLimit cleared). m_atLimit is never cleared here otherwise; Creature
// clears it after reading it.
// 0x0042d150
void Skeleton::KeepInLimits()
{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar5;

    iVar4 = 0;
    iVar1 = m_limits.right;
    iVar5 = m_rect.right;
    if (iVar1 < iVar5) {
        iVar2 = m_rect.left;
        iVar4 = iVar1 - iVar5;
        iVar3 = m_limits.left;
        m_atLimit = 1;
        if (iVar3 <= iVar2 + iVar4) goto done;
        iVar5 = (iVar3 - iVar2) - iVar5;
    }
    else {
        iVar2 = m_rect.left;
        iVar3 = m_limits.left;
        if (iVar3 <= iVar2) goto done;
        m_atLimit = 1;
        iVar4 = iVar3 - iVar2;
        if (iVar4 + iVar5 <= iVar1) goto done;
        iVar5 = iVar4 - iVar5;
    }
    m_atLimit = 0;
    iVar4 = (iVar5 + iVar1) / 2;
done:
    if (iVar4 != 0) {
        m_footX = m_footX + iVar4;
        UpdateGeometry();
    }
}

// One step of posing: every joint digit moves one notch towards the target pose (the direction and the head's
// "look at / away from the viewer" settings jump at once). A '?' / '!' direction turns towards / away from the
// target object, going through the intermediate turning poses of s_turnDigits (e.g. from facing right to facing
// left through facing the viewer); a '?' head looks at the target (s_reachDigits). Counts the changed digits in
// m_poseSteps, applies the new pose and redraws.
// 0x0042d2e0
void Skeleton::ApproachTargetPose()
{
    char target[16];
    char next[16];
    BOOL towards;

    memcpy(next, s_anyPose, 16);
    towards = FALSE;
    m_oldRect = m_rect;

    {
        UINT n = 0xffffffff;
        const char* p = m_targetPose;
        const char* q;
        char c;
        do {
            q = p;
            if (n == 0) {
                break;
            }
            n = n - 1;
            q = p + 1;
            c = *p;
            p = q;
        } while (c != '\0');
        UINT len = ~n;
        const char* src = q - len;
        char* dst = target;
        for (UINT k = len >> 2; k != 0; k = k - 1) {
            *(DWORD*)dst = *(const DWORD*)src;
            src = src + 4;
            dst = dst + 4;
        }
        for (UINT k = len & 3; k != 0; k = k - 1) {
            *dst = *src;
            src = src + 1;
            dst = dst + 1;
        }
    }

    // '?': face the target ('3' left if it is to the left, else '2' right); '!': face away from it
    if (target[0] == '?') {
        if (m_target == NULL) {
            target[0] = 'X';
        } else {
            towards = TRUE;
            target[0] = (m_targetX < m_footX) + '2';
        }
    } else if (target[0] == '!') {
        if (m_target == NULL) {
            target[0] = 'X';
        } else {
            target[0] = (m_footX <= m_targetX) + '2';
        }
    }

    // turning: look up the next direction / head digits for the current direction (row) and the wanted one; when
    // moving towards the target, face into the screen (0) / look away (5) rather than at the viewer if the
    // creature is in front of the target (higher plane)
    if (target[0] != 'X' && m_pose[0] != target[0]) {
        int row;
        if (m_direction == 2) {
            row = 0;
        } else if (m_direction == 3) {
            row = 2;
        } else {
            row = 4;
        }
        if (m_pose[1] > '3' && (row = row + 1, m_pose[1] == '4') && m_direction == 0) {
            target[0] = '2';
        }
        const char* digits = s_turnDigits[row][target[0] - '0'];
        target[0] = digits[0];
        target[1] = digits[1];
        if (towards) {
            if (target[0] == '1') {
                if (GetPlane() > m_target->GetPlane()) {
                    target[0] = '0';
                }
            }
            if (target[1] == '4') {
                if (GetPlane() > m_target->GetPlane()) {
                    target[1] = '5';
                }
            }
        }
    }

    // head '?': within 16 pixels look straight towards / away from the viewer depending on who is in front; further than
    // 4 columns of 32 pixels look ahead ('1'); otherwise tilt by the target's height (rows of 8 pixels) and distance
    if (target[1] == '?') {
        if (m_target == NULL) {
            target[1] = '1';
        } else {
            UINT diff = m_targetX - m_footX;
            UINT sign = (int)diff >> 0x1f;
            int d = (int)((diff ^ sign) - sign);
            if (d < 16) {
                target[1] = (GetPlane() > m_target->GetPlane()) + '4';
            } else {
                int column = (d + ((d >> 0x1f) & 0x1f)) >> 5;
                if (3 < column) {
                    target[1] = '1';
                } else {
                    int r = m_targetY - m_body->m_y;
                    r = ((r + ((r >> 0x1f) & 7)) >> 3) + 5;
                    if (r < 0) {
                        r = 0;
                    }
                    if (9 < r) {
                        r = 9;
                    }
                    target[1] = s_reachDigits[r][column];
                }
            }
        }
    }

    // step every other digit one notch towards the target
    next[0] = target[0];
    int i = 1;
    do {
        char c = target[i];
        if (c != 'X') {
            char p = m_pose[i];
            if (p < c) {
                p = p + 1;
            } else {
                if (p <= c) {
                    goto skip;
                }
                p = p - 1;
            }
            next[i] = p;
            m_poseSteps = m_poseSteps + 1;
        }
skip:
        i = i + 1;
        if (14 < i) {
            if (target[1] < '4') {
                if (m_pose[1] > '3' && target[1] < '4') {
                    next[1] = '1';
                }
            } else {
                next[1] = target[1];
            }
            ApplyPose(next);
            RedrawChanged();
            return;
        }
    } while (true);
}

// Deletes the creature's personal sprite file (####.SPR in the creature directory), e.g. when it is gone for good.
// 0x0042eb80
void Skeleton::DeleteSpriteFile()
{
    CFile::Remove(MakeFilePath(m_moniker, s_spriteExt, 4, TRUE));
}

// Finds the best available file for one body part: tries this sex first, then the other; for each, the wanted
// breed down to breed 0, and for each breed the wanted age down to age 0. The file name is a 4-character moniker
// made of: part letter ('A' + part), genus + 4 * sex digit, age digit, breed digit (e.g. "A002"). Both the local
// and the CD location are tried. Returns 0 if nothing was found.
// 0x0042dca0
DWORD Skeleton::FindPartFile(int part, int genus, int sex, int age, int breed, const char* ext, int dir)
{
    int pass = 0;
    do {
        int gender = sex - 1;
        if (pass != 0) {
            gender = 1 - (sex - 1);
        }
        int slot = genus + gender * 4;
        for (int b = breed; b >= 0; b--) {
            if (age >= 0) {
                int a = age;
                do {
                    DWORD moniker = (DWORD)((a + 0x30) * 0x10000) |
                                    (((DWORD)((b + 0x30) * 0x10000) | (DWORD)(slot + 0x30)) << 8) |
                                    (DWORD)(part + 0x41);
                    if (LocateFile(MakeFilePath(moniker, ext, dir, TRUE), TRUE) != NULL) {
                        return moniker;
                    }
                    if (LocateFile(MakeFilePath(moniker, ext, dir, FALSE), TRUE) != NULL) {
                        return moniker;
                    }
                    a--;
                } while (a >= 0);
            }
        }
        pass++;
    } while (pass < 2);
    return 0;
}

// Reads the body's attachment (.ATT) file: 10 lines (one per image), each with 6 x,y pairs (head, left leg, right
// leg, left arm, right arm, tail), into the static s_bodyData (so the result is only valid until the next call).
// REVIEW-BUG R-GB-28: there is no check that the file was found or opened (FindPartFile may return 0). If it
// was not, every `in >> x` fails and leaves x and y unset, so the body's joint table is filled with leftover
// stack values and the creature is drawn in pieces. LoadLimbData below has the same problem.
// 0x0042ddc0
BodyData* Skeleton::LoadBodyData(int part, int genus, int sex, int age, int breed)
{
    DWORD moniker = FindPartFile(part, genus, sex, age, breed, s_attExt, 6);
    ifstream in(MakeFilePath(moniker, s_attExt, 6, IsFileLocal(moniker, s_attExt, 6, TRUE)));
    int pose = 0;
    do {
        int j = 6;
        BYTE* dst = (BYTE*)&s_bodyData + pose;
        do {
            int x;
            int y;
            istream& stream = in.operator>>(x);
            stream.operator>>(y);
            j--;
            dst[0] = (BYTE)x;
            dst[0x3c] = (BYTE)y;
            dst += 10;
        } while (j != 0);
        pose++;
    } while (pose < 10);
    return &s_bodyData;
}

// Reads a limb segment's .ATT file: 10 lines of start x, start y, end x, end y, into the static s_limbData
// (valid until the next call). Same missing-file problem as LoadBodyData (R-GB-28).
// 0x0042dec0
LimbData* Skeleton::LoadLimbData(int part, int genus, int sex, int age, int breed)
{
    DWORD moniker = FindPartFile(part, genus, sex, age, breed, s_attExt, 6);
    ifstream in(MakeFilePath(moniker, s_attExt, 6, IsFileLocal(moniker, s_attExt, 6, TRUE)));
    for (int pose = 0; pose < 10; pose++) {
        int sx, sy, ex, ey;
        in >> sx >> sy >> ex >> ey;
        s_limbData.startX[pose] = (BYTE)sx;
        s_limbData.startY[pose] = (BYTE)sy;
        s_limbData.endX[pose] = (BYTE)ex;
        s_limbData.endY[pose] = (BYTE)ey;
    }
    return &s_limbData;
}

// Builds the creature's appearance from its genome:
//  1. the genus gene gives the genus (norn, grendel, ettin, ...) and the parents' monikers; the classifier is set;
//  2. appearance genes choose a breed (0..9) for each body region; a tail gene adds the two tail parts;
//  3. a personal sprite file ####.SPR is written: a header (image count, then offset / width / height per image)
//     followed by the pixels of every part, recoloured by the tint table made from the averaged pigment genes
//     (red, green, blue) and pigment-bleed genes (rotation, swap);
//  4. the Body and the limb chains are created from that sprite file and their .ATT joint files, on a free plane,
//     and the current pose is applied.
// 0x0042e060
void Skeleton::BuildFromGenome(CGenome* genome, int age)
{
    int breeds[14];
    int tails = 0;
    int totalImages = 0;
    BYTE genus = 0;
    memset(breeds, 0, sizeof(breeds));

    CGallery::CloseFiles();
    DestroyParts();
    genome->Rewind();
    // gene type 2 (creature), subtype 1: genus (and the parents' monikers); the last one found wins
    while (genome->FindNextGene(2, 1, 7, 1)) {
        genus = (BYTE)genome->ReadClamped(0, 3);
        m_value4c = genome->ReadDword();
        m_value50 = genome->ReadDword();
    }
    int sex = (BYTE)genome->m_sex;
    // classifier = family 4 (creatures), genus + 1, species = sex
    m_classifier = (sex | 0x40000) << 8 | (genus + 1) << 16;

    genome->Rewind();
    // subtype 2: appearance genes (region, breed)
    while (genome->FindNextGene(2, 2, 7, 1)) {
        int region = genome->ReadClamped(0, 4);
        int breed = genome->ReadClamped(0, 9);
        for (int k = 0; k < 6; k++) {
            int part = s_regionParts[region][k];
            if (part == -1) {
                break;
            }
            breeds[part] = breed;
        }
        if (region == 4) {
            tails++;
        }
    }

    int parts = tails ? 14 : 12;
    for (int i = 0; i < parts; i++) {
        totalImages += s_partImages[i];
    }

    int imageCount = 0;
    int dataOffset = 0;
    // header: 8 bytes per image (4-byte file offset, 2-byte width, 2-byte height); the +100 is slack for the 2 extra
    // bytes the height store writes past each entry (see below).
    int headerSize = totalImages * 8 + 2;
    BYTE* header = new BYTE[headerSize + 100];
    int* entry = (int*)header;

    CFile file(MakeFilePath(genome->m_moniker, s_spriteExt, 4, TRUE), CFile::modeCreate | CFile::modeWrite);
    // write a placeholder count and header now; both are rewritten with the real values at the end
    // REVIEW-BUG R-GB-29: headerSize already includes 2 bytes for the image count, but the count is written separately
    // as well, so the pixel data really starts at file offset headerSize + 2 while every image's offset below says
    // headerSize + dataOffset. Each image is therefore read starting 2 bytes early: it is shifted by 2 pixels, taking
    // its first 2 pixels from the previous image (or the header) and losing its last 2. Usually invisible because the
    // sprites' edges are transparent.
    file.Write(&imageCount, 2);
    file.Write(header, headerSize);

    int sums[3];
    int counts[3];
    sums[0] = sums[1] = sums[2] = 0;
    counts[0] = counts[1] = counts[2] = 0;
    BYTE rotation = 0x80;
    BYTE swap = 0x80;

    genome->Rewind();
    // subtype 6: pigment genes (channel 0 red / 1 green / 2 blue, amount); the extended (gext) form also carries the
    // pigment-bleed rotation and swap, each blended 50/50 with the value so far
    while (genome->FindNextGene(2, 6, 7, 1)) {
        int channel = genome->ReadClamped(0, 2);
        int value = genome->ReadClamped(0, 0xff);
        sums[channel] = sums[channel] + value;
        counts[channel] = counts[channel] + 1;
        if (genome->IsGext()) {
            rotation = (BYTE)(int)(genome->ReadClamped(0, 0xff) * 0.5 + rotation * 0.5);
            swap = (BYTE)(int)(genome->ReadClamped(0, 0xff) * 0.5 + swap * 0.5);
        }
    }

    BYTE tint[3];
    for (int c = 0; c < 3; c++) {
        if (counts[c] < 1) {
            tint[c] = 0x80;
        } else {
            tint[c] = (BYTE)(sums[c] / counts[c]);
        }
    }

    struct {
        BYTE table[256];
        int bases[14];
    } remap;
    g_tintPalette.MakeTintTable(remap.table, tint[0], tint[1], tint[2], rotation, swap);

    // copy every part's images, recoloured, into the personal sprite file; remap.bases[part] = the index of the
    // part's first image in that file
    for (int part = 0; part < parts; part++) {
        DWORD fileId = FindPartFile(part, genus, sex, age, breeds[part], s_spriteExt, 4);
        CGallery* gallery = CGallery::Get(fileId, 0, s_partImages[part], FALSE);
        remap.bases[part] = imageCount;
        gallery->Remap(remap.table);
        for (int i = 0; i < gallery->m_count; i++) {
            int height = gallery->m_images[i].m_height;
            int width = gallery->m_images[i].m_width;
            entry[0] = headerSize + dataOffset;
            entry[1] = width;
            // stores 4 bytes at entry + 6: the 2-byte height plus 2 bytes of the next entry (overwritten by it)
            *(int*)((BYTE*)entry + 6) = height;
            entry += 2;
            file.Write(gallery->m_images[i].Touch(), height * width);
            dataOffset += height * width;
            imageCount++;
        }
        gallery->Release();
    }

    file.SeekToBegin();
    file.Write(&imageCount, 2);
    file.Write(header, headerSize);
    file.Close();
    operator delete(header);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor

    // open the new sprite file as the creature's gallery and create the parts from it
    m_gallery = CGallery::Get(genome->m_moniker, 0, totalImages, FALSE);
    m_value7a = ChooseFreePlane();

    m_body = new Body(LoadBodyData(1, genus, sex, age, breeds[1]), m_gallery, (BYTE)remap.bases[1], m_value7a);

    m_limbs[0] = new Limb(NULL, LoadLimbData(0, genus, sex, age, breeds[0]), m_gallery, (BYTE)remap.bases[0]);

    // chains are built from their far end: right leg = thigh 5 -> shin 6 -> foot 7; left leg = 2 -> 3 -> 4
    Limb* l7 = new Limb(NULL, LoadLimbData(7, genus, sex, age, breeds[7]), m_gallery, (BYTE)remap.bases[7]);
    Limb* l6 = new Limb(l7, LoadLimbData(6, genus, sex, age, breeds[6]), m_gallery, (BYTE)remap.bases[6]);
    m_limbs[2] = new Limb(l6, LoadLimbData(5, genus, sex, age, breeds[5]), m_gallery, (BYTE)remap.bases[5]);

    Limb* l4 = new Limb(NULL, LoadLimbData(4, genus, sex, age, breeds[4]), m_gallery, (BYTE)remap.bases[4]);
    Limb* l3 = new Limb(l4, LoadLimbData(3, genus, sex, age, breeds[3]), m_gallery, (BYTE)remap.bases[3]);
    m_limbs[1] = new Limb(l3, LoadLimbData(2, genus, sex, age, breeds[2]), m_gallery, (BYTE)remap.bases[2]);

    // arms: left = upper 8 -> lower 9, right = 10 -> 11; tail = 13 -> 12
    Limb* l9 = new Limb(NULL, LoadLimbData(9, genus, sex, age, breeds[9]), m_gallery, (BYTE)remap.bases[9]);
    m_limbs[3] = new Limb(l9, LoadLimbData(8, genus, sex, age, breeds[8]), m_gallery, (BYTE)remap.bases[8]);

    Limb* l11 = new Limb(NULL, LoadLimbData(11, genus, sex, age, breeds[11]), m_gallery, (BYTE)remap.bases[11]);
    m_limbs[4] = new Limb(l11, LoadLimbData(10, genus, sex, age, breeds[10]), m_gallery, (BYTE)remap.bases[10]);

    if (tails) {
        Limb* l12 = new Limb(NULL, LoadLimbData(12, genus, sex, age, breeds[12]), m_gallery, (BYTE)remap.bases[12]);
        m_limbs[5] = new Limb(l12, LoadLimbData(13, genus, sex, age, breeds[13]), m_gallery, (BYTE)remap.bases[13]);
    }

    ApplyPose(m_pose);
}

// Saves / loads the skeleton after the Object data: genome moniker, the two parent monikers (ints), the body and
// the six limb chains (MFC object references), direction, planted foot (bytes), foot x, y, normal plane (ints),
// the current pose (string), expression, eyes open, asleep (bytes), the 100 stored poses and the 8 gaits
// (strings). On loading the target pose is set to the current pose and the parts are re-arranged.
// The strings are copied into fixed-size arrays (16 / 18 bytes) without a length check, so only a damaged save
// file could overflow them.
// 0x0042c7a0
void Skeleton::Serialize(CArchive& ar)
{
    CString string;

    Object::Serialize(ar);
    if (ar.IsStoring()) {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_moniker;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = m_value4c;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = m_value50;
        ar.m_lpBufCur += 4;
        ar.WriteObject(m_body);
        for (int i = 0; i < 6; i++) {
            ar.WriteObject(m_limbs[i]);
        }
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = m_direction;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = m_foot;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = m_footX;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = m_footY;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.Flush();
        *(int*)ar.m_lpBufCur = m_value7a;
        ar.m_lpBufCur += 4;
        ar << CString(m_pose);
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = m_expression;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = m_eyesOpen;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.Flush();
        *(BYTE*)ar.m_lpBufCur = m_value115;
        ar.m_lpBufCur += 1;
        for (int i = 0; i < 100; i++) {
            ar << CString(m_poses[i]);
        }
        for (int i = 0; i < 8; i++) {
            ar << CString(m_gaits[i]);
        }
    } else {
        const char* src;
        const char* end;
        char* dst;
        UINT n;
        UINT len;
        char c;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_moniker = *(DWORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_value4c = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_value50 = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        ar >> m_body;
        for (int i = 0; i < 6; i++) {
            ar >> m_limbs[i];
        }
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_direction = *(BYTE*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_foot = *(BYTE*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_footX = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_footY = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_value7a = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        ar >> string;
        src = string;
        len = 0xffffffff;
        do {
            end = src;
            if (len == 0) break;
            len = len - 1;
            end = src + 1;
            c = *src;
            src = end;
        } while (c != '\0');
        len = ~len;
        src = end - len;
        dst = m_pose;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }

        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_expression = *(BYTE*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_eyesOpen = *(BYTE*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;
        if (ar.m_lpBufCur + 1 > ar.m_lpBufMax) ar.FillBuffer(1 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        m_value115 = *(BYTE*)ar.m_lpBufCur;
        ar.m_lpBufCur += 1;

        char (*pose)[16] = m_poses;
        for (int i = 100; i != 0; i--) {
            ar >> string;
            src = string;
            len = 0xffffffff;
            do {
                end = src;
                if (len == 0) break;
                len = len - 1;
                end = src + 1;
                c = *src;
                src = end;
            } while (c != '\0');
            len = ~len;
            src = end - len;
            dst = *pose;
            for (n = len >> 2; n != 0; n--) {
                *(DWORD*)dst = *(const DWORD*)src;
                src += 4;
                dst += 4;
            }
            pose++;
            for (n = len & 3; n != 0; n--) {
                *dst = *src;
                src++;
                dst++;
            }
        }

        char (*gait)[18] = m_gaits;
        for (int i = 8; i != 0; i--) {
            ar >> string;
            src = string;
            len = 0xffffffff;
            do {
                end = src;
                if (len == 0) break;
                len = len - 1;
                end = src + 1;
                c = *src;
                src = end;
            } while (c != '\0');
            len = ~len;
            src = end - len;
            dst = *gait;
            for (n = len >> 2; n != 0; n--) {
                *(DWORD*)dst = *(const DWORD*)src;
                src += 4;
                dst += 4;
            }
            gait++;
            for (n = len & 3; n != 0; n--) {
                *dst = *src;
                src++;
                dst++;
            }
        }

        src = m_pose;
        len = 0xffffffff;
        do {
            end = src;
            if (len == 0) break;
            len = len - 1;
            end = src + 1;
            c = *src;
            src = end;
        } while (c != '\0');
        len = ~len;
        src = end - len;
        dst = m_targetPose;
        for (n = len >> 2; n != 0; n--) {
            *(DWORD*)dst = *(const DWORD*)src;
            src += 4;
            dst += 4;
        }
        for (n = len & 3; n != 0; n--) {
            *dst = *src;
            src++;
            dst++;
        }
        Arrange();
    }
}
