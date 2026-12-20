// ---- Overview (plain English) ----
// Tip of the Day. On creation it opens tips.txt (in the current folder), jumps to
// where the last session stopped and reads the next tip. If tips.txt was changed
// since last time (its time stamp differs from the one stored in the registry) it
// starts again from the top. Lines that are blank or start with a space, a tab or
// ';' are skipped as comments. "Next Tip" reads the following tip, wrapping round
// at the end of the file. On closing it saves the file position, and on OK the
// state of the "show tips at start-up" box.
// Creatures.exe (Creatures 1) Tip of the Day dialog (reconstruction). Class declaration: src/tipdlg.h.
// The component gallery's tipdlg.cpp with the profile calls replaced by g_registry. Compiler-generated, not
// reconstructed as source: the scalar deleting destructor 0x004110b0, the EH funclets (0x0041107e-0x004110a3,
// 0x00411152, 0x00411167, 0x004114cd-0x00411517), the inline CWnd::OnTimer 0x004115f0 that ON_WM_TIMER names,
// CBrush's scalar deleting destructor 0x00411530 (vt_433c38) and the inline CBrush / CBitmap / CDC constructors.
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
#include <mbstring.h>
#include "tipdlg.h"
#include "registry.h"

// RE_CLASS(CTipDlg)
// RE_HOOK(CTipDlg, 0x00410ed0)
// RE_HOOK(~CTipDlg, 0x004110d0)
// RE_HOOK(DoDataExchange, 0x00411170)
// RE_HOOK(GetMessageMap, 0x004111b0)
// RE_HOOK(OnNextTip, 0x004111c0)
// RE_HOOK(GetNextTipString, 0x004111e0)
// RE_HOOK(OnCtlColor, 0x00411260)
// RE_HOOK(OnOK, 0x004112a0)
// RE_HOOK(OnInitDialog, 0x004112c0)
// RE_HOOK(OnPaint, 0x004112f0)

// Size of the buffer one tip line is read into (the code below writes 1000 directly).
#define MAX_BUFLEN 1000

// MFC plumbing: unhandled messages go on to the plain CDialog handlers.
static const AFX_MSGMAP* __stdcall CTipDlg_GetBaseMessageMap()  // 0x004111a0
{
    return &CDialog::messageMap;
}

// Message table: Next Tip button, control colours, painting, and a timer entry that
// just goes to the default CWnd handler.
// 0x00433ae8
static const AFX_MSGMAP_ENTRY CTipDlg_messageEntries[] = {
    {WM_COMMAND, BN_CLICKED, 0x3ea, 0x3ea, AfxSig_vv, (AFX_PMSG)&CTipDlg::OnNextTip},  // ON_BN_CLICKED(IDC_NEXTTIP)
    {WM_CTLCOLOR, 0, 0, 0, AfxSig_hDWw, (AFX_PMSG)(HBRUSH (CWnd::*)(CDC*, CWnd*, UINT))&CTipDlg::OnCtlColor},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)&CTipDlg::OnPaint},
    {WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(void (CWnd::*)(UINT))&CTipDlg::OnTimer},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CTipDlg::messageMap = {&CTipDlg_GetBaseMessageMap, CTipDlg_messageEntries};

// Loads the settings (show at start-up, saved file position), opens tips.txt and
// reads the first tip to show. Without tips.txt the text is string 0x6e (a "tips
// file does not exist" message) and Next Tip is disabled later in OnInitDialog.
// 0x00410ed0
CTipDlg::CTipDlg(CWnd* pParent) : CDialog(0x6a, pParent)
{
    m_bStartup = TRUE;
    g_registry.GetInt(FALSE, "TipStartup", &m_bStartup, TRUE);

    int filePos;
    g_registry.GetInt(FALSE, "TipFilePos", &filePos, 0);

    m_pStream = fopen("tips.txt", "r");
    if (m_pStream == NULL) {
        m_strTip.LoadString(0x6e);
    } else {
        struct _stat buf;
        _fstat(_fileno(m_pStream), &buf);

// The file's time stamp as text, e.g. "Fri Dec 20 14:05:00 1996", without the newline.
        CString strCurrentTime = ctime(&buf.st_ctime);
        strCurrentTime.TrimRight();

        CString strStoredTime;
        char stored[0x100];
        g_registry.GetString(FALSE, "TipTimeStamp", stored, 0x100, "NULL");
        strStoredTime = stored;

// The tips file has changed (or this is the first run): start from the first tip.
        if (strCurrentTime != strStoredTime) {
            filePos = 0;
            g_registry.SetString(FALSE, "TipTimeStamp", strCurrentTime);
        }

        if (fseek(m_pStream, filePos, SEEK_SET) != 0)
// Message 0x6f: in the stock sample, "Trouble reading the tips file".
            AfxMessageBox(0x6f, 0, (UINT)-1);
        else
            GetNextTipString(m_strTip);
    }
}

