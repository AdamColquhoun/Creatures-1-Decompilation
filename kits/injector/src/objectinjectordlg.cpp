// ---- Overview (plain English) ----
// The Object Injector's working page. The user clicks "Select" and picks an object file (.cob, as sold
// by the makers as add-on packs: a beetle, a cave fly, a Christmas tree...). Each file holds one or more
// CShopItems: a picture, a name, how many may still be injected, an optional "use by" date, and two
// lists of CAOS scripts. The first item's picture and name are shown. Clicking "Inject" sends the
// object scripts (they install the object's event scripts with SCRP) and then one install script (it
// creates the object in the world with NEW: SIMP, places it, and so on) to the game through the sheet's
// SendMacro; the "left" counter goes down by one. When another file is selected, or the kit closes, the
// items are written back to the .cob file, so the remaining count is remembered: an object pack can
// only be injected a limited number of times.
// The page is decorated with eight .bmp pictures from the game folder (Planet, select, Chosen, Alima
// (the canvas the object is drawn on), AddText, One, Two, Three).
// Injector.exe (Creatures 1 applet "Object Injector") object injector page CObjectInjectorDlg (reconstruction; ticks 13 / 14 scaffold, NOT_IMPLEMENTED placeholders; the reference bodies are in refs/; bodies written
// from Injector's bytes (ticks 13 / 14 = queue 14 / 15; app-specific, the counterpart of Score Kit's CScorePage; LoadPalette is Score Kit's
// CScorePage::LoadPalette body, unchanged: byte-identical modulo addresses); the scaffold is src/objectinjectordlg.cpp). Class declaration:
// src/objectinjectordlg.h.
// IMPLEMENT_DYNCREATE(CObjectInjectorDlg, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline
// MFC code, not reconstructed as source (named in ghidra-scripts/ApplyInjectorDlg.java, listed by archive/match/dlg_library.py): 0x00401400
// _GetBaseClass and 0x00401440 _GetBaseMessageMap (the static functions below), 0x00401410 / 0x00401420 the AFX_CLASSINIT initializer
// (static object 0x0040e6c4), 0x00401bd0 the scalar deleting destructor, the EH funclets 0x004013f5 (CreateObject), 0x0040186c..0x00401bbe
// (constructor: every member in reverse order, the inline CStatic / CBitmapButton / CBitmap constructions' partial states, ~CPropertyPage),
// 0x00401d2b..0x00401eaf (destructor: the same), the locals' funclets of LoadPalette / Inject / TrimFileName / BrowseFile / ShowItem /
// LoadItems / SaveItems / OnSelect; the inline MFC copies emitted in this file: CException 0x00403620.., CFileException 0x004038a0..,
// CGdiObject 0x00403c80 / 0x00403ce0.., CBitmap 0x00403dc0.., the CWnd vtable copies 0x00403e80 / 0x00403e90 / 0x00403ea0, the CStatic /
// CButton / CBitmapButton scalar deleting destructors 0x00403eb0 / 0x00403ed0 / 0x00403f40, ~CBitmapButton 0x00404000, ~CCommonDialog
// 0x00403ef0 and the implicit ~CFileDialog 0x00403100 (BrowseFile's local; its funclet 0x004030f4). The base handlers are MFC 4.0
// inlines: CWnd::OnCreate / OnDestroy / OnPaint = Default(); CWnd::GetClientRect / Invalidate / SendMessage / SetFont = the USER32 calls on
// m_hWnd; CWinApp::LoadIcon = LoadIcon(AfxFindResourceHandle(id, RT_GROUP_ICON), id); CTime::GetYear / GetMonth / GetDay = GetLocalTm(NULL)
// fields; CObArray::Add / RemoveAll / operator[] and CString::GetLength / operator[] are afx*.inl inlines.
#include <windows.h>
#include <string.h>
#include "objectinjectordlg.h"
#include "propsheet.h"
#include "registryhandler.h"
#include "shopitem.h"
#include "dib.h"

