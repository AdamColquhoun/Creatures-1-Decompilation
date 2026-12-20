// ---- Overview (plain English) ----
// The photo album page's code. CAOS sent to the game (reply mode, OWNR = the selected norn):
//   "dde: getb monk"  - the norn's moniker in hex; it names the album file;
//   "inst,dde: panc,dde: pict x|<0x8c>,endm"
//                     - INST runs it all in one go; PANC jumps the game's camera to the selected
//                       creature; PICT w h saves a picture of it, w and h given as single raw
//                       bytes: 'x' = 120 wide, 0x8c = 140 high. The game writes the picture to
//                       a file and replies with the file's path (empty if it failed).
// The album file: a 16-bit photo count, then each CPhotoItem's archived data (photoitem.cpp).
// Photos are drawn into the frame picture's bitmap at (62, 32), size 120 x 140.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") photo album page CPhotoPage (reconstruction; queues 18 / 19 / 20 = CPhotoPage A / B /
// C, tick 18-20 prep 2026-12-11; scaffold: every hooked member starts as the placeholder body, the reference bodies are in
// refs/photopage/ref.cpp). Class declaration, users and layout: src/photopage.h. IMPLEMENT_DYNCREATE(CPhotoPage, CPropertyPage)
// and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x00402550
// _GetBaseClass and 0x00402590 _GetBaseMessageMap (the static functions below), 0x00402560 / 0x00402570 the AFX_CLASSINIT initializer
// (static object 0x004127cc), 0x00402b70 the scalar deleting destructor, the EH funclets 0x00402545 (CreateObject: CObject::operator
// delete copy 0x004022a0), 0x00402903 .. 0x00402b67 (constructor: the members' partial-construction destructors and ~CPropertyPage),
// 0x00402c5f .. 0x00402d3b (destructor: the members' destructors in reverse order, ~CPropertyPage), 0x004033e1 .. 0x00403405 (LoadAlbum:
// the new CPhotoItem block, ~CArchive, ~CFile, ~CRegistryHandler), 0x004035e1 .. 0x0040360b (SaveAlbum: ~CArchive, the inline
// CFileException's m_strFileName / ~CException / ~CFileException, ~CFile), 0x00403a69 / 0x00403a7d (OnTakePhoto: the new block,
// ~CWaitCursor), 0x00403c37 (OnDeletePhoto: the message text), 0x00403dcf .. 0x00403df1 (OnSavePhoto: the CStrings; 0x00403df1 calls the
// implicit inline ~CFileDialog 0x00403e00 with its funclets 0x00403e44 / 0x00403e5c), 0x00403f56 .. 0x00403f77 (TrimFileName),
// 0x0040405c / 0x00404152 (OnNext / OnPrev: ~CWaitCursor); the inline MFC copies at the end of the file 0x00404170 .. 0x0040480c (the
// CGdiObject / CBitmap / CButton / CBitmapButton constructors, destructors and scalar deleting destructors, the CStatic / CEdit scalar
// deleting destructors, ~CWaitCursor 0x004044b0, ~CCommonDialog 0x004044c0, and their funclets). Inline MFC used by the bodies: the
// member controls' constructors (CWnd() + their vtables; CBitmapButton = CButton + four CBitmaps: m_deleteButton .. m_nextButton built
// in line, m_nextButton's CButton part through 0x00404410, m_prevButton through 0x00404510), the CFileException constructor (CException()
// MFC40 336 + its vtable 0x0040e180, m_cause 0, m_lOsError -1, m_strFileName = NULL), CWaitCursor (AfxGetApp() =
// AfxGetModuleState()->m_pCurrentWinApp, BeginWaitCursor / EndWaitCursor), strcat (rep scasb / movs; the " x|\x8c" append is written as
// four byte stores), the CArchive << / >> of a WORD (afx.inl, on the buffer), CObArray Add / RemoveAll / GetSize / operator[], CString
// operator LPCSTR / GetLength / operator[], CWnd::GetSafeHwnd / GetClientRect / Invalidate / SendMessage (USER32 on m_hWnd),
// CWnd::OnCreate / OnDestroy / OnPaint = Default(). ORIGINAL BUGs and QUIRKs: see the header.
#include <windows.h>
#include <string.h>
#include "photopage.h"
#include "ownersheet.h"
#include "photoitem.h"
#include "registryhandler.h"

