// ---- Overview (plain English) ----
// The "Doctor's page" tab. On first display it loads the shop items from the file "Health" (a WORD
// count, then for each item: a WORD quantity, its CAOS script, its picture, name and description) and
// shows the first one. Previous / Next page through the items (wrapping round); the inject button sends
// the item's script to the game and lowers its quantity. When the window closes, the items are written
// back to the same file, so the lowered quantities are permanent.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") "Doctor's page" CAddObjectPage (reconstruction; queue groups 20-21 = queues 20 / 21,
// CAddObjectPage A / B, prep 2026-12-12). Class declaration: src/addobjectpage.h. Ported from applets/breederskit's addobjectpage.cpp
// (CAddObjectPage, the same source; the bodies of its FINAL refs/addobjectpage/ref.cpp, read-only) and its pregnancypage.cpp (LoadPalette,
// RunScript) and checked against HealthKit.exe's own bytes (archive/match/verify_ported_g20_21.py -> archive/logs/verify-ported-g20-21.log):
// masked byte-identical to Breeder's Kit's CAddObjectPage 0x0040c270..0x0040da8f (30 members: CreateObject .. InitPage, LoadSettings,
// SaveSettings, TogglePause .. LoadBackground, ShowItem .. DrawItem, OnKillActive .. OnCmdClose); ADAPTED: RunScript 0x00405c10 (Breeder's
// Kit's CPregnancyPage::RunScript with +0x164 / +0x168), LoadPalette 0x00404fe0 (Injector's CObjectInjectorDlg::LoadPalette with
// GetString's default NULL); NEW: CheckWindow 0x00404f80, AddSpriteItem 0x00405610 (invented names). The four are unreferenced.
// IMPLEMENT_DYNCREATE(CAddObjectPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC
// code, not reconstructed as source: 0x004042c0 _GetBaseClass and 0x00404300 _GetBaseMessageMap (the static functions below), 0x004042d0
// / 0x004042e0 the AFX_CLASSINIT initializer (static object 0x00416840), 0x00404940 the scalar deleting destructor, the EH funclets
// (CreateObject 0x004042b5; constructor 0x004046a7..0x00404935; destructor 0x00404a4a..0x00404b50; LoadPalette 0x00405244..0x00405276;
// LoadItems 0x004053fe..0x0040541a; SaveItems 0x004055b9..0x004055e3; AddSpriteItem 0x00405907..0x00405945; OnInject 0x00405d32; the
// copies' 0x00405e17..0x004060dc), the inline CGdiObject() / CBitmap() copies 0x00405dc0 / 0x00405e20, the CBitmap / CButton /
// CBitmapButton scalar deleting destructors 0x00405ea0 / 0x00405f60 / 0x00405f80, the out-of-line ~CBitmapButton / ~CBitmap copies
// 0x00406040 / 0x00405f10.
// ORIGINAL QUIRKs (reproduced in the reference, tested as such): see refs/addobjectpage/ref.cpp's header (m_unusedPicture unused;
// m_running never read; OnSetFont ignores its argument; OnCreate overwrites m_macro; ShowItem has no lower bound; DrawItem reads
// m_pItem->m_pSprite before the NULL test and redraws the background only for "Shop.bmp"; OnInject does not check m_pItem; LoadItems skips
// Close on an allocation failure; SaveItems keeps m_index; CheckWindow is TRUE on both paths; LoadPalette's -1 and NULL GetString default;
// AddSpriteItem's unchecked Read / Seek and its sprite leaks).
#include <windows.h>
#include <string.h>
#include "addobjectpage.h"
#include "propsheet.h"
#include "registryhandler.h"
#include "shopitem.h"
#include "sprite.h"
#include "dib.h"