// RE_CLASS(CObjectInjectorDlg)
// RE_HOOK(CreateObject, 0x00401390)
// RE_HOOK(GetRuntimeClass, 0x00401430)
// RE_HOOK(GetMessageMap, 0x00401450)
// RE_HOOK(CObjectInjectorDlg, 0x00401460)
// RE_HOOK(~CObjectInjectorDlg, 0x00401bf0)
// RE_HOOK(DoDataExchange, 0x00401ec0)
// RE_HOOK(OnCreate, 0x00401fb0)
// RE_HOOK(OnDestroy, 0x00402030)
// RE_HOOK(OnSetFont, 0x00402050)
// RE_HOOK(OnInitDialog, 0x00402060)
// RE_HOOK(LoadPalette, 0x00402230)
// RE_HOOK(Setup, 0x004024e0)
// RE_HOOK(Inject, 0x00402550)
// RE_HOOK(CreatePictures, 0x00402b20)
// RE_HOOK(OnPaint, 0x00402da0)
// RE_HOOK(OnPaletteChanged, 0x00402e50)
// RE_HOOK(OnQueryNewPalette, 0x00402e60)
// RE_HOOK(OnQueryDragIcon, 0x00402e70)
// RE_HOOK(TrimFileName, 0x00402e80)
// RE_HOOK(BrowseFile, 0x00402f80)
// RE_HOOK(DrawItem, 0x00403170)
// RE_HOOK(ShowItem, 0x00403240)
// RE_HOOK(LoadItems, 0x00403460)
// RE_HOOK(SaveItems, 0x004036e0)
// RE_HOOK(IsInDate, 0x00403990)
// RE_HOOK(AddItem, 0x00403a50)
// RE_HOOK(OnInject, 0x00403a90)
// RE_HOOK(OnSelect, 0x00403ab0)
// RE_HOOK(LoadBackground, 0x00403bf0)
// RE_HOOK(FreeItems, 0x00403c10)

// MFC plumbing: base class, run-time class record and the message map (window messages and the two
// buttons: 0x3e8 "Select", 0x3e9 "Inject").
static CRuntimeClass* __stdcall CObjectInjectorDlg_GetBaseClass()  // 0x00401400
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CObjectInjectorDlg::classCObjectInjectorDlg = {
    "CObjectInjectorDlg", sizeof(CObjectInjectorDlg), 0xFFFF, &CObjectInjectorDlg::CreateObject, &CObjectInjectorDlg_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CObjectInjectorDlg(RUNTIME_CLASS(CObjectInjectorDlg));  // 0x0040e6c4

static const AFX_MSGMAP* __stdcall CObjectInjectorDlg_GetBaseMessageMap()  // 0x00401440
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x0040b038: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_WM_QUERYDRAGICON (AfxSig_hv, the
// same value as AfxSig_bv in MFC 4.0), ON_COMMAND(0x3e9, OnInject), ON_COMMAND(0x3e8, OnSelect)
static const AFX_MSGMAP_ENTRY CObjectInjectorDlg_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CObjectInjectorDlg::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CObjectInjectorDlg::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CObjectInjectorDlg::OnPaint},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CObjectInjectorDlg::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CObjectInjectorDlg::OnQueryNewPalette},
    {WM_QUERYDRAGICON, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(HCURSOR (CCmdTarget::*)())&CObjectInjectorDlg::OnQueryDragIcon},
    {WM_COMMAND, CN_COMMAND, 0x3e9, 0x3e9, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CObjectInjectorDlg::OnInject},
    {WM_COMMAND, CN_COMMAND, 0x3e8, 0x3e8, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CObjectInjectorDlg::OnSelect},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CObjectInjectorDlg::messageMap = {&CObjectInjectorDlg_GetBaseMessageMap, CObjectInjectorDlg_messageEntries};

// Factory function used by MFC's run-time class system.
// 0x00401390
CObject* __stdcall CObjectInjectorDlg::CreateObject()
{
    return new CObjectInjectorDlg;
}

// MFC run-time type information: says "I am a CObjectInjectorDlg".
// 0x00401430
CRuntimeClass* CObjectInjectorDlg::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CObjectInjectorDlg::classCObjectInjectorDlg;
}

// Returns this page's message table.
// 0x00401450
const AFX_MSGMAP* CObjectInjectorDlg::GetMessageMap() const
{
    return &CObjectInjectorDlg::messageMap;
}

// Constructor: dialog template 0x66, no item loaded, no game-side script runner yet.
// 0x00401460
CObjectInjectorDlg::CObjectInjectorDlg() : CPropertyPage(CObjectInjectorDlg::IDD)
{
    m_name = "";
    m_quantity = 0;
    // empty list that grows 4 entries at a time
    m_items.SetSize(0, 4);
    m_macro = 0;
    m_pFont = NULL;
    SetRect(&m_itemRect, 0, 0, 0, 0);
}

// Destructor: nothing by hand (the members clean up; the items were freed in OnDestroy).
// 0x00401bf0
CObjectInjectorDlg::~CObjectInjectorDlg()
{
}

