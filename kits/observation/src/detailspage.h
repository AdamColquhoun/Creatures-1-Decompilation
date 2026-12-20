// ---- Overview (plain English) ----
// The creature list page of the Observation Kit: every 3 s it asks the game for all creatures'
// status (GETB OVVD) and shows name, sex, age, pregnancy, life force and medical state in a list,
// with an icon per row and optional alert boxes. See detailspage.cpp for the details.
// observation.exe (Creatures 1 applet "Observation Kit") creature list page (reconstruction; members in src/detailspage.cpp): CDetailsPage,
// the second page of the main window COverviewSheet (its constructor makes it with new 0x3a4; OpenLink adds it and calls Setup;
// OnPauseChange calls TogglePause): dialog template IDD 0x82 with one report list control 0x3e9 (m_list: seven columns Name / Moniker
// (width 0: the hidden key) / Sex / Age / Pregnant / Life Force / Medical, a small image list from bitmap 0x8e). Every 3000 ms (timer 5,
// OnTimer) unless paused it asks the game for the creatures (ReadCreatures: the macro "inst,dde: getb ovvd,endm" through the sheet's
// "SFC.OLE" link; the reply is '&'-separated records of eight '|'-separated fields, at most 13) and refreshes the list (RefreshList:
// update the items whose moniker column matches a record, insert the others, delete the items no record names), showing the three
// CAlertDlg alerts the options page enables (pregnancy, birth, low life force; src/alertdlg.h) once per creature row.
// FULL DECLARATION (ticks 11-12 prep, queue 11 / 12; the minimal ticks 5-6 one, constructor / destructor / Setup / TogglePause only, is in
// archive/backups/src.pre-g11/). IMPLEMENT_DYNCREATE(CDetailsPage, CPropertyPage) and the message map are written out in
// src/detailspage.cpp. Invented names: every member function except the MFC overrides (Setup / TogglePause: provisional since ticks
// 5-6), CCreatureInfo and every data member. The ticks 5-6 comment had m_sheet / m_options the wrong way round (+0x144 is the sheet).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class COverviewSheet;  // src/overviewsheet.h
class COptionsPage;    // src/optionspage.h

// One creature of the game's reply (0x20 bytes; the eight fields in reply order). The constructor is inline: emitted out of line at
// 0x00405270 for the eh vector constructor iterator of CDetailsPage::m_creatures; the destructor is implicit (0x004053c0).
// One creature from the game's GETB OVVD reply, as text, one field per member (the game sends ten
// fields; the last two, x and y, are dropped).
struct CCreatureInfo {
    CString m_name;       // +0x00 list column 0
    CString m_moniker;    // +0x04 list column 1 (the key RefreshList matches the items by)
    CString m_sex;        // +0x08 list column 2: "1" shows string 0x77 ("M"), anything else 0x78 ("W" / "F")
    CString m_age;        // +0x0c list column 3
    CString m_pregnancy;  // +0x10 list column 4: "N/A", "No", "1" (just pregnant), "2", "7" / "8" (about to give birth), ...
    CString m_lifeForce;  // +0x14 list column 5: a number and one more character (atoi of all but the last character)
    CString m_medical;    // +0x18 list column 6
    CString m_extra;      // +0x1c the eighth field (read, never shown)
    CCreatureInfo() { m_name = m_sex = m_age = m_pregnancy = m_lifeForce = ""; }
};
VALIDATE_SIZE(CCreatureInfo, 0x20);

// The creature list page. Holds the last reply (m_creatures / m_count), the list control, the
// macro holder used for polling and the per-row alert bookkeeping (13 rows at most).
class CDetailsPage : public CPropertyPage {  // 0x3a4 bytes, vtable 0x00408b90 (61 slots), CRuntimeClass 0x0040a338 (schema 0xffff, CreateObject)
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCDetailsPage;      // 0x0040a338 (its _GetBaseClass, 0x004050e0, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00405070
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00405110

    enum { IDD = 0x82 };                               // the dialog template
    CDetailsPage();                                    // 0x00405120 (CPropertyPage(0x82, 0), the 13 records, the image list and list members)
    virtual ~CDetailsPage();                           // 0x004054a0 (scalar deleting destructor 0x004053a0, vtable +0x04; empty body)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00405580
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00405550
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00405920

    // message handlers (message map 0x00408b40, entries 0x00408b48, in this order)
    void OnTimer(UINT nIDEvent);                       // 0x00405590 ON_WM_TIMER (timer 5: the refresh; the per-row timers re-arm an alert)
    void OnDestroy();                                  // 0x00406560 ON_WM_DESTROY

