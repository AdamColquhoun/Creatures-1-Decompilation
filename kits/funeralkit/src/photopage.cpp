// ---- Overview (plain English) ----
// The album tab of earlier graves. On first display it reads the "Album" index (names and "had photos" marks)
// and "The Graveyard" (one CPhotoItem per grave: date, picture, name, epitaph), then shows the remembered entry.
// NEXT / PREV move through the graves. The epitaph is shown in an edit box and can be changed, but see R-FUN-03:
// such changes are never written back.
//
// SCAFFOLD (tick 17 prep, queue 17 halves A and B): every hooked member is the placeholder body; the reference bodies are refs/photopage/ref.cpp.
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") photo-album page CPhotoPage (reconstruction; tick 17, queue 17 = halves A and B).
// Class declaration: src/photopage.h. NEW class, written from FuneralKit.exe's own bytes (Injector's CObjectInjectorDlg and this project's
// CGravePage are the patterns only). IMPLEMENT_DYNCREATE(CPhotoPage, CPropertyPage) and its message map written out (MFC 4.0, _AFXDLL).
// Compiler-generated or inline MFC code, not reconstructed as source: 0x004018c0 _GetBaseClass and 0x00401900 _GetBaseMessageMap (the
// static functions below), 0x004018d0 / 0x004018e0 the AFX_CLASSINIT initializer (static object 0x004116ac), 0x00402090 the scalar
// deleting destructor, the EH funclets 0x004018b5 (CreateObject: CObject::operator delete 0x00401670), 0x00401d3b .. 0x0040207f
// (constructor: the members' destructors and ~CPropertyPage), 0x004021d0 .. 0x0040232a (destructor: the same), 0x004026e2 / 0x004026f4
// and 0x00402795 / 0x004027a7 (LoadSettings / SaveSettings: the by-value copy of the name, the local), 0x00402a25 .. 0x00402a65
// (LoadAlbum: the name, ~CArchive, ~CRegistryHandler, the inline CFileException's partial states, ~CFile), 0x00402d75 .. 0x00402db4
// (LoadPhotos: the new CPhotoItem block, the two archives, the registry, the file), 0x00402fc0 (ShowPhoto: GetAt's copy), 0x00403316 /
// 0x004033ac (~CWaitCursor, the out-of-line copy 0x004036e0); the inline MFC copies at the end of the file 0x00403060 .. 0x004039ec
// (CStringArray::GetAt by value, the CGdiObject / CBitmap / CBitmapButton constructors and destructors, the controls' scalar deleting
// destructors, CWnd's inline DoDataExchange / BeginModalState / EndModalState, ~CWaitCursor). 0x004027e6 is not a function: it is inside
// LoadAlbum (Ghidra split it there; ApplyFuneralKitPhoto.java joins it again). Inline MFC used by the bodies: the member controls'
// constructors (CWnd() + their vtables; CBitmapButton = CButton + four CBitmaps; m_prevButton's through the out-of-line copy 0x004036f0),
// the CFileException constructor (CException() MFC40 336 + its vtable 0x0040e030, m_cause 0, m_lOsError -1, m_strFileName = NULL),
// strcat (rep scasb / movs), the CArchive >> of a WORD / LONG (afx.inl, on the buffer), CObArray / CUIntArray / CStringArray Add /
// RemoveAll / operator[], CWnd::GetClientRect / Invalidate / SendMessage (USER32 on m_hWnd), CWnd::OnCreate / OnDestroy / OnPaint =
// Default(), CWaitCursor (AfxGetApp() = AfxGetModuleState()->m_pCurrentWinApp, BeginWaitCursor / EndWaitCursor).
#include <windows.h>
#include <string.h>
#include "photopage.h"
#include "funeralsheet.h"
#include "photoitem.h"
#include "registryhandler.h"

