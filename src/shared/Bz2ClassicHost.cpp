// BZ2 Effects in the game (Bz2ClassicHost.h, Bz2ClassicSource.h, Bz2Classic.h, T-663, P1-03):
// where the player's Battlezone II is (VRV-bz2.txt or default install folders,
// its smtex.pak/data.pak/patch13.pak or loose files), projected at mission start
// with exact effective source dependency evidence returned to the projection cache.
#include <ScriptUtils.h>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "Bz2Classic.h"
#include "Bz2ClassicHost.h"
#include "ExtrasHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace bz2classic {

namespace {

namespace fs = std::filesystem;

std::string LowerName(std::string name) { return runtime::Lower(name); }

// The game's effect files: those whose own text holds a weapon, ordnance or
// explosion class (a craft's ODF is never read from BZ2).
bool EffectText(const std::string &text)
{
	const std::string lower = LowerName(text);
	return lower.find("[weaponclass]") != lower.npos || lower.find("[ordnanceclass]") != lower.npos || lower.find("[explosionclass]") != lower.npos;
}

} // namespace

bool ResolveActiveSource(Source &sourceOut, SourceDependencyEvidence &evidenceOut)
{
	evidenceOut = SourceDependencyEvidence{};
	const int classic = vrv::extras::Chosen("classicfx");
	if(classic != 1)
	{
		evidenceOut.enabled = false;
		evidenceOut.coverageComplete = true;
		return false;
	}
	if(IsNetworkOn() && CountPlayers() > 1)
	{
		evidenceOut.enabled = false;
		evidenceOut.coverageComplete = true;
		return false;
	}
	const std::wstring profile = vrv::profile::Folder();
	const auto logFn = [](const std::string &msg) { VrvLog("%s", msg.c_str()); };
	return ResolveSource(profile.empty() ? fs::path() : fs::path(profile), DefaultCandidates(), sourceOut, evidenceOut, logFn);
}

int Project(
	const std::map<std::string, std::string> &games,
	std::map<std::string, std::string> &projected,
	Source *preResolvedSource,
	SourceDependencyEvidence *evidenceOut)
{
	const int classic = vrv::extras::Chosen("classicfx");
	if(classic != 1)
	{
		if(evidenceOut) { *evidenceOut = SourceDependencyEvidence{}; evidenceOut->enabled = false; evidenceOut->coverageComplete = true; }
		return 0;
	}
	// With other players every machine must load the same ODFs (the engine's
	// asset check compares them), and not all of them have BZ2 or the switch.
	if(IsNetworkOn() && CountPlayers() > 1)
	{
		VrvLog("BZ2 Effects: the game's own in a network game with other players");
		if(evidenceOut) { *evidenceOut = SourceDependencyEvidence{}; evidenceOut->enabled = false; evidenceOut->coverageComplete = true; }
		return 0;
	}

	Source source;
	SourceDependencyEvidence localEvidence;
	Source *activeSource = preResolvedSource;
	SourceDependencyEvidence *activeEvidence = evidenceOut ? evidenceOut : &localEvidence;

	if(!activeSource)
	{
		activeSource = &source;
		if(!ResolveActiveSource(source, *activeEvidence))
		{
			if(activeEvidence->explicitConfigured && !activeEvidence->configuredPath.empty())
				VrvLog("BZ2 Effects: %ls (VRV-bz2.txt) holds no Battlezone II (data.pak or its files)", activeEvidence->configuredPath.c_str());
			else
				VrvLog("BZ2 Effects: on, but no Battlezone II found: its folder goes in the profile's VRV-bz2.txt");
			return 0;
		}
	}
	else if(!activeEvidence->found)
	{
		if(activeEvidence->explicitConfigured && !activeEvidence->configuredPath.empty())
			VrvLog("BZ2 Effects: %ls (VRV-bz2.txt) holds no Battlezone II (data.pak or its files)", activeEvidence->configuredPath.c_str());
		else
			VrvLog("BZ2 Effects: on, but no Battlezone II found: its folder goes in the profile's VRV-bz2.txt");
		return 0;
	}

	std::map<std::string, std::string> cache;
	const Read bz2 = [&](const std::string &name) -> const std::string & {
		const std::string lower = LowerName(name);
		auto found = cache.find(lower);
		if(found == cache.end()) found = cache.emplace(lower, activeSource->Read(lower)).first;
		return found->second;
	};
	std::vector<std::string> names;
	for(const auto &game : games)
		if(game.first.size() > 4 && LowerName(game.first.substr(game.first.size() - 4)) == ".odf" && EffectText(game.second)) names.push_back(game.first);
	const auto files = EffectFiles(names, bz2);
	// BZ2's textures, as the game draws them (Bz2Classic.h Dds).
	std::set<std::string> made;
	int failed = 0;
	for(const auto &texture : Textures(files, bz2))
	{
		const std::string &tga = bz2(texture);
		Image image;
		if(tga.empty()) continue; // a name BZ2 itself lacks (patch13's smoke2.tga): the game's
		if(!DecodeTga(tga, image)) { ++failed; continue; }
		const std::string name = DdsName(OwnTexture(texture));
		if(projected.count(name)) continue;
		projected.emplace(name, Dds(image));
		made.insert(texture);
	}
	int count = 0;
	for(const auto &name : names)
	{
		if(projected.count(name)) continue;
		const auto game = games.find(name);
		std::string out = ProjectFile(name, game->second, bz2, made);
		if(out == game->second) continue;
		projected.emplace(name, std::move(out));
		++count;
	}
	// Refresh effective dependency evidence with every loose file actually consumed during Project.
	FinalizeEvidence(*activeSource, *activeEvidence);
	VrvLog("BZ2 Effects: %d of the game's %d weapon, ordnance and explosion file(s) drawn as BZ2 draws them, %d texture(s)%s, from %ls",
		count, static_cast<int>(names.size()), static_cast<int>(made.size()), failed ? " (some could not be read)" : "", activeSource->Describe().c_str());
	return count;
}

} }