#ifndef OFN_EXPLORER
#define OFN_EXPLORER 0x80000  // commdlg.h (not in behavior-test/fake_win/windows.h)
#endif
extern "C" char* __cdecl _getcwd(char* buffer, int maxlen);  // MSVCRT40 (direct.h)
extern "C" int __cdecl _chdir(const char* dirname);          // MSVCRT40 (direct.h)

// RE_CLASS(CPhotoPage)
// RE_HOOK(CreateObject, 0x004024e0)
// RE_HOOK(GetRuntimeClass, 0x00402580)
// RE_HOOK(GetMessageMap, 0x004025a0)
// RE_HOOK(CPhotoPage, 0x004025b0)
// RE_HOOK(~CPhotoPage, 0x00402b90)
// RE_HOOK(DoDataExchange, 0x00402d50)
// RE_HOOK(OnCreate, 0x00402de0)
// RE_HOOK(OnDestroy, 0x00402e30)
// RE_HOOK(OnSetFont, 0x00402e60)
// RE_HOOK(OnInitDialog, 0x00402e70)
// RE_HOOK(OnPaint, 0x00402f60)
// RE_HOOK(OnPaletteChanged, 0x00403050)
// RE_HOOK(OnQueryNewPalette, 0x00403060)
// RE_HOOK(Setup, 0x00403070)
// RE_HOOK(Refresh, 0x004030c0)
// RE_HOOK(LoadSettings, 0x00403110)
// RE_HOOK(SaveSettings, 0x00403160)
// RE_HOOK(InitPage, 0x00403190)
// RE_HOOK(LoadAlbum, 0x004031a0)
// RE_HOOK(SaveAlbum, 0x00403430)
// RE_HOOK(TogglePause, 0x00403620)
// RE_HOOK(SaveDescription, 0x00403640)
// RE_HOOK(ShowPhoto, 0x00403680)
// RE_HOOK(AddPhoto, 0x00403720)
// RE_HOOK(DrawPhoto, 0x00403760)
// RE_HOOK(RunScript, 0x004037d0)
// RE_HOOK(OnKillActive, 0x00403820)
// RE_HOOK(OnSetActive, 0x00403830)
// RE_HOOK(OnTakePhoto, 0x00403840)
// RE_HOOK(RetakePhoto, 0x00403a90)
// RE_HOOK(OnDeletePhoto, 0x00403aa0)
// RE_HOOK(InitPictures, 0x00403c40)
// RE_HOOK(LoadPictures, 0x00403c50)
// RE_HOOK(OnSavePhoto, 0x00403c70)
// RE_HOOK(OnChangeDescription, 0x00403e70)
// RE_HOOK(TrimFileName, 0x00403e80)
// RE_HOOK(OnNext, 0x00403f80)
// RE_HOOK(OnPrev, 0x00404070)
// RE_HOOK(OnCmdClose, 0x00404160)

// MFC helper: tells the runtime-class system that the page derives from CPropertyPage.
static CRuntimeClass* __stdcall CPhotoPage_GetBaseClass()  // 0x00402550
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x00413698)
}

const CRuntimeClass CPhotoPage::classCPhotoPage = {
    "CPhotoPage", sizeof(CPhotoPage), 0xFFFF, &CPhotoPage::CreateObject, &CPhotoPage_GetBaseClass, NULL};  // 0x00412118 ("CPhotoPage" 0x00412108)
static const AFX_CLASSINIT _init_CPhotoPage(RUNTIME_CLASS(CPhotoPage));  // 0x004127cc

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall CPhotoPage_GetBaseMessageMap()  // 0x00402590
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x0041369c)
}

