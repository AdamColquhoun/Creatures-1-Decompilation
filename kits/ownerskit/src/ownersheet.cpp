// ---- Overview (plain English) ----
// The Owner's Kit's main window (see ownersheet.h). Life cycle:
//   1. InitInstance creates it; OnCreate opens the kit's registry key;
//   2. OnInitDialog loads the birth register file and starts a one-shot 1 ms timer;
//   3. when that timer fires, AddPages opens the link to the game and adds the registration and
//      photo pages, then the certificate page if the selected norn is already registered;
//   4. game events (new creature selected, pause) arrive through CPropSheet and land in the
//      overrides here;
//   5. OnDestroy saves the register file and frees the records.
// The register file layout: a 16-bit record count, then each record's ten strings
// (CCreatureRegister::Serialize). Records are looked up by comparing slot 0, the moniker.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") main window COwnerSheet
// (reconstruction; bodies written from OwnersKit.exe's bytes (ticks 14-15 prep = queues 14 / 15, COwnerSheet A / B;
// archive/match/verify_ported_g14.py -> archive/logs/verify-ported-g14.log): GetRuntimeClass / GetMessageMap / OnCreate / OnTimer /
// OnResume / OnPause = Funeral Kit's CFuneralSheet (0x00407130 / 0x00407150 / 0x00407450 / 0x004075b0 / 0x004083c0 / 0x004083d0), InitSheet
// / CreateOwnerSheet / OnShutdown / ShowTitle = Breeder's Kit's CSexSheet (0x0040ae40 / 0x0040ae50 / 0x0040aef0 / 0x0040b300), OnEventData
// = this exe's CPropSheet::OnEventData text (0x00405a20), modulo relocated dwords, call targets and member offsets; the constructor,
// destructor, OnInitDialog, ReadMoniker, AddPages, AddCertificatePage, ShowPausedTitle, OnPauseChange and OnSize ADAPTED (the siblings'
// bodies changed where the bytes differ) and OnDestroy, LoadRegister, RemoveCertificatePage, SelectRecord, GetRecordName, SetRecordName,
// SaveRegister, AddRecord, FindRecord, IsSheetPaused, UpdateRecordName, OnNewSubject NEW (written from the disassembly); the scaffold is
// src/ownersheet.cpp). Class declaration: src/ownersheet.h.
// IMPLEMENT_DYNAMIC(COwnerSheet, CPropSheet) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code,
// not reconstructed as source: 0x00401000 _GetBaseClass and 0x00401040 _GetBaseMessageMap (the static functions below; the message map
// 0x0040e000's pfnGetBaseMap is 0x00401040, it returns &CPropSheet::messageMap 0x0040ea00), 0x00401010 / 0x00401020 the AFX_CLASSINIT
// initializer, 0x00401070 the scalar deleting destructor, the EH funclets of the constructor / destructor / AddPages /
// AddCertificatePage / LoadRegister / GetRecordName / SetRecordName / SaveRegister / AddRecord / ShowTitle / ShowPausedTitle /
// UpdateRecordName (archive/logs/verify-ported-g14.log, queue 14 / 15 Library lines), the library inline copies at the end of the file
// (0x00402290 .. 0x004024d0: CObject::Serialize / AssertValid / Dump, operator delete, ~CException 0x004022d0, ~CObject 0x00402320,
// ~CFileException 0x00402440, scalar deleting destructors, CWnd::DoDataExchange, BeginModalState / EndModalState; indexed, not hooked).
// 0x00401060 (CPropSheet::OnSpare) lies in this file but is CPropSheet's (locked, queue 10). The base handlers are MFC 4.0 inlines:
// CWnd::OnSize = Default(); CWnd::SetTimer / KillTimer / IsIconic = the USER32 calls on m_hWnd; AfxGetApp() =
// AfxGetModuleState()->m_pCurrentWinApp; CObArray::GetSize / operator[] / Add (= SetAtGrow(m_nSize, p)) / RemoveAll (= SetSize(0, -1));
// CFileException's constructor (CException(), vptr, m_cause 0, m_lOsError -1, m_strFileName = NULL); CArchive's operator>> / << (WORD)
// (FillBuffer / Flush when the buffer is short); strcmp is the compiler's inline loop.
// ORIGINAL BUGs (reproduced, tested as such): AddPages passes m_unknownb58 to COwnerPage::Setup, a member nothing in OwnersKit.exe writes
// (an uninitialised read; the scenarios set it with ub); GetRecordName returns the buffer of its local CString after destroying it (the
// caller reads freed memory; the test fakes keep it readable) and, without a break, the LAST matching record's name.
// ORIGINAL QUIRKs (reproduced, tested as such): OnInitDialog ignores CPropSheet::OnInitDialog's and LoadRegister's results, returns FALSE
// and uses m_unlinked as its timer id (post-incremented); ReadMoniker passes InitMacro's result (0 when it failed) on to LoadScript and
// returns the old m_moniker when the query fails; SelectRecord removes an added certificate page without clearing m_certificateAdded
// (AddCertificatePage sets it again) and does not test the records for NULL (nor do GetRecordName / SetRecordName / FindRecord);
// LoadRegister / SaveRegister return without CArchive::Close / CFile::Close on a NULL record (LoadRegister: operator new failed), an empty
// file is TRUE without an archive, SaveRegister opens an existing file without truncating it (CFile::modeWrite, then modeCreate |
// modeWrite) and reports only the second failure; SaveRegister writes the count as a WORD (sizes above 0xffff wrap); OnDestroy ignores
// SaveRegister's result; UpdateRecordName sets m_certificateAdded and ignores SetRecordName's result; OnPauseChange does nothing while the
// start timer (m_unknown220) is pending; the constructor leaves m_pagePaused / m_iconPaused / m_monikerMacro / m_certificateAdded /
// m_pCertificatePage uninitialised (OnInitDialog / AddCertificatePage set them) and nothing reads or writes m_unknownb64.
#include <windows.h>
#include <string.h>
#include "ownersheet.h"
#include "ownerskitapp.h"

