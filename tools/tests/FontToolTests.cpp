// The Font Tool's core (src/shared/FontTool.h, T-629) without the game: the
// library list, the player's settings, the nine native files a role is made
// into, the interface files' font lines and the applied manifest. With
// --library <vrv_fonts.list> --init <bzgame_init.cfg> it also makes every
// role of real supplied families at all nine UI scales.
#include "BitmapFont.h"
#include "FontBundle.h"
#include "FontTool.h"
#include "NativeUiText.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

using namespace vrv;
using namespace vrv::fonts;
namespace fs = std::filesystem;

static int checks = 0;
#define CHECK(x) do { ++checks; if(!(x)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); std::exit(1); } } while(0)

static bitmapfont::Face Synthetic(int height)
{
	bitmapfont::Face face;
	face.height = height; face.ascent = height - 1; face.descent = 1;
	for(int c = 32; c < 127; ++c)
	{
		bitmapfont::Glyph g;
		g.code = static_cast<unsigned char>(c);
		g.advance = height / 2 + (c % 3);
		g.w = c == ' ' ? 0 : height / 2; g.h = c == ' ' ? 0 : height - 2; g.x = 0; g.y = 1;
		g.pixels.assign(static_cast<size_t>(g.w) * g.h, 200);
		face.glyphs.push_back(g);
	}
	return face;
}
static std::string ReadFile(const fs::path &path) { return ReadAll(path); }
static void WriteFile(const fs::path &path, const std::string &bytes) { std::ofstream out(path, std::ios::binary | std::ios::trunc); out.write(bytes.data(), static_cast<std::streamsize>(bytes.size())); }

static const char kLIST[] =
	"VRV-FONTS 2\n"
	"F\tstock\tStock game\n"
	"S\tstock\tds\t6\tinterface/Fonts/DS/ds_6.bmf\n"
	"S\tstock\tbgmm\t12\tinterface/Fonts/BGMM/bgmm_12.bmf\n"
	"F\tbz1\tBZ1 UI\n"
	"R\tbz1\tbzone\t6\tvac34_ex_bzui_bzone_6.bmf\n"
	"F\tf_0123456789abcdef0123\tSegoe UI\n"
	"P\tf_0123456789abcdef0123\tds\t8\tvrv_f_0123456789abcdef01234567.vfz\n"
	"P\tf_0123456789abcdef0123\tds\t12\tvrv_f_0123456789abcdef01234568.vfz\n"
	"P\tf_0123456789abcdef0123\tds\t20\tvrv_f_0123456789abcdef01234569.vfz\n";

static void LibraryTests()
{
	Library lib;
	CHECK(ParseLibrary(kLIST, lib));
	CHECK(lib.families.size() == 3 && lib.families[0].id == "stock" && lib.families[1].id == "bz1");
	CHECK(lib.Find("f_0123456789abcdef0123") == 2 && lib.families[2].faces.at("ds").size() == 3);
	CHECK(lib.families[0].faces.at("ds").at(6).kind == 'S');
	Library kept = lib;
	// Damaged lists change nothing.
	for(const char *bad : {
		"VRV-FONTS 1\nF\tstock\tStock\nS\tstock\tds\t6\tinterface/ds_6.bmf\n",
		"VRV-FONTS 2\nF\tstock\tStock\nS\tstock\tds\t6\tinterface/../ds_6.bmf\n",
		"VRV-FONTS 2\nF\tstock\tStock\nS\tstock\tds\t6\tC:/x/ds_6.bmf\n",
		"VRV-FONTS 2\nF\tstock\tStock\nP\tstock\tds\t6\tvrv_f_short.vfz\n",
		"VRV-FONTS 2\nF\tstock\tStock\nR\tstock\tds\t6\tother_ds_6.bmf\n",
		"VRV-FONTS 2\nF\tstock\tStock\nS\tstock\tds\t0\tinterface/ds_6.bmf\n",
		"VRV-FONTS 2\nF\tstock\tStock\nS\tstock\tDS\t6\tinterface/ds_6.bmf\n",
		"VRV-FONTS 2\nF\tstock\tStock\nF\tstock\tAgain\nS\tstock\tds\t6\tinterface/ds_6.bmf\n",
		"VRV-FONTS 2\nF\tstock\tStock\n",
		"VRV-FONTS 2\nF\tevil\tStock\nS\tevil\tds\t6\tinterface/ds_6.bmf\n",
		"VRV-FONTS 2\nS\tstock\tds\t6\tinterface/ds_6.bmf\n",
		"" })
	{
		CHECK(!ParseLibrary(bad, lib));
		CHECK(lib.families.size() == kept.families.size());
	}
	// A label never carries a quote or a backslash into a cfg string.
	CHECK(ParseLibrary("VRV-FONTS 2\r\nF\tstock\tA\"b\\c\r\nS\tstock\tds\t6\tinterface/ds_6.bmf\r\n", lib));
	CHECK(lib.families[0].label == "A b c");

	// The size picked: exact, else the next larger, else the largest.
	CHECK(ParseLibrary(kLIST, lib));
	const Family &f = lib.families[2];
	int size = 0; Source source;
	CHECK(Pick(f, "ds", 12, size, source) && size == 12);
	CHECK(Pick(f, "ds", 9, size, source) && size == 12);
	CHECK(Pick(f, "ds", 4, size, source) && size == 8);
	CHECK(Pick(f, "ds", 60, size, source) && size == 20);
	CHECK(!Pick(f, "bgmm", 12, size, source));
	CHECK(FaceOf(f, kLARGE, "") == "ds" && FaceOf(lib.families[0], kLARGE, "") == "bgmm" && FaceOf(lib.families[0], kTINY, "") == "ds");
}