// RE_CLASS(CPhotoPage)
// RE_HOOK(CreateObject, 0x00401850)
// RE_HOOK(GetRuntimeClass, 0x004018f0)
// RE_HOOK(GetMessageMap, 0x00401910)
// RE_HOOK(CPhotoPage, 0x00401920)
// RE_HOOK(~CPhotoPage, 0x004020b0)
// RE_HOOK(DoDataExchange, 0x00402340)
// RE_HOOK(OnCreate, 0x004023f0)
// RE_HOOK(OnDestroy, 0x00402440)
// RE_HOOK(OnSetFont, 0x004024c0)
// RE_HOOK(OnInitDialog, 0x004024d0)
// RE_HOOK(OnPaint, 0x00402570)
// RE_HOOK(OnPaletteChanged, 0x004025d0)
// RE_HOOK(OnQueryNewPalette, 0x004025e0)
// RE_HOOK(Setup, 0x004025f0)
// RE_HOOK(LoadSettings, 0x00402640)
// RE_HOOK(SaveSettings, 0x00402700)
// RE_HOOK(InitPage, 0x004027b0)
// RE_HOOK(LoadAlbum, 0x004027c0)
// RE_HOOK(LoadPhotos, 0x00402a70)
// RE_HOOK(SaveDescription, 0x00402dc0)
// RE_HOOK(ShowPhoto, 0x00402e00)
// RE_HOOK(AddPhoto, 0x004030d0)
// RE_HOOK(DrawPhoto, 0x00403110)
// RE_HOOK(OnKillActive, 0x00403220)
// RE_HOOK(OnSetActive, 0x00403230)
// RE_HOOK(InitPictures, 0x00403240)
// RE_HOOK(LoadPictures, 0x00403250)
// RE_HOOK(OnChangeDescription, 0x00403280)
// RE_HOOK(OnNext, 0x00403290)
// RE_HOOK(OnPrev, 0x00403320)
// RE_HOOK(OnCmdClose, 0x004033c0)

// MFC run-time type information: CPhotoPage derives from CPropertyPage.
static CRuntimeClass* __stdcall CPhotoPage_GetBaseClass()  // 0x004018c0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CPhotoPage::classCPhotoPage = {
    "CPhotoPage", sizeof(CPhotoPage), 0xFFFF, &CPhotoPage::CreateObject, &CPhotoPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CPhotoPage(RUNTIME_CLASS(CPhotoPage));  // 0x004116ac

// Messages and buttons handled by the album tab.
static const AFX_MSGMAP* __stdcall CPhotoPage_GetBaseMessageMap()  // 0x00401900
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x0040e078: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_EN_CHANGE(0x428), ON_COMMAND(0x42d / 0x430) (NEXT, PREV),
// ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x456) ("Close")
static const AFX_MSGMAP_ENTRY CPhotoPage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CPhotoPage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnPaint},
    {WM_COMMAND, EN_CHANGE, 0x428, 0x428, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnChangeDescription},
    {WM_COMMAND, CN_COMMAND, 0x42d, 0x42d, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnNext},
    {WM_COMMAND, CN_COMMAND, 0x430, 0x430, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnPrev},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CPhotoPage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CPhotoPage::OnQueryNewPalette},
    {WM_COMMAND, CN_COMMAND, 0x456, 0x456, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CPhotoPage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CPhotoPage::messageMap = {&CPhotoPage_GetBaseMessageMap, CPhotoPage_messageEntries};

// MFC factory function: makes a blank album page.
// 0x00401850
CObject* __stdcall CPhotoPage::CreateObject()
{
    return new CPhotoPage;
}

// Returns the run-time class record ("CPhotoPage").
// 0x004018f0
CRuntimeClass* CPhotoPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CPhotoPage::classCPhotoPage;
}

// Returns this class's message map.
// 0x00401910
const AFX_MSGMAP* CPhotoPage::GetMessageMap() const
{
    return &CPhotoPage::messageMap;
}

