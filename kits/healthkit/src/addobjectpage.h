// ---- Overview (plain English) ----
// The "Doctor's page" tab: a little shop window. It shows one item at a time (picture, name,
// description, how many are left) with Previous / Next buttons, and a button that "uses" the item. The
// items come from the data file "Health" in the game folder; the shipped one holds Feverfew ("reduces
// sleepiness and exhaustion"), Morning Glory ("reduces pain and hunger") and Cheese. Using an item sends
// its CAOS script to the game: each script creates the herb or food as a new object and puts it on the
// player's hand pointer, to be dropped near the norn (see OnInject in addobjectpage.cpp).
//
// HealthKit.exe (Creatures 1 applet "Health Kit") "Doctor's page" CAddObjectPage (reconstruction; members in src/addobjectpage.cpp; the
// class name is the program's own, from its runtime-class record "CAddObjectPage" 0x004161cc). CHealthSheet holds it as m_addObjectPage
// (+0x3ebc; CHealthSheet::AddPages 0x00410100 adds it with Setup, string 0x6f "Doctor's page", file "Health", bitmap "Black.bmp"):
// dialog template IDD 142 (0x8e, "Add Object") with the quantity / description / name statics, the picture frame, the Next / Previous /
// Inject bitmap buttons and the close button (DDX_Control 0x45e / 0x42f / 0x45f / 0x45c; AutoLoad 0x460 / 0x45b / 0x461; ON_COMMAND
// 0x463). OnInitDialog loads "Addbgd.bmp" (m_background), creates a CDIBStatic picture of m_bitmapName in the frame and reads the item
// file m_fileName (LoadItems: a WORD count + that many CShopItem records); ShowItem / DrawItem show the current item (m_index), OnPrev /
// OnNext page through them, OnInject sends the current item's script (CPropSheet::SendMacro) and decrements its quantity; OnDestroy
// writes the items back (SaveItems) and deletes them.
// FULL DECLARATION (queues 20 / 21, queue groups 20-21 prep 2026-12-12, checked against HealthKit.exe's bytes:
// archive/match/verify_ported_g20_21.py -> archive/logs/verify-ported-g20-21.log). Replaces the minimal declaration of the queue groups
// 18-19 prep: sizeof 0x424 and the signatures of the constructor, destructor, Setup and TogglePause are kept (src/healthsheet.{h,cpp} and
// the locked healthsheet / healthkitapp suites use them). The layout is Breeder's Kit's CAddObjectPage (applets/breederskit
// src/addobjectpage.h, read-only; the same source): every member offset is the same; +0x168 is RunScript's result here (Breeder's Kit's
// m_unknown168, which has no RunScript).
// IMPLEMENT_DYNCREATE(CAddObjectPage, CPropertyPage) and the message map are written out in src/addobjectpage.cpp.
// Constructor 0x00404320 (EH states 0..0x2e): CPropertyPage(0x8e, 0) (MFC40 439), CObArray m_items (MFC40 374), three CString (486),
// CDIBStatic m_unusedPicture (0x0040a1d0), two CWeightFont (0x004081a0), CDIBStatic m_picture, three CBitmapButton built inline
// (CWnd() MFC40 509 + vptr CButton 0x00412728, four CBitmap: the inline CGdiObject() copy 0x00405dc0 + vptr CBitmap 0x004128a8, or the
// CBitmap() copy 0x00405e20, then vptr CBitmapButton 0x004127e8), CSprite m_background (0x0040e530), four CStatic (CWnd() + vptr
// 0x00412260), two CString, then vptr 0x00412630 and the body (m_pSheet, m_macro, m_scriptLoaded, m_pFont, m_pItem, m_index = 0;
// m_items.SetSize(0, 4); SetRect(&m_itemRect, 0, 0, 0, 0); m_description = m_name = ""; m_quantity = 0). m_running, m_paused,
// m_initCount and the CDIBStatic / CWeightFont contents beyond their constructors are left unset.
// Destructor 0x00404960 (empty body): ~CString m_name / m_description (706), the four ~CStatic (701), ~CSprite (0x0040e640), the three
// ~CBitmapButton (out-of-line copy 0x00406040: four ~CBitmap 0x00405f10 -> ~CGdiObject 0x00401460, then CButton's destructor import),
// ~CDIBStatic m_picture (0x0040a290), the two ~CWeightFont (0x00408270), ~CDIBStatic m_unusedPicture, the three ~CString, ~CObArray
// (624), ~CPropertyPage (675).
// UNREFERENCED members (no caller, no vtable / message-map entry; kept as the program has them): CheckWindow 0x00404f80 (invented name),
// LoadPalette 0x00404fe0 (the siblings' page LoadPalette, GetString's default NULL here), AddSpriteItem 0x00405610 (invented name: one
// frame of a .spr file as a new shop item), RunScript 0x00405c10 (Breeder's Kit's CPregnancyPage::RunScript on +0x164 / +0x168).
// ORIGINAL QUIRKs: m_unusedPicture is constructed / destroyed only; m_scriptLoaded is written only by the unreferenced RunScript;
// m_running is written, never read; OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result;
// ShowItem has no lower bound on m_index (a negative index reads before the array); DrawItem reads m_pItem->m_pSprite before its m_pItem
// NULL test, and redraws m_background only for a "Shop.bmp" page (this program's page is "Black.bmp"); OnInject dereferences m_pItem
// unchecked; LoadItems returns without Close when an allocation fails; SaveItems leaves m_index unchanged; CheckWindow returns TRUE on
// both paths; LoadPalette returns -1 when the registry key cannot be opened and passes GetString a NULL default; AddSpriteItem leaks the
// new CSprite when Create's block or the CShopItem allocation fails and ignores every Read / Seek result.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "dibstatic.h"
#include "weightfont.h"
#include "sprite.h"
#include "shopitem.h"

