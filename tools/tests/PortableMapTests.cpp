// Portable map exporter core tests (src/shared/PortableMap.h): the same
// fixtures and rules as tools/tests/test_vrv_portable.py, plus a CLI mode the
// parity harness uses against the Python oracle and real maps.
#include "PortableMap.h"
#include "PortableMapHost.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <set>

using namespace vrv::portable;
namespace fs = std::filesystem;

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; std::fprintf(stderr, "FAIL: %s\n", what); }
}
static std::string RecordBytes(unsigned kind, const std::string &payload)
{
	std::string out;
	out.push_back(static_cast<char>(kind));
	out.push_back(static_cast<char>(payload.size() & 255));
	out.push_back(static_cast<char>(payload.size() >> 8));
	out += payload;
	return out;
}
static std::string Int(std::uint32_t value) { return RecordBytes(4, std::string(1, static_cast<char>(value & 0xff)) + std::string(1, static_cast<char>((value >> 8) & 0xff)) + std::string(1, static_cast<char>((value >> 16) & 0xff)) + std::string(1, static_cast<char>((value >> 24) & 0xff))); }
static std::string Float(float value) { std::string b(4, 0); std::memcpy(&b[0], &value, 4); return RecordBytes(5, b); }
static std::string Text(const std::string &v)
{
	std::string b;
	b.push_back(static_cast<char>(2)); b.push_back(1); b.push_back(0); b.push_back(static_cast<char>(v.size()));
	b.push_back(2); b.push_back(static_cast<char>(v.size() & 0xff)); b.push_back(static_cast<char>(v.size() >> 8));
	b += v;
	return b;
}
static std::string Header(int version, bool binary = true)
{
	return "version [1] =\r\n" + std::to_string(version) + "\r\nsaveType [1] =\r\n0\r\nbinarySave [1] =\r\n" + (binary ? "true" : "false") + "\r\n";
}
static std::string OldBzn(const std::string &stem = "mymap", const std::string &dll = "Instant.dll", const std::vector<std::string> &tokens = {}, const std::string &terrainIn = std::string())
{
	const std::string terrain = terrainIn.empty() ? stem : terrainIn;
	std::string data = Header(1192) + Text(stem + ".bzn");
	std::string t = terrain; t.resize(100, '\0');
	data += RecordBytes(2, t);
	for(const std::string &tok : tokens) data += Text(tok);
	data += Text(dll);
	return data;
}
static std::string ModernBzn(const std::string &stem = "mymap", const std::string &dll = "Instant.dll", const std::string &craft = "testcraft", const std::string &terrainIn = std::string())
{
	const std::string terrain = terrainIn.empty() ? stem : terrainIn;
	std::string data = Header(1196) + Text(stem + ".bzn");
	data += Int(1) + Int(0);
	std::string t = terrain; t.resize(100, '\0');
	data += RecordBytes(2, t) + Int(1);
	std::string obj = Text(craft);
	obj += Int(17u | 0x800000u);
	obj += RecordBytes(2, std::string(1, '\x01'));
	obj += RecordBytes(1, std::string(1, '\x01'));
	obj += RecordBytes(8, std::string(4, 0));
	obj += RecordBytes(12, std::string(64, 'x'));
	obj += Int(0);
	for(const float v : { 22.0f, 100.0f, 1.0f }) obj += Float(v);
	obj += Text("testpilot");
	obj += Float(0.3f);
	for(const float v : { 1.0f, 200.0f, 0.005f, 0.0f, 1e30f, 80.0f, 0.0125f }) obj += Float(v);
	for(const int v : { 1, 2, 3 }) obj += RecordBytes(9, std::string(12, static_cast<char>(v)));
	obj += Text("Test craft");
	data += obj + RecordBytes(0, "opaque-tail");
	data += Text(dll);
	return data;
}

static void Write(const fs::path &base, const std::string &rel, const std::string &data)
{
	const fs::path path = base / PathOf(rel);
	fs::create_directories(path.parent_path());
	std::ofstream out(path, std::ios::binary | std::ios::trunc);
	out.write(data.data(), static_cast<std::streamsize>(data.size()));
}

