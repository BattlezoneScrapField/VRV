// The crosshair packs without the game (T-499, Crosshair.h): the reticles'
// names, each pack's files and the profile's VRV-crosshair.txt.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include "Crosshair.h"

using namespace vrv::crosshair;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }

int main(int argc, char **argv)
{
	// Test-Crosshair.ps1: the reticles and the packs, to match the files.
	if(argc > 1 && !std::strcmp(argv[1], "list"))
	{
		for(const char *reticle : kRETICLES) std::printf("reticle %s\n", reticle);
		for(int p = 1; p < kPACK_COUNT; ++p) std::printf("pack %s %s\n", kPACKS[p].name, kPACKS[p].prefix);
		return 0;
	}

	Check(kRETICLE_COUNT == 10, "the game's ten reticles");
	std::set<std::string> names;
	for(int r = 0; r < kRETICLE_COUNT; ++r)
	{
		Check(names.insert(kRETICLES[r]).second, "each reticle once");
		Check(GameFile(r) == std::string(kRETICLES[r]) + ".dds", "a reticle under the game's name");
	}
	Check(!std::strcmp(kPACKS[0].name, "Standard") && !kPACKS[0].prefix, "the first pack is the game's own, no files");
	Check(kPACK_COUNT >= 2, "a pack of VRV's");
	std::set<std::string> files;
	for(int p = 1; p < kPACK_COUNT; ++p)
	{
		Check(kPACKS[p].prefix && std::strlen(kPACKS[p].prefix) > 0, "a pack names its files");
		Check(std::strlen(kPACKS[p].label) <= 12, "a pack's button text fits its button");
		Check(PackOf(kPACKS[p].name) == p, "a pack found by its name");
		for(int r = 0; r < kRETICLE_COUNT; ++r)
		{
			const std::string file = ItemFile(p, r);
			Check(files.insert(file).second, "each pack's file its own name");
			Check(!names.count(file.substr(0, file.size() - 4)), "a pack's file does not take the game's place");
			Check(file == std::string(kPACKS[p].prefix) + kRETICLES[r] + ".dds", "a pack's file: its prefix and the reticle");
		}
	}
	Check(!std::strcmp(kPACKS[1].name, "vac34_crosshair_pack_0.6") && !std::strcmp(kPACKS[1].prefix, "vac34_xh06_"), "vacuum34's pack 0.6");
	Check(PackOf("nothing") == -1, "an unknown pack");

	// The profile's file.
	for(int p = 0; p < kPACK_COUNT; ++p)
	{
		int back = -1;
		Check(Parse(Text(p), back) && back == p, "a pack kept and read back");
		std::string crlf = Text(p);
		for(size_t at = crlf.find('\n'); at != std::string::npos; at = crlf.find('\n', at + 2)) crlf.insert(at, "\r");
		Check(Parse(crlf, back) && back == p, "Windows line ends read too");
	}
	Check(Text(1) == "VRV-crosshair 1\nvac34_crosshair_pack_0.6\n", "the file's text");
	int pack = 7;
	Check(!Parse("", pack) && pack == 0, "no file: the game's own");
	Check(!Parse("VRV-crosshair 2\nvac34_crosshair_pack_0.6\n", pack) && pack == 0, "another file: the game's own");
	Check(!Parse("VRV-crosshair 1\n", pack) && pack == 0, "no pack named: the game's own");
	Check(!Parse("VRV-crosshair 1\nvac34_crosshair_pack_9.9\n", pack) && pack == 0, "a pack VRV does not carry: the game's own");
	Check(!Parse("VRV-crosshair 1", pack) && pack == 0, "the first line alone: the game's own");
	Check(Parse("VRV-crosshair 1\nvac34_crosshair_pack_0.6", pack) && pack == 1, "the last line without its end");
	Check(Text(-1) == Text(0) && Text(kPACK_COUNT) == Text(0), "a value outside the packs: the game's own");
	Check(Clamp(-1) == 0 && Clamp(kPACK_COUNT) == 0 && Clamp(1) == 1, "the page's value kept to the packs");
	(void)argv;
	std::printf("PASS %d\n", checks);
	return 0;
}
