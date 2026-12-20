// ---- Overview (plain English) ----
// Declaration of MapData, the simulation's map of the world: rooms (floor areas), ground heights,
// the bacteria pool, the climate and the background gallery (see mapdata.cpp).
//
// Creatures.exe (Creatures 1) world map data (reconstruction): the rooms of Albia, the ground level of every 32-pixel
// column, the pool of 100 bacteria and the background gallery. Members are in src/mapdata.cpp; the DECLARE_SERIAL
// members are written out.
#pragma once
#include "mfc_app.h"
#include "layout_check.h"
#include "bacterium.h"
#include "gallery.h"

#pragma pack(push, 1)
// One room: a rectangle of the world whose bottom edge is the floor, and whether it is outdoors.
struct Room {      // 0x14 bytes
    RECT m_rect;   // +0x00
    int m_type;    // +0x10 1 = outdoors
    Room();        // 0x00412830 (empty; src/room.cpp)
};

// The world map. One instance per world, reached through g_mapData; saved first in the world file.
class MapData : public CObject {  // 0xbf8 bytes, vtable 0x00433c78, CRuntimeClass 0x00439250
public:
    // DECLARE_SERIAL members first: GetRuntimeClass is the first virtual, so its definition owns the vtable
    static CObject* __stdcall CreateObject();        // 0x004125f0
    static const CRuntimeClass classMapData;         // 0x00439250 (its _GetBaseClass, 0x00412660, returns RUNTIME_CLASS(CObject))
    virtual CRuntimeClass* GetRuntimeClass() const;  // vtable +0x00, 0x00412690

    DWORD m_unknown04;           // +0x004 0 when constructed, saved
    int m_roomCount;             // +0x008
    // The rooms in use (m_roomCount of the 40 slots).
    Room m_rooms[40];            // +0x00c
    int m_ground[0x105];         // +0x32c ground level of each 32-pixel column of the 0x20a0-wide world (600 at start)
    // The world's disease strains; creatures are infected with copies of these.
    CBacterium m_bacteria[100];  // +0x740
    int m_climate;               // +0xbf0 row of the climate tables (0 at start)
    CGallery* m_background;      // +0xbf4 the "Back" gallery

    MapData();                                   // 0x00412890 (for CreateObject: the members only)
    MapData(BOOL newWorld);                      // 0x004126c0 (the argument is not used; new MapData(TRUE) 0x00401bd6)
    virtual ~MapData();                          // 0x00412940 (scalar deleting destructor 0x00412810, vtable +0x04)
    virtual void Serialize(CArchive& ar);        // 0x004129d0, vtable +0x08
    void FindRoomUnder(int x, int y, RECT* out);  // 0x00412c40 the room whose bottom is nearest to y at x
    Room* RoomAt(int x, int y);                  // 0x00412cc0
    int GetBand(int x);                          // 0x00412d30
    int GetAirValue(int x, int y);               // 0x00412d60
    int GetBandValue(int x, int y);              // 0x00412db0 (y is not used)
    void InfectRandomCreature();                 // 0x00412de0
    int FindRoomIndexUnder(int x, int y);        // 0x00412e40
};
#pragma pack(pop)
CArchive& AFXAPI operator>>(CArchive& ar, MapData*& pOb);  // 0x004126a0 (IMPLEMENT_SERIAL)

extern MapData* g_mapData;     // 0x0043b09c
extern CObArray g_population;  // 0x0043b0a8 the creatures in the world (Creature::Dropped / Kill remove; the genome constructor balances sexes over it)
extern CObArray g_creatures;  // 0x0043b088 every constructed creature (Creature::AddToCreatureList / RemoveFromCreatureList)
extern int g_idleAverage;         // 0x0043a180 a smoothed world value (InfectRandomCreature infects more often below 100)
VALIDATE_SIZE(Room, 0x14);
VALIDATE_SIZE(MapData, 0xbf8);
VALIDATE_OFFSET(MapData, m_ground, 0x32c);
VALIDATE_OFFSET(MapData, m_bacteria, 0x740);
VALIDATE_OFFSET(MapData, m_climate, 0xbf0);
