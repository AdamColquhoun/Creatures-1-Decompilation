// ---- Overview (plain English) ----
// MapData describes the layout of Albia, the game world, as far as the simulation needs it:
//   - the rooms: rectangles of floor space (11 in a new world, at most 40), each indoors or outdoors.
//     Objects and creatures use them to know which floor they stand on and how far they can walk;
//   - the ground level of each 32-pixel-wide column of the world;
//   - the world's 100 bacteria strains, from which creatures catch diseases;
//   - the climate: small per-area "air" (temperature) and "band" values read by creatures and CAOS;
//   - the background picture gallery ("Back", 464 tiles of 144 x 150 pixels).
// It is saved as the first item of the world file (see SFCDoc::Serialize).
//
// Creatures.exe (Creatures 1) world map data (reconstruction). Class declaration: src/mapdata.h.
// Expanded from IMPLEMENT_SERIAL(MapData, CObject, 1) (MFC 4.0, _AFXDLL).
// Compiler-generated, not reconstructed as source: 0x00412810 scalar deleting destructor, 0x00412670 / 0x00412680 the
// AFX_CLASSINIT initializer (static object below),
// 0x00412840 CBacterium's implicit destructor (compiler-generated), EH unwind funclets 0x00412655 / 0x004127de / 0x00412800 / 0x00412881 / 0x00412913 /
// 0x00412935 / 0x00412998 / 0x004129ba.
#include <windows.h>
#include "mapdata.h"
#include "creature.h"

// RE_CLASS(MapData)
// RE_HOOK(CreateObject, 0x004125f0)
// RE_HOOK(GetRuntimeClass, 0x00412690)
// RE_HOOK(MapData, 0x004126c0)
// RE_HOOK(MapData, 0x00412890)
// RE_HOOK(~MapData, 0x00412940)
// RE_HOOK(Serialize, 0x004129d0)
// RE_HOOK(FindRoomUnder, 0x00412c40)
// RE_HOOK(RoomAt, 0x00412cc0)
// RE_HOOK(GetBand, 0x00412d30)
// RE_HOOK(GetAirValue, 0x00412d60)
// RE_HOOK(GetBandValue, 0x00412db0)
// RE_HOOK(InfectRandomCreature, 0x00412de0)
// RE_HOOK(FindRoomIndexUnder, 0x00412e40)

// Rooms of a new world: {left, top, right, bottom}, then 1 = outdoors / 0 = indoors.
// the 11 rooms of a new world (0x00439268)
static const struct RoomData {
    RECT rect;
    int type;
} s_defaultRooms[11] = {
    {{699, 453, 2480, 594}, 1},    {{810, 683, 1869, 787}, 0},    {{760, 310, 1073, 434}, 1},
    {{819, 858, 998, 994}, 0},     {{1255, 971, 2927, 1082}, 0},  {{1469, 798, 1854, 928}, 0},
    {{2164, 604, 2681, 738}, 0},   {{1972, 757, 5874, 933}, 1},   {{4390, 960, 5067, 1132}, 0},
    {{4067, 367, 5855, 526}, 1},   {{5668, 544, 6266, 664}, 1}};
// Boundaries (x positions) between the climate bands of the world, used by GetBand.
static const int s_bands[6] = {0, 1827, 4160, 5000, 6000, 0};             // 0x00439348
// Air (temperature) adjustment for each band, 5 bands per climate row (outdoor rooms only).
static const signed char s_airValues[32] = {                               // 0x00439360, 5 per climate
    0, 1, -1, 1, 0, 0, 2, -1, 1, 0, 0, 3, 0, 1, 0, 0, 0, 0, 1, 0, -1, -1, -1, 1, -1, 0, 0, 0, 0, 0, 0, 0};
// data audit D13: 28 bytes, not 32: the class name "CImage" of the next record starts at 0x0043939c
// Another per-band value, 5 per climate row (read by the CAOS command that asks for it).
static const signed char s_bandValues[28] = {                              // 0x00439380, 5 per climate
    1, 2, 1, 1, 2, 1, 3, 2, 1, 1, -1, -2, -2, -1, -1, -1, -3, -1, -1, -2, 0, 0, 0, 0, 0, 0, 0, 0};

// MFC run-time class plumbing: MapData derives from CObject and can be saved in an archive.
static CRuntimeClass* __stdcall MapData_GetBaseClass()  // 0x00412660
{
    return RUNTIME_CLASS(CObject);
}

const CRuntimeClass MapData::classMapData = {
    "MapData", sizeof(MapData), 1, &MapData::CreateObject, &MapData_GetBaseClass, NULL};
static const AFX_CLASSINIT _init_MapData(RUNTIME_CLASS(MapData));

// Factory used when reading a MapData back from a file.
// 0x004125f0
CObject* __stdcall MapData::CreateObject()
{
    return new MapData;
}

// Returns MapData's run-time class description.
// 0x00412690
CRuntimeClass* MapData::GetRuntimeClass() const
{
    return (CRuntimeClass*)&classMapData;
}

