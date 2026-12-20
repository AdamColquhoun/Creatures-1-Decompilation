// ---- Overview (plain English) ----
// The "Aphrodisiac" shop tab of Breeder's Kit: a little catalogue of objects the player can drop into
// the game world (presumably the breeding aids the kit ships with). Products are read from the data file
// "Aphro" in the game folder; each has a picture, a name, a description, a stock count and a CAOS
// script. Previous / Next flip through the products; the Inject button sends the current product's
// script to the game (which creates the object) and uses up one unit of stock. The remaining stock is
// written back to "Aphro" when the page closes, so it is limited across sessions.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") aphrodisiac (shop item) property page CAddObjectPage (reconstruction; members in
// src/addobjectpage.cpp). CSexSheet holds it as m_addObjectPage (+0x3170; CSexSheet::AddPages adds it with Setup, string 0x6f, file
// "Aphro", bitmap "Shop.bmp"): dialog template IDD 142 (0x8e) with the quantity / description / name statics, the picture frame and
// the Next / Previous / Inject bitmap buttons (DDX_Control 0x45e / 0x42f / 0x45f / 0x45c; AutoLoad 0x460 / 0x45b / 0x461). OnInitDialog
// loads "Addbgd.bmp" (m_background), creates a CDIBStatic picture of m_bitmapName in the frame and reads the item file m_fileName
// (LoadItems: a WORD count + that many CShopItem records); ShowItem / DrawItem show the current item (m_index), OnPrev / OnNext page
// through them, OnInject sends the current item's script (CPropSheet::SendMacro) and decrements its quantity; OnDestroy writes the items
// back (SaveItems) and deletes them.
// FULL DECLARATION (queues 21 / 22, ticks 21-22 prep 2026-12-06, written from BreedersKit.exe's bytes: archive/match/
// verify_addobjectpage_g21.py -> archive/logs/verify-addobjectpage-bytes-g21.log). Replaces the minimal declaration of the tick 13-14
// prep: sizeof 0x424 and the signatures of the constructor, destructor, Setup and TogglePause are kept (src/sexsheet.{h,cpp} and the
// locked sexsheet / breederskitapp suites use them).
// IMPLEMENT_DYNCREATE(CAddObjectPage, CPropertyPage) and the message map are written out in src/addobjectpage.cpp.
// Constructor 0x0040c340 (EH states 0..0x2e): CPropertyPage(0x8e, 0) (MFC40 439), CObArray m_items (MFC40 374), three CString (486),
// CDIBStatic m_unusedPicture (0x00404820), two CWeightFont (0x0040da90), CDIBStatic m_picture, three CBitmapButton built inline
// (CWnd() MFC40 509 + vptr CButton 0x0040f220, four CBitmap: the inline CGdiObject() copy 0x0040d780 + vptr CBitmap 0x00410298, or the
// CBitmap() copy 0x0040d7e0, then vptr CBitmapButton 0x004101d8), CSprite m_background (0x0040bac0), four CStatic (CWnd() + vptr
// 0x0040f2e0), two CString, then vptr 0x004100e0 and the body (m_pSheet, m_macro, m_unknown168, m_pFont, m_pItem, m_index = 0;
// m_items.SetSize(0, 4); SetRect(&m_itemRect, 0, 0, 0, 0); m_description = m_name = ""; m_quantity = 0). m_running, m_paused,
// m_initCount and the CDIBStatic / CWeightFont contents beyond their constructors are left unset.
// Destructor 0x0040c980 (empty body): ~CString m_name / m_description (706), the four ~CStatic (701), ~CSprite (0x0040bb50), the three
// ~CBitmapButton (out-of-line copy 0x0040d9e0: four ~CBitmap 0x0040d8d0 -> ~CGdiObject 0x004052e0, then CButton's destructor import),
// ~CDIBStatic m_picture (0x004048e0), the two ~CWeightFont (0x0040db60), ~CDIBStatic m_unusedPicture, the three ~CString, ~CObArray
// (624), ~CPropertyPage (675).
// ORIGINAL QUIRKs: m_unusedPicture is constructed / destroyed only; m_unknown168 is only zeroed; m_running is written, never read;
// OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result; ShowItem has no lower bound on m_index
// (a negative index reads before the array); DrawItem reads m_pItem->m_pSprite before its m_pItem NULL test; OnInject dereferences
// m_pItem unchecked; LoadItems returns without Close when an allocation fails; SaveItems leaves m_index unchanged.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "weightfont.h"
#include "sprite.h"
#include "shopitem.h"

