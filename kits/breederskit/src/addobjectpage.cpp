// ---- Overview (plain English) ----
// The shop ("Aphrodisiac") tab. OnInitDialog loads the background art "Addbgd.bmp", the page picture
// ("Shop.bmp") and the product catalogue file ("Aphro": a 2-byte count, then that many CShopItem records:
// stock, CAOS script, picture, name, description). ShowItem / DrawItem display the current product.
// OnInject sends its CAOS script with CPropSheet::SendMacro, i.e. in a fresh mode-0 game script holder
// ("start this script running in the world"); the scripts come from the data file, so what exactly they
// create is not visible here. OnDestroy writes the catalogue (with the reduced stock) back to the file.
//
// Queues 21 / 22 batches (2026-12-06, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated (Setup: rerun alone after a no-code round).
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") aphrodisiac
// (shop item) page CAddObjectPage (reconstruction; queues 21 / 22 = CAddObjectPage A / B, ticks 21-22 prep 2026-12-06). Every body
// written from BreedersKit.exe's disassembly (archive/match/verify_addobjectpage_g21.py -> archive/logs/verify-addobjectpage-bytes-g21.log).
// Masked byte-identical to CFertilityPage (modulo relocated dwords / call targets): GetRuntimeClass, GetMessageMap, OnPaletteChanged,
// LoadSettings, SaveSettings, OnKillActive, OnSetActive, OnCmdClose (= Funeral Kit CPhotoPage::OnCmdClose 0x004033c0). Same code with
// other immediates (field offsets / block size / string): CreateObject (CFertilityPage 0x004084f0: 0x424), OnSetFont (CFertilityPage
// 0x00408e40: +0x1d0), TogglePause (CFertilityPage 0x0040a890: +0x2f8 / +0x2f4), LoadBackground (CFertilityPage::LoadBitmaps 0x00409b20
// and Injector CObjectInjectorDlg::LoadBackground 0x00403bf0: "Addbgd.bmp", +0x2fc), AddItem (Funeral Kit CPhotoPage::AddPhoto
// 0x004030d0: the page's DIB at +0x1b4 instead of +0xf8). The rest is NEW.
// The reference bodies are refs/addobjectpage/ref.cpp. Class declaration (members, constructor / destructor layout): src/addobjectpage.h.
// IMPLEMENT_DYNCREATE(CAddObjectPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x0040c2e0 _GetBaseClass and 0x0040c320 _GetBaseMessageMap (the static functions below), 0x0040c2f0
// / 0x0040c300 the AFX_CLASSINIT initializer, 0x0040c960 the scalar deleting destructor and the EH funclets (CreateObject 0x0040c2d5;
// constructor 0x0040c6c7..0x0040c955; destructor 0x0040ca6a..0x0040cb70; LoadItems 0x0040d158 / 0x0040d16a; SaveItems 0x0040d309 /
// 0x0040d321 / 0x0040d333; OnInject 0x0040d6f2), the inline CGdiObject() / CBitmap() copies 0x0040d780 / 0x0040d7e0 and the out-of-line
// ~CBitmapButton / ~CBitmap / ~CGdiObject copies 0x0040d9e0 / 0x0040d8d0 / 0x004052e0 (CBitmapButton is built inline). The base handlers
// are MFC 4.0 inlines: CWnd::OnCreate / OnDestroy / OnPaint = Default(); CWnd::SetFont = SendMessage(WM_SETFONT, GetSafeHandle(),
// TRUE); CWnd::Invalidate / GetClientRect = the USER32 calls on m_hWnd; CString::Compare = _mbscmp.
// ORIGINAL QUIRKs: m_unusedPicture is constructed / destroyed only; m_unknown168 is only zeroed; m_running is written, never read;
// OnSetFont ignores its argument (m_pFont); OnCreate overwrites m_macro with InitMacro's result (0 fails the creation); ShowItem checks
// m_index against the upper bound only (a negative index reads before the array); DrawItem reads m_pItem->m_pSprite before its m_pItem
// NULL test; OnInject dereferences m_pItem unchecked; LoadItems returns FALSE without ar.Close() / file.Close() when an allocation fails
// (the items read so far stay in m_items); SaveItems leaves m_index unchanged. Uninitialised reads: the constructor leaves m_running,
// m_paused and m_initCount unset; the suite gives each an explicit value.
#include <windows.h>
#include "addobjectpage.h"
#include "propsheet.h"
#include "shopitem.h"
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CAddObjectPage)
// RE_HOOK(CreateObject, 0x0040c270)
// RE_HOOK(GetRuntimeClass, 0x0040c310)
// RE_HOOK(GetMessageMap, 0x0040c330)
// RE_HOOK(CAddObjectPage, 0x0040c340)
// RE_HOOK(~CAddObjectPage, 0x0040c980)
// RE_HOOK(DoDataExchange, 0x0040cb80)
// RE_HOOK(OnCreate, 0x0040cc40)
// RE_HOOK(OnDestroy, 0x0040ccc0)
// RE_HOOK(OnSetFont, 0x0040ccf0)
// RE_HOOK(OnInitDialog, 0x0040cd00)
// RE_HOOK(OnPaint, 0x0040ce80)
// RE_HOOK(OnPaletteChanged, 0x0040cef0)
// RE_HOOK(OnQueryNewPalette, 0x0040cf00)
// RE_HOOK(Setup, 0x0040cf10)
// RE_HOOK(InitPage, 0x0040cf90)
// RE_HOOK(LoadSettings, 0x0040cfa0)
// RE_HOOK(SaveSettings, 0x0040cfc0)
// RE_HOOK(TogglePause, 0x0040cfe0)
// RE_HOOK(LoadItems, 0x0040d000)
// RE_HOOK(SaveItems, 0x0040d180)
// RE_HOOK(LoadBackground, 0x0040d340)
// RE_HOOK(ShowItem, 0x0040d360)
// RE_HOOK(AddItem, 0x0040d430)
// RE_HOOK(DrawItem, 0x0040d470)
// RE_HOOK(OnKillActive, 0x0040d620)
// RE_HOOK(OnSetActive, 0x0040d630)
// RE_HOOK(OnInject, 0x0040d640)
// RE_HOOK(OnPrev, 0x0040d700)
// RE_HOOK(OnNext, 0x0040d740)
// RE_HOOK(OnCmdClose, 0x0040d770)

