// ---- Overview (plain English) ----
// The game's sprites live in "gallery" files on disk. Rather than open and close a file every time an image is
// needed, the game keeps up to 10 gallery files open at once in this small cache; when it needs another one it
// closes the least recently used entry (the lookup code is in cgallery.cpp). This file just defines the cache
// table and the constructor of one entry.
// Creatures.exe (Creatures 1) sprite galleries: the cache of open gallery files (reconstruction). Declaration: src/gallery.h.
// Compiler-generated, not reconstructed as source: 0x00413170 / 0x00413180 the construction of g_fileCache.
#include <windows.h>
#include "gallery.h"

// RE_CLASS(FileCacheEntry)
// RE_HOOK(FileCacheEntry, 0x004131a0)

FileCacheEntry g_fileCache[10];  // 0x0043c328

// An empty cache entry: no file open, never used, no file id.
// 0x004131a0
FileCacheEntry::FileCacheEntry()
{
    file = NULL;
    lastUsed = 0;
    fileId = 0;
}