// RE_CLASS(COwnerSheet)
// RE_HOOK(GetRuntimeClass, 0x00401030)
// RE_HOOK(GetMessageMap, 0x00401050)
// RE_HOOK(COwnerSheet, 0x00401090)
// RE_HOOK(~COwnerSheet, 0x004011c0)
// RE_HOOK(InitSheet, 0x004012b0)
// RE_HOOK(CreateOwnerSheet, 0x004012c0)
// RE_HOOK(OnCreate, 0x004012d0)
// RE_HOOK(OnDestroy, 0x00401310)
// RE_HOOK(OnInitDialog, 0x00401360)
// RE_HOOK(ReadMoniker, 0x004013c0)
// RE_HOOK(OnShutdown, 0x00401420)
// RE_HOOK(OnTimer, 0x00401430)
// RE_HOOK(AddPages, 0x00401460)
// RE_HOOK(AddCertificatePage, 0x00401570)
// RE_HOOK(LoadRegister, 0x00401630)
// RE_HOOK(OnEventData, 0x004018f0)
// RE_HOOK(RemoveCertificatePage, 0x00401900)
// RE_HOOK(SelectRecord, 0x00401930)
// RE_HOOK(GetRecordName, 0x004019d0)
// RE_HOOK(SetRecordName, 0x00401aa0)
// RE_HOOK(SaveRegister, 0x00401b90)
// RE_HOOK(AddRecord, 0x00401df0)
// RE_HOOK(FindRecord, 0x00401e90)
// RE_HOOK(ShowTitle, 0x00401ef0)
// RE_HOOK(IsSheetPaused, 0x00401f90)
// RE_HOOK(ShowPausedTitle, 0x00401fa0)
// RE_HOOK(OnPauseChange, 0x00402090)
// RE_HOOK(OnResume, 0x004020d0)
// RE_HOOK(OnPause, 0x004020e0)
// RE_HOOK(UpdateRecordName, 0x004020f0)
// RE_HOOK(OnNewSubject, 0x004021a0)
// RE_HOOK(OnSize, 0x004021f0)

