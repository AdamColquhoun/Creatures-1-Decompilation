// ---- Overview (plain English) ----
// CMainFrame is the game's main window: the frame with the title bar, menus, toolbar (with the box
// where you type words for the norns to hear) and the status bar ("event bar"). It also:
//   - receives the 90 ms world timer and calls the world's Tick() (OnTimer), so the whole game loop
//     is driven by this window's WM_TIMER messages;
//   - keeps the table of applet kits that can be opened from the Applets menu / toolbar, and opens
//     or closes them through OLE;
//   - rebuilds the Creatures menu (one item per live norn) and the title bar text;
//   - replaces placeholder menu titles with text from the string table (localisation), and hides
//     the developer menus from ordinary players;
//   - remembers the window position in the registry.
//
// Creatures.exe (Creatures 1) main frame window (reconstruction). Class declaration: src/mainframe.h.
// IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd) and its message map expanded (MFC 4.0, _AFXDLL). Compiler-generated, not
// reconstructed as source: 0x0041d470 scalar deleting destructor and 0x0041d5f0 the compiler-generated (implicit) destructor, the applet
// slot constructor 0x0041d490 / destructor 0x00414470 (the eh vector iterators 0x00431650 / 0x00431520 run them),
// 0x0041e720 (the inline CWnd::OnInitMenu the message map refers to) and the EH funclets.
// compiler-generated implicit member destructors: 0x0041d510 ~CEventBar (CStatusBar base), 0x0041d560 ~MyToolBar (m_font, m_combo, CToolBar base)
#include <windows.h>
#include <string.h>
#include "mainframe.h"
#include "display.h"
#include "sfcdoc.h"
#include "sfcview.h"
#include "registry.h"
#include "creature.h"
#include "object.h"
#include "mapdata.h"

// RE_CLASS(CMainFrame)
// RE_HOOK(CreateObject, 0x0041d2b0)
// RE_HOOK(GetRuntimeClass, 0x0041d350)
// RE_HOOK(GetMessageMap, 0x0041d370)
// RE_HOOK(CMainFrame, 0x0041d380)
// RE_HOOK(OnCreate, 0x0041d6a0)
// RE_HOOK(PreCreateWindow, 0x0041d790)
// RE_HOOK(GetMessageString, 0x0041d850)
// RE_HOOK(SetAppletState, 0x0041d8a0)
// RE_HOOK(OnApplet, 0x0041d920)
// RE_HOOK(OnUpdateApplet, 0x0041d990)
// RE_HOOK(OnQueryNewPalette, 0x0041da80)
// RE_HOOK(OnPaletteChanged, 0x0041da90)
// RE_HOOK(OnClose, 0x0041dac0)
// RE_HOOK(OnGetMinMaxInfo, 0x0041db20)
// RE_HOOK(OnTimer, 0x0041dc10)
// RE_HOOK(OnLearnAllWords, 0x0041e310)
// RE_HOOK(ActivateFrame, 0x0041e320)
// RE_HOOK(UpdateTitle, 0x0041e730)
// RE_HOOK(LocaliseMenu, 0x0041e7f0)

// The single main window (set by the constructor).
CMainFrame* g_mainFrame;  // 0x0043a140

int g_skipMinMaxInfo;  // 0x004399a0 the next WM_GETMINMAXINFO is passed over

// MFC run-time class plumbing: CMainFrame derives from CFrameWnd.
static CRuntimeClass* __stdcall CMainFrame_GetBaseClass()  // 0x0041d320
{
    return RUNTIME_CLASS(CFrameWnd);
}

const CRuntimeClass CMainFrame::classCMainFrame = {"CMainFrame", sizeof(CMainFrame), 0xFFFF, &CMainFrame::CreateObject, &CMainFrame_GetBaseClass, NULL};
// data audit D07: MFC 4.0 (_AFXDLL) registers DYNCREATE classes too: initialiser 0x0041d330 `push 0x439978; mov ecx,
// 0x43db70; call AFX_CLASSINIT::AFX_CLASSINIT (MFC40 #265)`
static const AFX_CLASSINIT _init_CMainFrame(RUNTIME_CLASS(CMainFrame));

// MFC message-map plumbing: window messages, the help commands, the applet commands and the timer.
static const AFX_MSGMAP* __stdcall CMainFrame_GetBaseMessageMap()  // 0x0041d360
{
    return &CFrameWnd::messageMap;
}