// Reads a MapData from an archive (the ">>" operator IMPLEMENT_SERIAL provides).
// 0x004126a0 (hand-installed: ReAgent's splicer cannot place an operator; in the SKIP list)
CArchive& AFXAPI operator>>(CArchive& ar, MapData*& pOb)
{
    pOb = (MapData*)ar.ReadObject(RUNTIME_CLASS(MapData));
    return ar;
}

// Builds the map of a new world: climate 0, ground level 600 everywhere, the 11 default rooms and the
// background gallery.
// 0x004126c0
MapData::MapData(BOOL newWorld)
{
    m_climate = 0;
    m_unknown04 = 0;
    m_roomCount = 0;

    int i = 0;
    do {
        m_ground[i] = 600;
        i++;
    } while (i < 0x105);

    const RoomData* src = s_defaultRooms;
    Room* room = m_rooms;
    do {
        room->m_rect.left = src->rect.left;
        room->m_rect.top = src->rect.top;
        room->m_rect.right = src->rect.right;
        room->m_rect.bottom = src->rect.bottom;
        room->m_type = src->type;
        src++;
        room++;
    } while (src < s_defaultRooms + 11);

    m_roomCount = 11;
    // 0x6b636142 is the four characters "Back" packed into a DWORD (lowest byte first); 0x1d0 = 464
    // images (8 rows x 58 columns of background tiles).
    m_background = CGallery::Get(0x6b636142, 0, 0x1d0, FALSE);
}

// Empty constructor used when loading: Serialize fills in everything.
// 0x00412890
MapData::MapData()
{
}

// Destructor: lets go of the background gallery (the bacteria are destroyed automatically).
// 0x00412940
MapData::~MapData()
{
    // Implicit, compiler-generated (not source):
    //   - MapData_vftable (0x00433c78) store at entry (virtual ~MapData)
    //   - FUN_00412998: eh vector destructor iterator over m_bacteria[100]
    //   - FUN_004129ba: implicit CObject::~CObject, plus the SEH FS:[0] restore
    // REVIEW-BUG R-GD-37: no NULL check. A MapData made by the empty constructor whose loading failed
    // before m_background was read has an uninitialised pointer here, and Release is then called on
    // garbage when the failed world is cleaned up.
    m_background->Release();
}

// Saves or loads the map. Layout: unknown dword, climate, background gallery (as an object
// reference), room count, each room (16-byte rectangle + type), 261 ground levels, 100 bacteria.
// The inline "if (m_lpBufCur + 4 > m_lpBufMax) Flush / FillBuffer" blocks are how MFC's "ar << int"
// and "ar >> int" look once expanded by the compiler.
// 0x004129d0
void MapData::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(DWORD*)ar.m_lpBufCur = m_unknown04;
        ar.m_lpBufCur += 4;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(int*)ar.m_lpBufCur = m_climate;
        ar.m_lpBufCur += 4;

        ar << m_background;

        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.Flush();
        *(int*)ar.m_lpBufCur = m_roomCount;
        ar.m_lpBufCur += 4;

        int i = 0;
        if (0 < m_roomCount)
        {
            Room* room = m_rooms;
            do
            {
                ar.Write(room, 16);
                if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                    ar.Flush();
                *(int*)ar.m_lpBufCur = room->m_type;
                ar.m_lpBufCur += 4;
                room++;
                i++;
            } while (i < m_roomCount);
        }

        int* ground = m_ground;
        int n = 0x105;
        do
        {
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.Flush();
            *(int*)ar.m_lpBufCur = *ground;
            ground++;
            n--;
            ar.m_lpBufCur += 4;
        } while (n != 0);

        CBacterium* bacterium = m_bacteria;
        n = 100;
        do
        {
            bacterium->Serialize(ar);
            bacterium++;
            n--;
        } while (n != 0);
        return;
    }

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_unknown04 = *(DWORD*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    m_climate = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    ar >> m_background;

    if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
        ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
    int i = 0;
    // REVIEW-BUG R-GD-38: the room count comes from the file and is not checked against the 40 slots
    // of m_rooms; a damaged world file with a larger count overwrites the rest of the map object.
    m_roomCount = *(int*)ar.m_lpBufCur;
    ar.m_lpBufCur += 4;

    if (0 < m_roomCount)
    {
        Room* room = m_rooms;
        do
        {
            ar.Read(room, 16);
            if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
                ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
            i++;
            room->m_type = *(int*)ar.m_lpBufCur;
            ar.m_lpBufCur += 4;
            room++;
        } while (i < m_roomCount);
    }

    int n = 0x105;
    int* ground = m_ground;
    do
    {
        if (ar.m_lpBufCur + 4 > ar.m_lpBufMax)
            ar.FillBuffer(4 - (UINT)(ar.m_lpBufMax - ar.m_lpBufCur));
        *ground = *(int*)ar.m_lpBufCur;
        n--;
        ar.m_lpBufCur += 4;
        ground++;
    } while (n != 0);

    CBacterium* bacterium = m_bacteria;
    n = 100;
    do
    {
        bacterium->Serialize(ar);
        bacterium++;
        n--;
    } while (n != 0);
}

