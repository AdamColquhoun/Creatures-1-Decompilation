// ---- Overview (plain English) ----
// CObjectInjectorDlg: the Object Injector's only working page. It loads an object file (.cob) chosen
// with "Select", shows the first object's picture, name and how many are left, and on "Inject" sends
// the object's CAOS scripts to the game. The remaining counts are written back into the .cob file.
// Injector.exe (Creatures 1 applet "Object Injector") the object injector page of the property sheet (reconstruction; members in
// src/objectinjectordlg.cpp; ticks 13 / 14 = queue 14 / 15). CObjectInjectorDlg is the page CInjectorSheet (src/injectorsheet.h) holds as
// m_injectorPage (+0x240) and adds with Setup once the OLE link to Creatures.exe is open; the counterpart of Score Kit's CScorePage (same
// page shape; its LoadPalette is byte-identical to CScorePage::LoadPalette). Dialog template 0x66: ten static controls (DDX_Control; two of
// them also carry DDX_Text values: the object's name and the number left), two CBitmapButtons (AutoLoad 1000 "Select" / 0x3e9 "Inject").
// WM_INITDIALOG builds eight .bmp pictures (CDIBStatic: Planet / select / Chosen / Alima (the canvas the object is drawn into) / AddText /
// One / Two / Three) and loads the background sprite Alima.bmp. "Select" (ON_COMMAND 0x3e8) writes the open .cob file back (quantities),
// asks for another one (CFileDialog "Object Files (*.cob)|*.cob||") and loads its CShopItem records (a WORD count + CShopItem::Serialize
// each; every item must pass the 'use by' date check), then shows the first one (its sprite centred on the canvas, its name and the number
// left). "Inject" (ON_COMMAND 0x3e9) sends the item's object scripts and then one (or all) of its install scripts to the game through the
// sheet's SendMacro, one object fewer each time.
// 0x7e0 bytes, vtable 0x0040b110 (61 slots, CPropertyPage layout), CRuntimeClass 0x0040e088 (schema 0xffff, CreateObject 0x00401390).
// IMPLEMENT_DYNCREATE(CObjectInjectorDlg, CPropertyPage) and the message map are written out in src/objectinjectordlg.cpp.
// Names: the runtime-class name and the MFC overrides are real; Setup is the tick-11 provisional name (CInjectorSheet::AddInjectorPage's
// call, unchanged); every other member name and every data member name is INVENTED from what the code does.
// Ticks 13 / 14 replaced the tick-11 minimal declaration (constructor / destructor / Setup signatures unchanged).
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "sprite.h"
#include "weightfont.h"

#ifndef WM_QUERYDRAGICON
#define WM_QUERYDRAGICON 0x0037  // winuser.h (the behavior tests' windows.h does not have it)
#endif

class CPropSheet;  // src/propsheet.h
class CShopItem;   // src/shopitem.h

#pragma pack(push, 1)
// The injector page (a tab of the main window).
class CObjectInjectorDlg : public CPropertyPage {  // 0x7e0 bytes, vtable 0x0040b110 (61 slots), CRuntimeClass 0x0040e088
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCObjectInjectorDlg;  // 0x0040e088 (its _GetBaseClass, 0x00401400, returns RUNTIME_CLASS(CPropertyPage))
    static CObject* __stdcall CreateObject();          // 0x00401390
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x00401430

    enum { IDD = 0x66 };                               // the dialog template
    CObjectInjectorDlg();                              // 0x00401460 (CInjectorSheet's constructor builds its member)
    virtual ~CObjectInjectorDlg();                     // 0x00401bf0 (scalar deleting destructor 0x00401bd0, vtable +0x04; empty body,
                                                       // then the members' destructors in reverse order and ~CPropertyPage)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00401450
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00401ec0 (ten DDX_Control, two DDX_Text)
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00402060
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00402050 (CDialog's virtual; ignores pFont)

    // called by CInjectorSheet::AddInjectorPage (tick 11 provisional name)
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font);  // 0x004024e0 (text is not read)