// Remembers where in tips.txt we stopped (just after the tip shown last), so the
// next run continues with the following tip; then closes the file.
// 0x004110d0
CTipDlg::~CTipDlg()
{
    if (m_pStream != NULL) {
        g_registry.SetInt(FALSE, "TipFilePos", ftell(m_pStream));
        fclose(m_pStream);
    }
}

// Connects the check box to m_bStartup and the text control to m_strTip.
// 0x00411170
void CTipDlg::DoDataExchange(CDataExchange* pDX)
{
    DDX_Check(pDX, 0x3e9, m_bStartup);
    DDX_Text(pDX, 0x3ec, m_strTip);
}

// MFC plumbing: returns this class's message table.
// 0x004111b0
const AFX_MSGMAP* CTipDlg::GetMessageMap() const
{
    return &CTipDlg::messageMap;
}

// "Next Tip" button: keeps the check box state, reads the next tip and shows it.
// 0x004111c0
void CTipDlg::OnNextTip()
{
    UpdateData(TRUE);
    GetNextTipString(m_strTip);
    UpdateData(FALSE);
}

// Reads lines from tips.txt into strNext until it finds one that does not start with
// a space, tab, newline or ';' (those are comment or blank lines). At the end of the
// file it goes back to the start and keeps looking. Lines over 999 characters are
// split. The kept line includes its newline.
// REVIEW-BUG R-GE-15: if tips.txt is empty or has only comment/blank lines, the loop
// never finds a tip and spins for ever, freezing the game at start-up (the same holds
// if the rewind keeps failing: the error box appears again and again).
// 0x004111e0
void CTipDlg::GetNextTipString(CString& strNext)
{
    BOOL bStop = FALSE;
    LPSTR lpsz = strNext.GetBuffer(1000);

    do {
        if (fgets(lpsz, 1000, m_pStream) == NULL) {
            if (fseek(m_pStream, 0, SEEK_SET) != 0)
                AfxMessageBox(0x6f, 0, (UINT)-1);
        } else {
            if (*lpsz != ' ' && *lpsz != '\t' && *lpsz != '\n' && *lpsz != ';')
                bStop = TRUE;
        }
    } while (!bStop);

    strNext.ReleaseBuffer();
}

// Paints the tip text control (id 0x3ec) on a white background; everything else as normal.
// 0x00411260
HBRUSH CTipDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (pWnd->GetDlgCtrlID() == 0x3ec) {
        return (HBRUSH)GetStockObject(WHITE_BRUSH);
    }
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

// OK button: closes the dialog and saves the "show tips at start-up" setting.
// (Cancel closes without saving that box.)
// 0x004112a0
void CTipDlg::OnOK()
{
    CDialog::OnOK();
    g_registry.SetInt(FALSE, "TipStartup", m_bStartup);
}

// Disables "Next Tip" when there is no tips file.
// 0x004112c0
BOOL CTipDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    if (m_pStream == NULL)
        GetDlgItem(0x3ea)->EnableWindow(FALSE);
    return TRUE;
}

// Draws the decoration: a white panel with the light bulb picture (bitmap 0x67) in
// its top-left corner and "Did you know..." (string 0x6d) beside it.
// 0x004112f0
void CTipDlg::OnPaint()
{
    CPaintDC dc(this);

    // the area of the big static control (the light bulb and "Did you know...")
    CWnd* pStatic = GetDlgItem(1000);
    CRect rect;
    pStatic->GetWindowRect(&rect);
    ScreenToClient(&rect);

    // a white background
    CBrush brush;
    brush.CreateStockObject(WHITE_BRUSH);
    dc.FillRect(rect, &brush);

    // the light bulb bitmap in the top left corner
    CBitmap bmp;
    bmp.LoadBitmap(0x67);
    BITMAP bmpInfo;
    bmp.GetBitmap(&bmpInfo);
    CDC dcTmp;
    dcTmp.CreateCompatibleDC(&dc);
    dcTmp.SelectObject(&bmp);
    rect.bottom = bmpInfo.bmHeight + rect.top;
    dc.BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &dcTmp, 0, 0, SRCCOPY);

    // "Did you know..." to the right of it
    CString strMessage;
    strMessage.LoadString(0x6d);
    rect.left += bmpInfo.bmWidth;
    dc.DrawText(strMessage, rect, DT_VCENTER | DT_SINGLELINE);
}
