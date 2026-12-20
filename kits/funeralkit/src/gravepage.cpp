// ---- Overview (plain English) ----
// The grave tab. Data sources, all files in the game's main directory:
//   "The Register"            birth register (Owner's Kit): WORD count + CCreatureRegister records, each ten strings;
//                             string 0 = moniker (8 lowercase hex digits), 1 = name, 4 = birth time "HH:MM Mon DD YYYY";
//   "<moniker>.Photo Album"   the creature's photos (Owner's Kit): WORD count + CPhotoItems;
//   "48574f32.Photo Album"    a fixed stand-in album used when the creature has none (not in every install).
// Life cycle: Setup (when the death is reported) -> OnInitDialog (the first time the tab is opened: picture,
// epitaph box, buttons, photos) -> OnMakeGrave (the player finishes the stone) -> SaveGrave (when the kit closes).
//
// SCAFFOLD (tick 16 prep, queue 16 halves A and B): every hooked member is the placeholder body; the reference bodies are refs/gravepage/ref.cpp.
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") grave page CGravePage (reconstruction; tick 16, queue 16 = halves A and B). Class
// declaration: src/gravepage.h. NEW class, written from FuneralKit.exe's own bytes (Injector's CObjectInjectorDlg and this project's
// CCoverPage / CUnMarkedPage are the patterns only). IMPLEMENT_DYNCREATE(CGravePage, CPropertyPage) and its message map written out
// (MFC 4.0, _AFXDLL).
// Compiler-generated or inline MFC code, not reconstructed as source: 0x00408d10 _GetBaseClass and 0x00408d50 _GetBaseMessageMap (the
// static functions below), 0x00408d20 / 0x00408d30 the AFX_CLASSINIT initializer (static object 0x00411800), 0x004092e0 the scalar
// deleting destructor, the EH funclets 0x00408d05 (CreateObject: CObject::operator delete 0x00401670), 0x00409087 .. 0x004092cf
// (constructor: the members' destructors and ~CPropertyPage), 0x004093d8 .. 0x004094c2 (destructor: the same), 0x00409a4c .. 0x00409b11
// (Setup: ~CArchive, ~CFile, ~CRegistryHandler, the Format temporary, the eh vector destructor of the ten record strings, ~CString),
// at 0x00409dc0 .. 0x00409dff (LoadRegister: the new CCreatureRegister block, ~CArchive, ~CRegistryHandler, the inline CFileException's
// partial states, ~CFile), 0x00409f12 / 0x00409f24 (FormatDates: the temporary, the local), 0x00409fe0 (AddToAlbum: the by-value
// argument), 0x0040a210 .. 0x0040a237 (LoadPhotos: the new CPhotoItem block, the two archives, the file), 0x0040a41f / 0x0040a4b5 /
// at 0x0040a66b (~CWaitCursor, the out-of-line copy 0x004036e0 in the CPhotoPage file), 0x0040a622 / 0x0040a659 (OnMakeGrave: the archive,
// the file); the inline CButton constructor copy 0x0040a690 (m_graveButton's base; funclet 0x0040a6e5). Inline MFC used by the bodies:
// the member controls' constructors (CWnd() + their vtables; CBitmapButton = CButton + four CBitmaps (CGdiObject copies 0x004033d0 /
// at 0x00403510 in the CPhotoPage file)), the CFileException constructor (CException() MFC40 336 + its vtable 0x0040e030, m_cause 0,
// m_lOsError -1, m_strFileName = NULL), CString::GetLength (the CStringData header), strcat / strcmp / strcpy (rep scasb / movs, the
// compare loop), the CArchive >> of a WORD (afx.inl, on the buffer), CObArray Add / RemoveAll / operator[], CWnd::GetClientRect /
// Invalidate / SetFont / SendMessage (USER32 on m_hWnd), CWnd::OnCreate / OnDestroy / OnPaint = Default(), CWaitCursor (AfxGetApp() =
// AfxGetModuleState()->m_pCurrentWinApp, BeginWaitCursor / EndWaitCursor).
#include <windows.h>
#include <string.h>
#include "gravepage.h"
#include "funeralsheet.h"
#include "photoitem.h"
#include "creatureregister.h"
#include "registryhandler.h"