// RE_CLASS(CAddObjectPage)
// RE_HOOK(CreateObject, 0x00404250)
// RE_HOOK(GetRuntimeClass, 0x004042f0)
// RE_HOOK(GetMessageMap, 0x00404310)
// RE_HOOK(CAddObjectPage, 0x00404320)
// RE_HOOK(~CAddObjectPage, 0x00404960)
// RE_HOOK(DoDataExchange, 0x00404b60)
// RE_HOOK(OnCreate, 0x00404c20)
// RE_HOOK(OnDestroy, 0x00404ca0)
// RE_HOOK(OnSetFont, 0x00404cd0)
// RE_HOOK(OnInitDialog, 0x00404ce0)
// RE_HOOK(OnPaint, 0x00404e60)
// RE_HOOK(OnPaletteChanged, 0x00404ed0)
// RE_HOOK(OnQueryNewPalette, 0x00404ee0)
// RE_HOOK(Setup, 0x00404ef0)
// RE_HOOK(InitPage, 0x00404f70)
// RE_HOOK(CheckWindow, 0x00404f80)
// RE_HOOK(LoadSettings, 0x00404fa0)
// RE_HOOK(SaveSettings, 0x00404fc0)
// RE_HOOK(LoadPalette, 0x00404fe0)
// RE_HOOK(TogglePause, 0x00405290)
// RE_HOOK(LoadItems, 0x004052b0)
// RE_HOOK(SaveItems, 0x00405430)
// RE_HOOK(LoadBackground, 0x004055f0)
// RE_HOOK(AddSpriteItem, 0x00405610)
// RE_HOOK(ShowItem, 0x00405950)
// RE_HOOK(AddItem, 0x00405a20)
// RE_HOOK(DrawItem, 0x00405a60)
// RE_HOOK(RunScript, 0x00405c10)
// RE_HOOK(OnKillActive, 0x00405c60)
// RE_HOOK(OnSetActive, 0x00405c70)
// RE_HOOK(OnInject, 0x00405c80)
// RE_HOOK(OnPrev, 0x00405d40)
// RE_HOOK(OnNext, 0x00405d80)
// RE_HOOK(OnCmdClose, 0x00405db0)

// MFC plumbing (IMPLEMENT_DYNCREATE / BEGIN_MESSAGE_MAP written out): type record and message table.
static CRuntimeClass* __stdcall CAddObjectPage_GetBaseClass()  // 0x004042c0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CAddObjectPage::classCAddObjectPage = {
    "CAddObjectPage", sizeof(CAddObjectPage), 0xFFFF, &CAddObjectPage::CreateObject, &CAddObjectPage_GetBaseClass, NULL};  // 0x004161e0
static const AFX_CLASSINIT _init_CAddObjectPage(RUNTIME_CLASS(CAddObjectPage));

static const AFX_MSGMAP* __stdcall CAddObjectPage_GetBaseMessageMap()  // 0x00404300
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// message map 0x00412538 (entries 0x00412540): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_COMMAND(0x460, OnNext), ON_COMMAND(0x45b,
// OnPrev), ON_COMMAND(0x461, OnInject), ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x463, OnCmdClose)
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

// MFC plumbing: creates an object for the run-time class system.
// 0x00404250
CObject* __stdcall CAddObjectPage::CreateObject()
{
    return new CAddObjectPage;
}

// MFC plumbing: run-time type information.
// 0x004042f0
CRuntimeClass* CAddObjectPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CAddObjectPage::classCAddObjectPage;
}

// MFC plumbing: this class's message table.
// 0x00404310
const AFX_MSGMAP* CAddObjectPage::GetMessageMap() const
{
    return &CAddObjectPage::messageMap;
}

// Constructor: builds the member controls and starts with an empty item list.
// 0x00404320
CAddObjectPage::CAddObjectPage() : CPropertyPage(CAddObjectPage::IDD)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptLoaded = FALSE;
    m_pFont = NULL;
    m_pItem = NULL;
    m_index = 0;
    m_items.SetSize(0, 4);
    ::SetRect(&m_itemRect, 0, 0, 0, 0);
    m_description = "";
    m_name = "";
    m_quantity = 0;
}

// Destructor: the members clean up after themselves (the items were freed by SaveItems).
// 0x00404960
CAddObjectPage::~CAddObjectPage()
{
}

// Connects the dialog's controls to the members and moves the item's name, description and quantity
// into the dialog's text fields (MFC dialog data exchange, with length / range checks).
// 0x00404b60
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

// WM_CREATE: gets a mode-1 macro holder from the game (unused: injections go through SendMacro) and
// sets the font.
// 0x00404c20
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

