// ---- Overview (plain English) ----
// CGallery, a run of pictures from one sprite file (see gallery.h). It reads the
// picture headers from the file, keeps a list of all galleries (g_galleries) so
// they can be shared, counts users (Get / Release), saves and loads itself with
// the world, and manages the cache of up to 10 open sprite files.
// Sprite file layout: WORD picture count, then 8 bytes per picture (DWORD offset
// of its pixels in the file, WORD width, WORD height), then the pixel data.
// Creatures.exe (Creatures 1) sprite galleries: CGallery (reconstruction). Class declaration: src/gallery.h.
// Expanded from IMPLEMENT_SERIAL(CGallery, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x004133a0 the scalar deleting destructor, 0x00412f30 / 0x00412f40
// the AFX_CLASSINIT initializer (static object below), EH unwind funclets 0x00412f12 / 0x004132c7 / 0x00413395 /
// 0x00413536 / 0x0041353e / 0x00413555 / 0x00413673 / 0x00413734 / 0x0041397f.
// Compiler-generated, not source: 0x00413040 / 0x004130a0 / 0x004130b0 (g_galleries' initializer and atexit destructor), 0x00413100 (CPtrArray's scalar deleting destructor in g_galleries' vtable 0x00433c90).
#include <windows.h>
#include "gallery.h"
#include "skeleton.h"  // MakeFilePath, IsFileLocal

// RE_CLASS(CGallery)
// RE_HOOK(CreateObject, 0x00412eb0)
// RE_HOOK(GetRuntimeClass, 0x00412f50)
// RE_HOOK(CGallery, 0x00413320)
// RE_HOOK(~CGallery, 0x004135c0)
// RE_HOOK(Get, 0x00413680)
// RE_HOOK(Release, 0x00413740)
// RE_HOOK(Serialize, 0x00413760)
// RE_HOOK(Remap, 0x00413990)
// RE_HOOK(CloseFiles, 0x004132e0)
// RE_HOOK(InitAll, 0x00414250)
// RE_HOOK(FreeAll, 0x00414270)
// RE_HOOK(GetFile, 0x004131b0)
// RE_HOOK(CGallery, 0x004133c0)

// Counter used to tell which open file was used least recently.
DWORD g_fileClock;  // 0x004393e0

// MFC run-time type info: the base class of CGallery is CObject.
static CRuntimeClass* __stdcall CGallery_GetBaseClass()  // 0x00412f20
{
    return RUNTIME_CLASS(CObject);
}

// Class descriptor MFC uses to recreate a CGallery by name when loading (schema 1).
const CRuntimeClass CGallery::classCGallery = {
    "CGallery", sizeof(CGallery), 1, &CGallery::CreateObject, &CGallery_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_CGallery(RUNTIME_CLASS(CGallery));

// Factory used by MFC when loading.
// 0x00412eb0
CObject* __stdcall CGallery::CreateObject()
{
    return new CGallery;
}

// Returns the class descriptor above.
// 0x00412f50
CRuntimeClass* CGallery::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classCGallery;
}

// Reads a gallery pointer from a saved world (MFC shares objects already read, so
// every user of one gallery gets the same object back).
// 0x00412f60 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, CGallery*& pOb)
{
    pOb = (CGallery*)ar.ReadObject(RUNTIME_CLASS(CGallery));
    return ar;
}

// Closes all cached sprite files (at shutdown, from FreeAll).
// 0x004132e0
void CGallery::CloseFiles()
{
    FileCacheEntry* entry = g_fileCache;
    do {
        if (entry->file != NULL) {
            entry->file->Close();
            if (entry->file != NULL) {
                delete entry->file;
            }
            entry->file = NULL;
        }
        entry++;
    } while (entry < g_fileCache + 10);
}

// Empty gallery (used when loading a world: Serialize fills it in). Joins the
// global gallery list.
// 0x00413320
CGallery::CGallery()
{
    m_images = NULL;
    m_count = 0;
    m_fileId = 0;
    m_index = 0;
    m_refCount = 0;
    g_galleries.Add(this);
}

// Returns the open CFile for a sprite file, opening it if needed. Up to 10 files
// are kept open; when all slots are busy, the one unused for the longest time is
// closed and its slot reused. The file is looked for in the user's Images folder
// first, then the main one (folder 4). A missing file makes CFile throw.
// 0x004131b0
CFile* CGallery::GetFile(int fileId)
{
    FileCacheEntry* entry;
    for (entry = g_fileCache; entry < g_fileCache + 10; entry++) {
        if (entry->fileId == fileId && entry->file != NULL) {
            entry->lastUsed = ++g_fileClock;
            return entry->file;
        }
    }

    // not open: reuse the least recently used entry (the last one of equal age)
    FileCacheEntry* oldest = NULL;
    DWORD oldestTime = 0xffffffff;
    for (entry = g_fileCache; entry < g_fileCache + 10; entry++) {
        if (entry->lastUsed <= oldestTime) {
            oldestTime = entry->lastUsed;
            oldest = entry;
        }
    }
    if (oldest->file != NULL) {
        oldest->file->Close();
        delete oldest->file;
    }
    oldest->fileId = fileId;
    oldest->file = new CFile(MakeFilePath(fileId, "spr", 4, IsFileLocal(fileId, "spr", 4, TRUE)), CFile::shareDenyNone);
    oldest->lastUsed = ++g_fileClock;
    return oldest->file;
}

