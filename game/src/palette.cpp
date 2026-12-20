// ---- Overview (plain English) ----
// The game runs in 256-colour mode. Windows reserves 20 colours (10 at each end of the palette); the other 236 are
// the game's own, loaded from a palette file. This file loads those colours, builds the Windows palette from them,
// and builds "tint tables": a 256-entry lookup that recolours a sprite. Each norn's genome has pigment genes (how
// much red, green and blue) and pigment-bleed genes (hue rotation and red/blue swap); Skeleton::BuildFromGenome
// averages them and calls MakeTintTable, then repaints the norn's body-part sprites through the table so every
// norn gets its own colouring.
// Creatures.exe (Creatures 1) palettes (reconstruction): the game palette's 236 free colors (TintPalette, loaded from a
// palette file), the tint tables that remap them, and the Windows palette made from them (GamePalette). Declarations:
// src/skeleton.h.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "skeleton.h"
#include "sfcapp.h"

// RE_HOOK(TintPalette::Load, 0x00420100)
// RE_HOOK(TintPalette::FindNearest, 0x004201e0)
// RE_HOOK(TintPalette::MakeRamp, 0x00420250)
// RE_HOOK(TintPalette::MakeTintTable, 0x00420340)
// RE_HOOK(LogPalette::LogPalette, 0x00420620)
// RE_HOOK(GamePalette::Create, 0x00420710)

int g_tintTables;  // 0x00439af8

// Loads the 236 game colours from a palette file in the game's palette directory: skips a 30-byte (0x1e) header,
// then reads RGB triples of 6-bit VGA values (0..63), each shifted left by 2 to make 0..252. FALSE if the file is missing.
// REVIEW-QUIRK R-GB-22: `path` is 128 bytes and the name is appended with strcat without a length check, and a
// file shorter than expected is not detected (fgetc's EOF value -1 becomes colour value 252).
// 0x00420100
BOOL TintPalette::Load(LPCSTR name)
{
    char path[128];

    g_app->CopyPath(3, path, FALSE);
    strcat(path, name);

    FILE* file = fopen(path, "rb");
    if (file == NULL) {
        return FALSE;
    }

    fseek(file, 0x1e, SEEK_SET);
    for (int i = 0; i < 236; i++) {
        rgb[i][0] = (BYTE)(fgetc(file) << 2);
        rgb[i][1] = (BYTE)(fgetc(file) << 2);
        rgb[i][2] = (BYTE)(fgetc(file) << 2);
    }
    fclose(file);
    return TRUE;
}

// Returns the palette colour (0..235) closest to (red, green, blue), by squared distance in RGB space. The
// unsigned arithmetic is fine: squaring a "negative" difference wraps back to the right value.
// 0x004201e0
int TintPalette::FindNearest(int red, int green, int blue)
{
    int best = -1;
    unsigned int bestDistance;

    for (int i = 0; i < 236; i++) {
        unsigned int distance = (blue - (unsigned int)rgb[i][2]) * (blue - (unsigned int)rgb[i][2]) +
                                (green - (unsigned int)rgb[i][1]) * (green - (unsigned int)rgb[i][1]) +
                                (red - (unsigned int)rgb[i][0]) * (red - (unsigned int)rgb[i][0]);
        if (best == -1 || distance < bestDistance) {
            best = i;
            bestDistance = distance;
        }
    }
    return best;
}

// Builds a 256-entry curve made of four straight segments through the points c0, c1, c2, c3, c4, placed at inputs
// 0, 64, 128, 192, 256. MakeTintTable uses it to brighten or darken a colour channel smoothly.
// 0x00420250
void TintPalette::MakeRamp(BYTE* table, int c0, int c1, int c2, int c3, int c4)
{
    // four 64-entry linear ramps: c0 -> c1, c1 -> c2, c2 -> c3, c3 -> c4
    int step0 = 0, step1 = 0, step2 = 0, step3 = 0;
    for (int i = 0; i < 64; i++) {
        table[i] = (BYTE)(c0 + step0 / 64);
        table[0x40 + i] = (BYTE)(c1 + step1 / 64);
        table[0x80 + i] = (BYTE)(c2 + step2 / 64);
        table[0xc0 + i] = (BYTE)(c3 + step3 / 64);
        step0 += c1 - c0;
        step1 += c2 - c1;
        step2 += c3 - c2;
        step3 += c4 - c3;
    }
}

