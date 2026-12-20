// ---- Overview (plain English) ----
// COwnerSheet is the Owner's Kit's main window. It is a tabbed dialog with these pages:
//   - a cover picture (always there; from CPropSheet);
//   - "Register the birth" (COwnerPage): the owner fills in details about the selected norn;
//   - the birth certificate (CCertificatePage), only shown once the selected norn is registered;
//   - the photo album (CPhotoPage).
// It also keeps the "birth register": one CCreatureRegister record per norn the player has
// registered, identified by the norn's moniker (its unique genetic ID). The register lives in the
// file "The Register" in the Creatures folder; it is read when the window opens and written when
// it closes. When the game selects another creature, the sheet looks up its record and shows or
// hides the certificate page to match.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") main window COwnerSheet (reconstruction; members in src/ownersheet.cpp; ticks 14-15 =
// queues 14 / 15, COwnerSheet A / B). COwnerSheet is the CPropSheet subclass the app creates (COwnersKitApp::InitInstance: new
// COwnerSheet(string 0x70, &m_font, NULL, 0), then CreateOwnerSheet()): it holds three pages as MEMBER objects (the constructor builds
// them in place: the registration page COwnerPage +0x240, the certificate page CCertificatePage +0x538, the photo album CPhotoPage +0x6bc;
// CCoverPage is CPropSheet's own member +0xb0), adds the registration and photo pages once the OLE link to Creatures.exe is open (a
// one-shot start timer set in OnInitDialog), adds / removes the certificate page for the selected creature, and keeps the birth
// register: "<registry Main Directory>The Register", a CArchive of a WORD count + CCreatureRegister records (m_records), loaded by
// OnInitDialog and saved by OnDestroy. It shows the title string 0x6c + the creature's name (while paused: 0x6c + 0x6b + the name),
// pauses / resumes the music and its pages, pauses while minimized (OnSize) and reads the selected creature's moniker ("dde: getb monk").
// 0xb74 bytes (COwnersKitApp::InitInstance's new 0xb74 at 0x0040a17f), vtable 0x0040e080 (63 slots = CPropSheet's 62 + the new virtual
// +0xf8 CreateOwnerSheet), DYNAMIC class record 0x00412070 ("COwnerSheet", schema 0xffff, no CreateObject, _GetBaseClass 0x00401000
// returns RUNTIME_CLASS(CPropSheet) 0x00412348). IMPLEMENT_DYNAMIC(COwnerSheet, CPropSheet) and the message map (0x0040e000,
// _GetBaseMessageMap 0x00401040 returns &CPropSheet::messageMap 0x0040ea00) are written out in src/ownersheet.cpp.
// Sources: the frame is Breeder's Kit's CSexSheet / Funeral Kit's CFuneralSheet (masked byte comparison:
// archive/match/verify_ported_g14.py -> archive/logs/verify-ported-g14.log); OnDestroy and the 11 register / certificate members of queue
// 15 are NEW (written from the disassembly). Names: the class name is the runtime-class record's; InitSheet, CreateOwnerSheet, AddPages,
// ReadMoniker are the siblings' (INVENTED there); AddCertificatePage, RemoveCertificatePage, LoadRegister, SaveRegister, SelectRecord,
// GetRecordName, SetRecordName, AddRecord, FindRecord, UpdateRecordName, IsSheetPaused and the data member names are INVENTED here
// (from their callers / callees / strings: ownerskit NOTES "### ticks 14-15 COwnerSheet A / B: prep completed"); the virtual names are
// CPropSheet's (provisional); OnDestroy is MFC's (WM_DESTROY).
// Ticks 14-15 replaced the queue-13 minimal declaration (constructor 0x00401090 (LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT
// iSelectPage), virtual destructor 0x004011c0 and virtual CreateOwnerSheet +0xf8 0x004012c0 unchanged, sizeof 0xb74 unchanged; backup
// archive/backups/ownersheet.h.pre-g14). The pages' headers (src/ownerpage.h, certificatepage.h, photopage.h) are MINIMAL (queues 17-22
// replace them).
#pragma once
#include "propsheet.h"
#include "ownerpage.h"
#include "certificatepage.h"
#include "photopage.h"
#include "creatureregister.h"
#include "layout_check.h"