// Constructor: dialog template 0xb6; clears pointers and texts; the lists grow 4 entries at a time.
// 0x00401920
CPhotoPage::CPhotoPage() : CPropertyPage(CPhotoPage::IDD)
{
    m_pSheet = NULL;
    m_unknown1b4 = 0;
    m_unknown1b8 = 0;
    m_changed = FALSE;
    m_pFont = NULL;
    m_pPhoto = NULL;
    m_index = 0;
    m_photos.SetSize(0, 4);
    m_graveItems.SetSize(0, 4);
    m_description = "";
    m_date = "";
    m_name = "";
}

// Destructor: nothing to do by hand.
// 0x004020b0
CPhotoPage::~CPhotoPage()
{
}

// Connects the dialog controls to the member variables: name, picture frame, date and epitaph (epitaph up to
// 1024 characters, date up to 128).
// 0x00402340
void CPhotoPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x42a, m_nameFrame);
    DDX_Control(pDX, 0x42f, m_pictureFrame);
    DDX_Control(pDX, 0x429, m_dateFrame);
    DDX_Control(pDX, 0x428, m_edit);
    DDX_Text(pDX, 0x428, m_description);
    DDV_MaxChars(pDX, m_description, 0x400);
    DDX_Text(pDX, 0x429, m_date);
    DDV_MaxChars(pDX, m_date, 0x80);
    DDX_Text(pDX, 0x42a, m_name);
}

// WM_CREATE: refuses to be created without an owning sheet, then sets the kit's font.
// 0x004023f0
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

// WM_DESTROY: frees all the loaded graves (this page's own copies) and saves the current index.
// 0x00402440
void CPhotoPage::OnDestroy()
{
    int i = 0;
    if (0 < m_photos.GetSize()) {
        do {
            CPhotoItem* pItem = (CPhotoItem*)m_photos[i];
            if (pItem != NULL) {
                delete pItem;
            }
            i++;
        } while (i < m_photos.GetSize());
    }
    SaveSettings();
    m_title.Empty();
    m_unknown17c.Empty();
    m_graveItems.RemoveAll();
    m_photos.RemoveAll();
    Default();
}

// Font hook: always uses the kit's font.
// 0x004024c0
void CPhotoPage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// First display: restores the saved index, reads the album index, loads the buttons, creates the picture
// control ("grave.bmp"), loads the two background sprites and the graves, and shows the current one.
// 0x004024d0
BOOL CPhotoPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    InitPage();
    LoadSettings();
    LoadAlbum();
    m_nextButton.AutoLoad(0x42d, this);
    m_prevButton.AutoLoad(0x430, this);
    RECT rect;
    m_pictureFrame.GetClientRect(&rect);
    m_picture.Create(&m_pictureFrame, rect, "grave.bmp", 0x474, 1, NULL);
    InitPictures();
    LoadPhotos();
    return TRUE;
}

// WM_PAINT: marks the buttons and texts for repainting too (they sit on top of the picture), then paints.
// 0x00402570
void CPhotoPage::OnPaint()
{
    m_nextButton.Invalidate(FALSE);
    m_prevButton.Invalidate(FALSE);
    m_nameFrame.Invalidate(FALSE);
    m_dateFrame.Invalidate(FALSE);
    m_edit.Invalidate(FALSE);
    Default();
}

// Another window changed the palette: re-apply the picture's palette.
// 0x004025d0
void CPhotoPage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// The tab is about to get the focus: realise the picture's palette.
// 0x004025e0
BOOL CPhotoPage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Stores the owning sheet, the tab title and the font. Always TRUE.
// 0x004025f0
BOOL CPhotoPage::Setup(CPropSheet* sheet, LPCSTR title, CFont* font)
{
    m_pSheet = (CFuneralSheet*)sheet;
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.dwFlags |= PSP_USEHICON;
    m_pFont = font;
    m_psp.hIcon = NULL;
    return TRUE;
}

// Restores the index of the last viewed grave from the kit's registry key (value name: string 0x67).
// 0x00402640
BOOL CPhotoPage::LoadSettings()
{
    CRegistryHandler* registry = &m_pSheet->m_registry;
    if (registry == NULL)
        return FALSE;

    CString name;
    name.LoadString(0x67);
    int value;
    registry->GetIntByName(FALSE, name, &value, m_index);
    m_index = value;
    return TRUE;
}