// MFC helper: tells the runtime-class system that COwnerSheet derives from CPropSheet.
static CRuntimeClass* __stdcall COwnerSheet_GetBaseClass()  // 0x00401000
{
    return RUNTIME_CLASS(CPropSheet);  // 0x00412348
}

const CRuntimeClass COwnerSheet::classCOwnerSheet = {
    "COwnerSheet", sizeof(COwnerSheet), 0xFFFF, NULL, &COwnerSheet_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_COwnerSheet(RUNTIME_CLASS(COwnerSheet));

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall COwnerSheet_GetBaseMessageMap()  // 0x00401040
{
    return &CPropSheet::messageMap;  // 0x0040ea00
}

// The Windows messages this class handles itself.
// 0x0040e008: ON_WM_CREATE, ON_WM_DESTROY, ON_WM_TIMER, ON_WM_SIZE
static const AFX_MSGMAP_ENTRY COwnerSheet_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&COwnerSheet::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&COwnerSheet::OnDestroy},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&COwnerSheet::OnTimer},
    {WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(void (CCmdTarget::*)(UINT, int, int))&COwnerSheet::OnSize},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP COwnerSheet::messageMap = {&COwnerSheet_GetBaseMessageMap, COwnerSheet_messageEntries};

// MFC boilerplate: returns this class's runtime-class record.
// 0x00401030
CRuntimeClass* COwnerSheet::GetRuntimeClass() const
{
    return (CRuntimeClass*)&COwnerSheet::classCOwnerSheet;
}

// MFC boilerplate: returns this class's message map.
// 0x00401050
const AFX_MSGMAP* COwnerSheet::GetMessageMap() const
{
    return &COwnerSheet::messageMap;
}

// Builds the base sheet and the three page objects, then repeats the shared set-up (InitSheet).
// 0x00401090
COwnerSheet::COwnerSheet(LPCSTR caption, CFont* font, CWnd* pParentWnd, UINT iSelectPage) : CPropSheet(caption, font, pParentWnd, iSelectPage)
{
    InitSheet(font);
}

// Nothing to do: the members clean themselves up.
// 0x004011c0
COwnerSheet::~COwnerSheet()
{
}

// Runs CPropSheet's shared set-up again (the base constructor already ran it once).
// 0x004012b0
void COwnerSheet::InitSheet(CFont* font)
{
    CPropSheet::Init(font);
}

// Creates the window with its cover page, showing the picture "Owner.bmp" from the Creatures folder.
// 0x004012c0
BOOL COwnerSheet::CreateOwnerSheet()
{
    return CPropSheet::CreateSheet("Owner.bmp");
}

// WM_CREATE: after the base set-up, open (or create) the kit's own registry key
// HKCU\Software\Gameware Development\Creatures 1\Owners Kit\1.0. Failing that aborts the window.
// 0x004012d0
int COwnerSheet::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CPropSheet::OnCreate(lpCreateStruct) == -1)
        return -1;
    return m_registry.OpenUser("Gameware Development", "Creatures 1\\Owners Kit", "1.0") ? 0 : -1;
}

// WM_DESTROY: save the register file, free every record, then the base clean-up.
// 0x00401310
void COwnerSheet::OnDestroy()
{
    SaveRegister();
    int i = 0;
    if (0 < m_records.GetSize()) {
        do {
            CCreatureRegister* record = (CCreatureRegister*)m_records[i];
            if (record != NULL) {
                delete record;
            }
            i++;
        } while (i < m_records.GetSize());
    }
    m_records.RemoveAll();
    CPropSheet::OnDestroy();
}

// Window first shown: base set-up, load the register file, and start a 1 ms one-shot timer
// whose first tick will add the real pages (see OnTimer / AddPages). Doing it from a timer lets
// the window appear before the possibly slow link to the game is opened.
// 0x00401360
BOOL COwnerSheet::OnInitDialog()
{
    CPropSheet::OnInitDialog();
    m_iconPaused = FALSE;
    m_pagePaused = FALSE;
    LoadRegister();
    m_monikerMacro = 0;
    m_certificateAdded = FALSE;
    // m_unlinked is 1 here (CPropSheet::Init), so the start timer gets id 1; m_unknown220 keeps the
    // id that SetTimer returned (normally 1) and is never cleared again: see R-OWN-02.
    m_unknown220 = SetTimer(m_unlinked++, 1, NULL);
    return FALSE;
}

