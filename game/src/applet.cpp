// ---- Overview (plain English) ----
// The "applets" are the separate kit programs (Breeder's Kit, Health Kit, ...) that
// plug into the game. Each one is registered in the registry as "Tool0".."Tool19"
// with the text "OLE name|menu text|status prompt|toolbar image digit". At start-up
// LoadApplets adds each one to the kit menu and the toolbar. Choosing it connects
// to the kit through OLE automation (ConnectApplet); from then on the game sends it
// short event notifications (NotifyApplets, CScore::Notify, ...) such as "a creature
// was born" or "the selected creature changed". An event is a 32-bit number made
// of four bytes (GetAppletEvent). The CAOS command TOOL registers a new kit
// (InstallApplet) and APP: QUIT closes one (CloseApplet).
// Creatures.exe (Creatures 1) OLE applets (reconstruction): loading the applet slots from the registry, connecting one, the applet event code, the notification of every open
// applet and closing one. Declarations: src/display.h (GetAppletEvent, NotifyApplets) and src/mainframe.h (CloseApplet,
// the applet slots of CMainFrame). Free functions only.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "mainframe.h"
#include "display.h"
#include "registry.h"
#include "sfcapp.h"

// RE_HOOK(AppletDispatch::Notify, 0x00409ae0)
// RE_HOOK(LoadApplets, 0x00414510)
// RE_HOOK(ParseAppletEntry, 0x00414780)
// RE_HOOK(ConnectApplet, 0x00414810)
// RE_HOOK(GetAppletEvent, 0x00414a50)
// RE_HOOK(NotifyApplets, 0x00414a80)
// RE_HOOK(CloseApplet, 0x00414b00)
// RE_HOOK(InstallApplet, 0x004142b0)

// Registry value name template for InstallApplet; the '#' becomes the slot digit.
char g_toolKey[] = "Tool#";  // 0x004393fc

// Sends one notification to a connected kit: calls method number 1 of its OLE
// automation interface with two VARIANT arguments (the event code and a value) and
// returns the kit's TRUE/FALSE answer.
// 0x00409ae0
long AppletDispatch::Notify(AppletArg* event, AppletArg* argument)
{
    long result;
    InvokeHelper(1, DISPATCH_METHOD, VT_BOOL, &result, (const BYTE*)(VTS_PVARIANT VTS_PVARIANT), event, argument);
    return result;
}

// Start-up (called from MyToolBar::Create, and after TOOL): finds the kit menu in
// the main menu by its title (string 0xef28), then for each registry value
// Tool0..Tool19 that can be read and parsed, fills applet slot i, sets toolbar
// button 15 + i to that kit's picture and adds a menu item with command 0x8086 + i.
// REVIEW-QUIRK R-GE-09: m_appletCount is never updated here (or anywhere else; the
// frame's constructor sets it to 0), so CMainFrame::SetAppletState, which loops up to
// m_appletCount, never finds any kit: the state that TOOL sets is never stored.
// 0x00414510
void LoadApplets()
{
    AppletSlot entry;
    CMenu* menu = CMenu::FromHandle(GetMenu(g_mainFrame->m_hWnd));
    CString appletMenu;
    appletMenu.LoadString(0xef28);
    // the main menu's applet submenu is the item named by string 0xef28
    CMenu* applets = NULL;
    for (UINT item = 0; item < (UINT)GetMenuItemCount(menu->m_hMenu); item++) {
        char text[64];
        GetMenuString(menu->m_hMenu, item, text, 63, MF_BYPOSITION);
        if (strcmp(text, appletMenu) == 0) {
            applets = CMenu::FromHandle(GetSubMenu(menu->m_hMenu, item));
            break;
        }
    }
    if (applets == NULL)
        return;
// 20 applet slots (Tool0 .. Tool19).
    for (int i = 0; i < 20; i++) {
        char key[64];
        char value[64];
        wsprintf(key, "%s%d", "Tool", i);
// Reads the value as text, at most 64 bytes, from the user key.
        if (g_registry.Query(FALSE, key, (BYTE*)value, 64) && ParseAppletEntry(value, &entry)) {
            // QUIRK-9 (round 2, 2026-12-20): the whole slot is copied, so the bytes of `entry` past each string's
            // terminator (stack left-overs: ParseAppletEntry only strcpys) land in m_applets; the original's field copy
            // loops 0x00414693-0x004146c8 copy 0x20 / 0x20 / 0x64 bytes each (traces r2a seq 149 / 152 InstallApplet)
            g_mainFrame->m_applets[i] = entry;
            g_toolBar->SetButtonInfo(i + 15, 0x8086 + i, TBBS_BUTTON, (char)entry.m_image - '0');
            AppendMenu(applets->m_hMenu, MF_STRING, 0x8086 + i, entry.m_menuText);
        }
    }
    InvalidateRect(g_toolBar->m_hWnd, NULL, TRUE);
}

