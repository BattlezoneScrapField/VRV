// EditorSave.h without the game: the description the stock maps carry is
// read the same way it is written, the map's .inf keeps its other lines and
// gains the preview names, and the size classes follow the ground's span.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <string>
#include "EditorPools.h"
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
	Check(out.find("[VRV]") == std::string::npos && out.find("sandbox") == std::string::npos, "inf stays stock-clean by default");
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
		const std::string sandboxMeta = vrv::mapcreator::SandboxMeta();
		Check(sandbox.find("[VRV]") == std::string::npos && sandbox.find("missionName = \"My Map\"") != std::string::npos, "Editing inf is stock-clean");
		Check(vrv::mapcreator::Sandbox(sandboxMeta) && vrv::mapcreator::VrvSection(sandboxMeta).find("sandbox = 1") != std::string::npos, "Editing sandbox lives in .vrvmeta");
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
		// T-837: the stock Biometal Pool on its own model; the swirl stays stock.
		const std::string odf = vrv::editorpools::Odf("igbgrass.tga", "my_map");
		Check(odf.find("geometryName = \"Pool_igbgrass.fbx\"") != std::string::npos && odf.find("classLabel = \"tepool01\"") != std::string::npos,
			"the pool ODF is the stock pool on its own model");
		Check(odf.find("textureName") == std::string::npos && odf.find("[DepositClass]") != std::string::npos, "the swirl is the stock one");
		const std::string material = vrv::editorpools::MaterialName("mire2.tga");
		Check(material.size() == std::strlen(vrv::editorpools::kBASE_MATERIAL) && material.compare(0, 8, "vrvpool_") == 0 &&
			material.compare(material.size() - 9, 9, ".material") == 0, "the plate's material name is as long as the stock one");
		Check(material == vrv::editorpools::MaterialName("Folder\\MIRE2.TGA") && material != vrv::editorpools::MaterialName("mire3.tga"), "one material per texture");
		Check(vrv::editorpools::DdsName("mire2.tga") == "mire2.dds" && vrv::editorpools::DdsName("Folder\\bbextf01.pic") == "bbextf01.dds", "the tile's texture file is its DDS");
		Check(vrv::editorpools::MapName("mire2.dds", 'n') == "mire2_n.dds" && vrv::editorpools::MapName("mire2.dds", 'e') == "mire2_e.dds", "the maps beside a texture");
		const std::string plate = vrv::editorpools::Material("mire2.dds", true, false, true);
		Check(plate.find("[texture]\r\ndiffuse = mire2.dds\r\nnormal = mire2_n.dds\r\nemissive = mire2_e.dds\r\n") != std::string::npos &&
			plate.find("specular = mire2_s") == std::string::npos && plate.find("[solid]") == 0, "the plate's material names the maps the game has");
		// A model shaped like mepool01.msh: DOCB, the size after the 52-byte
		// header at 48, the plate's material twice with its length in front.
		std::string stockName(2, '\0');
		stockName[0] = static_cast<char>(std::strlen(vrv::editorpools::kBASE_MATERIAL) + 1);
		stockName += vrv::editorpools::kBASE_MATERIAL;
		stockName += '\0';
		std::string body = std::string("\x08\x00", 2) + "terrain" + std::string(1, '\0') + stockName + "xyz" + stockName +
			std::string("\x1a\x00", 2) + "mepool01_chrome1.material" + std::string(1, '\0');
		std::string model = "DOCB" + std::string(48, '\0');
		const std::uint32_t rest = static_cast<std::uint32_t>(body.size());
		std::memcpy(&model[48], &rest, 4);
		model += body;
		const std::string mesh = vrv::editorpools::Mesh(model, material);
		Check(mesh.size() == model.size() && mesh.find(vrv::editorpools::kBASE_MATERIAL) == std::string::npos, "the plate's material is replaced everywhere, the size kept");
		Check(mesh.find(material) != std::string::npos && mesh.find(material, mesh.find(material) + 1) != std::string::npos && mesh.find("mepool01_chrome1.material") != std::string::npos,
			"both plate names are the new one, the liquid keeps its own");
		Check(vrv::editorpools::Mesh(model + "x", material).empty(), "a model whose size does not add up is not used");
		Check(vrv::editorpools::Mesh(model, "short.material").empty(), "a material name of another length is refused");
		Check(vrv::editorpools::Mesh("DOCB" + std::string(48, '\0') + std::string("\x04\x00\x00\x00", 4) + "abcd", material).empty(), "a model without the stock plate is not used");
	}

	// T-837: the satellite picture's view and cuts.
	{
		using namespace vrv::editorsave;
		const PictureView wide = PictureFor(2048.0f, 1914, 1055);
		Check(wide.fovByte == 52, "a 16:9 screen gets 52 horizontal degrees for a 30 degree vertical view");
		const double vertical = 2.0 * std::atan(wide.tanHalf) * 180.0 / kPICTURE_PI;
		Check(vertical > 29.0 && vertical < 31.0, "the vertical view is about 30 degrees");
		Check(std::fabs(wide.height * wide.tanHalf - 1024.0f) < 0.5f, "the map's half side just fills half the frame's height");
		Check(wide.height > 3500.0f && wide.height < 4100.0f, "a 2048 m map is seen from about 3.8 km");
		Check(wide.nearPlane > 0.0f && wide.nearPlane < wide.height - 600.0f, "the near plane stays above any ground");
		Check(wide.farPlane > wide.height * 1.2f, "the far plane reaches the frame's corners");
		const PictureView small = PictureFor(1024.0f, 1920, 1080);
		Check(small.height > 1700.0f && small.height < 2050.0f, "a 1024 m map is seen from about 1.9 km");
		const PictureView square = PictureFor(1024.0f, 1000, 1000);
		Check(square.fovByte == 30, "a square screen gets the vertical angle as it is");
		const PictureView bad = PictureFor(-5.0f, 0, 0);
		Check(bad.fovByte == 51, "an unknown screen is taken as 1920x1080");
		Check(bad.height > 3500.0f, "an unknown side is taken as 2048 m");
		const Crop c = SquareOf(1914, 1055);
		Check(c.width == 1055 && c.height == 1055 && c.x == 429 && c.y == 0, "the picture is the frame's centred square");
		const Crop tall = SquareOf(1000, 1200);
		Check(tall.width == 1000 && tall.x == 0 && tall.y == 100, "a tall frame keeps its middle");
		const Crop w = WideOf(c);
		Check(w.width == 1055 && w.height == 593 && w.x == 429 && w.y == 231, "the loading screen is the square's middle 16:9 band");
		Check(SquareOf(0, 10).width == 0, "an empty frame has no picture");
		Check(PictureName("mire_like1") == "mire_like1.dds" && LoadName("mire_like1") == "mire_like1_load.dds", "the stock names: <stem>.dds and <stem>_load.dds");
		Check(OldLoadName("mire_like1") == "mire_like1._load.dds", "the old misnamed file is known, to be removed");
	}

	std::printf("PASS: %d editor save checks\n", checks);
	return 0;
}
