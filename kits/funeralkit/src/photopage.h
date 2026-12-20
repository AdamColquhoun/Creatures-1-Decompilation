// ---- Overview (plain English) ----
// The "graveyard" tab: browses every creature buried in earlier sessions. For each entry of "The Graveyard" it
// shows the creature's name (from the "Album" index), the date and the epitaph, and the photo drawn onto a
// gravestone (or a generic "unknown" picture for creatures that had no photos of their own). The tab only
// exists when "The Graveyard" has entries. It keeps the last viewed entry in the registry.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") photo-album page CPhotoPage (reconstruction; members in src/photopage.cpp; tick 17 =
// queue 17, halves A (the frame) and B (the work)). NEW class (no byte-identical counterpart: Injector's CObjectInjectorDlg is the
// pattern for the CBitmapButtons, DDX and the file reading; this project's CGravePage for the page frame), written from FuneralKit.exe's
// own bytes. The sheet's member CFuneralSheet::m_photoPage (+0x240): CFuneralSheet::AddPhotoPage 0x00407c50 calls Setup(sheet, title
// (string 0x69), font) and adds it when "The Graveyard" holds items.
// Dialog template IDD 0xb6 ("GraveYard"): bitmap buttons 0x42d NEXT / 0x430 PREV, button 0x456 "Schliessen" (Close), the description
// edit 0x428 (EN_CHANGE marks it changed), statics 0x42a (the name), 0x42f (the picture's frame), 0x429 (the date).
// OnInitDialog reads the album ("<Main Directory>Album": the marks and names CFuneralSheet::SaveAlbum writes, LoadAlbum), loads the two
// sprites "Unknown.bmp" / "Grave.bmp" (LoadPictures) and the buried creatures' CPhotoItems from "<Main Directory>The Graveyard"
// (LoadPhotos); ShowPhoto shows photo m_index: its album name, date and description; a marked photo is drawn onto the grave sprite
// (DrawPhoto), an unmarked one shows the unknown sprite. NEXT / PREV first store an edited description into the photo (SaveDescription).
// The registry value string 0x67 keeps m_index between sessions (LoadSettings / SaveSettings).
// 0x52c bytes, vtable 0x0040e168 (61 slots, CPropertyPage layout), CRuntimeClass 0x004110f0 (schema 0xffff, CreateObject 0x00401850).
// IMPLEMENT_DYNCREATE(CPhotoPage, CPropertyPage) and the message map are written out in src/photopage.cpp.
// Names: CPhotoPage is the runtime-class name and the MFC overrides / handlers are MFC's; Setup is the tick-15 provisional name
// (CFuneralSheet calls it; signature unchanged); every other member name and every data member name is INVENTED from what the code does.
// Tick 17 replaced the tick-15 minimal declaration.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "sprite.h"

class CPropSheet;     // src/propsheet.h
class CFuneralSheet;  // src/funeralsheet.h
class CPhotoItem;     // src/photoitem.h

// The album of earlier graves (see the overview above).
class CPhotoPage : public CPropertyPage {  // 0x52c bytes, vtable 0x0040e168 (61 slots), CRuntimeClass 0x004110f0
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCPhotoPage;        // 0x004110f0 (its _GetBaseClass, 0x004018c0, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00401850
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004018f0

    enum { IDD = 0xb6 };                               // the dialog template (182, "GraveYard")
    CPhotoPage();                                      // 0x00401920 (m_pSheet, m_unknown1b4 / m_unknown1b8, m_changed, m_pFont, m_pPhoto,
                                                       // m_index cleared; m_photos / m_graveItems SetSize(0, 4); m_description / m_date /
                                                       // m_name = ""; m_unknownA8 is NOT initialised)
    virtual ~CPhotoPage();                             // 0x004020b0 (scalar deleting destructor 0x00402090, vtable +0x04; empty body, then
                                                       // the members' destructors in reverse order and ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401910
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00402340 (four DDX_Control, three DDX_Text, two DDV_MaxChars)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x004024d0
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x004024c0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00403230 (tail jump)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00403220 (tail jump)

    // called by CFuneralSheet (tick-15 provisional name, signature unchanged)
    // 0x004025f0 (thiscall, 3 arguments, ret 0xc; caller CFuneralSheet::AddPhotoPage 0x00407c50): stores the sheet, the tab title
    // (m_title = m_psp.pszTitle, PSP_USETITLE | PSP_USEHICON, hIcon NULL) and the font; returns TRUE
    BOOL Setup(CPropSheet* sheet, LPCSTR title, CFont* font);