// The main window; see the overview above.
class COwnerSheet : public CPropSheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCOwnerSheet;       // 0x00412070
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00401030

    // 0x00401090: CPropSheet(caption, font, pParentWnd, iSelectPage), the three pages', m_register's, m_records' and m_moniker's
    // constructors, vtable 0x0040e080, InitSheet(font)
    COwnerSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    virtual ~COwnerSheet();                            // 0x004011c0 (scalar deleting destructor 0x00401070, vtable +0x04; empty body,
                                                       // then ~CString m_moniker, ~CObArray m_records, ~CCreatureRegister m_register,
                                                       // ~CPhotoPage, ~CCertificatePage, ~COwnerPage, ~CPropSheet)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401050
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00401360
    // CPropSheet's virtuals, overridden (+0xc8 OnEvent1, +0xcc OnEvent2, +0xf0 OnSpare and +0xf4 CreateSheet are not)
    virtual void ShowTitle();                          // +0xd0, 0x00401ef0 caption = string 0x6c + m_name
    virtual void ShowPausedTitle();                    // +0xd4, 0x00401fa0 caption = string 0x6c + string 0x6b + m_name
    virtual void OnNewSubject();                       // +0xd8, 0x004021a0 re-selects the record of the moniker; refreshes the pages
    virtual void OnShutdown();                         // +0xdc, 0x00401420 m_ownerPage.StopTimer()
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x004018f0 empty (its own body: CPropSheet's text, vtable slot 56)
    virtual void OnPauseChange();                      // +0xe4, 0x00402090 unless the start timer is pending: toggles m_pagePaused
                                                       //        and both added pages' pause
    virtual void OnResume();                           // +0xe8, 0x004020d0 the app's PlayMusic
    virtual void OnPause();                            // +0xec, 0x004020e0 the app's StopMusic
    // the new virtual
    virtual BOOL CreateOwnerSheet();                   // +0xf8, 0x004012c0 CPropSheet::CreateSheet("Owner.bmp") (non-virtual call)

    void InitSheet(CFont* font);                       // 0x004012b0 (the constructor's call): CPropSheet::Init(font)
    void AddPages();                                   // 0x00401460 (OnTimer's start timer): OpenLink, the registration and photo
                                                       //        pages, the title, the certificate page of the current moniker
    LPCSTR ReadMoniker();                              // 0x004013c0 "dde: getb monk" into m_moniker; returns its buffer
                                                       //        (AddPages, OnNewSubject, CCertificatePage 0x0040c940)
    BOOL AddCertificatePage(BOOL addRecord);           // 0x00401570 string 0x75; Setup / AddPage the certificate page;
                                                       //        addRecord: AddRecord(&m_register) (SelectRecord, COwnerPage
                                                       //        0x00409d40 / 0x00409da0)
    BOOL LoadRegister();                               // 0x00401630 (OnInitDialog) the register file into m_records
    void RemoveCertificatePage();                      // 0x00401900 (AddPages, OnNewSubject, COwnerPage 0x00409900 / 0x00409da0)
    BOOL SelectRecord(LPCSTR moniker, BOOL showCertificate);  // 0x00401930 is there a record of moniker? (+ show its certificate page)
    LPCSTR GetRecordName(LPCSTR moniker);              // 0x004019d0 the name of the (last) record of moniker (CCertificatePage
                                                       //        0x0040ca90)
    BOOL SetRecordName(CString moniker, CString name); // 0x00401aa0 the first record of moniker gets name (UpdateRecordName)
    BOOL SaveRegister();                               // 0x00401b90 (OnDestroy) m_records into the register file
    CCreatureRegister* AddRecord(const CCreatureRegister* source);  // 0x00401df0 a new record copied from source (AddCertificatePage)
    CCreatureRegister* FindRecord(LPCSTR moniker);     // 0x00401e90 the first record of moniker (CCertificatePage 0x0040c940)
    BOOL IsSheetPaused();                              // 0x00401f90 IsPaused() (a 5-byte jmp; CPhotoPage 0x00402e70, COwnerPage
                                                       //        0x00409790)
    void UpdateRecordName(CString moniker);            // 0x004020f0 (COwnerPage 0x00409da0) m_certificateAdded = TRUE, the record's
                                                       //        name = m_name

    // message handlers (message map 0x0040e000, entries 0x0040e008)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x004012d0 WM_CREATE
    void OnDestroy();                                  // 0x00401310 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x00401430 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x004021f0 WM_SIZE

    static const AFX_MSGMAP messageMap;                // 0x0040e000

// ---- the pages (built in place as members) and the register ----
    COwnerPage m_ownerPage;              // +0x240 the registration page (added by AddPages, string 0x73)
    CCertificatePage m_certificatePage;  // +0x538 the certificate page (AddCertificatePage, string 0x75; RemoveCertificatePage)
    CCertificatePage* m_pCertificatePage;  // +0x6b8 &m_certificatePage once AddCertificatePage added it (never read in COwnerSheet)
    CPhotoPage m_photoPage;              // +0x6bc the photo album page (added by AddPages, string 0x74)
    CCreatureRegister m_register;        // +0xb14 the record the certificate page edits (AddCertificatePage: AddRecord(&m_register))
    CObArray m_records;                  // +0xb44 the birth register: CCreatureRegister* (LoadRegister / SaveRegister / OnDestroy)
    DWORD m_unknownb58;                  // +0xb58 never written in OwnersKit.exe; AddPages passes it to COwnerPage::Setup
    BOOL m_certificateAdded;             // +0xb5c the certificate page is added (AddCertificatePage; RemoveCertificatePage clears it;
                                         //        UpdateRecordName sets it; OnInitDialog clears it)
    CString m_moniker;                   // +0xb60 the moniker last read by ReadMoniker
    DWORD m_unknownb64;                  // +0xb64 never read or written in OwnersKit.exe
    LONG m_monikerMacro;                 // +0xb68 the server-side macro of the moniker query (InitMacro; cleared by OnInitDialog)
    BOOL m_pagePaused;                   // +0xb6c toggled by OnPauseChange; cleared by OnInitDialog; OnSize resumes only while it is 1
    BOOL m_iconPaused;                   // +0xb70 set when minimizing paused the sheet (OnSize), cleared on restoring it and by
                                         //        OnInitDialog
};
VALIDATE_SIZE(COwnerSheet, 0xb74);
VALIDATE_OFFSET(COwnerSheet, m_ownerPage, 0x240);
VALIDATE_OFFSET(COwnerSheet, m_certificatePage, 0x538);
VALIDATE_OFFSET(COwnerSheet, m_pCertificatePage, 0x6b8);
VALIDATE_OFFSET(COwnerSheet, m_photoPage, 0x6bc);
VALIDATE_OFFSET(COwnerSheet, m_register, 0xb14);
VALIDATE_OFFSET(COwnerSheet, m_records, 0xb44);
VALIDATE_OFFSET(COwnerSheet, m_unknownb58, 0xb58);
VALIDATE_OFFSET(COwnerSheet, m_certificateAdded, 0xb5c);
VALIDATE_OFFSET(COwnerSheet, m_moniker, 0xb60);
VALIDATE_OFFSET(COwnerSheet, m_unknownb64, 0xb64);
VALIDATE_OFFSET(COwnerSheet, m_monikerMacro, 0xb68);
VALIDATE_OFFSET(COwnerSheet, m_pagePaused, 0xb6c);
VALIDATE_OFFSET(COwnerSheet, m_iconPaused, 0xb70);
