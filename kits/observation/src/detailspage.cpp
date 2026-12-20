// ---- Overview (plain English) ----
// CDetailsPage is the creature list, the heart of the Observation Kit. Every 3 seconds (timer 5) it
// asks the game for the status of every creature with the CAOS script "inst,dde: getb ovvd,endm",
// sent through a mode-1 macro holder (run at once, reply written into the sheet's text buffer). The
// game's reply (Creature::GetStatusText for each creature) is records separated by '&', each with ten
// '|'-separated fields: name | moniker | sex (1 = male) | age h:mm | pregnancy ("N/A" for males,
// "No", or the stage 1..8) | life force ("57%", or the "dead" text) | medical text | room | x | y.
// ReadCreatures keeps the first eight fields of at most 13 creatures; RefreshList matches them to the
// list rows by moniker (the hidden column 1), updates or inserts rows, deletes rows of creatures that
// are gone, sets each row's icon and shows the optional alert boxes (pregnancy, birth, life force
// below the warn level). The alerts are remembered per list row (13 slots).
// observation.exe (Creatures 1 applet "Observation Kit") creature list page CDetailsPage (reconstruction; ticks 11-12 scaffold (queue 11 /
// 12): every hooked member starts as the placeholder body, the reference bodies are in refs/detailspage/ref.cpp). Class declaration:
// src/detailspage.h (with the record struct CCreatureInfo and its inline constructor); the sheet it asks: src/overviewsheet.h; the options
// it reads: src/optionspage.h; the alert box: src/alertdlg.h (CAlertDlg). IMPLEMENT_DYNCREATE(CDetailsPage, CPropertyPage) and its message
// map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline code, not reconstructed as source: 0x004050e0 _GetBaseClass and
// 0x00405570 _GetBaseMessageMap (the static functions below), 0x004050f0 / 0x00405100 the AFX_CLASSINIT initializer (static object
// 0x0040a504), 0x004053a0 the scalar deleting destructor, CCreatureInfo's inline constructor 0x00405270 and implicit destructor 0x004053c0
// (with their ~CString funclets), the EH funclets of CreateObject (0x004050d5), the constructor (0x00405213 .. 0x0040525f), the destructor
// (0x00405503 .. 0x00405541), ReadCreatures (0x004057c0 / 0x004057d2), NextToken (0x00405903), OnInitDialog (0x00405ae0, the titles'
// eh vector destructor) and RefreshList (0x00406495 .. 0x00406550: its CString locals, the by-value CAlertDlg texts and the three
// CAlertDlg locals), and the inline CListCtrl scalar deleting destructor 0x004065c0. The inline MFC used: the CListCtrl() constructor,
// CListCtrl::GetItemCount / SetImageList / InsertColumn / InsertItem / SetItem(LV_ITEM*) / DeleteItem (SendMessageA), CWnd::SetTimer /
// KillTimer, CWnd::OnTimer / CPropertyPage::OnDestroy (= CWnd::Default()), CString == / != (_mbscmp), CString::operator[] / GetLength.
#include <windows.h>
#include <mbstring.h>
#include <stdlib.h>
#include "detailspage.h"
#include "overviewsheet.h"
#include "optionspage.h"
#include "alertdlg.h"

// RE_CLASS(CDetailsPage)
// RE_HOOK(CreateObject, 0x00405070)
// RE_HOOK(GetRuntimeClass, 0x00405110)
// RE_HOOK(CDetailsPage, 0x00405120)
// RE_HOOK(~CDetailsPage, 0x004054a0)
// RE_HOOK(DoDataExchange, 0x00405550)
// RE_HOOK(GetMessageMap, 0x00405580)
// RE_HOOK(OnTimer, 0x00405590)
// RE_HOOK(ReadCreatures, 0x004055f0)
// RE_HOOK(Setup, 0x004057e0)
// RE_HOOK(LoadRequest, 0x00405810)
// RE_HOOK(NextToken, 0x00405860)
// RE_HOOK(OnInitDialog, 0x00405920)
// RE_HOOK(RefreshList, 0x00405b00)
// RE_HOOK(OnDestroy, 0x00406560)
// RE_HOOK(TogglePause, 0x004065a0)

// MFC plumbing: run-time class record (IMPLEMENT_DYNCREATE) and the message map (timer, destroy).
static CRuntimeClass* __stdcall CDetailsPage_GetBaseClass()  // 0x004050e0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred)
}

