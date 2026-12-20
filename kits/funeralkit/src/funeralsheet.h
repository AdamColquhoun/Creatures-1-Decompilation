// ---- Overview (plain English) ----
// The Funeral Kit's main window: a tabbed property sheet. Tabs, in order:
//   0  the cover page (a picture, "Funeral.bmp");
//   1  the photo album of creatures buried in earlier sessions (CPhotoPage), only if "The Graveyard" file has entries;
//   2+ one grave page (CGravePage) per creature that died while the kit is open, or an "unmarked grave" page
//      (CUnMarkedPage) when the creature is not found in the birth register written by the Owner's Kit.
// The game tells the kit about each death with an OLE event carrying the creature's "moniker" (its unique 32-bit
// id, shown as 8 hex digits). On close the sheet appends every finished gravestone to "The Graveyard" and its name
// to the "Album" index file, both in the game's main directory. It also follows the game's pause / resume events
// to stop / restart the music.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") main window CFuneralSheet (reconstruction; members in src/funeralsheet.cpp; tick 15 =
// queue 15, 0x00407100..0x0040865f). CFuneralSheet is the CPropSheet subclass the app creates (CFuneralKitApp::InitInstance: new
// CFuneralSheet(<string 0x66>, &m_font, NULL, 0), then CreateFuneralSheet()). NEW class (no byte-identical counterpart; Injector's
// CInjectorSheet / Score Kit's CScoreSheet are the patterns: the start timer, OnCreate's registry key, OnPause / OnResume, OnSize): after
// the cover page it adds the photo-album page m_photoPage (CPhotoPage, when "The Graveyard" holds items: AddPhotoPage), one CGravePage per
// creature the game reports dead (OnEventData: the moniker in hex -> AddGravePage; a CUnMarkedPage when the grave page cannot be set up),
// keeps the album index ("<Main Directory>Album": a mark and a name per entry, LoadAlbum / AddToAlbum / SaveAlbum) and the graveyard
// ("<Main Directory>The Graveyard": a WORD count and the archived CPhotoItems / grave pages, LoadGraveyard / SaveGraveyard), and pauses
// while minimized (OnSize) or on the game's pause event (OnEvent2 case 9).
// 0x7f4 bytes, vtable 0x0040ed48 (63 slots = CPropSheet's 62 + the new virtual +0xf8 CreateFuneralSheet; overrides +0x00, +0x04 (scalar
// deleting destructor 0x00407160), +0x30, +0xc4, +0xcc, +0xd0, +0xd8, +0xe0..+0xec; ShowPausedTitle +0xd4, OnShutdown +0xdc and OnSpare
// +0xf0 stay CPropSheet's), DYNAMIC class record 0x00411448 ("CFuneralSheet" 0x00411434, schema 0xffff, no CreateObject, _GetBaseClass
// 0x00407100 returns RUNTIME_CLASS(CPropSheet)). IMPLEMENT_DYNAMIC(CFuneralSheet, CPropSheet) and the message map are written out in
// src/funeralsheet.cpp.
// Names: CFuneralSheet is the runtime-class name; InitSheet, CreateFuneralSheet (provisional since ticks 9-12), StartLink, LoadAlbum,
// AddToAlbum, SaveAlbum, AddPhotoPage, LoadGraveyard, SaveGraveyard, AddGravePage and the member variable names are INVENTED; the virtual
// names are CPropSheet's (provisional); the rest is MFC's.
// Tick 15 replaced the ticks-9-12 minimal declaration (ctor / dtor / CreateFuneralSheet signatures unchanged, so funeralkitapp.cpp and
// refs/funeralkitapp are unchanged). CPhotoPage / CGravePage are minimal headers (queue 17 / 16).
#pragma once
#include "propsheet.h"
#include "photopage.h"
#include "layout_check.h"

// The graveyard window (see the overview above). Inherits the OLE link and window handling from CPropSheet.
class CFuneralSheet : public CPropSheet {
public:
    // DECLARE_DYNAMIC members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCFuneralSheet;    // 0x00411448
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00407130