// 0x00433d78
static const AFX_MSGMAP_ENTRY CMainFrame_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CMainFrame::OnCreate},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CMainFrame::OnQueryNewPalette},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CMainFrame::OnPaletteChanged},
    {WM_CLOSE, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CMainFrame::OnClose},
    {WM_GETMINMAXINFO, 0, 0, 0, AfxSig_vs, (AFX_PMSG)(void (CCmdTarget::*)(MINMAXINFO*))&CMainFrame::OnGetMinMaxInfo},
    {WM_COMMAND, CN_COMMAND, 0x8009, 0x8009, AfxSig_vv, (AFX_PMSG)&CMainFrame::OnLearnAllWords},
    {WM_INITMENU, 0, 0, 0, AfxSig_vM, (AFX_PMSG)(void (CCmdTarget::*)(CMenu*))&CMainFrame::OnInitMenu},
    {WM_COMMAND, CN_COMMAND, 0xe143, 0xe143, AfxSig_vv, (AFX_PMSG)&CWnd::OnHelpFinder},
    {WM_COMMAND, CN_COMMAND, 0xe146, 0xe146, AfxSig_vv, (AFX_PMSG)&CWnd::OnHelpFinder},
    {WM_COMMAND, CN_COMMAND, 0xe145, 0xe145, AfxSig_vv, (AFX_PMSG)&CWnd::OnHelpFinder},
    {WM_COMMAND, CN_COMMAND, 0xe147, 0xe147, AfxSig_vv, (AFX_PMSG)&CWnd::OnHelpFinder},
    // REVIEW-QUIRK R-GD-29: the applet commands cover only 0x8086..0x808f (10 slots), although the
    // applet table has 20 slots and GetMessageString handles 20 ids. Applets in slots 10..19 would
    // have no working menu command.
    {WM_COMMAND, CN_COMMAND, 0x8086, 0x808f, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CMainFrame::OnApplet},
    {WM_COMMAND, (UINT)CN_UPDATE_COMMAND_UI, 0x8086, 0x808f, AfxSig_cmdui, (AFX_PMSG)(void (CCmdTarget::*)(CCmdUI*))&CMainFrame::OnUpdateApplet},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CCmdTarget::*)(UINT))&CMainFrame::OnTimer},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CMainFrame::messageMap = {&CMainFrame_GetBaseMessageMap, CMainFrame_messageEntries};

// Factory used by MFC's document template to create the main window.
// 0x0041d2b0
CObject* __stdcall CMainFrame::CreateObject()
{
    return new CMainFrame;
}

// Returns CMainFrame's run-time class description.
// 0x0041d350
CRuntimeClass* CMainFrame::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CMainFrame::classCMainFrame;
}

// Returns CMainFrame's message table.
// 0x0041d370
const AFX_MSGMAP* CMainFrame::GetMessageMap() const
{
    return &CMainFrame::messageMap;
}

// Constructor: becomes g_mainFrame, with no applets known or open yet.
// 0x0041d380
CMainFrame::CMainFrame()
{
    g_mainFrame = this;
    m_appletCount = 0;
    m_openApplets = 0;
}

// Window creation: localises the menu titles, creates the toolbar and the status bar, docks the
// toolbar, and for ordinary players removes the three developer menus (the items at position 1
// of the menu bar, removed three times).
// 0x0041d6a0
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
        return -1;
    LocaliseMenu();
    if (!m_toolBar.Create(this))
        return -1;
    // 0x50008200 = WS_CHILD | WS_VISIBLE | CBRS_BOTTOM: a status bar along the bottom.
    if (!m_eventBar.Create(this, 0x50008200, AFX_IDW_STATUS_BAR))
        return -1;
    m_eventBar.InitPanes();
    m_toolBar.EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM);
    EnableDocking(CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM);
    DockControlBar(&m_toolBar);
    if (!g_app->m_privileges) {
        CMenu* menu = CMenu::FromHandle(::GetMenu(m_hWnd));
        ::RemoveMenu(menu->m_hMenu, 1, MF_BYPOSITION);
        ::RemoveMenu(menu->m_hMenu, 1, MF_BYPOSITION);
        ::RemoveMenu(menu->m_hMenu, 1, MF_BYPOSITION);
    }
    return 0;
}

