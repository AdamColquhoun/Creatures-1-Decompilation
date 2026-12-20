// ---- Overview (plain English) ----
// The graveyard window's logic. When the game reports a death (OnEventData, with the creature's moniker) a grave
// page is added (AddGravePage). The window also owns two data files in the game's main directory:
//   "Album"          a DWORD count, then count DWORD marks (1 = the creature had photos), then count names;
//   "The Graveyard"  a WORD count, then count archived CPhotoItems (each: date, picture, name, epitaph).
// Both are loaded at start-up and written back in OnDestroy. The window never sends CAOS to the game itself apart
// from the quit macro in CPropSheet::OnClose; everything it shows comes from these files, the birth register
// ("The Register", written by the Owner's Kit) and each creature's "<moniker>.Photo Album".
//
// SCAFFOLD (tick 15 prep, queue 15 halves A and B): every hooked member is the placeholder body; the reference bodies are refs/funeralsheet/ref.cpp.
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") main window CFuneralSheet (reconstruction; tick 15, queue 15 = halves A and B). Class
// declaration: src/funeralsheet.h. NEW class, written from FuneralKit.exe's own bytes (Injector's CInjectorSheet / Score Kit's CScoreSheet
// are the patterns only). IMPLEMENT_DYNAMIC(CFuneralSheet, CPropSheet) and its message map written out (MFC 4.0, _AFXDLL).
// Compiler-generated or inline MFC code, not reconstructed as source: 0x00407100 _GetBaseClass and 0x00407140 _GetBaseMessageMap (the
// static functions below), 0x00407110 / 0x00407120 the AFX_CLASSINIT initializer (static object 0x004117f4), 0x00407160 the scalar
// deleting destructor, the EH funclets 0x00407252 .. 0x004072be (constructor: ~CStringArray, ~CUIntArray x2, ~CObArray x3, ~CPhotoPage,
// ~CPropSheet), 0x00407357 .. 0x004073c3 (destructor: the same), 0x00407661 (StartLink's CString), 0x00407886 / 0x0040788e / 0x00407896 /
// 0x004078ab (LoadAlbum: the name, ~CArchive, ~CRegistryHandler, ~CFile), 0x0040793a (AddToAlbum: ~CString of the by-value name),
// 0x00407be9 .. 0x00407c31 (SaveAlbum: GetAt's copy, the name, the archive, the registry, the inline CFileException's partial states,
// the file), 0x00407d05 (AddPhotoPage's title), 0x00407f68 .. 0x00407fa7 (LoadGraveyard: the new CPhotoItem block, the archive, the
// registry, the exception, the file), 0x004082a5 .. 0x004082dd (SaveGraveyard: the same without the new), 0x0040855a / 0x0040859d
// (AddGravePage: the two new blocks). Inline MFC used by the bodies: the CFileException constructor (CException() MFC40 336 + its vtable
// 0x0040e030, m_cause 0, m_lOsError -1, m_strFileName = NULL), strcat (the rep scasb / movs sequence), the CArchive >> / << of
// WORD / LONG / DWORD (afx.inl, on the buffer), CStringArray::GetAt (by value: the out-of-line copy 0x00403060 in the CPhotoPage file),
// CObArray / CUIntArray / CStringArray Add / RemoveAll, CPropertySheet::GetPage (m_pages.m_pData +0x6c), CFile::SeekToBegin (the virtual
// Seek +0x30), CWnd::OnSize = Default(), CWnd::SetTimer / KillTimer / IsIconic (USER32 on m_hWnd), AfxGetApp() =
// AfxGetModuleState()->m_pCurrentWinApp.
#include <windows.h>
#include <string.h>
#include "funeralsheet.h"
#include "funeralkitapp.h"
#include "gravepage.h"
#include "unmarkedpage.h"
#include "photoitem.h"
#include "registryhandler.h"

