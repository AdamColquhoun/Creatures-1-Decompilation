// ---- Overview (plain English) ----
// The needle-gauge control (see gauge.h). OnCreate loads the dial / needle pictures and precomputes
// where the needle goes for each of the 256 possible values; SetValue then just looks the x position
// up and redraws the small area that changed.
//
// Queue 15 batch (2026-12-06, claude-cli / sonnet): every hooked member is a ReAgent candidate, installed and gated.
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") needle gauge control CGauge
// (reconstruction; queue 15, tick 15 prep 2026-12-06). A NEW class: every body written from BreedersKit.exe's disassembly
// (archive/match/verify_gauge_g15.py -> archive/logs/verify-gauge-bytes-g15.log); GetRuntimeClass / GetMessageMap and the macro frame
// (_GetBaseClass / _init / _GetBaseMessageMap / scalar deleting destructor) are Funeral Kit's CDIBStatic frame (0x00404e70..0x00404f8e)
// modulo relocated dwords, CreateObject is its CreateObject with the 0x484 block, LoadGaugeSprite has Score Kit's
// CScorePage::LoadScoreSprite shape (another exe: one of HealthKit.exe / ScoreKit.exe 0x004090c0: "Gauge.spr", the sprite through m_pSprite). The reference bodies are refs/gauge/ref.cpp. Class
// declaration: src/gauge.h.
// IMPLEMENT_DYNCREATE(CGauge, CDIBStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code,
// not reconstructed as source: 0x00406d20 _GetBaseClass and 0x00406d60 _GetBaseMessageMap (the static functions below; the message map
// 0x0040fa00's pfnGetBaseMap is 0x00406d60, it returns &CDIBStatic::messageMap 0x0040f5a0), 0x00406d30 / 0x00406d40 the AFX_CLASSINIT
// initializer (static object 0x00412848), 0x00406df0 the scalar deleting destructor, the EH funclets 0x00406d15 (CreateObject:
// CObject::operator delete copy 0x00402250), 0x00406de0 (constructor: ~CDIBStatic), 0x00406e57 (destructor: ~CDIBStatic), 0x00406efb
// (OnCreate: operator delete copy 0x00402250 of the new CPhasedSprite), 0x00407145 / 0x0040714d / 0x00407155 / 0x0040715d / 0x0040716f
// (LoadGaugeSprite: ~CArchive, the inline CFileException's ~CString / ~CException (copy 0x00403870), ~CFileException (copy 0x004039b0),
// ~CFile). The WM_CREATE entry points at CDIBStatic's vcall thunk 0x00405250 {+0xc0} (&CGauge::OnCreate of a virtual function).
// ORIGINAL QUIRK: OnCreate returns 1, not -1, when LoadSprites fails (the window is created with an unloaded sprite and an unset table).
// ORIGINAL BUG: SetValue rejects only value > 256 (signed compare): SetValue(256) reads m_ownsSprite (+0x480) as m_xTable[256], and a
// negative value reads the fields before the table (-1 m_drawnPos, -2 m_pos, -3..-6 m_needleRect.bottom / right / top / left, below
// that m_pSprite and CDIBStatic's fields). No uninitialised reads in these bodies as the program uses them (the constructor leaves
// m_needleRect / m_pos / m_drawnPos / m_xTable unset and OnCreate sets them; only a SetValue before OnCreate would read them unset).
#include <windows.h>
#include "gauge.h"
#include "phasedsprite.h"
#include "sprite.h"

// RE_CLASS(CGauge)
// RE_HOOK(CreateObject, 0x00406cb0)
// RE_HOOK(GetRuntimeClass, 0x00406d50)
// RE_HOOK(GetMessageMap, 0x00406d70)
// RE_HOOK(CGauge, 0x00406d80)
// RE_HOOK(~CGauge, 0x00406e10)
// RE_HOOK(OnCreate, 0x00406e60)
// RE_HOOK(OnDestroy, 0x00406fa0)
// RE_HOOK(Create, 0x00406fd0)
// RE_HOOK(LoadSprites, 0x00407000)
// RE_HOOK(LoadGaugeSprite, 0x00407010)
// RE_HOOK(Reset, 0x00407180)
// RE_HOOK(SetValue, 0x004071b0)

// Runtime-type plumbing: the parent class is CDIBStatic.
static CRuntimeClass* __stdcall CGauge_GetBaseClass()  // 0x00406d20
{
    return RUNTIME_CLASS(CDIBStatic);  // 0x004122e0
}

const CRuntimeClass CGauge::classCGauge = {
    "CGauge", sizeof(CGauge), 0xFFFF, &CGauge::CreateObject, &CGauge_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGauge(RUNTIME_CLASS(CGauge));  // 0x00412848

static const AFX_MSGMAP* __stdcall CGauge_GetBaseMessageMap()  // 0x00406d60
{
    return &CDIBStatic::messageMap;  // 0x0040f5a0
}

// 0x0040fa08: ON_WM_CREATE, ON_WM_DESTROY
// Windows messages handled here: create and destroy.
static const AFX_MSGMAP_ENTRY CGauge_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CGauge::OnCreate},  // vcall thunk 0x00405250
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGauge::OnDestroy},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CGauge::messageMap = {&CGauge_GetBaseMessageMap, CGauge_messageEntries};