// Which Windows messages, buttons and edit-box changes this page handles.
// message map 0x0040e1d8 (entries 0x0040e1e0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_COMMAND(0x42c CAMERA / 0x42b DELETE / 0x42a
// SAVEAS), ON_EN_CHANGE(0x428), ON_COMMAND(0x42d NEXT / 0x430 PREV), ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x45c "Close")
static const AFX_MSGMAP_ENTRY CPhotoPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPhotoPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnPaint},
    {WM_COMMAND, CN_COMMAND, 0x42c, 0x42c, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnTakePhoto},
    {WM_COMMAND, CN_COMMAND, 0x42b, 0x42b, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnDeletePhoto},
    {WM_COMMAND, CN_COMMAND, 0x42a, 0x42a, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnSavePhoto},
    {WM_COMMAND, EN_CHANGE, 0x428, 0x428, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnChangeDescription},
    {WM_COMMAND, CN_COMMAND, 0x42d, 0x42d, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnNext},
    {WM_COMMAND, CN_COMMAND, 0x430, 0x430, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnPrev},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CPhotoPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CPhotoPage::OnQueryNewPalette},
    {WM_COMMAND, CN_COMMAND, 0x45c, 0x45c, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPhotoPage::messageMap = {&CPhotoPage_GetBaseMessageMap, CPhotoPage_messageEntries};

// MFC factory function (the class is DYNCREATE).
// 0x004024e0
CObject* __stdcall CPhotoPage::CreateObject()
{
    return new CPhotoPage;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x00402580
CRuntimeClass* CPhotoPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhotoPage::classCPhotoPage;
}

// MFC boilerplate: returns this class's message map.
// 0x004025a0
const AFX_MSGMAP* CPhotoPage::GetMessageMap() const
{
    return &CPhotoPage::messageMap;
}

// Builds the page from dialog template 137 with an empty album (grown 4 photos at a time).
// 0x004025b0
CPhotoPage::CPhotoPage() : CPropertyPage(CPhotoPage::IDD), m_initialized(FALSE)
{
    m_pSheet = NULL;
    m_macro = 0;
    m_scriptOk = FALSE;
    m_changed = FALSE;
    m_pFont = NULL;
    m_pPhoto = NULL;
    m_index = 0;
    m_photos.SetSize(0, 4);
    m_description = "";
    m_date = "";
}

// Nothing to do: the members clean themselves up.
// 0x00402b90
CPhotoPage::~CPhotoPage()
{
}

// Binds the controls: the picture frame, the date text and the description box (max 1024
// characters; the date max 128).
// 0x00402d50
void CPhotoPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x42f, m_frame);
    DDX_Control(pDX, 0x429, m_dateFrame);
    DDX_Control(pDX, 0x428, m_edit);
    DDX_Text(pDX, 0x428, m_description);
    DDV_MaxChars(pDX, m_description, 0x400);
    DDX_Text(pDX, 0x429, m_date);
    DDV_MaxChars(pDX, m_date, 0x80);
}

// WM_CREATE: needs its sheet; sets the kit's font. Returning -1 aborts the page.
// 0x00402de0
int CPhotoPage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (Default() == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// WM_DESTROY: write the album back, remember the shown photo number, clear the strings.
// 0x00402e30
void CPhotoPage::OnDestroy()
{
    SaveAlbum();
    SaveSettings();
    m_title.Empty();
    m_albumPath.Empty();
    Default();
}

// The dialog asked for a font: always use the kit's own font instead.
// 0x00402e60
void CPhotoPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// The page's window is first shown: remember the pause state and the current folder, load the
// five bitmap buttons, create the frame picture, load the blank-page sprite and read the album.
// 0x00402e70
BOOL CPhotoPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_paused = m_pSheet->IsSheetPaused();
    InitPage();
    m_initialized = TRUE;
    LoadSettings();
    // Remembered so OnSavePhoto can come back here after the file dialog moved elsewhere.
    _getcwd(m_cwd, 0x60);
    m_deleteButton.AutoLoad(0x42b, this);
    m_saveButton.AutoLoad(0x42a, this);
    m_takeButton.AutoLoad(0x42c, this);
    m_nextButton.AutoLoad(0x42d, this);
    m_prevButton.AutoLoad(0x430, this);
    RECT rect;
    m_frame.GetClientRect(&rect);
    m_picture.Create(&m_frame, rect, "photograph.bmp", 0x474, 1, NULL);
    InitPictures();
    LoadAlbum();
    return TRUE;
}