// Finds, among the rooms that span x, the one whose floor (bottom edge) is closest to height y, and
// copies its rectangle to out. If no room spans x, only out->bottom is set (to 9999) and the other
// fields are left as they were.
// 0x00412c40
void MapData::FindRoomUnder(int x, int y, RECT* out)
{
    int i = 0;
    out->bottom = 9999;
    if (0 < m_roomCount) {
        Room* room = m_rooms;
        do {
            if (room->m_rect.left <= x && x <= room->m_rect.right) {
                // (d ^ s) - s with s = d >> 31 is abs(d): compare the distances from y to this room's
                // floor and to the best floor so far.
                int d1 = y - room->m_rect.bottom;
                int s1 = d1 >> 31;
                int d2 = y - out->bottom;
                int s2 = d2 >> 31;
                if ((d1 ^ s1) - s1 < (d2 ^ s2) - s2) {
                    out->left = room->m_rect.left;
                    out->top = room->m_rect.top;
                    out->right = room->m_rect.right;
                    out->bottom = room->m_rect.bottom;
                }
            }
            room++;
            i++;
        } while (i < m_roomCount);
    }
}

// Returns the room containing the point (x, y), or NULL if it is outside every room.
// 0x00412cc0
Room* MapData::RoomAt(int x, int y)
{
    int i = 0;
    if (0 < m_roomCount) {
        RECT* rect = &m_rooms[0].m_rect;
        do {
            POINT pt;
            pt.y = y;
            pt.x = x;
            if (::PtInRect(rect, pt) != 0) {
                return m_rooms + i;
            }
            // Rooms are 20 bytes and a RECT is 16, so "&rect[1].top" (16 + 4 bytes on) is exactly the
            // next room's rectangle: an odd way of writing rect = &next_room->m_rect.
            rect = (RECT*)&rect[1].top;
            i++;
        } while (i < m_roomCount);
    }
    return NULL;
}

// Should return which climate band (0..4) the x position is in, using the boundaries in s_bands.
// 0x00412d30
int MapData::GetBand(int x)
{
    int band = 0;
    // REVIEW-BUG R-GD-39: s_bands[0] is 0, so for every real position (x >= 0) the test fails and
    // band 0 is returned: the climate is the same all across the world and the boundaries 1827 / 4160
    // / 5000 / 6000 are never used. For a negative x the loop walks past the end of s_bands (its last
    // entry is 0, still greater than x) into the tables that follow.
    if (x < s_bands[0]) {
        const int* limit = s_bands;
        do {
            limit++;
            band++;
        } while (x < *limit);
    }
    return band;
}

// Air (temperature) adjustment at a point: outdoors (or outside any room) it depends on the band and
// the current climate; indoors it is 0.
// 0x00412d60
int MapData::GetAirValue(int x, int y)
{
    Room* room = RoomAt(x, y);
    if (room == NULL || room->m_type == 1) {
        int band = GetBand(x);
        return s_airValues[band + m_climate * 5];
    }
    return 0;
}

// The band value at x for the current climate (y is not used).
// 0x00412db0
int MapData::GetBandValue(int x, int y)
{
    return s_bandValues[GetBand(x) + m_climate * 5];
}

// Called every 128 ticks (SFCDoc::SlowTick): with a 1 in 501 chance (1 in 251 when the computer is
// busy, so a slow machine, which runs fewer ticks per minute, still gets about as many diseases per
// minute) a random creature catches a random one of the world's 100 bacteria.
// 0x00412de0
void MapData::InfectRandomCreature()
{
    int count = g_creatures.GetSize();
    if (count != 0) {
        int odds = 500;
        if (g_idleAverage < 100) {
            odds = 250;
        }
        if (rand() % (odds + 1) == 0) {
            // The creature's m_alive / m_dead state is not checked: dead bodies can be picked too.
            Creature* creature = (Creature*)g_creatures[rand() % count];
            m_bacteria[rand() % 100].Infect(creature);
        }
    }
}

// Meant as the index version of FindRoomUnder: returns the number of a room spanning x, or -1.
// 0x00412e40
int MapData::FindRoomIndexUnder(int x, int y)
{
    int i = 0;
    if (0 < m_roomCount) {
        Room* room = m_rooms;
        do {
            if (room->m_rect.left <= x && x <= room->m_rect.right) {
                int d1 = y - room->m_rect.bottom;
                int s1 = d1 >> 31;
                // REVIEW-QUIRK R-GD-40: unlike FindRoomUnder, this compares against the fixed 9999, not the
                // best room so far, so it returns the FIRST room spanning x (almost any room is closer
                // than 9999), not the nearest one. Only used for the room number in the creature status
                // text sent to the kits, which can therefore name the wrong room.
                int d2 = y - 9999;
                int s2 = d2 >> 31;
                if ((d1 ^ s1) - s1 < (d2 ^ s2) - s2) {
                    return i;
                }
            }
            room++;
            i++;
        } while (i < m_roomCount);
    }
    return -1;
}
