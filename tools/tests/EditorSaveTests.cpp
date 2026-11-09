// EditorSave.h without the game: the description the stock maps carry is
// read the same way it is written, the map's .inf keeps its other lines and
// gains the preview names, and the size classes follow the ground's span.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include "EditorPools.h"
#include "EditorSoundLoop.h"
#include "EditorPreview.h"
#include "EditorProjects.h"
#include "EditorSave.h"
#include <chrono>
#include <filesystem>
#include <fstream>

using namespace vrv::editorsave;

static int checks = 0;
static void Check(bool ok, const char *what)
{
	if(!ok)
	{
		std::printf("FAIL: %s\n", what);
		std::exit(1);
	}
	++checks;
}

int main()
{
	Info info;
	info.name = "My Map";
	info.description = "Line one\r\nLine two";
	info.author = "vacuum34";
	info.pools = 7;
	info.loose = 220;
	info.size = "Medium";
	info.baseToBase = 900;
	const std::string des = WriteDes(info);
	Check(des.find("Pools: 7\r\n") == 0, "Pools line first");
	Check(des.find("Loose: 220\r\n") != std::string::npos, "Loose line");
	Check(des.find("Map size: Medium\r\n") != std::string::npos, "Map size line");
	Check(des.find("Base to Base: 900 Meters\r\n") != std::string::npos, "Base to Base line");
	const Des read = ReadDes(des);
	Check(read.any && read.pools == 7 && read.loose == 220, "numbers round trip");
	Check(read.size == "Medium" && read.baseToBase == 900, "size and base round trip");
	Check(read.description == "Line one\r\nLine two", "description round trip");
	Check(read.author == "vacuum34", "author round trip");

	// The stock maps' own shapes: a note in Pools, a size inside Loose.
	const Des stock = ReadDes("Pools: 4 (2 in both bases)\r\nLoose: 170 / Size: Small\r\nBase to Base: 1100 Meters\r\n\r\nHello\r\n\r\nCreated by: Someone\r\n");
	Check(stock.any && stock.pools == 4 && stock.loose == 170, "stock numbers");
	Check(stock.size == "Small" && stock.baseToBase == 1100, "stock size and base");
	Check(stock.description == "Hello" && stock.author == "Someone", "stock text");

	// A VSR map's older "Created for VSR by vacuum34." line is an author too.
	const Des old = ReadDes("Pools: 7\r\nLoose: 250\r\n\r\nOld map\r\n\r\nCreated for VSR by vacuum34.\r\n");
	Check(old.author == "vacuum34" && old.description == "Old map", "old author line");

	const std::string inf = "[DESCRIPTION]\r\nmissionName = \"Old\"\r\nmapDesc = \"old.des\"\r\n[NetVars]\r\nivar3 = 1\r\n";
	const std::string out = InfText(inf, "New Name", "new.des", "new");
	Check(out.find("missionName = \"New Name\"") != std::string::npos, "inf missionName");
	Check(out.find("mapDesc = \"new.des\"") != std::string::npos, "inf mapDesc");
	Check(out.find("mapTga = \"new.dds\"") != std::string::npos, "inf mapTga");
	Check(out.find("mapLoadTga = \"new_load.dds\"") != std::string::npos, "inf mapLoadTga");
	Check(out.find("ivar3 = 1") != std::string::npos, "inf keeps other lines");
	Check(out.find("sandbox = 1") != std::string::npos, "inf sandbox section");
	Check(InfName(out) == "New Name", "inf name reads back");

	Check(SizeName(1024.0f) == "Small" && SizeName(2048.0f) == "Medium" && SizeName(4096.0f) == "Large", "size classes");
	// The green brush overlay's lift (T-725): stock 0.1 m close to the ground,
	// then 1 % of the camera height, so a far camera cannot bury it in depth.
	Check(vrv::editorpreview::Lift(0.0f) == 0.1f && vrv::editorpreview::Lift(-5.0f) == 0.1f, "overlay lift stays stock at the ground");
	Check(vrv::editorpreview::Lift(10.0f) == 0.1f && std::fabs(vrv::editorpreview::Lift(100.0f) - 1.0f) < 0.001f, "overlay lift follows a low camera");
	Check(std::fabs(vrv::editorpreview::Lift(1000.0f) - 10.0f) < 0.001f && std::fabs(vrv::editorpreview::Lift(5000.0f) - 50.0f) < 0.001f, "overlay lift clears depth at a high camera");
	Check(vrv::editorpreview::Lift(20000.0f) == 100.0f, "overlay lift has a sane ceiling");
	Check(Stem("My Map") == "my_map", "file stem");
	char line[128];
	StatsLine(info, line, sizeof(line));
	const std::string stats = line;
	Check(stats.find("Pools 7") != std::string::npos && stats.find("Base to Base 900 m") != std::string::npos, "stats line");
	Check(stats.size() <= 127, "stats line fits an IFace variable");

	// T-719: the Project list: every .bzn under addon, newest first, and the
	// editor's own load command for one.
	{
		namespace fs = std::filesystem;
		const fs::path root = fs::temp_directory_path() / "vrv-projects-fixture";
		std::error_code error;
		fs::remove_all(root, error);
		fs::create_directories(root / "A", error);
		fs::create_directories(root / "B", error);
		const auto touch = [](const fs::path &path) { std::ofstream out(path, std::ios::binary); out << "x"; };
		touch(root / "A" / "old_map.bzn");
		touch(root / "B" / "new_map.bzn");
		touch(root / "A" / "notes.ter");
		fs::last_write_time(root / "A" / "old_map.bzn", fs::file_time_type::clock::now() - std::chrono::hours(2));
		const std::vector<vrv::editorprojects::Project> list = vrv::editorprojects::Scan(root.wstring());
		Check(list.size() == 2, "projects list only .bzn files");
		Check(!list.empty() && list[0].label == L"B/new_map" && list[1].label == L"A/old_map", "projects newest first, labelled");
		Check(vrv::editorprojects::Scan(root.wstring(), 1).size() == 1, "projects list keeps the row count");
		Check(vrv::editorprojects::PageCount(0) == 0 && vrv::editorprojects::PageCount(10) == 1 && vrv::editorprojects::PageCount(11) == 2 && vrv::editorprojects::PageCount(25) == 3, "project pages count");
		Check(vrv::editorprojects::PageStart(25, 2) == 20 && vrv::editorprojects::PageStart(0, 0) == 0 && vrv::editorprojects::PageStart(23, 99) == 20, "project page start clamps");
		Check(vrv::editorprojects::AllPages(0) == 1 && vrv::editorprojects::AllPages(25) == 3, "project all pages for empty");
		Check(vrv::editorprojects::LoadCommand(L"C:\\maps\\My Map.bzn") == "game.load 'C:/maps/My Map.bzn'", "project load command");
		fs::remove_all(root, error);
	}

	// T-718: Final names Strategy02.dll, Editing puts the sandbox DLL back and
	// keeps an .inf that does not spawn anything.
	{
		const std::string blank = vrv::mapcreator::StringRecord("Instant.dll") + "tail";
		bool changed = false;
		const std::string strategy = vrv::mapcreator::EditorStrategyBzn(blank, changed);
		Check(changed && strategy.find(vrv::mapcreator::StringRecord("Strategy02.dll")) != std::string::npos, "Final names Strategy02.dll");
		bool back = false;
		const std::string editing = vrv::mapcreator::EditingBzn(strategy, back);
		Check(back && editing.find(vrv::mapcreator::StringRecord("Instant.dll")) != std::string::npos, "Editing names Instant.dll again");
		bool same = true;
		Check(vrv::mapcreator::EditingBzn(blank, same) == blank && !same, "an Editing map is left as it is");
		const std::string sandbox = vrv::mapcreator::SandboxInf("My Map");
		Check(sandbox.find("[VRV]\r\nsandbox = 1") != std::string::npos && sandbox.find("missionName = \"My Map\"") != std::string::npos, "Editing inf is a sandbox");
	}

	// T-715: the pool takes the tile's texture from the world's [Texture].
	{
		const std::string world = "[Texture]\r\nTileTexture0 = \"igbgrass.tga\"\r\nTileTexture7 = \"IgbRock.tga\"\r\n\r\n[Size]\r\nTile = 1\r\n";
		Check(vrv::editorpools::TileTexture(world, 0) == "igbgrass.tga", "tile 0 is the world's first texture");
		Check(vrv::editorpools::TileTexture(world, 7) == "IgbRock.tga", "tile 7 keeps its case");
		Check(vrv::editorpools::TileTexture(world, 9).empty(), "a tile the map has not is empty");
		Check(vrv::editorpools::TileTexture("[Size]\r\nTile = 1\r\n", 0).empty(), "a world without [Texture] has no tiles");
		Check(vrv::editorpools::Name("igbgrass.tga") == "Pool_igbgrass", "the pool is Pool_<texture>");
		Check(vrv::editorpools::Name("Folder\\Igb Rock.DDS") == "Pool_igb_rock", "a path and spaces are made safe");
		const std::string odf = vrv::editorpools::Odf("igbgrass.tga", "my_map");
		Check(odf.find("classLabel = \"deposit\"") != std::string::npos && odf.find("textureName = \"igbgrass.tga\"") != std::string::npos, "the pool ODF carries the texture");
		Check(odf.find("effectName1 = \"Pool_igbgrass.render\"") != std::string::npos, "the pool's effect has its own name");
	}

	// T-716: the sound loop names the map and the sound, and keeps the numbers.
	{
		Check(vrv::editorsoundloop::Name("My Map", "wind.WAV") == "SoundLoop_my_map_wind", "the loop names map and sound");
		Check(vrv::editorsoundloop::Odf("m1", "wind.wav", 0, 200, 9000).find("spawnDelay = 1.0f") != std::string::npos, "interval is clamped");
		const std::string odf = vrv::editorsoundloop::Odf("m1", "wind.wav", 30, 70, 300);
		Check(odf.find("map_name = \"m1\"") != std::string::npos && odf.find("sound = \"wind.wav\"") != std::string::npos, "the ODF reads map_name and sound");
		Check(odf.find("interval = 30") != std::string::npos && odf.find("volume = 70") != std::string::npos && odf.find("range = 300") != std::string::npos, "interval, volume and range are kept");
		Check(odf.find("classLabel = \"objectspawn\"") != std::string::npos && odf.find("spawnSound = \"wind.wav\"") != std::string::npos, "it is an invisible object spawner");
		Check(odf.find("soundAmbientDist = 1.00") != std::string::npos, "range above the engine's reach is the whole reach");
		Check(vrv::editorsoundloop::PulseOdf().find("lifeSpan = 1.0") != std::string::npos, "the spawned pulse dies away");
	}

	std::printf("PASS: %d editor save checks\n", checks);
	return 0;
}
