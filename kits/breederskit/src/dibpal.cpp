// ---- Overview (plain English) ----
// Palette builder for the kit's pictures (see dibpal.h). Only Create does real work.
//
// BreedersKit.exe (Creatures 1 applet "Breeder's Kit") DIB palette (reconstruction; queue item 5, ported from the matching Funeral Kit references). Class declaration: src/dibpal.h.
// Expanded from IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIBPal*&) is not in
// the program: nothing referenced it). Compiler-generated or inline MFC code, not reconstructed as source: 0x004078c0 _GetBaseClass
// (the static function below), 0x004078d0 / 0x004078e0 the AFX_CLASSINIT initializer (static object 0x00412850), 0x00407990 the
// scalar deleting destructor, the EH funclets 0x004078b2 (CreateObject: CObject::operator delete 0x00401670), 0x00407968 /
// 0x00407970 / 0x00407982 (constructor: ~CObject / ~CGdiObject / ~CPalette), 0x00407a0d (destructor: ~CPalette); the inline
// CObject / CGdiObject / CPalette constructors (vtables FuneralKit.exe 0x0040e018 / FuneralKit.exe 0x0040e578 / FuneralKit.exe 0x0040eba8, m_hObject = NULL) and the out-of-line
// copies of MFC's inline code: 0x00407b30 / 0x00407ba0 CPalette scalar deleting destructor / ~CPalette (+ funclets 0x00407b8f /
// 0x00407be7; they follow the class in this file) and, in other files of Funeral Kit, 0x00401630 CObject scalar deleting destructor,
// 0x00401650 ~CObject, 0x00401660 / FuneralKit.exe 0x00401680 / FuneralKit.exe 0x00401690 CObject::Serialize / AssertValid / Dump, 0x00401670 CObject::operator
// delete (the CDIB file), FuneralKit.exe 0x00403430 / 0x004034b0 CGdiObject scalar deleting destructor / ~CGdiObject (DeleteObject; + funclets
// FuneralKit.exe 0x0040349b / FuneralKit.exe 0x00403503; the CPhotoPage file).
#include <windows.h>
#include "dibpal.h"
#include "dib.h"

// RE_CLASS(CDIBPal)
// RE_HOOK(CreateObject, 0x00407850)
// RE_HOOK(GetRuntimeClass, 0x004078f0)
// RE_HOOK(CDIBPal, 0x00407900)
// RE_HOOK(~CDIBPal, 0x004079b0)
// RE_HOOK(Create, 0x00407a20)

// Runtime-type plumbing: the parent class is CPalette.
static CRuntimeClass* __stdcall CDIBPal_GetBaseClass()  // 0x004078c0
{
    return RUNTIME_CLASS(CPalette);
}

const CRuntimeClass CDIBPal::classCDIBPal = {"CDIBPal", sizeof(CDIBPal), 0, &CDIBPal::CreateObject, &CDIBPal_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBPal(RUNTIME_CLASS(CDIBPal));  // 0x00412850 (xpvalidate KF12: was FuneralKit.exe's 0x00411718; 0x004078e0: push 0x004124d8; mov ecx, 0x00412850; call #265)

// Builds an empty palette object (MFC dynamic creation).
// 0x00407850
CObject* __stdcall CDIBPal::CreateObject()
{
    return new CDIBPal;
}

// MFC boilerplate: runtime type record.
// 0x004078f0
CRuntimeClass* CDIBPal::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBPal::classCDIBPal;
}

// Constructor: nothing to set (the GDI palette is made by Create).
// 0x00407900
CDIBPal::CDIBPal()
{
}

// Destructor: frees the Windows palette if one was made.
// 0x004079b0
CDIBPal::~CDIBPal()
{
    if (GetSafeHandle() != NULL) {
        DeleteObject();
    }
}

// Builds a 256-entry palette: entries 10..245 take the bitmap's colours and are marked PC_NOCOLLAPSE
// (keep them as separate entries even if Windows has the same colour elsewhere); entries 0..9 and
// 246..255 are PC_EXPLICIT, i.e. "use system palette entry number N" (the number is stored in peRed),
// which keeps the 20 fixed Windows colours in their usual places.
// 0x00407a20
BOOL CDIBPal::Create(CDIB* pDIB)
{
    RGBQUAD* pRGB = (RGBQUAD*)((BYTE*)pDIB->m_pBMI + sizeof(BITMAPINFOHEADER));
    m_pLogPal = (LOGPALETTE*)operator new(sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));
    if (m_pLogPal == NULL) {
        return FALSE;
    }
    // 0x300: the only LOGPALETTE version Windows defines.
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
    // The bitmap's own colours 0..9 and 246..255 are dropped; the kit's art is drawn to avoid them.
    HPALETTE hPal = ::CreatePalette(m_pLogPal);
    BOOL result = Attach(hPal);
    operator delete(m_pLogPal);
    m_pLogPal = NULL;
    return result;
}