struct Fixture
{
	fs::path root, stock, vrv, vsr, maps;
	std::vector<Root> roots;
	Fixture()
	{
		static unsigned serial = 0;
		root = fs::temp_directory_path() / ("vrv-portable-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count() % 1000000) + "-" + std::to_string(++serial));
		std::error_code ec;
		fs::remove_all(root, ec);
		stock = root / "stock"; vrv = root / "vrvroot"; vsr = root / "vsrroot"; maps = root / "maps";
		fs::create_directories(stock); fs::create_directories(vrv); fs::create_directories(vsr); fs::create_directories(maps);
		Root r;
		r.id = "vrv-mod"; r.classification = "VRV"; r.path = TextOf(vrv); r.source = "vrv:project"; r.mod_name = "VRV"; r.copy_allowed = true; r.rights = "PROJECT_OWNED";
		roots.push_back(r);
		r = Root();
		r.id = "vsr-123"; r.classification = "VSR"; r.path = TextOf(vsr); r.source = "vsr:123"; r.mod_id = "123"; r.mod_name = "Vet Strat Recycler Variant"; r.copy_allowed = false; r.rights = "UNRESOLVED_RIGHTS";
		roots.push_back(r);
		r = Root();
		r.id = "stock-0"; r.classification = "STOCK"; r.path = TextOf(stock); r.source = "stock"; r.mod_name = "BZCC 2.0.185"; r.copy_allowed = false; r.rights = "STOCK";
		roots.push_back(r);
	}
	~Fixture() { std::error_code ec; fs::remove_all(root, ec); }
	fs::path MakeMap(const std::string &name = "testmap", const std::string &bzn = std::string(), const std::string &inf = std::string(), bool hasInf = false,
		const std::string &trn = std::string(), bool hasTrn = false, const std::map<std::string, std::string> &assets = {})
	{
		const fs::path folder = maps / name;
		fs::create_directories(folder);
		Write(folder, name + ".bzn", bzn.empty() ? OldBzn(name) : bzn);
		if(hasInf) Write(folder, name + ".inf", inf);
		if(hasTrn) Write(folder, name + ".trn", trn);
		for(const auto &a : assets) Write(folder, a.first, a.second);
		return folder / (name + ".bzn");
	}
};

static std::string FileText(const fs::path &path) { return ReadFileOrEmpty(path); }

static void RunTests()
{
	// SHA-256 and JSON self-checks.
	Check(Sha256Hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855", "sha256 empty");
	Check(Sha256Hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", "sha256 abc");
	{
		Json j = Json::Object();
		j.Set("a", Json::String("x\"y"));
		j.Set("n", Json::Number(42));
		Json arr = Json::Array(); arr.Push(Json::Bool(true)); arr.Push(Json::Null());
		j.Set("arr", arr);
		Json parsed;
		std::string err;
		Check(Json::Parse(j.Dump(), parsed, err) && parsed.Str("a") == "x\"y" && parsed.Num("n") == 42, "json round trip");
	}

	{
		Fixture f;
		Write(f.stock, "ground.dds", "STOCK-DDS");
		Write(f.stock, "base.odf", "geometryName = \"base.msh\"\ntextureName = \"ground.dds\"\n");
		Write(f.stock, "base.msh", "STOCK-MSH");
		const std::string inf = "[DESCRIPTION]\r\nmissionName = \"Test\"\r\nmapTga = \"intro.dds\"\r\n[NetVars]\r\nivar0 = 0\r\n";
		const std::string trn = "[Size]\r\nWidth = 1024.0\r\n[Texture]\r\nTileTexture1 = \"ground.tga\"\r\n";
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap", "Instant.dll", { "base" }), inf, true, trn, true);
		const fs::path out = f.root / "pkg";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_STOCK, "stock map is STOCK COMPATIBLE");
		Check(r.included_assets == 0, "stock map includes no assets");
		Check(FileText(out / "testmap.inf") == inf, "stock .inf kept byte for byte");
		Check(fs::is_regular_file(out / "testmap.bzn"), "bzn written");
		Check(!fs::exists(out / "assets"), "no assets folder for stock map");
		const VerifyOutcome v = VerifyPackage(out);
		Check(v.ok, "verify stock package");
	}
	{
		Fixture f;
		Write(f.stock, "ivtank.odf", "classLabel = \"tank\"\n");
		const std::string inf = "[DESCRIPTION]\r\nmissionName = \"VRV Map\"\r\nmapLoadTga = \"intro.dds\"\r\nCustomNativeField = 77\r\n"
			"[CustomSection]\r\nkeep = yes\r\nExtraOptions = \"VRV\"\r\n[VRV]\r\nsandbox = 1\r\nride = \"ivtank\"\r\n";
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap"), inf, true);
		const fs::path out = f.root / "pkg-meta";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_STOCK, "metadata map is stock compatible");
		const std::string clean = FileText(out / "testmap.inf");
		Check(clean.find("[VRV]") == std::string::npos, "sidecar removes [VRV] from .inf");
		Check(Lower(clean).find("extraoptions") == std::string::npos, "ExtraOptions removed from .inf");
		Check(clean.find("CustomNativeField = 77") != std::string::npos && clean.find("[CustomSection]\r\nkeep = yes") != std::string::npos, "unknown inf fields preserved");
		const std::string sidecar = FileText(out / "testmap.vrvmeta");
		Check(sidecar.find("sandbox") != std::string::npos && sidecar.find("ride = \"ivtank\"") != std::string::npos, "vrv metadata moved to vrvmeta sidecar");
		Json meta; std::string err;
		Check(Json::Parse(FileText(out / "metadata" / "vrv.json"), meta, err) && meta.Flag("sandbox") && meta.Str("ride") == "ivtank" && meta.Str("extra_options") == "VRV", "metadata/vrv.json holds fields");
		Json report; std::string err2;
		Check(Json::Parse(FileText(out / "compatibility-report.json"), report, err2), "report parses");
		const Json *stockChecks = report.Find("stock_checks");
		Check(stockChecks && stockChecks->Flag("inf_stock_clean"), "report marks inf stock clean");
		Check(VerifyPackage(out).ok, "verify metadata package");
	}
	{
		Fixture f;
		const std::map<std::string, std::string> assets = {
			{ "myunit.odf", "geometryName = \"mymodel.msh\"\ntextureName = \"mytex.dds\"\nfireSound = \"optional_missing.wav\"\n" },
			{ "mymodel.msh", "MY-MODEL" }, { "mytex.dds", "MY-TEX" } };
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap", "Instant.dll", { "myunit" }), "[DESCRIPTION]\r\nmissionName = \"Portable\"\r\n", true,
			"[Size]\r\nWidth = 1024.0\r\n", true, assets);
		const fs::path out = f.root / "pkg-local";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_INCLUDED, "map-local deps make it PORTABLE WITH INCLUDED ASSETS");
		Json manifest; std::string err;
		Check(Json::Parse(FileText(out / "manifest.json"), manifest, err), "local manifest parses");
		bool gotUnit = false, gotModel = false, gotTex = false;
		const Json *included = manifest.Find("included_assets");
		if(included && included->IsArray()) for(const Json &a : included->Items())
		{
			if(a.Str("name") == "myunit.odf" && a.Str("classification") == "MAP_LOCAL") gotUnit = true;
			if(a.Str("name") == "mymodel.msh") gotModel = true;
			if(a.Str("name") == "mytex.dds") gotTex = true;
		}
		Check(gotUnit && gotModel && gotTex, "transitive map-local files included");
		Check(fs::is_regular_file(out / "assets" / "map" / "myunit.odf"), "map-local asset keeps relative path");
		Check(VerifyPackage(out).ok, "verify local package");
	}
	{
		Fixture f;
		Write(f.stock, "base.odf", "stock version\n");
		const std::map<std::string, std::string> assets = { { "base.odf", "geometryName = \"local.msh\"\n" }, { "local.msh", "LOCAL-MSH" } };
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap", "Instant.dll", { "base" }), "[DESCRIPTION]\r\nmissionName = \"Conflict\"\r\n", true,
			std::string(), false, assets);
		const fs::path out = f.root / "pkg-conflict";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_INCLUDED, "conflict map status included");
		Check(r.conflicts >= 1, "conflict detected");
		Json manifest; std::string err;
		Check(Json::Parse(FileText(out / "manifest.json"), manifest, err), "conflict manifest parses");
		std::string newName;
		const Json *renamed = manifest.Find("renamed_assets");
		if(renamed && renamed->IsArray()) for(const Json &x : renamed->Items()) if(x.Str("from") == "base.odf") newName = x.Str("to");
		Check(newName.rfind("vrvpm_", 0) == 0, "conflicting odf namespaced");
		Check(!newName.empty() && fs::is_regular_file(out / "assets" / "map" / newName), "namespaced odf written");
		Check(FileText(out / "testmap.bzn").find(StripExt(newName)) != std::string::npos, "BZN references namespaced odf");
		Check(VerifyPackage(out).ok, "verify conflict package");
	}
	{
		Fixture f;
		Write(f.vsr, "vehicles/vsrunit.odf", "geometryName = \"vsrmesh.msh\"\n");
		Write(f.vsr, "vehicles/vsrmesh.msh", "VSR-MSH");
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap", "Instant.dll", { "vsrunit" }), "[DESCRIPTION]\r\nmissionName = \"VSR\"\r\n", true);
		const fs::path outDenied = f.root / "pkg-denied";
		const ExportOutcome denied = ExportMap(bzn, outDenied, f.roots);
		Check(denied.status == STATUS_MOD_DEP, "VSR dependency without permission is MOD DEPENDENCY REQUIRED");
		const fs::path outAllowed = f.root / "pkg-allowed";
		const ExportOutcome allowed = ExportMap(bzn, outAllowed, f.roots, std::string(), { "123" });
		Check(allowed.status == STATUS_INCLUDED, "explicit permission includes VSR deps");
		Json manifest; std::string err;
		Check(Json::Parse(FileText(outAllowed / "manifest.json"), manifest, err), "VSR manifest parses");
		bool unit = false, mesh = false;
		const Json *inc = manifest.Find("included_assets");
		if(inc && inc->IsArray()) for(const Json &a : inc->Items())
		{
			if(a.Str("name") == "vsrunit.odf" && a.Str("rights") == "EXPLICIT_PERMISSION") unit = true;
			if(a.Str("name") == "vsrmesh.msh") mesh = true;
		}
		Check(unit && mesh, "permitted VSR transitive closure included with permission");
		Check(FileText(outAllowed / "assets" / "vsr_123" / "vehicles" / "vsrunit.odf").size() > 0, "VSR asset keeps relative path");
		Check(VerifyPackage(outAllowed).ok, "verify VSR package");
	}
	{
		Fixture f;
		const std::map<std::string, std::string> assets = { { "broken.odf", "geometryName = \"missing_model.msh\"\n" } };
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap", "Instant.dll", { "broken" }), "[DESCRIPTION]\r\nmissionName = \"Broken\"\r\n", true,
			std::string(), false, assets);
		const fs::path out = f.root / "pkg-broken";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_UNVERIFIED, "missing required dependency is UNVERIFIED");
		Check(FileText(out / "compatibility-report.json").find("missing_model.msh") != std::string::npos, "report lists missing dependency");
		Check(VerifyPackage(out).ok, "verify missing-dependency package");
	}
	{
		Fixture f;
		Write(f.stock, "testcraft.odf", "classLabel = \"tank\"\n");
		const fs::path bzn = f.MakeMap("testmap", ModernBzn("testmap", "VrvPrepare.dll", "testcraft"), std::string(), false,
			"[Size]\r\nWidth = 1024.0\r\n[Texture]\r\nTileTexture1 = \"mta.tga\"\r\n", true);
		Write(f.stock, "mta.dds", "TEX");
		const fs::path out = f.root / "pkg-modern";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_STOCK, "modern BZN converted and VrvPrepare projected -> STOCK COMPATIBLE");
		Json manifest; std::string err;
		Check(Json::Parse(FileText(out / "manifest.json"), manifest, err), "modern manifest parses");
		const Json *conv = manifest.Find("bzn_conversion");
		const Json *proj = manifest.Find("mission_projection");
		Check(conv && conv->IsArray() && conv->Items().size() == 1 && conv->Items()[0].Str("to_schema") == "185", "bzn conversion recorded");
		Check(proj && proj->IsArray() && proj->Items().size() == 1 && proj->Items()[0].Str("to") == "Strategy02.dll", "mission DLL projection recorded");
		const std::string outBzn = FileText(out / "testmap.bzn");
		Check(outBzn.find("Strategy02.dll") != std::string::npos && outBzn.find("VrvPrepare.dll") == std::string::npos, "BZN names Strategy02.dll");
		Check(InspectAnyBzn(outBzn).schema == "185", "output BZN schema is 185");
		Check(FileText(out / "testmap.inf").find("[NetVars]") != std::string::npos, "generated inf has stock NetVars");
		Check(VerifyPackage(out).ok, "verify modern package");
	}
	{
		Fixture f;
		const std::string inf = "[DESCRIPTION]\r\nmissionName = \"Chill\"\r\n[VRV]\r\nsandbox = 1\r\nchill = 1\r\nhostile = 5 13 14\r\n";
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap"), inf, true);
		const fs::path out = f.root / "pkg-vrv";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_VRV, "VRV-only gameplay metadata requires VRV runtime");
		Json report; std::string err;
		Check(Json::Parse(FileText(out / "compatibility-report.json"), report, err), "vrv report parses");
		const Json *stockChecks = report.Find("stock_checks");
		const Json *features = stockChecks ? stockChecks->Find("vrv_only_features") : nullptr;
		Check(features && features->IsArray() && features->Items().size() == 2 && features->Items()[0].AsString() == "chill", "VRV-only features reported");
		Check(FileText(out / "testmap.inf").find("[VRV]") == std::string::npos && FileText(out / "testmap.vrvmeta").find("chill = 1") != std::string::npos, "features moved to sidecar");
		Check(VerifyPackage(out).ok, "verify VRV package");
	}
	{
		Fixture f;
		const fs::path bzn = f.MakeMap();
		const fs::path out = f.root / "pkg-exists";
		fs::create_directories(out);
		Write(out, "sentinel", "keep");
		bool threw = false;
		try { ExportMap(bzn, out, f.roots); } catch(const PortableError &) { threw = true; }
		Check(threw, "existing output refused");
		Check(FileText(out / "sentinel") == "keep", "existing output untouched");
		const fs::path inside = bzn.parent_path() / "pkg-inside";
		threw = false;
		try { ExportMap(bzn, inside, f.roots); } catch(const PortableError &) { threw = true; }
		Check(threw && !fs::exists(inside), "output inside source folder refused");
		const fs::path good = f.root / "pkg-good";
		ExportMap(bzn, good, f.roots);
		Check(VerifyPackage(good).ok, "good package verifies");
		{
			std::ofstream tamper(good / "testmap.bzn", std::ios::binary | std::ios::app);
			tamper << "tamper";
		}
		Check(!VerifyPackage(good).ok, "tampered file fails verify");
		Json report; std::string err;
		Json::Parse(FileText(good / "compatibility-report.json"), report, err);
		report.Set("status", Json::String("UNVERIFIED"));
		WriteFileBytes(good / "compatibility-report.json", report.Dump());
		Check(!VerifyPackage(good).ok, "changed report status fails verify");
	}
	{
		Fixture f;
		Write(f.stock, "ivtank.odf", "classLabel = \"tank\"\n");
		const std::string inf = "[DESCRIPTION]\r\nmissionName = \"Craft\"\r\n[VRV]\r\nride = \"ivtank\"\r\n";
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap", "Instant.dll", { "ivtank_vsr" }), inf, true);
		const fs::path out = f.root / "pkg-craft";
		const ExportOutcome r = ExportMap(bzn, out, f.roots);
		Check(r.status == STATUS_STOCK, "VSR craft maps to stock craft");
		const std::string outBzn = FileText(out / "testmap.bzn");
		Check(outBzn.find("ivtank") != std::string::npos && outBzn.find("ivtank_vsr") == std::string::npos, "BZN has stock craft");
		Check(FileText(out / "testmap.vrvmeta").find("ride = \"ivtank\"") != std::string::npos, "sidecar keeps ride hint");
		Check(VerifyPackage(out).ok, "verify craft package");
	}
	{
		Fixture f;
		const fs::path bzn = f.MakeMap("testmap", OldBzn("testmap"), "[DESCRIPTION]\r\nmissionName = \"NoLeak\"\r\n[VRV]\r\nsandbox = 1\r\n", true);
		const fs::path out = f.root / "pkg-leak";
		ExportMap(bzn, out, f.roots);
		for(const char *rel : { "manifest.json", "compatibility-report.json", "metadata/vrv.json" })
		{
			const std::string text = Lower(FileText(out / PathOf(rel)));
			Check(text.find(Lower(TextOf(f.root))) == std::string::npos, "no temp absolute path in package metadata");
		}
		Check(VerifyPackage(out).ok, "verify leak package");
	}
	// My maps shell status cfg (pure formatter): valid Cmd lines and sanitizing.
	{
		MenuExportResult r;
		r.ok = true; r.status = "STOCK COMPATIBLE"; r.summary = "8 files, 0 included, 0 conflicts"; r.output = "Portable Exports/vac1_1";
		const std::string cfg = ShellCfgForMenu(r);
		Check(cfg.find("Cmd(\"vrv.maps.portable.status 'Exported STOCK COMPATIBLE -> Portable Exports/vac1_1'\");\r\n") != std::string::npos, "My maps shell status line");
		Check(cfg.find("Cmd(\"vrv.maps.portable.dep1 'All dependencies found; 8 files, 0 included, 0 conflicts.'\");\r\n") != std::string::npos, "My maps dependency line when all found");
		MenuExportResult missing; missing.ok = true; missing.status = "UNVERIFIED"; missing.output = "Portable Exports/m";
		missing.missing = { "Missing: model.msh", "Needs mod: vsrunit.odf" }; missing.summary = "x";
		const std::string cfg2 = ShellCfgForMenu(missing);
		Check(cfg2.find("Missing: model.msh; Needs mod: vsrunit.odf") != std::string::npos, "My maps missing dependency lines listed");
		MenuExportResult bad; bad.ok = false; bad.summary = "quote ' and \" and \\ end";
		const std::string cfg3 = ShellCfgForMenu(bad);
		Check(cfg3.find("Export failed: quote ? and ? and ? end") != std::string::npos, "shell status sanitizes quotes and backslashes");
	}
	// The C++ converter's 185 round is idempotent on the modern fixture.
	{
		const std::string converted = vrv::maps::Convert(ModernBzn("m", "Instant.dll", "craft")).bytes;
		Check(InspectAnyBzn(converted).schema == "185", "converted modern fixture reads as 185");
		Check(vrv::maps::Convert(converted).changes.empty(), "conversion is idempotent");
	}
}

