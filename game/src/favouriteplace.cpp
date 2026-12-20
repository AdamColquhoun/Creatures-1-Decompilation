// ---- Overview (plain English) ----
// Implementation of the favourite place bookmark (see favouriteplace.h): MFC's
// save/load boilerplate, a constructor that blanks it, and Serialize, which writes
// or reads the name and the two position numbers.
// Creatures.exe (Creatures 1) favourite place (reconstruction). Class declaration: src/favouriteplace.h.
// Expanded from IMPLEMENT_SERIAL(CFavouritePlace, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00412490 scalar deleting destructor (implicit destructor),
// 0x004123d0 the AFX_CLASSINIT initializer (static object below), 0x00412464/0x00412479 EH unwind funclets.
#include <windows.h>
#include "favouriteplace.h"

// RE_CLASS(CFavouritePlace)
// RE_HOOK(CreateObject, 0x00412340)
// RE_HOOK(GetRuntimeClass, 0x004123e0)
// RE_HOOK(CFavouritePlace, 0x004123f0)
// RE_HOOK(Serialize, 0x00412510)

// MFC run-time type info: the base class of CFavouritePlace is CObject.
static CRuntimeClass* __stdcall CFavouritePlace_GetBaseClass()  // 0x004123b0
{
    return RUNTIME_CLASS(CObject);
}

// Class descriptor MFC uses to recreate a CFavouritePlace by name when loading (schema 1).
const CRuntimeClass CFavouritePlace::classCFavouritePlace = {
    "CFavouritePlace", sizeof(CFavouritePlace), 1, &CFavouritePlace::CreateObject, &CFavouritePlace_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CFavouritePlace(RUNTIME_CLASS(CFavouritePlace));

// Factory used by MFC when loading: makes a blank bookmark.
// 0x00412340
CObject* __stdcall CFavouritePlace::CreateObject()
{
    return new CFavouritePlace;
}

// Returns the class descriptor above.
// 0x004123e0
CRuntimeClass* CFavouritePlace::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCFavouritePlace;
}

// A new bookmark has no name and points at (0, 0).
// 0x004123f0
CFavouritePlace::CFavouritePlace()
{
    m_name = "";
    m_x = 0;
    m_y = 0;
}

// Save/load. File layout: CString name, then WORD x, then WORD y (little-endian,
// 2 bytes each). The code is MFC's inline "ar << WORD" / "ar >> WORD" written out:
// make room in (or refill) the archive buffer, then copy 2 bytes directly.
// 0x00412510
void CFavouritePlace::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        WORD x = m_x;
        CArchive& out = (ar << m_name);
// Buffer full: write it to disk before adding 2 more bytes.
        if (out.m_lpBufCur + 2 > out.m_lpBufMax)
            out.Flush();
        *(WORD*)out.m_lpBufCur = x;
        out.m_lpBufCur += 2;
        WORD y = m_y;
        if (out.m_lpBufCur + 2 > out.m_lpBufMax)
            out.Flush();
        *(WORD*)out.m_lpBufCur = y;
        out.m_lpBufCur += 2;
        return;
    }
    CArchive& in = (ar >> m_name);
// Fewer than 2 bytes left in the read buffer: read more from the file.
    if (in.m_lpBufCur + 2 > in.m_lpBufMax)
        in.FillBuffer((UINT)(in.m_lpBufCur - in.m_lpBufMax) + 2);
    m_x = *(WORD*)in.m_lpBufCur;
    in.m_lpBufCur += 2;
    if (in.m_lpBufCur + 2 > in.m_lpBufMax)
        in.FillBuffer((UINT)(in.m_lpBufCur - in.m_lpBufMax) + 2);
    m_y = *(WORD*)in.m_lpBufCur;
    in.m_lpBufCur += 2;
}
