// ---- Overview (plain English) ----
// One tab per creature that died while the kit was open. It shows the creature's name, its life dates and its
// photos (taken with the Owner's Kit and stored in "<moniker>.Photo Album") drawn onto a gravestone picture.
// The player browses the photos with NEXT / PREV, types an epitaph and presses "make the gravestone": the
// chosen photo then carries the name, epitaph and dates, and when the kit closes it is added to "The Graveyard"
// (and the name to the "Album" index), where the photo-album tab will show it in later sessions.
// The creature is looked up in the birth register "The Register" (written by the Owner's Kit); if it is not
// there the sheet shows an "unmarked grave" tab instead.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") grave page CGravePage (reconstruction; members in src/gravepage.cpp; tick 16 = queue 16,
// halves A (the frame) and B (the work)). NEW class (no byte-identical counterpart: Injector's CObjectInjectorDlg is the pattern for the
// CBitmapButtons, DDX and the file reading; this project's CCoverPage / CUnMarkedPage for the page frame), written from FuneralKit.exe's
// own bytes. One page per buried creature: CFuneralSheet::AddGravePage 0x00408430 creates it (new 0x3a8), calls Setup(sheet, moniker,
// font) and adds it (a FALSE Setup = the creature is not in "The Register": the sheet adds a CUnMarkedPage instead);
// CFuneralSheet::SaveGraveyard 0x00407fb0 calls SaveGrave(ar) for every grave page.
// Dialog template IDD 0x89 ("Photgraphs"): bitmap buttons 0x42d NEXT / 0x430 PREV / 0x42e "Grabstein anfertigen" (make the gravestone),
// button 0x456 "Schliessen" (Close), statics 0x42f (the picture's frame), 0x42b (the epitaph: the multi-line edit is created inside
// it, id 0x8004), 0x429 (the dates).
// Setup reads the creature's CCreatureRegister record from "<Main Directory>The Register" (LoadRegister), takes its name (m_strings[1]),
// the album path "<Main Directory><moniker>.Photo Album" and the dates "<birth without the year> to <now>"; OnInitDialog shows
// "grave.bmp" (or "Unknown.bmp" without photos) and, until the gravestone is made, the epitaph edit and the three buttons; the photos
// (CPhotoItems read from the album, or from "48574f32.Photo Album" when the creature has none) are drawn into the picture's DIB.
// "Make the gravestone" (OnMakeGrave) copies the name, the epitaph and the dates into the current photo item and marks the page; the
// sheet's SaveGraveyard then writes that item (SaveGrave).
// 0x3a8 bytes, vtable 0x0040f088 (61 slots, CPropertyPage layout), CRuntimeClass 0x00411518 (schema 0xffff, CreateObject 0x00408ca0).
// IMPLEMENT_DYNCREATE(CGravePage, CPropertyPage) and the message map are written out in src/gravepage.cpp.
// Names: CGravePage is the runtime-class name and the MFC overrides / handlers are MFC's; Setup and SaveGrave are the tick-15 provisional
// names (CFuneralSheet calls them; signatures unchanged); every other member name and every data member name is INVENTED from what the
// code does. Tick 16 replaced the tick-15 minimal declaration.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"

class CPropSheet;         // src/propsheet.h
class CFuneralSheet;      // src/funeralsheet.h
class CPhotoItem;         // src/photoitem.h
class CCreatureRegister;  // src/creatureregister.h

// A grave tab for one dead creature (see the overview above).
class CGravePage : public CPropertyPage {  // 0x3a8 bytes, vtable 0x0040f088 (61 slots), CRuntimeClass 0x00411518
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCGravePage;        // 0x00411518 (its _GetBaseClass, 0x00408d10, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00408ca0
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00408d40

    enum { IDD = 0x89 };                               // the dialog template (137)
    CGravePage();                                      // 0x00408d70 (m_pSheet, m_pFont, m_pPhoto, m_index, m_hasGrave cleared; m_dates /
                                                       // m_epitaph = ""; m_hasPhotos / m_pRegister are NOT initialised)
    virtual ~CGravePage();                             // 0x00409300 (scalar deleting destructor 0x004092e0, vtable +0x04; empty body, then
                                                       // the members' destructors in reverse order and ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00408d60
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x004094d0 (three DDX_Control, two DDX_Text + DDV_MaxChars)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00409660
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00409650 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x0040a390 (tail jump)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x0040a380 (tail jump)

