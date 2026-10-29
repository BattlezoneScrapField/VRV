// Chillzone (src/shared/Chillzone.h, T-493) without the game. Arguments: the
// map's .inf, the recipe (mod/Data/Chillzone/vrv_chillzone.txt) and, when
// the game is installed, a file listing "<name>.odf|<path>" of the installed
// ODFs, by which every kind of the recipe is made as the startup makes it.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#include "Chillzone.h"

using namespace vrv::chillzone;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }
template<class F> static void Reject(F action, const char *label) { bool rejected = false; try { action(); } catch(const std::exception &) { rejected = true; } Check(rejected, label); }
static std::string Read(const std::string &path) { std::ifstream f(path, std::ios::binary); if(!f) { std::fprintf(stderr, "missing %s\n", path.c_str()); std::exit(2); } return std::string(std::istreambuf_iterator<char>(f), {}); }
static bool Has(const std::string &text, const std::string &part) { return text.find(part) != std::string::npos; }

int main(int argc, char **argv)
{
	if(argc != 3 && argc != 4) { std::fprintf(stderr, "usage: map.inf recipe.txt [installed.list]\n"); return 2; }
	const std::string inf = Read(argv[1]);

	// The map's own settings.
	Check(Chill(inf), "the map's .inf says Chillzone");
	Check(!Chill("[VRV]\r\nsandbox = 1\r\n") && !Chill("[DESCRIPTION]\r\nchill = 1\r\n"), "only [VRV] chill = 1 is Chillzone");
	Check(Number(inf, "spawnx", 0.0f) == 960.0f && Number(inf, "spawnz", 0.0f) == -198.0f, "the start, comments after it");
	Check(Number("[VRV]\r\nspawnx = 1e999x\r\n", "spawnx", 7.0f) == 7.0f, "a broken number is the fallback");
	const auto hostile = Hostile(inf);
	Check(hostile.size() == 3 && hostile.count(5) && hostile.count(13) && hostile.count(14), "the map's opponents 5 13 14");
	Check(Hostile("[VRV]\r\nhostile = 0 16 x 3\r\n") == std::set<int>({ 3 }), "only teams 1..15");

	// The inf's player teams are all on the players' side.
	for(int slot = 35; slot <= 44; ++slot)
	{
		const auto at = inf.find("\nivar" + std::to_string(slot) + " = ");
		Check(at != std::string::npos, "a team for every player slot");
		const int team = atoi(inf.c_str() + at + 9);
		Check(team >= 1 && team <= 15 && !hostile.count(team), "no player on an opponent's team");
	}

	// The craft of each race; any other race rides the ISDF scout.
	Check(!strcmp(RideOf('i').odf, "ivscout_vsr_n") && !strcmp(RideOf('f').odf, "fvscout_vsr_n") && !strcmp(RideOf('e').odf, "evscout_vsr_n"), "the race's craft");
	Check(RideOf('c').race == 'i' && RideOf(0).race == 'i', "another race rides the ISDF scout");

	// Every team its own place on the ring, the same each time.
	std::set<std::pair<int, int>> spots;
	for(int team = 1; team <= 12; ++team)
	{
		float x = 0, z = 0, x2 = 0, z2 = 0;
		Spot(team, 960.0f, -198.0f, x, z);
		Spot(team, 960.0f, -198.0f, x2, z2);
		Check(x == x2 && z == z2, "a team's place is the same each time");
		const float dx = x - 960.0f, dz = z + 198.0f;
		Check(dx * dx + dz * dz > 899.0f && dx * dx + dz * dz < 901.0f, "30 m from the start");
		spots.insert({ static_cast<int>(x * 10), static_cast<int>(z * 10) });
	}
	Check(spots.size() == 12, "twelve teams, twelve places");

	// The recipe as shipped.
	const auto recipe = ParseRecipe(Read(argv[2]));
	Check(recipe.kinds.size() == 105, "the owner's 105 kinds");
	Check(recipe.weapons.size() == 5 && recipe.weapons.at("gminigun_c") == "vrvcz_gminigun_c", "five weapons of the owner's");
	Check(Mapped(recipe, "GMINIGUN_C.odf") == "vrvcz_gminigun_c" && Mapped(recipe, "gatstabvsr_c").empty(), "a game's weapon and the map's");
	Reject([] { ParseRecipe("odf a a g\r\n"); }, "a kind of itself");
	Reject([] { ParseRecipe("odf a b gx\r\n"); }, "an unknown flag");
	Reject([] { ParseRecipe("// nothing\r\n"); }, "a recipe without kinds");
	Reject([] { ParseRecipe("odf a/b c g\r\n"); }, "a name with a path");

	// A kind made from a fake installed set: the owner's lines, no wreck, the
	// weapon its grandparent names in its place, its own weapon kept.
	std::map<std::string, std::string> fake = {
		{ "ivtank.odf", "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\nweaponName2 = \"gminigun_c\"\r\n[CraftClass]\r\nengageRange = 120\r\n" },
		{ "ivtank_vsr.odf", "[GameObjectClass]\r\nclassLabel=\"ivtank\"\r\nweaponName1=\"gatstabvsr_c\"\r\n\r\n[CraftClass]\r\nengageRange=140\r\n" },
		{ "ibsbay_vsr.odf", "[GameObjectClass]\r\nclassLabel = \"ibsbay\"\r\n" },
	};
	const auto fakeRead = [&](const std::string &name) { const auto it = fake.find(name); return it == fake.end() ? std::string() : it->second; };
	std::vector<std::string> missing;
	const auto made = Project(ParseRecipe("odf ivtank_vsr_n ivtank_vsr gc\r\nodf ibsbay_vsr_n ibsbay_vsr g\r\nodf gone_n gone gc\r\nweapon gminigun_c vrvcz_gminigun_c\r\n"), fakeRead, &missing);
	Check(made.size() == 2 && missing.size() == 1 && missing[0] == "gone_n", "a kind without its parent is left out");
	const auto ini = vrv::runtime::ParseIni(made.at("ivtank_vsr_n.odf"));
	Check(vrv::runtime::IniValue(ini, "gameobjectclass", "classlabel") == "\"ivtank\"", "the parent's own lines stay");
	Check(vrv::runtime::IniValue(ini, "gameobjectclass", "candropscrap") == "false" && vrv::runtime::IniValue(ini, "gameobjectclass", "leaveexplodescorch") == "false", "no scrap, no scorch");
	Check(vrv::runtime::IniValue(ini, "craftclass", "canaieject") == "false" && vrv::runtime::IniValue(ini, "craftclass", "ejectratio") == "0.0", "the pilot stays");
	Check(vrv::runtime::IniValue(ini, "craftclass", "engagerange") == "140", "the craft section keeps its own keys");
	Check(vrv::runtime::IniValue(ini, "vrvwreck", "odf") == "\"none\"", "no VRV wreck");
	Check(vrv::runtime::IniValue(ini, "gameobjectclass", "weaponname2") == "\"vrvcz_gminigun_c\"", "the inherited minigun is the owner's");
	Check(vrv::runtime::IniValue(ini, "gameobjectclass", "weaponname1") == "\"gatstabvsr_c\"", "VSR's own cannon stays");
	const auto bay = vrv::runtime::ParseIni(made.at("ibsbay_vsr_n.odf"));
	Check(vrv::runtime::IniValue(bay, "gameobjectclass", "candropscrap") == "false" && !bay.count("craftclass") && !bay.count("vrvwreck"), "a building gets only its own lines");

	// The real installed files, when the game is there.
	if(argc == 4)
	{
		std::map<std::string, std::string> installed;
		for(const auto &line : vrv::runtime::Lines(Read(argv[3])))
		{
			const auto bar = line.find('|');
			if(bar != std::string::npos) installed.emplace(Lower(line.substr(0, bar)), line.substr(bar + 1));
		}
		const auto read = [&](const std::string &name) { const auto it = installed.find(Lower(name)); return it == installed.end() ? std::string() : Read(it->second); };
		std::vector<std::string> absent;
		const auto kinds = Project(recipe, read, &absent);
		for(const auto &name : absent) std::fprintf(stderr, "no parent installed for %s\n", name.c_str());
		Check(absent.empty() && kinds.size() == recipe.kinds.size(), "every kind made from the installed files");
		for(const auto &kind : { "ivtank_vsr_n.odf", "ivscout_vsr_n.odf", "ivturr_vsr_n.odf" })
		{
			const auto weapons = kinds.at(kind);
			Check(Has(weapons, "\"vrvcz_gminigun_c\"") || Has(weapons, "\"vrvcz_gminigun_a\""), "the map's ISDF craft fire the owner's minigun");
		}
		for(const auto &kind : { "fvtank_vsr_n.odf", "fvsent_vsr_n.odf" })
			Check(Has(kinds.at(kind), "\"vrvcz_giongn_c\""), "the map's Scion craft fire the owner's ion gun");
		for(const auto &ride : kRIDES) Check(kinds.count(std::string(ride.odf) + ".odf") == 1, "every race's craft is made");
		std::printf("PASS: %d kinds made from the installed files\n", static_cast<int>(kinds.size()));
	}
	std::printf("PASS: %d Chillzone checks\n", checks);
	return 0;
}
