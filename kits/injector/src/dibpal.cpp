// ---- Overview (plain English) ----
// CDIBPal: builds a Windows palette from a CDIB's colour table, for 256-colour screen modes. Entries
// 10..245 take the picture's colours; the 20 entries Windows reserves for its own system colours (0..9
// and 246..255) are mapped straight to the system palette, so drawing does not disturb them.
// Injector.exe (Creatures 1 applet "Object Injector") DIB palette (reconstruction; queue 8 scaffold, the reference bodies are refs/dib/dibpal_ref.cpp). Class declaration: src/dibpal.h.
// Expanded from IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIBPal*&) is not in
// the program: nothing referenced it). Compiler-generated or inline MFC code, not reconstructed as source: 0x004061e0 _GetBaseClass
// (the static function below), 0x004061f0 / 0x00406200 the AFX_CLASSINIT initializer (static object 0x0040e7ac), 0x004062b0 the
// scalar deleting destructor, the EH funclets 0x004061d2 (CreateObject: CObject::operator delete 0x00401360), 0x00406288 /
// 0x00406290 / 0x004062a2 (constructor: ~CObject / ~CGdiObject / ~CPalette), 0x0040632d (destructor: ~CPalette); the inline
// CObject / CGdiObject / CPalette constructors (vtables 0x0040b018 / 0x0040b460 / 0x0040b900, m_hObject = NULL) and the out-of-line
// copies of MFC's inline code that follow the class: 0x00401320 CObject scalar deleting destructor, 0x00401340 ~CObject, 0x00401350
// / 0x00401370 / 0x00401380 CObject::Serialize / AssertValid / Dump, 0x00401360 CObject::operator delete, 0x00403ce0 / 0x00403d60
// CGdiObject scalar deleting destructor / ~CGdiObject (DeleteObject), 0x00406450 / 0x004064c0 CPalette scalar deleting destructor /
// ~CPalette (+ their funclets 0x00403d4b / 0x00403db3 / 0x004064af / 0x00406507).
#include <windows.h>
#include "dibpal.h"
#include "dib.h"

// RE_CLASS(CDIBPal)
// RE_HOOK(CreateObject, 0x00406170)
// RE_HOOK(GetRuntimeClass, 0x00406210)
// RE_HOOK(CDIBPal, 0x00406220)
// RE_HOOK(~CDIBPal, 0x004062d0)
// RE_HOOK(Create, 0x00406340)

// MFC plumbing (IMPLEMENT_SERIAL): base class and run-time class record, schema 0.
static CRuntimeClass* __stdcall CDIBPal_GetBaseClass()  // 0x004061e0
{
    return RUNTIME_CLASS(CPalette);
}

const CRuntimeClass CDIBPal::classCDIBPal = {"CDIBPal", sizeof(CDIBPal), 0, &CDIBPal::CreateObject, &CDIBPal_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBPal(RUNTIME_CLASS(CDIBPal));  // 0x0040e7ac

// Factory function used by MFC's run-time class system.
// 0x00406170
CObject* __stdcall CDIBPal::CreateObject()
{
    return new CDIBPal;
}

// MFC run-time type information: says "I am a CDIBPal".
// 0x00406210
CRuntimeClass* CDIBPal::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBPal::classCDIBPal;
}

// Constructor: no palette yet.
// 0x00406220
CDIBPal::CDIBPal()
{
}

// Destructor: deletes the Windows palette object.
// 0x004062d0
CDIBPal::~CDIBPal()
{
    if (GetSafeHandle() != NULL)
        DeleteObject();
}

// Builds the 256-entry palette from pDIB's colours (see the overview) and attaches it.
// 0x00406340
BOOL CDIBPal::Create(CDIB* pDIB)
{
    RGBQUAD* pRGB = (RGBQUAD*)((BYTE*)pDIB->m_pBMI + sizeof(BITMAPINFOHEADER));

    m_pLogPal = (LOGPALETTE*)new BYTE[sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY)];
    if (m_pLogPal == NULL) {
        return FALSE;
    }

    // 0x300: the only LOGPALETTE version Windows knows
    m_pLogPal->palVersion = 0x300;
    m_pLogPal->palNumEntries = 256;

    int i = 10;
    do {
        m_pLogPal->palPalEntry[i].peRed = pRGB[i].rgbRed;
        m_pLogPal->palPalEntry[i].peGreen = pRGB[i].rgbGreen;
        m_pLogPal->palPalEntry[i].peBlue = pRGB[i].rgbBlue;
        // PC_NOCOLLAPSE: give this colour its own system palette slot even if an equal colour exists
        m_pLogPal->palPalEntry[i].peFlags = PC_NOCOLLAPSE;
        i++;
    } while (i < 246);

    i = 0;
    do {
        // system colours: with PC_EXPLICIT, peRed holds the system palette index the entry stands for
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

    BOOL result = Attach(::CreatePalette(m_pLogPal));

    delete[] (BYTE*)m_pLogPal;
    m_pLogPal = NULL;

    return result;
}
