// ---- Overview (plain English) ----
// The "Register the birth" page. It shows the selected norn's sex and age (asked from the game),
// lets the player type the norn's name and the owner's name, address, phone and e-mail, and has a
// "Register Birth" button. Pressing it sends all ten register fields back to the game (so the
// game's own copy of the creature's register is updated), and the first time it also adds the
// norn to the kit's birth register (which makes the certificate page appear) and removes the
// norn's icon from the game's event bar. The age display refreshes every minute.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") registration page COwnerPage (reconstruction; members in src/ownerpage.cpp; queues
// 21 / 22 = COwnerPage A / B, ticks 21-22 prep 2026-12-12). A NEW class (no sibling has it), its page frame shared with the siblings'
// pages: GetRuntimeClass / GetMessageMap / OnPaletteChanged / InitPage / OnKillActive / OnSetActive are masked-identical to Funeral Kit's
// CPhotoPage, OnPaint / OnQueryNewPalette to Funeral Kit's CGravePage::OnPaint (jmp Default), OnCmdClose to this exe's own
// CPhotoPage::OnCmdClose; CreateObject / the destructor / OnCreate / OnSetFont / StopTimer / Setup / LoadSettings / SaveSettings /
// TogglePause / RunScript / OnTimer are the siblings' bodies with this class's offsets (archive/logs/verify-ported-g21.log); the rest is
// read from OwnersKit.exe's own bytes (0x00408c20..0x00409ebf). A DYNCREATE runtime class ("COwnerPage").
// This full declaration replaces the MINIMAL one the ticks 14-15 prep wrote for COwnerSheet (backup archive/backups/ownerpage.h.pre-g21prep):
// sizeof 0x2f8, m_initialized +0x8c, the constructor, destructor, Setup (4 arguments), StopTimer and TogglePause are unchanged; Refresh
// returns BOOL now (its bytes return TRUE / FALSE; its only caller COwnerSheet::OnNewSubject 0x004021a0 ignores the result).
// COwnerSheet (src/ownersheet.h) holds the page as its member +0x240 (its constructor 0x00401090 builds it), adds it with Setup(this,
// string 0x73 "Register the birth", m_font, m_unknownb58) in AddPages 0x00401460, stops its timer (OnShutdown 0x00401420 -> StopTimer),
// forwards its pause changes (OnPauseChange 0x00402090 -> TogglePause) and new subjects (OnNewSubject 0x004021a0 -> Refresh, while
// m_initialized).
// Dialog 136 (0x88, "Owner"): the edits 0x419 creature name (DDV_MaxChars 10), 0x41f owner name, 0x41e address, 0x420 phone, 0x423 email,
// the statics 0x45b sex / 0x45c age (DDX_Text only) / 0x45d "Age (hh:mm)" (m_ageLabel), the bitmap button 0x41b "Register Birth"
// (AutoLoad; OnRegister), the button 0x45f "Close" (OnCmdClose).
// The record: ten strings (m_fields, InitFields) mirror the sheet's CCreatureRegister m_register strings [0..9]: [0] the moniker, [1] the
// creature's name, [2] / [3] / [5] (not shown on the page), [4] the birth time, [6] owner name, [7] address, [8] phone, [9] email.
// ExchangeRecord(FALSE) asks the game ("dde: getb data") and splits the reply at '|' into m_register and the fields; ExchangeRecord(TRUE)
// first sends the fields joined with '|' ("dde: putb [<fields>] data,endm"). OnInitDialog and Refresh then select the moniker's record
// in the sheet (SelectRecord: found -> registered). OnRegister ("Register Birth"): the first time ExchangeRecord(TRUE) + RegisterBirth
// (the sheet's AddCertificatePage(TRUE), the macro "rmev norn"); once registered ExchangeRecord(TRUE) and the sheet's record renamed and
// its certificate page re-added; while the game is paused only ExchangeRecord(FALSE). QuerySex ("dde: putv gend": '1' -> string 0x6e
// "Male", else 0x6f "Female") and QueryAge ("dde: getb ctim"; also every 60 s, OnTimer) fill the statics 0x45b / 0x45c.
// Names: the class name is the runtime-class record's; Setup / Refresh / TogglePause / StopTimer are the ticks 14-15 provisional names
// (signatures unchanged; StopTimer is Score Kit's); InitPage / LoadSettings / SaveSettings / OnCmdClose are Funeral Kit's, RunScript /
// TogglePause Breeder's Kit's, OnTimer / Setup Score Kit's names for the same jobs; QuerySex / QueryAge / InitFields / ExchangeRecord /
// RegisterBirth / OnRegister and every data member name are INVENTED here (from their uses).
// ORIGINAL BUGs (reproduced, tested as such): ExchangeRecord(TRUE) joins the ten fields with strcat into a 0x1000-byte buffer without a
// length check (the edits other than the name have no DDV limit) and formats it with wsprintf into a second 0x1000-byte buffer (wsprintf
// itself stops at 1024 characters); OnDestroy empties *m_fields[i] although only InitFields (OnInitDialog) sets m_fields (the
// constructor leaves it uninitialised: a page destroyed before OnInitDialog would empty ten garbage pointers; the suite starts every
// OnDestroy scenario with InitFields' pointers or with explicit other values, never garbage). ORIGINAL QUIRKs: ExchangeRecord splits the
// reply in place (the sheet's m_reply gets NULs where the '|'s were), assigns only the parts that end with a '|' (the text after the
// last '|' and the strings past the parts found are left as they were), then copies all ten m_register strings back into the fields,
// and tests &m_pSheet->m_register for NULL (never NULL); LoadSettings / SaveSettings test &m_pSheet->m_registry for NULL and do nothing
// else (they are the same body); QuerySex / QueryAge call the sheet's LoadScript directly (not RunScript: m_scriptOk untouched) and
// UpdateData(FALSE) also when the query fails; RegisterBirth calls AddCertificatePage(TRUE) before the macro runs (and whether it
// succeeds or not); OnRegister ignores UpdateData(TRUE)'s result and every ExchangeRecord result; Setup's fourth argument is not used;
// OnSetFont ignores its argument and forwards m_pFont; OnCreate returns 0 / -1 from its int; m_unregistered (+0x94), m_timer (+0xdc),
// m_timerSet (+0xe0), m_paused (+0x154), m_active (+0x158) and m_fields are not set by the constructor (Setup sets m_unregistered /
// m_timerSet, OnInitDialog m_paused / m_timer / m_fields; m_active is written by TogglePause only); +0xe4 is never used.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class COwnerSheet;  // src/ownersheet.h