class CPropSheet;  // src/propsheet.h

// One tab of the sheet. The class is shared with Breeder's Kit's add-object page.
class CAddObjectPage : public CPropertyPage {  // 0x424 bytes, vtable 0x00412630 (61 slots: CPropertyPage's with +0x00 / +0x04 / +0x30 /
                                               // +0x88 / +0xc0 / +0xc4 / +0xdc / +0xe0 overridden, no new virtual), CRuntimeClass 0x004161e0
public:
    // DECLARE_DYNCREATE members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static const CRuntimeClass classCAddObjectPage;    // 0x004161e0 ("CAddObjectPage"; _GetBaseClass 0x004042c0 returns
                                                       // RUNTIME_CLASS(CPropertyPage), MFC40 data 1662)
    static CObject* __stdcall CreateObject();          // 0x00404250
    virtual CRuntimeClass* GetRuntimeClass() const;    // vtable +0x00, 0x004042f0

    enum { IDD = 142 };                                // the dialog template (0x8e)
    CAddObjectPage();                                   // 0x00404320 (CHealthSheet's constructors build its member)
    virtual ~CAddObjectPage();                          // 0x00404960 (scalar deleting destructor 0x00404940, vtable +0x04; CHealthSheet's
                                                        // destructor)
    virtual const AFX_MSGMAP* GetMessageMap() const;   // vtable +0x30, 0x00404310
    virtual void DoDataExchange(CDataExchange* pDX);   // vtable +0x88, 0x00404b60
    virtual BOOL OnInitDialog();                       // vtable +0xc0, 0x00404ce0 (only the first call does the work: m_initCount)
    virtual void OnSetFont(CFont* pFont);              // vtable +0xc4, 0x00404cd0 (CDialog's virtual; ignores pFont)
    virtual BOOL OnSetActive();                        // vtable +0xdc, 0x00405c70 (jmp CPropertyPage::OnSetActive)
    virtual BOOL OnKillActive();                       // vtable +0xe0, 0x00405c60 (jmp CPropertyPage::OnKillActive)

    // message handlers (message map 0x00412538)
    int OnCreate(LPCREATESTRUCT lpCreateStruct);       // 0x00404c20 WM_CREATE
    void OnDestroy();                                  // 0x00404ca0 WM_DESTROY
    void OnPaint();                                    // 0x00404e60 WM_PAINT
    void OnPaletteChanged(CWnd* pFocusWnd);            // 0x00404ed0 WM_PALETTECHANGED
    BOOL OnQueryNewPalette();                          // 0x00404ee0 WM_QUERYNEWPALETTE: jmp m_picture.OnQueryNewPalette
    void OnInject();                                   // 0x00405c80 ON_COMMAND(0x461)
    void OnPrev();                                     // 0x00405d40 ON_COMMAND(0x45b)
    void OnNext();                                     // 0x00405d80 ON_COMMAND(0x460)
    void OnCmdClose();                                 // 0x00405db0 ON_COMMAND(0x463): m_pSheet->OnClose()