// WM_DESTROY: writes the items, with their new quantities, back to the "Health" file.
// 0x00404ca0
void CAddObjectPage::OnDestroy()
{
    SaveSettings();
    SaveItems();
    m_title.Empty();     // this + 0xac
    m_fileName.Empty();  // this + 0xb4
    Default();
}

// Font hook: always uses the sheet's font.
// 0x00404cd0
void CAddObjectPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// First display of the tab (later calls do nothing): loads the item background, the three bitmap
// buttons and the item picture, reads the items, sets the fonts and shows the first item.
// 0x00404ce0
BOOL CAddObjectPage::OnInitDialog()
{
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
    ::GetClientRect(m_pictureFrame.m_hWnd, &rect);
    CDIBStatic* picture = &m_picture;
    picture->Create(&m_pictureFrame, rect, m_bitmapName, 0x474, 1, NULL);
    LoadItems();
    m_bigFont.Create(0x11, 4, 0, 2, 0x20, NULL);
    m_smallFont.Create(0xe, 4, 0, 2, 0x20, NULL);
    ::SendMessage(m_nameCtrl.m_hWnd, WM_SETFONT, (WPARAM)m_bigFont.GetSafeHandle(), 1);
    ::SendMessage(m_descriptionCtrl.m_hWnd, WM_SETFONT, (WPARAM)m_smallFont.GetSafeHandle(), 1);
    ::SendMessage(m_quantityCtrl.m_hWnd, WM_SETFONT, (WPARAM)m_bigFont.GetSafeHandle(), 1);
    LoadSettings();
    ShowItem();
    OnPaint();
    return TRUE;
}

// WM_PAINT: marks the page and its controls for repainting, then paints normally.
// 0x00404e60
void CAddObjectPage::OnPaint()
{
    ::InvalidateRect(m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_descriptionCtrl.m_hWnd, NULL, TRUE);
    ::InvalidateRect(m_nameCtrl.m_hWnd, NULL, TRUE);
    ::InvalidateRect(m_quantityCtrl.m_hWnd, NULL, TRUE);
    ::InvalidateRect(m_nextButton.m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_prevButton.m_hWnd, NULL, FALSE);
    ::InvalidateRect(m_injectButton.m_hWnd, NULL, FALSE);
    Default();
}

// Another window changed the system palette: re-apply ours (unless we caused it).
// 0x00404ed0
void CAddObjectPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// Realises the picture's palette.
// 0x00404ee0
BOOL CAddObjectPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by the sheet: remembers the sheet, the tab title, the item file name ("Health") and the
// picture's bitmap ("Black.bmp").
// 0x00404ef0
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

// Empty placeholder.
// 0x00404f70
void CAddObjectPage::InitPage()
{
}

// Tests whether the window exists but answers TRUE either way. Dead code.
// 0x00404f80
BOOL CAddObjectPage::CheckWindow()
{
    if (this == NULL || m_hWnd == NULL)
        return TRUE;
    return TRUE;
}