// Splits "name|menu text|prompt|image" at the '|' characters into the slot's
// fields (cutting the input string in place). The image field is one digit; adding
// 6 turns '0'..'9' into the character whose code minus '0' is toolbar image 6..15
// (images 0..5 are the game's own buttons). Always returns TRUE.
// REVIEW-BUG R-GE-08: nothing limits the number or length of the fields. A value
// with more than four '|' parts writes through fields[4], past the end of the
// 4-entry array (a garbage pointer on the stack). A long part overflows its field:
// the last part, copied into the 1-byte m_image, runs over m_state and then the
// OLE pointer m_dispatch. A value with fewer than four parts leaves m_image as
// stack garbage. A bad registry entry can therefore crash the game at start-up.
// 0x00414780
BOOL ParseAppletEntry(char* text, AppletSlot* entry)
{
    char* fields[4];
    fields[0] = entry->m_name;
    fields[1] = entry->m_menuText;
    fields[2] = entry->m_prompt;
    fields[3] = (char*)&entry->m_image;
    char** field = fields;

    while (text != NULL) {
        char* bar = strchr(text, '|');
        if (bar != NULL) {
            *bar = 0;
        }
        strcpy(*field++, text);
        if (bar == NULL) {
            break;
        }
        text = bar + 1;
    }

    *(char*)&entry->m_image += 6;
    return TRUE;
}

// Opens a kit. With program == NULL (the only way the game calls it): connects to
// the kit named in slot `slot` through OLE (CreateDispatch from its name), then
// sends it event 1/3/slot ("you have been opened as slot n"). If that works, counts
// it as open and redraws the toolbar so its button shows as pressed. Returns TRUE
// on success.
// With a program file name instead, it starts that program from the Programs folder
// (folder 7) with ShellExecute and counts it as open without any OLE link.
// REVIEW-QUIRK R-GE-10: no caller passes a program name, so that second branch is
// dead code. Had it been used, the ShellExecute result is not checked and the
// program would count as open for ever, since CloseApplet is never called for it.
// 0x00414810
int ConnectApplet(const char* program, int unused, int slot)
{
    if (program == NULL) {
        COleException error;
        AppletSlot* applet = &g_mainFrame->m_applets[slot];
        if (!applet->m_dispatch.CreateDispatch(applet->m_name, &error)) {
            if (!error.ReportError())
                AfxMessageBox("Can not communicate with application", MB_OK, 0);
            return FALSE;
        }
        AppletArg event;
        AppletArg argument;
        event.m_value = GetAppletEvent(1, 3, slot, 0);
        argument.m_value = 0;
        event.m_type = VT_I4;
        argument.m_type = VT_I4;
// REVIEW-QUIRK R-GE-11: when the kit answers FALSE, the OLE link stays connected
// (m_lpDispatch is set, so the menu and toolbar show the kit as open) but it is
// not counted in m_openApplets. Closing it later subtracts one anyway, so the
// open count can drift and even go below zero.
        if (!applet->m_dispatch.Notify(&event, &argument))
            return FALSE;
        g_mainFrame->m_openApplets++;
        InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
        return TRUE;
    }
    char directory[128];
    char path[128];
    CFileStatus status;
    g_app->CopyPath(7, directory, FALSE);
    strcpy(path, directory);
    strcat(path, program);
    if (!CFile::GetStatus(path, status))
        return FALSE;
    ShellExecute(g_mainFrame->m_hWnd, NULL, path, "", directory, SW_SHOW);
    g_mainFrame->m_openApplets++;
    InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
    return TRUE;
}