// Saves the index of the viewed grave to the kit's registry key.
// 0x00402700
BOOL CPhotoPage::SaveSettings()
{
    CRegistryHandler* registry = &m_pSheet->m_registry;
    if (registry == NULL)
        return FALSE;

    CString name;
    name.LoadString(0x67);
    registry->SetIntByName(FALSE, name, m_index);
    return TRUE;
}

// Placeholder initialisation hook: does nothing.
// 0x004027b0
BOOL CPhotoPage::InitPage()
{
    return TRUE;
}

// Reads "<Main Directory>Album": DWORD count, count DWORD marks, then count names (the layout
// CFuneralSheet::SaveAlbum writes). FALSE if the file cannot be opened.
// 0x004027c0
BOOL CPhotoPage::LoadAlbum()
{
    char album[] = "Album";
    CFile file;
    CFileException e;
    CRegistryHandler registry;
    char path[MAX_PATH];

    registry.Open("Gameware Development", "Creatures 1", "1.0");
    registry.GetString(FALSE, "Main Directory", path, sizeof(path), "");

    // (the block below is that strcat written out as the compiler inlined it: length of "Album", end of path, copy)
    // inline strcat(path, album): strlen(album) + 1, strlen(path), then copy
    {
        UINT n = 0xffffffff;
        const char* s = album;
        char c;
        do {
            if (n == 0) break;
            n--;
            c = *s++;
        } while (c != '\0');
        n = ~n;

        int m = -1;
        char* d = path;
        do {
            if (m == 0) break;
            m--;
            c = *d++;
        } while (c != '\0');
        d--;

        const char* src = s - n;
        for (UINT k = n >> 2; k != 0; k--) {
            *(DWORD*)d = *(const DWORD*)src;
            src += 4;
            d += 4;
        }
        for (UINT k = n & 3; k != 0; k--)
            *d++ = *src++;
    }

    if (!file.Open(path, CFile::modeRead, &e))
        return FALSE;

    CArchive ar(&file, CArchive::load, 0x1000, NULL);

    // Inlined "ar >> count" for a 4-byte value: refill the buffer if fewer than 4 bytes are left, read, advance.
    if ((DWORD*)ar.m_lpBufMax < (DWORD*)ar.m_lpBufCur + 1)
        ar.FillBuffer((BYTE*)ar.m_lpBufCur + 4 - (BYTE*)ar.m_lpBufMax);
    int count = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur = (BYTE*)ar.m_lpBufCur + 4;

    int i;
    for (i = count; i > 0; i--)
    {
        if ((DWORD*)ar.m_lpBufMax < (DWORD*)ar.m_lpBufCur + 1)
            ar.FillBuffer((BYTE*)ar.m_lpBufCur + 4 - (BYTE*)ar.m_lpBufMax);
        UINT mark = *(UINT*)ar.m_lpBufCur;
        ar.m_lpBufCur = (BYTE*)ar.m_lpBufCur + 4;
        m_albumMarks.SetAtGrow(m_albumMarks.GetSize(), mark);
    }

    CString name;
    for (i = count; i > 0; i--)
    {
        ar >> name;
        m_albumNames.SetAtGrow(m_albumNames.GetSize(), name);
    }

    // REVIEW-QUIRK R-FUN-21: the file is closed BEFORE the archive. CArchive::Close on a loading archive seeks the
    // file back over any bytes it buffered but did not use; on a closed file that seek would fail and throw. It
    // works only because the whole file has been consumed by then (the album has no trailing data).
    file.Close();
    ar.Close();
    return TRUE;
}