static void SettingsTests()
{
	Library lib;
	CHECK(ParseLibrary(kLIST, lib));
	Settings s;
	s.roles[kTINY].family = "f_0123456789abcdef0123"; s.roles[kTINY].face = "ds";
	SetNumber(s.roles[kTINY], F_SIZE, 3); SetNumber(s.roles[kTINY], F_SHADOW, 1); SetNumber(s.roles[kTINY], F_BRIGHT, 140);
	s.roles[kLARGE].family = "bz1";
	SetNumber(s.roles[kLARGE], F_STROKE, 9); // clamped to 3
	CHECK(s.roles[kLARGE].stroke == 3);
	Settings back;
	CHECK(ParseSettings(SettingsText(s), back, &lib) && back == s);
	CHECK(!ParseSettings("VRV-fonts 2\r\n", back));
	// Out of range, malformed and unknown values keep the defaults.
	CHECK(ParseSettings("VRV-fonts 1\nTINY.size=99\nTINY.spacing=-1x\nTINY.brightness=--5\nNOPE.size=1\nTINY.stroke=2\nTINY\nTINY.face=../x\n", back));
	CHECK(back.roles[kTINY].size == 0 && back.roles[kTINY].spacing == 0 && back.roles[kTINY].brightness == 100 && back.roles[kTINY].stroke == 2 && back.roles[kTINY].face.empty());
	// A family the library lacks: the role is the game's own again.
	CHECK(ParseSettings("VRV-fonts 1\nSMALL.family=f_ffffffffffffffffffff\nSMALL.size=4\nMEDIUM.family=bz1\nMEDIUM.face=nosuch\n", back, &lib));
	CHECK(Plain(back.roles[kSMALL]) && back.roles[kSMALL].size == 0);
	CHECK(back.roles[kMEDIUM].family == "bz1" && back.roles[kMEDIUM].face.empty());
	// The first draft (T-629 review): no saved draft, an applied family this
	// library no longer has -> that role is the game's own, the rest kept.
	Settings applied = s;
	applied.roles[kSMALL].family = "f_ffffffffffffffffffff"; applied.roles[kSMALL].face = "bgmm";
	const Settings first = DraftOf("", applied, lib);
	CHECK(Plain(first.roles[kSMALL]) && first.roles[kTINY] == s.roles[kTINY] && first.roles[kLARGE] == s.roles[kLARGE]);
	for(const Edit &e : first.roles) CHECK(Plain(e) || lib.Find(e.family) >= 0);
	// A saved draft wins over what was applied.
	CHECK(DraftOf(SettingsText(s), applied, lib) == s);
	for(int f = 0; f < F_COUNT; ++f) CHECK(kFIELDS[f].low <= kFIELDS[f].def && kFIELDS[f].def <= kFIELDS[f].high && kFIELDS[f].step > 0);
	CHECK(NumberOf(Edit(), F_SHARP) == 1 && NumberOf(Edit(), F_BRIGHT) == 100);
}

