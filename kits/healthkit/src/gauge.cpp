// ---- Overview (plain English) ----
// The meter control (see gauge.h). On creation it loads (or borrows) the scale and pointer sprites and
// precomputes where the pointer goes for each value 0..255; SetValue then redraws only the strip the
// pointer moved across.
//
// HealthKit.exe (Creatures 1 applet "Health Kit") needle gauge control CGauge (reconstruction; queue 17, queue groups 16-17 prep
// 2026-12-12). Class declaration: src/gauge.h. Ported from applets/breederskit's gauge.cpp (its queue 15; the bodies of its FINAL
// refs/gauge/ref.cpp, read-only) and checked against HealthKit.exe's own bytes (archive/match/verify_ported_g16_17.py ->
// archive/logs/verify-ported-g16-17.log): the 12 Breeder's Kit members identical (masked) (Breeder's Kit 0x00406cb0..0x0040700f ->
// 0x0040dce0 (+0x7030), 0x00407010..BreedersKit.exe 0x0040717f -> 0x0040e050 (+0x7040), BreedersKit.exe 0x00407180..BreedersKit.exe 0x004072cf -> 0x0040e310 (+0x7190)); NEW here,
// written from the bytes (same log, section 3; both unreferenced, invented names): LoadGaugeBitmaps 0x0040e040 (m_pSprite->LoadFrames
// ("Gauge", 2), CPhasedSprite::LoadFrames 0x00406520) and SaveGaugeSprite 0x0040e1c0 (LoadGaugeSprite's frame with Open(modeCreate |
// modeWrite), CArchive::store and no return after a failed Open).
// IMPLEMENT_DYNCREATE(CGauge, CDIBStatic) and its message map written out (MFC 4.0, _AFXDLL). Compiler-generated or inline MFC code,
// not reconstructed as source: 0x0040dd50 _GetBaseClass and 0x0040dd90 _GetBaseMessageMap (the static functions below; the message map
// 0x00413218's pfnGetBaseMap is 0x0040dd90, it returns &CDIBStatic::messageMap 0x00412d08), 0x0040dd60 / 0x0040dd70 the AFX_CLASSINIT
// initializer (static object 0x0041698c), 0x0040de20 the scalar deleting destructor, the EH funclets 0x0040dd45 (CreateObject:
// CObject::operator delete copy 0x004013b0), 0x0040de10 (constructor: ~CDIBStatic), 0x0040de87 (destructor: ~CDIBStatic), 0x0040df2b
// (OnCreate: operator delete copy 0x004013b0 of the new CPhasedSprite), 0x0040e185 / 0x0040e18d / 0x0040e195 / 0x0040e19d / 0x0040e1af
// (LoadGaugeSprite: ~CArchive, the inline CFileException's ~CString / ~CException (copy 0x004040a0), ~CFileException (copy 0x004041e0),
// ~CFile) and the same five for SaveGaugeSprite 0x0040e2db / 0x0040e2e3 / 0x0040e2eb / 0x0040e2f3 / 0x0040e305. The WM_CREATE entry
// points at CDIBStatic's vcall thunk 0x0040ac80 {+0xc0} (&CGauge::OnCreate of a virtual function).
// ORIGINAL QUIRK: OnCreate returns 1, not -1, when LoadSprites fails (the window is created with an unloaded sprite and an unset table).
// ORIGINAL BUG: SetValue rejects only value > 256 (signed compare): SetValue(256) reads m_ownsSprite (+0x480) as m_xTable[256], and a
// negative value reads the fields before the table (-1 m_drawnPos, -2 m_pos, -3..-6 m_needleRect.bottom / right / top / left, below
// that m_pSprite and CDIBStatic's fields). ORIGINAL BUG: SaveGaugeSprite carries on after a failed Open (the archive is built on the
// unopened file). No uninitialised reads in these bodies as the program uses them (the constructor leaves m_needleRect / m_pos /
// m_drawnPos / m_xTable unset and OnCreate sets them; only a SetValue before OnCreate would read them unset).
#include <windows.h>
#include "gauge.h"
#include "phasedsprite.h"
#include "sprite.h"

// RE_CLASS(CGauge)
// RE_HOOK(CreateObject, 0x0040dce0)
// RE_HOOK(GetRuntimeClass, 0x0040dd80)
// RE_HOOK(GetMessageMap, 0x0040dda0)
// RE_HOOK(CGauge, 0x0040ddb0)
// RE_HOOK(~CGauge, 0x0040de40)
// RE_HOOK(OnCreate, 0x0040de90)
// RE_HOOK(OnDestroy, 0x0040dfd0)
// RE_HOOK(Create, 0x0040e000)
// RE_HOOK(LoadSprites, 0x0040e030)
// RE_HOOK(LoadGaugeBitmaps, 0x0040e040)
// RE_HOOK(LoadGaugeSprite, 0x0040e050)
// RE_HOOK(SaveGaugeSprite, 0x0040e1c0)
// RE_HOOK(Reset, 0x0040e310)
// RE_HOOK(SetValue, 0x0040e340)

static CRuntimeClass* __stdcall CGauge_GetBaseClass()  // 0x0040dd50
{
    return RUNTIME_CLASS(CDIBStatic);  // 0x00416538
}

