// ---- Overview (plain English) ----
// CWinBMP is a leftover of the Visual C++ AppWizard: an MFC "document" class that does nothing as a document. Its
// one useful member, SaveBitmap, writes a rectangle of the 8-bit world view to a file in a simple raw format (a
// 12-byte header of width, height, width, then the rows of pixel bytes). The document (sfcdoc.cpp) calls it to
// save part of the world view.
// Creatures.exe (Creatures 1) bitmap document (reconstruction). Class declaration: src/winbmp.h.
// Expanded from IMPLEMENT_DYNCREATE(CWinBMP, CDocument) and BEGIN_MESSAGE_MAP(CWinBMP, CDocument) / END_MESSAGE_MAP
// (MFC 4.0, _AFXDLL). Compiler-generated, not reconstructed as source: 0x004094c0 scalar deleting destructor,
// 0x00409430 / 0x00409440 the AFX_CLASSINIT initializer (static object below), EH funclets 0x00409412, 0x004094b5,
// 0x00409527, 0x0040974a..0x0040976c; library code: the CFileException members the compiler instantiated
// (library code: 0x00409850 scalar deleting destructor, 0x004098d0 destructor).
// More library code (MFC inlines the compiler emitted out of line), not source:
//   library code: CGdiObject 0x00409940 scalar deleting destructor / 0x004099c0 destructor (vtable 0x00433268)
//   library code: CBitmap 0x00409a20 scalar deleting destructor (vtable 0x00433250), CBrush 0x00411530 (vtable 0x00433c38)
//   library code: CArchive inlines 0x0040bff0 operator<<(DWORD) / 0x0040c2e0 operator>>(DWORD&)
//   library code: CArchive inlines 0x00416400 operator<<(BYTE) / 0x00416430 operator>>(BYTE&)
// Also library code (inline MFC exception destructors the compiler instantiated), not source: 0x00409790 / 0x004097e0 (vtable 0x00433280, GetRuntimeClass MFC40 2738) and 0x00414bc0 / 0x00414b50 (vtable 0x00433cd8, GetRuntimeClass MFC40 3197, thrown by the applet dispatch).
#include <windows.h>
#include <string.h>
#include "winbmp.h"

// RE_CLASS(CWinBMP)
// RE_HOOK(CreateObject, 0x004093b0)
// RE_HOOK(GetRuntimeClass, 0x00409450)
// RE_HOOK(CWinBMP, 0x00409460)
// RE_HOOK(~CWinBMP, 0x004094e0)
// RE_HOOK(GetMessageMap, 0x00409540)
// RE_HOOK(Serialize, 0x00409550)
// RE_HOOK(SaveBitmap, 0x00409560)
// RE_HOOK(OnNewDocument, 0x00409780)

// MFC run-time type information and an empty message map (what IMPLEMENT_DYNCREATE / BEGIN_MESSAGE_MAP generate).
static CRuntimeClass* __stdcall CWinBMP_GetBaseClass()  // 0x00409420
{
    return RUNTIME_CLASS(CDocument);
}

const CRuntimeClass CWinBMP::classCWinBMP = {"CWinBMP", sizeof(CWinBMP), 0xFFFF, &CWinBMP::CreateObject, &CWinBMP_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CWinBMP(RUNTIME_CLASS(CWinBMP));

static const AFX_MSGMAP_ENTRY CWinBMP_messageEntries[] = {{0, 0, 0, 0, 0, NULL}};  // 0x00433160 (empty)
static const AFX_MSGMAP* __stdcall CWinBMP_GetBaseMessageMap()  // 0x00409530
{
    return &CDocument::messageMap;
}
const AFX_MSGMAP CWinBMP::messageMap = {&CWinBMP_GetBaseMessageMap, CWinBMP_messageEntries};

// Factory used by MFC's document template.
// 0x004093b0
CObject* __stdcall CWinBMP::CreateObject()
{
    return new CWinBMP;
}

// Returns CWinBMP's class descriptor.
// 0x00409450
CRuntimeClass* CWinBMP::GetRuntimeClass() const
{
    return (CRuntimeClass*)&CWinBMP::classCWinBMP;
}

// Nothing to set up or tear down.
// 0x00409460
CWinBMP::CWinBMP()
{
}

// 0x004094e0
CWinBMP::~CWinBMP()
{
}

// Returns the (empty) message map.
// 0x00409540
const AFX_MSGMAP* CWinBMP::GetMessageMap() const
{
    return &CWinBMP::messageMap;
}

// AppWizard stub: the document has nothing to save or load.
// 0x00409550
void CWinBMP::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
    }
    else
    {
    }
}

// Writes the part `rect` of an 8-bit bitmap (header + bits) to `path`: three DWORDs (width rounded up to a multiple
// of 4, height, the same width again), then the rows of pixels, each `width` bytes. Only 8-bit bitmaps are
// accepted. Returns FALSE when it cannot allocate or create the file (the error is reported to the user).
// 0x00409560
BOOL CWinBMP::SaveBitmap(BITMAPINFOHEADER* header, BYTE* bits, RECT* rect, LPCSTR path)
{
    if (header->biBitCount != 8)
        return FALSE;

    int biHeight = header->biHeight;
    int height = rect->bottom - rect->top;
    UINT widthPlus3 = (UINT)((rect->right - rect->left) + 3);
    int width = (int)(widthPlus3 & 0xfffffffc);
    int size = height * width + 12;

    DWORD* data = (DWORD*)new BYTE[size];
    if (data == NULL)
        return FALSE;

    CFile file;
    CFileException error;

    if (!file.Open(path, CFile::modeCreate | CFile::modeWrite, &error))
    {
        if (!error.ReportError())
            AfxMessageBox("Could not create file.", 0, 0);
        delete data;
        return FALSE;
    }

    data[0] = width;
    data[1] = height;
    data[2] = width;

    BYTE* out = (BYTE*)(data + 3);
    // DIB rows are padded to a multiple of 4 bytes
    int stride = (header->biWidth + 3) & ~3;
    BYTE* in = bits + rect->top * stride + rect->left;
    int step = stride;
    // a top-down bitmap (negative height) is read from the bottom row upwards, so the file's rows come out bottom-up
    // REVIEW-BUG R-GB-23: the start is one row too far: it begins at row top + height (= rect->bottom, the first row
    // below the rectangle) and ends at row top + 1, so the saved picture gains one row from below the rectangle and
    // loses its top row. When the rectangle reaches the bottom of the bitmap the first row read lies past the end of
    // the pixel buffer.
    if (biHeight < 0)
    {
        step = -stride;
        in += stride * height;
    }

    for (int rows = height; rows != 0; rows--)
    {
        DWORD* src = (DWORD*)in;
        DWORD* dst = (DWORD*)out;
        for (UINT n = widthPlus3 >> 2; n != 0; n--)
        {
            *dst = *src;
            src++;
            dst++;
        }
        // REVIEW-QUIRK R-GB-24: dead loop: width was rounded up to a multiple of 4 above, so width & 3 is always 0.
        for (int rem = width & 3; rem != 0; rem--)
        {
            *(BYTE*)dst = *(BYTE*)src;
            src = (DWORD*)((BYTE*)src + 1);
            dst = (DWORD*)((BYTE*)dst + 1);
        }
        out += width;
        in += step;
    }

    // (`delete data` below frees a new[] array with plain delete; harmless for a BYTE buffer with this compiler)
    file.Write(data, size);
    file.Close();
    delete data;
    return TRUE;
}

// AppWizard stub: a new document needs no preparation.
// 0x00409780
BOOL CWinBMP::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;
    return TRUE;
}
