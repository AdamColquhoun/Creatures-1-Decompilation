// ---- Overview (plain English) ----
// Builds the Windows palette for a 256-colour picture. Entries 10..245 take the picture's own colours;
// the first and last ten keep Windows' fixed system colours (PC_EXPLICIT with the system index), so
// pixel value n is shown with palette entry n and no colour translation is needed ("identity palette").
// ScoreKit.exe ("Score Kit.exe", Creatures 1 applet) DIB palette (reconstruction; tick 7 scaffold, the reference bodies are refs/dib/dibpal_ref.cpp). Class declaration: src/dibpal.h.
// Expanded from IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIBPal*&) is not in
// the program: nothing referenced it). Compiler-generated or inline MFC code, not reconstructed as source: 0x00401070 _GetBaseClass
// (the static function below), 0x00401080 / 0x00401090 the AFX_CLASSINIT initializer (static object 0x0040c5e8), 0x00401140 the
// scalar deleting destructor, the EH funclets 0x00401062 (CreateObject: CObject::operator delete 0x00401320), 0x00401118 /
// 0x00401120 / 0x00401132 (constructor: ~CObject / ~CGdiObject / ~CPalette), 0x004011bd (destructor: ~CPalette); the inline
// CObject / CGdiObject / CPalette constructors (vtables 0x0040a018 / 0x0040a048 / 0x0040a030, m_hObject = NULL) and the out-of-line
// copies of MFC's inline code that follow the class: 0x004012e0 CObject scalar deleting destructor, 0x00401300 ~CObject, 0x00401310
// / 0x00401330 / 0x00401340 CObject::Serialize / AssertValid / Dump, 0x00401320 CObject::operator delete, 0x00401350 / 0x004013d0
// CGdiObject scalar deleting destructor / ~CGdiObject (DeleteObject), 0x00401430 / 0x004014a0 CPalette scalar deleting destructor /
// ~CPalette (+ their funclets 0x004013bb / 0x00401423 / 0x0040148f / 0x004014e7).
#include <windows.h>
#include "dibpal.h"
#include "dib.h"

// RE_CLASS(CDIBPal)
// RE_HOOK(CreateObject, 0x00401000)
// RE_HOOK(GetRuntimeClass, 0x004010a0)
// RE_HOOK(CDIBPal, 0x004010b0)
// RE_HOOK(~CDIBPal, 0x00401160)
// RE_HOOK(Create, 0x004011d0)

// MFC run-time type info: the base class of CDIBPal is CPalette.
static CRuntimeClass* __stdcall CDIBPal_GetBaseClass()  // 0x00401070
{
    return RUNTIME_CLASS(CPalette);
}

const CRuntimeClass CDIBPal::classCDIBPal = {"CDIBPal", sizeof(CDIBPal), 0, &CDIBPal::CreateObject, &CDIBPal_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBPal(RUNTIME_CLASS(CDIBPal));  // 0x0040c5e8

// MFC factory: a new, empty palette.
// 0x00401000
CObject* __stdcall CDIBPal::CreateObject()
{
    return new CDIBPal;
}

// Returns the class descriptor above.
// 0x004010a0
CRuntimeClass* CDIBPal::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBPal::classCDIBPal;
}

// Constructor: nothing to set (m_pLogPal is only used inside Create).
// 0x004010b0
CDIBPal::CDIBPal()
{
}

// Destructor: frees the Windows palette, if any.
// 0x00401160
CDIBPal::~CDIBPal()
{
    if (GetSafeHandle() != NULL) {
        DeleteObject();
    }
}

// Builds the 256-entry palette from the picture's colour table (which starts right after the 40-byte
// info header) and creates the Windows palette from it.
// 0x004011d0
BOOL CDIBPal::Create(CDIB* pDIB)
{
    RGBQUAD* pRGB = (RGBQUAD*)((BYTE*)pDIB->m_pBMI + sizeof(BITMAPINFOHEADER));

    m_pLogPal = (LOGPALETTE*)new BYTE[sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY)];
    if (m_pLogPal == NULL) {
        return FALSE;
    }

    m_pLogPal->palVersion = 0x300;
    m_pLogPal->palNumEntries = 256;

    // Entries 10..245: the picture's colours. PC_NOCOLLAPSE asks Windows to give each its own slot.
    int i = 10;
    do {
        m_pLogPal->palPalEntry[i].peRed = pRGB[i].rgbRed;
        m_pLogPal->palPalEntry[i].peGreen = pRGB[i].rgbGreen;
        m_pLogPal->palPalEntry[i].peBlue = pRGB[i].rgbBlue;
        m_pLogPal->palPalEntry[i].peFlags = PC_NOCOLLAPSE;
        i++;
    } while (i < 246);

    // Entries 0..9 and 246..255: "use system palette entry i" (the 20 colours Windows reserves).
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

    BOOL result = Attach(::CreatePalette(m_pLogPal));

    delete m_pLogPal;
    m_pLogPal = NULL;

    return result;
}