    // stores options (+0x148) and sheet (+0x144), then m_paused = sheet->IsPaused() (caller COverviewSheet::OpenLink)
    void Setup(COverviewSheet* sheet, COptionsPage* options);  // 0x004057e0 (ret 8)
    void TogglePause();                                // 0x004065a0 m_paused = !m_paused (caller COverviewSheet::OnPauseChange)
    BOOL ReadCreatures();                              // 0x004055f0 the game's reply parsed into m_creatures / m_count
    BOOL LoadRequest(LPCSTR script);                   // 0x00405810 m_sheet->LoadScript(m_macro, script) into m_scriptLoaded
    // the text of source up to the first separator into token and the rest (after it) back into source; no separator: all of it
    // into token, source emptied (`this` is not used)
    void NextToken(CString& source, CString& token, char separator);  // 0x00405860 (ret 0xc)
    void RefreshList();                                // 0x00405b00 the list control from m_creatures, with the alerts

    static const AFX_MSGMAP messageMap;                // 0x00408b40

    // Polling state: the game-side macro holder (recreated for every poll) and the list templates.
    LONG m_macro;                     // +0x8c the server-side macro (InitMacro; constructor 0)
    BOOL m_scriptLoaded;              // +0x90 LoadRequest's result (NOT initialised by the constructor)
    LV_COLUMN40 m_column;             // +0x94 OnInitDialog's column template (NOT initialised by the constructor)
    LV_ITEM40 m_item;                 // +0xac RefreshList's LVM_INSERTITEM / LVM_SETITEM item (OnInitDialog: mask 3, iSubItem 0)
    // Alert bookkeeping, indexed by list ROW (not by creature, see R-OBS-11): the near-death re-arm
    // timers, whether each row may raise the near-death box again, and whether the pregnancy / birth
    // boxes were already shown.
    int m_nearDeathResult;            // +0xd0 the last life force alert's DoModal result, -1 while one is shown (constructor 0)
    UINT m_rowTimer[13];              // +0xd4 per item: the re-arm timer of its life force alert (0: none; constructor 0)
    UINT m_rearmDelay;                // +0x108 30000 ms (constructor)
    UINT m_nextTimerId;               // +0x10c the next re-arm timer id (constructor 10)
    BOOL m_nearDeathArmed[13];        // +0x110 per item: the life force alert may show (constructor 1; cleared when shown, set by OnTimer)
    // Links to the sheet (game link, pause state) and the options page (the alert settings).
    COverviewSheet* m_sheet;          // +0x144 (Setup; NOT initialised by the constructor)
    COptionsPage* m_options;          // +0x148 the alert options (Setup; NOT initialised by the constructor)
    // The last reply: up to 13 records, m_count of them valid (older entries keep stale data).
    CCreatureInfo m_creatures[13];    // +0x14c the records of the last reply
    BOOL m_pregnancyAlerted[13];      // +0x2ec per item: the pregnancy alert was shown (constructor 0)
    BOOL m_birthAlerted[13];          // +0x320 per item: the birth alert was shown (constructor 0)
    int m_count;                      // +0x354 the number of records in m_creatures (constructor 0)
    CImageList m_imageList;           // +0x358 bitmap 0x8e, 16 pixels wide (OnInitDialog)
    CListCtrl m_list;                 // +0x360 control 0x3e9 (DDX_Control; hwnd +0x380)
    // TRUE while the list is frozen (game paused, window minimised or auto-paused).
    BOOL m_paused;                    // +0x3a0 (constructor 0; Setup / OnInitDialog = sheet->IsPaused(); TogglePause): OnTimer does nothing
};
VALIDATE_SIZE(CDetailsPage, 0x3a4);
VALIDATE_OFFSET(CDetailsPage, m_macro, 0x8c);
VALIDATE_OFFSET(CDetailsPage, m_scriptLoaded, 0x90);
VALIDATE_OFFSET(CDetailsPage, m_column, 0x94);
VALIDATE_OFFSET(CDetailsPage, m_item, 0xac);
VALIDATE_OFFSET(CDetailsPage, m_nearDeathResult, 0xd0);
VALIDATE_OFFSET(CDetailsPage, m_rowTimer, 0xd4);
VALIDATE_OFFSET(CDetailsPage, m_rearmDelay, 0x108);
VALIDATE_OFFSET(CDetailsPage, m_nextTimerId, 0x10c);
VALIDATE_OFFSET(CDetailsPage, m_nearDeathArmed, 0x110);
VALIDATE_OFFSET(CDetailsPage, m_sheet, 0x144);
VALIDATE_OFFSET(CDetailsPage, m_options, 0x148);
VALIDATE_OFFSET(CDetailsPage, m_creatures, 0x14c);
VALIDATE_OFFSET(CDetailsPage, m_pregnancyAlerted, 0x2ec);
VALIDATE_OFFSET(CDetailsPage, m_birthAlerted, 0x320);
VALIDATE_OFFSET(CDetailsPage, m_count, 0x354);
VALIDATE_OFFSET(CDetailsPage, m_imageList, 0x358);
VALIDATE_OFFSET(CDetailsPage, m_list, 0x360);
VALIDATE_OFFSET(CDetailsPage, m_paused, 0x3a0);
