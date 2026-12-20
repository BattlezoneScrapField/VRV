// Map Creator's new map (src/shared/MapCreator.h) and the menu's opening of
// it (AutoStart.h Page::OpenMap), without the game. Arguments: the blank
// (vrv_new_blank.bzn), a world .trn, a folder for one map per craft, which
// Test-MapCreator.ps1 then reads with tools/bzn_compat.py, and the blank's
// .ter and .sky.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include "MapCreator.h"
#include "AutoStart.h"

using namespace vrv::mapcreator;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }
template<class F> static void Reject(F action, const char *label) { bool rejected = false; try { action(); } catch(const std::exception &) { rejected = true; } Check(rejected, label); }
static std::string Read(const char *path) { std::ifstream f(path, std::ios::binary); if(!f) { std::fprintf(stderr, "missing %s\n", path); std::exit(2); } return std::string(std::istreambuf_iterator<char>(f), {}); }
static std::string Value(const std::string &trn, const std::string &key)
{
	const size_t at = trn.find("\n" + key + " = ");
	if(at == std::string::npos) return std::string();
	const size_t start = at + key.size() + 4;
	return trn.substr(start, trn.find('\r', start) - start);
}

int main(int argc, char **argv)
{
	if(argc != 6 && argc != 7) { std::fprintf(stderr, "usage: blank.bzn world.trn outdir blank.ter blank.sky [worlds folder]\n"); return 2; }
	const std::string blank = Read(argv[1]), world = Read(argv[2]), blankTer = Read(argv[4]), blankSky = Read(argv[5]);

	// Names: a file name the game and its lists take, VRV's own kept VRV's.
	Check(SafeName("My Map!") == "my_map", "name lower case, blank to _, other dropped");
	Check(SafeName("") == "mymap", "no name gives mymap");
	Check(SafeName("123") == "map_123", "a name starts with a letter");
	Check(SafeName("vrv_trip") == "my_trip" && SafeName("VRV_prepare") == "my_prepare", "VRV's names stay VRV's");
	Check(SafeName("abcdefghijklmnopqrstuvwxyz0123") == "abcdefghijklmnopqrstuvwx", "at most 24");
	Check(SafeName("a\"b\\c|d") == "abcd", "nothing to quote");

	// The map: its own name and terrain, the blank's DLL, the chosen craft.
	for(int craft = 0; craft < Count(kCRAFTS); ++craft)
	{
		Choice choice; choice.name = "test_map" + std::to_string(craft); choice.craft = craft;
		const auto bzn = Bzn(blank, choice);
		Check(bzn.find(StringRecord(choice.name + ".bzn")) != std::string::npos, "mission file name");
		Check(bzn.find(std::string("\x02\x64\x00", 3) + choice.name + std::string(100 - choice.name.size(), '\0')) != std::string::npos, "terrain record, zero padded");
		Check(bzn.find(kTEMPLATE) == std::string::npos, "nothing of the blank's name left");
		Check(bzn.find(StringRecord("Instant.dll")) != std::string::npos && bzn.find("VrvPrepare") == std::string::npos,
			"Instant.dll plays it as a sandbox with VRV's core (T-452)");
		Check(!Sandbox(Inf(choice)) && Sandbox(Meta(choice)), "the .inf stays stock-clean; the sidecar marks the sandbox");
		Check(bzn.find(StringRecord(kCRAFTS[craft].odf)) != std::string::npos, "the chosen craft");
		Check(craft == 0 || bzn.find(StringRecord("player")) == std::string::npos, "the blank's craft replaced");
		// Only wingmen in the .bzn; another class rides in from the .inf.
		const std::string odf = kCRAFTS[craft].odf;
		Check(odf == "player" || odf == "ivscout" || odf == "evscout" || odf == "cvscout", "only a wingman in the blank's place");
		Check(Ride(Meta(choice)) == kCRAFTS[craft].ride && Ride(Inf(choice)).empty(), "the sidecar names the ride, or none");
		Check(bzn.find("fvscout") == std::string::npos, "no morph tank in a wingman's fields");
		std::ofstream(std::string(argv[3]) + "\\" + choice.name + ".bzn", std::ios::binary) << bzn;
	}
	Check(Ride("[DESCRIPTION]\r\nmissionName = \"x\"\r\n\r\n[VRV]\r\nride = \"fvscout\"\r\n") == "fvscout", "the ride read back");
	Check(Ride("[DESCRIPTION]\r\nride = \"fvscout\"\r\n").empty(), "a ride outside [VRV] is not one");
	Check(Ride("[VRV]\r\nride = \"..\\\\x\"\r\n").empty() && Ride("[VRV]\r\nride = \"\"\r\n").empty(), "only a plain ODF name");
	Check(Ride("[VRV]\nride=fvtank").size() == 6, "LF and no quotes");
	// An editor Save under a new name keeps the sandbox metadata separately (T-469).
	{
		Choice choice; choice.name = "duel_map_9"; choice.craft = 1;
		const std::string old = Inf(choice) + Meta(choice);
		const std::string saved = SavedInf(old, "vrv_symtest.bzn");
		const std::string meta = SavedMeta(old);
		Check(!Sandbox(saved) && VrvSection(saved).empty(), "the saved map's .inf is stock-clean");
		Check(Sandbox(meta) && Ride(meta) == Ride(Meta(choice)), "the .vrvmeta keeps the sandbox and the ride");
		Check(saved.find("missionName = \"vrv_symtest\"\r\n") != std::string::npos && saved.find("duel_map_9\"") == std::string::npos, "under its new name");
		Check(!Sandbox(SavedInf("", "mine.bzn")) && Sandbox(SavedMeta("")) && SavedMeta("").find("sandbox = 1") != std::string::npos, "a blank copy gets a sandbox sidecar");
		Check(SavedInf("", "mine.bzn").find("missionName = \"mine\"") != std::string::npos, "the blank's copy missionName");
		Check(Sandbox(VrvInf(SavedInf(old, "vrv_symtest.bzn"), meta)) && Ride(VrvInf(SavedInf(old, "vrv_symtest.bzn"), meta)) == Ride(meta), "VRV runtime merges its sidecar back");
	}
	// T-440: A map saved from the blank projected with Strategy02.dll and a generated strategy .inf.
	{
		const std::string inf = StrategyInf("custom_map");
		Check(inf.find("missionName = \"custom_map\"\r\n") != std::string::npos, "strategy .inf missionName");
		Check(inf.find("ivar5 = 2\r\n") != std::string::npos && inf.find("ivar12 = 1\r\n") != std::string::npos, "strategy game netvars");
		Check(inf.find("ExtraOptions") == std::string::npos, "stock strategy inf has no VRV extra options");
		const std::string merged = VrvInf(inf, "[VRV]\r\nextraOptions = \"VRV\"\r\n");
		Check(merged.find("ExtraOptions = \"VRV\"\r\n") != std::string::npos && merged.find("[VRV]") != std::string::npos, "VRV runtime restores its extra options from sidecar metadata");
		const std::string original = "[DESCRIPTION]\r\nmissionName = \"old\"\r\nUnknownKey = 42\r\nExtraOptions = \"VRV\"\r\n[ExtraNative]\r\nkeep = yes\r\n[VRV]\r\nsandbox = 1\r\n";
		const std::string preserved = StrategyInf("custom_map", original);
		Check(preserved.find("UnknownKey = 42") != std::string::npos && preserved.find("[ExtraNative]") != std::string::npos, "unknown native inf lines preserved");
		Check(preserved.find("ExtraOptions") == std::string::npos && preserved.find("[VRV]") == std::string::npos, "VRV-only inf data moved out");
		Check(preserved.find("missionName = \"custom_map\"") != std::string::npos && preserved.find("[NetVars]") != std::string::npos, "strategy fields present");

		// Binary BZN with VrvPrepare.dll
		std::string bznPrep = SetString(blank, "Instant.dll", "VrvPrepare.dll");
		std::string dll;
		Check(NeedsStrategyProjection(bznPrep, dll) && dll == "VrvPrepare.dll", "detects VrvPrepare.dll binary");
		std::string patched = ProjectStrategyBzn(bznPrep, dll);
		Check(patched.find(StringRecord("Strategy02.dll")) != std::string::npos && patched.find("VrvPrepare") == std::string::npos, "projects Strategy02.dll binary");

		// Binary blank with Instant.dll and Enemy_11
		Check(NeedsStrategyProjection(blank, dll) && dll == "Instant.dll", "detects blank with Instant.dll and strategy paths");
		patched = ProjectStrategyBzn(blank, dll);
		Check(patched.find(StringRecord("Strategy02.dll")) != std::string::npos && patched.find(StringRecord("Instant.dll")) == std::string::npos, "projects blank to Strategy02.dll");

		// Non-strategy skirmish map with Instant.dll and no Enemy_11
		std::string bznSkirmish = "version [1] =\r\n1196\r\nbinarySave [1] =\r\ntrue\r\n" + StringRecord("Instant.dll") + "no_strategy_paths";
		Check(!NeedsStrategyProjection(bznSkirmish, dll), "ordinary skirmish map without strategy paths is not projected");
	}
	Check(!Sandbox("[DESCRIPTION]\r\nmissionName = \"x\"\r\n") && !Sandbox("[VRV]\r\nsandbox = 0\r\n") && Sandbox("[VRV]\r\nride = \"fvscout\"\r\nsandbox = 1\r\n"),
		"only a Map Creator map is a sandbox");
	{
		bool changed = false; std::string ride;
		const std::string variant = "x" + StringRecord("ivtank_vsr") + "y" + StringRecord("ivtank_vsr") + "z";
		const std::string stock = StockCraftBzn(variant, changed, &ride);
		Check(changed && ride == "ivtank" && stock.find(StringRecord("ivtank_vsr")) == std::string::npos, "vsr craft names become stock craft names");
		Check(stock.find(StringRecord("ivtank")) != std::string::npos && stock.find(StringRecord("ivtank"), stock.find(StringRecord("ivtank")) + 1) != std::string::npos, "every occurrence replaced");
		bool same = false;
		Check(StockCraftBzn(blank, same) == blank && !same, "stock craft bzn is left as it is");
	}
	Check(!Sandbox(SandboxInf("x")) && Sandbox(SandboxMeta()), "editing inf is clean and its sidecar is sandbox");
	Check(WithoutVrvSection("[DESCRIPTION]\r\nx = 1\r\n[VRV]\r\nsandbox = 1\r\n[Other]\r\ny = 2\r\n") == "[DESCRIPTION]\r\nx = 1\r\n[Other]\r\ny = 2\r\n", "only [VRV] removed");
	Reject([&] { Choice c; c.name = "x"; Bzn("not a map", c); }, "not a BZN");
	Reject([&] { Choice c; c.name = "x"; Bzn(SetTerrain(blank, kTEMPLATE, "other"), c); }, "blank without its terrain record");
	Reject([&] { SetString(blank, "player", std::string(256, 'a')); }, "string too long");

	// The terrain settings: the chosen size and height, the world's tile,
	// colour and every other section.
	for(int size = 0; size < Count(kSIZES); ++size) for(int height = 0; height < Count(kHEIGHTS); ++height)
	{
		Choice choice; choice.size = size; choice.height = height;
		const auto trn = Trn(world, choice);
		const int metres = kSIZES[size];
		Check(Value(trn, "Width") == std::to_string(metres) + ".0" && Value(trn, "Depth") == std::to_string(metres) + ".0", "size");
		Check(Value(trn, "MinX") == std::to_string(-metres / 2) + ".0" && Value(trn, "MinZ") == std::to_string(-metres / 2) + ".0", "centred");
		Check(Value(trn, "Height") == std::to_string(kHEIGHTS[height]) + ".0", "ground height");
		Check(Value(trn, "MetersPerGrid") == "8.0", "eight metres a grid");
		size_t sections = 0;
		for(size_t at = trn.find("[Size]"); at != std::string::npos; at = trn.find("[Size]", at + 1)) ++sections;
		Check(sections == 1, "one [Size]");
	}
	// T-451: every world's 16 tile slots filled, its own kept, no texture twice.
	auto Slots = [](const std::string &trn) {
		std::vector<std::string> slots(kTILE_SLOTS);
		for(int s = 0; s < kTILE_SLOTS; ++s)
		{
			const std::string key = "\nTileTexture" + std::to_string(s) + " ";
			size_t at = trn.find(key), count = 0;
			for(size_t k = at; k != std::string::npos; k = trn.find(key, k + 1)) ++count;
			if(count != 1) return std::vector<std::string>();
			const size_t open = trn.find('"', at), close = trn.find('"', open + 1);
			slots[s] = trn.substr(open + 1, close - open - 1);
		}
		return slots;
	};
	// argv[6]: a folder with the game's own world .trn files (Test-MapCreator.ps1).
	for(int w = 0; argc > 6 && w < Count(kWORLDS); ++w)
	{
		std::ifstream in(std::string(argv[6]) + "\\" + kWORLDS[w].source, std::ios::binary);
		const std::string own((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
		Check(!own.empty(), "the world's own .trn");
		Choice choice; choice.world = w;
		const auto slots = Slots(Trn(own, choice));
		Check(slots.size() == static_cast<size_t>(kTILE_SLOTS), "16 tile slots, each once");
		for(size_t a = 0; a < slots.size(); ++a) for(size_t b = a + 1; b < slots.size(); ++b) Check(slots[a] != slots[b], "no texture twice");
	}
	{
		Choice choice; choice.world = 4;
		const auto trn = Trn("[Size]\r\nTile = 1\r\n\r\n[Texture]\r\nTileTexture1 = \"own1.tga\" // \"old.tga\"\r\n//TileTexture2 = \"off.tga\"\r\n"
			"TileTexture3 = \"own3.tga\"\r\nTileTexture4 = \"metal.tga\"\r\n\r\n[World]\r\nMusicTrack=1\r\n", choice);
		Check(trn.find("TileTexture1 = \"own1.tga\"") != std::string::npos && trn.find("TileTexture3 = \"own3.tga\"") != std::string::npos, "the world's own slots kept");
		Check(trn.find("TileTexture0 = \"core_3.tga\"") != std::string::npos && trn.find("TileTexture2 = \"metal5.tga\"") != std::string::npos, "a commented slot is empty and filled");
		Check(trn.find("\"metal.tga\"") == trn.rfind("\"metal.tga\""), "a texture the world has is not added again");
		Check(trn.find("TileTexture5 = ") < trn.find("[World]"), "the fill stays inside [Texture]");
	}
	{
		const auto trn = Trn("[Size]\r\nWidth = 4096.0\r\nTile = 3 // a comment\r\ncolor = \"1 2 3 255\"\r\n\r\n[Texture]\r\nTileTexture1 = \"mire.tga\"\r\n", Choice());
		Check(Value(trn, "Tile") == "3" && Value(trn, "Color") == "\"1 2 3 255\"", "the world's tile and colour");
		Check(trn.find("TileTexture1 = \"mire.tga\"") != std::string::npos, "the world's other sections");
		Check(trn.find("4096") == std::string::npos, "the world's own size gone");
		Choice wrong; wrong.size = 9; wrong.height = -1;
		Check(Value(Trn(world, wrong), "Width") == "1024.0" && Value(Trn(world, wrong), "Height") == "0.0", "a choice out of range is the first");
	}
	Reject([] { Trn("[Texture]\r\n", Choice()); }, "world without [Size]");

	// The ground: a version 5 .ter as the game's editor writes a flat one,
	// bounds in two-metre cells, one 16-byte record per 16 x 16 cells, the
	// height a float at byte 1 and the rest of the blank's record kept.
	auto Int16 = [](const std::string &ter, size_t at) { return static_cast<int>(static_cast<int16_t>(static_cast<uint8_t>(ter[at]) | static_cast<uint8_t>(ter[at + 1]) << 8)); };
	for(int size = 0; size < Count(kSIZES); ++size) for(int height = 0; height < Count(kHEIGHTS); ++height)
	{
		Choice choice; choice.size = size; choice.height = height;
		const auto ter = Ter(blankTer, choice);
		const int metres = kSIZES[size], half = metres / 4;
		Check(ter.compare(0, 8, blankTer, 0, 8) == 0, "TERR, version 5");
		Check(Int16(ter, 8) == -half && Int16(ter, 10) == -half && Int16(ter, 12) == half && Int16(ter, 14) == half, "bounds: the size in two-metre cells, centred");
		const size_t records = static_cast<size_t>(metres / 32) * static_cast<size_t>(metres / 32);
		Check(ter.size() == 16 + records * 16, "one record per 16 x 16 cells");
		float first = -1, last = -1;
		std::memcpy(&first, &ter[17], 4); std::memcpy(&last, &ter[ter.size() - 15], 4);
		Check(first == static_cast<float>(kHEIGHTS[height]) && last == first, "every record at the chosen height");
		Check(ter[16] == blankTer[16] && ter.compare(21, 11, blankTer, 21, 11) == 0 && ter.compare(ter.size() - 11, 11, blankTer, 21, 11) == 0, "the blank's record otherwise");
	}
	Reject([&] { std::string ter = blankTer; ter[4] = 4; Ter(ter, Choice()); }, "not version 5");
	Reject([&] { std::string ter = blankTer; ter[blankTer.size() - 1] ^= 1; Ter(ter, Choice()); }, "a blank that is not flat");
	Reject([&] { Ter(blankTer.substr(0, blankTer.size() - 16), Choice()); }, "a record missing");
	Reject([&] { Ter("TERR", Choice()); }, "no header");

	// The description and all five files under the safe name.
	{
		Choice choice; choice.name = "My Map"; choice.world = 2; choice.size = 0;
		const auto files = Make(blank, blankTer, blankSky, world, choice);
		Check(files.inf.find("missionName = \"my_map\"") != std::string::npos && files.inf.find("Ice") != std::string::npos, "description");
		Check(files.bzn.find(StringRecord("my_map.bzn")) != std::string::npos, "the map under the safe name");
		Check(files.ter.size() == 16 + 32 * 32 * 16 && files.sky == blankSky, "its ground and the blank's sky");
		Reject([&] { Make(blank, blankTer, "not a sky", world, choice); }, "sky checked");
	}

	// The menu opens the new map under the start's cover; a name it could
	// not quote opens no map.
	{
		using namespace vrv::autostart;
		const auto open = Entry(Page::OpenMap, Mode::None, "my_map.bzn");
		Check(open.find("Cmd(\"shell.single.launch my_map.bzn\");") != std::string::npos && open.find("VrvStarting") != std::string::npos, "opens the map");
		Check(open.find("VrvPlayNowRoll") == std::string::npos, "no PLAY NOW roll");
		Check(open.find("Cmd(\"vrv.maps.edit 1\");") < open.find("Cmd(\"shell.single.launch my_map.bzn\");"), "editing intent is armed immediately before the Map Creator launch");
		for(const char *bad : { "my map.bzn", "my\"map.bzn", "MyMap.bzn", "my_map.trn", ".bzn", "" })
			Check(Entry(Page::OpenMap, Mode::None, bad).find("shell.single.launch") == std::string::npos, "unsafe name opens nothing");
	}
	std::printf("PASS: %d Map Creator checks.\n", checks);
	return 0;
}
