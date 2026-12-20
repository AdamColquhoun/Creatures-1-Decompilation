// ---- Overview (plain English) ----
// The birth certificate page's code. When the page is first shown it copies the norn's register
// record, loads the background picture and writes the texts straight into the picture's pixels
// (through a memory device context), so they are drawn with it from then on.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") birth certificate page CCertificatePage (reconstruction; queue 17, tick 17 prep
// 2026-12-11; scaffold: every hooked member starts as the placeholder body, the reference bodies are in refs/certificatepage/ref.cpp).
// Class declaration, users and layout: src/certificatepage.h. IMPLEMENT_DYNCREATE(CCertificatePage, CPropertyPage) and its
// message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code, not reconstructed as source: 0x0040c5d0
// _GetBaseClass and 0x0040c610 _GetBaseMessageMap (the static functions below), 0x0040c5e0 / 0x0040c5f0 the AFX_CLASSINIT initializer
// (static object 0x0041292c), 0x0040c770 the scalar deleting destructor, the EH funclets 0x0040c5c5 (CreateObject: CObject::operator
// delete copy 0x004022a0), 0x0040c6f5 / 0x0040c703 / 0x0040c711 / 0x0040c71f / 0x0040c72d / 0x0040c745 / 0x0040c75d (constructor: ~CWnd
// and ~CStatic of m_frame, ~CWeightFont m_font, ~CDIBStatic m_picture, the eh vector destructor of m_strings (with the element size 10:
// ORIGINAL QUIRK of the compiler, see the header), ~CString m_title, ~CPropertyPage), 0x0040c805 / 0x0040c813 / 0x0040c821 / 0x0040c82f
// / 0x0040c847 / 0x0040c85f (destructor: ~CStatic m_frame, ~CWeightFont m_font, ~CDIBStatic m_picture, m_strings' eh vector destructor,
// ~CString m_title, ~CPropertyPage), 0x0040ce69 .. 0x0040cec3 (DrawCertificate: its nine local CStrings, ~CClientDC, ~CDC). The base
// handlers are MFC 4.0's afxwin.inl inlines: CWnd::OnCreate / OnDestroy / OnPaint = Default() (MFC40 2081; OnPaint 0x0040ca10 is the
// single `jmp CWnd::Default`), OnKillActive / OnSetActive the single jmp to the CPropertyPage base (MFC40 4205 / 4429); CWnd::GetClientRect,
// CDC::CreateCompatibleDC (Attach(::CreateCompatibleDC(pDC->m_hDC))), CDC::TextOut(x, y, const CString&) (the virtual TextOut, CDC
// vtable +0x64, with the string's length) and CString's operator== / operator[] are inlines too. ORIGINAL BUGs and QUIRKs: see the header
// (DecodeMoniker's uninitialised sscanf target, modelled as the value the emulator leaves there; OnInitDialog's unchecked FindRecord).
#include <windows.h>
#include <stdio.h>
#include "certificatepage.h"
#include "ownersheet.h"

#ifndef FF_ROMAN
#define FF_ROMAN 0x10  // wingdi.h (not in behavior-test/fake_win/windows.h)
#endif

// RE_CLASS(CCertificatePage)
// RE_HOOK(CreateObject, 0x0040c560)
// RE_HOOK(GetRuntimeClass, 0x0040c600)
// RE_HOOK(GetMessageMap, 0x0040c620)
// RE_HOOK(CCertificatePage, 0x0040c630)
// RE_HOOK(~CCertificatePage, 0x0040c790)
// RE_HOOK(DoDataExchange, 0x0040c870)
// RE_HOOK(OnCreate, 0x0040c890)
// RE_HOOK(OnDestroy, 0x0040c900)
// RE_HOOK(OnSetFont, 0x0040c930)
// RE_HOOK(OnInitDialog, 0x0040c940)
// RE_HOOK(OnPaint, 0x0040ca10)
// RE_HOOK(OnPaletteChanged, 0x0040ca20)
// RE_HOOK(OnQueryNewPalette, 0x0040ca30)
// RE_HOOK(Setup, 0x0040ca40)
// RE_HOOK(DrawCertificate, 0x0040ca90)
// RE_HOOK(DecodeMoniker, 0x0040ced0)
// RE_HOOK(OnKillActive, 0x0040cf10)
// RE_HOOK(OnSetActive, 0x0040cf20)
// RE_HOOK(PostNcDestroy, 0x0040cf30)
// RE_HOOK(OnCmdClose, 0x0040cf50)

