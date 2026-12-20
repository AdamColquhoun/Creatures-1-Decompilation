// ---- Overview (plain English) ----
// The status bar at the bottom of the game window, used as an "event bar". It has
// 8 panes: 0 the usual menu-help text; 1..4 up to four alerts that scripts post with
// the CAOS command EVNT ("a creature died", "an egg is ready", ...; double-click one
// to scroll the view to it); 5 an empty spacer; 6 the selected creature's health in
// percent; 7 the score. The alerts are saved with the world.
// Creatures.exe (Creatures 1) event bar (reconstruction): the single CEventBar (g_eventBar) is the status bar under the
// world. Panes 1-4 show up to 4 objects that need attention (CAOS adds them: a creature that died, ...); double-
// clicking one scrolls the view to it. Pane 6 shows the selected creature's health (chemical 59), pane 7 the score.
// Members are in src/eventbar.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class Object;

// The event bar (status bar) with its list of up to four alert objects.
class CEventBar : public CStatusBar {  // 0x9c bytes, vtable 0x00432b50, CRuntimeClass 0x00438da8 (schema 1)
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();          // 0x00406200
    static const CRuntimeClass classCEventBar;         // 0x00438da8 (its _GetBaseClass, 0x00406270, returns RUNTIME_CLASS(CStatusBar))
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004062a0

    int m_count;            // +0x80 objects in the panes (0..4)
    Object* m_objects[4];   // +0x84 the oldest first; object i shows in pane 4 - i
    int m_value94;          // +0x94 (saved, not used here)
    int m_value98;          // +0x98 (saved, not used here)

    CEventBar();                                       // 0x004062b0 sets g_eventBar (the destructor is implicit: scalar deleting destructor 0x00406320)
    virtual void Serialize(CArchive& ar);              // vtable +0x08, 0x00406a20
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004061f0

    void AddObject(Object* object);                    // 0x00406390 (CAOS) shows it, dropping the oldest when all 4 panes are used
    void RemoveObject(Object* object, BOOL notify);    // 0x00406410 notify: a dead creature goes to the document's list first
    void UpdatePanes();                                // 0x00406550 the object panes' texts and styles
    void UpdateFigures();                              // 0x00406670 the health (pane 6) and score (pane 7) digits
    void OnLButtonDblClk(UINT nFlags, CPoint point);   // 0x00406830 WM_LBUTTONDBLCLK
    void InitPanes();                                  // 0x004064e0 fills g_indicators, SetIndicators(8), pane 5 disabled without borders (CMainFrame::OnCreate)

    static const AFX_MSGMAP messageMap;                // 0x00432b18
};
#ifdef _MSC_VER
VALIDATE_SIZE(CEventBar, 0x9c);
VALIDATE_OFFSET(CEventBar, m_count, 0x80);
#endif
extern CEventBar* g_eventBar;  // 0x0043a154
extern UINT g_indicators[8];   // 0x0043b3a0 the pane ids, filled by InitPanes
