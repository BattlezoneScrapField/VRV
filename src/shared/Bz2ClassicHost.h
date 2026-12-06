#pragma once
// BZ2 Effects in the game (Bz2Classic.h, Bz2ClassicSource.h, T-663, P1-03):
// the player's own Battlezone II found and read at a mission start, its weapon
// look projected over the game's, returning authoritative source dependency
// evidence for the runtime projection cache.
#include "Bz2ClassicSource.h"
#include <map>
#include <string>

namespace vrv { namespace bz2classic {

// Resolve the active Battlezone II installation using the single authoritative
// Source::Open contract (respecting classicfx == 1 and network player count).
bool ResolveActiveSource(Source &sourceOut, SourceDependencyEvidence &evidenceOut);

// Project BZ2 weapon/ordnance/explosion effects into Projected using either an
// already-resolved Source/evidence pair (zero duplicate discovery) or resolving
// on demand when preResolvedSource is null.
int Project(
    const std::map<std::string, std::string> &games,
    std::map<std::string, std::string> &projected,
    Source *preResolvedSource = nullptr,
    SourceDependencyEvidence *evidenceOut = nullptr);

} }