// The registration page; see the overview above.
class COwnerPage : public CPropertyPage {  // 0x2f8 bytes, vtable 0x0040f020 (61 slots, CCoverPage's layout), CRuntimeClass 0x004125a0
                                           // (schema 0xffff, CreateObject), AFX_CLASSINIT object 0x00412844
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCOwnerPage;        // 0x004125a0 (its _GetBaseClass, 0x00408c90, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00408c20
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00408cc0

    enum { IDD = 136 };                                // the dialog template (0x88 "Owner")
    COwnerPage();                                      // 0x00408cf0 (callers: CreateObject, COwnerSheet's constructor 0x00401090)
    virtual ~COwnerPage();                             // 0x004092b0 (scalar deleting destructor 0x00409290, vtable +0x04; empty body,
                                                       // then the members' destructors in reverse order and ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00408ce0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x004094e0 (six DDX_Control, seven DDX_Text, DDV_MaxChars)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00409790
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00409780 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00409d90 (tail jump)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00409d80 (tail jump)

    // called by COwnerSheet (ticks 14-15 provisional names)
    // 0x004098a0 (COwnerSheet::AddPages 0x00401460: (this sheet, string 0x73, m_font, m_unknownb58); RET 0x10): m_pSheet, m_title, the
    // tab title (PSP_USETITLE) and no icon (PSP_USEHICON with hIcon NULL), m_pFont, m_timerSet = FALSE, m_unregistered = TRUE; returns TRUE
    BOOL Setup(COwnerSheet* sheet, LPCSTR title, CFont* font, DWORD flags);
    void StopTimer();                                  // 0x00409840 (COwnerSheet::OnShutdown 0x00401420; OnTimer without a window)
                                                       //        KillTimer(m_timer) while m_timerSet, then clears it
    BOOL Refresh();                                    // 0x00409900 (COwnerSheet::OnNewSubject 0x004021a0, while m_initialized)
                                                       //        UpdateData(TRUE) (FALSE: FALSE); with a window QuerySex, QueryAge,
                                                       //        ExchangeRecord(FALSE), the moniker's record selected (none: the sheet's
                                                       //        certificate page removed, m_unregistered = TRUE); TRUE
    void TogglePause();                                // 0x004099c0 (COwnerSheet::OnPauseChange 0x00402090) m_paused = !m_paused;
                                                       //        m_active = !m_paused

