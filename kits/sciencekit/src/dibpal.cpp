// ---- Overview (plain English) ----
// Builds a Windows palette from a picture's colour table (see dibpal.h).
//
// ScienceKit.exe (Creatures 1 applet "Science Kit") DIB palette (reconstruction; queue 5 DIB, queue groups 4-6 prep 2026-12-13). Class
// declaration: src/dibpal.h. Generated with refs/dib/dibpal_ref.cpp from one table by archive/match/port_g5_6.py: Health Kit's
// reference (applets/healthkit refs/dib/dibpal_ref.cpp, read-only; there Owner's Kit's five members verbatim) cut to the five members
// this program has (all siblings' set; Health Kit's operator>> / GetNumColors / SetEntry164 are not here), bodies verbatim, every
// address re-keyed (archive/match/rekey_g4_6.py); every member identical (masked) to this program's bytes
// (archive/logs/verify-ported-g4-6.log). Expanded from IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) (MFC 4.0, _AFXDLL; no operator>> in this
// program). Compiler-generated or inline MFC code, not reconstructed as source: 0x0040de40 _GetBaseClass (the static function below),
// 0x0040de50 / 0x0040de60 the AFX_CLASSINIT initializer (static object 0x0041698c), 0x0040df10 the scalar deleting destructor, the EH
// funclets 0x0040de32 (CreateObject: CObject::operator delete 0x00401ab0), 0x0040dee8 / 0x0040def0 / 0x0040df02 (constructor: ~CObject
// / ~CGdiObject / ~CPalette), 0x0040df8d (destructor: ~CPalette); the inline CObject / CGdiObject / CPalette constructors (vtables
// 0x004122c8 / 0x004122f8 / 0x00413518, m_hObject = NULL) and the out-of-line copies of MFC's inline code that follow the class in
// this file: 0x0040e0b0 / 0x0040e120 CPalette scalar deleting destructor / ~CPalette (+ funclets 0x0040e10f / 0x0040e167). The CObject
// / CGdiObject copies Health Kit has in this file sit elsewhere here (0x00401aa0..0x00401ad0 queue 16's Library line, ~CObject
// 0x00401d10 / ~CGdiObject 0x00401da0 queue 7's).
#include <windows.h>
#include "dibpal.h"
#include "dib.h"

// RE_CLASS(CDIBPal)
// RE_HOOK(CreateObject, 0x0040ddd0)
// RE_HOOK(GetRuntimeClass, 0x0040de70)
// RE_HOOK(CDIBPal, 0x0040de80)
// RE_HOOK(~CDIBPal, 0x0040df30)
// RE_HOOK(Create, 0x0040dfa0)

// MFC run-time type plumbing: the base class is CPalette.
static CRuntimeClass* __stdcall CDIBPal_GetBaseClass()  // 0x0040de40
{
    return RUNTIME_CLASS(CPalette);
}

const CRuntimeClass CDIBPal::classCDIBPal = {"CDIBPal", sizeof(CDIBPal), 0, &CDIBPal::CreateObject, &CDIBPal_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBPal(RUNTIME_CLASS(CDIBPal));  // 0x0041698c

// Lets MFC create a CDIBPal from its class record (SERIAL boilerplate).
// 0x0040ddd0
CObject* __stdcall CDIBPal::CreateObject()
{
    return new CDIBPal;
}

// Returns the run-time class record (MFC boilerplate).
// 0x0040de70
CRuntimeClass* CDIBPal::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBPal::classCDIBPal;
}

// Constructor: nothing to do (the GDI palette is made by Create).
// 0x0040de80
CDIBPal::CDIBPal()
{
}

// Destructor: deletes the GDI palette if one was made.
// 0x0040df30
CDIBPal::~CDIBPal()
{
    if (GetSafeHandle() != NULL) {
        DeleteObject();
    }
}

// Creates the palette: slots 10-245 get the picture's colours, marked
// "no collapse" so Windows keeps them separate even if equal to another colour;
// slots 0-9 and 246-255 are "explicit" entries that simply mean "system palette
// entry number i" (the 20 colours Windows reserves for itself).
// Returns FALSE if memory or the palette could not be obtained.
// 0x0040dfa0
BOOL CDIBPal::Create(CDIB* pDIB)
{
    // The colour table starts right after the 40-byte header.
    BYTE* pColors = (BYTE*)pDIB->m_pBMI + sizeof(BITMAPINFOHEADER);

    // 0x408 = 4-byte LOGPALETTE header + 256 entries of 4 bytes.
    m_pLogPal = (LOGPALETTE*)new BYTE[0x408];
    if (m_pLogPal == NULL)
        return FALSE;

    // 0x300 = palette format version for Windows 3.0 and later.
    m_pLogPal->palVersion = 0x300;
    m_pLogPal->palNumEntries = 256;

    // Entries 10..245 copy the DIB colours (RGBQUAD -> PALETTEENTRY) with PC_NOCOLLAPSE
    int i = 10;
    do
    {
        RGBQUAD* pQuad = (RGBQUAD*)(pColors + i * 4);
        m_pLogPal->palPalEntry[i].peRed = pQuad->rgbRed;
        m_pLogPal->palPalEntry[i].peGreen = pQuad->rgbGreen;
        m_pLogPal->palPalEntry[i].peBlue = pQuad->rgbBlue;
        m_pLogPal->palPalEntry[i].peFlags = PC_NOCOLLAPSE;
        i++;
    } while (i < 246);

    // Entries 0..9 are explicit palette indices
    i = 0;
    do
    {
        m_pLogPal->palPalEntry[i].peRed = (BYTE)i;
        m_pLogPal->palPalEntry[i].peGreen = 0;
        m_pLogPal->palPalEntry[i].peBlue = 0;
        m_pLogPal->palPalEntry[i].peFlags = PC_EXPLICIT;
        i++;
    } while (i < 10);

    // Entries 246..255 are explicit palette indices
    i = 246;
    do
    {
        m_pLogPal->palPalEntry[i].peRed = (BYTE)i;
        m_pLogPal->palPalEntry[i].peGreen = 0;
        m_pLogPal->palPalEntry[i].peBlue = 0;
        m_pLogPal->palPalEntry[i].peFlags = PC_EXPLICIT;
        i++;
    } while (i < 256);

    HPALETTE hPal = ::CreatePalette(m_pLogPal);
    BOOL result = Attach(hPal);

    delete (BYTE*)m_pLogPal;
    m_pLogPal = NULL;

    return result;
}