// RE_CLASS(CGravePage)
// RE_HOOK(CreateObject, 0x00408ca0)
// RE_HOOK(GetRuntimeClass, 0x00408d40)
// RE_HOOK(GetMessageMap, 0x00408d60)
// RE_HOOK(CGravePage, 0x00408d70)
// RE_HOOK(~CGravePage, 0x00409300)
// RE_HOOK(DoDataExchange, 0x004094d0)
// RE_HOOK(OnCreate, 0x00409560)
// RE_HOOK(OnDestroy, 0x004095b0)
// RE_HOOK(OnSetFont, 0x00409650)
// RE_HOOK(OnInitDialog, 0x00409660)
// RE_HOOK(OnPaint, 0x004097f0)
// RE_HOOK(OnPaletteChanged, 0x00409800)
// RE_HOOK(OnQueryNewPalette, 0x00409810)
// RE_HOOK(Setup, 0x00409820)
// RE_HOOK(LoadRegister, 0x00409b20)
// RE_HOOK(FormatDates, 0x00409e10)
// RE_HOOK(LoadSettings, 0x00409f30)
// RE_HOOK(SaveSettings, 0x00409f50)
// RE_HOOK(InitPage, 0x00409f70)
// RE_HOOK(AddToAlbum, 0x00409f80)
// RE_HOOK(LoadPhotos, 0x0040a000)
// RE_HOOK(ShowPhoto, 0x0040a240)
// RE_HOOK(AddPhoto, 0x0040a280)
// RE_HOOK(DrawPhoto, 0x0040a2b0)
// RE_HOOK(SaveGrave, 0x0040a330)
// RE_HOOK(OnKillActive, 0x0040a380)
// RE_HOOK(OnSetActive, 0x0040a390)
// RE_HOOK(OnNext, 0x0040a3a0)
// RE_HOOK(OnPrev, 0x0040a430)
// RE_HOOK(OnMakeGrave, 0x0040a4c0)
// RE_HOOK(OnCmdClose, 0x0040a680)

// MFC run-time type information: CGravePage derives from CPropertyPage.
static CRuntimeClass* __stdcall CGravePage_GetBaseClass()  // 0x00408d10
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CGravePage::classCGravePage = {
    "CGravePage", sizeof(CGravePage), 0xFFFF, &CGravePage::CreateObject, &CGravePage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGravePage(RUNTIME_CLASS(CGravePage));  // 0x00411800

// Messages and button clicks handled by the grave tab.
static const AFX_MSGMAP* __stdcall CGravePage_GetBaseMessageMap()  // 0x00408d50
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x0040ef98: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE, ON_COMMAND(0x42d / 0x430 / 0x42e /
// 0x456) (NEXT, PREV, "Grabstein anfertigen", "Close")
static const AFX_MSGMAP_ENTRY CGravePage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CGravePage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGravePage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGravePage::OnPaint},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CGravePage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CGravePage::OnQueryNewPalette},
    {WM_COMMAND, CN_COMMAND, 0x42d, 0x42d, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGravePage::OnNext},
    {WM_COMMAND, CN_COMMAND, 0x430, 0x430, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGravePage::OnPrev},
    {WM_COMMAND, CN_COMMAND, 0x42e, 0x42e, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGravePage::OnMakeGrave},
    {WM_COMMAND, CN_COMMAND, 0x456, 0x456, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGravePage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CGravePage::messageMap = {&CGravePage_GetBaseMessageMap, CGravePage_messageEntries};

// MFC factory function: makes a blank grave page (unused by the kit, which calls new itself).
// 0x00408ca0
CObject* __stdcall CGravePage::CreateObject()
{
    return new CGravePage;
}

// Returns the run-time class record ("CGravePage").
// 0x00408d40
CRuntimeClass* CGravePage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGravePage::classCGravePage;
}