// MFC helper: tells the runtime-class system that the page derives from CPropertyPage.
static CRuntimeClass* __stdcall CCertificatePage_GetBaseClass()  // 0x0040c5d0
{
    return RUNTIME_CLASS(CPropertyPage);  // MFC40 data ordinal 1662 (inferred; IAT 0x00413698)
}

const CRuntimeClass CCertificatePage::classCCertificatePage = {
    "CCertificatePage", sizeof(CCertificatePage), 0xFFFF, &CCertificatePage::CreateObject, &CCertificatePage_GetBaseClass, NULL};  // 0x00412748 ("CCertificatePage" 0x00412730)
static const AFX_CLASSINIT _init_CCertificatePage(RUNTIME_CLASS(CCertificatePage));  // 0x0041292c

// MFC helper: the message map to search after this class's own one.
static const AFX_MSGMAP* __stdcall CCertificatePage_GetBaseMessageMap()  // 0x0040c610
{
    return &CPropertyPage::messageMap;  // MFC40 data ordinal 3745 (inferred; IAT 0x0041369c)
}

// Which Windows messages and buttons this page handles.
// message map 0x0040f3c8 (entries 0x0040f3d0): ON_WM_CREATE, ON_WM_DESTROY, ON_WM_PAINT, ON_WM_PALETTECHANGED, ON_WM_QUERYNEWPALETTE,
// ON_COMMAND(0x45c "Close", OnCmdClose)
static const AFX_MSGMAP_ENTRY CCertificatePage_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CCertificatePage::OnCreate},
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCertificatePage::OnDestroy},
    {WM_PAINT, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCertificatePage::OnPaint},
    {WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, (AFX_PMSG)(void (CCmdTarget::*)(CWnd*))&CCertificatePage::OnPaletteChanged},
    {WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, (AFX_PMSG)(BOOL (CCmdTarget::*)())&CCertificatePage::OnQueryNewPalette},
    {WM_COMMAND, CN_COMMAND, 0x45c, 0x45c, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CCertificatePage::OnCmdClose},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CCertificatePage::messageMap = {&CCertificatePage_GetBaseMessageMap, CCertificatePage_messageEntries};

// MFC factory function (the class is DYNCREATE).
// 0x0040c560
CObject* __stdcall CCertificatePage::CreateObject()
{
    return new CCertificatePage;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x0040c600
CRuntimeClass* CCertificatePage::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CCertificatePage::classCCertificatePage;
}

// MFC boilerplate: returns this class's message map.
// 0x0040c620
const AFX_MSGMAP* CCertificatePage::GetMessageMap() const
{
    return &CCertificatePage::messageMap;
}

// Builds the page from dialog template 141.
// 0x0040c630
CCertificatePage::CCertificatePage() : CPropertyPage(CCertificatePage::IDD)
{
    m_pSheet = NULL;
    m_pFont = NULL;
}

// Nothing to do: the members clean themselves up.
// 0x0040c790
CCertificatePage::~CCertificatePage()
{
}

// Binds the frame control (the area the picture is placed in) to m_frame.
// 0x0040c870
void CCertificatePage::DoDataExchange(CDataExchange* pDX)
{
    DDX_Control(pDX, 0x451, m_frame);
}

