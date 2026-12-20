// ---- Overview (plain English) ----
// Builds the palette (see dibpal.h). A LOGPALETTE is a 4-byte header (version, entry count)
// followed by 4-byte entries (red, green, blue, flags); the code below writes those bytes by
// offset, exactly as the compiler did.
//
// OwnersKit.exe (Creatures 1 applet "Owner's Kit") DIB palette (reconstruction; queue 5 scaffold, tick 5 prep 2026-12-06). Class
// declaration: src/dibpal.h.
// Ported from applets/breederskit src/dibpal.cpp / refs/dib/dibpal_ref.cpp (read-only, its FINAL version), every address re-keyed by
// archive/match/rekey_dib_g5.py (checked: archive/logs/verify-ported-g5.log; the ported members byte-identical to Breeder's
// Kit's modulo relocations / call targets). Breeder's Kit's stale Funeral Kit addresses in this prose were rewritten by hand.
// Expanded from IMPLEMENT_SERIAL(CDIBPal, CPalette, 0) (MFC 4.0, _AFXDLL; the macro's operator>>(CArchive&, CDIBPal*&) is not in
// the program: nothing referenced it). Compiler-generated or inline MFC code, not reconstructed as source: 0x0040c230 _GetBaseClass
// (the static function below), 0x0040c240 / 0x0040c250 the AFX_CLASSINIT initializer (static object 0x00412928), 0x0040c300 the
// scalar deleting destructor, the EH funclets 0x0040c222 (CreateObject: CObject::operator delete 0x004022a0), 0x0040c2d8 /
// 0x0040c2e0 / 0x0040c2f2 (constructor: ~CObject / ~CGdiObject / ~CPalette), 0x0040c37d (destructor: ~CPalette); the inline
// CObject / CGdiObject / CPalette constructors (vtables 0x0040e1c0 / 0x0040e728 / 0x0040f3b0, m_hObject = NULL) and the out-of-line
// copies of MFC's inline code: 0x0040c4a0 / 0x0040c510 CPalette scalar deleting destructor / ~CPalette (+ funclets 0x0040c4ff /
// 0x0040c557; they follow the class in this file) and, in other files of Owner's Kit, 0x00402330 CObject scalar deleting destructor,
// 0x00402320 ~CObject, 0x00402290 / 0x004022b0 / 0x004022c0 CObject::Serialize / AssertValid / Dump, 0x004022a0 CObject::operator
// delete (the end of COwnerSheet's file, queue 15), 0x004041d0 / 0x00404250 CGdiObject scalar deleting destructor / ~CGdiObject
// (DeleteObject; + funclets 0x0040423b / 0x004042a3).
#include <windows.h>
#include "dibpal.h"
#include "dib.h"

// RE_CLASS(CDIBPal)
// RE_HOOK(CreateObject, 0x0040c1c0)
// RE_HOOK(GetRuntimeClass, 0x0040c260)
// RE_HOOK(CDIBPal, 0x0040c270)
// RE_HOOK(~CDIBPal, 0x0040c320)
// RE_HOOK(Create, 0x0040c390)

// MFC helper: tells the runtime-class system that CDIBPal derives from CPalette.
static CRuntimeClass* __stdcall CDIBPal_GetBaseClass()  // 0x0040c230
{
    return RUNTIME_CLASS(CPalette);
}

const CRuntimeClass CDIBPal::classCDIBPal = {"CDIBPal", sizeof(CDIBPal), 0, &CDIBPal::CreateObject, &CDIBPal_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CDIBPal(RUNTIME_CLASS(CDIBPal));  // 0x00412928

// MFC factory function (DECLARE_SERIAL style).
// 0x0040c1c0
CObject* __stdcall CDIBPal::CreateObject()
{
    return new CDIBPal;
}

// MFC boilerplate: returns this class's runtime-class record.
// 0x0040c260
CRuntimeClass* CDIBPal::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CDIBPal::classCDIBPal;
}

// Nothing to set up (the palette handle starts out empty).
// 0x0040c270
CDIBPal::CDIBPal()
{
}

// Deletes the Windows palette object if one was created.
// 0x0040c320
CDIBPal::~CDIBPal()
{
    if (GetSafeHandle() != NULL) {
        DeleteObject();
    }
}

// Creates the Windows palette from pDIB's colour table. Returns FALSE if out of memory or if
// Windows refused to create the palette.
// 0x0040c390
BOOL CDIBPal::Create(CDIB* pDIB)
{
    BYTE* pColors = (BYTE*)pDIB->m_pBMI;

    // 0x408 bytes = 4-byte header + 256 entries of 4 bytes.
    m_pLogPal = (LOGPALETTE*)operator new(0x408);
    if (m_pLogPal == NULL)
    {
        return FALSE;
    }

    m_pLogPal->palVersion = 0x300;
    // pColors points at the BITMAPINFO: the colour table starts at 0x28 (after the 40-byte header).
    // Entry 10 starts at 0x28 + 40 = 0x50, and its red byte is at 0x52 (bitmap colours are stored
    // blue, green, red, unused).
    BYTE* src = pColors + 0x52;
    int offset = 0x28;
    m_pLogPal->palNumEntries = 0x100;

    // Entries 10..245: copy red, green, blue from the bitmap; flag 4 = PC_NOCOLLAPSE (keep the colour
    // as a separate palette slot).
    do
    {
        *((BYTE*)m_pLogPal + 4 + offset) = *src;
        *((BYTE*)m_pLogPal + 5 + offset) = src[-1];
        BYTE* blue = src - 2;
        src += 4;
        *((BYTE*)m_pLogPal + 6 + offset) = *blue;
        *((BYTE*)m_pLogPal + 7 + offset) = 4;
        offset += 4;
    } while (offset < 0x3d8);

    // Entries 0..9: flag 2 = PC_EXPLICIT, meaning "use system palette slot <index>" (the index goes
    // in the first byte).
    char index = 0;
    offset = 0;
    do
    {
        offset += 4;
        *((char*)m_pLogPal + offset) = index;
        index++;
        *((BYTE*)m_pLogPal + 1 + offset) = 0;
        *((BYTE*)m_pLogPal + 2 + offset) = 0;
        *((BYTE*)m_pLogPal + 3 + offset) = 2;
    } while (offset < 0x28);

    // Entries 246..255: the same for the top 10 system slots (the char -10..-1 is 246..255 as a byte).
    index = -10;
    offset = 0x3d8;
    do
    {
        offset += 4;
        *((char*)m_pLogPal + offset) = index;
        index++;
        *((BYTE*)m_pLogPal + 1 + offset) = 0;
        *((BYTE*)m_pLogPal + 2 + offset) = 0;
        *((BYTE*)m_pLogPal + 3 + offset) = 2;
    } while (offset < 0x400);

    // Windows copies the entries, so the LOGPALETTE can be freed straight away.
    HPALETTE hPalette = ::CreatePalette(m_pLogPal);
    BOOL result = Attach(hPalette);

    operator delete(m_pLogPal);
    m_pLogPal = NULL;

    return result;
}