// Packs four small numbers into one event code, one byte each: a in the lowest
// byte, then b, c, d. a is the event class (1 = applet / score events, 2 = world
// events), b the event type.
// 0x00414a50
long GetAppletEvent(int a, int b, int c, int d)
{
    // one byte each, low to high
    return (BYTE)a | ((BYTE)b << 8) | ((BYTE)c << 16) | ((DWORD)(BYTE)d << 24);
}

// Sends the same event code (value argument 0) to every kit that is currently open.
// 0x00414a80
void NotifyApplets(int a, int b, int c, int d)
{
    AppletArg event;
    AppletArg argument;
    event.m_value = GetAppletEvent(a, b, c, d);
    argument.m_value = 0;
    event.m_type = VT_I4;
    argument.m_type = VT_I4;
    for (int i = 0; i < 20; i++) {
        if (g_mainFrame->m_applets[i].m_dispatch.m_lpDispatch != NULL)
            g_mainFrame->m_applets[i].m_dispatch.Notify(&event, &argument);
    }
}

// Closes the kit in slot `slot`: drops the OLE link (releases the kit's automation
// object), counts one fewer open kit and redraws the toolbar.
// REVIEW-BUG R-GE-12: slot is not checked. The CAOS command APP: QUIT passes any
// number a script gives, so a value outside 0..19 touches memory outside the
// m_applets array. Also, m_openApplets goes down even when the slot was not open,
// so the "at most 4 open kits" limit in CMainFrame can be bypassed.
// 0x00414b00
BOOL CloseApplet(int slot)
{
    g_mainFrame->m_applets[slot].m_dispatch.ReleaseDispatch();
    g_mainFrame->m_openApplets--;
    InvalidateRect(g_toolBar->m_hWnd, NULL, FALSE);
    return TRUE;
}

// The CAOS command TOOL: registers a kit permanently. Gives up if 20 kits are
// already registered (registry value NumTools) or one with this name already sits
// in the slots. Otherwise writes the slot record as value "Tool<n>", increases
// NumTools and reloads the kit menu.
// REVIEW-BUG R-GE-07: the record is written as a raw 0xae-byte binary block, but
// LoadApplets reads "Tool<n>" as a '|' separated text of at most 64 bytes. The
// 174-byte value does not fit LoadApplets' buffer (RegQueryValueEx fails with "more
// data"), so a kit installed this way does not appear in the menu. And the slot
// digit is count + '0', so from the 11th kit on the name becomes "Tool:", "Tool;"
// and so on, which LoadApplets (which asks for "Tool10".."Tool19") never reads.
// 0x004142b0
void InstallApplet(char* name, char* a, char* b, int flag)
{
    // entry's AppletDispatch member is constructed here (Ordinal_392) and
    // destroyed on every exit path (FUN_00414463): both implicit.
    AppletSlot entry;
    int count;

    g_registry.GetInt(FALSE, "NumTools", &count, 0);
    if (count >= 20)
        return;

// Duplicate check against the names already loaded into slots 0..count-1.
    for (int i = 0; i < count; i++)
    {
        if (strcmp(g_mainFrame->m_applets[i].m_name, name) == 0)
            return;
    }

    // g_toolKey is "Tool#" at 0x004393fc, so [4] is DAT_00439400.
    g_toolKey[4] = (char)count + '0';

    strcpy(entry.m_name, name);
    strcpy(entry.m_menuText, a);
    strcpy(entry.m_prompt, b);
    entry.m_image = (BYTE)flag;
    entry.m_state = 0;

    // QUIRK-9: all 0xae bytes of `entry` go to the registry, including the stack left-overs past the strings
    g_registry.SetBinary(FALSE, g_toolKey, (const BYTE*)&entry, 0xae);
    g_registry.SetInt(FALSE, "NumTools", count + 1);
    LoadApplets();
}