// The game's 2.0.185 interface file (the role lines at the top of
// ConfigureInterface) or the one given.
static const char kINIT[] =
	"// interface\r\nConfigureInterface()\r\n{\r\n\t//example: CreateFontRedux(\"LARGE\", \"myfontfile\");\r\n"
	"\tCreateFontRedux(\"LARGE\", \"bgmm\");\r\n\tCreateFontRedux(\"MEDIUM\", \"bgmm\");\r\n\tCreateFontRedux(\"SMALL\", \"bgmm\");\r\n"
	"\tCreateFontRedux(\"TINY\", \"ds\");\r\n\tCreateFontRedux(\"SYSTEM\", \"bgmm\"); // the console\r\n}\r\nExec(\"bzgame_init_font.cfg\");\r\n";

static void ProjectionTests(const std::string &init)
{
	CHECK(FontLineRole("\tCreateFontRedux(\"TINY\", \"ds\");") == kTINY);
	CHECK(FontLineRole("CreateFont(\"large\", \"x.bmf\"); // c") == kLARGE);
	CHECK(FontLineRole("//CreateFontRedux(\"TINY\", \"ds\");") < 0);
	CHECK(FontLineRole("CreateFontRedux(\"TINY\", \"ds\"); CreateFont(\"X\", \"y\");") < 0);
	CHECK(FontLineRole("CreateFontRedux(\"VRVFONTSAFE\", \"ds\");") < 0);
	std::string base;
	CHECK(FontLineRole("  CreateFontScaled(\"SMALL\", \"seg\", 8, 4);", &base) == kSMALL && base == "seg");

	const auto read = [](const std::map<std::string, std::string> &files) {
		return [files](const std::string &name) { const auto f = files.find(name); return f == files.end() ? std::string() : f->second; };
	};
	std::map<std::string, std::string> files = { { "bzgame_init.cfg", init }, { "bzgame_init_font.cfg", "ConfigureInterface()\n{\n\tCreateFontRedux(\"TINY\", \"bzone\");\n}\n" } };
	const auto original = files;
	CHECK(ActiveBase(read(files), kTINY) == "ds" || ActiveBase(read(files), kTINY) == "bzone");
	Roles roles;
	roles.on[kTINY] = roles.on[kLARGE] = true; roles.safe = true;
	ProjectFonts(files, roles);
	const std::string &root = files["bzgame_init.cfg"];
	CHECK(root.find("CreateFontRedux(\"TINY\", \"vrvfont_tiny\"); // VRV font") != std::string::npos);
	CHECK(root.find("// VRV font: CreateFontRedux(\"TINY\", \"ds\");") != std::string::npos);
	CHECK(root.find("CreateFontRedux(\"LARGE\", \"vrvfont_large\"); // VRV font") != std::string::npos);
	CHECK(root.find("CreateFontRedux(\"MEDIUM\", \"bgmm\");") != std::string::npos && root.find("vrvfont_medium") == std::string::npos);
	CHECK(root.find("CreateFont(\"VRVFONTSAFE\", \"vrvfont_safe.bmf\")") != std::string::npos);
	CHECK(files["bzgame_init_font.cfg"].find("CreateFontRedux(\"TINY\", \"vrvfont_tiny\"); // VRV font\n") != std::string::npos);
	CHECK(ActiveBase(read(files), kTINY) == "vrvfont_tiny" && ActiveBase(read(files), kSMALL) == "bgmm");
	// Idempotent, and the game's text comes back byte for byte.
	auto again = files;
	ProjectFonts(again, roles);
	CHECK(again == files);
	for(auto &file : files) CHECK(RestoreFonts(file.second) == original.at(file.first));
	Roles none;
	ProjectFonts(again, none);
	CHECK(again == original);
	// A role no file names goes on the root's top, in its own block.
	std::map<std::string, std::string> bare = { { "bzgame_init.cfg", "ConfigureInterface()\n{\n}\n" } };
	Roles system; system.on[kSYSTEM] = true;
	ProjectFonts(bare, system);
	CHECK(bare["bzgame_init.cfg"].rfind("ConfigureInterface() { CreateFontRedux(\"SYSTEM\", \"vrvfont_system\"); } // VRV font\n", 0) == 0);
	CHECK(ActiveBase(read(bare), kSYSTEM) == "vrvfont_system");
	CHECK(RestoreFonts(bare["bzgame_init.cfg"]) == "ConfigureInterface()\n{\n}\n");
	// A file without a trailing newline and with LF endings keeps them.
	std::map<std::string, std::string> lf = { { "bzgame_init.cfg", "// x\n\tCreateFontRedux(\"TINY\", \"ds\");" } };
	ProjectFonts(lf, roles);
	CHECK(lf["bzgame_init.cfg"].find("\r") == std::string::npos);
	CHECK(RestoreFonts(lf["bzgame_init.cfg"]) == "// x\n\tCreateFontRedux(\"TINY\", \"ds\");");
}