// WM_CREATE: needs its sheet; creates the certificate's text font (15 pixels high, bold, a
// variable-pitch serif "roman" face). Returning -1 aborts the page.
// 0x0040c890
int CCertificatePage::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (m_pSheet == NULL)
        return -1;
    if (Default() == -1)
        return -1;
    if (m_pFont != NULL)
        SendMessage(WM_SETFONT, (WPARAM)m_pFont->m_hObject, TRUE);
    // Arguments: height 15, weight 4 (bold, see CWeightFont), style 1, pitch, family, no face name.
    if (!m_font.Create(15, 4, 1, VARIABLE_PITCH, FF_ROMAN, NULL))
        return -1;
    return 0;
}

// WM_DESTROY: forget the shown texts.
// 0x0040c900
void CCertificatePage::OnDestroy()
{
    for (int i = 0; i < 10; i++)
        m_strings[i].Empty();
    Default();
}

// The dialog asked for a font: use m_pFont instead (never set in this kit, so NULL).
// 0x0040c930
void CCertificatePage::OnSetFont(CFont* pFont)
{
    CPropertyPage::OnSetFont(m_pFont);
}

// The page's window is first shown: pick the record to show, copy its ten strings, create the
// picture control inside the frame and print the texts onto it.
// 0x0040c940
BOOL CCertificatePage::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    // Normally the record is the sheet's m_register (the selected creature's register as last read
    // from the game). If that is still empty, the kit's stored record of the selected moniker is used.
    CCreatureRegister* record = &m_pSheet->m_register;
    m_strings[0].operator=(record->m_strings[0]);
    if (_mbscmp((const unsigned char*)(LPCSTR)m_strings[0], (const unsigned char*)"") == 0)
        // ORIGINAL BUG (see header): FindRecord returns NULL for an unregistered moniker, and the loop
        // below then reads through a NULL pointer.
        record = m_pSheet->FindRecord(m_pSheet->ReadMoniker());

    for (int i = 0; i < 10; i++)
        m_strings[i].operator=(record->m_strings[i]);

    RECT rect;
    m_frame.GetClientRect(&rect);
    // Style 1 = centre the picture in the frame.
    m_picture.Create(&m_frame, rect, "birth.bmp", 0x474, 1, NULL);

    DrawCertificate();
    return TRUE;
}

// WM_PAINT: default painting (the picture control paints itself).
// 0x0040ca10
void CCertificatePage::OnPaint()
{
    Default();
}

// Another window changed the palette: realize the picture's palette again.
// 0x0040ca20
void CCertificatePage::OnPaletteChanged(CWnd* pFocusWnd)
{
    if (pFocusWnd != this)
        OnQueryNewPalette();
}

// The page gets focus: let the picture realize its palette.
// 0x0040ca30
BOOL CCertificatePage::OnQueryNewPalette()
{
    return m_picture.OnQueryNewPalette();
}

// Called by the sheet before the page is added: remember the sheet and set the tab title.
// 0x0040ca40
BOOL CCertificatePage::Setup(COwnerSheet* sheet, LPCSTR title)
{
    m_pSheet = sheet;
    m_title = title;
    m_psp.pszTitle = m_title;
    m_psp.dwFlags |= PSP_USETITLE;
    m_psp.hIcon = NULL;
    m_psp.dwFlags |= PSP_USEHICON;
    return TRUE;
}

