// ---- Overview (plain English) ----
// The event bar under the world (see eventbar.h). Scripts add and remove "alert"
// objects (CAOS EVNT / RMEV); each alert shows as a pane whose text says whether it
// is a live creature, a dead creature or another object. Double-clicking an alert
// scrolls the view to that object and, for a creature, selects it (and may open
// a kit, see OnLButtonDblClk). The health and score panes are refreshed by
// overwriting the digits at the end of the pane's text.
// "Creature" test used throughout: the top byte of an object's classifier is its
// family, and family 4 means creature.
// Creatures.exe (Creatures 1) event bar (reconstruction). Class declaration: src/eventbar.h.
// IMPLEMENT_SERIAL(CEventBar, CStatusBar, 1) and its message map expanded (MFC 4.0, _AFXDLL). Compiler-generated, not
// reconstructed as source: 0x00406280 / 0x00406290 the AFX_CLASSINIT initializer (static object below), 0x00406320
// scalar deleting destructor (the destructor is implicit) and the EH funclets.
#include <windows.h>
#include "eventbar.h"
#include "display.h"
#include "sfcdoc.h"
#include "creature.h"
#include "biochemistry.h"
#include "score.h"
#include "object.h"

// RE_CLASS(CEventBar)
// RE_HOOK(GetMessageMap, 0x004061f0)
// RE_HOOK(CreateObject, 0x00406200)
// RE_HOOK(GetRuntimeClass, 0x004062a0)
// RE_HOOK(CEventBar, 0x004062b0)
// RE_HOOK(AddObject, 0x00406390)
// RE_HOOK(RemoveObject, 0x00406410)
// RE_HOOK(UpdatePanes, 0x00406550)
// RE_HOOK(UpdateFigures, 0x00406670)
// RE_HOOK(OnLButtonDblClk, 0x00406830)
// RE_HOOK(Serialize, 0x00406a20)

// MFC run-time type info: the base class of CEventBar is CStatusBar.
static CRuntimeClass* __stdcall CEventBar_GetBaseClass()  // 0x00406270
{
    return RUNTIME_CLASS(CStatusBar);
}