// Asks the game for the selected creature's moniker: "dde: getb monk" replies with the moniker
// (the creature's 32-bit genetic ID) as lower-case hex text. Stores it in m_moniker and returns it.
// If the query fails, the previous moniker is returned unchanged.
// 0x004013c0
LPCSTR COwnerSheet::ReadMoniker()
{
    m_monikerMacro = InitMacro(1, m_monikerMacro);
    if (LoadScript(m_monikerMacro, "dde: getb monk") && RequestReply(m_monikerMacro))
        m_moniker = (LPCSTR)m_reply;
    return m_moniker;
}

// The window is closing: stop the registration page's timer.
// 0x00401420
void COwnerSheet::OnShutdown()
{
    m_ownerPage.StopTimer();
}

// WM_TIMER: the first tick of the one-shot start timer adds the pages (and kills the timer);
// every other timer goes to the base class.
// 0x00401430
void COwnerSheet::OnTimer(UINT nIDEvent)
{
    if (m_unknown220 == nIDEvent) {
        ::KillTimer(m_hWnd, nIDEvent);
        AddPages();
        return;
    }
    CPropSheet::OnTimer(nIDEvent);
    return;
}

// Opens the link to the game and adds the pages: registration, then photos, then shows the title,
// and finally the certificate page if the selected norn already has a record in the register.
// If any step fails, the later pages are simply not added (the cover page stays).
// 0x00401460
void COwnerSheet::AddPages()
{
    CString text;
    // String 0x6a: the title shown while connecting.
    text.LoadString(0x6a);
    SetWindowText(text);
    if (OpenLink()) {
            // String 0x73: "Register the birth" (the registration page's tab title).
        text.LoadString(0x73);
            // Note: m_unknownb58 is never set anywhere (an ORIGINAL BUG, see the file header).
        if (m_ownerPage.Setup(this, text, m_font, m_unknownb58)) {
            AddPage(&m_ownerPage);
                // String 0x74: "Photo Album".
            text.LoadString(0x74);
            if (m_photoPage.Setup(this, text, m_font)) {
                AddPage(&m_photoPage);
                ShowTitle();
                // Look up the selected creature; TRUE = show its certificate page if found.
                if (!SelectRecord(ReadMoniker(), TRUE)) {
                    RemoveCertificatePage();
                }
            }
        }
    }
}

// Sets up and adds the certificate page (tab title from string 0x75). With addRecord, also adds a
// copy of m_register (the record being edited) to the register as a new entry.
// 0x00401570
BOOL COwnerSheet::AddCertificatePage(BOOL addRecord)
{
    CString text;
    text.LoadString(0x75);
    if (!m_certificatePage.Setup(this, (LPCSTR)text)) {
        return FALSE;
    }
    AddPage(&m_certificatePage);
    m_certificateAdded = TRUE;
    m_pCertificatePage = &m_certificatePage;
    if (addRecord) {
        AddRecord(&m_register);
    }
    return TRUE;
}

