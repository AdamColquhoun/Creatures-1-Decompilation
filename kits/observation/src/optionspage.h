// ---- Overview (plain English) ----
// The "Options" tab of the Observation Kit: alert check boxes, warn level, always-on-top, About and
// Close. Keeps its own copy of the alert settings, which the creature list reads. See
// optionspage.cpp.
// observation.exe (Creatures 1 applet "Observation Kit") alert options page (reconstruction; members in src/optionspage.cpp): COptionsPage,
// the third page of the main window COverviewSheet (its constructor makes it with new 0x12c; OpenLink adds it and calls Setup;
// OnPauseChange calls TogglePause): dialog template IDD 0x8f "Optionen" / "Options" with the four alert check boxes (0x3ef the life force
// warning, 0x3f0 pregnancy, 0x3f1 birth, 0x3f2 the message box), the warn level field 0x3f4 (a CNumEdit, digits only) with its spin
// button 0x3f3 (0..99), "Always On Top" 0x3ee and the buttons "About" 0x3f5 / "Close" 0x3f6. The page keeps its own copy of the sheet's
// five alert options and writes them back (COverviewSheet::SetOptions) whenever one changes, on WM_DESTROY, on leaving the page and on
// "Close"; CDetailsPage 0x00405b00 reads them through the four getters and GetWarnLevel.
// FULL DECLARATION (tick 10 prep, queue 10; the minimal ticks 5-6 one, constructor / destructor / Setup / TogglePause only, is in
// archive/backups/src.pre-g10/). IMPLEMENT_DYNCREATE(COptionsPage, CPropertyPage) and the message map are written out in
// src/optionspage.cpp. Invented names: every member function except the MFC overrides (Setup / TogglePause: provisional since ticks 5-6)
// and every data member.
#pragma once
#include "mfc_app.h"
#include "numedit.h"
#include "layout_check.h"

class COverviewSheet;  // src/overviewsheet.h

// The options page. m_sheet is the main window; the BOOL members mirror the check boxes;
// m_warnEdit / m_spin are the warn-level field and its spin button; m_dialogReady tells whether the
// page window exists yet (only then is the warn level read from the field).
class COptionsPage : public CPropertyPage {  // 0x12c bytes, vtable 0x004080e0 (61 slots), CRuntimeClass 0x0040a050 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCOptionsPage;      // 0x0040a050 (its _GetBaseClass, 0x00401070, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00401000
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004010a0

    enum { IDD = 0x8f };                               // the dialog template
    COptionsPage();                                    // 0x004010b0 (CPropertyPage(0x8f, 0), the spin button and edit members)
    virtual ~COptionsPage();                           // 0x004011c0 (scalar deleting destructor 0x004011a0, vtable +0x04; empty body)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004012f0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00401250
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00401560
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00401700

    // message handlers (message map 0x00408000, entries 0x00408008, in this order)
    void OnCloseButton();                              // 0x00401300 ON_COMMAND 0x3f6 "Close": SetOptions, then the sheet closes
    void OnAlwaysOnTop();                              // 0x00401340 ON_COMMAND 0x3ee "Always On Top"
    void OnAbout();                                    // 0x00401370 ON_COMMAND 0x3f5 "About": the CVersionDlg box
    void OnAlertNearDeath();                           // 0x00401620 ON_COMMAND 0x3ef (the life force warning; a tail jump to SaveOptions)
    void OnAlertOnBirth();                             // 0x00401640 ON_COMMAND 0x3f1
    void OnMessageBox();                               // 0x00401660 ON_COMMAND 0x3f2
    void OnAlertOnPregnancy();                         // 0x00401680 ON_COMMAND 0x3f0
    void OnDestroy();                                  // 0x004016a0 ON_WM_DESTROY

    // stores sheet (+0x8c), clears m_dialogReady, then m_onTop = sheet->GetOnTop() and m_paused = sheet->IsPaused() (caller
    // COverviewSheet::OpenLink)
    void Setup(COverviewSheet* sheet);                 // 0x00401440 (ret 4)
    int GetWarnLevel();                                // 0x00401480 the edit field's number once the dialog exists, else the sheet's
    BOOL GetAlertNearDeath();                          // 0x00401520 (callers: CDetailsPage 0x00405b00)
    BOOL GetAlertOnPregnancy();                        // 0x00401530
    BOOL GetAlertOnBirth();                            // 0x00401540
    BOOL GetMessageBox();                              // 0x00401550
    void SaveOptions();                                // 0x004016c0 m_sheet->SetOptions(the four flags, GetWarnLevel())
    void TogglePause();                                // 0x00401720 m_paused = !m_paused (caller COverviewSheet::OnPauseChange)

    static const AFX_MSGMAP messageMap;                // 0x00408000

    COverviewSheet* m_sheet;   // +0x8c (Setup; NOT initialised by the constructor)
    BOOL m_paused;             // +0x90 (constructor 0; Setup = sheet->IsPaused(); TogglePause; read by nothing in this file)
    BOOL m_dialogReady;        // +0x94 (Setup 0, OnInitDialog 1; NOT initialised by the constructor): GetWarnLevel reads the edit field
    CSpinButtonCtrl m_spin;    // +0x98 control 0x3f3 (DDX_Control; OnInitDialog: SetRange(0, 99))
    BOOL m_onTop;              // +0xd8 check 0x3ee (constructor 1; Setup = sheet->GetOnTop(); OnAlwaysOnTop toggles it)
    CNumEdit m_warnEdit;       // +0xdc control 0x3f4 (DDX_Control; OnInitDialog: the sheet's warn level, LimitText(2))
    BOOL m_alertNearDeath;     // +0x11c check 0x3ef (constructor 1)
    BOOL m_alertPregnancy;     // +0x120 check 0x3f0 (constructor 1)
    BOOL m_alertBirth;         // +0x124 check 0x3f1 (constructor 1)
    BOOL m_messageBox;         // +0x128 check 0x3f2 (constructor 0)
};
VALIDATE_SIZE(COptionsPage, 0x12c);
VALIDATE_OFFSET(COptionsPage, m_sheet, 0x8c);
VALIDATE_OFFSET(COptionsPage, m_paused, 0x90);
VALIDATE_OFFSET(COptionsPage, m_dialogReady, 0x94);
VALIDATE_OFFSET(COptionsPage, m_spin, 0x98);
VALIDATE_OFFSET(COptionsPage, m_onTop, 0xd8);
VALIDATE_OFFSET(COptionsPage, m_warnEdit, 0xdc);
VALIDATE_OFFSET(COptionsPage, m_alertNearDeath, 0x11c);
VALIDATE_OFFSET(COptionsPage, m_alertPregnancy, 0x120);
VALIDATE_OFFSET(COptionsPage, m_alertBirth, 0x124);
VALIDATE_OFFSET(COptionsPage, m_messageBox, 0x128);