// Builds the recolouring table for one norn: table[old colour] = new colour. Each channel goes through a curve that
// pushes it up or down according to its tint (128 = no change); then the hues are rotated (rotation 128 = none;
// below 128 red takes in blue, green takes in red, blue takes in green, above 128 the other way round) and red and
// blue are partly exchanged (swap); finally the nearest palette colour is picked. The 20 Windows colours map to themselves.
// 0x00420340
void TintPalette::MakeTintTable(BYTE* table, BYTE red, BYTE green, BYTE blue, BYTE rotation, BYTE swap)
{
    // each tint (128 = none) moves the middle of its channel's ramp
    int tints[3] = {red, green, blue};
    int points[3][3];
    for (int k = 0; k < 3; k++) {
        // tint 0..255 moves the quarter points by about -20..+20 and the middle point to 96..159
        int shift = (tints[k] * 4 - 0x200) * 5 / 128;
        points[k][0] = shift + 0x40;
        points[k][1] = (tints[k] - 0x80) * 32 / 128 + 0x80;
        points[k][2] = shift + 0xc0;
    }
    BYTE ramps[3][256];
    for (int k = 0; k < 3; k++)
        MakeRamp(ramps[k], 0, points[k][0], points[k][1], points[k][2], 0xff);
    // the system colors map to themselves
    for (int i = 0; i < 10; i++)
        table[i] = (BYTE)i;
    for (int i = 0xf6; i < 0x100; i++)
        table[i] = (BYTE)i;
    // swap 0 or 255: red and blue exchanged, 127.5: unchanged
    // note the names: 'keep' is in fact the weight of the OTHER channel (1.0 = full exchange at swap 0 or 255)
    double distance = fabs((double)swap - 127.5) * (1 / 127.5);
    float keep = (float)distance;
    float exchange = (float)(1.0f - distance);
    for (int i = 0; i < 236; i++) {
        int r = ramps[0][rgb[i][0]];
        int g = ramps[1][rgb[i][1]];
        int b = ramps[2][rgb[i][2]];
        int newRed, newGreen, newBlue;
        // rotation 0..127 turns the hues one way, 128..255 the other
        if (rotation < 0x80) {
            double turn = (127.0 - rotation) * (1 / 127.0);
            double stay = 1.0f - turn;
            newRed = (int)(stay * r + turn * b);
            newGreen = (int)(turn * r + stay * g);
            newBlue = (int)(turn * g + stay * b);
        } else {
            double turn = (rotation - 128.0) * (1 / 127.0);
            double stay = 1.0f - turn;
            newRed = (int)(turn * g + stay * r);
            newGreen = (int)(turn * b + stay * g);
            newBlue = (int)(turn * r + stay * b);
        }
        int swappedRed = (int)(keep * newBlue + exchange * newRed);
        int swappedBlue = (int)(keep * newRed + exchange * newBlue);
        table[i + 10] = (BYTE)(FindNearest(swappedRed, newGreen, swappedBlue) + 10);
    }
    g_tintTables++;
}

// Prepares a 256-entry Windows palette: first realises an all-black palette so the system palette holds only the
// 20 static Windows colours, then copies those 20 into both ends and marks the 236 middle entries PC_NOCOLLAPSE
// (each gets its own hardware slot instead of being merged with an existing colour).
// 0x00420620
LogPalette::LogPalette()
{
    palVersion = 0x300;
    palNumEntries = 256;
    HDC hdc = GetDC(NULL);
    for (int i = 0; i < 256; i++) {
        entries[i].peRed = 0;
        entries[i].peGreen = 0;
        entries[i].peBlue = 0;
        entries[i].peFlags = PC_NOCOLLAPSE;
    }
    // realize an empty palette first, so the system palette is the static colors only
    HPALETTE palette = CreatePalette((LOGPALETTE*)this);
    if (palette != NULL) {
        HPALETTE old = SelectPalette(hdc, palette, FALSE);
        RealizePalette(hdc);
        DeleteObject(SelectPalette(hdc, old, FALSE));
    }
    GetSystemPaletteEntries(hdc, 0, 10, &entries[0]);
    GetSystemPaletteEntries(hdc, 0xf6, 10, &entries[0xf6]);
    for (int i = 0; i < 10; i++)
        entries[i].peFlags = 0;
    for (int i = 10; i < 0xf6; i++)
        entries[i].peFlags = PC_NOCOLLAPSE;
    for (int i = 0xf6; i < 0x100; i++)
        entries[i].peFlags = 0;
    ReleaseDC(NULL, hdc);
}

#ifdef _MSC_VER  // data audit D10 (skeleton.h)
// Empty constructors / destructor of the global palette objects.
// 0x004200f0
TintPalette::TintPalette()
{
}

// 0x004206f0
GamePalette::GamePalette()
{
}

// 0x00420700 `push ebx; mov eax, [ecx]; push eax; call [DeleteObject]; pop ebx; ret`
GamePalette::~GamePalette()
{
    DeleteObject(m_palette);
}
#endif

// Creates the Windows palette: the 20 system colours plus the 236 game colours. Returns FALSE if Windows refuses.
// (A previous m_palette, if any, is not deleted first; it is only created once at start-up.)
// 0x00420710
BOOL GamePalette::Create(const TintPalette* colors)
{
    LogPalette palette;

    for (int i = 0; i < 236; i++) {
        palette.entries[10 + i].peRed   = colors->rgb[i][0];
        palette.entries[10 + i].peGreen = colors->rgb[i][1];
        palette.entries[10 + i].peBlue  = colors->rgb[i][2];
    }

    m_palette = CreatePalette((LOGPALETTE*)&palette);
    return m_palette != NULL;
}