// Reads "<Creatures folder>The Register" into m_records: a 16-bit count, then that many records.
// A missing file returns FALSE; an empty file is fine (no records).
// 0x00401630
BOOL COwnerSheet::LoadRegister()
{
    CFile file;
    CFileException e;
    CRegistryHandler registry;
    registry.Open("Gameware Development", "Creatures 1", "1.0");
    char directory[264];
    // REVIEW-QUIRK R-OWN-03: "Main Directory" is read here from the HKEY_CURRENT_USER key (FALSE), not
    // from HKEY_LOCAL_MACHINE (TRUE) where the installer put the Creatures folder and where
    // CPropSheet::GetMainDirectory looks. The game keeps the HKCU value as an optional per-user
    // folder and normally leaves it empty, so GetString returns "" and the file name is just
    // "The Register", relative to the current folder. That works because CPropSheet::Init made the
    // Creatures folder current, but if the current folder changes (see R-OWN-06) the register is
    // read from / written to the wrong place. Worse, if the registry key cannot be opened at all,
    // GetString leaves "directory" untouched and the path is built from uninitialised stack bytes.
    // (SaveRegister and CPhotoPage::LoadAlbum do the same.)
    registry.GetString(FALSE, "Main Directory", directory, 0x104, "");
    CString path = directory;
    path += "The Register";
    if (!file.Open(path, CFile::modeRead, NULL)) {
        return FALSE;
    }
    if (file.GetLength() == 0) {
        return TRUE;
    }
    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    WORD count;
    ar >> count;
    int i = 0;
    if (count != 0) {
        do {
            CCreatureRegister* record = new CCreatureRegister;
            if (record == NULL) {
                return FALSE;
            }
            i++;
            record->Serialize(ar);
            m_records.Add(record);
        } while (i < (int)count);
    }
    ar.Close();
    file.Close();
    return TRUE;
}

// Data events from the game are not used by this kit.
// 0x004018f0
void COwnerSheet::OnEventData(VARIANT* argument)
{
}

// Removes the certificate page if it is currently shown.
// 0x00401900
void COwnerSheet::RemoveCertificatePage()
{
    if (m_certificateAdded) {
        RemovePage(&m_certificatePage);
        CCertificatePage* page = &m_certificatePage;
        // PostNcDestroy is called by hand to let the page reset itself after its window is gone.
        page->PostNcDestroy();
        m_certificateAdded = FALSE;
    }
}

// Is there a register record for this moniker? If so and showCertificate is set, (re)adds the
// certificate page so it shows that record. Returns TRUE if a record was found.
// 0x00401930
BOOL COwnerSheet::SelectRecord(LPCSTR moniker, BOOL showCertificate)
{
    int i = 0;
    if (0 < m_records.GetSize()) {
        // "offset" mirrors a pointer step the compiler kept; it is never used.
        int offset = 0;
        do {
            BYTE c;
            bool less;
            int cmp;
            // The loop below is the compiler's inline strcmp of the record's moniker (slot 0) with
            // "moniker", two bytes per pass; cmp ends up -1, 0 or 1.
            const BYTE* p = (const BYTE*)(LPCSTR)((CCreatureRegister*)m_records[i])->m_strings[0];
            const BYTE* q = (const BYTE*)moniker;
            do {
                c = *p;
                less = c < *q;
                if (c != *q) {
        mismatch:
                    cmp = (1 - (unsigned int)less) - (unsigned int)(less != 0);
                    goto compared;
                }
                if (c == 0) {
                    break;
                }
                c = p[1];
                less = c < q[1];
                if (c != q[1]) {
                    goto mismatch;
                }
                p += 2;
                q += 2;
            } while (c != 0);
            cmp = 0;
        compared:
            if (cmp == 0) {
                if (showCertificate != 0) {
                    if (m_certificateAdded != 0) {
                        RemovePage(&m_certificatePage);
                        m_certificatePage.PostNcDestroy();
                    }
                    AddCertificatePage(FALSE);
                }
                return TRUE;
            }
            offset += 4;
            i++;
        } while (i < m_records.GetSize());
    }
    return FALSE;
}

// Returns the name (slot 1) of the record with this moniker, or "" if there is none.
// See the ORIGINAL BUG note below: the returned pointer is not safe to use.
// 0x004019d0
LPCSTR COwnerSheet::GetRecordName(LPCSTR moniker)
{
    // m_records: CObArray at +0xb44 (m_pData +0xb48, m_nSize +0xb4c).
    // m_strings[0] (+8) is the moniker, m_strings[1] (+0xc) the name; both
    // are CStrings, so the assignment is CString::operator=(const CString&).
    CString name;
    for (int i = 0; i < m_records.GetSize(); i++) {
        CCreatureRegister* record = (CCreatureRegister*)m_records[i];

        // Inlined strcmp(record->m_strings[0], moniker), two bytes per pass.
        const BYTE* a = (const BYTE*)(LPCSTR)record->m_strings[0];
        const BYTE* b = (const BYTE*)moniker;
        int cmp = 0;
        for (;;) {
            BYTE c = a[0];
            if (c != b[0]) {
                cmp = (c < b[0]) ? -1 : 1;
                break;
            }
            if (c == 0)
                break;
            c = a[1];
            if (c != b[1]) {
                cmp = (c < b[1]) ? -1 : 1;
                break;
            }
            a += 2;
            b += 2;
            if (c == 0)
                break;
        }

        if (cmp == 0) {
            name = record->m_strings[1];
        }
    }
    // ORIGINAL BUG: the last match wins (no break), and the returned
    // pointer is name's buffer, copied before ~CString runs at scope exit,
    // so it dangles.
    return name;
}

