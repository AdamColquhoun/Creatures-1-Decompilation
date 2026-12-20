// ---- Overview (plain English) ----
// The "Photo Album" tab. Each norn has its own album, stored as "<moniker>.Photo Album" in the
// Creatures folder. The page shows one photo at a time inside a picture frame
// ("photograph.bmp"), with a description the player can type and the date the photo was taken.
// Buttons: CAMERA asks the game to centre its view on the norn and take a 120 x 140 picture of
// it, which is added to the album; PREV / NEXT browse; DELETE removes the shown photo; SAVEAS
// exports it as a .bmp file. The album is written back when the page closes or when the game
// selects a different norn.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") photo album page CPhotoPage (reconstruction; members in src/photopage.cpp; queues
// 18 / 19 / 20 = CPhotoPage A / B / C, tick 18-20 prep 2026-12-11). Funeral Kit's class name and page frame (its CPhotoPage: the
// one-line members GetRuntimeClass / GetMessageMap / OnPaletteChanged / InitPage / OnKillActive / OnSetActive / InitPictures are
// masked-identical, archive/logs/verify-ported-g18.log), Injector's TrimFileName (identical), everything else read from OwnersKit.exe's
// own bytes (0x004024e0..0x0040481f). A DYNCREATE runtime class ("CPhotoPage").
// This full declaration replaces the MINIMAL one the ticks 14-15 prep wrote for COwnerSheet (backup archive/backups/photopage.h.pre-g18):
// sizeof 0x458, m_initialized +0x8c, the constructor, destructor, Setup and TogglePause are unchanged; Refresh returns BOOL now (its
// bytes return TRUE / FALSE; its only caller COwnerSheet::OnNewSubject 0x004021a0 ignores the result).
// COwnerSheet (src/ownersheet.h) holds the page as its member +0x6bc (its constructor 0x00401090 builds it), adds it with Setup(this,
// string 0x74 "Photo Album", m_font) in AddPages 0x00401460, forwards its pause changes (OnPauseChange 0x00402090 -> TogglePause) and
// new subjects (OnNewSubject 0x004021a0 -> Refresh, while m_initialized).
// Dialog 137 (0x89, "Photgraphs"): the picture frame static 0x42f (m_frame; the picture is created inside it), the bitmap buttons 0x42a
// SAVEAS / 0x42b DELETE / 0x42c CAMERA / 0x430 PREV / 0x42d NEXT (AutoLoad), the description edit 0x428 (EN_CHANGE marks it changed),
// the date static 0x429, the button 0x45c "Close"; only the English template (language 1033) also has the button labels 0x45e..0x462.
// The album: OnInitDialog asks the game for the owner's moniker (the macro "dde: getb monk", RequestReply; the sheet's reply string
// +0x230) and reads "<Main Directory><moniker>.Photo Album" (LoadAlbum: a WORD count, then that many serialized CPhotoItems); ShowPhoto
// shows photo m_index (past the last: the "Blank.bmp" sprite) in m_picture ("photograph.bmp"); NEXT / PREV step through the photos
// (SaveDescription first stores an edited description into the photo shown); CAMERA (OnTakePhoto) runs the macro "inst,dde: panc,dde:
// pict x|\x8c,endm" whose reply names a .bmp the game wrote: it becomes a new CPhotoItem (LoadFile), shown and the file removed; DELETE
// asks (string 0x78) and deletes the photo shown; SAVEAS writes it as a .bmp (CFileDialog, CPhotoItem::Save, then back to the working
// directory read at OnInitDialog). OnDestroy and Refresh write the album back (SaveAlbum: the WORD count and every photo, then the photos
// are deleted). The registry value "Photo" keeps m_index between sessions (LoadSettings / SaveSettings).
// Names: the class name is the runtime-class record's; Setup / Refresh / TogglePause are the ticks 14-15 provisional names (signatures
// unchanged); InitPage / LoadSettings / SaveSettings / SaveDescription / ShowPhoto / AddPhoto / DrawPhoto / InitPictures / LoadPictures /
// OnChangeDescription / OnNext / OnPrev / OnCmdClose / LoadAlbum are Funeral Kit's names for the same jobs, TrimFileName Injector's,
// RunScript Breeder's Kit's; OnTakePhoto / RetakePhoto / OnDeletePhoto / OnSavePhoto / SaveAlbum and every data member name are INVENTED
// here (from their uses).
// ORIGINAL BUGs (reproduced, tested as such): OnTakePhoto retries through RetakePhoto (a jmp back to OnTakePhoto) for as long as the
// reply is empty, without a limit (unbounded recursion, 0x3000 bytes of stack each); a photo whose LoadFile fails is leaked (the file is
// still removed); OnPaint does not test GetDlgItem(0x45e..0x462) for NULL (only the English dialog template has those controls: the
// German / French / Japanese pages read NULL->m_hWnd; the suite's GetDlgItem always finds them); ShowPhoto indexes m_photos with a
// negative m_index unchecked (LoadSettings takes the registry value as it is); LoadAlbum leaves the archive unclosed when operator new
// fails (its CArchive / CFile destructors run). ORIGINAL QUIRKs: OnTakePhoto handles the reply also when RunScript fails (only a
// successful RunScript with a failed RequestReply returns early) and passes an unused, uninitialised buffer to wsprintf(buf, "dde: pict",
// buf3); SaveAlbum deletes the photos it writes and empties m_photos, m_description and m_date (Refresh then reloads them); LoadSettings /
// SaveSettings test &m_pSheet->m_registry for NULL (never NULL); OnSetFont ignores its argument and forwards m_pFont; OnCreate returns
// 0 / -1 from its int; m_paused (+0x388) and m_active (+0x38c) are not set by the constructor (OnInitDialog sets m_paused; m_active is
// written by TogglePause only); +0xac is never used.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "sprite.h"