    // helpers (invented names)
    BOOL LoadSettings();                               // 0x00402640 m_index from the sheet's registry (string 0x67, GetIntByName; default
                                                       // m_index); FALSE only when &m_pSheet->m_registry is NULL
    BOOL SaveSettings();                               // 0x00402700 m_index to the sheet's registry (SetIntByName); the same test
    BOOL InitPage();                                   // 0x004027b0 TRUE (OnInitDialog)
    BOOL LoadAlbum();                                  // 0x004027c0 "<Main Directory>Album": DWORD count, count marks -> m_albumMarks, count
                                                       // names -> m_albumNames; FALSE when it cannot be opened (0x004027e6 is inside it)
    BOOL LoadPhotos();                                 // 0x00402a70 "<Main Directory>The Graveyard": its CPhotoItems -> m_graveItems and
                                                       // m_photos (AddPhoto); ShowPhoto on every return; FALSE without items
    void SaveDescription();                            // 0x00402dc0 UpdateData(TRUE); an edited description into the photo shown
    void ShowPhoto();                                  // 0x00402e00 photo m_index (past the last: the unknown sprite only)
    BOOL AddPhoto(CPhotoItem* item);                   // 0x004030d0 m_photos.Add(item) unless NULL; item->m_pCanvas = the picture's DIB
    void DrawPhoto();                                  // 0x00403110 the grave sprite, then the photo at (0x3b, 0x1d), into the picture's DIB
    BOOL InitPictures();                               // 0x00403240 LoadPictures(); TRUE (OnInitDialog)
    BOOL LoadPictures();                               // 0x00403250 m_unknownSprite "Unknown.bmp", m_graveSprite "Grave.bmp"; TRUE

    // message handlers (message map 0x0040e070, entries 0x0040e078)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x004023f0 WM_CREATE
    void OnDestroy();                                  // 0x00402440 WM_DESTROY
    void OnPaint();                                    // 0x00402570 WM_PAINT (five controls invalidated, then Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x004025d0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x004025e0 WM_QUERYNEWPALETTE (m_picture's; tail jump)
    void OnChangeDescription();                        // 0x00403280 ON_EN_CHANGE(0x428): m_changed = TRUE
    void OnNext();                                     // 0x00403290 ON_COMMAND(0x42d) NEXT: the next photo (wraps to the first)
    void OnPrev();                                     // 0x00403320 ON_COMMAND(0x430) PREV: the previous photo (below the first: the last)
    void OnCmdClose();                                 // 0x004033c0 ON_COMMAND(0x456) "Close": the sheet's OnClose (tail jump)

    static const AFX_MSGMAP messageMap;                // 0x0040e070 (entries 0x0040e078)

