// T-791: the concurrent extractors projection. RunParallel = true in every
// scrap-making section of an ODF, and nothing else touched.
#include "ParallelScrap.h"
#include <iostream>
#include <string>
using namespace vrv::parallelscrap;
using namespace vrv::runtime;

static int checks = 0;
static void Check(bool ok, const char *what = "") { ++checks; if(!ok) throw std::runtime_error(std::string("check ") + std::to_string(checks) + (what[0] ? std::string(": ") + what : std::string())); }

static int Count(const std::string &text, const std::string &part)
{
	int n = 0;
	for(size_t at = 0; (at = text.find(part, at)) != std::string::npos; at += part.size()) ++n;
	return n;
}

int main()
{
	try
	{
		// A stock extractor: the key lands inside [ExtractorClass], the rest of
		// the file is kept byte for byte (comments and other keys included).
		std::string extractor =
			"// Extractor\r\n[GameObjectClass]\r\nclassLabel = \"extractor\"\r\nscrapCost = 20\r\n\r\n"
			"[BuildingClass]\r\nbldEdge = \"wwww\"\r\n\r\n"
			"[ExtractorClass]\r\ninitDelay = 12.0\r\nscrapDelay = 1.0\r\nscrapHold = 20\r\ndetectRange = 100\r\n";
		const std::string untouched = extractor;
		const Edit edit = Project(extractor);
		Check(edit.sections == 1 && edit.changed.size() == 1 && edit.changed[0] == "extractorclass");
		Check(extractor != untouched);
		Check(extractor.find("runparallel = true // VRV") != std::string::npos);
		Check(Get(Lines(extractor), "extractorclass", "runparallel") == "true");
		Check(Get(Lines(extractor), "extractorclass", "scrapdelay") == "1.0");
		Check(Get(Lines(extractor), "extractorclass", "scraphold") == "20");
		Check(Get(Lines(extractor), "gameobjectclass", "scrapcost") == "20");
		Check(Lines(extractor).size() == Lines(untouched).size() + 1);
		Check(extractor.find("// Extractor") != std::string::npos, "comments stay");
		// The key is in the right section, not merely somewhere.
		const auto lines = Lines(extractor);
		std::string where;
		for(const auto &line : lines)
		{
			const auto s = Section(line);
			if(!s.empty()) where = s;
			else if(Key(line) == "runparallel") Check(where == "extractorclass");
		}

		// Every scrap-making class of a mobile recycler, and its inherited ones.
		std::string recycler =
			"[GameObjectClass]\r\nclassLabel = \"recyclervehicle\"\r\n"
			"[RecyclerVehicleClass]\r\nscrapHold = 40\r\n"
			"[ExtractorClass]\r\nscrapDelay = 0.5\r\n[CraftClass]\r\nvelocForward = 10.0\r\n";
		const Edit multi = Project(recycler);
		Check(multi.sections == 2 && multi.changed.size() == 2);
		Check(Get(Lines(recycler), "recyclervehicleclass", "runparallel") == "true");
		Check(Get(Lines(recycler), "extractorclass", "runparallel") == "true");
		Check(Get(Lines(recycler), "craftclass", "runparallel").empty());

		// Already on: no change reported, the file comes out as it was.
		std::string on = "[ExtractorClass]\r\nRunParallel = true\r\nscrapDelay = 1.0\r\n";
		const std::string onBefore = on;
		const Edit already = Project(on);
		Check(already.sections == 1 && already.changed.empty());
		Check(on == onBefore);

		// An explicit false (any case, quoted or not) is turned on.
		for(const char *value : { "false", "False", "0", "\"false\"", "no" })
		{
			std::string off = std::string("[RecyclerClass]\r\nscrapHold = 40\r\nRunParallel = ") + value + "\r\n";
			const Edit changed = Project(off);
			Check(changed.sections == 1 && changed.changed.size() == 1);
			Check(Get(Lines(off), "recyclerclass", "runparallel") == "true");
			Check(Get(Lines(off), "recyclerclass", "scraphold") == "40");
		}
		// Quoted true counts as on.
		std::string quoted = "[RecyclerVehicleHClass]\r\nRunParallel = \"true\"\r\n";
		Check(Project(quoted).changed.empty());

		// A file without a scrap section is untouched (sections 0).
		std::string craft = "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\n[CraftClass]\r\ncanHunt = 0\r\n";
		const std::string craftBefore = craft;
		const Edit none = Project(craft);
		Check(none.sections == 0 && none.changed.empty());
		Check(craft == craftBefore);

		// A section named in a comment is not a section.
		std::string comment = "; [ExtractorClass]\r\n// [ExtractorClass]\r\n[GameObjectClass]\r\nclassLabel = \"x\"\r\n";
		Check(Project(comment).sections == 0);
		Check(comment.find("runparallel") == std::string::npos);

		// Running it again changes nothing: a projection is idempotent.
		std::string twice = "[ExtractorClass]\r\nscrapDelay = 1.0\r\n";
		Project(twice);
		const std::string onceProjected = twice;
		Check(Project(twice).changed.empty());
		Check(twice == onceProjected && Count(twice, "runparallel") == 1);

		// The four class kinds the engine documents are all covered.
		std::string all;
		for(const char *name : kSECTIONS)
		{
			all += "[";
			all += name;
			all += "]\r\nscrapHold = 10\r\n";
		}
		Check(Project(all).sections == 4);
		for(const char *name : kSECTIONS) Check(Get(Lines(all), name, "runparallel") == "true");

		std::cout << "PASS: " << checks << " parallel-scrap checks\n";
		return 0;
	}
	catch(const std::exception &error)
	{
		std::cerr << error.what() << "\n";
		return 1;
	}
}