// MFC data exchange: ties the dialog's controls to the member variables, and copies the object's name
// and the number left into their text controls (UpdateData(FALSE) shows them).
// 0x00401ec0
void CObjectInjectorDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x45e, m_quantityCtrl);
    DDX_Control(pDX, 0x45c, m_twoFrame);
    DDX_Control(pDX, 0x45b, m_oneFrame);
    DDX_Control(pDX, 0x45d, m_threeFrame);
    DDX_Control(pDX, 0x45a, m_chosenFrame);
    DDX_Control(pDX, 0x3ef, m_canvasFrame);
    DDX_Control(pDX, 0x3ec, m_selectFrame);
    DDX_Control(pDX, 0x3f0, m_nameCtrl);
    DDX_Text(pDX, 0x3f0, m_name);
    DDX_Control(pDX, 0x3ed, m_addTextFrame);
    DDX_Control(pDX, 0x459, m_planetFrame);
    DDX_Text(pDX, 0x45e, m_quantity);
}

// WM_CREATE: refuses to be created without a sheet, asks the game for a mode-1 script runner (not used
// afterwards, see R-INJ-22) and applies the sheet's font.
// 0x00401fb0
int CObjectInjectorDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (Default() == -1)
        return -1;
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// WM_DESTROY: writes the loaded items back to their .cob file (remaining counts) and frees them.
// 0x00402030
void CObjectInjectorDlg::OnDestroy()
{
    FreeItems();
    Default();
}

// Ignores the font Windows suggests and uses the sheet's font instead.
// 0x00402050
void CObjectInjectorDlg::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Page set-up: creates the pictures, loads the canvas background, makes a 12-pixel bold Swiss font for
// the controls and loads the two bitmap buttons.
// 0x00402060
BOOL CObjectInjectorDlg::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_saved = TRUE;
    m_busy = FALSE;
    // REVIEW-QUIRK R-INJ-22: this frees the holder OnCreate just made and asks for another, and m_macro is
    // then never used: injection goes through SendMacro, which makes its own short-lived holders. The holder
    // is never freed by the page either (the game frees it when the kit's SFC.OLE link goes away). The
    // failure path returns -1 from a BOOL function, which MFC reads as TRUE.
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0) {
        return -1;
    }
    CreatePictures();
    LoadBackground();
    // height 12 pixels, weight index 4 = FW_BOLD, no italic / underline, default face for the Swiss family
    m_font.Create(12, 4, 0, VARIABLE_PITCH, FF_SWISS, NULL);

    WPARAM hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    // The same font goes to each text control; the "&m_font != NULL" tests are always true (compiler
    // leftovers). REVIEW-QUIRK R-INJ-20: the name control gets it twice and the planet frame never; and
    // OnPaint likewise invalidates the name control twice and never the "Three" picture. Harmless.
    ::SendMessage(m_selectFrame.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_nameCtrl.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_addTextFrame.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_chosenFrame.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_twoFrame.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_oneFrame.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_threeFrame.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_quantityCtrl.m_hWnd, WM_SETFONT, hFont, 1);

    hFont = 0;
    if (&m_font != NULL) {
        hFont = (WPARAM)m_font.m_hObject;
    }
    ::SendMessage(m_nameCtrl.m_hWnd, WM_SETFONT, hFont, 1);

    // CBitmapButton::AutoLoad: the button's pictures are bitmap resources named after its caption
    // ("ADDU" / "ADDD" / "ADDF" = up / down / focused, "SELECTU" ...).
    m_injectButton.AutoLoad(0x3e9, this);
    m_selectButton.AutoLoad(1000, this);
    return TRUE;
}