// Runtime-type plumbing: the parent class is CPropertyPage.
static CRuntimeClass* __stdcall CAddObjectPage_GetBaseClass()  // 0x0040c2e0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CAddObjectPage::classCAddObjectPage = {
    "CAddObjectPage", sizeof(CAddObjectPage), 0xFFFF, &CAddObjectPage::CreateObject, &CAddObjectPage_GetBaseClass, NULL};  // 0x00412720
static const AFX_CLASSINIT _init_CAddObjectPage(RUNTIME_CLASS(CAddObjectPage));

static const AFX_MSGMAP* __stdcall CAddObjectPage_GetBaseMessageMap()  // 0x0040c320
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// message map 0x0040ffe8 (entries 0x0040fff0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_COMMAND(0x460, OnNext), ON_COMMAND(0x45b,
// OnPrev), ON_COMMAND(0x461, OnInject), ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x463, OnCmdClose)
// Windows messages and button commands handled by this page.
static const AFX_MSGMAP_ENTRY CAddObjectPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CAddObjectPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CAddObjectPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CAddObjectPage::OnPaint},
    {WM_COMMAND, 0, 0x460, 0x460, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CAddObjectPage::OnNext},
    {WM_COMMAND, 0, 0x45b, 0x45b, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CAddObjectPage::OnPrev},
    {WM_COMMAND, 0, 0x461, 0x461, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CAddObjectPage::OnInject},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CAddObjectPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CAddObjectPage::OnQueryNewPalette},
    {WM_COMMAND, 0, 0x463, 0x463, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CAddObjectPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CAddObjectPage::messageMap = {&CAddObjectPage_GetBaseMessageMap, CAddObjectPage_messageEntries};

// Builds a new page (MFC dynamic creation).
// 0x0040c270
CObject* __stdcall CAddObjectPage::CreateObject()
{
    return new CAddObjectPage;
}

// MFC boilerplate: runtime type record.
// 0x0040c310
CRuntimeClass* CAddObjectPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CAddObjectPage::classCAddObjectPage;
}

// MFC boilerplate: message routing table.
// 0x0040c330
const AFX_MSGMAP* CAddObjectPage::GetMessageMap() const
{
    return &CAddObjectPage::messageMap;
}

// Constructor: empty catalogue (grows 4 entries at a time), first product, empty texts.
// 0x0040c340
CAddObjectPage::CAddObjectPage() : CPropertyPage(CAddObjectPage::IDD)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_unknown168 = 0;
    m_pFont = NULL;
    m_pItem = NULL;
    m_index = 0;
    m_items.SetSize(0, 4);
    ::SetRect(&m_itemRect, 0, 0, 0, 0);
    m_description = "";
    m_name = "";
    m_quantity = 0;
}