    // helpers
    void QuerySex();                                   // 0x00409660 "dde: putv gend": m_sex = string 0x6e / 0x6f; UpdateData(FALSE)
    void QueryAge();                                   // 0x004096e0 "dde: getb ctim": m_age = the reply; UpdateData(FALSE)
    BOOL LoadSettings();                               // 0x00409980 &m_pSheet->m_registry != NULL (nothing read)
    BOOL SaveSettings();                               // 0x004099a0 the same body (nothing written)
    BOOL InitPage();                                   // 0x004099e0 TRUE (ExchangeRecord)
    BOOL InitFields();                                 // 0x004099f0 m_fields = the ten record strings (see above); TRUE
    BOOL RunScript(LPCSTR script);                     // 0x00409a70 m_scriptOk = the sheet's LoadScript(m_macro, script) (no macro or no
                                                       //        script: FALSE); returns it
    BOOL ExchangeRecord(BOOL send);                    // 0x00409ac0 (0x200c bytes of locals: _chkstk) see above; TRUE when the final
                                                       //        UpdateData(FALSE) succeeds, FALSE on any failure
    BOOL RegisterBirth();                              // 0x00409d40 the sheet's AddCertificatePage(TRUE); "rmev norn" (RunScript +
                                                       //        RequestReply): the reply's result

    // message handlers (message map 0x0040ef40, entries 0x0040ef48)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x004095e0 WM_CREATE
    void OnDestroy();                                  // 0x00409740 WM_DESTROY SaveSettings, m_title and the ten fields emptied, Default
    void OnPaint();                                    // 0x00409870 WM_PAINT (tail jump to Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00409880 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00409890 WM_QUERYNEWPALETTE (tail jump to Default)
    void OnRegister();                                 // 0x00409da0 ON_COMMAND(0x41b) "Register Birth"
    void OnTimer(UINT nIDEvent);                       // 0x00409e70 WM_TIMER: m_timer's tick: UpdateData(TRUE), QueryAge; Default (no
                                                       //        window: StopTimer only)
    void OnCmdClose();                                 // 0x00409eb0 ON_COMMAND(0x45f) "Close": the sheet's CPropSheet::OnClose (tail jump)