    // m_pSheet: the owning graveyard window.
    CFuneralSheet* m_pSheet;          // +0x08c the owning sheet (Setup); OnCreate fails without it
    // m_photos: the graves loaded from "The Graveyard" (owned by this page; a separate copy from the sheet's).
    CObArray m_photos;                // +0x090 the photos shown (AddPhoto; OnDestroy deletes them)
    // m_pPhoto: the grave shown.
    CPhotoItem* m_pPhoto;             // +0x0a4 the photo shown (ShowPhoto)
    DWORD m_unknownA8;                // +0x0a8 not used (not even initialised)
    // m_index: which grave is shown (saved in the registry).
    int m_index;                      // +0x0ac its index in m_photos (OnNext / OnPrev; the registry value)
    // m_picture: the picture control everything is drawn into.
    CDIBStatic m_picture;             // +0x0b0 grave.bmp in m_pictureFrame; the sprites and photos are drawn into its DIB (+0x48)
    CDIBStatic m_unknownPicture;      // +0x114 constructed / destroyed only
    // m_title: the tab title.
    CString m_title;                  // +0x178 the tab title (Setup; m_psp.pszTitle)
    CString m_unknown17c;             // +0x17c only emptied (OnDestroy)
    // m_changed: the epitaph text was edited.
    BOOL m_changed;                   // +0x180 the description edit changed (OnChangeDescription; SaveDescription / ShowPhoto clear it)
    // the two backgrounds: "Unknown.bmp" (no photo) and "Grave.bmp" (gravestone)
    CSprite m_unknownSprite;          // +0x184 "Unknown.bmp" (an unmarked photo, or none)
    CSprite m_graveSprite;            // +0x19c "Grave.bmp" (the background of a marked photo)
    DWORD m_unknown1b4;               // +0x1b4 cleared by the constructor only
    DWORD m_unknown1b8;               // +0x1b8 cleared by the constructor only
    // m_graveItems: the same items as m_photos (just a second list of pointers).
    CObArray m_graveItems;            // +0x1bc the items read from "The Graveyard" (also in m_photos; OnDestroy empties it)
    // m_albumMarks / m_albumNames: the "Album" index, one entry per grave, in the same order as m_photos.
    CUIntArray m_albumMarks;          // +0x1d0 the album's marks (LoadAlbum), indexed like m_photos (ShowPhoto)
    CStringArray m_albumNames;        // +0x1e4 the album's names (LoadAlbum), indexed like m_photos (ShowPhoto)
    // m_pFont: the kit's font.
    CFont* m_pFont;                   // +0x1f8 the sheet's font (Setup; WM_SETFONT in OnCreate, OnSetFont)
    CBitmapButton m_unknownButton1fc; // +0x1fc constructed / destroyed only
    CBitmapButton m_unknownButton25c; // +0x25c constructed / destroyed only
    CBitmapButton m_unknownButton2bc; // +0x2bc constructed / destroyed only
    // the NEXT / PREV picture buttons
    CBitmapButton m_nextButton;       // +0x31c AutoLoad(0x42d) NEXT
    CBitmapButton m_prevButton;       // +0x37c AutoLoad(0x430) PREV (built by the out-of-line inline CBitmapButton constructor 0x004036f0)
    // the dialog's statics and the epitaph edit box
    CStatic m_nameFrame;              // +0x3dc control 0x42a (DDX_Control; DDX_Text m_name)
    CStatic m_unknown41c;             // +0x41c constructed / destroyed only
    CStatic m_pictureFrame;           // +0x45c control 0x42f (DDX_Control; the picture's parent)
    CStatic m_dateFrame;              // +0x49c control 0x429 (DDX_Control; DDX_Text m_date)
    CEdit m_edit;                     // +0x4dc control 0x428 (DDX_Control; DDX_Text m_description)
    // m_description / m_date / m_name: the texts shown for the current grave (dialog data exchange).
    CString m_description;            // +0x51c DDX_Text 0x428 (DDV_MaxChars 0x400): the photo's m_description
    CString m_date;                   // +0x520 DDX_Text 0x429 (DDV_MaxChars 0x80): the photo's m_date
    CString m_unknown524;             // +0x524 constructed / destroyed only
    CString m_name;                   // +0x528 DDX_Text 0x42a: the album name of the photo shown
};
VALIDATE_SIZE(CPhotoPage, 0x52c);
VALIDATE_OFFSET(CPhotoPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CPhotoPage, m_photos, 0x90);
VALIDATE_OFFSET(CPhotoPage, m_pPhoto, 0xa4);
VALIDATE_OFFSET(CPhotoPage, m_unknownA8, 0xa8);
VALIDATE_OFFSET(CPhotoPage, m_index, 0xac);
VALIDATE_OFFSET(CPhotoPage, m_picture, 0xb0);
VALIDATE_OFFSET(CPhotoPage, m_unknownPicture, 0x114);
VALIDATE_OFFSET(CPhotoPage, m_title, 0x178);
VALIDATE_OFFSET(CPhotoPage, m_unknown17c, 0x17c);
VALIDATE_OFFSET(CPhotoPage, m_changed, 0x180);
VALIDATE_OFFSET(CPhotoPage, m_unknownSprite, 0x184);
VALIDATE_OFFSET(CPhotoPage, m_graveSprite, 0x19c);
VALIDATE_OFFSET(CPhotoPage, m_unknown1b4, 0x1b4);
VALIDATE_OFFSET(CPhotoPage, m_unknown1b8, 0x1b8);
VALIDATE_OFFSET(CPhotoPage, m_graveItems, 0x1bc);
VALIDATE_OFFSET(CPhotoPage, m_albumMarks, 0x1d0);
VALIDATE_OFFSET(CPhotoPage, m_albumNames, 0x1e4);
VALIDATE_OFFSET(CPhotoPage, m_pFont, 0x1f8);
VALIDATE_OFFSET(CPhotoPage, m_unknownButton1fc, 0x1fc);
VALIDATE_OFFSET(CPhotoPage, m_unknownButton25c, 0x25c);
VALIDATE_OFFSET(CPhotoPage, m_unknownButton2bc, 0x2bc);
VALIDATE_OFFSET(CPhotoPage, m_nextButton, 0x31c);
VALIDATE_OFFSET(CPhotoPage, m_prevButton, 0x37c);
VALIDATE_OFFSET(CPhotoPage, m_nameFrame, 0x3dc);
VALIDATE_OFFSET(CPhotoPage, m_unknown41c, 0x41c);
VALIDATE_OFFSET(CPhotoPage, m_pictureFrame, 0x45c);
VALIDATE_OFFSET(CPhotoPage, m_dateFrame, 0x49c);
VALIDATE_OFFSET(CPhotoPage, m_edit, 0x4dc);
VALIDATE_OFFSET(CPhotoPage, m_description, 0x51c);
VALIDATE_OFFSET(CPhotoPage, m_date, 0x520);
VALIDATE_OFFSET(CPhotoPage, m_unknown524, 0x524);
VALIDATE_OFFSET(CPhotoPage, m_name, 0x528);