// Placeholder for loading settings: a do-nothing test.
// 0x00404fa0
BOOL CAddObjectPage::LoadSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// Placeholder for saving settings: a do-nothing test.
// 0x00404fc0
BOOL CAddObjectPage::SaveSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// Reads the game's palette.dta (3 bytes per colour, 0..63 scale, times 4). Dead code here; it has the
// same 96-byte path buffer problem as CStatePage::LoadPalette (R-HLT-15), and GetString's NULL default
// would make it copy from NULL if the registry value were missing.
// 0x00404fe0
BOOL CAddObjectPage::LoadPalette(RGBQUAD* pColors)
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return -1;

    char path[0x60];
    registry.GetString(TRUE, "Palette Directory", path, sizeof(path), NULL);

    char name[] = "palette.dta";
    strcat(path, name);

    CFile file;
    CFileException e;
    if (!file.Open(path, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not open data file.", MB_OK, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    int i = 0;
    RGBQUAD* p = pColors;
    do {
        // red
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.FillBuffer((UINT)(ar.m_lpBufCur + 1 - ar.m_lpBufMax));
        p->rgbRed = (BYTE)(*ar.m_lpBufCur++ << 2);

        // green
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.FillBuffer((UINT)(ar.m_lpBufCur + 1 - ar.m_lpBufMax));
        p->rgbGreen = (BYTE)(*ar.m_lpBufCur++ << 2);

        // blue
        if (ar.m_lpBufMax < ar.m_lpBufCur + 1)
            ar.FillBuffer((UINT)(ar.m_lpBufCur + 1 - ar.m_lpBufMax));
        BYTE c = *ar.m_lpBufCur++;
        i++;
        p->rgbBlue = (BYTE)(c << 2);
        p->rgbReserved = 0;
        p++;
    } while (i < 0x100);
    return TRUE;
}

// Flips this page's pause flag (the inject button does nothing while paused).
// 0x00405290
void CAddObjectPage::TogglePause()
{
    m_paused = (m_paused == 0);
    m_running = (m_paused == 0);
}

// Reads the item file: a WORD count, then that many shop items (see CShopItem::Serialize).
// 0x004052b0
BOOL CAddObjectPage::LoadItems()
{
    CFile file;
    if (!file.Open(m_fileName, CFile::modeRead, NULL))
        return FALSE;

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    WORD count;
    ar >> count;
    int i = 0;
    if (count != 0) {
        do {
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

// Writes all items back to the item file (count, then each item) and deletes them.
// 0x00405430
BOOL CAddObjectPage::SaveItems()
{
    CFile file;
    CFileException e;
    if (!file.Open(m_fileName, CFile::modeCreate | CFile::modeWrite, &e)) {
        e.ReportError(0, 0);
        return FALSE;
    }
    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    ar << (WORD)m_items.m_nSize;
    int i = 0;
    if (0 < m_items.m_nSize) {
        do {
            CObject* obj = m_items.m_pData[i];
            if (obj != NULL) {
                obj->Serialize(ar);
                delete obj;
            }
            i++;
        } while (i < m_items.m_nSize);
    }
    ar.Close();
    file.Close();
    m_items.SetSize(0, -1);
    m_pItem = NULL;
    return TRUE;
}

// Loads "Addbgd.bmp", a background used only for a "Shop.bmp" picture (not this kit's).
// 0x004055f0
BOOL CAddObjectPage::LoadBackground()
{
    return m_background.Load("Addbgd.bmp");
}

// Makes a new shop item from frame <index> of the game's sprite file <Image Directory><fileName>.spr.
// Dead code: a developer tool for building item files; nothing calls it. The .spr layout it assumes:
// a WORD frame count, then 8 bytes per frame (DWORD file offset, WORD width, WORD height), then pixels.
// 0x00405610
BOOL CAddObjectPage::AddSpriteItem(LPCSTR name, LPCSTR description, LPCSTR script, LPCSTR fileName, int index, int quantity)
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        return FALSE;

    char path[0x60];
    registry.GetString(TRUE, "Image Directory", path, sizeof(path), NULL);

    CFile file;
    CFileException e;

    strcat(path, fileName);
    strcat(path, ".spr");

    if (!file.Open(path, CFile::shareDenyWrite, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Failed to open file.", MB_OK, 0);
        return FALSE;
    }

    WORD count;
    file.Read(&count, 2);
    file.Seek(index * 8, CFile::current);

    struct {
        DWORD offset;
        WORD width;
        WORD height;
    } entry;
    file.Read(&entry, 8);
    file.Seek(entry.offset, CFile::begin);

    CSprite* sprite = new CSprite;
    if (sprite == NULL)
        return FALSE;

    // Create (0x0040e850) is void; it ends with m_pBits = operator new(...) and returns with that
    // pointer still in EAX, which is the value Ghidra shows as extraout_EAX.
    sprite->Create(entry.width, entry.height);
    if (sprite->m_pBits == NULL)
        return FALSE;

    file.Read(sprite->m_pBits, sprite->m_stride * sprite->m_height);
    sprite->FlipVertical();

    CShopItem* item = new CShopItem;
    if (item == NULL)
        return FALSE;

    item->SetSprite(sprite);
    item->m_name = name;
    item->m_description = description;
    item->m_script = script;
    item->m_quantity = quantity;
    AddItem(item);
    return TRUE;
}

// Shows item m_index: draws its picture and copies its name, description and quantity to the dialog.
// 0x00405950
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

// Appends an item to the list and tells it which bitmap to draw into.
// 0x00405a20
BOOL CAddObjectPage::AddItem(CShopItem* item)
{
    if (item == NULL)
        return FALSE;
    m_items.SetAtGrow(m_items.m_nSize, item);
    item->m_pCanvas = m_picture.m_pDIB;
    return TRUE;
}

// Draws the current item's picture centred in the picture control: blanks the previous item's area
// (colour 0xf3), draws the new picture with transparency and copies the changed area to the screen.
// 0x00405a60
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

    m_picture.m_pDIB->FillRect(0xf3, &m_itemRect);

    RECT oldRect = m_itemRect;

    if (m_bitmapName.Compare("Shop.bmp") == 0) {
        m_background.Draw(m_picture.m_pDIB, FALSE, &bgPos, &bgRect);
        m_picture.Draw(NULL, 0, 0);
        ::InvalidateRect(m_hWnd, NULL, FALSE);
    }

    if (m_pItem != NULL)
        m_pItem->Draw(m_picture.m_pDIB, &pos, TRUE);

    int h = dibHeight;
    if (height <= h)
        h = height;
    int w = dibWidth;
    if (width <= w)
        w = width;

    ::SetRect(&m_itemRect, pos.x, pos.y, w + pos.x, h + pos.y);

    RECT both;
    ::UnionRect(&both, &oldRect, &m_itemRect);
    RECT redraw = both;
    m_picture.Draw(&redraw, 0, 0);
}

// Loads a script into the page's macro holder. Dead code (Breeder's Kit uses it).
// 0x00405c10
BOOL CAddObjectPage::RunScript(LPCSTR script)
{
    if (m_macro == 0) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    if (script == NULL) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    m_scriptLoaded = m_pSheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Tab is being left: default behaviour.
// 0x00405c60
BOOL CAddObjectPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Tab is being shown: default behaviour.
// 0x00405c70
BOOL CAddObjectPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// The inject button: if anything is left, sends the item's CAOS script to the game and counts one off.
// The scripts in the shipped "Health" file look like
//   "inst,new: simp herb 3 0 3500 0,setv clas 33819136,setv attr 67,bhvr 0 1,setv obv0 1,pose 2,edit"
// INST: run in one go. NEW: SIMP herb 3 0 3500 0: create a simple object using the sprite file "herb",
// 3 pictures starting at picture 0, drawn at depth (plane) 3500, not locked. SETV CLAS: its classifier,
// here 0x02040A00 = family 2 (simple object), genus 4, species 10 (Morning Glory uses species 9, Cheese
// is "simp food" with genus 6, species 1). SETV ATTR 67: attribute bits 1 + 2 + 64 (the hand can carry
// it and activate it; 64 keeps it within its room). BHVR / OBV0 / POSE: its behaviour flags, a script
// variable and its picture. EDIT: hands the new object to the mouse pointer so the player can drop it.
// So nothing is injected directly: the player gives the herb or food to the norn to eat.
// 0x00405c80
void CAddObjectPage::OnInject()
{
    if (m_paused == 0) {
        // (ORIGINAL QUIRK in the header: m_pItem is not checked. With no items, e.g. when the "Health" file
        // is missing, pressing the button reads through a NULL pointer and the kit crashes.)
        int quantity = m_pItem->m_quantity;
        if (quantity != 0) {
            CString script;
            script = m_pItem->m_script;
            if (m_pSheet->SendMacro((LPCSTR)script)) {
                // REVIEW-QUIRK R-HLT-17: the stock only ever goes down, and OnDestroy saves it to the "Health" file.
                // Once an item reaches 0 it can never be used again in any later session (nothing in the kits refills
                // it; only restoring the file, e.g. from the "HealthBU" copy the game ships, would).
                m_pItem->m_quantity = quantity - 1;
                m_quantity = m_pItem->m_quantity;
                UpdateData(FALSE);
            }
        }
    }
}

// Previous button: the item before, wrapping round to the last one.
// 0x00405d40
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

// Next button: the item after, wrapping round to the first one.
// 0x00405d80
void CAddObjectPage::OnNext()
{
    if (++m_index > m_items.m_nSize - 1)
        m_index = 0;
    ShowItem();
}

// The dialog's Close button: closes the whole kit.
// 0x00405db0
void CAddObjectPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