// Gives the first record with this moniker a new name (slot 1). Returns FALSE if there is none.
// 0x00401aa0
BOOL COwnerSheet::SetRecordName(CString moniker, CString name)
{
    for (int i = 0; i < m_records.GetSize(); i++) {
        CCreatureRegister* record = (CCreatureRegister*)m_records[i];
        if (strcmp(record->m_strings[0], moniker) == 0) {
            record->m_strings[1] = (LPCSTR)name;
            return TRUE;
        }
    }
    return FALSE;
}

// Writes m_records to "<Creatures folder>The Register": a 16-bit count, then each record's strings.
// 0x00401b90
BOOL COwnerSheet::SaveRegister()
{
    CFile file;
    CFileException e;
    CRegistryHandler registry;
    char directory[0x104];

    registry.Open("Gameware Development", "Creatures 1", "1.0");
    // (Same HKCU "Main Directory" problem as in LoadRegister: R-OWN-03.)
    registry.GetString(FALSE, "Main Directory", directory, 0x104, "");
    CString path = directory;
    path += "The Register";

    // Opens an existing file for writing (without emptying it), else creates a new one.
    // (The ORIGINAL QUIRK in the header, in plain words: an existing file is not emptied first, so
    // if the new contents are shorter than the old (a name was shortened), stale bytes stay at the
    // end of the file. They are never read back, because the count at the start says how many
    // records follow.)
    if (!file.Open(path, CFile::modeWrite, NULL) &&
        !file.Open(path, CFile::modeCreate | CFile::modeWrite, &e)) {
        e.ReportError(0, 0);
        return FALSE;
    }

    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    int n = m_records.GetSize();
    ar << (WORD)n;
    for (int i = 0; i < n; i++) {
        CCreatureRegister* record = (CCreatureRegister*)m_records[i];
        if (record == NULL) {
            return FALSE;
        }
        record->Serialize(ar);
    }
    ar.Close();
    file.Close();
    return TRUE;
}

// Adds a new register record, copied from "source", to the end of m_records and returns it.
// 0x00401df0
CCreatureRegister* COwnerSheet::AddRecord(const CCreatureRegister* source)
{
    CCreatureRegister* record = new CCreatureRegister;
    if (record == NULL) {
        return NULL;
    }
    record->Copy(source);
    m_records.Add(record);
    return record;
}

// Returns the first register record with this moniker, or NULL if none.
// 0x00401e90
CCreatureRegister* COwnerSheet::FindRecord(LPCSTR moniker)
{
    // m_records (CObArray) is at +0xb44: m_pData +0xb48, m_nSize +0xb4c.
    // CCreatureRegister::m_strings[0] (a CString, i.e. one char*) is at +0x08.
    int i = 0;
    if (0 < m_records.GetSize()) {
        do {
            CCreatureRegister* record = (CCreatureRegister*)m_records[i];
            const BYTE* p = (const BYTE*)(LPCSTR)record->m_strings[0];
            const BYTE* q = (const BYTE*)moniker;
            int result;
            // inlined strcmp: 2 bytes per iteration
            for (;;) {
                BYTE c = *p;
                bool less = c < *q;
                if (c != *q) {
                    result = (1 - (unsigned)less) - (unsigned)(less != 0);
                    break;
                }
                if (c == 0) {
                    result = 0;
                    break;
                }
                c = p[1];
                less = c < q[1];
                if (c != q[1]) {
                    result = (1 - (unsigned)less) - (unsigned)(less != 0);
                    break;
                }
                p += 2;
                q += 2;
                if (c == 0) {
                    result = 0;
                    break;
                }
            }
            if (result == 0) {
                return record;
            }
            i++;
        } while (i < m_records.GetSize());
    }
    return NULL;
}