const CRuntimeClass CGauge::classCGauge = {
    "CGauge", sizeof(CGauge), 0xFFFF, &CGauge::CreateObject, &CGauge_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGauge(RUNTIME_CLASS(CGauge));  // 0x0041698c

static const AFX_MSGMAP* __stdcall CGauge_GetBaseMessageMap()  // 0x0040dd90
{
    return &CDIBStatic::messageMap;  // 0x00412d08
}

// 0x00413220: ON_WM_CREATE, ON_WM_DESTROY
static const AFX_MSGMAP_ENTRY CGauge_messageEntries[] = {
    {WM_CREATE, 0, 0, 0, AfxSig_is, (AFX_PMSG)(int (CCmdTarget::*)(LPCREATESTRUCT))&CGauge::OnCreate},  // vcall thunk 0x0040ac80
    {WM_DESTROY, 0, 0, 0, AfxSig_vv, (AFX_PMSG)(void (CCmdTarget::*)())&CGauge::OnDestroy},
    {0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0}};
const AFX_MSGMAP CGauge::messageMap = {&CGauge_GetBaseMessageMap, CGauge_messageEntries};

// MFC plumbing: creates an object for the run-time class system.
// 0x0040dce0
CObject* __stdcall CGauge::CreateObject()
{
    return new CGauge;
}

// MFC plumbing: run-time type information.
// 0x0040dd80
CRuntimeClass* CGauge::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CGauge::classCGauge;
}

// MFC plumbing: this class's message table.
// 0x0040dda0
const AFX_MSGMAP* CGauge::GetMessageMap() const
{
    return &CGauge::messageMap;
}

// Constructor: no sprite yet; the gauge owns the sprite it loads.
// 0x0040ddb0
CGauge::CGauge()
{
    m_pSprite = NULL;
    m_ownsSprite = TRUE;
}

// Destructor: nothing extra.
// 0x0040de40
CGauge::~CGauge()
{
}

// WM_CREATE: creates the picture, loads the sprites (unless one was handed in), then fills the
// position table: pointer x = value * (scale width - 20) / 256 + half the pointer's width.
// 0x0040de90
int CGauge::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    int result;

    result = CDIBStatic::OnCreate(lpCreateStruct);
    if (result == -1) {
        result = -1;
        goto done;
    }

    if (m_pSprite == NULL) {
        CPhasedSprite* sprite = new CPhasedSprite;
        m_pSprite = sprite;
        if (sprite == NULL) {
            result = -1;
            goto done;
        }
        result = LoadSprites();
        if (result == 0) {
            result = 1;
            goto done;
        }
    } else {
        m_ownsSprite = FALSE;
    }

    {
        CSprite* dial = (CSprite*)m_pSprite->m_frames[0];
        CSprite* needle = (CSprite*)m_pSprite->m_frames[1];
        int dialWidth = dial->m_width;
        int needleWidth = needle->m_width;

        int count = 0x100;
        int acc = 0;
        int* p = m_xTable;
        do {
            count--;
            *p = ((acc + ((acc >> 0x1f) & 0xff)) >> 8) + (needleWidth >> 1);
            acc = acc + dialWidth - 0x14;
            p++;
        } while (count != 0);

        SetRect(&m_needleRect, 0, 0, needle->m_width, needle->m_height);
        Reset();
        result = 0;
    }

done:
    return result;
}

// WM_DESTROY: deletes the sprite if this gauge loaded it.
// 0x0040dfd0
void CGauge::OnDestroy()
{
    // m_pSprite: CPhasedSprite* at +0x64; m_ownsSprite: BOOL (4 bytes) at +0x480
    if (m_pSprite != NULL && m_ownsSprite) {
        delete m_pSprite;   // virtual scalar deleting destructor, vtable slot 1, flag 1
        m_pSprite = NULL;
    }
    CDIBStatic::OnDestroy();
}

// Creates the gauge window; pSprite is a sprite to share (NULL: load our own).
// 0x0040e000
BOOL CGauge::Create(CWnd* pParentWnd, const RECT& rect, LPCSTR fileName, UINT nID, DWORD style, RGBQUAD* pColors, CPhasedSprite* pSprite)
{
    m_pSprite = pSprite;
    return CDIBStatic::Create(pParentWnd, rect, fileName, nID, style, pColors);
}

// Loads the sprites from "Gauge.spr".
// 0x0040e030
BOOL CGauge::LoadSprites()
{
    return LoadGaugeSprite();
}

// Loads the sprites from "Gauge_0.bmp" / "Gauge_1.bmp". Dead code (developer tool).
// 0x0040e040
BOOL CGauge::LoadGaugeBitmaps()
{
    return m_pSprite->LoadFrames("Gauge", 2);
}

// Reads "Gauge.spr" (a frame set: scale and pointer) from the current (game) folder.
// 0x0040e050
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

// Writes "Gauge.spr". Dead code (the developers' tool that made the shipped file).
// 0x0040e1c0
void CGauge::SaveGaugeSprite()
{
    CFile file;
    CFileException e;
    char name[] = "Gauge.spr";
    if (!file.Open(name, CFile::modeCreate | CFile::modeWrite, &e)) {
        if (!e.ReportError(MB_OK, 0))
            AfxMessageBox("Can not create data file.", MB_OK, 0);
        // ORIGINAL BUG: the failed open is reported but not returned from;
        // execution falls through into the archive code below.
    }
    CArchive ar(&file, CArchive::store, 0x1000, NULL);
    m_pSprite->SerializeFrames(ar, NULL);
    ar.Flush();
    file.Close();
}

// Puts the pointer at 0 and draws the empty scale.
// 0x0040e310
void CGauge::Reset()
{
    m_pos = 0;
    m_drawnPos = 0;
    POINT pt = {0, 0};
    m_pSprite->Draw(m_pDIB, FALSE, &pt, NULL, 0);
}

// Moves the pointer to the position for value: repaints the scale under the old pointer, draws the
// pointer (with transparency) at the new place, and copies the union of both strips to the screen.
// 0x0040e340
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
    m_pSprite->Draw(m_pDIB, TRUE, &pt, NULL, 1);

    RECT both;
    UnionRect(&both, &oldRect, &newRect);
    m_drawnPos = m_pos;
    CDIBStatic::Draw(&both, 0, 0);
}
