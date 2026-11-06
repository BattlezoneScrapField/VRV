#pragma once
// BZ2 Effects in the game (Bz2Classic.h, T-663): the player's own Battlezone II
// found and read at a mission start, its weapon look projected over the game's.
#include <map>
#include <string>

namespace vrv { namespace bz2classic {

// A mission start (WorkshopBootstrap.cpp, before the weapon effects): with
// the BZ2 Effects switch on (VRV Extras) and the player's Battlezone II found,
// every weapon, ordnance and explosion ODF of the game's (Games: its ODFs by
// name, their text) that BZ2 has gets BZ2's drawn sections, and BZ2's
// textures go beside them under names of their own (vrvbz2_*.dds); into
// Projected, never over a file already there. The ODFs projected, 0 when off
// or without BZ2 (VRV.log says which).
int Project(const std::map<std::string, std::string> &games, std::map<std::string, std::string> &projected);

} }