    // 0x00407180: CPropSheet(caption, font, pParentWnd, iSelectPage), the members from +0x240, vtable 0x0040ed48, InitSheet(font)
    CFuneralSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage);
    virtual ~CFuneralSheet();                          // 0x004072d0 (scalar deleting destructor 0x00407160, vtable +0x04; then the
                                                       // members' destructors in reverse order, ~CPropSheet)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00407150
    virtual BOOL OnInitDialog();                       // vtable +0xc4, 0x00407550
    // CPropSheet's virtuals, overridden
    virtual BOOL OnEvent2(BYTE* data, VARIANT* argument);  // +0xcc, 0x00408330 only case 9 (toggle pause; the base's 6 / 7 / 8 are gone)
    virtual void ShowTitle();                          // +0xd0, 0x004082f0 empty
    virtual void OnNewSubject();                       // +0xd8, 0x00408300 empty
    virtual void OnEventData(VARIANT* argument);       // +0xe0, 0x004083e0 a VT_I4 argument: AddGravePage(its value in "%lx")
    virtual void OnPauseChange();                      // +0xe4, 0x00408310 toggles m_pagePaused
    virtual void OnResume();                           // +0xe8, 0x004083c0 the app's PlayMusic
    virtual void OnPause();                            // +0xec, 0x004083d0 the app's StopMusic
    // the new virtual
    virtual BOOL CreateFuneralSheet();                 // +0xf8, 0x00407420 CPropSheet::CreateSheet("Funeral.bmp") (non-virtual call),
                                                       // then AddPhotoPage

    void InitSheet(CFont* font);                       // 0x004073d0 (the constructor's call): the arrays' grow sizes, CPropSheet::Init
    void StartLink();                                  // 0x004075e0 (OnTimer's start timer): OpenLink, then m_name / the caption =
                                                       // string 0x65
    BOOL LoadAlbum();                                  // 0x00407670 (OnInitDialog) "<Main Directory>Album" -> m_albumMarks / Names
    BOOL AddToAlbum(UINT marked, CString name);        // 0x004078c0 (CGravePage 0x00409f80) appends one album entry; TRUE
    BOOL SaveAlbum();                                  // 0x00407950 (OnDestroy) m_albumMarks / Names -> "<Main Directory>Album"
    BOOL AddPhotoPage();                               // 0x00407c50 (CreateFuneralSheet) LoadGraveyard, then m_photoPage
    BOOL LoadGraveyard();                              // 0x00407d10 "<Main Directory>The Graveyard" -> m_graveItems (CPhotoItems)
    BOOL SaveGraveyard();                              // 0x00407fb0 (OnDestroy) the items and grave pages -> "The Graveyard"
    BOOL AddGravePage(LPCSTR moniker);                 // 0x00408430 (OnEventData) a CGravePage, else a CUnMarkedPage

    // message handlers (message map 0x0040ecc8, entries 0x0040ecd0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00407450 WM_CREATE
    void OnDestroy();                                  // 0x00407490 WM_DESTROY
    void OnTimer(UINT nIDEvent);                       // 0x004075b0 WM_TIMER
    void OnSize(UINT nType, int cx, int cy);           // 0x004085b0 WM_SIZE

    static const AFX_MSGMAP messageMap;                // 0x0040ecc8

    // m_photoPage: the album of earlier graves (a member object, not allocated).
    CPhotoPage m_photoPage;          // +0x240 the photo-album page (AddPhotoPage; 0x52c bytes, src/photopage.h)
    // m_photoPageAdded: TRUE when the album tab exists, so SaveGraveyard knows tab 1 is not a grave.
    BOOL m_photoPageAdded;           // +0x76c TRUE once m_photoPage was added (AddPhotoPage; OnInitDialog clears it)
    // m_gravePages: the grave pages created for this session's deaths (owned: freed in OnDestroy).
    CObArray m_gravePages;           // +0x770 the CGravePages (AddGravePage; OnDestroy destroys and deletes them)
    // m_unmarkedPages: the "no record" pages (owned: freed in OnDestroy).
    CObArray m_unmarkedPages;        // +0x784 the CUnMarkedPages (AddGravePage; OnDestroy destroys and deletes them)
    // m_graveItems: the sheet's own copy of the old graves (photo + texts) read from "The Graveyard", written back
    // unchanged before the new graves when the file is saved.
    CObArray m_graveItems;           // +0x798 the CPhotoItems read from "The Graveyard" (LoadGraveyard; SaveGraveyard deletes them)
    // m_gravesAdded: a grave page was added this session; only then is "The Graveyard" rewritten.
    BOOL m_gravesAdded;              // +0x7ac a grave page was added (AddGravePage); without it SaveGraveyard keeps the file
    // m_albumMarks: per buried creature, 1 if it had its own photos (the album page then shows the photo on a
    // gravestone), 0 if not (it shows the "unknown" picture).
    CUIntArray m_albumMarks;         // +0x7b0 the album entries' marks (CGravePage passes its +0xa4 != 0)
    // m_unmarkedIndices: the tab count just after each unmarked page was added (that page's tab index + 1).
    CUIntArray m_unmarkedIndices;    // +0x7c4 GetPageCount() after each CUnMarkedPage was added (SaveGraveyard skips those pages)
    // m_albumNames: per buried creature, its name, in the same order as "The Graveyard" entries.
    CStringArray m_albumNames;       // +0x7d8 the album entries' names
    // m_iconPaused: the window was minimised (so restoring it should un-pause).
    BOOL m_iconPaused;               // +0x7ec set when minimizing paused the sheet (OnSize), cleared on restoring it and by OnInitDialog
    // m_pagePaused: the sheet's own "paused" flag (game paused or window minimised).
    BOOL m_pagePaused;               // +0x7f0 toggled by OnPauseChange, set / cleared by OnEvent2 case 9 and OnSize; OnInitDialog clears it
};
VALIDATE_SIZE(CFuneralSheet, 0x7f4);
VALIDATE_OFFSET(CFuneralSheet, m_photoPage, 0x240);
VALIDATE_OFFSET(CFuneralSheet, m_photoPageAdded, 0x76c);
VALIDATE_OFFSET(CFuneralSheet, m_gravePages, 0x770);
VALIDATE_OFFSET(CFuneralSheet, m_unmarkedPages, 0x784);
VALIDATE_OFFSET(CFuneralSheet, m_graveItems, 0x798);
VALIDATE_OFFSET(CFuneralSheet, m_gravesAdded, 0x7ac);
VALIDATE_OFFSET(CFuneralSheet, m_albumMarks, 0x7b0);
VALIDATE_OFFSET(CFuneralSheet, m_unmarkedIndices, 0x7c4);
VALIDATE_OFFSET(CFuneralSheet, m_albumNames, 0x7d8);
VALIDATE_OFFSET(CFuneralSheet, m_iconPaused, 0x7ec);
VALIDATE_OFFSET(CFuneralSheet, m_pagePaused, 0x7f0);