// Sets the window title to string 0x6c followed by the creature's name.
// 0x00401ef0
void COwnerSheet::ShowTitle()
{
    CString text;
    text.LoadString(0x6c);
    CString title = operator+(text, m_name);
    SetWindowText(title);
    title.Empty();
}

// Forwards to CPropSheet::IsPaused (used by the pages).
// 0x00401f90
BOOL COwnerSheet::IsSheetPaused()
{
    return IsPaused();
}

// Sets the window title to string 0x6c + the "paused" text (string 0x6b) + the creature's name.
// 0x00401fa0
void COwnerSheet::ShowPausedTitle()
{
    CString text;
    CString suffix;
    text.LoadString(0x6c);
    suffix.LoadString(0x6b);
    CString title = text + suffix + m_name;
    SetWindowText(title);
    title.Empty();
}

// The pause state flipped: toggle the pages' own pause flags, so they stop / restart animating.
// 0x00402090
void COwnerSheet::OnPauseChange()
{
    // REVIEW-BUG R-OWN-02: m_unknown220 holds the start timer's id (1), and nothing ever sets it back
    // to 0 after the timer fired (OnTimer only kills the timer). So this test is never true once
    // the window is open: the pages never hear about pauses, m_pagePaused stays FALSE, and OnSize's
    // "restore" branch (which needs m_pagePaused == TRUE) never runs. The pages keep the pause state
    // they read once in their OnInitDialog. Probably meant "the start timer has already fired".
    if (m_unknown220 == 0) {
        m_pagePaused = !m_pagePaused;
        m_ownerPage.TogglePause();
        m_photoPage.TogglePause();
    }
}

// Game un-paused: restart the background music.
// 0x004020d0
void COwnerSheet::OnResume()
{
    ((COwnersKitApp*)AfxGetApp())->PlayMusic();
}

// Game paused: stop the background music.
// 0x004020e0
void COwnerSheet::OnPause()
{
    ((COwnersKitApp*)AfxGetApp())->StopMusic();
}

// Called by the registration page after the player re-registered an already registered norn:
// marks the certificate page as present and copies the current creature name (m_name, just read
// back from the game) into the register record of this moniker.
// 0x004020f0
void COwnerSheet::UpdateRecordName(CString moniker)
{
    m_certificateAdded = TRUE;
    SetRecordName(moniker, m_name);
}

// The game selected another creature: show or hide the certificate page for its moniker, and let
// the registration and photo pages reload their data (if they have been shown at least once).
// 0x004021a0
void COwnerSheet::OnNewSubject()
{
    if (!SelectRecord(ReadMoniker(), TRUE)) {
        RemoveCertificatePage();
    }
    if (m_ownerPage.m_initialized) {
        m_ownerPage.Refresh();
    }
    if (m_photoPage.m_initialized) {
        m_photoPage.Refresh();
    }
}

// WM_SIZE: minimizing the window counts as a pause (paused title); restoring it un-pauses.
// Ignored while the game itself is paused. (See R-OWN-02: the restore branch never runs, so the
// "paused" title stays until the auto-pause code in CPropSheet::WindowProc replaces it.)
// 0x004021f0
void COwnerSheet::OnSize(UINT nType, int cx, int cy)
{
    Default();
    if (IsPaused()) {
        return;
    }
    if (nType == SIZE_MINIMIZED && !m_iconPaused) {
        EnableAutoPause(TRUE);
        OnPauseChange();
        ShowPausedTitle();
        m_iconPaused = TRUE;
    }
    if (m_pagePaused == TRUE && nType != SIZE_MINIMIZED && !IsIconic()) {
        EnableAutoPause(FALSE);
        OnPauseChange();
        ShowTitle();
        m_iconPaused = FALSE;
    }
}