const CRuntimeClass CDetailsPage::classCDetailsPage = {
    "CDetailsPage", sizeof(CDetailsPage), 0xFFFF, &CDetailsPage::CreateObject, &CDetailsPage_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDetailsPage(RUNTIME_CLASS(CDetailsPage));  // 0x0040a504

static const AFX_MSGMAP* __stdcall CDetailsPage_GetBaseMessageMap()  // 0x00405570
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred)
}

// 0x00408b48: ON_WM_TIMER, ON_WM_DESTROY
static const AFX_MSGMAP_ENTRY CDetailsPage_messageEntries[] = {
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CDetailsPage::OnTimer},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CDetailsPage::OnDestroy},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CDetailsPage::messageMap = {&CDetailsPage_GetBaseMessageMap, CDetailsPage_messageEntries};

// Factory function used by MFC (DYNCREATE).
// 0x00405070
CObject* __stdcall CDetailsPage::CreateObject()
{
    return new CDetailsPage;
}

// MFC run-time type information: says "I am a CDetailsPage".
// 0x00405110
CRuntimeClass* CDetailsPage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDetailsPage::classCDetailsPage;
}

// Constructor: no holder yet, no creatures, every row's near-death warning armed, no pregnancy / birth
// alert given yet, 30 s re-arm delay, row timers numbered from 10.
// 0x00405120
CDetailsPage::CDetailsPage() : CPropertyPage(CDetailsPage::IDD)
{
    m_macro = 0;
    m_count = 0;
    m_nearDeathResult = 0;
    for (int i = 0; i < 13; i++) {
        m_rowTimer[i] = 0;
        m_nearDeathArmed[i] = TRUE;
        m_birthAlerted[i] = FALSE;
        m_pregnancyAlerted[i] = FALSE;
    }
    m_rearmDelay = 30000;
    m_nextTimerId = 10;
    m_paused = FALSE;
}

// Destructor: nothing to free (the game frees the macro holder when the link goes).
// 0x004054a0
CDetailsPage::~CDetailsPage()
{
}

// Connects the list control (0x3e9) to m_list.
// 0x00405550
void CDetailsPage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x3e9, m_list);
}

// Returns the message table.
// 0x00405580
const AFX_MSGMAP* CDetailsPage::GetMessageMap() const
{
    return &CDetailsPage::messageMap;
}

// WM_TIMER: unless the list is frozen (paused), re-reads the creatures and refreshes the list, then,
// if this was one of the per-row re-arm timers, stops it and re-arms that row's near-death warning.
// 0x00405590
void CDetailsPage::OnTimer(UINT nIDEvent)
{
    if (!m_paused) {
        // REVIEW-QUIRK R-OBS-17: every timer refreshes, not only timer 5: each 30 s re-arm timer causes an
        // extra poll. While frozen nothing happens at all: the re-arm timers keep firing every 30 s without
        // being killed, and the rows stay disarmed until the list runs again. m_nextTimerId only grows.
        ReadCreatures();
        RefreshList();
        int i = 0;
        int remaining = 13;
        do {
            if (nIDEvent == m_rowTimer[i]) {
                ::KillTimer(m_hWnd, m_rowTimer[i]);
                m_rowTimer[i] = 0;
                m_nearDeathArmed[i] = TRUE;
            }
            i++;
            remaining--;
        } while (remaining != 0);
        CPropertyPage::OnTimer(nIDEvent);
    }
}

// Asks the game for every creature's status and splits the reply into m_creatures (at most 13).
// A new mode-1 holder is made for every poll (InitMacro frees the previous one first).
// 0x004055f0
BOOL CDetailsPage::ReadCreatures()
{
    m_macro = m_sheet->InitMacro(1, m_macro);
    if (!m_macro)
        return FALSE;
    LPCSTR reply = NULL;
    // GETB OVVD fills the reply buffer with all creature records ('&' between records, '|' between
    // fields); see the file overview for the fields.
    if (!m_sheet->m_closing && LoadRequest("inst,dde: getb ovvd,endm")) {
        if (!m_sheet->RequestReply(m_macro))
            return FALSE;
        reply = m_sheet->m_buffer;
    }
    // REVIEW-QUIRK R-OBS-18: if the script could not be loaded (or the kit is closing), reply stays NULL,
    // which CString turns into "", so m_count becomes 0 and RefreshList deletes every row; a failed
    // RequestReply instead keeps the old data. One hiccup on the link therefore blanks the list (and
    // resets nothing of the per-row alert state).
    CString data(reply);
    CString token;
    BOOL done = FALSE;
    if (data == "")
        done = TRUE;
    int count = 0;
    // REVIEW-QUIRK R-OBS-13: only the first 13 creatures are read; any more are silently left out of the
    // list (and get no alerts). The per-row arrays have 13 entries too.
    while (!done && count < 13) {
        NextToken(data, token, '&');
        NextToken(token, m_creatures[count].m_name, '|');
        NextToken(token, m_creatures[count].m_moniker, '|');
        NextToken(token, m_creatures[count].m_sex, '|');
        NextToken(token, m_creatures[count].m_age, '|');
        NextToken(token, m_creatures[count].m_pregnancy, '|');
        NextToken(token, m_creatures[count].m_lifeForce, '|');
        NextToken(token, m_creatures[count].m_medical, '|');
        // m_extra gets the room number. NextToken stops at the next '|', so the x and y fields that follow
        // are dropped.
        NextToken(token, m_creatures[count].m_extra, '|');
        count++;
        if (data == "")
            done = TRUE;
    }
    m_count = count;
    return TRUE;
}