// RE_CLASS(CFuneralSheet)
// RE_HOOK(GetRuntimeClass, 0x00407130)
// RE_HOOK(GetMessageMap, 0x00407150)
// RE_HOOK(CFuneralSheet, 0x00407180)
// RE_HOOK(~CFuneralSheet, 0x004072d0)
// RE_HOOK(InitSheet, 0x004073d0)
// RE_HOOK(CreateFuneralSheet, 0x00407420)
// RE_HOOK(OnCreate, 0x00407450)
// RE_HOOK(OnDestroy, 0x00407490)
// RE_HOOK(OnInitDialog, 0x00407550)
// RE_HOOK(OnTimer, 0x004075b0)
// RE_HOOK(StartLink, 0x004075e0)
// RE_HOOK(LoadAlbum, 0x00407670)
// RE_HOOK(AddToAlbum, 0x004078c0)
// RE_HOOK(SaveAlbum, 0x00407950)
// RE_HOOK(AddPhotoPage, 0x00407c50)
// RE_HOOK(LoadGraveyard, 0x00407d10)
// RE_HOOK(SaveGraveyard, 0x00407fb0)
// RE_HOOK(ShowTitle, 0x004082f0)
// RE_HOOK(OnNewSubject, 0x00408300)
// RE_HOOK(OnPauseChange, 0x00408310)
// RE_HOOK(OnEvent2, 0x00408330)
// RE_HOOK(OnResume, 0x004083c0)
// RE_HOOK(OnPause, 0x004083d0)
// RE_HOOK(OnEventData, 0x004083e0)
// RE_HOOK(AddGravePage, 0x00408430)
// RE_HOOK(OnSize, 0x004085b0)

// MFC run-time type information: CFuneralSheet derives from CPropSheet.
static CRuntimeClass* __stdcall CFuneralSheet_GetBaseClass()  // 0x00407100
{
    return RUNTIME_CLASS(CPropSheet);  // 0x004111f8
}

const CRuntimeClass CFuneralSheet::classCFuneralSheet = {
    "CFuneralSheet", sizeof(CFuneralSheet), 0xFFFF, NULL, &CFuneralSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CFuneralSheet(RUNTIME_CLASS(CFuneralSheet));  // 0x004117f4

// The window messages this class handles itself: create, destroy, timer and size.
static const AFX_MSGMAP* __stdcall CFuneralSheet_GetBaseMessageMap()  // 0x00407140
{
    return &CPropSheet::messageMap;  // 0x0040e5a8
}

// 0x0040ecd0: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_SIZE
static const AFX_MSGMAP_ENTRY CFuneralSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CFuneralSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CFuneralSheet::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CFuneralSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&CFuneralSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CFuneralSheet::messageMap = {&CFuneralSheet_GetBaseMessageMap, CFuneralSheet_messageEntries};

// Returns the run-time class record ("CFuneralSheet").
// 0x00407130
CRuntimeClass* CFuneralSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CFuneralSheet::classCFuneralSheet;
}

// Returns this class's message map.
// 0x00407150
const AFX_MSGMAP* CFuneralSheet::GetMessageMap() const
{
    return &CFuneralSheet::messageMap;
}

// Constructor: builds the base sheet (caption, font) and initialises the graveyard lists.
// 0x00407180
CFuneralSheet::CFuneralSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropSheet(caption, font, pParentWnd, iSelectPage)
{
    InitSheet(font);
}

// Destructor: nothing to do by hand; the members clean up after themselves.
// 0x004072d0
CFuneralSheet::~CFuneralSheet()
{
}

// Shared set-up: clears the "graves added" flag, makes the three small arrays grow one entry at a time and
// runs CPropSheet::Init (working directory, icon, defaults).
// 0x004073d0
void CFuneralSheet::InitSheet(CFont* font)
{
    m_gravesAdded = FALSE;
    m_albumMarks.SetSize(0, 1);
    m_unmarkedIndices.SetSize(0, 1);
    m_albumNames.SetSize(0, 1);
    CPropSheet::Init(font);
}

// Creates the window with the cover picture "Funeral.bmp", then adds the photo-album tab if there are old graves.
// 0x00407420
BOOL CFuneralSheet::CreateFuneralSheet()
{
    BOOL result = CPropSheet::CreateSheet("Funeral.bmp");
    if (!result)
        return FALSE;
    if (!AddPhotoPage())
        result = FALSE;
    return result;
}

// WM_CREATE: after the base set-up, opens the kit's own settings key
// HKEY_CURRENT_USER\SOFTWARE\Gameware Development\Creatures 1\Funeral Kit\1.0 (window position etc.); -1 aborts.
// 0x00407450
int CFuneralSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropSheet::OnCreate(lpCreateStruct) == -1)
        return -1;
    return m_registry.OpenUser("Gameware Development", "Creatures 1\\Funeral Kit", "1.0") ? 0 : -1;
}