// Returns this class's message map.
// 0x00408d60
const AFX_MSGMAP* CGravePage::GetMessageMap() const
{
    return &CGravePage::messageMap;
}

// Constructor: uses dialog template 0x89 and clears the pointers and texts.
// 0x00408d70
CGravePage::CGravePage() : CPropertyPage(CGravePage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
    m_pPhoto = NULL;
    m_index = 0;
    m_hasGrave = FALSE;
    m_dates = "";
    m_epitaph = "";
}

// Destructor: nothing to do by hand.
// 0x00409300
CGravePage::~CGravePage()
{
    // Empty by design: the vtable store (0x0040f088), the 16 member destructors
    // (m_unknown3a4 .. m_photos, reverse declaration order) and ~CPropertyPage
    // are all compiler-generated from the class declaration.
}

// Connects the dialog's controls to the member variables: the three frames, and the dates / epitaph texts
// (with maximum lengths of 128 and 256 characters).
// 0x004094d0
void CGravePage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x42b, m_epitaphFrame);
    DDX_Control(pDX, 0x42f, m_pictureFrame);
    DDX_Control(pDX, 0x429, m_datesFrame);
    DDX_Text(pDX, 0x429, m_dates);
    DDV_MaxChars(pDX, m_dates, 0x80);
    DDX_Text(pDX, 0x42b, m_epitaph);
    DDV_MaxChars(pDX, m_epitaph, 0x100);
}

// WM_CREATE: refuses to be created without an owning sheet, then sets the kit's font.
// 0x00409560
int CGravePage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (Default() == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    return 0;
}

// WM_DESTROY: clears the texts, destroys the epitaph box, frees the register record and all the photos.
// 0x004095b0
void CGravePage::OnDestroy()
{
    SaveSettings();
    m_name.Empty();        // +0x128
    m_dates.Empty();       // +0x35c
    m_epitaph.Empty();     // +0x360
    m_albumPath.Empty();   // +0x12c
    m_edit.DestroyWindow(); // +0x13c, CWnd-derived: virtual call, vtable +0x5c

    if (m_pRegister != NULL) {   // +0x134, CObject-derived: scalar deleting dtor (vtable +4, arg 1)
        delete m_pRegister;
    }

    int i = 0;
    if (0 < m_photos.GetSize()) {   // CObArray at +0x90: data +0x94, size +0x98
        do {
            CObject* pItem = m_photos.GetAt(i);
            if (pItem != NULL) {
                delete pItem;
            }
            i++;
        } while (i < m_photos.GetSize());
    }

    m_photos.SetSize(0, -1);
    Default();
}

// Font hook: always uses the kit's font, whatever is passed in.
// 0x00409650
void CGravePage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// Runs the first time the tab is shown. Creates the gravestone picture ("grave.bmp", or "Unknown.bmp" for a
// creature without photos), then the epitaph box, the three picture buttons and the photos.
// 0x00409660
BOOL CGravePage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    InitPage();
    LoadSettings();

    RECT rect;
    m_pictureFrame.GetClientRect(&rect);
    m_picture.Create(&m_pictureFrame, rect, m_hasPhotos ? "grave.bmp" : "Unknown.bmp", 0x474, 1, NULL);

    // REVIEW-QUIRK R-FUN-07: dead code. m_pPhoto is only ever set by ShowPhoto, which runs at the end of this
    // function, and a page's OnInitDialog runs once; so m_pPhoto is always NULL here. (It looks meant for
    // re-showing a page whose gravestone was already made: no epitaph box, no buttons.)
    if (m_pPhoto != NULL) {
        if (m_hasPhotos) {
            DrawPhoto();
        }
        GetDlgItem(0x42d)->DestroyWindow();
        GetDlgItem(0x430)->DestroyWindow();
        GetDlgItem(0x42e)->DestroyWindow();
        m_nextButton.DestroyWindow();
        m_prevButton.DestroyWindow();
        m_graveButton.DestroyWindow();
        return TRUE;
    }

    RECT editRect;
    m_epitaphFrame.GetClientRect(&editRect);
    // 0x50001005 = WS_CHILD | WS_VISIBLE | ES_WANTRETURN | ES_MULTILINE | ES_CENTER: a centred multi-line box
    // laid over the epitaph static. No length limit is set on it.
    m_edit.Create(0x50001005, editRect, &m_epitaphFrame, 0x8004);

    WPARAM wParam;
    if (m_pFont == NULL) {
        wParam = 0;
    } else {
        wParam = (WPARAM)m_pFont->m_hObject;
    }
    ::SendMessage(m_edit.m_hWnd, WM_SETFONT, wParam, 1);

    LoadPhotos();
    m_nextButton.AutoLoad(0x42d, this);
    m_prevButton.AutoLoad(0x430, this);
    m_graveButton.AutoLoad(0x42e, this);
    ShowPhoto();
    return TRUE;
}