// WM_PAINT: marks the page and all its controls (including the button labels 0x45e..0x462) as
// needing a redraw, then paints normally. (A NULL control crashes it: see the header.)
// 0x00402f60
void CPhotoPage::OnPaint()
{
    Invalidate(FALSE);
    m_deleteButton.Invalidate(FALSE);
    m_saveButton.Invalidate(FALSE);
    m_takeButton.Invalidate(FALSE);
    m_nextButton.Invalidate(FALSE);
    m_prevButton.Invalidate(FALSE);
    m_dateFrame.Invalidate(FALSE);
    m_edit.Invalidate(FALSE);
    GetDlgItem(0x45e)->Invalidate(FALSE);
    GetDlgItem(0x45f)->Invalidate(FALSE);
    GetDlgItem(0x460)->Invalidate(FALSE);
    GetDlgItem(0x461)->Invalidate(FALSE);
    GetDlgItem(0x462)->Invalidate(FALSE);
    Default();
}

// Another window changed the palette: realize the picture's palette again.
// 0x00403050
void CPhotoPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// The page gets focus: let the picture realize its palette.
// 0x00403060
BOOL CPhotoPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by the sheet before the page is added: remember the sheet, tab title and font.
// 0x00403070
BOOL CPhotoPage::Setup(COwnerSheet* sheet, LPCSTR title, CFont* font)
{
    m_pSheet = sheet;
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_pFont = font;
    m_psp.hIcon = NULL;
    m_psp.dwFlags |= PSP_USEHICON;
    return TRUE;
}

// The game selected another norn: save the old norn's album and load the new one's.
// 0x004030c0
BOOL CPhotoPage::Refresh()
{
    if (GetSafeHwnd() != NULL) {
        if (!SaveAlbum())
            return FALSE;
        // (LoadAlbum returns 0 also when the new norn simply has no album yet; the page then
        // skips its Invalidate, but LoadAlbum has already drawn the blank page.)
        if (!LoadAlbum())
            return FALSE;
        Invalidate(FALSE);
    }
    return TRUE;
}

// Reads the last shown photo number ("Photo") from the kit's registry key.
// 0x00403110
BOOL CPhotoPage::LoadSettings()
{
    CRegistryHandler* registry = &m_pSheet->m_registry;
    if (registry == NULL)
        return FALSE;
    // (GetInt is assumed to always fill "value", using m_index as its default.)
    int value;
    registry->GetInt(FALSE, "Photo", &value, m_index);
    m_index = value;
    return TRUE;
}

// Writes the shown photo number ("Photo") to the kit's registry key.
// 0x00403160
BOOL CPhotoPage::SaveSettings()
{
    CRegistryHandler* registry = &m_pSheet->m_registry;
    if (registry == NULL)
        return FALSE;
    registry->SetInt(FALSE, "Photo", m_index);
    return TRUE;
}

// Hook for page set-up; does nothing.
// 0x00403190
BOOL CPhotoPage::InitPage()
{
    return TRUE;
}