// Destructor: nothing by hand.
// 0x0040c980
CAddObjectPage::~CAddObjectPage()
{
}

// Links the controls and exchanges the shown texts: description (max 1024 chars), name (max 256),
// stock count (0..256).
// 0x0040cb80
void CAddObjectPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x45e, m_quantityCtrl);
    DDX_Control(pDX, 0x42f, m_pictureFrame);
    DDX_Control(pDX, 0x45f, m_descriptionCtrl);
    DDX_Control(pDX, 0x45c, m_nameCtrl);
    DDX_Text(pDX, 0x45f, m_description);
    DDV_MaxChars(pDX, m_description, 0x400);
    DDX_Text(pDX, 0x45c, m_name);
    DDV_MaxChars(pDX, m_name, 0x100);
    DDX_Text(pDX, 0x45e, m_quantity);
    DDV_MinMaxInt(pDX, m_quantity, 0, 0x100);
}

// Page window created: needs its sheet; gets a mode-1 game script holder (not used afterwards: OnInject
// goes through SendMacro's own temporary holder) and applies the font.
// 0x0040cc40
int CAddObjectPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if ((int)Default() == -1)
        return -1;
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0)
        return -1;
    if (m_pFont != NULL)
        ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// Page going away: write the catalogue back (saving the remaining stock) and free it.
// 0x0040ccc0
void CAddObjectPage::OnDestroy()
{
    SaveSettings();
    SaveItems();
    m_title.Empty();
    m_fileName.Empty();
    Default();
}

// Always uses the kit's font, whatever Windows suggests.
// 0x0040ccf0
void CAddObjectPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Page ready (first time only): load the art, give the three bitmap buttons their pictures (AutoLoad
// looks for bitmap resources named after the button's caption), create the picture inside its frame,
// read the catalogue, set fonts (17 px for name and stock, 14 px for the description) and show the
// first product.
// 0x0040cd00
BOOL CAddObjectPage::OnInitDialog()
{
    // Only the first call does anything (the dialog may be initialised again when the tab is re-shown).
    if (++m_initCount != 1)
        return FALSE;

    CPropertyPage::OnInitDialog();
    m_paused = m_pSheet->IsPaused();
    LoadBackground();
    InitPage();
    m_nextButton.AutoLoad(0x460, this);
    m_prevButton.AutoLoad(0x45b, this);
    m_injectButton.AutoLoad(0x461, this);

    RECT rect;
    m_pictureFrame.GetClientRect(&rect);
    m_picture.Create(&m_pictureFrame, rect, m_bitmapName, 0x474, 1, NULL);

    LoadItems();

    m_bigFont.Create(0x11, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL);
    m_smallFont.Create(0xe, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL);

    ::SendMessage(m_nameCtrl.m_hWnd, WM_SETFONT, (WPARAM)m_bigFont.GetSafeHandle(), TRUE);
    ::SendMessage(m_descriptionCtrl.m_hWnd, WM_SETFONT, (WPARAM)m_smallFont.GetSafeHandle(), TRUE);
    ::SendMessage(m_quantityCtrl.m_hWnd, WM_SETFONT, (WPARAM)m_bigFont.GetSafeHandle(), TRUE);

    LoadSettings();
    ShowItem();
    // REVIEW-QUIRK R-BRK-42: OnPaint is called directly here (and in LoadItems), outside any WM_PAINT. Its
    // Default() then passes the message currently being handled (WM_INITDIALOG) to the default window
    // procedure a second time, instead of painting. It works out harmless, but the intent (force a repaint)
    // is only achieved by the InvalidateRect calls inside.
    OnPaint();
    return TRUE;
}

// Paint: mark the page, the three text boxes and the three buttons for repainting, then default painting.
// 0x0040ce80
void CAddObjectPage::OnPaint()
{
    ::InvalidateRect(m_hWnd, NULL, FALSE);
    m_descriptionCtrl.Invalidate(TRUE);
    m_nameCtrl.Invalidate(TRUE);
    m_quantityCtrl.Invalidate(TRUE);
    m_nextButton.Invalidate(FALSE);
    m_prevButton.Invalidate(FALSE);
    m_injectButton.Invalidate(FALSE);
    Default();
}

// Another window changed the palette: re-apply ours unless the change came from this page.
// 0x0040cef0
void CAddObjectPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// We may set the palette: realise the picture's palette.
// 0x0040cf00
BOOL CAddObjectPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Prepares the page before it is added: sheet, picture file, title, catalogue file name, font;
// no tab icon.
// 0x0040cf10
BOOL CAddObjectPage::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR name, LPCSTR bitmap, CFont* font)
{
    m_pSheet = sheet;
    m_bitmapName = bitmap;
    m_title = title;
    m_fileName = name;
    m_initCount = 0;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USEHICON;
    m_psp.hIcon = NULL;
    m_pFont = font;
    return TRUE;
}