class COwnerSheet;  // src/ownersheet.h
class CPhotoItem;   // src/photoitem.h

// The photo album page; see the overview above.
class CPhotoPage : public CPropertyPage {  // 0x458 bytes, vtable 0x0040e318 (61 slots, CCoverPage's layout), CRuntimeClass 0x00412118
                                           // (schema 0xffff, CreateObject), AFX_CLASSINIT object 0x004127cc
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhotoPage;        // 0x00412118 (its _GetBaseClass, 0x00402550, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x004024e0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00402580

    enum { IDD = 137 };                                // the dialog template (0x89 "Photgraphs")
    CPhotoPage();                                      // 0x004025b0 (callers: CreateObject, COwnerSheet's constructor 0x00401090)
    virtual ~CPhotoPage();                             // 0x00402b90 (scalar deleting destructor 0x00402b70, vtable +0x04; empty body,
                                                       // then the members' destructors in reverse order and ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x004025a0
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00402d50 (three DDX_Control, two DDX_Text + DDV_MaxChars)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00402e70
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00402e60 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00403830 (tail jump)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00403820 (tail jump)

    // called by COwnerSheet (ticks 14-15 provisional names)
    // 0x00403070 (COwnerSheet::AddPages 0x00401460: (this sheet, string 0x74, m_font); RET 0xc): m_pSheet, m_title, the tab title
    // (PSP_USETITLE) and no icon (PSP_USEHICON with hIcon NULL), m_pFont; returns TRUE
    BOOL Setup(COwnerSheet* sheet, LPCSTR title, CFont* font);
    BOOL Refresh();                                    // 0x004030c0 (COwnerSheet::OnNewSubject 0x004021a0, while m_initialized) with a
                                                       //        window: SaveAlbum, LoadAlbum (either FALSE: FALSE), Invalidate; else TRUE
    void TogglePause();                                // 0x00403620 (COwnerSheet::OnPauseChange 0x00402090) m_paused = !m_paused;
                                                       //        m_active = !m_paused

