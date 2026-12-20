// ---- Overview (plain English) ----
// A Room is one rectangle of the world map (see mapdata.h), with a type (e.g. inside / outside); rooms define
// where objects and creatures may move and the floor they stand on. The constructor does nothing: rooms are
// filled in when the map is loaded or by the CAOS command ROOM.
//
// Creatures.exe (Creatures 1) world map data: the room records (reconstruction). Declaration: src/mapdata.h.
#include <windows.h>
#include "mapdata.h"

// RE_CLASS(Room)
// RE_HOOK(Room, 0x00412830)

// Empty constructor (the members are set when the map is loaded).
// 0x00412830
Room::Room()
{
}
