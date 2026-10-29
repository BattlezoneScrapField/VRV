// The crosshair packs without the game (T-499, Crosshair.h): the reticles'
// names, each pack's files and the profile's VRV-crosshair.txt.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include "Crosshair.h"
#include "CrosshairSize.h"

using namespace vrv::crosshair;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }

int main(int argc, char **argv)
{
	// Test-Crosshair.ps1: the reticles and the packs, to match the files.
	if(argc > 1 && !std::strcmp(argv[1], "list"))
	{
		for(const char *reticle : kRETICLES) std::printf("reticle %s\n", reticle);
		for(int p = 1; p < kPACK_COUNT; ++p)
		{
			std::printf("pack %s %s", kPACKS[p].name, kPACKS[p].prefix);
			for(int r = 0; r < kRETICLE_COUNT; ++r) if(Carries(p, r)) std::printf(" %s", kRETICLES[r]);
			std::printf("\n");
		}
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
	for(int r = 0; r < kRETICLE_COUNT; ++r) Check(!Carries(0, r), "the game's own pack carries no copy");
	Check(kPACK_COUNT >= 2, "a pack of VRV's");
	std::set<std::string> files;
	for(int p = 1; p < kPACK_COUNT; ++p)
	{
		Check(kPACKS[p].prefix && std::strlen(kPACKS[p].prefix) > 0, "a pack names its files");
		Check(std::strlen(kPACKS[p].label) <= 16, "a pack's button text fits its button");
		Check(PackOf(kPACKS[p].name) == p, "a pack found by its name");
		Check(files.insert(PreviewFile(p)).second && PreviewFile(p) == std::string(kPACKS[p].prefix) + "preview.dds", "a pack's preview, its own name");
		int carried = 0;
		for(int r = 0; r < kRETICLE_COUNT; ++r)
		{
			if(!Carries(p, r)) continue;
			++carried;
			const std::string file = ItemFile(p, r);
			Check(files.insert(file).second, "each pack's file its own name");
			Check(!names.count(file.substr(0, file.size() - 4)), "a pack's file does not take the game's place");
			Check(file == std::string(kPACKS[p].prefix) + kRETICLES[r] + ".dds", "a pack's file: its prefix and the reticle");
		}
		Check(carried > 0, "a pack carries a reticle");
		// What a pack leaves to the game is reticles the game names.
		if(kPACKS[p].without)
		{
			int words = 1;
			for(const char *c = kPACKS[p].without; *c; ++c) words += *c == ' ';
			Check(carried == kRETICLE_COUNT - words, "a pack leaves only the game's reticles to the game");
		}
		else Check(carried == kRETICLE_COUNT, "a pack carries every reticle");
	}
	Check(!std::strcmp(kPACKS[1].name, "vac34_crosshair_pack_0.6") && !std::strcmp(kPACKS[1].prefix, "vac34_xh06_"), "vacuum34's pack 0.6");
	// The owner's reticle mods one by one (T-498); Reticles 1 has no ir_horn.
	Check(kPACK_COUNT == 26, "the game's own, pack 0.6 and vacuum34's 24 reticle mods");
	const int one = PackOf("vac34_crosshair_reticles_1");
	Check(one > 1 && !Carries(one, 2) && Carries(one, 0) && Carries(one, 1) && Carries(one, 3) && Carries(one, 9), "Reticles 1 leaves ir_horn to the game");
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
	// A contrasting source with distinct RGBA values. Every output pixel at
	// every offered size must be an unchanged source pixel, including alpha.
	Picture source;
	source.w = source.h = 128;
	source.srgb = true;
	source.rgba.resize(128 * 128 * 4);
	for(int y = 0; y < 128; ++y) for(int x = 0; x < 128; ++x)
	{
		uint8_t *p = &source.rgba[(y * 128 + x) * 4];
		p[0] = (uint8_t)x; p[1] = (uint8_t)y; p[2] = (uint8_t)((x + y) % 2 ? 255 : 0); p[3] = (uint8_t)(x % 2 ? 255 : 0);
	}
	for(int size = 1; size <= 12; ++size)
	{
		Check(Percent(size) == 25 * size && SizeOf(25 * size) == size, "twelve linear percentage steps");
		for(float hud : { 1.0f, 1.5f, 2.0f, 2.5f, 5.0f })
		{
			const Picture out = Sized(source, hud, size);
			Check(out.w == (int)(128 * hud * size / 4) && out.h == out.w && out.srgb, "sheet dimensions linear in percentage and HUD scale; colour space retained");
			bool exact = true;
			for(int y = 0; y < out.h; ++y) for(int x = 0; x < out.w; ++x)
			{
				const int u = (2 * x + 1) * 128 / (2 * out.w), v = (2 * y + 1) * 128 / (2 * out.h);
				exact = exact && !memcmp(&out.rgba[(y * out.w + x) * 4], &source.rgba[(v * 128 + u) * 4], 4);
			}
			Check(exact, "nearest pixels only at every step; no averaging or AA");
			Picture decoded;
			Check(DecodeDds(PictureDds(out), decoded) && decoded.rgba == out.rgba && decoded.srgb && decoded.w == out.w, "uncompressed DDS round-trip preserves all pixels and sRGB");
			const Picture frame = Minigun(source, hud, size);
			Check(frame.w == (out.w + 2) / 4 && frame.h == frame.w, "minigun preview uses actual reticle pixel dimensions");
			for(size_t i = 0; i < frame.rgba.size(); i += 4)
				Check(frame.rgba[i] >= 32 && frame.rgba[i] < 64 && frame.rgba[i + 1] >= 32 && frame.rgba[i + 1] < 64, "minigun frame never bleeds adjacent sprites");
		}
		int readSize = 0;
		Check(ParseSettings(SettingsText(1, size), pack, readSize) && pack == 1 && readSize == size, "pack and size persist together");
	}
	int readSize = 0;
	Check(ParseSettings(Text(1), pack, readSize) && pack == 1 && readSize == 4, "old pack-only preferences migrate to 100 percent");
	for(const char *bad : { "size 0", "size 26", "size 325", "size -25", "size broken" })
		Check(!ParseSettings(Text(1) + bad + "\n", pack, readSize), "invalid stored percentage rejected");
	Check(Nearest(Picture(), 0, 0).rgba.empty() && Nearest(source, -1, 4).rgba.empty(), "invalid images and dimensions are rejected");
	Picture invalid;
	Check(!DecodeDds("DDS ", invalid) && invalid.rgba.empty(), "truncated DDS rejected");
	// Independent compressed-block fixtures exercise the stock decoder,
	// rather than only decoding our own uncompressed encoder's output.
	Picture small;
	small.w = small.h = 4; small.rgba.assign(64, 0);
	std::string bc = PictureDds(small).substr(0, 148);
	uint32_t format = 71; memcpy(&bc[128], &format, 4); // BC1_UNORM
	const uint8_t redGreen[] = {0, 248, 224, 7, 0xE4, 0xE4, 0xE4, 0xE4};
	bc.append((const char *)redGreen, sizeof(redGreen));
	Check(DecodeDds(bc, invalid) && invalid.w == 4 && !invalid.srgb, "BC1 stock block decodes");
	const uint8_t expected[] = {255,0,0,255, 0,255,0,255, 170,85,0,255, 85,170,0,255};
	Check(!memcmp(invalid.rgba.data(), expected, sizeof(expected)), "BC1 independent red/green palette and indices");
	format = 78; memcpy(&bc[128], &format, 4); // BC3_UNORM_SRGB
	bc.resize(148);
	const uint8_t alpha[] = {255,0,0x88,0xC6,0xFA,0x88,0xC6,0xFA};
	bc.append((const char *)alpha, sizeof(alpha)); bc.append((const char *)redGreen, sizeof(redGreen));
	Check(DecodeDds(bc, invalid) && invalid.srgb, "stock BC3 sRGB retained");
	const uint8_t expectedAlpha[] = {255,0,218,182,145,109,72,36};
	for(int i = 0; i < 8; ++i) Check(invalid.rgba[4 * i + 3] == expectedAlpha[i], "BC3 independent alpha palette and indices");
	bc.pop_back(); Check(!DecodeDds(bc, invalid), "truncated compressed block rejected");
	Made made;
	made.pack = kPACKS[1].name; made.size = 12; made.hud = 2.0f;
	Made back;
	Check(ParseMade(MadeText(made), back) && back.pack == made.pack && back.size == 12 && back.hud == 2.0f, "game-start projection marker round-trip");
	Check(!ParseMade("VRV-crosshair-made 1extra\npack Standard\nsize 300\nhud 2\n", back), "foreign marker header rejected");
	Check(!ParseMade("VRV-crosshair-made 1\npack Standard\nsize 301\nhud 2\n", back), "invalid game-start size rejected");
	Check(!ParseMade("VRV-crosshair-made 1\npack missing\nsize 300\nhud 2\n", back), "unknown game-start pack rejected");
	std::string table(112, '\0');
	memcpy(&table[0], "minigun", 7); memcpy(&table[32], "ir_cann", 7);
	memcpy(&table[56], "other", 5); memcpy(&table[88], "other", 5);
	const uint16_t rect[] = {32, 32, 32, 32, 128, 128};
	memcpy(&table[40], rect, sizeof(rect));
	for(int size = 1; size <= 12; ++size)
	{
		std::string out; int changed = 0;
		Check(SizedSprites(table, size, out, changed) && changed == 1, "only reticle records selected");
		Check(out.substr(56) == table.substr(56) && out.substr(0, 40) == table.substr(0, 40) && out.substr(52, 4) == table.substr(52, 4), "sprite names, unrelated sprites and flags unchanged");
		uint16_t actual[6]; memcpy(actual, &out[40], sizeof(actual));
		for(int k = 0; k < 6; ++k) Check(actual[k] == rect[k] * size / 4, "sprite extent and UV denominator scale together");
	}
	std::string out; int changed = 0;
	Check(!SizedSprites("broken", 4, out, changed), "truncated sprite table rejected");
	// The page's Minigun (T-505): measured in the game at 1914 x 1055, HUD
	// 2.0, a menu unit 2.1979 pixels; 50 % and 300 % as VRV.log logged them.
	Check(std::fabs(MenuScale(1914, 1055) - 1055 / 480.0) < 1e-9 && std::fabs(MenuScale(1024, 768) - 1.6) < 1e-9, "menu scale: the client's height / 480 on a wide screen, width / 640 on a tall one");
	Spot spot = PreviewSpot(1914, 1055, 2.0f, 12, 1);
	Check(spot.texels == 192 && spot.units == 87 && spot.x == 451 && spot.y == 17, "After 300 %: the flight's 192 texels in 87 menu units, centred in the second box");
	spot = PreviewSpot(1914, 1055, 2.0f, 2, 0);
	Check(spot.texels == 32 && spot.units == 15 && spot.x == 157 && spot.y == 53, "Now 50 %: 32 texels in 15 units, centred in the first box");
	const int clients[][2] = { { 1914, 1055 }, { 1280, 720 }, { 2560, 1440 }, { 3840, 2160 }, { 1024, 768 } };
	for(const auto &client : clients)
		for(float hud : { 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 4.0f })
		{
			const double s = MenuScale(client[0], client[1]);
			if(hud > s) continue; // the game holds hudScale to its window (3.0 drawn as 2.0 at 1914 x 1055)
			for(int size = 1; size <= 12; ++size)
				for(int box = 0; box < 2; ++box)
				{
					spot = PreviewSpot(client[0], client[1], hud, size, box);
					Check(spot.texels == MinigunSide(hud, size) && std::fabs(spot.units * s - spot.texels) <= s / 2 + 1e-9, "the picture drawn within half a menu unit of the flight's pixels");
					Check(spot.x >= box * kBOX_W && spot.x + spot.units <= (box + 1) * kBOX_W && spot.y >= kBOX_TOP && spot.y + spot.units <= kBOX_TOP + kBOX_H, "inside its box, under the labels");
					Check(std::abs(2 * spot.x + spot.units - (2 * box + 1) * kBOX_W) <= 1 && std::abs(2 * spot.y + spot.units - (2 * kBOX_TOP + kBOX_H)) <= 1, "centred in its box");
				}
		}
	(void)argv;
	std::printf("PASS %d\n", checks);
	return 0;
}