class CPropSheet;  // src/propsheet.h

// The shop tab: a CShopItem catalogue with a picture, texts and Prev / Next / Inject bitmap buttons.
class CAddObjectPage : public CPropertyPage {  // 0x424 bytes, vtable 0x004100e0 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                               // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x00412720
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCAddObjectPage;    // 0x00412720 ("CAddObjectPage"; _GetBaseClass 0x0040c2e0 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x0040c270
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x0040c310

    enum { IDD = 142 };                                // the dialog template (0x8e)
    CAddObjectPage();                                   // 0x0040c340 (CSexSheet's constructor builds its member)
    virtual ~CAddObjectPage();                          // 0x0040c980 (scalar deleting destructor 0x0040c960, vtable +0x04; CSexSheet's
                                                        // destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x0040c330
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x0040cb80
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x0040cd00 (only the first call does the work: m_initCount)
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x0040ccf0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x0040d630 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x0040d620 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x0040ffe8)
    // Windows message handlers and the four buttons (Inject, Previous, Next, Close).
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x0040cc40 WM_CREATE
    void OnDestroy();                                  // 0x0040ccc0 WM_DESTROY
    void OnPaint();                                    // 0x0040ce80 WM_PAINT
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x0040cef0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x0040cf00 WM_QUERYNEWPALETTE: jmp m_picture.OnQueryNewPalette
    void OnInject();                                   // 0x0040d640 ON_COMMAND(0x461)
    void OnPrev();                                     // 0x0040d700 ON_COMMAND(0x45b)
    void OnNext();                                     // 0x0040d740 ON_COMMAND(0x460)
    void OnCmdClose();                                 // 0x0040d770 ON_COMMAND(0x463): m_pSheet->OnClose()

    // called by CSexSheet (names invented in tick 13, kept: src/sexsheet.cpp calls them)
    // Called by the main window: prepare before adding (title, data file name, picture), pause.
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR name, LPCSTR bitmap, CFont* font);  // 0x0040cf10 (ret 0x14; CSexSheet::AddPages:
                                                        //        string 0x6f, "Aphro", "Shop.bmp")
    void TogglePause();                                 // 0x0040cfe0 (CSexSheet::OnPauseChange)

    // helpers (invented names; callers in the comments)
    // Internal helpers: loading / saving the catalogue and drawing the current product.
    void InitPage();                                   // 0x0040cf90 (OnInitDialog): empty body
    BOOL LoadSettings();                               // 0x0040cfa0 (OnInitDialog): &m_pSheet->m_registry != NULL
    BOOL SaveSettings();                               // 0x0040cfc0 (OnDestroy): the same body
    BOOL LoadItems();                                  // 0x0040d000 (OnInitDialog): reads m_fileName
    BOOL SaveItems();                                  // 0x0040d180 (OnDestroy): writes m_fileName, deletes the items
    BOOL LoadBackground();                             // 0x0040d340 (OnInitDialog): m_background.Load("Addbgd.bmp")
    void ShowItem();                                   // 0x0040d360 (OnInitDialog, LoadItems, OnPrev, OnNext)
    BOOL AddItem(CShopItem* item);                     // 0x0040d430 (LoadItems)
    void DrawItem();                                   // 0x0040d470 (ShowItem)

    static const AFX_MSGMAP messageMap;                // 0x0040ffe8

    // ---- Data ----
    CPropSheet* m_pSheet;          // +0x08c the owning sheet (Setup; 0 from the constructor)
    CObArray m_items;              // +0x090 the CShopItem objects (LoadItems / AddItem; SaveItems deletes them and empties the array)
    CShopItem* m_pItem;            // +0x0a4 the item shown (ShowItem; NULL after SaveItems)
    int m_index;                   // +0x0a8 the index of the item shown (OnPrev / OnNext)
    CString m_title;               // +0x0ac the tab title (Setup; emptied by OnDestroy)
    CString m_bitmapName;          // +0x0b0 the picture's bitmap (Setup: "Shop.bmp"; DrawItem draws m_background only for "Shop.bmp")
    CString m_fileName;            // +0x0b4 the item file (Setup: "Aphro"; emptied by OnDestroy)
    CDIBStatic m_unusedPicture;    // +0x0b8 constructed / destroyed only
    RECT m_itemRect;               // +0x11c the item's last drawn rectangle (DrawItem)
    CWeightFont m_bigFont;         // +0x12c OnInitDialog: Create(17, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL) (name and quantity)
    CWeightFont m_smallFont;       // +0x148 OnInitDialog: Create(14, ...) (description)
    LONG m_macro;                  // +0x164 the sheet's macro (OnCreate: InitMacro)
    DWORD m_unknown168;            // +0x168 only zeroed (constructor)
    CDIBStatic m_picture;          // +0x16c the item picture (created in m_pictureFrame, control 0x474)
    CFont* m_pFont;                // +0x1d0 WM_SETFONT in OnCreate, OnSetFont (Setup)
    CBitmapButton m_nextButton;    // +0x1d4 control 0x460
    CBitmapButton m_injectButton;  // +0x234 control 0x461
    CBitmapButton m_prevButton;    // +0x294 control 0x45b
    BOOL m_running;                // +0x2f4 !m_paused after TogglePause (never read)
    BOOL m_paused;                 // +0x2f8 the sheet's pause state (OnInitDialog: IsPaused; TogglePause); OnInject does nothing while set
    CSprite m_background;          // +0x2fc "Addbgd.bmp" (LoadBackground; DrawItem)
    int m_initCount;               // +0x314 OnInitDialog's call count (Setup: 0)
    CStatic m_quantityCtrl;        // +0x318 control 0x45e
    CStatic m_pictureFrame;        // +0x358 control 0x42f (the picture's parent)
    CStatic m_descriptionCtrl;     // +0x398 control 0x45f
    CStatic m_nameCtrl;            // +0x3d8 control 0x45c
    CString m_description;         // +0x418 DDX_Text 0x45f (at most 0x400 characters)
    CString m_name;                // +0x41c DDX_Text 0x45c (at most 0x100 characters)
    int m_quantity;                // +0x420 DDX_Text 0x45e (0..0x100)
};
VALIDATE_SIZE(CAddObjectPage, 0x424);
VALIDATE_OFFSET(CAddObjectPage, m_pSheet, 0x8c);
VALIDATE_OFFSET(CAddObjectPage, m_items, 0x90);
VALIDATE_OFFSET(CAddObjectPage, m_pItem, 0xa4);
VALIDATE_OFFSET(CAddObjectPage, m_index, 0xa8);
VALIDATE_OFFSET(CAddObjectPage, m_title, 0xac);
VALIDATE_OFFSET(CAddObjectPage, m_bitmapName, 0xb0);
VALIDATE_OFFSET(CAddObjectPage, m_fileName, 0xb4);
VALIDATE_OFFSET(CAddObjectPage, m_unusedPicture, 0xb8);
VALIDATE_OFFSET(CAddObjectPage, m_itemRect, 0x11c);
VALIDATE_OFFSET(CAddObjectPage, m_bigFont, 0x12c);
VALIDATE_OFFSET(CAddObjectPage, m_smallFont, 0x148);
VALIDATE_OFFSET(CAddObjectPage, m_macro, 0x164);
VALIDATE_OFFSET(CAddObjectPage, m_unknown168, 0x168);
VALIDATE_OFFSET(CAddObjectPage, m_picture, 0x16c);
VALIDATE_OFFSET(CAddObjectPage, m_pFont, 0x1d0);
VALIDATE_OFFSET(CAddObjectPage, m_nextButton, 0x1d4);
VALIDATE_OFFSET(CAddObjectPage, m_injectButton, 0x234);
VALIDATE_OFFSET(CAddObjectPage, m_prevButton, 0x294);
VALIDATE_OFFSET(CAddObjectPage, m_running, 0x2f4);
VALIDATE_OFFSET(CAddObjectPage, m_paused, 0x2f8);
VALIDATE_OFFSET(CAddObjectPage, m_background, 0x2fc);
VALIDATE_OFFSET(CAddObjectPage, m_initCount, 0x314);
VALIDATE_OFFSET(CAddObjectPage, m_quantityCtrl, 0x318);
VALIDATE_OFFSET(CAddObjectPage, m_pictureFrame, 0x358);
VALIDATE_OFFSET(CAddObjectPage, m_descriptionCtrl, 0x398);
VALIDATE_OFFSET(CAddObjectPage, m_nameCtrl, 0x3d8);
VALIDATE_OFFSET(CAddObjectPage, m_description, 0x418);
VALIDATE_OFFSET(CAddObjectPage, m_name, 0x41c);
VALIDATE_OFFSET(CAddObjectPage, m_quantity, 0x420);
