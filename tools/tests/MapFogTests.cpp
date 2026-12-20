// Fog of war on the map radar (src/shared/EngineMapFog.h, T-1096): which
// bitmap pixel lies under a world point, what a unit's sight clears, how the
// map is darkened, and that without the game's image nothing is patched.
#include "EngineMapFog.h"
#include <cmath>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; std::printf("FAIL: %s\n", what); }
}
static bool Near(float a, float b) { return std::fabs(a - b) < 0.01f; }

// A 2048 m map on a 128 px panel at (100, 50): 16 m a pixel, the map's
// centre at the panel's centre, north (+z) up.
static vrv::mapfog::Frame Panel128()
{
	vrv::mapfog::Frame f;
	f.l = 100; f.t = 50; f.r = 227; f.b = 177;
	f.sx = 0.0625f; f.sy = 0.0625f; f.ox = 164.0f; f.oy = 114.0f;
	f.w = 128; f.h = 128;
	return f;
}
static size_t Count(const std::vector<std::uint8_t> &v)
{
	size_t n = 0;
	for(std::uint8_t b : v) n += b ? 1u : 0u;
	return n;
}

int main()
{
	using namespace vrv::mapfog;

	// Settings stay in their ranges.
	Settings wild;
	wild.unseen = 150; wild.seen = -5; wild.sight = 10;
	const Settings tame = Clamp(wild);
	Check(tame.unseen == 100 && tame.seen == 0 && tame.sight == 50, "fog percents stop at 0..100 and sight at 50 m");
	wild.sight = 5000;
	Check(Clamp(wild).sight == 2000, "sight stops at 2000 m");
	Settings defaults;
	Check(defaults.on && defaults.unseen == 75 && defaults.seen == 35 && defaults.sight == 250, "defaults: on, unseen 75 %, seen 35 %, sight 250 m");
	// T-1116: the user switch, the local team and the bzradar cheat rule.
	Check(!Enabled(false, 1, false, true) && Enabled(true, 1, false, true) && !Enabled(true, 0, false, true),
		"fog follows its switch and needs a local team");
	Check(!Enabled(true, 1, true, true) && Enabled(true, 1, true, false) && !Enabled(false, 1, true, false),
		"game.cheat bzradar clears the fog unless Cheat fog off is off");
	Check(Enabled(true, 1, false, false) && Enabled(true, 1, false, true),
		"the bzradar cheat does nothing while it is off");

	// World to bitmap pixel.
	const Frame f = Panel128();
	Check(Valid(f), "a laid-out panel is a valid frame");
	float u = 0, v = 0;
	WorldToPixel(f, 0.0f, 0.0f, u, v);
	Check(Near(u, 64.0f) && Near(v, 64.0f), "the map's centre is the bitmap's centre");
	WorldToPixel(f, 1024.0f, 1024.0f, u, v);
	Check(Near(u, 128.0f) && Near(v, 0.0f), "north-east is the bitmap's top right (row 0 is north)");
	WorldToPixel(f, -1024.0f, -1024.0f, u, v);
	Check(Near(u, 0.0f) && Near(v, 128.0f), "south-west is the bitmap's bottom left");
	Frame big = f; // the same map on a 256 px panel (another HUD scale)
	big.l = 0; big.t = 0; big.r = 255; big.b = 255; big.sx = big.sy = 0.125f; big.ox = 128.0f; big.oy = 128.0f;
	float u2 = 0, v2 = 0;
	WorldToPixel(f, 300.0f, -500.0f, u, v);
	WorldToPixel(big, 300.0f, -500.0f, u2, v2);
	Check(Near(u, u2) && Near(v, v2), "the pixel under a world point does not depend on the panel's size");
	Frame bad = f;
	bad.sx = 0.0f;
	Check(!Valid(bad), "a map not scaled yet is no frame");
	bad = f; bad.r = bad.l;
	Check(!Valid(bad), "an empty panel is no frame");
	bad = f; bad.w = kMAX_SIDE + 1;
	Check(!Valid(bad), "an absurd bitmap is no frame");
	bad = f; bad.ox = NAN;
	Check(!Valid(bad), "garbage scale is no frame");

	// A unit's sight: 160 m is 10 px at 16 m a pixel.
	Field field;
	field.Reset(128, 128);
	field.BeginLook();
	field.Reveal(f, 0.0f, 0.0f, 160.0f);
	Check(field.now[64 * 128 + 64] && field.seen[64 * 128 + 64], "a unit sees where it stands");
	Check(field.now[64 * 128 + 73] && !field.now[64 * 128 + 76], "it sees 10 px around it, not 12");
	Check(field.now[(64 - 9) * 128 + 64] && !field.now[(64 - 12) * 128 + 64], "the same to the north");
	const size_t disc = Count(field.now);
	Check(disc > 280 && disc < 350, "the cleared ground is a disc of about pi*10*10 pixels");
	field.BeginLook();
	Check(Count(field.now) == 0 && Count(field.seen) == disc, "a new look forgets what is in sight, not what was seen");
	field.Reveal(f, 1000.0f, 0.0f, 160.0f);
	Check(field.now[64 * 128 + 126] && Count(field.now) < disc, "at the map's edge only the pixels on the bitmap clear");
	field.BeginLook();
	field.Reveal(f, 9000.0f, 9000.0f, 160.0f);
	field.Reveal(f, NAN, 0.0f, 160.0f);
	field.Reveal(f, 0.0f, 0.0f, 0.0f);
	field.Reveal(bad, 0.0f, 0.0f, 160.0f);
	Check(Count(field.now) == 0, "off the map, garbage, no sight or no frame clears nothing");
	Field other;
	other.Reset(64, 64);
	other.Reveal(f, 0.0f, 0.0f, 160.0f);
	Check(Count(other.now) == 0, "a field of another size than the frame clears nothing");

	// T-1103: each eye clears as far as its radar reaches; no radar is Fog sight m.
	Settings sighted;
	sighted.sight = 250;
	Check(Near(Sight(Eye{ 0, 0, 450.0f }, sighted), 450.0f), "a scout's 450 m radar clears 450 m");
	Check(Near(Sight(Eye{ 0, 0, 0.0f }, sighted), 250.0f), "no radar clears Fog sight m");
	Check(Near(Sight(Eye{ 0, 0, -5.0f }, sighted), 250.0f) && Near(Sight(Eye{ 0, 0, NAN }, sighted), 250.0f), "a broken radar is no radar");
	Check(Near(Sight(Eye{ 0, 0, 10.0f }, sighted), 50.0f) && Near(Sight(Eye{ 0, 0, 9000.0f }, sighted), 2000.0f), "a radar's sight stops at 50..2000 m");
	sighted.sight = 7000;
	Check(Near(Sight(Eye{ 0, 0, 0.0f }, sighted), 2000.0f), "Fog sight m past 2000 clears 2000 m");
	Field reach;
	reach.Reset(128, 128);
	reach.BeginLook();
	reach.Reveal(f, -500.0f, 0.0f, Sight(Eye{ -500.0f, 0.0f, 160.0f }, Settings{}));
	const size_t near160 = Count(reach.now);
	reach.BeginLook();
	reach.Reveal(f, -500.0f, 0.0f, Sight(Eye{ -500.0f, 0.0f, 320.0f }, Settings{}));
	Check(Count(reach.now) > 3 * near160 && Count(reach.now) < 5 * near160, "twice the radar clears about four times the ground");

	// Radar range from the class and the ODF (ODF.md).
	struct Odf {
		std::vector<std::pair<std::string, std::string>> own, inherited;
		mutable std::vector<std::string> asked;
		std::string operator()(const char *block, bool fromParents) const
		{
			asked.push_back(std::string(block) + (fromParents ? "+" : ""));
			for(const auto &kv : own) if(kv.first == block) return kv.second;
			if(fromParents) for(const auto &kv : inherited) if(kv.first == block) return kv.second;
			return "";
		}
	};
	Odf tank; tank.own = { { "CraftClass", "300.0" } };
	Check(Near(RadarRange("CLASS_HOVER", true, false, tank), 300.0f), "a tank reaches its [CraftClass] rangeScan");
	Odf child; child.inherited = { { "CraftClass", "450.0" } };
	Check(Near(RadarRange("CLASS_HOVER", true, false, child), 450.0f), "rangeScan comes down the classLabel chain");
	Odf pilot;
	Check(Near(RadarRange("CLASS_PERSON", true, false, pilot), 200.0f), "a pilot without rangeScan has the craft default 200 m");
	Odf blind; blind.own = { { "CraftClass", "0.0" } };
	Check(RadarRange("CLASS_HOVER", true, false, blind) == 0.0f, "rangeScan 0 is no radar");
	Odf junk; junk.own = { { "CraftClass", "far" } };
	Check(Near(RadarRange("CLASS_HOVER", true, false, junk), 200.0f), "a rangeScan that is no number is unset");
	Odf morph; morph.own = { { "CraftClass", "200.0" }, { "MorphTankClass", "450.0" } };
	Check(Near(RadarRange("CLASS_MORPHTANK", true, false, morph), 200.0f), "an undeployed morph tank uses [CraftClass]");
	Check(Near(RadarRange("CLASS_MORPHTANK", true, true, morph), 450.0f), "a deployed morph tank uses [MorphTankClass]");
	Odf morphParent; morphParent.own = { { "CraftClass", "250.0" } }; morphParent.inherited = { { "MorphTankClass", "600.0" } };
	morphParent.asked.clear();
	Check(Near(RadarRange("CLASS_MORPHTANK", true, true, morphParent), 250.0f) && morphParent.asked.front() == "MorphTankClass",
		"[MorphTankClass] is read from the tank's own ODF only, not inherited");
	Check(Near(RadarRange("CLASS_HOVER", true, true, morph), 200.0f), "deployed means nothing to a tank that is no morph tank");
	Odf bunker; bunker.own = { { "CommBunkerClass", "400" } };
	Check(Near(RadarRange("CLASS_COMMBUNKER", false, false, bunker), 400.0f), "a comm bunker reaches its [CommBunkerClass] rangeScan");
	Check(Near(RadarRange("CLASS_COMMBUNKER", false, false, pilot), 300.0f), "a comm bunker without rangeScan reaches 300 m");
	Odf deadBunker; deadBunker.own = { { "CommBunkerClass", "0" } };
	Check(RadarRange("CLASS_COMMBUNKER", false, false, deadBunker) == 0.0f, "a comm bunker with rangeScan 0 has no radar");
	Odf tower; tower.own = { { "CommTowerClass", "300" } };
	Check(Near(RadarRange("CLASS_COMMTOWER", false, false, tower), 300.0f) && RadarRange("CLASS_COMMTOWER", false, false, pilot) == 0.0f,
		"a comm tower reaches its [CommTowerClass] rangeScan, none when unset");
	Odf sensor;
	Check(Near(RadarRange("CLASS_MOTIONSENSOR", false, false, sensor), 500.0f), "a motion sensor without rangeScan reaches 500 m");
	Odf comm; comm.own = { { "CraftClass", "200" }, { "CommVehicleHClass", "700" } };
	Check(Near(RadarRange("CLASS_COMMVEHICLE", true, false, comm), 700.0f), "a comm vehicle reaches the larger of its two rangeScans");
	Check(Near(RadarRange("CLASS_COMMVEHICLE", true, false, pilot), 300.0f), "a comm vehicle without rangeScan reaches 300 m");
	Odf factory; factory.own = { { "CraftClass", "300" } };
	Check(RadarRange("CLASS_FACTORY", false, false, factory) == 0.0f && RadarRange("CLASS_RECYCLER", false, false, pilot) == 0.0f,
		"other buildings have no radar");
	Check(RadarRange(nullptr, false, false, pilot) == 0.0f && Near(RadarRange(nullptr, true, false, pilot), 200.0f), "no class: a craft still has its default");
	Check(RadarRange("class_commbunker", false, false, bunker) == 400.0f, "the class name is matched without case");

	// T-1105: the frame from the map's bounds alone matches the panel's.
	Frame fromBounds;
	Check(BoundsFrame(-1024.0f, 1024.0f, -1024.0f, 1024.0f, 128, 128, fromBounds), "a 2048 m map gives a frame from its bounds");
	const float probes[][2] = { { 0, 0 }, { 300, -500 }, { -1000, 990 }, { 1024, -1024 } };
	bool same = true;
	for(const auto &pt : probes)
	{
		float a = 0, b = 0, c = 0, d = 0;
		WorldToPixel(f, pt[0], pt[1], a, b);
		WorldToPixel(fromBounds, pt[0], pt[1], c, d);
		same = same && Near(a, c) && Near(b, d);
	}
	Check(same, "the bounds put every world point on the pixel the panel does");
	Frame wide;
	Check(BoundsFrame(1000.0f, 5000.0f, 2000.0f, 4000.0f, 128, 128, wide), "a map wider than deep has a frame");
	WorldToPixel(wide, 3000.0f, 3000.0f, u, v);
	Check(Near(u, 64.0f) && Near(v, 64.0f), "its centre is the bitmap's centre");
	WorldToPixel(wide, 1000.0f, 3000.0f + 2000.0f, u, v);
	Check(Near(u, 0.0f) && Near(v, 0.0f), "the square box is the larger span: the west edge, 2000 m north of the centre, is the top left");
	WorldToPixel(wide, 3000.0f, 4000.0f, u, v);
	Check(Near(v, 32.0f), "the map's own north edge lies a quarter down the bitmap");
	Frame none = wide;
	Check(!BoundsFrame(0.0f, 0.0f, 0.0f, 0.0f, 128, 128, none) && Near(none.sx, wide.sx), "a map without bounds is no frame and leaves the frame alone");
	Check(!BoundsFrame(NAN, 10.0f, 0.0f, 10.0f, 128, 128, none) && !BoundsFrame(-10.0f, 10.0f, -10.0f, 10.0f, 0, 128, none), "garbage bounds or no bitmap is no frame");

	// T-1105: the explored map in a save.
	Field explored;
	explored.Reset(128, 128);
	explored.BeginLook();
	explored.Reveal(f, -300.0f, 200.0f, 400.0f);
	explored.Reveal(f, 700.0f, -600.0f, 250.0f);
	const size_t exploredCount = Count(explored.seen);
	const std::vector<std::int32_t> packed = PackSeen(explored, 3);
	Check(packed.size() == 3 + 128 * 128 / 32 && packed[0] == 3 && packed[1] == 128 && packed[2] == 128, "a 128 px map packs to 515 ints: team, size, a bit a pixel");
	int team = 0, pw = 0, ph = 0;
	std::vector<std::uint8_t> unpacked;
	Check(UnpackSeen(packed, team, pw, ph, unpacked) && team == 3 && pw == 128 && ph == 128 && unpacked == explored.seen, "it unpacks to the same pixels");
	Field emptyField;
	Check(PackSeen(emptyField, 3).empty(), "no field packs to nothing");
	std::vector<std::int32_t> cut = packed;
	cut.pop_back();
	Check(!UnpackSeen(cut, team, pw, ph, unpacked) && !UnpackSeen({ 3, 5000, 5000 }, team, pw, ph, unpacked) && !UnpackSeen({}, team, pw, ph, unpacked),
		"a cut, absurd or empty block does not unpack");
	Field loaded;
	loaded.Reset(128, 128);
	loaded.Reveal(f, 900.0f, 900.0f, 100.0f);
	const size_t before = Count(loaded.seen);
	unsigned pixels = 0;
	int savedTeam = 0;
	Check(MergeSaved(loaded, packed, 3, pixels, savedTeam) == 1 && pixels == exploredCount && savedTeam == 3, "the save's explored map joins the field of its team");
	Check(Count(loaded.seen) == exploredCount + before && Count(loaded.now) == before, "it adds to what is seen already and puts nothing in sight now");
	Field otherTeam;
	otherTeam.Reset(128, 128);
	Check(MergeSaved(otherTeam, packed, 4, pixels, savedTeam) == -1 && savedTeam == 3 && Count(otherTeam.seen) == 0, "another team's explored map is refused");
	Field otherSize;
	otherSize.Reset(64, 64);
	Check(MergeSaved(otherSize, packed, 3, pixels, savedTeam) == -1 && Count(otherSize.seen) == 0, "a field of another size is left alone");
	Check(MergeSaved(otherSize, cut, 3, pixels, savedTeam) == -1 && savedTeam == 0, "an unreadable block names no team");
	Fog saved;
	saved.Team(3);
	Check(saved.Snapshot().empty(), "a fog that saw nothing saves nothing");
	saved.Restore(packed);
	Check(saved.Snapshot() == packed, "a loaded map not shown yet is saved again as it came");
	unsigned took = 9;
	int tookTeam = 9;
	Check(saved.TakeRestore(took, tookTeam) == 0, "nothing restored before a repaint");

	// Darkening keeps alpha.
	Check(Shade(0xff808080u, 50) == 0xff404040u, "50 % halves each colour");
	Check(Shade(0x7f204060u, 0) == 0x7f204060u, "0 % keeps the pixel");
	Check(Shade(0x7f204060u, 100) == 0x7f000000u, "100 % is black with the alpha kept");
	Check(Shade(0xff646464u, 250) == 0xff000000u, "over 100 % is black");

	// Painting: in sight as built, seen before by seen %, never by unseen %.
	Field paint;
	paint.Reset(2, 2);
	paint.seen = { 1, 1, 0, 0 };
	paint.now = { 1, 0, 0, 0 };
	const std::vector<std::uint32_t> source(4, 0xffc8c8c8u);
	std::vector<std::uint32_t> out;
	Settings s;
	s.unseen = 75; s.seen = 50;
	Paint(source, paint, s, out);
	Check(out.size() == 4 && out[0] == 0xffc8c8c8u, "in sight: the map as built");
	Check(out[1] == 0xff646464u, "seen before: darkened by seen %");
	Check(out[2] == 0xff323232u && out[3] == 0xff323232u, "never seen: darkened by unseen %");
	s.on = false;
	Paint(source, paint, s, out);
	Check(out == source, "fog off: the map as built");
	s.on = true;
	Field tiny;
	tiny.Reset(1, 1);
	Paint(source, tiny, s, out);
	Check(out == source, "a field of another size paints the map as built");

	// Without the game's image the call is never taken and nothing is painted.
	Fog probe;
	Settings asked;
	asked.unseen = 150;
	Check(!probe.Configure(asked) && !probe.Installed(), "outside 2.0.185 the builder's call is not taken");
	Check(probe.Current().unseen == 100, "the settings are kept, in range, all the same");
	bool gathered = false;
	Check(!probe.Tick(1000, [&](std::vector<Eye> &) { gathered = true; }) && !gathered, "an uninstalled fog paints nothing and asks for no eyes");
	Check(probe.Remove() && !probe.Installed(), "removing an uninstalled fog is harmless");

	if(failures) { std::printf("FAIL: %d of %d map fog checks\n", failures, checks); return 1; }
	std::printf("PASS: %d map fog checks\n", checks);
	return 0;
}