// Reads "<Main Directory>The Graveyard" (WORD count + CPhotoItems) into this page's lists, then shows the
// current grave. The file is opened twice: once to check the count, once to read.
// 0x00402a70
BOOL CPhotoPage::LoadPhotos()
{
    CFile file;
    CRegistryHandler registry;
    char path[MAX_PATH];
    WORD count;

    registry.Open("Gameware Development", "Creatures 1", "1.0");
    registry.GetString(FALSE, "Main Directory", path, sizeof(path), "");
    strcat(path, "The Graveyard");

    if (!file.Open(path, CFile::modeRead, NULL))
    {
        ShowPhoto();
        return FALSE;
    }

    {
        CArchive header(&file, CArchive::load, 0x1000, NULL);
        header >> count;
        header.Close();
        file.Close();
        if (count == 0)
        {
            ShowPhoto();
            return FALSE;
        }
    }

    registry.GetString(FALSE, "Main Directory", path, sizeof(path), "");
    strcat(path, "The Graveyard");

    if (!file.Open(path, CFile::modeRead, NULL))
    {
        ShowPhoto();
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    int i = 0;
    ar >> count;
    int total = count;
    if (count != 0)
    {
        do
        {
            CPhotoItem* item = NULL;
            CPhotoItem* mem = new CPhotoItem;
            if (mem != NULL)
                item = mem;
            if (item == NULL)
            {
                ShowPhoto();
                return FALSE;
            }
            i++;
            m_graveItems.Add(item);
            item->Serialize(ar);
            AddPhoto(item);
        } while (i < total);
    }
    ar.Close();
    file.Close();
    ShowPhoto();
    return TRUE;
}

// Before moving to another grave: if the epitaph box was edited, copy its text into the current grave item.
// 0x00402dc0
void CPhotoPage::SaveDescription()
{
    UpdateData(TRUE);
    // REVIEW-BUG R-FUN-03: the edit only reaches this page's own copy of the item. "The Graveyard" is written
    // by CFuneralSheet::SaveGraveyard from the sheet's separate copy (m_graveItems, loaded independently in
    // LoadGraveyard), and only when a new grave was added. So changes typed into an old epitaph are always
    // lost when the kit closes, although the box lets the player edit them.
    if (m_changed && m_pPhoto != NULL) {
        m_pPhoto->m_description = (LPCSTR)m_description;
        m_changed = FALSE;
    }
}

// Shows grave m_index: its album name, date and epitaph, and either the photo on the gravestone (album mark 1)
// or the "unknown" picture (mark 0). Past the end of the list only the "unknown" picture is drawn.
// 0x00402e00
void CPhotoPage::ShowPhoto()
{
    POINT pos = { 0, 0 };
    // REVIEW-QUIRK R-FUN-14: this 250 x 299 rectangle is used with the "unknown" sprite, which is 240 x 302 in the
    // shipped Unknown.bmp (the other branch below uses the matching 240 x 302). CSprite::Draw does not clip, so
    // each row copies 10 bytes too many (they spill into the start of the next row, which then overwrites them)
    // and the top row writes 10 bytes past the end of the picture's pixel memory (into the unused remainder of
    // the memory page, so nothing visible happens) after reading 10 bytes past the sprite's own pixels; the
    // bottom 3 rows are not redrawn.
    RECT empty = { 0, 0, 0xfa, 0x12b };
    RECT unknown = { 0, 0, 0xf0, 0x12e };

    if (m_index > m_photos.GetSize() - 1) {
        m_unknownSprite.Draw(m_picture.m_pDIB, FALSE, &pos, &empty);
        m_picture.Draw(NULL, 0, 0);
        m_nextButton.Invalidate(FALSE);
        m_prevButton.Invalidate(FALSE);
        m_nameFrame.Invalidate(FALSE);
        m_dateFrame.Invalidate(FALSE);
        m_edit.Invalidate(FALSE);
        return;
    }

    m_pPhoto = (CPhotoItem*)m_photos[m_index];
    if (m_pPhoto == NULL)
        return;

    // REVIEW-BUG R-FUN-04: the album lists are indexed with the grave's index without checking that they are as
    // long as the grave list. They are kept in step only by SaveGrave appending to both at the same time. If
    // "Album" is shorter than "The Graveyard" (deleted, or one file written and the other not, or a crash
    // between the two saves), these reads go past the end of the arrays: a garbage mark and a garbage CString,
    // which can crash. If the files merely got out of order, graves show other creatures' names.
    UINT mark = m_albumMarks[m_index];
    m_name = m_albumNames.GetAt(m_index);

    if (mark != 0) {
        DrawPhoto();
    } else {
        m_unknownSprite.Draw(m_picture.m_pDIB, FALSE, &pos, &unknown);
        m_picture.Draw(NULL, 0, 0);
    }

    m_date = m_pPhoto->m_date;
    m_description = m_pPhoto->m_description;

    m_nextButton.Invalidate(FALSE);
    m_prevButton.Invalidate(FALSE);
    m_dateFrame.Invalidate(FALSE);
    m_nameFrame.Invalidate(FALSE);
    m_edit.Invalidate(FALSE);

    m_changed = FALSE;
    UpdateData(FALSE);
}

// Adds a loaded grave to the list and tells it which picture it may draw into.
// 0x004030d0
BOOL CPhotoPage::AddPhoto(CPhotoItem* item)
{
    if (item == NULL) {
        return FALSE;
    }
    m_photos.Add(item);
    item->m_pCanvas = m_picture.m_pDIB;
    return TRUE;
}

// Draws the gravestone background, then the grave's photo at (59, 29), and repaints the picture and controls.
// 0x00403110
void CPhotoPage::DrawPhoto()
{
    POINT origin = { 0, 0 };
    POINT pos = { 0x3b, 0x1d };
    RECT area = { 0, 0, 0xf0, 0x12e };
    RECT rect = { 0x3b, 0x1d, 0xb3, 0xa9 };

    m_graveSprite.Draw(m_picture.m_pDIB, FALSE, &origin, &area);
    m_picture.Draw(NULL, 0, 0);
    if (m_pPhoto != NULL) {
        m_pPhoto->Draw(m_picture.m_pDIB, &pos, FALSE);
    }
    m_picture.Draw(&rect, 0, 0);
    Invalidate(FALSE);
    m_nextButton.Invalidate(FALSE);
    m_prevButton.Invalidate(FALSE);
    m_dateFrame.Invalidate(FALSE);
    m_edit.Invalidate(FALSE);
    m_nameFrame.Invalidate(FALSE);
}

// Leaving the tab: default handling.
// 0x00403220
BOOL CPhotoPage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: default handling.
// 0x00403230
BOOL CPhotoPage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Loads the background pictures. Always TRUE.
// 0x00403240
BOOL CPhotoPage::InitPictures()
{
    LoadPictures();
    return TRUE;
}

// Loads the two backgrounds: "Unknown.bmp" (no photo) and "Grave.bmp" (gravestone).
// 0x00403250
BOOL CPhotoPage::LoadPictures()
{
    m_unknownSprite.Load("Unknown.bmp");
    m_graveSprite.Load("Grave.bmp");
    return TRUE;
}

// The epitaph box was edited: remember to copy the text back (SaveDescription).
// 0x00403280
void CPhotoPage::OnChangeDescription()
{
    m_changed = TRUE;
}

// NEXT button: keeps any edited epitaph (in memory only, see R-FUN-03) and shows the next grave, wrapping.
// 0x00403290
void CPhotoPage::OnNext()
{
    CWaitCursor wait;
    SaveDescription();
    if (++m_index > m_photos.GetSize() - 1) {
        m_index = 0;
    }
    ShowPhoto();
}

// PREV button: the same, backwards, wrapping to the last grave.
// 0x00403320
void CPhotoPage::OnPrev()
{
    CWaitCursor wait;
    SaveDescription();
    if (--m_index < 0) {
        m_index = 0;
        if (m_photos.GetSize() - 1 >= 0) {
            m_index = m_photos.GetSize() - 1;
        }
    }
    ShowPhoto();
}

// "Close" button: closes the whole kit.
// 0x004033c0
void CPhotoPage::OnCmdClose()
{
    m_pSheet->OnClose();
}
