// The crosshair packs without the game (T-499, Crosshair.h): the reticles'
// names, each pack's files and the profile's VRV-crosshair.txt; the sizes
// (T-505, CrosshairSize.h) and the colours (T-508, CrosshairColour.h).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include "Crosshair.h"
#include "CrosshairSize.h"
#include "CursorAsset.h"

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
	// The colours (T-508, CrosshairColour.h): HSV of each pixel, alpha kept.
	Check(TintVar(kTINT_RETICLES, 0) == "vrv.crosshair.colour.mode" && TintVar(kTINT_CURSOR, 3) == "vrv.crosshair.cursor.light", "the page's colour variables");
	Check(TintVar(kTINT_RADAR, 0) == "vrv.crosshair.radar.mode" && TintVar(kTINT_RADAR, 3) == "vrv.crosshair.radar.light", "the radar's colour variables");
	uint8_t radarGrey[3] = { 75, 75, 75 };
	TintedColour(Tint(), radarGrey[0], radarGrey[1], radarGrey[2]);
	Check(radarGrey[0] == 75 && radarGrey[1] == 75 && radarGrey[2] == 75, "the radar as drawn: the game's grey");
	TintedColour(MakeTint(kTINT_COLORIZE, 200, 100, 100), radarGrey[0], radarGrey[1], radarGrey[2]);
	Check(radarGrey[0] == 0 && radarGrey[1] == 170 && radarGrey[2] == 255, "the radar colorized 200: its hue at full saturation and value");
	uint8_t radarLines[3] = { 75, 75, 75 };
	TintedColour(MakeTint(kTINT_HUE, 0, 100, 50), radarLines[0], radarLines[1], radarLines[2]);
	Check(radarLines[0] == 38 && radarLines[1] == 38 && radarLines[2] == 38, "the radar's grey at half light: darker");
	Check(Plain(Tint()) && Plain(MakeTint(kTINT_HUE, 0, 100, 100)) && !Plain(MakeTint(kTINT_HUE, 1, 100, 100)) && !Plain(MakeTint(kTINT_HUE, 0, 99, 100)) && !Plain(MakeTint(kTINT_COLORIZE, 0, 100, 100)), "plain: off, or a hue turned by nothing");
	Check(MakeTint(3, 360, 101, -1) == Tint() && MakeTint(2, 359, 0, 0) == MakeTint(2, 359, 0, 0) && MakeTint(2, 359, 0, 0).hue == 359, "values outside their ranges are the defaults");
	const std::vector<uint8_t> pixels = { 255, 0, 0, 255, 255, 255, 255, 128, 128, 128, 128, 255, 0, 0, 0, 255, 10, 200, 30, 0 };
	std::vector<uint8_t> px = pixels;
	ApplyTint(px, Tint());
	Check(px == pixels, "off leaves every byte");
	ApplyTint(px, MakeTint(kTINT_HUE, 0, 100, 100));
	Check(px == pixels, "a hue turned by nothing leaves every byte");
	ApplyTint(px, MakeTint(kTINT_HUE, 120, 100, 100));
	Check(px[0] == 0 && px[1] == 255 && px[2] == 0 && px[3] == 255, "red turned 120 degrees is green, alpha kept");
	Check(px[4] == 255 && px[5] == 255 && px[6] == 255 && px[7] == 128 && px[8] == 128 && px[9] == 128 && px[10] == 128, "Hue leaves white white and grey grey");
	Check(!memcmp(&px[16], &pixels[16], 4), "a wholly transparent pixel untouched");
	px = pixels;
	ApplyTint(px, MakeTint(kTINT_COLORIZE, 240, 100, 100));
	Check(px[0] == 0 && px[1] == 0 && px[2] == 255 && px[3] == 255, "Colorize: red takes the hue");
	Check(px[4] == 0 && px[5] == 0 && px[6] == 255 && px[7] == 128, "white takes the hue (the owner's white reticles), alpha kept");
	Check(px[8] == 0 && px[9] == 0 && px[10] == 128 && px[12] == 0 && px[13] == 0 && px[14] == 0, "grey its value of the hue, black stays black");
	px = pixels;
	ApplyTint(px, MakeTint(kTINT_COLORIZE, 60, 50, 50));
	Check(px[4] == 128 && px[5] == 128 && px[6] == 64, "Colorize's saturation and light: white at hue 60, 50 %, 50 %");
	px = pixels;
	ApplyTint(px, MakeTint(kTINT_HUE, 0, 0, 100));
	Check(px[0] == 255 && px[1] == 255 && px[2] == 255, "Hue's saturation 0: the grey of the value");
	px = pixels;
	ApplyTint(px, MakeTint(kTINT_HUE, 0, 100, 0));
	Check(px[0] == 0 && px[4] == 0 && px[7] == 128, "light 0: black, alpha kept");
	for(int hue = 0; hue < 360; hue += 15)
	{
		std::vector<uint8_t> turned = { 37, 180, 90, 255 };
		ApplyTint(turned, MakeTint(kTINT_HUE, hue, 100, 100));
		ApplyTint(turned, MakeTint(kTINT_HUE, (360 - hue) % 360, 100, 100));
		Check(std::abs(turned[0] - 37) <= 1 && std::abs(turned[1] - 180) <= 1 && std::abs(turned[2] - 90) <= 1, "a hue turned and back again within a level");
		std::vector<uint8_t> white = { 255, 255, 255, 255 };
		ApplyTint(white, MakeTint(kTINT_COLORIZE, hue, 100, 100));
		Check((white[0] == 255 || white[1] == 255 || white[2] == 255) && (white[0] == 0 || white[1] == 0 || white[2] == 0), "white colorized: the hue itself, full and pure");
	}
	// The game shows a UNORM picture's colours sRGB encoded (0 170 255 in
	// flight as 0 213 255), an sRGB one's as they are: a coloured picture is
	// the tint of the colours as shown, made sRGB.
	std::vector<uint8_t> shown = { 0, 1, 128, 255, 170, 0, 255, 255, 9, 9, 9, 0 };
	ShownColours(shown);
	Check(shown[0] == 0 && shown[1] == 13 && shown[2] == 188 && shown[3] == 255 && shown[4] == 213 && shown[6] == 255, "UNORM colours as the game shows them, alpha kept");
	Check(shown[8] == 9 && shown[9] == 9 && shown[10] == 9, "a wholly transparent pixel untouched");
	Picture unorm;
	unorm.w = 2; unorm.h = 1; unorm.rgba = { 255, 255, 255, 255, 0, 170, 255, 255 };
	Picture plainCopy = unorm;
	Colour(plainCopy, Tint());
	Check(plainCopy.rgba == unorm.rgba && !plainCopy.srgb, "plain: the picture as it was, UNORM");
	Picture colourCopy = unorm;
	Colour(colourCopy, MakeTint(kTINT_COLORIZE, 200, 100, 100));
	Check(colourCopy.srgb && colourCopy.rgba[0] == 0 && colourCopy.rgba[1] == 170 && colourCopy.rgba[2] == 255, "white colorized 200 is 0 170 255, sRGB: shown as it is");
	Picture huedCopy = unorm;
	Colour(huedCopy, MakeTint(kTINT_HUE, 0, 100, 99));
	Check(huedCopy.srgb && huedCopy.rgba[5] == 211 && huedCopy.rgba[6] == 252, "a UNORM colour tinted as shown (213 at 99 % light)");
	Picture srgbCopy = unorm;
	srgbCopy.srgb = true;
	Colour(srgbCopy, MakeTint(kTINT_HUE, 0, 100, 50));
	Check(srgbCopy.srgb && srgbCopy.rgba[5] == 85 && srgbCopy.rgba[6] == 128, "an sRGB picture's colours tinted as they are");
	Tint tints[kTINT_TARGETS] = { MakeTint(kTINT_HUE, 120, 80, 90), MakeTint(kTINT_COLORIZE, 200, 100, 60), MakeTint(kTINT_COLORIZE, 300, 100, 60) }, readTints[kTINT_TARGETS];
	Check(SettingsText(1, 4, tints) == "VRV-crosshair 1\nvac34_crosshair_pack_0.6\nsize 100\ncolour 1 120 80 90\ncursor 2 200 100 60\nradar 2 300 100 60\n", "the file's text with the colours");
	Check(ParseSettings(SettingsText(3, 7, tints), pack, readSize, readTints) && pack == 3 && readSize == 7 && readTints[0] == tints[0] && readTints[1] == tints[1] && readTints[2] == tints[2], "pack, size and all three colours persist together");
	std::string crlfColours = SettingsText(3, 7, tints);
	for(size_t at = crlfColours.find('\n'); at != std::string::npos; at = crlfColours.find('\n', at + 2)) crlfColours.insert(at, "\r");
	Check(ParseSettings(crlfColours, pack, readSize, readTints) && readTints[0] == tints[0] && readTints[1] == tints[1], "the colours with Windows line ends");
	Check(ParseSettings(Text(1) + "size 150\n", pack, readSize, readTints) && readSize == 6 && Plain(readTints[0]) && readTints[1].mode == kTINT_THEME, "a file of T-505 without colours: reticles as drawn, cursor follows theme");
	for(const char *bad : { "colour 1 120 80\n", "colour 4 0 100 100\n", "colour 1 360 100 100\n", "cursor 4 0 100 100\n", "cursor 1 0 101 100\n", "cursor x\n", "colour 1 2 3 4 5\n", "cursorsize 0\n", "cursorsize 26\n", "cursorsize 325\n" })
		Check(!ParseSettings(Text(1) + "size 100\n" + bad, pack, readSize, readTints) && Plain(readTints[0]) && readTints[1].mode == kTINT_THEME, "an invalid stored colour or cursor size rejected");
	{
		// T-997: Crosshair/Reticles also support Theme colour mode (mode 3), defaulting to Off (mode 0).
		Tint rtints[kTINT_TARGETS] = { MakeTintFor(kTINT_RETICLES, kTINT_THEME, 0, 100, 100), DefaultTint(kTINT_CURSOR), Tint() }, readRtints[kTINT_TARGETS];
		Check(DefaultTint(kTINT_RETICLES).mode == kTINT_OFF && rtints[kTINT_RETICLES].mode == kTINT_THEME && !Plain(rtints[kTINT_RETICLES]), "reticles default to Off and allow Theme mode");
		int rp = 0, rs = 0, rcs = 0;
		Check(ParseSettings(SettingsText(1, 4, 6, rtints), rp, rs, rcs, readRtints) && readRtints[kTINT_RETICLES].mode == kTINT_THEME, "reticle Theme mode persists round-trip");
		const Tint eff = EffectiveTint(rtints[kTINT_RETICLES], 0, 112, 224);
		Check(eff.mode == kTINT_COLORIZE && eff.hue >= 205 && eff.hue <= 215 && eff.saturation == 100 && eff.light >= 85 && eff.light <= 90, "EffectiveTint maps Theme mode to Colorize HSV of active HUD theme");
		Check(EffectiveTint(MakeTint(kTINT_HUE, 90, 80, 70), 0, 112, 224) == MakeTint(kTINT_HUE, 90, 80, 70), "EffectiveTint leaves non-Theme modes unchanged");
	}
	{
		// T-996: cursor mode 3 (Theme default) + cursor size 25%..300% persistence.
		Tint ctints[kTINT_TARGETS] = { Tint(), DefaultTint(kTINT_CURSOR), Tint() }, readCtints[kTINT_TARGETS];
		Check(ctints[kTINT_CURSOR].mode == kTINT_THEME && !Plain(ctints[kTINT_CURSOR]), "default cursor mode is Theme (auto from HUD theme)");
		for(int csize = 1; csize <= 12; ++csize)
		{
			int rp = 0, rs = 0, rcs = 0;
			const std::string saved = SettingsText(2, 6, csize, ctints);
			Check(ParseSettings(saved, rp, rs, rcs, readCtints) && rp == 2 && rs == 6 && rcs == csize && readCtints[kTINT_CURSOR].mode == kTINT_THEME,
				"cursor Theme mode and cursor size persist round-trip");
			Check(CursorPixels(csize) == 8 * csize, "cursor pixel size is 8..96 px across 25%..300%");
		}
		// T-996: white-outline-preserving interior tint mask (matching 8.cur / 6.cur).
		Picture mask;
		mask.w = 4; mask.h = 1; mask.srgb = true;
		mask.rgba = {
			255, 255, 255, 255, // pure white outline
			200, 200, 200, 255, // pure interior fill
			227, 227, 227, 255, // AA border blend between outline and fill
			255, 255, 255, 0    // transparent
		};
		Picture blue = mask;
		TintCursorMask(blue, 0, 93, 255); // exact 6.cur blue fill
		Check(blue.rgba[0] == 255 && blue.rgba[1] == 255 && blue.rgba[2] == 255 && blue.rgba[3] == 255, "white outline pixel stays pure white");
		Check(blue.rgba[4] == 0 && blue.rgba[5] == 93 && blue.rgba[6] == 255 && blue.rgba[7] == 255, "interior pixel takes exact fill RGB");
		Check(blue.rgba[8] > 120 && blue.rgba[8] < 135 && blue.rgba[9] > 168 && blue.rgba[9] < 180 && blue.rgba[10] == 255, "AA edge blends smoothly between fill and white outline");
		Check(blue.rgba[15] == 0 && blue.rgba[12] == 255, "transparent pixel untouched");
		// Theme auto-colour vs Off vs Colorize vs Hue fill resolution.
		uint8_t tr = 0, tg = 0, tb = 0, fr = 0, fg = 0, fb = 0;
		ThemeCursorRgb(0, 0, 100, 100, 100, 100, 100, tr, tg, tb);
		Check(tr == 0 && tg == 112 && tb == 224, "Standard HUD theme yields BZCC blue cursor fill");
		ThemeCursorRgb(1, 0, 100, 90, 100, 100, 100, tr, tg, tb); // Red preset
		Check(tr >= 195 && tg == 0 && tb == 0, "Red HUD theme yields red cursor fill");
		ThemeCursorRgb(0, 0, 0, 100, 100, 100, 100, tr, tg, tb); // Grey preset
		Check(tr == tg && tg == tb && tr <= 200 && tr >= 180, "Grey HUD theme caps interior below white outline");
		MaskFillRgb(DefaultTint(kTINT_CURSOR), 220, 40, 10, fr, fg, fb);
		Check(fr == 220 && fg == 40 && fb == 10, "Theme mode uses active HUD theme RGB");
		MaskFillRgb(MakeTintFor(kTINT_CURSOR, kTINT_OFF, 0, 100, 100), 220, 40, 10, fr, fg, fb);
		Check(fr == 200 && fg == 200 && fb == 200, "Off mode restores neutral grey interior");
		MaskFillRgb(MakeTintFor(kTINT_CURSOR, kTINT_COLORIZE, 120, 100, 100), 220, 40, 10, fr, fg, fb);
		Check(fr == 0 && fg == 255 && fb == 0, "Colorize mode sets custom individual colour");
		// ConfigureCursors() patching for Stock/Mirrored (bzgame_init.cfg) and BZui (bzgame_init_cursor.cfg).
		Check(CursorDdsName(32) == "vrv_cursor_32.dds" && CursorTgaName(48) == "vrv_cursor_48.tga" && CursorDdsNameW(64) == L"vrv_cursor_64.dds", "size-scoped cursor asset names prevent Bitmap::Manager size mismatch crashes");
		std::map<std::string, std::string> stockFiles = {
			{ "bzgame_init.cfg", "ConfigureInterface() {}\r\nConfigureCursors()\r\n{\r\n\tCreateCursor(\"Default\") { Size(32, 32); Hotspot(5, 10); Image(\"cursor.tga\"); Frames(0, 15); }\r\n}\r\nCmd(\"x\");\r\n" }
		};
		Check(PatchCursorConfig(stockFiles, 64), "PatchCursorConfig patches stock bzgame_init.cfg");
		Check(stockFiles["bzgame_init.cfg"].find("Size(64, 64);") != std::string::npos &&
			stockFiles["bzgame_init.cfg"].find("Hotspot(0, 0);") != std::string::npos &&
			stockFiles["bzgame_init.cfg"].find("Image(\"vrv_cursor_64.tga\");") != std::string::npos &&
			stockFiles["bzgame_init.cfg"].find("Cmd(\"x\");") != std::string::npos, "patched stock init keeps rest of file and sets 64x64 vrv_cursor_64.tga");
		const std::string once = stockFiles["bzgame_init.cfg"];
		Check(PatchCursorConfig(stockFiles, 64) && stockFiles["bzgame_init.cfg"] == once, "PatchCursorConfig is idempotent");
		std::map<std::string, std::string> bzuiFiles = {
			{ "bzgame_init.cfg", "Exec(\"bzgame_init_cursor.cfg\");\r\n" },
			{ "bzgame_init_cursor.cfg", "ConfigureCursors()\r\n{\r\n\tCreateCursor(\"Default\") { Size(32, 32); Hotspot(0, 0); Image(\"cursorHD.tga\"); Frames(0, 0); }\r\n}\r\n" }
		};
		Check(PatchCursorConfig(bzuiFiles, 48) && bzuiFiles["bzgame_init_cursor.cfg"].find("Size(48, 48);") != std::string::npos &&
			bzuiFiles["bzgame_init_cursor.cfg"].find("Image(\"vrv_cursor_48.tga\");") != std::string::npos, "PatchCursorConfig patches BZui bzgame_init_cursor.cfg");
		// Real shipped vrv_cursor.cur asset verification when path is supplied.
		if(argc > 1 && std::strcmp(argv[1], "list") != 0)
		{
			std::ifstream in(argv[1], std::ios::binary);
			const std::string curBytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
			Check(!curBytes.empty(), "vrv_cursor.cur readable");
			for(int csize = 1; csize <= 12; ++csize)
			{
				Picture p;
				const int side = CursorPixels(csize);
				Check(DecodeCur(curBytes, side, p) && p.w == side && p.h == side && p.srgb, "vrv_cursor.cur decodes cleanly at every size 8..96 px");
				int whiteOutline = 0, greyFill = 0;
				for(size_t i = 0; i < p.rgba.size(); i += 4)
				{
					if(!p.rgba[i + 3]) continue;
					if(p.rgba[i] == 255 && p.rgba[i + 1] == 255 && p.rgba[i + 2] == 255) ++whiteOutline;
					else if(p.rgba[i] == 200 && p.rgba[i + 1] == 200 && p.rgba[i + 2] == 200) ++greyFill;
				}
				Check(whiteOutline > 0 && greyFill > 0, "vrv_cursor.cur has both white outline and grey interior fill");
				TintCursorMask(p, 255, 0, 128);
				int keptWhite = 0, coloredFill = 0;
				for(size_t i = 0; i < p.rgba.size(); i += 4)
				{
					if(!p.rgba[i + 3]) continue;
					if(p.rgba[i] == 255 && p.rgba[i + 1] == 255 && p.rgba[i + 2] == 255) ++keptWhite;
					else if(p.rgba[i] == 255 && p.rgba[i + 1] == 0 && p.rgba[i + 2] == 128) ++coloredFill;
				}
				Check(keptWhite == whiteOutline && coloredFill == greyFill, "vrv_cursor.cur tint preserves every white outline pixel and colours every interior pixel");
			}
		}
	}
	made.tint = MakeTint(kTINT_COLORIZE, 30, 70, 80);
	Check(ParseMade(MadeText(made), back) && back.tint == made.tint && back.size == made.size, "the started colour kept for the page's Now");
	Check(ParseMade("VRV-crosshair-made 1\npack Standard\nsize 300\nhud 2\n", back) && Plain(back.tint), "a marker of T-505: as drawn");
	Check(!ParseMade("VRV-crosshair-made 1\npack Standard\nsize 100\nhud 2\ncolour 2 400 0 0\n", back), "an invalid started colour rejected");
	Check(!Resized(4, Tint()) && Resized(4, MakeTint(kTINT_HUE, 10, 100, 100)) && Resized(5, Tint()), "sheets made at the flight's size when resized or coloured");
	// The cursor's picture beside the After Minigun.
	Picture cursorSheet;
	cursorSheet.w = cursorSheet.h = 128;
	cursorSheet.rgba.resize(128 * 128 * 4);
	for(int y = 0; y < 128; ++y) for(int x = 0; x < 128; ++x)
	{
		uint8_t *p = &cursorSheet.rgba[(y * 128 + x) * 4];
		p[0] = (uint8_t)x; p[1] = (uint8_t)y; p[3] = 255;
	}
	const Picture cursorFrame = CursorFrame(cursorSheet);
	Check(cursorFrame.w == 64 && cursorFrame.h == 64, "the cursor's first frame, twice as big");
	bool frameExact = true;
	for(int y = 0; y < 64; ++y) for(int x = 0; x < 64; ++x)
		frameExact = frameExact && cursorFrame.rgba[(y * 64 + x) * 4] == x / 2 && cursorFrame.rgba[(y * 64 + x) * 4 + 1] == y / 2;
	Check(frameExact, "the top-left frame by nearest pixels, nothing of the next frames");
	Check(CursorFrame(Picture()).rgba.empty(), "no sheet, no frame");
	Spot cursorSpot = CursorSpot(1914, 1055, 64);
	Check(cursorSpot.units == 29 && cursorSpot.x == 625 && cursorSpot.y == 77, "the cursor at 1914 x 1055: 64 texels in 29 units at the After box's bottom right");
	for(const auto &client : clients)
		for(float hud : { 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 4.0f })
		{
			if(hud > MenuScale(client[0], client[1])) continue;
			cursorSpot = CursorSpot(client[0], client[1], 64);
			Check(cursorSpot.x >= kBOX_W && cursorSpot.x + cursorSpot.units <= 2 * kBOX_W && cursorSpot.y >= kBOX_TOP && cursorSpot.y + cursorSpot.units <= kBOX_TOP + kBOX_H, "the cursor inside the After box");
			for(int size = 1; size <= 12; ++size)
			{
				spot = PreviewSpot(client[0], client[1], hud, size, 1);
				Check(cursorSpot.x >= spot.x + spot.units || cursorSpot.y >= spot.y + spot.units, "the cursor clear of the After Minigun");
			}
		}
	(void)argv;
	std::printf("PASS %d\n", checks);
	return 0;
}