// Before the window is created: restores its last position and size from the registry (default
// 640 x 480 at the top left), falling back to the default if the saved position is off-screen.
// 0x0041d790
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    RECT rect = {0, 0, 640, 480};
    g_registry.GetRect(FALSE, "WindowPosn", &rect, rect);
    if (rect.left >= GetSystemMetrics(SM_CXFULLSCREEN) || rect.top >= GetSystemMetrics(SM_CYFULLSCREEN))
        ::SetRect(&rect, 0, 0, 640, 480);
    cs.x = rect.left;
    cs.y = rect.top;
    cs.style = WS_OVERLAPPEDWINDOW;
    cs.cx = rect.right - rect.left;
    cs.cy = rect.bottom - rect.top;
    return CFrameWnd::PreCreateWindow(cs);
}

// Status-bar help text for a menu item: applet commands use the prompt text from the applet table,
// everything else uses MFC's normal string-table lookup.
// 0x0041d850
void CMainFrame::GetMessageString(UINT nID, CString& rMessage) const
{
    if (nID >= 0x8086 && nID < 0x8086 + 20) {
        rMessage = m_applets[nID - 0x8086].m_prompt;
        return;
    }
    CFrameWnd::GetMessageString(nID, rMessage);
}

// Stores a state value for the applet with the given name (the CAOS command TOOL uses it).
// 0x0041d8a0
void CMainFrame::SetAppletState(const char* name, BYTE state)
{
    for (int i = 0; i < m_appletCount; i++) {
        if (strcmp(m_applets[i].m_name, name) == 0) {
            m_applets[i].m_state = state;
            return;
        }
    }
}

// An applet command: closes the applet if it is open, otherwise starts it via OLE. When the slot-9
// applet starts, it is sent anything that was queued for it while it was closed.
// 0x0041d920
void CMainFrame::OnApplet(UINT nID)
{
    int slot = nID - 0x8086;
    if (m_applets[slot].m_dispatch.m_lpDispatch != NULL) {
        CloseApplet(slot);
    } else {
        ConnectApplet(NULL, 0, slot);
        if (slot == 9) {
            g_doc->NotifyList54();
        }
    }
    InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
}

// Enables / ticks the applet commands. An open applet is always ticked. No more than 4 can be open
// at once. Slot 0 (0x8086, probably the Hatchery, which adds a creature) needs a running world with
// at most 7 creatures; slots 6, 8 and 9 (0x808c, 0x808e, 0x808f) only need a running world; every
// other applet needs a live selected creature.
// 0x0041d990
void CMainFrame::OnUpdateApplet(CCmdUI* pCmdUI)
{
    int nID = pCmdUI->m_nID;
    BOOL open = m_applets[nID - 0x8086].m_dispatch.m_lpDispatch != NULL;
    pCmdUI->SetCheck(open);
    if (m_openApplets > 3 && !open) {
        pCmdUI->Enable(FALSE);
        return;
    }
    if (nID == 0x8086) {
        BOOL enable = TRUE;
        if (g_0043a15c != 0 || g_population.m_nSize > 7) {
            enable = FALSE;
        }
        pCmdUI->Enable(enable);
        return;
    }
    if (nID == 0x808e || nID == 0x808f || nID == 0x808c) {
        pCmdUI->Enable(g_0043a15c == 0);
        return;
    }
    BOOL enable = TRUE;
    if (g_pointer == NULL || g_0043a15c != 0 || ((Creature*)g_pointer)->m_dead != 0) {
        enable = FALSE;
    }
    pCmdUI->Enable(enable);
}

// Palette messages from Windows (256-colour displays) are passed on to the view.
// 0x0041da80
BOOL CMainFrame::OnQueryNewPalette()
{
    return g_view->OnQueryNewPalette();
}

// 0x0041da90
void CMainFrame::OnPaletteChanged(CWnd* pFocusWnd)
{
    CFrameWnd::OnPaletteChanged(pFocusWnd);
    if (pFocusWnd != this) {
        g_view->OnPaletteChanged(pFocusWnd);
    }
}

// Closing the window: saves its position (unless minimised) before MFC closes the document and quits.
// 0x0041dac0
void CMainFrame::OnClose()
{
    if (!::IsIconic(m_hWnd))
    {
        RECT rect;
        ::GetWindowRect(m_hWnd, &rect);
        g_registry.SetRect(FALSE, "WindowPosn", rect);
    }
    CFrameWnd::OnClose();
}