    // helpers
    BOOL LoadSettings();                               // 0x00403110 m_index from the sheet's registry ("Photo", default m_index); FALSE only
                                                       //        when &m_pSheet->m_registry is NULL
    BOOL SaveSettings();                               // 0x00403160 m_index to the sheet's registry ("Photo"); the same test
    BOOL InitPage();                                   // 0x00403190 TRUE (OnInitDialog)
    int LoadAlbum();                                   // 0x004031a0 the owner's album (see above): -1 without a macro, 0 when the script
                                                       //        / reply / file / a new photo fails, 1 when read; ShowPhoto after opening
    BOOL SaveAlbum();                                  // 0x00403430 writes m_photos to m_albumPath and deletes them (FALSE: the file
                                                       //        cannot be created: ReportError)
    void SaveDescription();                            // 0x00403640 UpdateData(TRUE); an edited description into the photo shown
    void ShowPhoto();                                  // 0x00403680 photo m_index (past the last: the blank sprite)
    BOOL AddPhoto(CPhotoItem* item);                   // 0x00403720 m_photos.Add(item) unless NULL; item->m_pCanvas = the picture's DIB
    void DrawPhoto();                                  // 0x00403760 the photo at (0x3e, 0x20) into the picture's DIB, then that part shown
    BOOL RunScript(LPCSTR script);                     // 0x004037d0 m_scriptOk = the sheet's LoadScript(m_macro, script) (no macro or no
                                                       //        script: FALSE); returns it
    void RetakePhoto();                                // 0x00403a90 OnTakePhoto() (a jmp; only caller OnTakePhoto, on an empty reply)
    BOOL InitPictures();                               // 0x00403c40 LoadPictures(); TRUE (OnInitDialog)
    void LoadPictures();                               // 0x00403c50 m_blank.Load("Blank.bmp")
    CString TrimFileName(CString fileName);            // 0x00403e80 (= Injector's CObjectInjectorDlg::TrimFileName; does not use this):
                                                       //        the extension and the name without its trailing spaces

    // message handlers (message map 0x0040e1d8, entries 0x0040e1e0)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00402de0 WM_CREATE
    void OnDestroy();                                  // 0x00402e30 WM_DESTROY SaveAlbum, SaveSettings, m_title / m_albumPath emptied
    void OnPaint();                                    // 0x00402f60 WM_PAINT (the page, the buttons, the statics and controls 0x45e..0x462
                                                       //        invalidated, then Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00403050 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00403060 WM_QUERYNEWPALETTE (m_picture's; tail jump)
    void OnTakePhoto();                                // 0x00403840 ON_COMMAND(0x42c) CAMERA (0x3008 bytes of locals: _chkstk)
    void OnDeletePhoto();                              // 0x00403aa0 ON_COMMAND(0x42b) DELETE
    void OnSavePhoto();                                // 0x00403c70 ON_COMMAND(0x42a) SAVEAS
    void OnChangeDescription();                        // 0x00403e70 ON_EN_CHANGE(0x428): m_changed = TRUE
    void OnNext();                                     // 0x00403f80 ON_COMMAND(0x42d) NEXT: the next photo (wraps to the first)
    void OnPrev();                                     // 0x00404070 ON_COMMAND(0x430) PREV: the previous photo (below the first: the last)
    void OnCmdClose();                                 // 0x00404160 ON_COMMAND(0x45c) "Close": the sheet's CPropSheet::OnClose (tail jump)