// Class descriptor MFC uses to recreate the event bar by name (schema 1).
const CRuntimeClass CEventBar::classCEventBar = {"CEventBar", sizeof(CEventBar), 1, &CEventBar::CreateObject, &CEventBar_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CEventBar(RUNTIME_CLASS(CEventBar));

// MFC plumbing: unhandled messages go on to the plain status bar handlers.
static const AFX_MSGMAP* __stdcall CEventBar_GetBaseMessageMap()  // 0x004061e0
{
    return &CStatusBar::messageMap;
}

// Message table: only the double click is handled here.
// 0x00432b20
static const AFX_MSGMAP_ENTRY CEventBar_messageEntries[] = {
    {WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_vwp, (AFX_PMSG)(void (CCmdTarget::*)(UINT, CPoint))&CEventBar::OnLButtonDblClk},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CEventBar::messageMap = {&CEventBar_GetBaseMessageMap, CEventBar_messageEntries};

// MFC plumbing: returns this class's message table.
// 0x004061f0
const AFX_MSGMAP* CEventBar::GetMessageMap() const
{
    return &CEventBar::messageMap;
}

// Factory used by MFC.
// 0x00406200
CObject* __stdcall CEventBar::CreateObject()
{
    return new CEventBar;
}

// Returns the class descriptor above.
// 0x004062a0
CRuntimeClass* CEventBar::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CEventBar::classCEventBar;
}

// Registers this as the one global event bar, with no alerts.
// 0x004062b0
CEventBar::CEventBar()
{
    g_eventBar = this;
    m_count = 0;
}

// Adds an alert for object (CAOS EVNT). If it is already shown, just refreshes the
// panes. If all four panes are full, the oldest alert is removed first.
// REVIEW-BUG R-GE-18: the object is not checked. A script that passes 0 (e.g. EVNT
// with no valid target) stores a NULL entry, and UpdatePanes then reads its
// classifier through the NULL pointer and the game crashes.
// 0x00406390
void CEventBar::AddObject(Object* object)
{
    int i = 0;
    int count = m_count;
    if (0 < count) {
        Object** p = m_objects;
        do {
            if (*p == object) {
                UpdatePanes();
                return;
            }
            p++;
            i++;
        } while (i < count);
    }
    if (count == 4) {
        RemoveObject(m_objects[0], TRUE);
    }
    m_objects[m_count] = object;
    m_count = m_count + 1;
    UpdatePanes();
}

// Removes object's alert if it is shown and closes the gap (later alerts move down
// one place). With notify, when the object is a dead creature, its moniker is queued
// for the kit in slot 9 (the document's m_list54), the kit is told, and the view
// stops following. (The loop keeps going after a match; an object can only be in
// the list once, so this changes nothing.)
// 0x00406410
void CEventBar::RemoveObject(Object* object, BOOL notify)
{
    int found = -1;
    int i = 0;
    if (0 < m_count) {
        do {
            if (m_objects[i] == object) {
                found = i;
                if (notify != 0 && (object->m_classifier & 0xff000000) == 0x04000000 && ((Creature*)object)->m_dead != 0) {
                    g_doc->AddToList54((void*)((Creature*)object)->m_moniker);
                    g_doc->NotifyList54();
                    g_view->SuspendFollowing(TRUE);
                }
            }
            i++;
        } while (i < m_count);
    }
    if (found != -1) {
        if (found < m_count - 1) {
            do {
                found++;
                m_objects[found - 1] = m_objects[found];
            } while (found < m_count - 1);
        }
        m_count--;
        UpdatePanes();
    }
}

// The ids of the 8 panes; their text comes from the string table under these ids.
UINT g_indicators[8];  // 0x0043b3a0

// Sets up the 8 panes (called from CMainFrame::OnCreate): pane 0 the normal help
// text, 1..4 alerts (string 0xef1b), 5 spacer (0xef21, greyed out with no border),
// 6 health (0xef1a), 7 score (0xef19).
// 0x004064e0
void CEventBar::InitPanes()
{
    g_indicators[0] = ID_SEPARATOR;
    g_indicators[1] = 0xef1b;
    g_indicators[2] = 0xef1b;
    g_indicators[3] = 0xef1b;
    g_indicators[4] = 0xef1b;
    g_indicators[5] = 0xef21;
    g_indicators[6] = 0xef1a;
    g_indicators[7] = 0xef19;
    SetIndicators(g_indicators, 8);
    SetPaneStyle(5, SBPS_DISABLED | SBPS_NOBORDERS);
}

// Refreshes the alert panes: alert i shows in pane 4 - i (the oldest in pane 4, the
// newer ones further left). Text: string 0xef1b for a dead creature, 0xef1c for a live
// one, 0xef1d for anything else. Unused alert panes are greyed out and borderless,
// and so is the health pane when no creature is selected. Then the figures.
// 0x00406550
void CEventBar::UpdatePanes()
{
    CString text;

    for (int i = 0; i < m_count; i++) {
        UINT id;
        if ((m_objects[i]->m_classifier & 0xff000000) == 0x04000000) {
// m_dead == 0 adds 1: live creature 0xef1c, dead creature 0xef1b.
            id = (((Creature*)m_objects[i])->m_dead == 0) + 0xef1b;
        } else {
            id = 0xef1d;
        }
        text.LoadString(id);
        SetPaneText(4 - i, text, TRUE);
        SetPaneStyle(4 - i, 0);
    }

    for (int i = m_count; i < 4; i++) {
        SetPaneStyle(4 - i, SBPS_DISABLED | SBPS_NOBORDERS);
    }

    if (g_pointer == NULL) {
        SetPaneStyle(6, SBPS_DISABLED | SBPS_NOBORDERS);
    } else {
        SetPaneStyle(6, 0);
    }

    UpdateFigures();
    InvalidateRect(m_hWnd, NULL, TRUE);
}

// Rewrites the digits at the end of the health and score panes in place.
// Health: chemical 59 (the creature's health chemical, 0..255) as a percentage,
// 0 for a dead creature, written as 3 right-aligned characters before the last one
// (the pane text ends with e.g. "%"). Score: eggs laid * 256 + population sum
// (see score.h), capped at 99999, written as the last 6 characters, right-aligned
// with leading spaces. Assumes the pane texts are long enough (4 and 6 characters).
// 0x00406670
void CEventBar::UpdateFigures()
{
    CString text;

    if (g_pointer != NULL) {
        GetPaneText(6, text);
        UINT health = ((UINT)((Creature*)g_pointer)->m_biochemistry->m_chemicals[59].m_concentration * 100) / 255;
        if (((Creature*)g_pointer)->m_dead != 0) {
            health = 0;
        }
        int length = text.GetLength();
        text.SetAt(length - 2, (char)(health % 10) + '0');
        char c;
        if (health < 10) {
            c = ' ';
        } else {
            c = (char)((health / 10) % 10) + '0';
        }
        text.SetAt(length - 3, c);
        if (health < 100) {
            c = ' ';
        } else {
            c = (char)((health / 100) % 10) + '0';
        }
        text.SetAt(length - 4, c);
        SetPaneText(6, text, TRUE);
    }

    GetPaneText(7, text);
    int high = theScore->Get(1);
    int low = theScore->Get(4);
    int score = high * 0x100 + low;
    if (99999 < score) {
        score = 99999;
    }
    int digit = 0;
    int position = text.GetLength();
    do {
        position--;
        char ch;
        if (score == 0) {
            if (digit == 0) {
                ch = '0';
            } else {
                ch = ' ';
            }
        } else {
            ch = (char)(score % 10) + '0';
        }
        text.SetAt(position, ch);
        score = score / 10;
        digit++;
    } while (digit < 6);
    SetPaneText(7, text, TRUE);
}

// Double click on the bar: finds which alert pane was clicked and scrolls the view
// so that object is in the centre. For a creature: selects it; if it is alive and
// still has the default "unnamed" name (string 0xef1f), opens the kit in slot 2 so
// the player can name it; if it is dead, tells the kit in slot 9 about it. Then the
// creature's alert is removed. For other objects, view-following is turned back on.
// 0x00406830
void CEventBar::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    int i = 0;
    if (0 < m_count) {
        do {
            RECT rect;
            GetItemRect(4 - i, &rect);
            if (PtInRect(&rect, point)) {
                int x = m_objects[i]->GetX();
                int y = m_objects[i]->GetY();
                CWorldWnd* world = g_view->m_worldWnd;
// (left - right) / 2 is minus half the view width: put x in the middle.
                world->ScrollTo(x + (world->m_viewRect.left - world->m_viewRect.right) / 2,
                                (world->m_viewRect.top - world->m_viewRect.bottom) / 2 + y);
                Object* object = m_objects[i];
                if ((object->m_classifier & 0xff000000) == 0x04000000) {
                    Creature* creature = (Creature*)object;
                    g_doc->SelectCreature(creature, TRUE);
                    if (creature->m_dead == 0) {
                        CString name((LPCSTR)creature->m_register.m_strings[1]);  // xpvalidate F13: the original pushes m_pchData ([esi+0x807]) and calls CString(LPCSTR) (MFC40 #483, 0x40695a), not the copy constructor
                        CString unnamed;
                        unnamed.LoadString(0xef1f);
                        if (_mbscmp((const unsigned char*)(LPCSTR)name,
                                    (const unsigned char*)(LPCSTR)unnamed) == 0 &&
                            g_mainFrame->m_applets[2].m_dispatch.m_lpDispatch == NULL) {
                            ConnectApplet(NULL, 0, 2);
                        }
                    } else {
                        creature->NotifyApplet();
                        g_doc->NotifyList54();
                    }
                    RemoveObject(m_objects[i], FALSE);
                } else {
                    g_view->SuspendFollowing(FALSE);
                }
                break;
            }
            i++;
        } while (i < m_count);
    }
}

// Save/load. File layout: int count, count object references (MFC WriteObject /
// ReadObject, so each object is stored once and shared), int m_value94,
// int m_value98. The ints use MFC's inline buffer code written out.
// REVIEW-BUG R-GE-17: on loading, count is not checked against the 4 slots: a
// damaged world file with a bigger count overwrites the members after m_objects
// (and beyond).
// 0x00406a20
void CEventBar::Serialize(CArchive& ar)
{
    if (!ar.IsStoring()) {
        int i = 0;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_count = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        if (0 < m_count) {
            Object** p = m_objects;
            do {
                i++;
                ar >> *p;
                p++;
            } while (i < m_count);
        }
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_value94 = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_value98 = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;
        return;
    }
    int value = m_count;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
        ar.Flush();
    }
    int i = 0;
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;
    if (0 < m_count) {
        Object** p = m_objects;
        do {
            Object* object = *p;
            p++;
            i++;
            ar.WriteObject(object);
        } while (i < m_count);
    }
    value = m_value94;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;
    value = m_value98;
    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
        ar.Flush();
    }
    *(int*)ar.m_lpBufCur = value;
    ar.m_lpBufCur += 4;
}
