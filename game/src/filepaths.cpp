// ---- Overview (plain English) ----
// Builds the file names of the game's data files. Most data files are named after
// a 4-character "moniker" plus an extension, e.g. sprite "A0A0.SPR" or genome
// files in the Genetics folder. A file can live in two places: the main ("machine")
// folder from the registry, or the player's own ("user") copy of the folder;
// IsFileLocal checks the user folder first and MakeFilePath builds the final path.
// LocateFile checks that a file exists and, if allowed, asks for the CD.
// All three return pointers into static buffers, so each call overwrites the last.
// Creatures.exe (Creatures 1) moniker file paths and file lookup (reconstruction).
// Declarations: src/skeleton.h. Free functions only.
#include <windows.h>
#include <string.h>
#include <io.h>
#include "skeleton.h"
#include "sfcapp.h"
#include "registry.h"

// RE_HOOK(IsFileLocal, 0x00411a10)
// RE_HOOK(MakeFilePath, 0x00411b30)
// RE_HOOK(LocateFile, 0x00411bc0)

// The template file names: the 4 '#' are replaced by the moniker's bytes, and the
// 3 letters after the '.' by the extension.
char g_localFileName[] = "####.SPR";  // 0x00439180 IsFileLocal's file name: moniker bytes, '.', extension
char g_fileName[] = "####.SPR";       // 0x00439190 MakeFilePath's
char g_filePath[128];                 // 0x0043bf10 MakeFilePath's result
char g_localFilePath[128];            // 0x0043bf90 IsFileLocal's path
char g_localTestPath[260];            // 0x0043c010 IsFileLocal's probe of the local directory
// data audit D14: 0x80 bytes, not MAX_PATH: keyboard.cpp's g_keyboardText starts at 0x0043c1b0 (its code addresses it
// directly, 0x0041217e ..), as g_filePath / g_localFilePath are 0x80 apart
// QUIRK-4: LocateFile strcpy / strcat an unbounded path (and "<CD Drive>\" + the path) into it; in Creatures.exe a
// path of 128 characters or more runs on into g_keyboardText
char g_locatedPath[128];              // 0x0043c130 LocateFile's result

// Returns TRUE if the file for this moniker and extension exists in the user's copy
// of folder number dir (see SFCApp::m_paths: 0 main, 1 sound, ... 4 images,
// 5 genetics, 6 body data, 7 programs). dir = -1 means "no folder". The caller
// passes the result on to MakeFilePath to pick the folder. Only probes when flag is TRUE.
// 0x00411a10
BOOL IsFileLocal(DWORD moniker, const char* ext, int dir, BOOL flag)
{
    int i;

// The moniker is a DWORD holding 4 characters; copy them in memory order.
    for (i = 0; i < 4; i++) {
        g_localFileName[i] = ((char*)&moniker)[i];
    }
// Overwrite "SPR" with the 3-letter extension (position 5 = after "####.").
    for (i = 0; i < 3; i++) {
        g_localFileName[5 + i] = ext[i];
    }

    if (dir == -1) {
        g_localFilePath[0] = 0;
    } else {
        g_app->CopyPath(dir, g_localFilePath, flag);
// flag TRUE: CopyPath gave the user folder; try opening the file there.
        if (flag) {
            strcpy(g_localTestPath, g_localFilePath);
            strcat(g_localTestPath, g_localFileName);
            int handle = _open(g_localTestPath, 0);  // 0 = _O_RDONLY
            if (handle != -1) {
                _close(handle);
                return TRUE;
            }
        }
    }

// REVIEW-QUIRK R-GE-02: g_localFilePath is completed here but nothing ever reads
// it; only the TRUE/FALSE result is used. (On the TRUE path it is left without
// the file name.) Dead work, harmless.
    strcat(g_localFilePath, g_localFileName);
    return FALSE;
}

// Returns "<folder>\<moniker>.<ext>" for folder number dir; flag TRUE picks the
// user's copy of the folder, FALSE the main one; dir = -1 gives just the file name.
// Result is the static g_filePath (128 bytes; CopyPath's folder must leave room).
// 0x00411b30
char* MakeFilePath(DWORD moniker, const char* ext, int dir, BOOL flag)
{
    int i;
    for (i = 0; i < 4; i++)
        g_fileName[i] = ((char*)&moniker)[i];
    for (i = 0; i < 3; i++)
        g_fileName[5 + i] = ext[i];
    if (dir == -1)
        g_filePath[0] = 0;
    else
        g_app->CopyPath(dir, g_filePath, flag);
    strcat(g_filePath, g_fileName);
    return g_filePath;
}

// Returns path if the file exists. Otherwise, unless quiet, it asks the player to
// insert the CD: it waits (Retry/Cancel box 0xef14) until "<CD drive>\Genetics"
// exists, then tries the same path with the drive letter replaced by the CD's.
// Returns NULL if the file can't be found.
// REVIEW-QUIRK R-GE-03: the only callers (skeleton.cpp) pass quiet = TRUE, so the
// whole "insert the CD" part below is dead code in this build.
// 0x00411bc0
char* LocateFile(const char* path, BOOL quiet)
{
    char drive[64];
    CFileStatus status;

    strcpy(g_locatedPath, path);
    if (CFile::GetStatus(g_locatedPath, status))
        return g_locatedPath;

    if (quiet)
        return NULL;

// The CD drive letter from the registry, "D:" if not set.
    g_registry.GetString(TRUE, "CD Drive", drive, 32, "D:");
    strcat(drive, "\\");
    strcpy(g_locatedPath, drive);
    strcat(g_locatedPath, "Genetics");

    while (!CFile::GetStatus(g_locatedPath, status)) {
        if (AfxMessageBox(0xef14, MB_RETRYCANCEL | MB_ICONEXCLAMATION, (UINT)-1) == IDCANCEL)
            return NULL;
    }

    strcpy(g_locatedPath, drive);
// Assumes an absolute path "X:\..." and drops its first 3 characters, so the rest
// of the path is looked up from the root of the CD.
    if (path[1] == ':')
        path += 3;
    strcat(g_locatedPath, path);

    if (!CFile::GetStatus(g_locatedPath, status))
        return NULL;

    return g_locatedPath;
}