// Called by OpenLink: remembers the sheet and the options page, and starts frozen if the game is
// paused.
// 0x004057e0
void CDetailsPage::Setup(COverviewSheet* sheet, COptionsPage* options)
{
    m_options = options;
    m_sheet = sheet;
    m_paused = sheet->IsPaused();
}

// Loads the script into the current holder (through the sheet). FALSE if there is no holder or no
// script.
// 0x00405810
BOOL CDetailsPage::LoadRequest(LPCSTR script)
{
    if (!m_macro) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    if (!script) {
        m_scriptLoaded = FALSE;
        return FALSE;
    }
    m_scriptLoaded = m_sheet->LoadScript(m_macro, script);
    return m_scriptLoaded;
}

// Cuts the text up to the first 'separator' off the front of 'source' into 'token' (the separator is
// dropped). Without a separator the whole rest becomes the token and source is emptied.
// 0x00405860
void CDetailsPage::NextToken(CString& source, CString& token, char separator)
{
    token.Empty();
    int pos = source.Find(separator);
    if (pos == -1) {
        token = source;
        source.Empty();
        return;
    }
    for (int i = 0; i < pos; i++) {
        token += source[i];
    }
    source = source.Right(source.GetLength() - pos - 1);
}

// Page start-up: the row icons (bitmap 0x8e: normal, birth, near death, pregnant), the seven column
// titles and widths (column 1, the moniker, has width 0: a hidden key), a first read and the 3 s
// poll timer.
// 0x00405920
BOOL CDetailsPage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();
    m_paused = m_sheet->IsPaused();
    m_imageList.Create(0x8e, 16, 1, RGB(255, 255, 255));

    // inline CListCtrl::SetImageList(&m_imageList, LVSIL_SMALL), with GetSafeHandle()'s NULL test
    LPARAM hImageList = 0;
    if (&m_imageList != NULL) {
        hImageList = (LPARAM)m_imageList.m_hImageList;
    }
    CImageList::FromHandle((HIMAGELIST)::SendMessage(m_list.m_hWnd, LVM_SETIMAGELIST, LVSIL_SMALL, hImageList));

    m_column.fmt = LVCFMT_LEFT;
    m_column.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;

    CString titles[7];
    titles[0].LoadString(0x68);
    titles[1].LoadString(0x6d);
    titles[2].LoadString(0x6e);
    titles[3].LoadString(0x69);
    titles[4].LoadString(0x6a);
    titles[5].LoadString(0x6b);
    titles[6].LoadString(0x6c);

    int widths[7] = { 85, 0, 30, 40, 55, 60, 55 };
    for (int i = 0; i < 7; i++) {
        m_column.cx = widths[i];
        m_column.iSubItem = i;
        m_column.pszText = titles[i].GetBuffer(1);
        ::SendMessage(m_list.m_hWnd, LVM_INSERTCOLUMN, i, (LPARAM)&m_column);
    }

    m_item.mask = LVIF_TEXT | LVIF_IMAGE;
    m_item.iSubItem = 0;
    ReadCreatures();
    RefreshList();
    SetTimer(5, 3000, NULL);
    return TRUE;
}

