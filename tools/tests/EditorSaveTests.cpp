// EditorSave.h without the game: the description the stock maps carry is
// read the same way it is written, the map's .inf keeps its other lines and
// gains the preview names, and the size classes follow the ground's span.
#include <cstdio>
#include <cstdlib>
#include <string>
#include "EditorSave.h"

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
	Check(Stem("My Map") == "my_map", "file stem");
	char line[128];
	StatsLine(info, line, sizeof(line));
	const std::string stats = line;
	Check(stats.find("Pools 7") != std::string::npos && stats.find("Base to Base 900 m") != std::string::npos, "stats line");
	Check(stats.size() <= 127, "stats line fits an IFace variable");

	std::printf("PASS: %d editor save checks\n", checks);
	return 0;
}
