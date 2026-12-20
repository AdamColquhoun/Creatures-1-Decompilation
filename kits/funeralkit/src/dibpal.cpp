// ---- Overview (plain English) ----
// Builds a Windows palette from a 256-colour bitmap so that the picture shows its true colours.
//
// FuneralKit.exe (Creatures 1 applet "Funeral Kit") DIB palette (reconstruction; ticks 5-8 scaffold (queue 6), ported from applets/injector, re-keyed by archive/match/rekey_g5_8.py; the reference bodies are refs/dib/dibpal_ref.cpp). Class declaration: src/dibpal.h.
// Expanded from IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIBPal*&) is not in
// the program: nothing referenced it). Compiler-generated or inline MFC code, not reconstructed as source: 0x004060b0 _GetBaseClass
// (the static function below), 0x004060c0 / 0x004060d0 the AFX_CLASSINIT initializer (static object 0x00411718), 0x00406180 the
// scalar deleting destructor, the EH funclets 0x004060a2 (CreateObject: CObject::operator delete 0x00401670), 0x00406158 /
// 0x00406160 / 0x00406172 (constructor: ~CObject / ~CGdiObject / ~CPalette), 0x004061fd (destructor: ~CPalette); the inline
// CObject / CGdiObject / CPalette constructors (vtables 0x0040e018 / 0x0040e578 / 0x0040eba8, m_hObject = NULL) and the out-of-line
// copies of MFC's inline code: 0x00406320 / 0x00406390 CPalette scalar deleting destructor / ~CPalette (+ funclets 0x0040637f /
// 0x004063d7; they follow the class in this file) and, in other files of Funeral Kit, 0x00401630 CObject scalar deleting destructor,
// 0x00401650 ~CObject, 0x00401660 / 0x00401680 / 0x00401690 CObject::Serialize / AssertValid / Dump, 0x00401670 CObject::operator
// delete (the CDIB file), 0x00403430 / 0x004034b0 CGdiObject scalar deleting destructor / ~CGdiObject (DeleteObject; + funclets
// 0x0040349b / 0x00403503; the CPhotoPage file).
#include <windows.h>
#include "dibpal.h"
#include "dib.h"

// RE_CLASS(CDIBPal)
// RE_HOOK(CreateObject, 0x00406040)
// RE_HOOK(GetRuntimeClass, 0x004060e0)
// RE_HOOK(CDIBPal, 0x004060f0)
// RE_HOOK(~CDIBPal, 0x004061a0)
// RE_HOOK(Create, 0x00406210)

// MFC run-time type information (serialisable, schema 0).
static CRuntimeClass* __stdcall CDIBPal_GetBaseClass()  // 0x004060b0
{
    return RUNTIME_CLASS(CPalette);
}

const CRuntimeClass CDIBPal::classCDIBPal = {"CDIBPal", sizeof(CDIBPal), 0, &CDIBPal::CreateObject, &CDIBPal_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBPal(RUNTIME_CLASS(CDIBPal));  // 0x00411718

// MFC factory function: makes an empty palette object.
// 0x00406040
CObject* __stdcall CDIBPal::CreateObject()
{
    return new CDIBPal;
}

// Returns the run-time class record ("CDIBPal").
// 0x004060e0
CRuntimeClass* CDIBPal::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBPal::classCDIBPal;
}

// Constructor: nothing to do (no palette yet).
// 0x004060f0
CDIBPal::CDIBPal()
{
}

// Destructor: deletes the Windows palette if one was made.
// 0x004061a0
CDIBPal::~CDIBPal()
{
    if (GetSafeHandle() != NULL) {
        DeleteObject();
    }
}

// Creates the palette: colours 10..245 from the bitmap (PC_NOCOLLAPSE: give them their own palette slots),
// colours 0..9 and 246..255 as PC_EXPLICIT entries, which mean "use system palette entry number N" (N is
// stored in peRed), so the 20 fixed Windows colours stay as they are.
// 0x00406210
BOOL CDIBPal::Create(CDIB* pDIB)
{
    RGBQUAD* pRGB = (RGBQUAD*)((BYTE*)pDIB->m_pBMI + sizeof(BITMAPINFOHEADER));
    m_pLogPal = (LOGPALETTE*)operator new(sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));
    if (m_pLogPal == NULL) {
        return FALSE;
    }
    m_pLogPal->palVersion = 0x300;
    m_pLogPal->palNumEntries = 256;
    int i = 10;
    do {
        m_pLogPal->palPalEntry[i].peRed = pRGB[i].rgbRed;
        m_pLogPal->palPalEntry[i].peGreen = pRGB[i].rgbGreen;
        m_pLogPal->palPalEntry[i].peBlue = pRGB[i].rgbBlue;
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
    HPALETTE hPal = ::CreatePalette(m_pLogPal);
    BOOL result = Attach(hPal);
    operator delete(m_pLogPal);
    m_pLogPal = NULL;
    return result;
}