// Windows asks how large the window may be. For ordinary players with smooth scrolling on, the
// window may not grow beyond the maximum view size plus the frame's borders, menus and bars
// (smooth scrolling of a big view would be too slow). While minimised, the next request is skipped.
// 0x0041db20
void CMainFrame::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    Default();

    if (g_view != NULL && g_view->m_worldWnd != NULL)
    {
        CWorldWnd* world = g_view->m_worldWnd;

        if (g_skipMinMaxInfo != 0)
        {
            g_skipMinMaxInfo = 0;
            return;
        }

        if (::IsIconic(m_hWnd))
        {
            g_skipMinMaxInfo = g_skipMinMaxInfo + 1;
            return;
        }

        if (g_app->m_privileges == 0 && world->m_smoothScrolling != 0)
        {
            int cx = world->m_maxViewSize.cx;
            int cy = world->m_maxViewSize.cy;
            RECT frame;
            RECT view;

            GetWindowRect(&frame);
            g_view->GetWindowRect(&view);

            // (cx - view width) + frame width: the largest view plus everything around it.
            lpMMI->ptMaxTrackSize.x = ((cx - frame.left) - view.right) + frame.right + view.left;
            lpMMI->ptMaxTrackSize.y = ((cy - frame.top) - view.bottom) + frame.bottom + view.top;
        }
    }
}

// The world timer fired: run one tick of the world. The timer id is not checked.
// 0x0041dc10
void CMainFrame::OnTimer(UINT nIDEvent)
{
    g_doc->Tick();
}

// Developer command: the selected creature instantly learns every word.
// 0x0041e310
void CMainFrame::OnLearnAllWords()
{
    // REVIEW-BUG R-GD-30: g_pointer is not checked and the command has no update handler, so it is
    // always enabled; with no creature selected this calls through a NULL pointer.
    ((Creature*)g_pointer)->LearnAllWords();
}

// MFC shows the window: after that, build the Creatures menu and the Favourite Places menu.
// 0x0041e320
void CMainFrame::ActivateFrame(int nCmdShow)
{
    CFrameWnd::ActivateFrame(nCmdShow);
    UpdateCreatureMenu();
    g_doc->BuildFavouriteMenu();
}

// Rebuilds the Creatures menu: finds it by its (localised) title, removes all but the first item,
// refills g_population with every live norn (family 4, genus 1; Grendels and Ettins are not
// listed), and adds one item per norn: name plus "(male)", "(female)" or "(dead)". If there are
// none, the first item becomes the "no creatures" text. Returns FALSE if any menu call fails.
// 0x0041e350
BOOL CMainFrame::UpdateCreatureMenu()
{
    // Ordinal_1035 = AfxGetModuleState(); inline AfxGetApp() reads
    // AFX_MODULE_STATE::m_pCurrentWinApp (+4), then CWinApp::m_pMainWnd (+0x20).
    CWnd* mainWnd = AfxGetApp()->m_pMainWnd;
    if (mainWnd == NULL)
        return FALSE;

    CMenu* menu = CMenu::FromHandle(::GetMenu(mainWnd->m_hWnd));
    if (menu == NULL)
        return FALSE;

    UINT pos = 0;
    BOOL found = FALSE;
    CString title;
    title.LoadString(0xef29);

    if (::GetMenuItemCount(menu->m_hMenu) != 0)
    {
        do
        {
            char text[64];
            ::GetMenuStringA(menu->m_hMenu, pos, text, 63, MF_BYPOSITION);
            if (strcmp(text, title) == 0)   // inlined byte-pair compare in the binary
            {
                found = TRUE;
                break;
            }
            pos++;
        } while (pos < (UINT)::GetMenuItemCount(menu->m_hMenu));
    }

    if (!found)
        return FALSE;

    CMenu* sub = CMenu::FromHandle(::GetSubMenu(menu->m_hMenu, pos));
    if (sub == NULL)
        return FALSE;

    // Keep item 0 (it is modified in place below, so the menu is never empty).
    while ((UINT)::GetMenuItemCount(sub->m_hMenu) > 1)
    {
        if (!::DeleteMenu(sub->m_hMenu, 1, MF_BYPOSITION))
            return FALSE;
    }

    g_population.RemoveAll();   // Ordinal_5439 SetSize(0, -1)
    for (int i = 0; i < g_creatures.GetSize(); i++)
    {
        Object* object = (Object*)g_creatures[i];
        // m_classifier +0x04, m_alive +0x47
        if ((object->m_classifier & 0xffff0000) == 0x04010000 && object->m_alive)
            g_population.Add(object);   // Ordinal_5191 SetAtGrow
    }

    ::InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);

    if (g_population.GetSize() == 0)
    {
        CString none;
        none.LoadString(0x8024);
        if (!::ModifyMenuA(sub->m_hMenu, 0, MF_BYPOSITION, 0x8023, none))
            return FALSE;
    }
    else
    {
        for (int i = 0; i < g_population.GetSize(); i++)
        {
            Creature* creature = (Creature*)g_population[i];
            // QUIRK-3 (ORIGINAL BUG, kept): m_menuId is stored for every live norn, also past the 13 ids (0x8014..0x8020) that get a
            // menu item below, so norn 14 on carries an id (0x8021 on; 0x8023 is also the "none" item's id) without an item.
            creature->m_menuId = 0x8014 + i;   // +0x82f, stored unconditionally
            if ((UINT)(0x8014 + i) < 0x8021)
            {
                // m_register.m_strings[1] at +0x807 (CString), passed as LPCSTR to CString(LPCSTR) (MFC40 ordinal 483)
                CString text((LPCSTR)creature->m_register.m_strings[1]);  // xpvalidate F08: the original pushes m_pchData and calls CString(LPCSTR) (MFC40 #483)
                CString label;
                // m_dead +0x2b78, m_sex +0x2b6f
                label.LoadString(creature->m_dead ? 0x8092 : (creature->m_sex == 1 ? 0x8091 : 0x8090));
                text += " ";     // Ordinal_836
                text += label;   // Ordinal_834
                BOOL ok;
                if (i == 0)
                    ok = ::ModifyMenuA(sub->m_hMenu, 0, MF_BYPOSITION, creature->m_menuId, text);
                else
                    ok = ::AppendMenuA(sub->m_hMenu, MF_STRING, creature->m_menuId, text);
                if (!ok)
                    return FALSE;
            }
        }
    }

    ::DrawMenuBar(mainWnd->m_hWnd);
    return TRUE;
}

