// ---- Overview (plain English) ----
// The main toolbar: builds the buttons, places the speech drop-down box over the
// first button slot, gives it a bold Arial font, keeps the list of recent phrases
// (most recent first, at most 10) and saves/loads that list with the world.
// Creatures.exe (Creatures 1) main toolbar (reconstruction). Class declaration: src/mytoolbar.h.
// IMPLEMENT_SERIAL(MyToolBar, CToolBar, 1) expanded (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed as
// source: 0x0041dca0 / 0x0041dcb0 the AFX_CLASSINIT initializer (static object below), 0x0041dde0 scalar deleting
// destructor (the destructor is implicit), the compiler-generated out-of-line CFont destructors 0x0041e9b0 / 0x0041ea20,
// the compiler-generated CComboBox scalar deleting destructor 0x0041ea70 and the EH funclets.
#include <windows.h>
#include <string.h>
#include "mytoolbar.h"
#include "display.h"

// RE_CLASS(MyToolBar)
// RE_HOOK(CreateObject, 0x0041dc20)
// RE_HOOK(GetRuntimeClass, 0x0041dcc0)
// RE_HOOK(MyToolBar, 0x0041dcd0)
// RE_HOOK(Create, 0x0041de80)
// RE_HOOK(GetSpeechText, 0x0041e0c0)
// RE_HOOK(Serialize, 0x0041e170)

// MFC run-time type info: the base class of MyToolBar is CToolBar.
static CRuntimeClass* __stdcall MyToolBar_GetBaseClass()  // 0x0041dc90
{
    return RUNTIME_CLASS(CToolBar);
}