// Empty hook.
// 0x0040cf90
void CAddObjectPage::InitPage()
{
}

// "Load settings": an empty stub (tests a pointer that cannot be NULL).
// 0x0040cfa0
BOOL CAddObjectPage::LoadSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// "Save settings": the same empty stub.
// 0x0040cfc0
BOOL CAddObjectPage::SaveSettings()
{
    // m_pSheet is at this+0x8c, m_registry is at +0x94 in CPropSheet;
    // compiles to (m_pSheet != (CPropSheet*)-0x94), result 0 or 1
    return &m_pSheet->m_registry != NULL;
}

// Pause / unpause (while paused the Inject button does nothing).
// 0x0040cfe0
void CAddObjectPage::TogglePause()
{
    m_paused = (m_paused == 0);
    m_running = (m_paused == 0);
}

// Reads the catalogue file: a 2-byte count, then each product. A missing file just leaves the shop empty.
// 0x0040d000
BOOL CAddObjectPage::LoadItems()
{
    CFile file;
    if (!file.Open(m_fileName, CFile::modeRead, NULL))
        return FALSE;

    CArchive ar(&file, CArchive::load, 0x1000, NULL);

    if (ar.m_lpBufMax < ar.m_lpBufCur + 2)
        ar.FillBuffer(ar.m_lpBufCur + 2 - ar.m_lpBufMax);
    WORD count = *(WORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 2;

    int i = 0;
    if (count != 0) {
        do {
            // (A product record that is cut short makes the archive throw an MFC exception, which is not caught here.)
            CShopItem* item = new CShopItem;
            if (item == NULL)
                return FALSE;
            ++i;
            item->Serialize(ar);
            AddItem(item);
        } while (i < (int)count);
    }

    ShowItem();
    OnPaint();
    ar.Close();
    file.Close();
    return TRUE;
}

// Writes the catalogue back to its file (count, then each product, with the current stock) and deletes
// the product objects. Called when the page closes.
// 0x0040d180
BOOL CAddObjectPage::SaveItems()
{
    CFile file;
    CFileException e;
    // REVIEW-BUG R-BRK-41: the file is rewritten from whatever is in memory, even if LoadItems never managed
    // to read it (file locked or unreadable at start-up, or a read that stopped early). In that case the
    // player's catalogue file is replaced by an empty or partial one when the kit closes, and the missing
    // products are gone for good.
    if (!file.Open(m_fileName, CFile::modeCreate | CFile::modeWrite, &e))
    {
        e.ReportError(0, 0);
        return FALSE;
    }
    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    ar << (WORD)m_items.m_nSize;
    for (int i = 0; i < m_items.m_nSize; ++i)
    {
        CObject* obj = m_items.m_pData[i];
        if (obj != NULL)
        {
            obj->Serialize(ar);
            delete obj;
        }
    }
    ar.Close();
    file.Close();
    m_items.SetSize(0, -1);
    m_pItem = NULL;
    return TRUE;
}

// Loads the background art drawn behind each product.
// 0x0040d340
BOOL CAddObjectPage::LoadBackground()
{
    return m_background.Load("Addbgd.bmp");
}

// Shows product number m_index: draws its picture, copies its texts and stock into the controls.
// 0x0040d360
void CAddObjectPage::ShowItem()
{
    if (m_items.m_nSize - 1 < m_index)
        return;

    m_pItem = (CShopItem*)m_items.m_pData[m_index];
    if (m_pItem == NULL)
        return;

    DrawItem();
    m_description = m_pItem->m_description;
    m_name = m_pItem->m_name;
    m_quantity = m_pItem->m_quantity;
    ::InvalidateRect(m_descriptionCtrl.m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_nameCtrl.m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_quantityCtrl.m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_nextButton.m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_prevButton.m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_injectButton.m_hWnd, NULL, FALSE);
    UpdateData(FALSE);
}

// Appends a product to the catalogue and tells it which bitmap it is drawn into.
// 0x0040d430
BOOL CAddObjectPage::AddItem(CShopItem* item)
{
    if (item == NULL)
        return FALSE;
    m_items.SetAtGrow(m_items.m_nSize, item);
    item->m_pCanvas = m_picture.m_pDIB;
    return TRUE;
}

// Draws the current product centred in the page picture: rub out the previous product's area with
// palette colour 0xf3 (the background colour), repaint a fixed patch of the background art
// (104,115)-(212,226) when the page picture is "Shop.bmp", draw the product (transparent), then copy
// the union of the old and new areas to the screen.
// 0x0040d470
void CAddObjectPage::DrawItem()
{
    CSprite* sprite = m_pItem->m_pSprite;
    POINT bgPos = { 0x68, 0x73 };
    RECT bgRect;
    ::SetRect(&bgRect, 0x68, 0x73, 0xd4, 0xe2);

    int width = sprite->m_width;
    int height = sprite->m_height;
    int dibWidth = m_picture.m_pDIB->m_pBMI->bmiHeader.biWidth;
    int dibHeight = m_picture.m_pDIB->m_pBMI->bmiHeader.biHeight;

    POINT pos = { 0, 0 };
    if (width < dibWidth)
        pos.x = (dibWidth - width) >> 1;
    if (height < dibHeight)
        pos.y = (dibHeight - height) >> 1;

    // (Starts from an empty rectangle, so the first call fills nothing.)
    m_picture.m_pDIB->FillRect(0xf3, &m_itemRect);

    RECT oldRect;
    oldRect.left = m_itemRect.left;
    oldRect.top = m_itemRect.top;
    oldRect.right = m_itemRect.right;
    oldRect.bottom = m_itemRect.bottom;

    if (m_bitmapName.Compare("Shop.bmp") == 0)
    {
        m_background.Draw(m_picture.m_pDIB, FALSE, &bgPos, &bgRect);
        m_picture.Draw(NULL, 0, 0);
        ::InvalidateRect(m_hWnd, NULL, FALSE);
    }

    if (m_pItem != NULL)
        m_pItem->Draw(m_picture.m_pDIB, &pos, TRUE);

    if (height <= dibHeight)
        dibHeight = height;
    int clampedWidth = dibWidth;
    if (width <= dibWidth)
        clampedWidth = width;

    ::SetRect(&m_itemRect, pos.x, pos.y, clampedWidth + pos.x, dibHeight + pos.y);

    RECT both;
    ::UnionRect(&both, &oldRect, &m_itemRect);
    RECT redraw;
    redraw.left = both.left;
    redraw.top = both.top;
    redraw.right = both.right;
    redraw.bottom = both.bottom;
    m_picture.Draw(&redraw, 0, 0);
}

// Leaving the tab: standard behaviour.
// 0x0040d620
BOOL CAddObjectPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: standard behaviour.
// 0x0040d630
BOOL CAddObjectPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// The Inject button: unless paused or out of stock, send the product's CAOS script to the game and,
// if the game accepted it, use up one unit of stock.
// 0x0040d640
void CAddObjectPage::OnInject()
{
    // Note: because of R-BRK-10 (sexsheet.cpp) the pages' pause flag can end up set while the window says it
    // is running; the button then silently does nothing.
    if (m_paused)
        return;

    int quantity = m_pItem->m_quantity;
    if (quantity == 0)
        return;

    CString script;
    script = m_pItem->m_script;
    if (m_pSheet->SendMacro(script))
    {
        m_pItem->m_quantity = quantity - 1;
        m_quantity = m_pItem->m_quantity;
        UpdateData(FALSE);
    }
}

// Previous button: step back, wrapping round to the last product.
// 0x0040d700
void CAddObjectPage::OnPrev()
{
    if (--m_index < 0) {
        if (m_items.m_nSize - 1 < 0) {
            m_index = 0;
            ShowItem();
            return;
        }
        m_index = m_items.m_nSize - 1;
    }
    ShowItem();
    return;
}

// Next button: step forward, wrapping round to the first product.
// 0x0040d740
void CAddObjectPage::OnNext()
{
    if (++m_index > m_items.m_nSize - 1)
        m_index = 0;
    ShowItem();
}

// The page's Close button: close the whole kit.
// 0x0040d770
void CAddObjectPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