    // helpers (invented names)
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x00402230 palette.dta (registry "Palette Directory") into 256 RGBQUADs
                                                       // (Score Kit's CScorePage::LoadPalette, identical)
    void Inject();                                     // 0x00402550 sends the current item's scripts (OnInject's work)
    BOOL CreatePictures();                             // 0x00402b20 the eight pictures (OnInitDialog)
    CString TrimFileName(CString fileName);            // 0x00402e80 drops the spaces just before the extension (or the trailing
                                                       // spaces when there is no '.')
    BOOL BrowseFile(BOOL bOpen, LPSTR fileName, LPCSTR filter, LPCSTR defExt, LPCSTR title);  // 0x00402f80 CFileDialog, then
                                                       // LoadItems of the chosen file (fileName: the in / out buffer)
    void DrawItem();                                   // 0x00403170 the current item's sprite, centred on the canvas
    BOOL ShowItem();                                   // 0x00403240 the first item becomes the current one and is shown
    BOOL LoadItems(LPCSTR fileName);                   // 0x00403460 reads a .cob file into m_items
    BOOL SaveItems();                                  // 0x004036e0 writes m_items back to m_fileName and deletes them
    BOOL IsInDate(CShopItem* item);                    // 0x00403990 the 'use by' date check (month 0: no date)
    BOOL AddItem(CShopItem* item);                     // 0x00403a50 m_items.Add + the item's canvas
    BOOL LoadBackground();                             // 0x00403bf0 m_background.Load("Alima.bmp")
    void FreeItems();                                  // 0x00403c10 saves (when there are items) and deletes the items

    // message handlers (message map 0x0040b030, entries 0x0040b038)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00401fb0 WM_CREATE
    void OnDestroy();                                  // 0x00402030 WM_DESTROY
    void OnPaint();                                    // 0x00402da0 WM_PAINT
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00402e50 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00402e60 WM_QUERYNEWPALETTE
    HCURSOR OnQueryDragIcon();                         // 0x00402e70 WM_QUERYDRAGICON (m_hIcon)
    void OnInject();                                   // 0x00403a90 ON_COMMAND(0x3e9) the "Inject" button
    void OnSelect();                                   // 0x00403ab0 ON_COMMAND(0x3e8) the "Select" button

    static const AFX_MSGMAP messageMap;                // 0x0040b030 (entries 0x0040b038)