// T-694: the family row, the names a mission can load, the file a role reads.
static void InFlightTests()
{
	Settings s;
	s.roles[kTINY].family = "bz1"; s.roles[kTINY].face = "bzone"; s.roles[kTINY].size = 2;
	s.roles[kLARGE].family = "stock"; s.roles[kLARGE].face = "ds";
	SetFamily(s, "f_0123456789abcdef0123");
	for(const Edit &e : s.roles) CHECK(e.family == "f_0123456789abcdef0123" && e.face.empty());
	CHECK(s.roles[kTINY].size == 2);
	SetFamily(s.roles[kSMALL], "bz1");
	CHECK(s.roles[kSMALL].family == "bz1" && s.roles[kTINY].family == "f_0123456789abcdef0123");
	SetFamily(s, "");
	for(const Edit &e : s.roles) CHECK(e == Edit());

	Applied a;
	CHECK(InUseText(a) == "In use: the game's own fonts.");
	for(int r = 0; r < kROLES; ++r) { a.roles.on[r] = true; a.labels[r] = std::string("BZ1 UI / ") + kROLE_INFO[r].face; }
	CHECK(InUseText(a) == "In use: BZ1 UI on every role.");
	a.roles.on[kSMALL] = false; a.labels[kSMALL].clear();
	CHECK(InUseText(a).find("Small game's own") != std::string::npos && InUseText(a).find("Tiny BZ1 UI / ds") != std::string::npos);

	const fs::path folder = fs::temp_directory_path() / ("VRV-font-names-" + std::to_string(GetCurrentProcessId()));
	std::error_code error;
	fs::remove_all(folder, error);
	CHECK(ReserveNames(folder));
	size_t names = 0;
	for(const auto &entry : fs::directory_iterator(folder, error)) { (void)entry; ++names; }
	CHECK(names == kROLES * kSCALES * 2);
	bitmapfont::Face empty;
	CHECK(bitmapfont::Parse(ReadFile(folder / FileName(kTINY, 2, false)), ReadFile(folder / FileName(kTINY, 2, true)), empty));
	// A real font is never replaced, and reserved names are not applied fonts.
	WriteFile(folder / FileName(kLARGE, 0, false), "real");
	CHECK(ReserveNames(folder));
	CHECK(ReadFile(folder / FileName(kLARGE, 0, false)) == "real");
	const Applied none = ReadApplied(folder);
	CHECK(!none.roles.Any());
	fs::remove_all(folder, error);

	CHECK(ScaleOfFile("bgmm_24.bmf", kLARGE, 7) == 2);
	CHECK(ScaleOfFile("ds_14.bmf", kTINY, 7) == 2);
	CHECK(ScaleOfFile("BGMM_16.BMF", kSMALL, 7) == 2);
	CHECK(ScaleOfFile("vrvfont_system_40.bmf", kSYSTEM, 7) == 8);
	CHECK(ScaleOfFile("bzone.bmf", kLARGE, 7) == 7);
	CHECK(ScaleOfFile("bgmm_25.bmf", kLARGE, 7) == 7); // off the role's grid
	CHECK(ScaleOfFile("bgmm_6.bmf", kLARGE, 7) == 7);  // under it
	CHECK(ScaleOfFile("bgmm_66.bmf", kLARGE, 7) == 7); // over it
	CHECK(ScaleOfFile("a_b.bmf", kLARGE, 7) == 7);
	CHECK(FileToLoad(kLARGE, 2, Edit(), "bgmm") == "bgmm_24.bmf");
	Edit picked; picked.family = "bz1";
	CHECK(FileToLoad(kLARGE, 2, picked, "bgmm") == "vrvfont_large_24.bmf");
}