    // called by CHealthSheet (names from Breeder's Kit, kept: src/healthsheet.cpp calls them)
    BOOL Setup(CPropSheet* sheet, LPCSTR title, LPCSTR name, LPCSTR bitmap, CFont* font);  // 0x00404ef0 (ret 0x14; CHealthSheet::AddPages
                                                        //        0x00410100: string 0x6f, "Health", "Black.bmp")
    void TogglePause();                                 // 0x00405290 (CHealthSheet::OnPauseChange 0x00410430)

    // helpers (invented names; callers in the comments)
    void InitPage();                                   // 0x00404f70 (OnInitDialog): empty body
    BOOL LoadSettings();                               // 0x00404fa0 (OnInitDialog): &m_pSheet->m_registry != NULL
    BOOL SaveSettings();                               // 0x00404fc0 (OnDestroy): the same body
    BOOL LoadItems();                                  // 0x004052b0 (OnInitDialog): reads m_fileName
    BOOL SaveItems();                                  // 0x00405430 (OnDestroy): writes m_fileName, deletes the items
    BOOL LoadBackground();                             // 0x004055f0 (OnInitDialog): m_background.Load("Addbgd.bmp")
    void ShowItem();                                   // 0x00405950 (OnInitDialog, LoadItems, OnPrev, OnNext)
    BOOL AddItem(CShopItem* item);                     // 0x00405a20 (LoadItems, AddSpriteItem)
    void DrawItem();                                   // 0x00405a60 (ShowItem)

    // UNREFERENCED members (no caller in HealthKit.exe; invented names marked)
    BOOL CheckWindow();                                // 0x00404f80 (invented name): TRUE on both paths of GetSafeHwnd()'s test
    BOOL LoadPalette(RGBQUAD* pColors);                // 0x00404fe0: "palette.dta" in the registry's palette directory (-1: no
                                                       //            registry key)
    BOOL AddSpriteItem(LPCSTR name, LPCSTR description, LPCSTR script, LPCSTR fileName, int index, int quantity);  // 0x00405610
                                                       //            (invented name; RET 0x18): frame <index> of <Image Directory>
                                                       //            <fileName>.spr as a new CShopItem (AddItem)
    BOOL RunScript(LPCSTR script);                     // 0x00405c10: m_pSheet->LoadScript(m_macro, script) -> m_scriptLoaded

    static const AFX_MSGMAP messageMap;                // 0x00412538

    CPropSheet* m_pSheet;          // +0x08c the owning sheet (Setup; 0 from the constructor)
    CObArray m_items;              // +0x090 the CShopItem objects (LoadItems / AddItem; SaveItems deletes them and empties the array)
    CShopItem* m_pItem;            // +0x0a4 the item shown (ShowItem; NULL after SaveItems)
    int m_index;                   // +0x0a8 the index of the item shown (OnPrev / OnNext)
    CString m_title;               // +0x0ac the tab title (Setup; emptied by OnDestroy)
    CString m_bitmapName;          // +0x0b0 the picture's bitmap (Setup: "Black.bmp"; DrawItem draws m_background only for "Shop.bmp")
    CString m_fileName;            // +0x0b4 the item file (Setup: "Health"; emptied by OnDestroy)
    CDIBStatic m_unusedPicture;    // +0x0b8 constructed / destroyed only
    RECT m_itemRect;               // +0x11c the item's last drawn rectangle (DrawItem)
    CWeightFont m_bigFont;         // +0x12c OnInitDialog: Create(17, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL) (name and quantity)
    CWeightFont m_smallFont;       // +0x148 OnInitDialog: Create(14, ...) (description)
    LONG m_macro;                  // +0x164 the sheet's macro (OnCreate: InitMacro)
    BOOL m_scriptLoaded;           // +0x168 RunScript's result (constructor: 0; Breeder's Kit's m_unknown168)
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
VALIDATE_OFFSET(CAddObjectPage, m_scriptLoaded, 0x168);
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