    // The ten "frame" controls below come from the dialog template; the pictures are drawn inside them.
    CStatic m_quantityCtrl;        // +0x08c control 0x45e (DDX_Text m_quantity)
    CStatic m_twoFrame;            // +0x0cc control 0x45c (m_two)
    CStatic m_oneFrame;            // +0x10c control 0x45b (m_one)
    CStatic m_threeFrame;          // +0x14c control 0x45d (m_three)
    CStatic m_chosenFrame;         // +0x18c control 0x45a (m_chosen)
    CStatic m_canvasFrame;         // +0x1cc control 0x3ef (m_canvas)
    CStatic m_selectFrame;         // +0x20c control 0x3ec (m_select)
    CStatic m_nameCtrl;            // +0x24c control 0x3f0 (DDX_Text m_name)
    CString m_name;                // +0x28c the current item's name (DDX_Text 0x3f0)
    CStatic m_addTextFrame;        // +0x290 control 0x3ed (m_addText)
    CStatic m_planetFrame;         // +0x2d0 control 0x459 (m_planet)
    // how many of the shown object can still be injected
    int m_quantity;                // +0x310 the number of objects left (DDX_Text 0x45e)
    // never set (see R-INJ-21 in the .cpp)
    HICON m_hIcon;                 // +0x314 OnQueryDragIcon's result; never set in this file
    CString m_title;               // +0x318 the tab title (m_psp.pszTitle)
    CFont* m_pFont;                // +0x31c the sheet's font (Setup; WM_SETFONT in OnCreate, OnSetFont)
    // the object shown and injected (always the file's first item)
    CShopItem* m_pItem;            // +0x320 the current item (m_items[0]; Inject / ShowItem)
    // the drawing surface for the object picture (Alima.bmp underneath)
    CDIBStatic m_canvas;           // +0x324 Alima.bmp in m_canvasFrame: the items are drawn into its DIB
    CDIBStatic m_planet;           // +0x388 Planet.bmp in m_planetFrame (its palette: OnQueryNewPalette)
    CDIBStatic m_select;           // +0x3ec select.bmp in m_selectFrame
    CDIBStatic m_addText;          // +0x450 AddText.bmp in m_addTextFrame
    CDIBStatic m_chosen;           // +0x4b4 Chosen.bmp in m_chosenFrame
    // a ninth picture control that is never created or used
    CDIBStatic m_unused518;        // +0x518 constructed / destroyed only
    CDIBStatic m_one;              // +0x57c One.bmp in m_oneFrame
    CDIBStatic m_two;              // +0x5e0 Two.bmp in m_twoFrame
    CDIBStatic m_three;            // +0x644 Three.bmp in m_threeFrame
    CBitmapButton m_selectButton;  // +0x6a8 AutoLoad(1000): ON_COMMAND 0x3e8 OnSelect
    CBitmapButton m_injectButton;  // +0x708 AutoLoad(0x3e9): ON_COMMAND 0x3e9 OnInject
    // the canvas area last drawn into
    RECT m_itemRect;               // +0x768 where DrawItem drew the item (canvas coordinates)
    // all items of the open .cob file
    CObArray m_items;              // +0x778 the loaded CShopItems (grow by 4)
    CPropSheet* m_pSheet;          // +0x78c the owning sheet (Setup); OnCreate fails without it
    DWORD m_unknown790;            // +0x790 not used
    // scratch pointer used while loading / freeing items
    CShopItem* m_pNewItem;         // +0x794 the item LoadItems / FreeItems is working on
    // the .cob file the items will be written back to
    CString m_fileName;            // +0x798 the open .cob file (BrowseFile; SaveItems empties it)
    // a game-side script runner that is created but never used (R-INJ-22)
    LONG m_macro;                  // +0x79c the sheet's macro for this page (OnCreate / OnInitDialog: InitMacro(1, m_macro))
    DWORD m_unknown7a0;            // +0x7a0 not used
    // the empty canvas picture, used to wipe the old object away
    CSprite m_background;          // +0x7a4 Alima.bmp: the canvas background (OnSelect clears the canvas with it)
    CWeightFont m_font;            // +0x7bc 12-pixel Swiss (OnInitDialog), the controls' font
    // FALSE once a file was loaded; never set back to TRUE (R-INJ-13)
    BOOL m_saved;                  // +0x7d8 TRUE: nothing to write back (OnInitDialog; LoadItems clears it, OnSelect then saves)
    // TRUE while Inject runs
    BOOL m_busy;                   // +0x7dc an injection is running (OnInject refuses another)
};
#pragma pack(pop)
VALIDATE_SIZE(CObjectInjectorDlg, 0x7e0);
VALIDATE_OFFSET(CObjectInjectorDlg, m_quantityCtrl, 0x8c);
VALIDATE_OFFSET(CObjectInjectorDlg, m_name, 0x28c);
VALIDATE_OFFSET(CObjectInjectorDlg, m_planetFrame, 0x2d0);
VALIDATE_OFFSET(CObjectInjectorDlg, m_quantity, 0x310);
VALIDATE_OFFSET(CObjectInjectorDlg, m_title, 0x318);
VALIDATE_OFFSET(CObjectInjectorDlg, m_pItem, 0x320);
VALIDATE_OFFSET(CObjectInjectorDlg, m_canvas, 0x324);
VALIDATE_OFFSET(CObjectInjectorDlg, m_three, 0x644);
VALIDATE_OFFSET(CObjectInjectorDlg, m_selectButton, 0x6a8);
VALIDATE_OFFSET(CObjectInjectorDlg, m_injectButton, 0x708);
VALIDATE_OFFSET(CObjectInjectorDlg, m_itemRect, 0x768);
VALIDATE_OFFSET(CObjectInjectorDlg, m_items, 0x778);
VALIDATE_OFFSET(CObjectInjectorDlg, m_pSheet, 0x78c);
VALIDATE_OFFSET(CObjectInjectorDlg, m_fileName, 0x798);
VALIDATE_OFFSET(CObjectInjectorDlg, m_macro, 0x79c);
VALIDATE_OFFSET(CObjectInjectorDlg, m_background, 0x7a4);
VALIDATE_OFFSET(CObjectInjectorDlg, m_font, 0x7bc);
VALIDATE_OFFSET(CObjectInjectorDlg, m_saved, 0x7d8);
VALIDATE_OFFSET(CObjectInjectorDlg, m_busy, 0x7dc);