    // called by CFuneralSheet (tick-15 provisional names, signatures unchanged)
    // 0x00409820 (thiscall, 3 arguments, ret 0xc; caller CFuneralSheet::AddGravePage 0x00408430): stores the sheet, looks the creature
    // up in "The Register" (LoadRegister); FALSE when it is not there; else the name, the album path, m_hasPhotos (the album's WORD
    // count), the dates, the tab title (PSP_USETITLE | PSP_USEHICON, hIcon NULL) and the font; TRUE
    BOOL Setup(CPropSheet* sheet, LPCSTR moniker, CFont* font);
    // 0x0040a330 (thiscall, 1 argument; caller CFuneralSheet::SaveGraveyard 0x00407fb0): FALSE until the gravestone is made
    // (m_hasGrave); else AddToAlbum(m_hasPhotos ? TRUE : FALSE) and m_pPhoto->Serialize(ar) (no NULL test); TRUE
    BOOL SaveGrave(CArchive& ar);

    // helpers (invented names)
    BOOL LoadRegister(CCreatureRegister** ppRegister, LPCSTR moniker);  // 0x00409b20 (this not used) reads "<Main Directory>The Register"
                                                       // record by record until m_strings[0] == moniker; *ppRegister = the record (NULL when
                                                       // not found); FALSE only when the file cannot be opened / is empty / new fails
    BOOL FormatDates(LPCSTR birth, LPCSTR death);      // 0x00409e10 m_dates = birth with its last four characters blanked and trimmed
                                                       // + " to " + death; TRUE
    BOOL LoadSettings();                               // 0x00409f30 &m_pSheet->m_registry != NULL (OnInitDialog; nothing else)
    BOOL SaveSettings();                               // 0x00409f50 the same test (OnDestroy)
    BOOL InitPage();                                   // 0x00409f70 TRUE (OnInitDialog)
    void AddToAlbum(BOOL hasPhotos);                   // 0x00409f80 m_pSheet->AddToAlbum(hasPhotos, m_name) (CString by value)
    BOOL LoadPhotos();                                 // 0x0040a000 the album's CPhotoItems -> m_photos ("48574f32.Photo Album" when the
                                                       // creature's album cannot be opened or is empty; m_hasPhotos accordingly)
    void ShowPhoto();                                  // 0x0040a240 m_pPhoto = m_photos[m_index] (when in range); DrawPhoto with photos
    BOOL AddPhoto(CPhotoItem* item);                   // 0x0040a280 m_photos.Add(item) unless NULL
    void DrawPhoto();                                  // 0x0040a2b0 the photo at (0x3b, 0x1c) into the picture's DIB, the picture redrawn
                                                       // (rectangle 0x3b, 0x1c, 0xb3, 0xa8), the page invalidated