// Makes a gallery of count pictures starting at picture index of the sprite file:
// reads each picture's offset, width and height from the file's header table. The
// pixels themselves are loaded later, on first use. locked marks the pictures as
// never to be thrown out of the cache (private galleries that get drawn on).
// 0x004133c0
CGallery::CGallery(int fileId, int index, int count, BOOL locked)
{
    m_count = count;
    m_index = index;
    m_refCount = 1;
    m_fileId = fileId;
    m_images = new CImage[count];

    // the file starts with a WORD count, then 8 bytes per image: offset of the bits, width, height
    CFile file(MakeFilePath(fileId, "spr", 4, IsFileLocal(fileId, "spr", 4, TRUE)), CFile::shareDenyNone);
    file.Seek(index * 8 + 2, CFile::begin);
    for (int i = 0; i < count; i++) {
        CImage* image = &m_images[i];
        file.Read(&image->m_offset, 4);
// Width and height are 2-byte WORDs in the file, read into the low half of ints
// that the CImage constructor set to 0.
        file.Read(&image->m_width, 2);
        file.Read(&image->m_height, 2);
        image->m_gallery = this;
        if (locked)
            image->m_flags |= CImage::BITS_LOCKED;
    }
    file.Close();
    g_galleries.Add(this);
}

// Leaves the global list, frees every picture's pixels, then the pictures.
// 0x004135c0
CGallery::~CGallery()
{
    int i = 0;
    if (0 < g_galleries.GetSize()) {
        do {
            if (g_galleries[i] == this) {
                g_galleries.RemoveAt(i, 1);
            }
            i++;
        } while (i < g_galleries.GetSize());
    }
    i = 0;
    if (0 < m_count) {
        do {
            m_images[i].FreeBits();
            i++;
        } while (i < m_count);
    }
    delete[] m_images;
}

// Returns a gallery for these pictures: an existing one with the same file and first
// picture is shared (its user count goes up); otherwise a new one is made. A locked
// request always makes a new, private gallery.
// REVIEW-BUG R-GE-23: the search compares only the file and the first picture
// number, not count, and does not skip private (locked) galleries. Asking for more
// pictures than an existing gallery holds returns the smaller gallery, and drawing
// picture numbers past its end reads outside the m_images array. An ordinary
// request can also share a blackboard's or bubble's private, drawn-on copy.
// 0x00413680
CGallery* CGallery::Get(int fileId, int index, int count, BOOL locked)
{
    CGallery* gallery;
    if (locked == 0) {
        int i = 0;
        void** p = g_galleries.m_pData;
        if (0 < g_galleries.m_nSize) {
            do {
                gallery = (CGallery*)*p;
                if (gallery->m_fileId == fileId && gallery->m_index == index) {
                    gallery->m_refCount = gallery->m_refCount + 1;
                    return gallery;
                }
                i = i + 1;
                p = p + 1;
            } while (i < g_galleries.m_nSize);
        }
    }
    gallery = new CGallery(fileId, index, count, locked);
    return gallery;
}

// One user fewer; the last user's Release deletes the gallery.
// 0x00413740
void CGallery::Release()
{
    if (--m_refCount == 0) {
        delete this;
    }
}

// Save/load. File layout: int count, int fileId, int first picture index,
// int user count, then each CImage (see CImage::Serialize). Pixels are not saved;
// they are read from the sprite file again when needed. The ints use MFC's inline
// buffer code written out.
// 0x00413760
void CGallery::Serialize(CArchive& ar)
{
    if (ar.IsStoring()) {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = m_count;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = m_fileId;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = m_index;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.Flush();
        }
        *(int*)ar.m_lpBufCur = m_refCount;
        ar.m_lpBufCur += 4;

        int i = 0;
        if (0 < m_count) {
            do {
                m_images[i].Serialize(ar);
                i++;
            } while (i < m_count);
        }
    } else {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_count = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_fileId = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_index = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax) {
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        }
        m_refCount = *(int*)ar.m_lpBufCur;
        ar.m_lpBufCur += 4;

// (The NULL test below is a compiler leftover with no effect.)
        int count = m_count;
        CImage* images = new CImage[count];
        if (images == NULL) {
            images = NULL;
        } else {
            images = images;
        }
        m_images = images;

        int i = 0;
        if (0 < m_count) {
            do {
                m_images[i].Serialize(ar);
                i++;
            } while (i < m_count);
        }
    }
}

// Re-colours every picture through a 256-entry colour table (see CImage::Remap).
// 0x00413990
void CGallery::Remap(const BYTE* table)
{
    int i = 0;
    if (0 < m_count)
    {
        do
        {
            CImage* image = &m_images[i];
            i = i + 1;
            image->Remap(table);
        } while (i < m_count);
    }
}

// Start-up: resets the cache counters and loads the text font.
// 0x00414250
void CGallery::InitAll()
{
    g_fileClock = 0;
    g_imageClock = 0;
    g_cachedImages = 0;
    g_cachedBytes = 0;
    CImage::LoadCharset();
}

// Shutdown: closes the sprite files, frees the font and deletes every gallery
// (each destructor removes itself from g_galleries, so the list shrinks to 0).
// 0x00414270
void CGallery::FreeAll()
{
    CloseFiles();
    operator delete(g_charset);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
    while (g_galleries.GetSize() != 0) {
        CGallery* gallery = (CGallery*)g_galleries[0];
        if (gallery != NULL) {
            delete gallery;
        }
    }
}