    static const AFX_MSGMAP messageMap;                // 0x0040ef40 (entries 0x0040ef48)

// ---- state ----
    BOOL m_initialized;            // +0x08c set by OnInitDialog; COwnerSheet::OnNewSubject refreshes the page only when set
    COwnerSheet* m_pSheet;         // +0x090 the owning sheet (Setup); OnCreate fails without it
    BOOL m_unregistered;           // +0x094 no record of the moniker yet (Setup: TRUE; OnInitDialog / Refresh / OnRegister); NOT set by
                                   //        the constructor
    CString m_title;               // +0x098 the tab title (Setup; m_psp.pszTitle)
// The five strings below hold the register slots that have no edit box on this page; they are
// read from the game and sent back unchanged.
    CString m_moniker;             // +0x09c record string [0] (SelectRecord, UpdateRecordName)
    CString m_birthTime;           // +0x0a0 record string [4]
    CString m_field2;              // +0x0a4 record string [2]
    CString m_field3;              // +0x0a8 record string [3]
    CString m_field5;              // +0x0ac record string [5]
// m_fields[i] points at whichever member holds register slot i, so the record can be built and
// split in a loop (set up by InitFields).
    CString* m_fields[10];         // +0x0b0 the record's strings in register order (InitFields); NOT set by the constructor
    UINT m_timerId;                // +0x0d8 1 (the constructor; SetTimer's id)
    UINT m_timer;                  // +0x0dc SetTimer's result (OnInitDialog; OnTimer compares, StopTimer kills it)
    BOOL m_timerSet;               // +0x0e0 the timer runs (OnInitDialog; Setup / StopTimer clear it)
    DWORD m_unknownE4;             // +0x0e4 never used (not even initialised)
    LONG m_macro;                  // +0x0e8 the server-side macro (OnCreate's InitMacro; every script)
    BOOL m_scriptOk;               // +0x0ec RunScript's last result
    CFont* m_pFont;                // +0x0f0 the sheet's font (Setup; WM_SETFONT in OnCreate, OnSetFont)
    CBitmapButton m_registerButton;  // +0x0f4 AutoLoad(0x41b) "Register Birth"
    BOOL m_paused;                 // +0x154 the game is paused (OnInitDialog: the sheet's IsSheetPaused; TogglePause); OnRegister only
                                   //        reads while it is set; NOT set by the constructor
    BOOL m_active;                 // +0x158 !m_paused after TogglePause (written only there); NOT set by the constructor
// ---- the dialog's controls (bound by DoDataExchange) ----
    CStatic m_ageLabel;            // +0x15c control 0x45d "Age (hh:mm)" (DDX_Control)
    CEdit m_phoneEdit;             // +0x19c control 0x420 (DDX_Control)
    CEdit m_ownerEdit;             // +0x1dc control 0x41f (DDX_Control)
    CEdit m_emailEdit;             // +0x21c control 0x423 (DDX_Control)
    CEdit m_addressEdit;           // +0x25c control 0x41e (DDX_Control)
    CEdit m_nameEdit;              // +0x29c control 0x419 (DDX_Control)
// ---- the values shown in the edit boxes and static texts ----
    CString m_name;                // +0x2dc DDX_Text 0x419 (DDV_MaxChars 10); record string [1]; ExchangeRecord copies it to the sheet's
                                   //        m_name
    CString m_ownerName;           // +0x2e0 DDX_Text 0x41f; record string [6]
    CString m_address;             // +0x2e4 DDX_Text 0x41e; record string [7]
    CString m_phone;               // +0x2e8 DDX_Text 0x420; record string [8]
    CString m_email;               // +0x2ec DDX_Text 0x423; record string [9]
    CString m_sex;                 // +0x2f0 DDX_Text 0x45b (QuerySex)
    CString m_age;                 // +0x2f4 DDX_Text 0x45c (QueryAge)
};
VALIDATE_SIZE(COwnerPage, 0x2f8);
VALIDATE_OFFSET(COwnerPage, m_initialized, 0x8c);
VALIDATE_OFFSET(COwnerPage, m_pSheet, 0x90);
VALIDATE_OFFSET(COwnerPage, m_unregistered, 0x94);
VALIDATE_OFFSET(COwnerPage, m_title, 0x98);
VALIDATE_OFFSET(COwnerPage, m_moniker, 0x9c);
VALIDATE_OFFSET(COwnerPage, m_birthTime, 0xa0);
VALIDATE_OFFSET(COwnerPage, m_field2, 0xa4);
VALIDATE_OFFSET(COwnerPage, m_field3, 0xa8);
VALIDATE_OFFSET(COwnerPage, m_field5, 0xac);
VALIDATE_OFFSET(COwnerPage, m_fields, 0xb0);
VALIDATE_OFFSET(COwnerPage, m_timerId, 0xd8);
VALIDATE_OFFSET(COwnerPage, m_timer, 0xdc);
VALIDATE_OFFSET(COwnerPage, m_timerSet, 0xe0);
VALIDATE_OFFSET(COwnerPage, m_unknownE4, 0xe4);
VALIDATE_OFFSET(COwnerPage, m_macro, 0xe8);
VALIDATE_OFFSET(COwnerPage, m_scriptOk, 0xec);
VALIDATE_OFFSET(COwnerPage, m_pFont, 0xf0);
VALIDATE_OFFSET(COwnerPage, m_registerButton, 0xf4);
VALIDATE_OFFSET(COwnerPage, m_paused, 0x154);
VALIDATE_OFFSET(COwnerPage, m_active, 0x158);
VALIDATE_OFFSET(COwnerPage, m_ageLabel, 0x15c);
VALIDATE_OFFSET(COwnerPage, m_phoneEdit, 0x19c);
VALIDATE_OFFSET(COwnerPage, m_ownerEdit, 0x1dc);
VALIDATE_OFFSET(COwnerPage, m_emailEdit, 0x21c);
VALIDATE_OFFSET(COwnerPage, m_addressEdit, 0x25c);
VALIDATE_OFFSET(COwnerPage, m_nameEdit, 0x29c);
VALIDATE_OFFSET(COwnerPage, m_name, 0x2dc);
VALIDATE_OFFSET(COwnerPage, m_ownerName, 0x2e0);
VALIDATE_OFFSET(COwnerPage, m_address, 0x2e4);
VALIDATE_OFFSET(COwnerPage, m_phone, 0x2e8);
VALIDATE_OFFSET(COwnerPage, m_email, 0x2ec);
VALIDATE_OFFSET(COwnerPage, m_sex, 0x2f0);
VALIDATE_OFFSET(COwnerPage, m_age, 0x2f4);
