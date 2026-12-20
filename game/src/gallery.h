// ---- Overview (plain English) ----
// Sprite pictures. Every picture in the game (creatures' body parts, objects, the
// background, ...) comes from a sprite file "<name>.SPR" in the Images folder. A
// CGallery is a run of consecutive pictures from one file; a CImage is one picture
// (8-bit pixels, one byte per pixel, 0 = transparent). Galleries are shared between
// objects that use the same pictures and counted, unless "locked" (a private copy
// an object can draw on, e.g. a blackboard or speech bubble).
// Picture pixels are only read from disk when first drawn, and the least recently
// used ones are thrown out again when more than 700000 bytes are loaded. Up to 10
// sprite files are kept open at once (g_fileCache).
// This header also declares the tiny bitmap font (CHARSET.DTA) used to write text
// into pictures, and the two blitters (copy routines) in blit.cpp.
// Creatures.exe (Creatures 1) sprite galleries (reconstruction): a CGallery is one gallery (image set) of a
// gallery file, kept in g_galleries and shared by reference count; each CImage is one sprite. Bits of file-backed
// images are loaded on demand and purged least recently used first when the cache passes 700000 bytes.
// Members are in src/gallery.cpp; the DECLARE_SERIAL members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"

class CGallery;

#pragma pack(push, 1)
// One picture: size, where its pixels are in the sprite file, and the pixels
// themselves while they are loaded.
class CImage : public CObject {  // 0x1d bytes, vtable 0x00433cc0, CRuntimeClass 0x004393c8
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00412f80
    static const CRuntimeClass classCImage;          // 0x004393c8 (its _GetBaseClass, 0x00412ff0, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00413020

    enum { BITS_CACHED = 1, BITS_OWNED = 2, BITS_LOCKED = 4 };
    CGallery* m_gallery;  // +0x04
    BYTE m_flags;         // +0x08 BITS_*: CACHED = m_bits loaded from the gallery file (purgeable unless LOCKED),
                          //       OWNED = m_bits allocated for the image itself
    BYTE* m_bits;         // +0x09 m_width * m_height bytes, one per pixel
    int m_width;          // +0x0d
    int m_height;         // +0x11
    DWORD m_offset;       // +0x15 offset of the bits in the gallery file
    DWORD m_lastUsed;     // +0x19 g_imageClock at the last Touch

    CImage();                              // 0x004139c0
    virtual ~CImage();                     // 0x00413a40 (scalar / vector deleting destructor 0x00413560, vtable +0x04)
    virtual void Serialize(CArchive& ar);  // 0x00413ac0, vtable +0x08
    void FreeBits();                       // 0x00413aa0
    BYTE* Touch();                         // 0x00413c50 marks the image used and returns its bits (loading them)
    void Draw(void* target, int x, int y, RECT* view, RECT* clip, int flags);  // 0x00413c70
    void Fill(int left, int top, int right, int bottom, BYTE color);         // 0x00413e20
    void DrawString(int x, int y, const char* text, BYTE color0, BYTE color1, BYTE color2);  // 0x00413ea0
    void Remap(const BYTE* table);         // 0x00413f80
    BYTE* LoadBits();                      // 0x00413fb0 reads the bits from the gallery file (via GetFile)
    BYTE* AllocBits();                     // 0x00414000
    static void PurgeOldest();             // 0x00414060
    void PurgeBits();                      // 0x004140d0
    static void LoadCharset();             // 0x00414120 reads CHARSET.DTA (glyphs, then widths)
    static short TextWidth(const unsigned char* text);  // 0x00414210
};

// A run of pictures from one sprite file, shared by reference count.
class CGallery : public CObject {  // 0x18 bytes, vtable 0x00433ca8, CRuntimeClass 0x004393b0
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x00412eb0
    static const CRuntimeClass classCGallery;        // 0x004393b0 (its _GetBaseClass, 0x00412f20, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00412f50

    CImage* m_images;  // +0x04 the images (array new: count at m_images[-4 bytes])
    int m_count;       // +0x08
    int m_fileId;      // +0x0c gallery file (four-character name)
// (Constructed with Seek(index * 8 + 2): this is the number of the gallery's first
// picture in the file.)
    int m_index;       // +0x10 gallery number in the file
    int m_refCount;    // +0x14

    CGallery();                                                 // 0x00413320
    CGallery(int fileId, int index, int count, BOOL locked);    // 0x004133c0 reads the image headers
    virtual ~CGallery();                                        // 0x004135c0 (scalar deleting destructor 0x004133a0, vtable +0x04)
    static CGallery* Get(int fileId, int index, int count, BOOL locked);  // 0x00413680 shared unless locked
    void Release();                                             // 0x00413740
    virtual void Serialize(CArchive& ar);                       // 0x00413760, vtable +0x08
    void Remap(const BYTE* table);                              // 0x00413990
    static CFile* GetFile(int fileId);                          // 0x004131b0 opens / caches the gallery file
    static void CloseFiles();                                   // 0x004132e0
    static void InitAll();                                      // 0x00414250
    static void FreeAll();                                      // 0x00414270
};

// One slot of the open-file cache: which sprite file, its open CFile, and when it was
// last used (for least-recently-used replacement).
struct FileCacheEntry {  // 12 bytes, g_fileCache[10] 0x0043c328 (constructed at startup, 0x00413170 / 0x00413180)
    int fileId;          // +0x00
    CFile* file;         // +0x04
    DWORD lastUsed;      // +0x08 g_fileClock at the last use
    FileCacheEntry();    // 0x004131a0
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, CGallery*& pOb);  // 0x00412f60 (IMPLEMENT_SERIAL)

extern FileCacheEntry g_fileCache[10];  // 0x0043c328
extern DWORD g_fileClock;               // 0x004393e0

extern CPtrArray g_galleries;    // 0x0043c310 every loaded CGallery
extern DWORD g_imageClock;       // 0x004393e4 Touch counter
extern DWORD g_cachedImages;     // 0x004393e8 images with BITS_CACHED
extern DWORD g_cachedBytes;      // 0x004393ec their bytes (each size rounded up to even)
extern BYTE* g_charset;          // 0x0043c324 font: 6 x 12 glyph cells (0x48 bytes per char, values 0..2 = color index)
extern WORD g_charWidths[128];   // 0x0043c210 advance - 1 of each char

// blitters (src/blit.cpp; src pitch / dst pitch in bytes, width and height at least 1)
void BlitTransparent(const BYTE* src, int sx, int sy, int srcPitch, void* dst, int dx, int dy, int dstPitch,
                     int width, int height);  // 0x00414c20 copies the non-zero pixels
void BlitOpaque(const BYTE* src, int sx, int sy, int srcPitch, void* dst, int dx, int dy, int dstPitch,
                int width, int height);       // 0x00414ca0
VALIDATE_SIZE(CImage, 0x1d);
VALIDATE_OFFSET(CImage, m_bits, 0x09);
VALIDATE_OFFSET(CImage, m_lastUsed, 0x19);
VALIDATE_SIZE(CGallery, 0x18);
