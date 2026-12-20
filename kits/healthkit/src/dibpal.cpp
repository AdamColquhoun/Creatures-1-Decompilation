// ---- Overview (plain English) ----
// The palette helper (see dibpal.h): makes a Windows palette from a picture's 256 colours, counts its
// entries, and replaces entry 164 (used by CDIBStatic::SetPaletteEntry164, which this kit never calls).
//
// HealthKit.exe (Creatures 1 applet "Health Kit") DIB palette (reconstruction; queue 7 DIB B, queue groups 6-7 prep 2026-12-12).
// Class declaration: src/dibpal.h. Generated with src/dibpal.cpp from one table by archive/match/gen_dib_g6_7.py. Owner's Kit's five
// members (applets/ownerskit refs/dib/dibpal_ref.cpp, read-only, its FINAL version) copied verbatim, identical (masked) to this
// program's bytes (archive/logs/verify-ported-g6-7.log). NEW (from the disassembly): operator>> 0x004010b0, GetNumColors 0x00401300,
// SetEntry164 0x00401330.
// Expanded from IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) (MFC 4.0, _AFXDLL; its operator>>(CArchive&, CDIBPal*&) 0x004010b0 is in the
// program, unreferenced, and written out below). Compiler-generated or inline MFC code, not reconstructed as source: 0x00401070
// _GetBaseClass (the static function below), 0x00401080 / 0x00401090 the AFX_CLASSINIT initializer (static object 0x00416830),
// 0x00401160 the scalar deleting destructor, the EH funclets 0x00401062 (CreateObject: CObject::operator delete 0x004013b0), 0x00401138
// / 0x00401140 / 0x00401152 (constructor: ~CObject / ~CGdiObject / ~CPalette), 0x004011dd (destructor: ~CPalette); the inline CObject /
// CGdiObject / CPalette constructors (vtables 0x00412070 / 0x004120a0 / 0x00412088, m_hObject = NULL) and the out-of-line copies of
// MFC's inline code that follow the class in this file: 0x00401370 CObject scalar deleting destructor, 0x00401390 ~CObject, 0x004013a0
// / 0x004013c0 / 0x004013d0 CObject::Serialize / AssertValid / Dump, 0x004013b0 CObject::operator delete, 0x004013e0 / 0x00401460
// CGdiObject scalar deleting destructor / ~CGdiObject (DeleteObject; + funclets 0x0040144b / 0x004014b3), 0x004014c0 / 0x00401530
// CPalette scalar deleting destructor / ~CPalette (+ funclets 0x0040151f / 0x00401577).
#include <windows.h>
#include "dibpal.h"
#include "dib.h"

// RE_CLASS(CDIBPal)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(GetRuntimeClass, 0x004010a0)
// RE_HOOK(operator>>, 0x004010b0)
// RE_HOOK(CDIBPal, 0x004010d0)
// RE_HOOK(~CDIBPal, 0x00401180)
// RE_HOOK(Create, 0x004011f0)
// RE_HOOK(GetNumColors, 0x00401300)
// RE_HOOK(SetEntry164, 0x00401330)

static CRuntimeClass* __stdcall CDIBPal_GetBaseClass()  // 0x00401070
{
    return RUNTIME_CLASS(CPalette);
}

const CRuntimeClass CDIBPal::classCDIBPal = {"CDIBPal", sizeof(CDIBPal), 0, &CDIBPal::CreateObject, &CDIBPal_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBPal(RUNTIME_CLASS(CDIBPal));  // 0x00416830

// MFC plumbing: creates an object for the run-time class system.
// 0x00401000
CObject* __stdcall CDIBPal::CreateObject()
{
    return new CDIBPal;
}

// MFC plumbing: run-time type information.
// 0x004010a0
CRuntimeClass* CDIBPal::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBPal::classCDIBPal;
}

// MFC plumbing: reads a CDIBPal pointer from an archive.
// 0x004010b0
CArchive& AFXAPI operator>>(CArchive& ar, CDIBPal*& pOb)
{
    pOb = (CDIBPal*)ar.ReadObject(RUNTIME_CLASS(CDIBPal));
    return ar;
}

// Constructor: no palette yet.
// 0x004010d0
CDIBPal::CDIBPal()
{
}

// Destructor: the CPalette base frees the Windows palette.
// 0x00401180
CDIBPal::~CDIBPal()
{
    if (this != NULL && m_hObject != NULL)
        DeleteObject();
}

// Builds the palette from the picture's colour table (all entries marked "no collapse" so Windows
// keeps them as distinct colours).
// 0x004011f0
BOOL CDIBPal::Create(CDIB* pDIB)
{
    BYTE* pBMI = (BYTE*)pDIB->m_pBMI;

    m_pLogPal = (LOGPALETTE*)new BYTE[0x408];
    if (m_pLogPal == NULL) {
        return FALSE;
    }

    m_pLogPal->palVersion = 0x300;
    BYTE* pSrcRed = pBMI + 0x52;
    m_pLogPal->palNumEntries = 0x100;

    int i = 10;
    do {
        m_pLogPal->palPalEntry[i].peRed = pSrcRed[0];
        m_pLogPal->palPalEntry[i].peGreen = pSrcRed[-1];
        BYTE* pSrcBlue = pSrcRed - 2;
        pSrcRed = pSrcRed + 4;
        m_pLogPal->palPalEntry[i].peBlue = *pSrcBlue;
        m_pLogPal->palPalEntry[i].peFlags = PC_NOCOLLAPSE;
        i++;
    } while (i < 246);

    i = 0;
    do {
        m_pLogPal->palPalEntry[i].peRed = (BYTE)i;
        m_pLogPal->palPalEntry[i].peGreen = 0;
        m_pLogPal->palPalEntry[i].peBlue = 0;
        m_pLogPal->palPalEntry[i].peFlags = PC_EXPLICIT;
        i++;
    } while (i < 10);

    i = 246;
    do {
        m_pLogPal->palPalEntry[i].peRed = (BYTE)i;
        m_pLogPal->palPalEntry[i].peGreen = 0;
        m_pLogPal->palPalEntry[i].peBlue = 0;
        m_pLogPal->palPalEntry[i].peFlags = PC_EXPLICIT;
        i++;
    } while (i < 256);

    HPALETTE hPalette = ::CreatePalette(m_pLogPal);
    BOOL result = Attach(hPalette);
    delete m_pLogPal;
    m_pLogPal = NULL;
    return result;
}

// Number of entries in the palette (0 on failure).
// 0x00401300
int CDIBPal::GetNumColors()
{
    int iColors = 0;
    if (!GetObject(sizeof(iColors), &iColors)) {
        return 0;
    }
    return iColors;
}

// Sets palette entry 164 to the given colour and reads it back.
// 0x00401330
UINT CDIBPal::SetEntry164(PALETTEENTRY* pe)
{
    ::SetPaletteEntries((HPALETTE)m_hObject, 164, 1, pe);
    return ::GetPaletteEntries((HPALETTE)m_hObject, 164, 1, pe);
}