// WM_PAINT: default painting (the picture control paints itself).
// 0x004097f0
void CGravePage::OnPaint()
{
    Default();
}

// Another window changed the palette: re-apply the picture's palette.
// 0x00409800
void CGravePage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this) {
        OnQueryNewPalette();
    }
}

// The tab is about to get the focus: realise the picture's 256-colour palette.
// 0x00409810
BOOL CGravePage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called when the death is reported: looks the creature up in the birth register. If it is not there, returns
// FALSE (the sheet then shows an "unmarked grave"). Otherwise stores its name, its photo-album path, whether that
// album holds photos, the dates text and the tab title.
// 0x00409820
BOOL CGravePage::Setup(CPropSheet* sheet, LPCSTR moniker, CFont* font)
{
    CString now;
    CString record[10];
    m_pSheet = (CFuneralSheet*)sheet;
    // REVIEW-QUIRK R-FUN-08: the "date of death" is the moment the kit is told, not the moment the creature died.
    // Deaths the game queued while the kit was closed (it delivers them when the kit next connects) therefore
    // get a later date. See also FormatDates, which drops the birth year.
    now = CTime::GetCurrentTime().Format("%H:%M %b %d %Y");
    m_pRegister = NULL;
    LoadRegister(&m_pRegister, moniker);
    if (m_pRegister == NULL)
        return FALSE;
    // only the first five register strings are used: [0] moniker, [1] name, [4] birth time
    for (int i = 0; i < 5; i++)
        record[i] = m_pRegister->m_strings[i];
    m_name = record[1];

    CRegistryHandler registry;
    registry.Open("Gameware Development", "Creatures 1", "1.0");
    char directory[MAX_PATH];
    registry.GetString(FALSE, "Main Directory", directory, sizeof(directory), "");
    m_albumPath = directory;
    m_albumPath += record[0];
    m_albumPath += ".Photo Album";

    CFile file;
    if (file.Open(m_albumPath, CFile::modeRead)) {
        CArchive ar(&file, CArchive::load);
        WORD count;
        // the album's WORD count of photos; 0 means none
        ar >> count;
        ar.Close();
        file.Close();
        if (count == 0)
            m_hasPhotos = FALSE;
        else
            m_hasPhotos = TRUE;
    } else {
        m_hasPhotos = FALSE;
    }
    FormatDates(record[4], now);

    // the tab shows the creature's name (points into m_name, which lives as long as the page)
    m_psp.pszTitle = m_name;
    m_psp.dwFlags |= PSP_USETITLE;
    m_pFont = font;
    m_hasGrave = FALSE;
    m_psp.hIcon = NULL;
    m_psp.dwFlags |= PSP_USEHICON;
    return TRUE;
}