// Class descriptor MFC uses to recreate the toolbar by name (schema 1).
const CRuntimeClass MyToolBar::classMyToolBar = {"MyToolBar", sizeof(MyToolBar), 1, &MyToolBar::CreateObject, &MyToolBar_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_MyToolBar(RUNTIME_CLASS(MyToolBar));

// Factory used by MFC.
// 0x0041dc20
CObject* __stdcall MyToolBar::CreateObject()
{
    return new MyToolBar;
}

// Returns the class descriptor above.
// 0x0041dcc0
CRuntimeClass* MyToolBar::GetRuntimeClass() const
{
    return (CRuntimeClass*)&MyToolBar::classMyToolBar;
}

// Registers this as the one global toolbar, g_toolBar.
// 0x0041dcd0
MyToolBar::MyToolBar()
{
    g_toolBar = this;
}

// Creates the toolbar: 35 slots, all first made 10-pixel gaps, then the real
// buttons placed in some of them (id, style, picture number in bitmap 0x80):
//   0: 150-pixel gap where the speech box goes; 2: speak (0xe802); 4: context
//   help (0xe145); 6: the web site (0x8040); 8: play (0x8045); 9: pause (0x8046);
//   11: follow the selected creature (0x800f); 12: "which norn" (0x71);
//   13: the creature's eye window, an on/off button (0x8003).
// Slots 15..34 are given to the installed kits by LoadApplets. Then the combo box is
// created and its font chosen: bold 12-pixel Arial, or the system font on
// Far-Eastern (double-byte) Windows.
// 0x0041de80
BOOL MyToolBar::Create(CWnd* pParentWnd)
{
    // WS_CHILD | WS_VISIBLE | CBRS_ALIGN_TOP | CBRS_BORDER_BOTTOM | CBRS_FLYBY | CBRS_TOOLTIPS, AFX_IDW_TOOLBAR
    if (!CToolBar::Create(pParentWnd, 0x50002830, 0xe800) || !LoadBitmap(0x80) || !SetButtons(NULL, 35))
        return FALSE;
    for (int i = 0; i < 35; i++)
        SetButtonInfo(i, 0, TBBS_SEPARATOR, 10);
    SetButtonInfo(0, 0xe803, TBBS_SEPARATOR, 150);  // the combo box's place
    SetButtonInfo(2, 0xe802, TBBS_BUTTON, 0);
    SetButtonInfo(4, 0xe145, TBBS_BUTTON, 1);
    SetButtonInfo(6, 0x8040, TBBS_BUTTON, 19);
    SetButtonInfo(8, 0x8045, TBBS_BUTTON, 20);
    SetButtonInfo(9, 0x8046, TBBS_BUTTON, 21);
    SetButtonInfo(11, 0x800f, TBBS_BUTTON, 3);
    SetButtonInfo(12, 0x71, TBBS_BUTTON, 5);
    SetButtonInfo(13, 0x8003, TBBS_CHECKBOX, 4);
    LoadApplets();

    RECT rect;
    GetItemRect(0, &rect);
// The combo box's rectangle: the gap's width, and its drop-down list 100 pixels tall.
    rect.top = 3;
    rect.bottom = 103;
    // WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWN
    if (!m_comboBox.Create(0x10200002, rect, this, 0xe803))
        return FALSE;

    LOGFONT logFont;
    memset(&logFont, 0, sizeof(logFont));
    if (!GetSystemMetrics(SM_DBCSENABLED)) {
        logFont.lfHeight = -12;
        logFont.lfWeight = FW_BOLD;
        logFont.lfPitchAndFamily = VARIABLE_PITCH | FF_SWISS;
        lstrcpy(logFont.lfFaceName, "Arial");
// If the font can't be made, the box keeps its default font (still a success).
        if (!m_font.Attach(CreateFontIndirect(&logFont)))
            return TRUE;
        m_comboBox.SetFont(&m_font);
        return TRUE;
    }
    m_font.Attach(GetStockObject(SYSTEM_FONT));
    m_comboBox.SetFont(&m_font);
    return TRUE;
}

// Called when the player says something: returns the typed text and moves it to the
// top of the history list (removing an older copy), keeping at most 10 entries.
// 0x0041e0c0
void MyToolBar::GetSpeechText(CString& text)
{
    m_comboBox.GetWindowText(text);
    int index = m_comboBox.FindStringExact(0, text);
    if (index != CB_ERR)
        m_comboBox.DeleteString(index);
    m_comboBox.InsertString(0, text);
    m_comboBox.SetCurSel(0);
    if (m_comboBox.GetCount() > 10)
        m_comboBox.DeleteString(m_comboBox.GetCount() - 1);
}

// Save/load of the speech history. File layout: WORD count, then count MFC CStrings,
// most recent first. Raw combo box messages are used: 0x146 = CB_GETCOUNT,
// 0x14b = CB_RESETCONTENT, 0x143 = CB_ADDSTRING (adds at the end, so the loaded order
// is kept). The WORD is written/read with MFC's inline buffer code written out.
// 0x0041e170
void MyToolBar::Serialize(CArchive& ar)
{
    if (!(ar.m_nMode & CArchive::load)) {
        CString text;
        LRESULT count = SendMessageA(m_comboBox.m_hWnd, 0x146, 0, 0);
        if (ar.m_lpBufCur + 2 > ar.m_lpBufMax)
            ar.Flush();
        *(WORD*)ar.m_lpBufCur = (WORD)count;
        ar.m_lpBufCur += 2;
// (The count is asked again here and after every string; it does not change.)
        count = SendMessageA(m_comboBox.m_hWnd, 0x146, 0, 0);
        int i = 0;
        if (0 < count) {
            int next;
            do {
                next = i + 1;
                m_comboBox.GetLBText(i, text);
                ar << text;
                count = SendMessageA(m_comboBox.m_hWnd, 0x146, 0, 0);
                i = next;
            } while (next < count);
        }
    } else {
        CString text;
        SendMessageA(m_comboBox.m_hWnd, 0x14b, 0, 0);
        if (ar.m_lpBufCur + 2 > ar.m_lpBufMax)
            ar.FillBuffer(2 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        WORD count = *(WORD*)ar.m_lpBufCur;
        ar.m_lpBufCur += 2;
        for (; count != 0; count--) {
            ar >> text;
            SendMessageA(m_comboBox.m_hWnd, 0x143, 0, (LPARAM)(LPCSTR)text);
        }
    }
}