    // message handlers (message map 0x0040ef90, entries 0x0040ef98)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00409560 WM_CREATE
    void OnDestroy();                                  // 0x004095b0 WM_DESTROY
    void OnPaint();                                    // 0x004097f0 WM_PAINT (jmp CWnd::Default)
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00409800 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00409810 WM_QUERYNEWPALETTE (m_picture's)
    void OnNext();                                     // 0x0040a3a0 ON_COMMAND(0x42d) NEXT: the next photo (wraps to the first)
    void OnPrev();                                     // 0x0040a430 ON_COMMAND(0x430) PREV: the previous photo (below the first: the last)
    void OnMakeGrave();                                // 0x0040a4c0 ON_COMMAND(0x42e) "Grabstein anfertigen": the epitaph, the item, m_hasGrave
    void OnCmdClose();                                 // 0x0040a680 ON_COMMAND(0x456) "Close": the sheet's OnClose

    static const AFX_MSGMAP messageMap;                // 0x0040ef90 (entries 0x0040ef98)

    // m_pSheet: the graveyard window that owns this tab.
    CFuneralSheet* m_pSheet;        // +0x08c the owning sheet (Setup); OnCreate fails without it
    // m_photos: the photos loaded from the creature's album (owned).
    CObArray m_photos;              // +0x090 the album's CPhotoItems (AddPhoto; OnDestroy deletes them)
    // m_hasPhotos: the creature has its own photos (otherwise a stand-in album is loaded and nothing is drawn).
    BOOL m_hasPhotos;               // +0x0a4 the creature's album has photos (Setup / LoadPhotos / OnMakeGrave); NOT set by the constructor
    // m_unknownA8: unused.
    CUIntArray m_unknownA8;         // +0x0a8 constructed / destroyed only
    // m_pPhoto: the photo currently shown; it becomes the gravestone's photo.
    CPhotoItem* m_pPhoto;           // +0x0bc the photo shown (ShowPhoto): the grave's item (OnMakeGrave fills it, SaveGrave writes it)
    // m_index: which photo is shown.
    int m_index;                    // +0x0c0 its index in m_photos (OnNext / OnPrev)
    // m_picture: the gravestone picture the photo is drawn onto.
    CDIBStatic m_picture;           // +0x0c4 grave.bmp / Unknown.bmp in m_pictureFrame; the photo is drawn into its DIB (+0x48)
    // m_name: the creature's name (also the tab title).
    CString m_name;                 // +0x128 the creature's name (the register record's m_strings[1]; the tab title)
    // m_albumPath: full path of the creature's photo album file.
    CString m_albumPath;            // +0x12c "<Main Directory><moniker>.Photo Album"
    // m_hasGrave: the gravestone was made; only then is this grave saved.
    BOOL m_hasGrave;                // +0x130 the gravestone was made (OnMakeGrave; SaveGrave)
    // m_pRegister: the creature's birth-register record (owned).
    CCreatureRegister* m_pRegister; // +0x134 the creature's register record (Setup; OnDestroy deletes it); NOT set by the constructor
    // m_pFont: the kit's font.
    CFont* m_pFont;                 // +0x138 the sheet's font (Setup; WM_SETFONT in OnCreate / to the edit, OnSetFont)
    // m_edit: the box where the epitaph is typed (removed once the gravestone is made).
    CEdit m_edit;                   // +0x13c the epitaph edit (OnInitDialog creates it inside m_epitaphFrame, id 0x8004)
    // the three picture buttons: next photo, previous photo, make the gravestone
    CBitmapButton m_nextButton;     // +0x17c AutoLoad(0x42d) NEXT
    CBitmapButton m_prevButton;     // +0x1dc AutoLoad(0x430) PREV
    CBitmapButton m_graveButton;    // +0x23c AutoLoad(0x42e) "Grabstein anfertigen" (its CButton part built by the out-of-line inline
                                    //        CButton constructor copy 0x0040a690)
    // the three dialog statics: the epitaph area, the picture frame, the dates line
    CStatic m_epitaphFrame;         // +0x29c control 0x42b (DDX_Control; DDX_Text m_epitaph)
    CStatic m_pictureFrame;         // +0x2dc control 0x42f (DDX_Control)
    CStatic m_datesFrame;           // +0x31c control 0x429 (DDX_Control; DDX_Text m_dates)
    // m_dates: "<birth> to <now>" text.
    CString m_dates;                // +0x35c DDX_Text 0x429 (DDV_MaxChars 0x80): "<birth> to <death>"
    // m_epitaph: the epitaph text.
    CString m_epitaph;              // +0x360 DDX_Text 0x42b (DDV_MaxChars 0x100): the edit's text (OnMakeGrave)
    // unused members
    CStatic m_unknown364;           // +0x364 constructed / destroyed only
    CString m_unknown3a4;           // +0x3a4 constructed / destroyed only
};
VALIDATE_SIZE(CGravePage, 0x3a8);
VALIDATE_OFFSET(CGravePage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CGravePage, m_photos, 0x90);
VALIDATE_OFFSET(CGravePage, m_hasPhotos, 0xa4);
VALIDATE_OFFSET(CGravePage, m_unknownA8, 0xa8);
VALIDATE_OFFSET(CGravePage, m_pPhoto, 0xbc);
VALIDATE_OFFSET(CGravePage, m_index, 0xc0);
VALIDATE_OFFSET(CGravePage, m_picture, 0xc4);
VALIDATE_OFFSET(CGravePage, m_name, 0x128);
VALIDATE_OFFSET(CGravePage, m_albumPath, 0x12c);
VALIDATE_OFFSET(CGravePage, m_hasGrave, 0x130);
VALIDATE_OFFSET(CGravePage, m_pRegister, 0x134);
VALIDATE_OFFSET(CGravePage, m_pFont, 0x138);
VALIDATE_OFFSET(CGravePage, m_edit, 0x13c);
VALIDATE_OFFSET(CGravePage, m_nextButton, 0x17c);
VALIDATE_OFFSET(CGravePage, m_prevButton, 0x1dc);
VALIDATE_OFFSET(CGravePage, m_graveButton, 0x23c);
VALIDATE_OFFSET(CGravePage, m_epitaphFrame, 0x29c);
VALIDATE_OFFSET(CGravePage, m_pictureFrame, 0x2dc);
VALIDATE_OFFSET(CGravePage, m_datesFrame, 0x31c);
VALIDATE_OFFSET(CGravePage, m_dates, 0x35c);
VALIDATE_OFFSET(CGravePage, m_epitaph, 0x360);
VALIDATE_OFFSET(CGravePage, m_unknown364, 0x364);
VALIDATE_OFFSET(CGravePage, m_unknown3a4, 0x3a4);