// Reads "<Main Directory>The Register" record by record until the one whose moniker matches. *ppRegister gets
// the record (owned by the caller) or NULL if not found. FALSE only when the file cannot be read.
// 0x00409b20
BOOL CGravePage::LoadRegister(CCreatureRegister** ppRegister, LPCSTR moniker)
{
    CFile file;
    // Inline MFC 4.0 constructor: m_cause = 0, m_lOsError = -1, m_strFileName = NULL.
    // Never passed to Open (pError is NULL below); it exists only for the SEH unwind states.
    CFileException e;
    CRegistryHandler registry;
    registry.Open("Gameware Development", "Creatures 1", "1.0");

    char path[264];   // local_1a4[264]; GetString is given 0x104
    registry.GetString(FALSE, "Main Directory", path, 0x104, "");
    // No separator is inserted: assumes "Main Directory" ends with a backslash.
    strcat(path, "The Register");

    if (!file.Open(path, CFile::modeRead, NULL))
        return FALSE;

    // the shipped register is an empty file
    if (file.GetLength() < 1) {
        *ppRegister = NULL;
        file.Close();
        return FALSE;
    }

    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    BOOL found = FALSE;

    // operator new(0x30), constructor only when non-NULL (non-throwing MFC 4.0 new)
    *ppRegister = new CCreatureRegister;
    if (*ppRegister == NULL)
        return FALSE;   // only ~CArchive, ~CRegistryHandler, ~CFileException, ~CFile run

    WORD count;
    ar >> count;

    for (int i = 0; i < count; i++) {
        (*ppRegister)->Serialize(ar);                            // vtable +0x08
        if (strcmp((*ppRegister)->m_strings[0], moniker) == 0) { // +0x08
            found = TRUE;
            break;
        }
    }

    if (!found) {
        delete *ppRegister;                                      // vtable +0x04, arg 1
        *ppRegister = NULL;
    }

    ar.Close();
    file.Close();
    return TRUE;
}

// Builds the dates line: the birth time with its last four characters (the year) blanked and trailing spaces
// trimmed, then " to " and the death time. E.g. "10:15 Jan 05" + " to " + "14:30 Jan 12 1997".
// 0x00409e10
BOOL CGravePage::FormatDates(LPCSTR birth, LPCSTR death)
{
    CString text;
    text = CString(birth);

    int length = text.GetLength();
    // REVIEW-BUG R-FUN-06: no check that the text has at least four characters. A shorter (for example
    // empty) birth string makes SetAt write spaces at negative positions, in front of the string's
    // characters: into CString's hidden header or the shared empty-string data. MFC's release build does
    // not check the index. The register normally holds a full "HH:MM Mon DD YYYY" time, so this needs a
    // damaged or hand-made register.
    // REVIEW-QUIRK R-FUN-08 (cont.): dropping the birth year while keeping the death year is odd; a creature
    // living past New Year shows no birth year at all.
    for (int i = length - 1; i > length - 5; i--)
        text.SetAt(i, ' ');

    text.TrimRight();

    // Inlined self-copy over {text, death}: source and destination are the
    // same pointers, so it is a no-op (compiler artifact, kept for fidelity).
    const char* src[2];
    char* dst[2];
    src[0] = (LPCSTR)text;
    src[1] = death;
    dst[0] = (char*)(LPCSTR)text;
    dst[1] = (char*)death;
    for (int n = 0; n < 2; n++)
    {
        unsigned int len = 0;
        while (src[n][len] != '\0')
            len++;
        len++;

        const char* s = src[n];
        char* d = dst[n];
        for (unsigned int k = len >> 2; k != 0; k--)
        {
            *(DWORD*)d = *(const DWORD*)s;
            s += 4;
            d += 4;
        }
        for (unsigned int k = len & 3; k != 0; k--)
            *d++ = *s++;
    }

    m_dates = (LPCSTR)text;
    m_dates += " to ";
    m_dates += death;
    return TRUE;
}

// Placeholder for loading per-page settings: only checks that the sheet's registry object exists.
// 0x00409f30
BOOL CGravePage::LoadSettings()
{
    // REVIEW-QUIRK R-FUN-28: the address of a member is never NULL, so this is always TRUE (the same test is in
    // SaveSettings and in CPhotoPage::LoadSettings / SaveSettings).
    return &m_pSheet->m_registry != NULL;
}

