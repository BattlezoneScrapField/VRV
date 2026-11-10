#pragma once
// Concurrent extractors (T-791).
//
// The engine can fill a team's scrap bar in two ways, and every shipped ODF
// takes the first: the bar moves segment after segment, so only the generator
// whose segment the bar has reached is paid and a second extractor waits for
// its turn. [ExtractorClass], [RecyclerClass], [RecyclerVehicleClass] and
// [RecyclerVehicleHClass] carry `RunParallel` for the other way (ODF.md: "Scrap
// is generated in parallel for this object, instead of in Scrap Bar sequence"),
// false or absent everywhere.
//
// With it true each generator pays its own scrapDelay into the team's scrap at
// the same time: every scavenger pool (and every recycler) brings its own
// share, each at its own rate and within its own scrapHold. The switch before
// the game (Instant Action, Play Presets, MPI NOW) turns this projection on
// for the mission that starts after it.
#include "RuntimeData.h"
#include <string>
#include <vector>

namespace vrv { namespace parallelscrap {

// The ODF sections whose objects make scrap for their team. A file can hold
// more than one (a mobile recycler carries [RecyclerVehicleClass] and inherits
// the deployed [RecyclerClass]).
inline const char *const kSECTIONS[] = { "extractorclass", "recyclerclass", "recyclervehicleclass", "recyclervehiclehclass" };

// ODF values are sometimes quoted; `true` and "true" mean the same.
inline std::string Plain(const std::string &value)
{
	std::string text = vrv::runtime::Trim(value);
	if(text.size() >= 2 && (text.front() == '"' || text.front() == '\'') && text.back() == text.front())
		text = text.substr(1, text.size() - 2);
	return vrv::runtime::Lower(vrv::runtime::Trim(text));
}

struct Edit
{
	int sections = 0;	// scrap-making sections the file has
	std::vector<std::string> changed;	// the ones that did not say true yet
};

// Sets RunParallel = true in every scrap-making section of one ODF. A file
// without such a section is left exactly as it was (sections 0). The returned
// list names the sections whose value this actually changed.
inline Edit Project(std::string &text)
{
	Edit edit;
	auto lines = vrv::runtime::Lines(text);
	for(const auto *section : kSECTIONS)
	{
		bool present = false;
		for(const auto &line : lines)
			if(vrv::runtime::Section(line) == section) { present = true; break; }
		if(!present) continue;
		++edit.sections;
		// Already on: the line is left exactly as the file had it, so a file
		// without a change comes out identical.
		if(Plain(vrv::runtime::Get(lines, section, "runparallel")) == "true") continue;
		edit.changed.push_back(section);
		vrv::runtime::Set(lines, section, "runparallel", "true");
	}
	if(edit.sections) text = vrv::runtime::Join(lines);
	return edit;
}

}} // namespace vrv::parallelscrap