static void AppliedTests()
{
	const fs::path folder = fs::temp_directory_path() / ("VRV-fonttool-" + std::to_string(GetCurrentProcessId()));
	fs::remove_all(folder);
	fs::create_directories(folder / kFOLDER);
	Applied a;
	a.roles.on[kTINY] = true; a.roles.safe = true; a.labels[kTINY] = "Segoe UI / ds";
	a.made.roles[kTINY].family = "bz1";
	std::map<std::string, size_t> sizes;
	for(const auto &name : RoleFiles(kTINY)) { const std::string bytes(10 + name.size(), 'x'); WriteFile(folder / kFOLDER / name, bytes); sizes[name] = bytes.size(); }
	for(const auto &name : SafeFiles()) { WriteFile(folder / kFOLDER / name, "safe"); sizes[name] = 4; }
	WriteFile(folder / kFOLDER / kMANIFEST, AppliedText(a, sizes));
	Applied read = ReadApplied(folder / kFOLDER);
	CHECK(read.roles.on[kTINY] && read.roles.safe && !read.roles.on[kLARGE] && read.labels[kTINY] == "Segoe UI / ds" && read.made.roles[kTINY].family == "bz1");
	CHECK(RoleFiles(kTINY).size() == 18 && RoleFiles(kTINY)[0] == "vrvfont_tiny_6.bmf" && RoleFiles(kTINY)[17] == "vrvfont_tiny_38.bm2");
	CHECK(FileName(kLARGE, 8, false) == "vrvfont_large_60.bmf");
	// Only what resolves gets a line.
	CHECK(Resolvable(read, [](const std::string &) { return true; }).on[kTINY]);
	const Roles part = Resolvable(read, [](const std::string &n) { return n != "vrvfont_tiny_22.bm2"; });
	CHECK(!part.on[kTINY] && !part.safe);
	CHECK(AppliedFiles(folder / kFOLDER, read.roles).size() == 20);
	// The interface files in the folder made again for those roles.
	WriteFile(folder / "bzgame_init.cfg", kINIT);
	CHECK(ReprojectFolder(folder, read.roles));
	CHECK(ReadFile(folder / "bzgame_init.cfg").find("vrvfont_tiny") != std::string::npos);
	CHECK(!ReprojectFolder(folder, read.roles));
	CHECK(ReprojectFolder(folder, Roles()) && ReadFile(folder / "bzgame_init.cfg") == kINIT);
	// A file of another size (a write cut short): the role drops out.
	WriteFile(folder / kFOLDER / "vrvfont_tiny_14.bmf", "short");
	read = ReadApplied(folder / kFOLDER);
	CHECK(!read.roles.on[kTINY] && !read.roles.safe && Plain(read.made.roles[kTINY]));
	WriteFile(folder / kFOLDER / kMANIFEST, "nonsense");
	CHECK(!ReadApplied(folder / kFOLDER).roles.Any());
	fs::remove_all(folder);
}