    static const AFX_MSGMAP messageMap;                // 0x0040e1d8 (entries 0x0040e1e0)

// ---- state ----
    BOOL m_initialized;            // +0x08c set by OnInitDialog; COwnerSheet::OnNewSubject refreshes the page only when set
    COwnerSheet* m_pSheet;         // +0x090 the owning sheet (Setup); OnCreate fails without it
    CObArray m_photos;             // +0x094 the album's CPhotoItems (LoadAlbum, OnTakePhoto; SaveAlbum deletes them)
    CPhotoItem* m_pPhoto;          // +0x0a8 the photo shown (ShowPhoto)
    DWORD m_unknownAc;             // +0x0ac never used (not even initialised)
    int m_index;                   // +0x0b0 its index in m_photos (OnNext / OnPrev; the registry value "Photo")
    CDIBStatic m_picture;          // +0x0b4 "photograph.bmp" in m_frame; the photos and the blank sprite are drawn into its DIB (+0x48)
    CString m_title;               // +0x118 the tab title (Setup; m_psp.pszTitle)
    CString m_albumPath;           // +0x11c "<Main Directory><moniker>.Photo Album" (LoadAlbum; SaveAlbum writes it)
    BOOL m_changed;                // +0x120 the description edit changed (OnChangeDescription; SaveDescription clears it)
    CSprite m_blank;               // +0x124 "Blank.bmp" (shown without a photo)
    LONG m_macro;                  // +0x13c the server-side macro (LoadAlbum's InitMacro; RunScript, OnTakePhoto's RequestReply)
    BOOL m_scriptOk;               // +0x140 RunScript's last result
    char m_cwd[0x60];              // +0x144 the working directory at OnInitDialog (_getcwd; OnSavePhoto returns to it)
    CFont* m_pFont;                // +0x1a4 the sheet's font (Setup; WM_SETFONT in OnCreate, OnSetFont)
// ---- controls (bound by DoDataExchange or AutoLoad) ----
    CBitmapButton m_deleteButton;  // +0x1a8 AutoLoad(0x42b) DELETE
    CBitmapButton m_saveButton;    // +0x208 AutoLoad(0x42a) SAVEAS
    CBitmapButton m_takeButton;    // +0x268 AutoLoad(0x42c) CAMERA
    CBitmapButton m_nextButton;    // +0x2c8 AutoLoad(0x42d) NEXT (built by the inline CButton constructor 0x00404410)
    CBitmapButton m_prevButton;    // +0x328 AutoLoad(0x430) PREV (built by the out-of-line inline CBitmapButton constructor 0x00404510)
    BOOL m_paused;                 // +0x388 the game is paused (OnInitDialog: the sheet's IsSheetPaused; TogglePause); the handlers do
                                   //        nothing while it is set; NOT set by the constructor
    BOOL m_active;                 // +0x38c !m_paused after TogglePause (written only there); NOT set by the constructor
    CStatic m_frame;               // +0x390 control 0x42f (DDX_Control; the picture's parent)
    CStatic m_dateFrame;           // +0x3d0 control 0x429 (DDX_Control; DDX_Text m_date)
    CEdit m_edit;                  // +0x410 control 0x428 (DDX_Control; DDX_Text m_description)
    CString m_description;         // +0x450 DDX_Text 0x428 (DDV_MaxChars 0x400): the photo's m_description
    CString m_date;                // +0x454 DDX_Text 0x429 (DDV_MaxChars 0x80): the photo's m_date
};
VALIDATE_SIZE(CPhotoPage, 0x458);
VALIDATE_OFFSET(CPhotoPage, m_initialized, 0x8c);
VALIDATE_OFFSET(CPhotoPage, m_pSheet, 0x90);
VALIDATE_OFFSET(CPhotoPage, m_photos, 0x94);
VALIDATE_OFFSET(CPhotoPage, m_pPhoto, 0xa8);
VALIDATE_OFFSET(CPhotoPage, m_unknownAc, 0xac);
VALIDATE_OFFSET(CPhotoPage, m_index, 0xb0);
VALIDATE_OFFSET(CPhotoPage, m_picture, 0xb4);
VALIDATE_OFFSET(CPhotoPage, m_title, 0x118);
VALIDATE_OFFSET(CPhotoPage, m_albumPath, 0x11c);
VALIDATE_OFFSET(CPhotoPage, m_changed, 0x120);
VALIDATE_OFFSET(CPhotoPage, m_blank, 0x124);
VALIDATE_OFFSET(CPhotoPage, m_macro, 0x13c);
VALIDATE_OFFSET(CPhotoPage, m_scriptOk, 0x140);
VALIDATE_OFFSET(CPhotoPage, m_cwd, 0x144);
VALIDATE_OFFSET(CPhotoPage, m_pFont, 0x1a4);
VALIDATE_OFFSET(CPhotoPage, m_deleteButton, 0x1a8);
VALIDATE_OFFSET(CPhotoPage, m_saveButton, 0x208);
VALIDATE_OFFSET(CPhotoPage, m_takeButton, 0x268);
VALIDATE_OFFSET(CPhotoPage, m_nextButton, 0x2c8);
VALIDATE_OFFSET(CPhotoPage, m_prevButton, 0x328);
VALIDATE_OFFSET(CPhotoPage, m_paused, 0x388);
VALIDATE_OFFSET(CPhotoPage, m_active, 0x38c);
VALIDATE_OFFSET(CPhotoPage, m_frame, 0x390);
VALIDATE_OFFSET(CPhotoPage, m_dateFrame, 0x3d0);
VALIDATE_OFFSET(CPhotoPage, m_edit, 0x410);
VALIDATE_OFFSET(CPhotoPage, m_description, 0x450);
VALIDATE_OFFSET(CPhotoPage, m_date, 0x454);