static int CliExport(int argc, char **argv)
{
	// PortableMapTests.exe export <bzn> <out> [--repo X] [--game X] [--workshop X] [--vrv X] [--allow ID]...
	if(argc < 5) { std::fprintf(stderr, "usage: export <bzn> <out> [--repo X] [--game X] [--workshop X] [--vrv X] [--allow ID]\n"); return 2; }
	RootPaths paths;
	std::set<std::string> allow;
	for(int i = 4; i < argc; ++i)
	{
		const std::string a = argv[i];
		if(a == "--repo" && i + 1 < argc) paths.repo_root = argv[++i];
		else if(a == "--game" && i + 1 < argc) paths.game_dir = argv[++i];
		else if(a == "--workshop" && i + 1 < argc) paths.workshop_dir = argv[++i];
		else if(a == "--vrv" && i + 1 < argc) paths.vrv_data_dir = argv[++i];
		else if(a == "--allow" && i + 1 < argc) allow.insert(argv[++i]);
	}
	try
	{
		const std::vector<Root> roots = DiscoverRoots(paths, allow);
		const ExportOutcome r = ExportMap(PathOf(argv[2]), PathOf(argv[3]), roots, std::string(), allow);
		std::printf("status=%s\nfiles=%d\nincluded_assets=%d\nconflicts=%d\noutput=%s\n", r.status.c_str(), r.files, r.included_assets, r.conflicts, r.output.c_str());
		for(const std::string &m : r.missing) std::printf("missing=%s\n", m.c_str());
		for(const std::string &m : r.missing_mods) std::printf("missing_mod=%s\n", m.c_str());
		return 0;
	}
	catch(const std::exception &error)
	{
		std::fprintf(stderr, "ERROR: %s\n", error.what());
		return 1;
	}
}

static int CliVerify(int argc, char **argv)
{
	if(argc < 3) return 2;
	try
	{
		const VerifyOutcome v = VerifyPackage(PathOf(argv[2]));
		std::printf("ok=%s status=%s files=%d total_size=%lld map=%s\n", v.ok ? "true" : "false", v.status.c_str(), v.files, v.total_size, v.map.c_str());
		for(const std::string &e : v.errors) std::printf("error=%s\n", e.c_str());
		return v.ok ? 0 : 1;
	}
	catch(const std::exception &error) { std::fprintf(stderr, "ERROR: %s\n", error.what()); return 1; }
}

int main(int argc, char **argv)
{
	if(argc > 1 && std::string(argv[1]) == "export") return CliExport(argc, argv);
	if(argc > 1 && std::string(argv[1]) == "verify") return CliVerify(argc, argv);
	RunTests();
	if(failures) { std::fprintf(stderr, "FAIL: %d of %d portable map checks.\n", failures, checks); return 1; }
	std::printf("PASS: %d portable map checks.\n", checks);
	return 0;
}