// Loads the selected norn's album: asks the game for its moniker, builds the file name
// "<Creatures folder><moniker>.Photo Album", reads the photos and shows the current one.
// Returns -1 (no macro holder), 0 (query failed, no file, or out of memory) or 1 (loaded).
// 0x004031a0
int CPhotoPage::LoadAlbum()
{
    // This page's own reply-mode macro holder in the game (the old one is freed first).
    m_macro = m_pSheet->InitMacro(1, m_macro);
    if (m_macro == 0)
        return -1;

    if (!m_pSheet->LoadScript(m_macro, "dde: getb monk"))
        return 0;

    if (!m_pSheet->RequestReply(m_macro))
        return 0;

    {
        CRegistryHandler registry;
        char directory[MAX_PATH];
        registry.Open("Gameware Development", "Creatures 1", "1.0");
        // (Main Directory read from HKCU, not HKLM: see R-OWN-03 in ownersheet.cpp.)
        registry.GetString(FALSE, "Main Directory", directory, sizeof(directory), "");
        m_albumPath = directory;
        m_albumPath += (LPCSTR)m_pSheet->m_reply;
    }
    m_albumPath += ".Photo Album";

    CFile file;
    if (!file.Open(m_albumPath, CFile::modeRead, NULL))
    {
        ShowPhoto();
        return 0;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    WORD count;
    ar >> count;
    for (int i = 0; i < count; i++)
    {
        CPhotoItem* item = new CPhotoItem;
        if (item == NULL)
            return 0;
        item->Serialize(ar);
        AddPhoto(item);
    }
    ar.Close();
    file.Close();
    // REVIEW-QUIRK R-OWN-05: m_index is not reset for the new album. It is kept from the previous
    // norn (and from the last session, via the registry), so if this album has fewer photos the
    // blank page is shown even though photos exist, until the player presses NEXT / PREV.
    ShowPhoto();
    return 1;
}

// Writes every photo to the album file (count first), deleting each photo object after writing it,
// and empties the page. Returns FALSE (after an error box) if the file cannot be created.
// 0x00403430
BOOL CPhotoPage::SaveAlbum()
{
    CFile file;
    CFileException e;

    // (When LoadAlbum never got as far as setting m_albumPath, the empty name fails here and the
    // player sees a file error box, e.g. when the page closes.)
    if (!file.Open(m_albumPath, CFile::modeCreate | CFile::modeWrite, &e)) {
        e.ReportError(0, 0);
        return FALSE;
    }

    SaveDescription();

    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    ar << (WORD)m_photos.GetSize();

    int i = 0;
    if (0 < m_photos.GetSize()) {
        do {
            CObject* photo = m_photos[i];
            if (photo != NULL) {
                photo->Serialize(ar);
                delete photo;
            }
            i++;
        } while (i < m_photos.GetSize());
    }

    ar.Close();
    file.Close();

    m_photos.SetSize(0, -1);
    m_description.Empty();
    m_date.Empty();
    UpdateData(FALSE);
    m_pPhoto = NULL;
    return TRUE;
}

// The pause state flipped (see COwnerSheet::OnPauseChange, which in practice never calls this).
// 0x00403620
void CPhotoPage::TogglePause()
{
    m_paused = !m_paused;
    m_active = !m_paused;
}

// Stores the edited description text into the photo being shown (only if the box was changed).
// 0x00403640
void CPhotoPage::SaveDescription()
{
    UpdateData(TRUE);
    if (m_changed && m_pPhoto != NULL) {
        m_pPhoto->m_description = (LPCSTR)m_description;
        m_changed = FALSE;
    }
}

// Shows photo number m_index, or the blank-page sprite if m_index is past the last photo.
// REVIEW-BUG R-OWN-07: the photo's own description and date are never copied into the page's
// m_description / m_date before UpdateData(FALSE) (Funeral Kit's version of this function does
// copy them). So the date box is always empty, a description typed for one photo is saved into
// that photo but never shown again, and while browsing the description box keeps showing the
// last text typed, whichever photo is on screen; editing it then stores that text into the
// photo now shown.
// 0x00403680
void CPhotoPage::ShowPhoto()
{
    if (m_index > m_photos.GetSize() - 1) {
        // The photo area inside "photograph.bmp": top-left (62, 32), bottom-right (182, 172).
        POINT pos = {0x3e, 0x20};
        RECT rect = {0x3e, 0x20, 0xb6, 0xac};
        m_blank.Draw(m_picture.m_pDIB, FALSE, &pos, &rect);
        m_picture.Draw(NULL, 0, 0);
        return;
    }
    m_pPhoto = (CPhotoItem*)m_photos[m_index];
    if (m_pPhoto != NULL) {
        DrawPhoto();
        UpdateData(FALSE);
    }
}

// Appends a photo to the album and tells it which bitmap to draw itself into.
// 0x00403720
BOOL CPhotoPage::AddPhoto(CPhotoItem* item)
{
    if (item == NULL)
        return FALSE;
    m_photos.Add(item);
    item->m_pCanvas = m_picture.m_pDIB;
    return TRUE;
}

// Draws the current photo into the frame picture at (62, 32) and repaints that area.
// 0x00403760
void CPhotoPage::DrawPhoto()
{
    POINT pos = {0x3e, 0x20};
    RECT rect = {0x3e, 0x20, 0xb6, 0xac};
    if (m_pPhoto != NULL)
        m_pPhoto->Draw(m_picture.m_pDIB, &pos, FALSE);
    m_picture.Draw(&rect, 0, 0);
}

// Loads a script into this page's macro holder (does not run it). Remembers and returns success.
// 0x004037d0
BOOL CPhotoPage::RunScript(LPCSTR script)
{
    if (m_macro == 0 || script == NULL) {
        m_scriptOk = FALSE;
        return FALSE;
    }
    m_scriptOk = m_pSheet->LoadScript(m_macro, script);
    return m_scriptOk;
}

// The page loses focus: default handling.
// 0x00403820
BOOL CPhotoPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// The page becomes the visible tab: default handling.
// 0x00403830
BOOL CPhotoPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// CAMERA button: asks the game to photograph the selected norn (see the file header for the
// script), loads the picture file the game wrote, adds it as the newest photo and shows it, and
// deletes the file. Does nothing while paused.
// 0x00403840
void CPhotoPage::OnTakePhoto()
{
    if (m_paused)
        return;

    CWaitCursor wait;

    SaveDescription();

    // 3 x 4 KB of local buffers: the compiler emits a stack probe (_chkstk) for this function.
    char script[0x1000] = "";
    char pict[0x1000] = "";
    char unused[0x1000];

    wsprintf(script, "inst,");
    strcat(script, "dde: panc,");
    wsprintf(pict, "dde: pict", unused);
    strcat(script, pict);
    // " x|" + byte 0x8c: width 120 ('x'), a separator, height 140 (0x8c). The ',' of ",endm"
    // that follows is the separator after the height.
    strcat(script, " x|\x8c");
    strcat(script, ",endm");

    if (RunScript(script) && !m_pSheet->RequestReply(m_macro))
        return;

    LPCSTR reply = (LPCSTR)m_pSheet->m_reply;
    if (*reply == '\0')
    {
        RetakePhoto();
        return;
    }

    CPhotoItem* item = new CPhotoItem;
    if (item == NULL)
        return;

    if (item->LoadFile(reply) && AddPhoto(item))
    {
        m_index = m_photos.GetSize() - 1;
        ShowPhoto();
    }
    CFile::Remove(reply);
}

// Tries the photo again; only called by OnTakePhoto when the game's reply was empty.
// 0x00403a90
void CPhotoPage::RetakePhoto()
{
    OnTakePhoto();
}

// DELETE button: after a Yes/No question (string 0x78), removes the shown photo from the album
// and shows the next one (or the first, or the blank page if the album is now empty).
// 0x00403aa0
void CPhotoPage::OnDeletePhoto()
{
    if (m_paused || m_pPhoto == NULL)
        return;

    CString text;
    text.LoadString(0x78);
    if (AfxMessageBox(text, MB_YESNO | MB_ICONQUESTION, 0) != IDYES)
        return;

    delete m_pPhoto;
    m_photos.RemoveAt(m_index);
    m_pPhoto = NULL;
    if (m_index > m_photos.GetSize() - 1)
        m_index = 0;

    if (m_photos.GetSize() != 0) {
        m_pPhoto = (CPhotoItem*)m_photos[m_index];
    } else {
        POINT pos = {0x3e, 0x20};
        RECT rect = {0x3e, 0x20, 0xb6, 0xac};
        m_blank.Draw(m_picture.m_pDIB, FALSE, &pos, &rect);
        m_picture.Draw(NULL, 0, 0);
        Invalidate(FALSE);
        m_deleteButton.Invalidate(FALSE);
        m_saveButton.Invalidate(FALSE);
        m_takeButton.Invalidate(FALSE);
        m_nextButton.Invalidate(FALSE);
        m_prevButton.Invalidate(FALSE);
    }
    ShowPhoto();
}

// Loads the pictures the page needs (just the blank-page sprite). Always TRUE.
// 0x00403c40
BOOL CPhotoPage::InitPictures()
{
    LoadPictures();
    return TRUE;
}

// Loads "Blank.bmp", the picture shown where there is no photo.
// 0x00403c50
void CPhotoPage::LoadPictures()
{
    // m_blank is the CSprite at this + 0x124; 0x004054d0 is CSprite::Load(LPCSTR)
    m_blank.Load("Blank.bmp");
}

// SAVEAS button: asks for a .bmp file name and saves the shown photo there. Names of 256
// characters or more are refused (message 0x67) and the dialog is shown again.
// 0x00403c70
void CPhotoPage::OnSavePhoto()
{
    if (m_paused == FALSE && m_pPhoto != NULL)
    {
        // REVIEW-BUG R-OWN-06: the file dialog may change the program's current folder (no
        // OFN_NOCHANGEDIR), but the saved folder m_cwd is only restored after a successful save. If
        // the player browses elsewhere and then cancels, the kit stays in that folder, and later
        // file names that are relative to the Creatures folder ("birth.bmp", "Blank.bmp",
        // "photograph.bmp" when a page is rebuilt) are no longer found. (Also, m_cwd holds only
        // 96 characters: if the Creatures folder path is longer, _getcwd fails and leaves it unset.)
        CFileDialog dialog(FALSE, "bmp", "*.bmp", OFN_EXPLORER | OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bitmaps (*.bmp)|*.bmp|All files (*.*)|*.*||", this);
        int result = dialog.DoModal();
        while (result == IDOK)
        {
            RECT rect = {0x3e, 0x20, 0xb6, 0xac};
            CString path = dialog.GetPathName();
            if (path.GetLength() < 0x100)
            {
                CString name = TrimFileName(path);
                m_pPhoto->Save(name, &rect);
                name.Empty();
                _chdir(m_cwd);
                break;
            }
            AfxMessageBox(0x67, MB_OK, (UINT)-1);
            result = dialog.DoModal();
        }
    }
}

// The description box was edited: remember to save it into the photo.
// 0x00403e70
void CPhotoPage::OnChangeDescription()
{
    m_changed = TRUE;
}

// Cleans up a file name: keeps the extension and removes spaces just before the dot
// (e.g. "C:\pics\norn  .bmp" becomes "C:\pics\norn.bmp"). Works on the reversed string: first
// copies up to and including the first '.', then the rest, skipping the leading spaces.
// 0x00403e80
CString CPhotoPage::TrimFileName(CString fileName)
{
    int i = 0;
    BOOL skipping = TRUE;
    CString result;
    fileName.MakeReverse();
    result.Empty();
    int n = fileName.Find('.') + 1;
    if (0 < n) {
        do {
            char c = fileName[i];
            i = i + 1;
            result += c;
        } while (i < n);
    }
    if (n < fileName.GetLength()) {
        do {
            if (!skipping || fileName[n] != ' ') {
                skipping = FALSE;
                result += fileName[n];
            }
            n = n + 1;
        } while (n < fileName.GetLength());
    }
    result.MakeReverse();
    // xpvalidate KF08 (the game's F11): MSVC 4 has no named return value optimisation; the original copy-constructs the
    // return value from result (0x00403f1e-0x00403f25: lea eax, [ebp-0x10]; mov ecx, [ebp+8]; push eax; call CString(const
    // CString&), MFC40 #481) and then destroys result (0x00403f32 -> ~CString #706). `return result;` built result in the
    // return slot instead (no #481 / #706 calls)
    return CString(result);
}

// NEXT button: saves the description, moves to the next photo (wrapping to the first) and shows it.
// 0x00403f80
void CPhotoPage::OnNext()
{
    if (m_paused)
        return;
    CWaitCursor wait;
    SaveDescription();
    if (++m_index > m_photos.GetSize() - 1)
        m_index = 0;
    ShowPhoto();
    m_deleteButton.Invalidate(FALSE);
    m_saveButton.Invalidate(FALSE);
    m_takeButton.Invalidate(FALSE);
    m_nextButton.Invalidate(FALSE);
    m_prevButton.Invalidate(FALSE);
}

// PREV button: saves the description, moves to the previous photo (wrapping to the last) and shows it.
// 0x00404070
void CPhotoPage::OnPrev()
{
    if (m_paused)
        return;

    CWaitCursor wait;

    SaveDescription();
    if (--m_index < 0)
    {
        m_index = 0;
        if (m_photos.GetSize() - 1 >= 0)
            m_index = m_photos.GetSize() - 1;
    }
    ShowPhoto();
    m_deleteButton.Invalidate(FALSE);
    m_saveButton.Invalidate(FALSE);
    m_takeButton.Invalidate(FALSE);
    m_nextButton.Invalidate(FALSE);
    m_prevButton.Invalidate(FALSE);
}

// The "Close" button: close the whole kit.
// 0x00404160
void CPhotoPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