// WM_DESTROY: saves the graveyard and the album, then destroys and frees the dynamically created pages.
// 0x00407490
void CFuneralSheet::OnDestroy()
{
    // Order matters: SaveGraveyard calls each grave page's SaveGrave, which appends to the album lists, so the
    // album must be saved after it; and the pages (owning the photos) must still exist while saving.
    SaveGraveyard();
    SaveAlbum();
    for (int i = 0; i < m_unmarkedPages.GetSize(); i++) {
        CPropertyPage* page = (CPropertyPage*)m_unmarkedPages[i];
        page->DestroyWindow();
        if (page != NULL)
            delete page;
    }
    for (int i = 0; i < m_gravePages.GetSize(); i++) {
        CPropertyPage* page = (CPropertyPage*)m_gravePages[i];
        page->DestroyWindow();
        if (page != NULL)
            delete page;
    }
    if (m_gravePages.GetSize() != 0)
        m_gravePages.RemoveAll();
    if (m_unmarkedPages.GetSize() != 0)
        m_unmarkedPages.RemoveAll();
    // Only forgets the pointers: SaveGraveyard normally deleted the items already (see R-FUN-27 for when not).
    m_graveItems.RemoveAll();
    CPropSheet::OnDestroy();
}

// Dialog start-up: the Funeral Kit does not ask the game which creature is selected (SkipSubjectQuery), clears
// the pause flags, loads the album index, and starts a one-shot timer that opens the OLE link to the game a
// moment later, once the window is visible.
// 0x00407550
BOOL CFuneralSheet::OnInitDialog()
{
    SkipSubjectQuery();
    CPropSheet::OnInitDialog();
    m_photoPageAdded = FALSE;
    m_iconPaused = FALSE;
    m_pagePaused = FALSE;
    LoadAlbum();
    // Timer id = m_unlinked (1 at this point; it is then 2 until OpenLink sets it to 0), 1 ms: fires as soon
    // as the message loop runs.
    m_unknown220 = SetTimer(m_unlinked++, 1, NULL);
    return FALSE;
}

// WM_TIMER: the one-shot start timer opens the link to the game; other timers go to the base class.
// 0x004075b0
void CFuneralSheet::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == m_unknown220) {
        KillTimer(nIDEvent);
        StartLink();
        return;
    }
    CPropSheet::OnTimer(nIDEvent);
    return;
}

// Connects to the game's "SFC.OLE" automation object and, if that worked, sets the caption to string 0x65.
// 0x004075e0
void CFuneralSheet::StartLink()
{
    if (CPropSheet::OpenLink()) {
        CString text;
        text.LoadString(0x65);
        m_name = text;
        SetWindowText((LPCSTR)m_name);
    }
}

// Reads the "Album" index file ("<Main Directory>Album") into m_albumMarks / m_albumNames.
// Layout: DWORD count, count DWORD marks, count CStrings. Returns FALSE if it is missing or empty.
// 0x00407670
BOOL CFuneralSheet::LoadAlbum()
{
    char album[] = "Album";
    CFile file;
    CRegistryHandler registry;
    char path[MAX_PATH];

    // REVIEW-BUG R-FUN-18: the result of Open is ignored. If it fails (for example the HKEY_LOCAL_MACHINE key
    // is missing: Open needs both keys), GetString does nothing at all and path[] stays uninitialised stack
    // memory; strcat then appends "Album" to garbage, which can run past the buffer. The same unchecked
    // Open + GetString + strcat pattern is used by SaveAlbum, LoadGraveyard, SaveGraveyard, CPhotoPage::LoadAlbum
    // / LoadPhotos and CGravePage::Setup / LoadRegister.
    // REVIEW-QUIRK R-FUN-20: the data files are located with "Main Directory" from HKEY_CURRENT_USER (FALSE),
    // while CPropSheet::GetMainDirectory (the working directory) reads it from HKEY_LOCAL_MACHINE (TRUE). If the
    // per-user value is missing, "" is written there and the paths become relative, which still works only
    // because the working directory was set to the machine-wide main directory.
    registry.Open("Gameware Development", "Creatures 1", "1.0");
    registry.GetString(FALSE, "Main Directory", path, sizeof(path), "");
    // No separator added: the stored main directory is expected to end with a backslash.
    strcat(path, album);

    // The game ships an empty (0-byte) "Album": nothing to load the first time.
    if (!file.Open(path, CFile::modeRead) || !file.GetLength())
        return FALSE;

    CArchive ar(&file, CArchive::load);
    DWORD count;
    ar >> count;

    CString name;
    if ((int)count > 0)
    {
        for (int i = 0; i < (int)count; i++)
        {
            DWORD mark;
            ar >> mark;
            m_albumMarks.Add(mark);
        }
        for (int i = 0; i < (int)count; i++)
        {
            ar >> name;
            m_albumNames.Add(name);
        }
    }

    ar.Close();
    file.Close();
    return TRUE;
}