// Builds a new gauge (MFC dynamic creation).
// 0x00406cb0
CObject* __stdcall CGauge::CreateObject()
{
    return new CGauge;
}

// MFC boilerplate: runtime type record.
// 0x00406d50
CRuntimeClass* CGauge::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGauge::classCGauge;
}

// MFC boilerplate: message routing table.
// 0x00406d70
const AFX_MSGMAP* CGauge::GetMessageMap() const
{
    return &CGauge::messageMap;
}

// Constructor: no pictures yet; any we load ourselves we will delete.
// 0x00406d80
CGauge::CGauge()
{
    m_pSprite = NULL;
    m_ownsSprite = TRUE;
}

// Destructor: nothing by hand (OnDestroy freed the pictures).
// 0x00406e10
CGauge::~CGauge()
{
}

// Window created: load the background picture (base class), then the dial / needle pictures
// (from Gauge.spr, unless they were handed in), build the value -> needle position table and draw
// the empty dial.
// 0x00406e60
int CGauge::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CDIBStatic::OnCreate(lpCreateStruct) == -1)
        return -1;

    if (m_pSprite == NULL)
    {
        m_pSprite = new CPhasedSprite;
        if (m_pSprite == NULL)
            return -1;
        if (!LoadSprites())
            return 1;
    }
    else
    {
        m_ownsSprite = FALSE;
    }

    // REVIEW-QUIRK R-BRK-30: assumes the animation has at least two frames; a Gauge.spr with fewer
    // frames (or a handed-in sprite with fewer) would read past the end of the frame list.
    CSprite* dial = (CSprite*)m_pSprite->m_frames[0];
    CSprite* needle = (CSprite*)m_pSprite->m_frames[1];

    int dialWidth = dial->m_width;
    int needleWidth = needle->m_width;
    int count = 256;
    int offset = 0;
    int* entry = m_xTable;
    // For value i: x = i * (dial width - 20) / 256 + half the needle width. The needle thus sweeps the
    // dial leaving a 20-pixel margin overall; "offset" accumulates i * (dial width - 20).
    do
    {
        count--;
        *entry = offset / 256 + (needleWidth >> 1);
        offset = offset + dialWidth - 20;
        entry++;
    } while (count != 0);

    SetRect(&m_needleRect, 0, 0, needle->m_width, needle->m_height);
    Reset();
    return 0;
}

// Window going away: delete the dial / needle pictures if we loaded them ourselves.
// 0x00406fa0
void CGauge::OnDestroy()
{
    // m_pSprite: CPhasedSprite* at +0x64 (virtual ~CPhasedSprite, vtable slot +4)
    // m_ownsSprite: BOOL (4 bytes) at +0x480
    if (m_pSprite != NULL && m_ownsSprite) {
        delete m_pSprite;
        m_pSprite = NULL;
    }
    CDIBStatic::OnDestroy();
}

// Alternative Create that hands in ready-made dial / needle pictures (unused in this program).
// 0x00406fd0
BOOL CGauge::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors, CPhasedSprite* pSprite)
{
    m_pSprite = pSprite;
    return CDIBStatic::Create(pParentWnd, rect, fileName, nID, style, pColors);
}

// Loads the dial / needle pictures (just calls LoadGaugeSprite).
// 0x00407000
BOOL CGauge::LoadSprites()
{
    return LoadGaugeSprite();
}

// Reads "Gauge.spr" from the game folder (an MFC archive holding both frames). On failure shows the
// file error, or the somewhat misleading text "Can not create data file.".
// 0x00407010
BOOL CGauge::LoadGaugeSprite()
{
    CFile file;
    CFileException e;
    char name[] = "Gauge.spr";
    if (!file.Open(name, CFile::modeRead, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        return FALSE;
    }
    CArchive ar(&file, CArchive::load, 0x1000, NULL);
    m_pSprite->SerializeFrames(ar, NULL);
    ar.Flush();
    file.Close();
    return TRUE;
}

// Needle back to position 0 and the dial drawn whole (without needle) into the picture.
// 0x00407180
void CGauge::Reset()
{
    m_pos = 0;
    m_drawnPos = 0;
    POINT pt = {0, 0};
    m_pSprite->Draw(m_pDIB, FALSE, &pt, NULL, 0);
}

// Moves the needle to show "value" (0..255): repaint the dial where the needle was, draw the
// needle (transparent: colour 0 shows the dial through) at its new x, then copy the union of the old
// and new needle areas to the screen. Does nothing if the needle would not move.
// 0x004071b0
void CGauge::SetValue(int value)
{
    if (value > 256)
        return;

    m_pos = m_xTable[value];
    if (m_drawnPos == m_pos)
        return;

    POINT pt = {0, 0};
    RECT oldRect = m_needleRect;
    OffsetRect(&oldRect, m_drawnPos, 0);
    m_pSprite->Draw(m_pDIB, FALSE, &pt, &oldRect, 0);

    RECT newRect = m_needleRect;
    pt.x = m_pos;
    OffsetRect(&newRect, m_pos, 0);
    // (pt.y stays 0: the needle is drawn at the top of the dial picture.)
    m_pSprite->Draw(m_pDIB, TRUE, &pt, NULL, 1);

    RECT both;
    UnionRect(&both, &oldRect, &newRect);
    m_drawnPos = m_pos;
    Draw(&both, 0, 0);
}