// Prints the certificate texts into the picture's bitmap: name at (90,116), the parents at
// (90,141) and (90,165), the date at (90,188) and the time at (90,258) (pixel positions on
// birth.bmp). Always returns TRUE.
// 0x0040ca90
BOOL CCertificatePage::DrawCertificate()
{
    // A memory DC with the picture's bitmap selected into it: whatever is drawn here changes the
    // picture itself.
    CDC dc;
    CClientDC clientDC(this);
    dc.CreateCompatibleDC(&clientDC);
    HGDIOBJ oldBitmap = ::SelectObject(dc.m_hDC, m_picture.m_hBitmap);
    CFont* oldFont = dc.SelectObject(&m_font);
    dc.SetBkMode(TRANSPARENT);
    dc.TextOut(90, 116, m_strings[1]);

    // Register slots 2 and 3 hold the parents' monikers in hex. (The "father" / "mother" names are
    // the reconstruction's guesses; slot 3's name is printed on the first parent line.)
    LPCSTR father = m_strings[2];
    LPCSTR mother = m_strings[3];
    char moniker[32];
    // A moniker is four characters packed into 32 bits. Eggs that come with the game have parents
    // called "dad1".."dad6" (names of the game's built-in genome files), i.e. no real parents.
    DecodeMoniker(father, moniker);

    CString unregistered;
    unregistered.LoadString(0x6d);
    CString unknown1;
    unknown1.LoadString(0x71);
    CString unknown2;
    unknown2.LoadString(0x72);
    CString decoded(moniker);
    CString motherName;
    CString fatherName;

    // Uses | rather than ||, so all six comparisons are always made (harmless).
    if ((decoded == "dad5") | (decoded == "dad4") | (decoded == "dad3") |
        (decoded == "dad2") | (decoded == "dad1") | (decoded == "dad6"))
    {
        dc.TextOut(90, 141, unknown1);
        dc.TextOut(90, 165, unknown2);
    }
    else
    {
        // SelectRecord(..., FALSE) only checks that the register has the parent; nothing is shown.
        if (m_pSheet->SelectRecord(mother, FALSE))
        // ORIGINAL BUG (see header): GetRecordName returns a pointer into an already freed string.
            motherName = m_pSheet->GetRecordName(mother);
        else
            motherName = unregistered;

        if (m_pSheet->SelectRecord(father, FALSE))
            fatherName = m_pSheet->GetRecordName(father);
        else
            fatherName = unregistered;

        dc.TextOut(90, 141, motherName);
        dc.TextOut(90, 165, fatherName);
    }

    // Slot 4 is "HH:MM Mon DD YYYY". Characters 0..4 are moved into "time" and blanked in "date";
    // character 5 (the space) is blanked too, and TrimLeft leaves just the date part.
    CString date(m_strings[4]);
    CString time("     ");
    CString unused("    ");
    int i;
    for (i = 0; i < 5; i++)
    {
        time.SetAt(i, date[i]);
        date.SetAt(i, ' ');
    }
    date.SetAt(i, ' ');
    date.TrimLeft();
    dc.TextOut(90, 188, date);
    dc.TextOut(90, 258, time);

    dc.SelectObject(oldFont);
    if (oldBitmap != NULL)
        ::SelectObject(dc.m_hDC, oldBitmap);
    dc.DeleteDC();
    return TRUE;
}

// Turns a moniker in hex text into its four characters, lowest byte first, plus a terminating
// zero. For example "31646164" (the number 0x31646164) gives 'd','a','d','1' = "dad1".
// 0x0040ced0
void CCertificatePage::DecodeMoniker(LPCSTR hex, char* moniker)
{
    // The 0x5a is the reconstruction's stand-in for the original's uninitialised variable (header).
    DWORD value = 0x5a;
    sscanf(hex, "%lx", &value);
    int n = 4;
    do {
        *moniker = (char)value;
        moniker++;
        value >>= 8;
        n--;
    } while (n != 0);
    *moniker = 0;
}

// The page loses focus: default handling.
// 0x0040cf10
BOOL CCertificatePage::OnKillActive()
{
    return CPropertyPage::OnKillActive();
}

// The page becomes the visible tab: default handling.
// 0x0040cf20
BOOL CCertificatePage::OnSetActive()
{
    return CPropertyPage::OnSetActive();
}

// Called by the sheet when it removes the page: lets go of the font handle without deleting it
// (so the next OnCreate can create a fresh font in m_font; each round leaks one GDI font).
// 0x0040cf30
void CCertificatePage::PostNcDestroy()
{
    m_font.Detach();
    CPropertyPage::PostNcDestroy();
}

// The "Close" button: close the whole kit.
// 0x0040cf50
void CCertificatePage::OnCmdClose()
{
    m_pSheet->OnClose();
}