// Brings the list in line with m_creatures: for every record, find its row by moniker and update it,
// or insert a new row; then delete the rows whose creature is gone. Also picks each row's icon and
// shows the enabled alerts: pregnancy (stage "1"), birth soon (stage "7" / "8"), life force below the
// warn level (at most once per 30 s per row).
// 0x00405b00
void CDetailsPage::RefreshList()
{
    int item;

    for (int r = 0; r < m_count; r++) {
        BOOL found = FALSE;
        for (item = 0; item < m_list.GetItemCount(); item++) {
            BOOL same = m_creatures[r].m_moniker == m_list.GetItemText(item, 1);
            if (same) {
                // REVIEW-BUG R-OBS-01: from here on the row is filled from m_creatures[item] (the ROW number) instead of
                // m_creatures[r] (the record that matched). It only works while row i holds record i. When a creature
                // in the middle leaves the world, the later rows show the next creature's data (or stale data from an
                // earlier poll) for one cycle, and the alerts may name the wrong creature. Worse, the "not found"
                // branch below inserts m_creatures[item] with item = the row count, i.e. some other record (or a stale
                // or empty one) instead of the new creature. A creature that is not in row order then never appears
                // and every poll adds another wrong row. Past 13 rows, m_creatures[item] is read beyond its 13
                // entries and the per-row alert arrays are written beyond theirs: memory corruption.
                m_list.SetItem(item, 0, LVIF_TEXT, m_creatures[item].m_name, 0, 0, 0, 0);
                if (m_creatures[item].m_sex == "1") {
                    CString sex;
                    sex.LoadString(0x77);
                    m_list.SetItem(item, 2, LVIF_TEXT, sex, 0, 0, 0, 0);
                } else {
                    CString sex;
                    sex.LoadString(0x78);
                    m_list.SetItem(item, 2, LVIF_TEXT, sex, 0, 0, 0, 0);
                }
                m_list.SetItem(item, 3, LVIF_TEXT, m_creatures[item].m_age, 0, 0, 0, 0);
                m_list.SetItem(item, 4, LVIF_TEXT, m_creatures[item].m_pregnancy, 0, 0, 0, 0);
                m_list.SetItem(item, 5, LVIF_TEXT, m_creatures[item].m_lifeForce, 0, 0, 0, 0);
                m_list.SetItem(item, 6, LVIF_TEXT, m_creatures[item].m_medical, 0, 0, 0, 0);

                m_item.iItem = item;
                m_item.iImage = 0;

                CString name = m_creatures[item].m_name;
                CString pregnancy = m_creatures[item].m_pregnancy;
                CString lifeForce = m_creatures[item].m_lifeForce;
                // The life force text is "<n>%": drop the last character and convert.
                // REVIEW-QUIRK R-OBS-09: for a dead creature (or one at 0%) the game sends its "dead" text instead. All
                // but its last character convert to 0, which is below any warn level, so with message boxes on a dead
                // creature raises a near-death alert every 30 s for as long as its body stays in the world.
                CString number = lifeForce.Left(_mbslen((const unsigned char*)(LPCSTR)lifeForce) - 1);
                int life = atoi(number);

                // REVIEW-QUIRK R-OBS-10: "N/A" and "No" are the English texts of the game's string table (0xef30 /
                // 0xef2f). With a game whose strings are translated, every creature, male or not, counts as
                // pregnant (pregnant icon). Also, a creature whose pregnancy chemical is still 0 gets its name sent as
                // the stage (game R-GA-33) and counts as pregnant.
                if (m_options->GetAlertOnPregnancy() && pregnancy != "N/A" && pregnancy != "No") {
                    if (m_options->GetMessageBox()) {
                        // The alert flags are kept per list ROW, not per creature.
                        // REVIEW-QUIRK R-OBS-11: when a row is deleted the rows below move up but their flags stay where they
                        // were, so a creature can be alerted twice or not at all. (Also, the delete loop at the end skips the
                        // row after each deleted one; it is caught on the next poll.)
                        if (pregnancy == "1" && !m_pregnancyAlerted[item]) {
                            CString text;
                            text.LoadString(0x6f);
                            CString message = name + text;
                            CAlertDlg dlg(message, 0);
                            m_pregnancyAlerted[item] = TRUE;
                            // REVIEW-QUIRK R-OBS-12: the alert boxes run modally from inside WM_TIMER. Their message loop keeps
                            // delivering the 3 s timer, so ReadCreatures / RefreshList run again inside this loop, overwriting
                            // m_creatures and changing the rows under the outer loop, and can open further boxes on top. Only the
                            // near-death box guards against this (m_nearDeathResult = -1 while it is shown).
                            dlg.DoModal();
                        }
                    }
                    // Stage 2 of the next pregnancy clears the row's pregnancy and birth flags for the next time.
                    // REVIEW-QUIRK R-OBS-14: this reset sits inside the "alert on pregnancy" test, so with pregnancy alerts
                    // off the birth flag is never cleared and each row gets the birth alert only once per session. A
                    // stage that is skipped between two polls (e.g. "1") also means no alert.
                    if (pregnancy == "2" && (m_pregnancyAlerted[item] == TRUE || m_birthAlerted[item] == TRUE)) {
                        m_pregnancyAlerted[item] = FALSE;
                        m_birthAlerted[item] = FALSE;
                    }
                    m_item.iImage = 3;
                }

                if (m_options->GetAlertOnBirth() && (pregnancy == "7" || pregnancy == "8")) {
                    if (m_options->GetMessageBox() && !m_birthAlerted[item]) {
                        CString text;
                        text.LoadString(0x70);
                        CString message = name + text;
                        CAlertDlg dlg(message, 1);
                        m_birthAlerted[item] = TRUE;
                        dlg.DoModal();
                    }
                    m_item.iImage = 1;
                }

                // Near death: start the row's 30 s re-arm timer, disarm the row and show the box. The icon is shown
                // whether or not boxes are enabled.
                if (m_options->GetAlertNearDeath() && m_options->GetWarnLevel() > life) {
                    if (m_options->GetMessageBox() && m_nearDeathArmed[item] && m_nearDeathResult != -1) {
                        m_rowTimer[item] = m_nextTimerId++;
                        SetTimer(m_rowTimer[item], m_rearmDelay, NULL);
                        m_nearDeathArmed[item] = FALSE;
                        m_nearDeathResult = -1;
                        CString text;
                        text.LoadString(0x71);
                        CString message = name + text;
                        CAlertDlg dlg(message, 2);
                        m_nearDeathResult = dlg.DoModal();
                    }
                    m_item.iImage = 2;
                }

                // Apply the chosen icon (0 normal, 1 birth, 2 near death, 3 pregnant; the later tests win).
                m_item.mask = LVIF_IMAGE;
                m_list.SetItem(&m_item);
                found = TRUE;
            }
        }

        // Not in the list yet: insert a new row at the end (see R-OBS-01: from the wrong record).
        if (!found) {
            m_item.iItem = item;
            CCreatureInfo& info = m_creatures[item];
            m_item.pszText = info.m_name.GetBuffer(1);
            (void)(info.m_sex == "1");
            m_item.iImage = 0;
            m_list.InsertItem(&m_item);
            m_list.SetItem(item, 1, LVIF_TEXT, info.m_moniker, 0, 0, 0, 0);
            if (info.m_sex == "1") {
                CString sex;
                sex.LoadString(0x77);
                m_list.SetItem(item, 2, LVIF_TEXT, sex, 0, 0, 0, 0);
            } else {
                CString sex;
                sex.LoadString(0x78);
                m_list.SetItem(item, 2, LVIF_TEXT, sex, 0, 0, 0, 0);
            }
            m_list.SetItem(item, 3, LVIF_TEXT, info.m_age, 0, 0, 0, 0);
            m_list.SetItem(item, 4, LVIF_TEXT, info.m_pregnancy, 0, 0, 0, 0);
            m_list.SetItem(item, 5, LVIF_TEXT, info.m_lifeForce, 0, 0, 0, 0);
            m_list.SetItem(item, 6, LVIF_TEXT, info.m_medical, 0, 0, 0, 0);
        }
    }

    for (item = 0; item < m_list.GetItemCount(); item++) {
        BOOL known = FALSE;
        for (int r = 0; r < m_count; r++) {
            BOOL same = m_creatures[r].m_moniker == m_list.GetItemText(item, 1);
            if (same)
                known = TRUE;
        }
        if (!known)
            // (See R-OBS-11: item is incremented even after a delete, so the next row is skipped.)
            m_list.DeleteItem(item);
    }
}

// WM_DESTROY: stops the poll timer and any running re-arm timers.
// 0x00406560
void CDetailsPage::OnDestroy()
{
    KillTimer(5);
    for (int i = 0; i < 13; i++) {
        if (m_rowTimer[i]) {
            KillTimer(m_rowTimer[i]);
        }
    }
    CPropertyPage::OnDestroy();
}

// Flips the frozen state (called by COverviewSheet::OnPauseChange).
// 0x004065a0
void CDetailsPage::TogglePause()
{
    m_paused = !m_paused;
}