// Reads the game's 256-colour palette file palette.dta (folder from the registry value "Palette
// Directory") into 256 RGBQUADs: three bytes per colour, each 0..63 (VGA style), scaled to 0..252 by
// shifting left 2. Copied from the Score Kit.
// 0x00402230
BOOL CObjectInjectorDlg::LoadPalette(RGBQUAD* pColors)
{
    CRegistryHandler registry;
    if (!registry.Open("Gameware Development", "Creatures 1", "1.0"))
        // REVIEW-QUIRK R-INJ-18: -1 is not FALSE: if the game's registry key cannot be opened, this reports
        // success with the colour table left uninitialised. It does not matter here, because CreatePictures
        // throws the palette away unused.
        return -1;

    char path[0x60];
    registry.GetString(TRUE, "Palette Directory", path, sizeof(path), "");

    char name[] = "palette.dta";
    // REVIEW-BUG R-INJ-19: path is 96 bytes and the registry value may fill up to 95 of them; adding the 11
    // characters of "palette.dta" then overruns the stack buffer. Also assumes the folder ends with "\".
    strcat(path, name);

    CFile file;
    CFileException e;
    if (!file.Open(path, CFile::modeRead, &e))
    {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not open data file.", MB_OK, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    for (int i = 0; i < 256; i++)
    {
        BYTE c;
        ar >> c;
        // 6-bit VGA colour value to 8 bits
        pColors[i].rgbRed = c << 2;
        ar >> c;
        pColors[i].rgbGreen = c << 2;
        ar >> c;
        pColors[i].rgbBlue = c << 2;
        pColors[i].rgbReserved = 0;
    }
    return TRUE;
}

// Called by the sheet before the page is added: remembers the sheet, sets the tab title and icon
// (resource 0xbe) and the font. The Injector passes a NULL title, so the tab has an empty caption;
// text is not used.
// 0x004024e0
BOOL CObjectInjectorDlg::Setup(CPropSheet* sheet, LPCSTR title, LPCSTR text, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= PSP_USEHICON;
    m_psp.hIcon = AfxGetApp()->LoadIcon(0xbe);
    m_pFont = font;
    return TRUE;
}

// "Inject": sends the current item's scripts to the game. Every object script first (each a CAOS
// "scrp family genus species event, ..." that installs one of the object's event scripts in the
// game's script dictionary), then either all install scripts (inject-all items) or the next one. An
// install script is an "inst, new: simp ..., mvto ..., endm" script that creates the object in the
// world right away. The counters are updated in memory; the file is rewritten later (SaveItems).
// 0x00402550
void CObjectInjectorDlg::Inject()
{
    // m_busy only matters if a window message is handled while an OLE call to the game is in progress
    // (OLE keeps the message loop turning during calls); OnInject then refuses a second click.
    m_busy = TRUE;

    if (m_items.GetSize() == 0) {
        AfxMessageBox("First click Select button to choose an object.", MB_OK, 0);
        m_busy = FALSE;
        return;
    }

    m_pItem = (CShopItem*)m_items[0];

    CString script;
    CString name;
    CString text;
    CString suffix;

    // strings 0x70 / 0x71: "There are no more" ... "objects in this file."
    text.LoadString(0x70);
    suffix.LoadString(0x71);

    int quantity = m_pItem->m_quantity;
    if (quantity == 0) {
        name = m_pItem->m_name;
        char buffer[256];
        // REVIEW-BUG R-INJ-16: the object name comes from the .cob file and is not length-checked; a name over
        // 253 characters overruns the 256-byte stack buffer (the same in ShowItem).
        wsprintf(buffer, " %s ", (LPCSTR)name);
        text += buffer;
        text += suffix;
        AfxMessageBox(text, MB_OK, 0);
        m_busy = FALSE;
        return;
    }

    // dead test: m_pItem was already dereferenced above, kept to match the binary
    if (m_pItem == NULL) {
        m_busy = FALSE;
        return;
    }

    // REVIEW-QUIRK R-INJ-17: the object scripts are re-sent with every injection (harmless: SCRP replaces
    // the same scripts), and if a later script fails the earlier ones stay installed while the counter is
    // not decremented. Install scripts are used from the LAST to the first (index count - used - 1),
    // and once they are all used the first one is reused for every remaining injection.
    int count = m_pItem->m_numObjectScripts;
    for (int i = 0; i < count; i++) {
        script = m_pItem->GetObjectScript(i);
        if (!m_pSheet->SendMacro(script)) {
            m_busy = FALSE;
            return;
        }
        script.Empty();
    }

    count = m_pItem->m_numInstallScripts;
    if (m_pItem->m_injectAll) {
        for (int j = 0; j < count; j++) {
            script = m_pItem->GetInstallScript(j);
            if (!m_pSheet->SendMacro(script)) {
                m_busy = FALSE;
                return;
            }
            script.Empty();
        }
        m_pItem->m_used = count;
        m_pItem->m_quantity = 0;
        m_quantity = 0;
    } else {
        int used = m_pItem->m_used;
        int index = count - used;
        if (index < 1)
            index = 1;
        // REVIEW-BUG R-INJ-15: an item with no install scripts (count 0) and inject-all off still gets index 1
        // here, so GetInstallScript(0) reads element 0 of an empty array. MFC's release build does not check
        // the index, and the empty array's data pointer is NULL: the kit crashes. Only a malformed .cob file
        // does this; all shipped files have at least one install script.
        script = m_pItem->GetInstallScript(index - 1);
        if (!m_pSheet->SendMacro(script)) {
            m_busy = FALSE;
            return;
        }
        quantity--;
        m_pItem->m_quantity = quantity;
        m_pItem->m_used = used + 1;
        m_quantity = quantity;
    }

    UpdateData(FALSE);
    m_busy = FALSE;
}

// Builds the page's eight pictures inside their frame controls, each from a .bmp in the game folder,
// and draws the four static ones. Fails (no pictures) if palette.dta cannot be read.
// 0x00402b20
BOOL CObjectInjectorDlg::CreatePictures()
{
    RGBQUAD* pColors = (RGBQUAD*)new BYTE[0x400];
    if (pColors == NULL)
        return FALSE;

    // (R-INJ-18: the palette is loaded only to be deleted below: every picture brings its own colours
    // from its .bmp, the last argument of Create is NULL. Its only effect is that a missing palette.dta
    // leaves the page without any pictures.)
    if (!LoadPalette(pColors)) {
        delete pColors;
        return FALSE;
    }

    RECT canvasRect, planetRect, selectRect, chosenRect, nameRect, addTextRect, oneRect, twoRect, threeRect;
    m_canvasFrame.GetClientRect(&canvasRect);
    m_planetFrame.GetClientRect(&planetRect);
    m_selectFrame.GetClientRect(&selectRect);
    m_chosenFrame.GetClientRect(&chosenRect);
    m_nameCtrl.GetClientRect(&nameRect);
    m_addTextFrame.GetClientRect(&addTextRect);
    m_oneFrame.GetClientRect(&oneRect);
    m_twoFrame.GetClientRect(&twoRect);
    m_threeFrame.GetClientRect(&threeRect);

    m_planet.Create(&m_planetFrame, planetRect, "Planet.bmp", 0x459, 1, NULL);
    m_select.Create(&m_selectFrame, selectRect, "select.bmp", 0x3ec, 1, NULL);
    m_chosen.Create(&m_chosenFrame, chosenRect, "Chosen.bmp", 0x45a, 1, NULL);
    // style 1 = centre the image in its frame. Alima.bmp (312 x 211) is the canvas items are drawn on.
    m_canvas.Create(&m_canvasFrame, canvasRect, "Alima.bmp", 0x3ef, 1, NULL);
    m_addText.Create(&m_addTextFrame, addTextRect, "AddText.bmp", 0x3ed, 1, NULL);
    m_one.Create(&m_oneFrame, oneRect, "One.bmp", 0x45b, 1, NULL);
    m_two.Create(&m_twoFrame, twoRect, "Two.bmp", 0x45c, 1, NULL);
    m_three.Create(&m_threeFrame, threeRect, "Three.bmp", 0x45d, 1, NULL);

    // (allocated with new BYTE[], freed with plain delete: harmless for bytes with this compiler)
    delete pColors;

    m_planet.Draw(NULL, 0, 0);
    m_addText.Draw(NULL, 0, 0);
    m_chosen.Draw(NULL, 0, 0);
    m_select.Draw(NULL, 0, 0);
    return TRUE;
}

// WM_PAINT: default painting, then asks the picture / text controls to repaint themselves (without
// erasing) so they stay on top of the page background.
// 0x00402da0
void CObjectInjectorDlg::OnPaint()
{
    Default();
    m_canvasFrame.Invalidate(FALSE);
    m_selectFrame.Invalidate(FALSE);
    m_nameCtrl.Invalidate(FALSE);
    m_addTextFrame.Invalidate(FALSE);
    m_chosenFrame.Invalidate(FALSE);
    m_nameCtrl.Invalidate(FALSE);
    m_quantityCtrl.Invalidate(FALSE);
    m_twoFrame.Invalidate(FALSE);
    m_oneFrame.Invalidate(FALSE);
    m_injectButton.Invalidate(FALSE);
    m_selectButton.Invalidate(FALSE);
}

// WM_PALETTECHANGED: another window changed the system palette: realise ours again (unless it was us).
// 0x00402e50
void CObjectInjectorDlg::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// WM_QUERYNEWPALETTE: realise the planet picture's palette (the 256-colour displays of the time
// needed this for the pictures to show their proper colours).
// 0x00402e60
BOOL CObjectInjectorDlg::OnQueryNewPalette()
{
    return m_planet.OnQueryNewPalette();
}

// WM_QUERYDRAGICON: the icon to show while dragging a minimised window.
// 0x00402e70
HCURSOR CObjectInjectorDlg::OnQueryDragIcon()
{
    // REVIEW-QUIRK R-INJ-21: m_hIcon is never set (heap garbage). Harmless: Windows only sends this message
    // to top-level windows, never to a page inside the sheet.
    return (HCURSOR)m_hIcon;
}

// Removes the spaces that come right before the extension's dot (or, without a dot, trailing spaces)
// from a path, e.g. "C:\Game\Cave Fly .cob" becomes "C:\Game\Cave Fly.cob". Works on the reversed
// string: copy up to and including the first dot, skip spaces, copy the rest, reverse back.
// 0x00402e80
CString CObjectInjectorDlg::TrimFileName(CString fileName)
{
    int i = 0;
    BOOL skipping = TRUE;
    CString trimmed;

    fileName.MakeReverse();
    trimmed.Empty();

    // REVIEW-BUG R-INJ-24: the "first dot of the reversed string" is the last dot of the whole PATH. For a file
    // name without an extension in a folder whose name contains a dot ("C:\My Games\Obj .Pack\Bear"), the
    // spaces before that folder's dot are removed instead, giving a path that does not exist: the load
    // fails, and R-INJ-13 may then create an empty file at that wrong path.
    int n = fileName.Find('.') + 1;
    if (0 < n) {
        do {
            char c = fileName[i];
            i++;
            trimmed += c;
        } while (i < n);
    }

    if (n < fileName.GetLength()) {
        do {
            if (!skipping || fileName[n] != ' ') {
                skipping = FALSE;
                trimmed += fileName[n];
            }
            n++;
        } while (n < fileName.GetLength());
    }

    trimmed.MakeReverse();
    return CString(trimmed);
}

// Shows the Open File box ("Object Files (*.cob)", title "Choose an object file"), then loads the
// chosen file's items. Paths of 256 characters or more are refused (string 0x6d "Please enter a
// filename of no more than 255 characters").
// 0x00402f80
BOOL CObjectInjectorDlg::BrowseFile(BOOL bOpen, LPSTR fileName, LPCSTR filter, LPCSTR defExt, LPCSTR title)
{
    // 0x2000c = OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_NONETWORKBUTTON; note there is no
    // OFN_FILEMUSTEXIST, so a typed name of a file that does not exist is accepted.
    CFileDialog dialog(bOpen, defExt, fileName, 0x2000c, filter, NULL);
    dialog.m_ofn.lpstrTitle = title;
    if (dialog.DoModal() != IDOK)
        return FALSE;

    CString path = dialog.GetPathName();
    if (path.GetLength() >= 256)
    {
        AfxMessageBox(0x6d, MB_OK, (UINT)-1);
    }
    else
    {
        path = TrimFileName(path);
        strcpy(fileName, path);
        LoadItems(fileName);
        // REVIEW-BUG R-INJ-13: the file name is remembered even when LoadItems failed (file missing, empty,
        // "past its use by date", unreadable). Since m_saved is never set back to TRUE after the first
        // successful load, the next "Select" calls SaveItems, which opens this file with modeCreate and writes
        // an empty item list: an expired or damaged object file is truncated to two bytes, and a mistyped
        // name creates a new empty .cob. (Only if some file was loaded successfully earlier in the session.)
        m_fileName = fileName;
    }
    return TRUE;
}

// Draws the current item's picture into the canvas, centred, then copies that part of the canvas to
// the screen.
// 0x00403170
void CObjectInjectorDlg::DrawItem()
{
    // REVIEW-BUG R-INJ-23: nothing makes sure the picture fits the 312 x 211 canvas. A taller sprite makes
    // CSprite::Draw ask the canvas for a row that does not exist (NULL) and write through it (crash); a
    // wider one writes each row past the canvas row into the next, and past the end of the canvas for the
    // last rows. The shipped object files are at most 208 x 128, so only a home-made .cob triggers it.
    // The m_pItem NULL test below comes too late (m_pItem is used here first), and frame is never used.
    CSprite* sprite = m_pItem->m_pSprite;
    RECT frame;
    SetRect(&frame, 0x68, 0x73, 0xd4, 0xe2);

    int width = sprite->m_width;
    int height = sprite->m_height;
    CDIB* canvas = m_canvas.m_pDIB;
    int canvasWidth = canvas->m_pBMI->bmiHeader.biWidth;
    int canvasHeight = canvas->m_pBMI->bmiHeader.biHeight;

    POINT pos;
    pos.x = 0;
    pos.y = 0;
    if (width < canvasWidth)
        // centre: half of the spare width (the shift by 1 halves it)
        pos.x = (canvasWidth - width) >> 1;
    if (height < canvasHeight)
        pos.y = (canvasHeight - height) >> 1;

    if (m_pItem != NULL)
        m_pItem->Draw(m_canvas.m_pDIB, &pos, TRUE);

    if (height <= canvasHeight)
        canvasHeight = height;
    int drawWidth = canvasWidth;
    if (width <= canvasWidth)
        drawWidth = width;

    SetRect(&m_itemRect, pos.x, pos.y, drawWidth + pos.x, canvasHeight + pos.y);
    m_canvas.Draw(&m_itemRect, 0, 0);
}

// Makes the file's first item the current one and shows it (picture, name, number left). If none are
// left it shows "There are no more <name> objects in this file." instead.
// 0x00403240
BOOL CObjectInjectorDlg::ShowItem()
{
    CString text;
    CString suffix;
    CString name;

    text.LoadString(0x70);
    suffix.LoadString(0x71);

    m_pItem = (CShopItem*)m_items[0];
    if (m_pItem == NULL)
        return FALSE;

    name = m_pItem->m_name;

    char buffer[256];
    // (R-INJ-16: the same unchecked 256-byte buffer as in Inject.)
    wsprintf(buffer, " %s ", (LPCSTR)name);
    text += buffer;
    text += suffix;

    if (m_pItem->m_quantity == 0)
    {
        AfxMessageBox(text, MB_OK, 0);
        return FALSE;
    }

    DrawItem();
    m_name = m_pItem->m_name;
    m_quantity = m_pItem->m_quantity;
    UpdateData(FALSE);

    m_canvasFrame.Invalidate(FALSE);
    m_quantityCtrl.Invalidate(FALSE);
    m_selectFrame.Invalidate(FALSE);
    m_nameCtrl.Invalidate(FALSE);
    m_addTextFrame.Invalidate(FALSE);
    m_chosenFrame.Invalidate(FALSE);
    m_nameCtrl.Invalidate(FALSE);
    m_twoFrame.Invalidate(FALSE);
    m_oneFrame.Invalidate(FALSE);
    m_injectButton.Invalidate(FALSE);
    m_selectButton.Invalidate(FALSE);

    return TRUE;
}

// Reads a .cob object file: a 16-bit item count, then that many CShopItem records (see shopitem.h for
// the layout). Every item must pass the "use by" date check, otherwise the whole file is refused.
// 0x00403460
BOOL CObjectInjectorDlg::LoadItems(LPCSTR fileName)
{
    CFile file;
    if (!file.Open(fileName, CFile::modeRead, NULL))
        return FALSE;

    CArchive ar(&file, CArchive::load, 0x1000, NULL);

    WORD count;
    ar >> count;
    if (count == 0)
        return FALSE;

    for (int i = 0; i < count; i++)
    {
        m_pNewItem = new CShopItem;
        if (m_pNewItem == NULL)
            return FALSE;

        m_pNewItem->Serialize(ar);

        // REVIEW-BUG R-INJ-14: the rejected item has not been added to m_items, so FreeItems does not delete it:
        // it leaks. FreeItems also "saves" the items already read, to whatever m_fileName still holds (normally
        // nothing, so the save just fails). A truncated or corrupt file makes Serialize throw an MFC archive
        // exception, which escapes this function and leaks the half-read item the same way.
        if (!IsInDate(m_pNewItem))
        {
            // (sic: "it's" for "its")
            AfxMessageBox("This file is past it's 'use by' date!", MB_OK, 0);
            FreeItems();
            return FALSE;
        }

        AddItem(m_pNewItem);
    }

    ShowItem();
    // FALSE = there are items to write back later. Nothing ever sets it back to TRUE (see R-INJ-13).
    m_saved = FALSE;
    ar.Close();
    file.Close();
    return TRUE;
}

// Writes all items back to the open .cob file (same layout as LoadItems reads, with the updated
// remaining counts), then deletes them and forgets the file. Nothing is written if the file cannot
// be opened; the items are then kept (and freed by FreeItems).
// 0x004036e0
BOOL CObjectInjectorDlg::SaveItems()
{
    CFile file;
    CFileException e;
    // modeCreate empties the file first: if writing fails half-way (disk full, read-only media that
    // still opens) the object file is lost.
    if (!file.Open(m_fileName, CFile::modeCreate | CFile::modeWrite, &e))
        return FALSE;

    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    // the 16-bit item count, as LoadItems expects
    ar << (WORD)m_items.GetSize();
    for (int i = 0; i < m_items.GetSize(); i++)
    {
        CObject* item = m_items[i];
        if (item != NULL)
        {
            item->Serialize(ar);
            if (item != NULL)
                delete item;
        }
    }
    ar.Close();
    file.Close();
    m_items.SetSize(0, -1);
    m_pItem = NULL;
    m_fileName.Empty();
    return TRUE;
}

// The "use by" check: TRUE if the item has no date (month 0) or today (the PC's local clock) is not
// after the expiry date. Compares year, then month, then day.
// 0x00403990
BOOL CObjectInjectorDlg::IsInDate(CShopItem* item)
{
    int day = item->m_expiryDay;
    int year = item->m_expiryYear;
    int month = item->m_expiryMonth;
    CTime now = CTime::GetCurrentTime();
    int thisMonth = now.GetMonth();
    int thisYear = now.GetYear();
    int thisDay = now.GetDay();

    // REVIEW-QUIRK R-INJ-25: the check trusts the PC clock, so setting the date back defeats it; and one
    // expired item makes LoadItems refuse the whole file. None of the shipped files carries a date.
    if (month != 0)
    {
        if (year > thisYear)
            return TRUE;
        if (year < thisYear)
            return FALSE;
        if (month > thisMonth)
            return TRUE;
        if (month < thisMonth)
            return FALSE;
        if (day < thisDay)
            return FALSE;
    }
    return TRUE;
}

// Adds an item to the list and tells it which canvas it will be drawn on.
// 0x00403a50
BOOL CObjectInjectorDlg::AddItem(CShopItem* item)
{
    if (item == NULL)
        return FALSE;

    m_items.Add(item);
    item->m_pCanvas = m_canvas.m_pDIB;
    return TRUE;
}

// "Inject" button: runs Inject unless an injection is still in progress.
// 0x00403a90
void CObjectInjectorDlg::OnInject()
{
    if (m_busy == 0) {
        Inject();
        return;
    }
    AfxMessageBox("Still processing the last object added", MB_OK, 0);
    return;
}

// "Select" button: writes the current file back, clears the canvas and the name, then lets the user
// pick another object file and loads it.
// 0x00403ab0
void CObjectInjectorDlg::OnSelect()
{
    // (After the first successful load m_saved stays FALSE for good, so this runs on every Select; see
    // R-INJ-13 for what it does after a failed load.)
    if (!m_saved)
        SaveItems();

    POINT pos = { 0, 0 };
    RECT rect;
    m_canvasFrame.GetClientRect(&rect);
    // paints the empty canvas (Alima.bmp) over the old item, opaque
    m_background.Draw(m_canvas.m_pDIB, FALSE, &pos, &rect);
    m_canvas.Draw(NULL, 0, 0);

    m_name.Empty();
    UpdateData(FALSE);
    FreeItems();

    // the dialog starts with an empty file name; BrowseFile receives the chosen path back in it
    char fileName[280] = "";

    CString filter;
    // string 0x6e: "Object Files (*.cob)|*.cob||"; 0x6f: "Choose an object file"
    filter.LoadString(0x6e);
    CString title;
    title.LoadString(0x6f);

    BrowseFile(TRUE, fileName, filter, "cob", title);
}

// Loads the empty canvas picture Alima.bmp (used to wipe the canvas).
// 0x00403bf0
BOOL CObjectInjectorDlg::LoadBackground()
{
    return m_background.Load("Alima.bmp");
}

// Writes the items back to their file (if any are loaded) and frees them.
// 0x00403c10
void CObjectInjectorDlg::FreeItems()
{
    m_quantity = 0;
    UpdateData(FALSE);

    // SaveItems also deletes the items and empties the list when it succeeds; the loop below then has
    // nothing left to do. If the save failed, the loop deletes them.
    if (m_items.GetSize() != 0)
        SaveItems();

    int i = 0;
    if (0 < m_items.GetSize())
    {
        do
        {
            m_pNewItem = (CShopItem*)m_items[i];
            if (m_pNewItem != NULL)
                delete m_pNewItem;
            i++;
        } while (i < m_items.GetSize());
    }

    m_items.RemoveAll();
}