static void FaceTests()
{
	const bitmapfont::Face source = Synthetic(20);
	CHECK(bitmapfont::Valid(source));
	Edit e;
	e.family = "bz1"; e.size = 2; e.spacing = 1; e.stroke = 1; e.shadow = true;
	for(int k = 0; k < kSCALES; ++k)
		for(int r = 0; r < kROLES; ++r)
		{
			const int target = Target(e, r, k);
			CHECK(target == Grid(r, k) + static_cast<int>(std::lround(2 * ScaleOf(k))));
			bitmapfont::Face out;
			CHECK(bitmapfont::Transform(source, MakeEdit(e, k, source, 20, target), out));
			std::string bmf, bm2;
			CHECK(bitmapfont::Serialize(out, bmf, bm2));
			bitmapfont::Face back;
			CHECK(bitmapfont::Parse(bmf, bm2, back) && back.height == out.height);
		}
	CHECK(ScaleIndex(1.0f) == 0 && ScaleIndex(2.0f) == 2 && ScaleIndex(2.2f) == 2 && ScaleIndex(9.0f) == 8 && ScaleIndex(0.0f) == 0);
	// The Tiny advances in eighths of a unit, the widest over the scales.
	std::vector<bitmapfont::Face> faces;
	for(int k = 0; k < kSCALES; ++k) faces.push_back(Synthetic(Grid(kTINY, k)));
	const bitmapfont::Face *pointers[kSCALES];
	for(int k = 0; k < kSCALES; ++k) pointers[k] = &faces[k];
	std::array<unsigned char, 95> advances{};
	CHECK(Advances(pointers, advances));
	CHECK(advances['A' - 32] == static_cast<unsigned char>(std::ceil(((6 / 2) + ('A' % 3)) * 8.0)));
	const int stock = uitext::Width("Scrap 40/60");
	uitext::SetTinyAdvances(&advances);
	CHECK(uitext::Width("Scrap 40/60") != stock && uitext::Width("Scrap 40/60", true) == stock);
	CHECK(uitext::Fit(std::string(200, 'W'), 100).size() <= 127);
	uitext::SetTinyAdvances(nullptr);
	CHECK(uitext::Width("Scrap 40/60") == stock);
	// The preview draws the glyphs themselves.
	Canvas c; c.w = 200; c.h = 40; c.rgba.assign(200 * 40 * 4, 0);
	const unsigned char gold[3] = { 255, 214, 90 };
	DrawText(c, source, "Abc", 2, 2, gold);
	int lit = 0;
	for(size_t i = 0; i < c.rgba.size(); i += 4) if(c.rgba[i + 3]) { ++lit; CHECK(c.rgba[i] == 255 && c.rgba[i + 1] == 214); }
	CHECK(lit > 50);
	DrawText(c, source, "Abc", 500, 500, gold); // off the canvas: nothing
}

// Real families: every role at every scale from the list's own sources.
static void RealLibrary(const fs::path &list, const fs::path &stock)
{
	Library lib;
	CHECK(ParseLibrary(ReadFile(list), lib));
	CHECK(lib.families.size() > 50 && lib.families[0].id == "stock" && lib.families[1].id == "bz1");
	int made = 0, families = 0;
	for(size_t i = 2; i < lib.families.size() && families < 12; i += (lib.families.size() / 12) + 1, ++families)
	{
		const Family &family = lib.families[i];
		Edit e; e.family = family.id;
		for(int r = 0; r < kROLES; ++r)
			for(int k = 0; k < kSCALES; ++k)
			{
				int size = 0; Source source;
				CHECK(Pick(family, FaceOf(family, r, ""), Target(e, r, k), size, source) && source.kind == 'P');
				bitmapfont::Bundle bundle;
				CHECK(bitmapfont::Unpack(ReadFile(list.parent_path() / source.name), bundle));
				bitmapfont::Face out;
				CHECK(bitmapfont::Transform(bundle.face, MakeEdit(e, k, bundle.face, size, Target(e, r, k)), out));
				std::string bmf, bm2;
				CHECK(bitmapfont::Serialize(out, bmf, bm2));
				++made;
			}
	}
	// The stock rows name the game's own files.
	if(!stock.empty())
		for(const auto &face : lib.families[0].faces)
			for(const auto &size : face.second)
			{
				std::string relative = size.second.name.substr(10);
				bitmapfont::Face f;
				// An installed font without its .bm2 reads as zero offsets (as the host does).
				std::string metrics = ReadFile(stock / (relative.substr(0, relative.size() - 4) + ".bm2"));
				if(metrics.empty()) metrics.assign(bitmapfont::MetricsBytes, '\0');
				CHECK(bitmapfont::Parse(ReadFile(stock / relative), metrics, f));
			}
	std::printf("real library: %u families, %d role fonts made\n", static_cast<unsigned>(lib.families.size()), made);
}

int main(int argc, char **argv)
{
	std::string init = kINIT;
	fs::path list, stock;
	for(int i = 1; i + 1 < argc; i += 2)
	{
		const std::string key = argv[i];
		if(key == "--library") list = argv[i + 1];
		else if(key == "--init") init = ReadFile(argv[i + 1]);
		else if(key == "--stock") stock = argv[i + 1];
	}
	LibraryTests();
	SettingsTests();
	ProjectionTests(init);
	if(init != kINIT) ProjectionTests(kINIT);
	AppliedTests();
	InFlightTests();
	FaceTests();
	if(!list.empty()) RealLibrary(list, stock);
	std::printf("PASS: Font Tool core, %d checks\n", checks);
	return 0;
}