// Appends one buried creature to the album lists (called by CGravePage::SaveGrave while the graveyard is saved).
// 0x004078c0
BOOL CFuneralSheet::AddToAlbum(UINT marked, CString name)
{
    m_albumMarks.Add(marked);
    m_albumNames.Add(name);
    return TRUE;
}

// Writes the album lists back to "<Main Directory>Album" (same layout as LoadAlbum reads). Nothing is written
// when the lists are empty.
// 0x00407950
BOOL CFuneralSheet::SaveAlbum()
{
    if (m_albumMarks.GetSize() == 0)
        return FALSE;

    char album[] = "Album";
    CFile file;
    CFileException e;
    CRegistryHandler registry;
    char path[MAX_PATH];

    registry.Open("Gameware Development", "Creatures 1", "1.0");
    registry.GetString(FALSE, "Main Directory", path, sizeof(path), "");
    strcat(path, album);

    // 0x1001 = CFile::modeCreate | CFile::modeWrite (create or truncate)
    if (!file.Open(path, 0x1001, &e)) {
        if (!e.ReportError(0, 0))
            AfxMessageBox("Can not create data file.", 0, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    ar << (DWORD)m_albumMarks.GetSize();

    CString name;
    int count = m_albumMarks.GetSize();
    int i;
    for (i = 0; i < count; i++)
        ar << (DWORD)m_albumMarks[i];

    for (i = 0; i < count; i++) {
        name = m_albumNames.GetAt(i);
        ar << name;
    }

    ar.Close();
    file.Close();
    return TRUE;
}

// Loads the old graves from "The Graveyard"; if there are any, sets up the photo-album tab (title: string 0x69)
// and adds it. Returns FALSE only if the page cannot be set up (the kit then does not start).
// 0x00407c50
BOOL CFuneralSheet::AddPhotoPage()
{
    if (LoadGraveyard()) {
        CString title;
        title.LoadString(0x69);
        if (!m_photoPage.Setup(this, title, m_font)) {
            m_photoPageAdded = FALSE;
            return FALSE;
        }
        AddPage(&m_photoPage);
        m_photoPageAdded = TRUE;
    }
    return TRUE;
}

// Reads "<Main Directory>The Graveyard" into m_graveItems: a WORD count, then that many archived CPhotoItems.
// FALSE when the file is missing, shorter than 3 bytes (the shipped file is empty) or holds no entries.
// 0x00407d10
BOOL CFuneralSheet::LoadGraveyard()
{
    CFile file;
    CFileException e;
    CRegistryHandler registry;
    char path[264];

    registry.Open("Gameware Development", "Creatures 1", "1.0");
    registry.GetString(FALSE, "Main Directory", path, 0x104, "");
    strcat(path, "The Graveyard");

    if (!file.Open(path, CFile::modeRead, &e) || file.GetLength() < 3)
        return FALSE;

    CArchive ar(&file, CArchive::load);

    WORD count;
    ar >> count;
    int total = count;
    if (total == 0) {
        ar.Close();
        file.Close();
        return FALSE;
    }

    for (int i = 0; i < total;) {
        CPhotoItem* item = new CPhotoItem;
        // (MFC 4.0 new returns NULL instead of throwing; the CFile destructor then closes the file)
        if (item == NULL)
            return FALSE;
        i++;
        m_graveItems.Add(item);
        item->Serialize(ar);
    }

    ar.Close();
    file.Close();
    return TRUE;
}

// Rewrites "The Graveyard": first the old entries (m_graveItems, unchanged), then one entry per grave page whose
// gravestone was made this session. The WORD count at the start is patched in at the end. Nothing is rewritten
// if no creature died this session.
// 0x00407fb0
BOOL CFuneralSheet::SaveGraveyard()
{
    // first: index of the first grave tab (tab 0 is the cover; tab 1 is the photo album when it exists).
    int first = 1;
    if (m_photoPageAdded) {
        first = 2;
    }
    // No new graves: keep the file as it is, just free the old entries.
    if (!m_gravesAdded) {
        for (int i = 0; i < m_graveItems.GetSize(); i++) {
            CObject* item = m_graveItems.GetAt(i);
            if (item != NULL) {
                delete item;
            }
        }
        return TRUE;
    }

    int count = GetPageCount();
    int saved = 0;
    // REVIEW-QUIRK R-FUN-27: this early return, and the failed file.Open below, skip deleting m_graveItems,
    // and OnDestroy only forgets the pointers (RemoveAll): those items leak. Likewise when the album tab does
    // not exist the items are never deleted. Harmless at program exit.
    if (first == count) {
        return TRUE;
    }

    CFile file;
    CFileException e;
    CRegistryHandler registry;
    char path[MAX_PATH];

    registry.Open("Gameware Development", "Creatures 1", "1.0");
    registry.GetString(FALSE, "Main Directory", path, sizeof(path), "");
    strcat(path, "The Graveyard");

    // 0x2000: an MFC open flag outside this stand-in header's list (CFile::modeNoTruncate in later MFC)
    if (!file.Open(path, CFile::modeCreate | 0x2000 | CFile::modeWrite, &e)) {
        return FALSE;
    }

    CArchive ar(&file, CArchive::store);
    // Placeholder count; the real one is written over it once the entries are counted.
    ar << (WORD)0;

    if (m_photoPageAdded) {
        for (int i = 0; i < m_graveItems.GetSize(); i++) {
            CObject* item = m_graveItems.GetAt(i);
            if (item != NULL) {
                item->Serialize(ar);
                delete item;
            }
        }
    }

    int unmarkedCount = m_unmarkedIndices.GetSize();
    for (int page = first; page < count; page++) {
        BOOL unmarked = FALSE;
        // REVIEW-BUG R-FUN-01: m_unmarkedIndices holds "tab count just after adding", i.e. the unmarked tab's
        // index + 1. Subtracting `first` finds the right tab only when first == 1 (no photo-album tab). With
        // the album tab (first == 2) the test hits the tab BEFORE the unmarked one: that real grave is
        // skipped (its gravestone and album entry are lost), and the unmarked page itself is passed to
        // CGravePage::SaveGrave. That reads a CUnMarkedPage as if it were a CGravePage: "m_hasGrave" at
        // +0x130 falls inside its m_frame CStatic (a pointer MFC normally leaves NULL), so by luck it returns
        // FALSE instead of crashing.
        for (int k = 0; k < unmarkedCount; k++) {
            if ((int)m_unmarkedIndices[k] - first == page) {
                unmarked = TRUE;
            }
        }
        if (!unmarked) {
            if (((CGravePage*)GetPage(page))->SaveGrave(ar)) {
                saved++;
            }
        }
    }

    // Flush the archive, then go back to offset 0 and write the true entry count over the placeholder WORD.
    ar.Close();
    file.Seek(0, CFile::begin);
    saved += m_graveItems.GetSize();
    WORD total = (WORD)saved;
    file.Write(&total, 2);
    file.Close();
    return TRUE;
}

// Title refresh: nothing to do (the Funeral Kit's caption does not show a creature name).
// 0x004082f0
void CFuneralSheet::ShowTitle()
{
}

// The game's "selected creature changed" event: ignored by the Funeral Kit.
// 0x00408300
void CFuneralSheet::OnNewSubject()
{
}

// Flips the sheet's own pause flag (called by the base class's pause logic too).
// 0x00408310
void CFuneralSheet::OnPauseChange()
{
    m_pagePaused = !m_pagePaused;
}

// The game's world events (data[0] is the event code). Only 9, "the game was paused or resumed", matters: it
// toggles the kit's paused state and stops or restarts the music (unless the window is minimised).
// 0x00408330
BOOL CFuneralSheet::OnEvent2(BYTE* data, VARIANT* argument)
{
    // 6 (new subject), 7 (name changed) and 8 (close) are ignored here, unlike in CPropSheet::OnEvent2.
    if (data[0] != 9) {
        return TRUE;
    }
    if (m_pagePaused) {
        if (!IsIconic()) {
            OnPauseChange();
            OnResume();
        }
        m_pagePaused = FALSE;
        return TRUE;
    }
    if (!IsIconic()) {
        OnPauseChange();
        OnPause();
    }
    m_pagePaused = TRUE;
    return TRUE;
}

// Resume: restart the background music.
// 0x004083c0
void CFuneralSheet::OnResume()
{
    ((CFuneralKitApp*)AfxGetApp())->PlayMusic();
}

// Pause: stop the background music.
// 0x004083d0
void CFuneralSheet::OnPause()
{
    ((CFuneralKitApp*)AfxGetApp())->StopMusic();
}

// The game's data event (class 1, code 4): a creature died. The argument holds its moniker, a 32-bit id; it is
// turned into lowercase hex without leading zeros ("%lx"), the same form the game's "getb monk" reply and the
// Owner's Kit's register use, and a grave page is added for it.
// 0x004083e0
void CFuneralSheet::OnEventData(VARIANT* argument)
{
    if (argument->vt == VT_I4) {
        // 8 hex digits + NUL fit easily
        char moniker[12] = "";
        wsprintf(moniker, "%lx", argument->lVal);
        AddGravePage(moniker);
    }
}

// Adds a tab for a dead creature: a grave page if the creature is in the birth register, otherwise an
// "unmarked grave" page (which is remembered so SaveGraveyard can skip it). Always FALSE for the unmarked case.
// 0x00408430
BOOL CFuneralSheet::AddGravePage(LPCSTR moniker)
{
    CGravePage* page = new CGravePage;
    if (page != NULL) {
        if (page->Setup(this, moniker, m_font)) {
            AddPage(page);
            m_gravePages.SetAtGrow(m_gravePages.GetSize(), page);
            m_gravesAdded = TRUE;
            return TRUE;
        }
        if (page != NULL) {
            delete page;
        }
        // REVIEW-BUG R-FUN-02: the next test checks `page` (already deleted just above, but still non-NULL)
        // instead of `unmarked`. It is always true, so a failed allocation of the unmarked page (NULL) would be
        // dereferenced by unmarked->Setup.
        CUnMarkedPage* unmarked = new CUnMarkedPage;
        if (page != NULL) {
            if (!unmarked->Setup(this, m_font)) {
                if (unmarked != NULL) {
                    delete unmarked;
                }
            } else {
                AddPage(unmarked);
                m_unmarkedPages.SetAtGrow(m_unmarkedPages.GetSize(), unmarked);
                // tab count after adding = this unmarked tab's index + 1 (see R-FUN-01 in SaveGraveyard)
                UINT newElement = GetPageCount();
                m_unmarkedIndices.SetAtGrow(m_unmarkedIndices.GetSize(), newElement);
            }
        }
    }
    return FALSE;
}

// WM_SIZE: minimising the window marks the sheet paused; restoring it un-pauses it. Note that neither branch
// stops or restarts the music.
// 0x004085b0
void CFuneralSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();
    // REVIEW-QUIRK R-FUN-13: IsPaused() returns CPropSheet::m_paused, which only CPropSheet::OnEvent2 sets;
    // this class replaces OnEvent2 and never sets it, so the test is always FALSE. Also m_pagePaused (set
    // here) is read by nobody but these pause handlers: "pausing" by minimising has no visible effect, the
    // music keeps playing.
    if (IsPaused())
        return;
    if (nType == SIZE_MINIMIZED && !m_iconPaused) {
        EnableAutoPause(TRUE);
        OnPauseChange();
        ShowPausedTitle();
        m_iconPaused = TRUE;
        m_pagePaused = TRUE;
    }
    // REVIEW-BUG R-FUN-12: the same m_pagePaused flag records both "the game is paused" (OnEvent2 case 9)
    // and "the window is minimised". Minimise and restore the window while the game is paused and this
    // branch clears the flag; the game's next event 9 (resume) is then taken as "pause": the music stays
    // off while the game runs and comes back on when the game is paused again.
    if (m_pagePaused == TRUE && nType != SIZE_MINIMIZED) {
        if (!IsIconic()) {
            EnableAutoPause(FALSE);
            OnPauseChange();
            ShowTitle();
            m_pagePaused = FALSE;
            m_iconPaused = FALSE;
        }
    }
}