// Placeholder for saving per-page settings (same always-true test).
// 0x00409f50
BOOL CGravePage::SaveSettings()
{
    return &m_pSheet->m_registry != NULL;
}

// Placeholder initialisation hook: does nothing.
// 0x00409f70
BOOL CGravePage::InitPage()
{
    return TRUE;
}

// Adds this creature to the sheet's album index: its name, and whether it had its own photos.
// 0x00409f80
void CGravePage::AddToAlbum(BOOL hasPhotos)
{
    m_pSheet->AddToAlbum(hasPhotos, m_name);
}

// Loads the photos shown on the gravestone: from the creature's own album, or, when that is missing or empty,
// from the stand-in album "48574f32.Photo Album" (then m_hasPhotos is FALSE and nothing is drawn, though the
// stand-in's first photo still becomes m_pPhoto).
// 0x0040a000
BOOL CGravePage::LoadPhotos()
{
    CFile file;
    WORD count;

    if (!file.Open(m_albumPath, CFile::modeRead)) {
        // REVIEW-BUG R-FUN-05: the result of this Open (and of the two Opens below) is not checked. If the
        // stand-in album is missing (it is not in every installation), the CArchive below reads from a file that
        // is not open; MFC throws a file exception, which aborts this page's OnInitDialog (MFC reports it in an
        // error box). The page is left half set up with no photo (m_pPhoto NULL); if the gravestone is still made
        // (the dialog's button is there, only its pictures were not loaded), closing the kit ends in the KQUIRK-3
        // crash in SaveGrave.
        file.Open("48574f32.Photo Album", CFile::modeRead);
        m_hasPhotos = FALSE;
    } else {
        // The next lines are an inlined "header >> count" (CArchive's WORD extraction): refill the buffer if fewer
        // than 2 bytes are left, then read the WORD and advance.
        CArchive header(&file, CArchive::load);
        if (header.m_lpBufMax < header.m_lpBufCur + sizeof(WORD))
            header.FillBuffer((BYTE*)header.m_lpBufCur + sizeof(WORD) - (BYTE*)header.m_lpBufMax);
        count = *(WORD*)header.m_lpBufCur;
        header.m_lpBufCur += sizeof(WORD);
        header.Close();
        file.Close();
        if (count == 0) {
            file.Open("48574f32.Photo Album", CFile::modeRead);
            m_hasPhotos = FALSE;
        } else {
            file.Open(m_albumPath, CFile::modeRead);
            m_hasPhotos = TRUE;
        }
    }

    CArchive ar(&file, CArchive::load);
    if (ar.m_lpBufMax < ar.m_lpBufCur + sizeof(WORD))
        ar.FillBuffer((BYTE*)ar.m_lpBufCur + sizeof(WORD) - (BYTE*)ar.m_lpBufMax);
    count = *(WORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += sizeof(WORD);

    int i = 0;
    if (count != 0) {
        do {
            CPhotoItem* item = new CPhotoItem;
            if (item == NULL)
                return FALSE;
            i++;
            item->Serialize(ar);
            AddPhoto(item);
        } while (i < (int)count);
    }
    ar.Close();
    file.Close();
    return TRUE;
}

// Makes photo m_index the current one and draws it, if the index is valid and the creature has its own photos.
// 0x0040a240
void CGravePage::ShowPhoto()
{
    if (m_photos.GetSize() - 1 < m_index ||
        (m_pPhoto = (CPhotoItem*)m_photos[m_index], m_pPhoto == NULL) ||
        m_hasPhotos == 0) {
        return;
    }
    DrawPhoto();
    return;
}

// Adds one loaded photo to the list (ignores NULL).
// 0x0040a280
BOOL CGravePage::AddPhoto(CPhotoItem* item)
{
    if (item == NULL) {
        return FALSE;
    }
    m_photos.Add(item);
    return TRUE;
}

// Draws the current photo onto the gravestone picture at (59, 28) and repaints the photo area (59,28)-(179,168).
// 0x0040a2b0
void CGravePage::DrawPhoto()
{
    POINT pos = { 0x3b, 0x1c };
    RECT rect = { 0x3b, 0x1c, 0xb3, 0xa8 };

    if (m_pPhoto != NULL) {
        m_pPhoto->Draw(m_picture.m_pDIB, &pos, FALSE);
    }
    m_picture.Draw(&rect, 0, 0);
    Invalidate(FALSE);
}

// Writes this grave to "The Graveyard" when the kit closes: nothing if the gravestone was not made; otherwise
// adds the creature to the album index and writes the gravestone's photo item (with its name, epitaph and dates).
// 0x0040a330
BOOL CGravePage::SaveGrave(CArchive& ar)
{
    if (!m_hasGrave) {
        return FALSE;
    }
    AddToAlbum(m_hasPhotos ? TRUE : FALSE);
    // KQUIRK-3 (ORIGINAL BUG, kept; xpvalidate/NOTES-kits-step2.md): m_pPhoto is not NULL-tested (0x0040a352 .. 0x0040a35f);
    // a grave without a photo crashes here when the Graveyard is saved (seen on real XP, session k5: AV at 0x0040a35d)
    // In plain words: if this creature had no photo at all (m_pPhoto is NULL, for example because its album and
    // the stand-in album were empty or missing), making the gravestone still sets m_hasGrave, and this line then
    // crashes the kit as it closes.
    m_pPhoto->Serialize(ar);
    return TRUE;
}

// Leaving the tab: default handling.
// 0x0040a380
BOOL CGravePage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// Entering the tab: default handling.
// 0x0040a390
BOOL CGravePage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// NEXT button: shows the next photo, wrapping round to the first.
// 0x0040a3a0
void CGravePage::OnNext()
{
    CWaitCursor wait;
    if (++m_index > m_photos.GetSize() - 1) {
        m_index = 0;
    }
    ShowPhoto();
}

// PREV button: shows the previous photo, wrapping round to the last.
// 0x0040a430
void CGravePage::OnPrev()
{
    CWaitCursor wait;
    if (--m_index < 0) {
        m_index = 0;
        if (m_photos.GetSize() - 1 >= 0) {
            m_index = m_photos.GetSize() - 1;
        }
    }
    ShowPhoto();
}

// "Make the gravestone" button: takes the typed epitaph, removes the edit box and the buttons, writes name,
// epitaph and dates into the current photo item, shows the final texts and marks the grave as made.
// 0x0040a4c0
void CGravePage::OnMakeGrave()
{
    CWaitCursor wait;

    m_edit.GetWindowText(m_epitaph);
    m_edit.DestroyWindow();
    m_graveButton.DestroyWindow();
    m_prevButton.DestroyWindow();
    m_nextButton.DestroyWindow();

    if (m_pPhoto != NULL) {
        m_pPhoto->m_name = (LPCSTR)m_name;
        m_pPhoto->m_description = (LPCSTR)m_epitaph;
        m_pPhoto->m_date = m_dates;
    }

    UpdateData(FALSE);
    // Set even when there is no photo (m_pPhoto NULL): that is what leads to the KQUIRK-3 crash in SaveGrave.
    m_hasGrave = TRUE;

    CFile file;
    // Re-reads the album's photo count to refresh m_hasPhotos (same test as in Setup).
    if (file.Open(m_albumPath, CFile::modeRead)) {
        CArchive ar(&file, CArchive::load);
        WORD count;
        ar >> count;
        ar.Close();
        file.Close();
        m_hasPhotos = FALSE;
        if (count != 0) {
            m_hasPhotos = TRUE;
        }
    } else {
        m_hasPhotos = FALSE;
    }
}

// "Close" button: closes the whole kit (the sheet's WM_CLOSE handling, which asks the game to close it).
// 0x0040a680
void CGravePage::OnCmdClose()
{
    m_pSheet->OnClose();
}