// Sets the window title to "Creatures - <name of the selected creature>", or just "Creatures".
// 0x0041e730
void CMainFrame::UpdateTitle()
{
    CString title("Creatures");
    if (g_pointer != 0) {
        char name[256];
        strcpy(name, ((Creature*)g_pointer)->m_register.m_strings[1]);
        title += " - ";
        title += name;
    }
    SetWindowText(title);
}

// The menu resource has placeholder titles (_IDS_CAMERA_MENU_, _IDS_NORNS_MENU_, _IDS_TOOLS_MENU_);
// this replaces them with the matching strings from the string table, so the menus show in the
// player's language. Complains if not all three are found.
// 0x0041e7f0
void CMainFrame::LocaliseMenu()
{
    CMenu* menu = CMenu::FromHandle(::GetMenu(m_hWnd));
    if (!menu) {
        AfxMessageBox("Creatures could not find root menu.\n", MB_ICONEXCLAMATION, 0);
        // As in SFCDoc::BuildFavouriteMenu (see R-GD-07), this build's exit stub returns, and the
        // NULL menu would then be used below.
        Exit_004ead0c(1);
    }

    CString text;
    CString title;
    int found = 0;

    if (::GetMenuItemCount(menu->m_hMenu) != 0) {
        UINT i = 0;
        do {
            ::GetMenuStringA(menu->m_hMenu, i, text.GetBuffer(256), 256, MF_BYPOSITION);
            text.ReleaseBuffer(-1);

            if (_mbscmp((const unsigned char*)(LPCSTR)text, (const unsigned char*)"_IDS_CAMERA_MENU_") == 0) {
                found++;
                title.LoadString(0xef27);
                ::ModifyMenuA(menu->m_hMenu, i, MF_BYPOSITION, 0, title);
            }
            if (_mbscmp((const unsigned char*)(LPCSTR)text, (const unsigned char*)"_IDS_NORNS_MENU_") == 0) {
                found++;
                title.LoadString(0xef29);
                ::ModifyMenuA(menu->m_hMenu, i, MF_BYPOSITION, 0, title);
            }
            if (_mbscmp((const unsigned char*)(LPCSTR)text, (const unsigned char*)"_IDS_TOOLS_MENU_") == 0) {
                found++;
                title.LoadString(0xef28);
                ::ModifyMenuA(menu->m_hMenu, i, MF_BYPOSITION, 0, title);
            }
            if (found == 3)
                return;
            i++;
        } while (i < (UINT)::GetMenuItemCount(menu->m_hMenu));
    }

    if (found < 3) {
        AfxMessageBox("Creatures failed to localise all menu items.\nThis version does not support your Window's language.\nContact CyberLife Technology Limited for information on supported languages.", MB_ICONEXCLAMATION, 0);
    }
}
