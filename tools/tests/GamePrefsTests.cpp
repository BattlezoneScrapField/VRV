// The settings pages of Ctrl+. without the game (T-494, GamePrefs.h): the
// lines and their buttons, a press's value, the HUD's colours (the game's
// groups read, a look's colours, VRV's block after the game's file), the
// profile's VRV-prefs.txt, LocalPrefs.ini's lines and the panel's file
// against the buttons the DLL finds.
// Usage: gameprefs.exe <2.0.185 bzgame_init.cfg>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <filesystem>
#include <iterator>
#include <regex>
#include <set>
#include <string>
#include <vector>
#include "GamePrefs.h"
#include "IFaceText.h"
#include "SettingsLayoutChecks.h"

namespace vrv { namespace gameprefs {
static bool operator==(const Rgba &a, const Rgba &b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; }
static bool operator==(const Colour &a, const Colour &b) { return a.kind == b.kind && a.state == b.state && a.c == b.c; }
} }
using namespace vrv::gameprefs;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }
static bool Near(Rgba a, int r, int g, int b) { return std::abs(a.r - r) <= 1 && std::abs(a.g - g) <= 1 && std::abs(a.b - b) <= 1; }
// Independent optical oracle, rather than comparing the palette to itself.
static double Luminance(Rgba c) {
	const auto channel=[](int n){const double s=n/255.;return s<=.04045?s/12.92:std::pow((s+.055)/1.055,2.4);};
	return .2126*channel(c.r)+.7152*channel(c.g)+.0722*channel(c.b);
}
static double Contrast(Rgba a,Rgba b) {const double x=Luminance(a),y=Luminance(b);return (std::max(x,y)+.05)/(std::min(x,y)+.05);}
static bool Overlap(const Box &a, const Box &b, int gap)
{
	return !(a.x + a.w + gap <= b.x || b.x + b.w + gap <= a.x || a.y + a.h + gap <= b.y || b.y + b.h + gap <= a.y);
}

int main(int argc, char **argv)
{
    for(int slot=0;slot<kPALETTE_SLOTS;++slot) {
        Look saved=PresetLook(5+slot,LookOf(Values()));saved.brightness=200;saved.saturation=110;
        saved.parts[slot]=false;const auto text=PaletteText(saved);Look restored{};
        const auto file=std::filesystem::path(argv[0]).parent_path()/PaletteFile(slot);
        {std::ofstream disk(file,std::ios::binary);disk<<text;Check(bool(disk),"palette slot is written to its own file");}
        Check(ReadPalette(text,restored)&&SameLook(saved,restored),"custom palette codec preserves extreme values");
        for(int p=0;p<kPARTS;++p)Check(saved.parts[p]==restored.parts[p],"slot retains every HUD-part switch");
        Check(PaletteFile(slot)==L"VRV-colour-slot"+std::to_wstring(slot+1)+L".txt","five separate stable palette files");
        const Look before=restored;
        Check(!ReadPalette("VRV-prefs 1\ncolour.mode 1\n",restored)&&SameLook(before,restored),"partial slot refuses without changing current palette");
        Check(!ReadPalette(text+"colour.brightness 999\n",restored),"out-of-range slot refuses");
        Values values;values["command.keepopen"]=1;PutPalette(values,saved);
        Check(values["command.keepopen"]==1&&SameLook(LookOf(values),saved),"loading only changes palette settings");
    }
    Check(PaletteFile(-1).empty()&&PaletteFile(5).empty(),"palette slot indices are bounded");
    for(int slot=0;slot<kPALETTE_SLOTS;++slot) {
        std::ifstream disk(std::filesystem::path(argv[0]).parent_path()/PaletteFile(slot),std::ios::binary);
        Look restored{};Look expected=PresetLook(5+slot,LookOf(Values()));expected.brightness=200;expected.saturation=110;expected.parts[slot]=false;
        Check(ReadPalette(std::string(std::istreambuf_iterator<char>(disk),{}),restored)&&SameLook(expected,restored),"all five disk slots restore independently after recreating reader state");
        for(int p=0;p<kPARTS;++p)Check(expected.parts[p]==restored.parts[p],"disk roundtrip retains all part selections");
    }
    const int keepMenu=LineOf("command.keepopen");
    Check(keepMenu>=0 && IsVrvLive(kLINES[keepMenu]) && kLINES[keepMenu].game==0,"command menu defaults to stock closing and is a local live preference");
    const int gotoMode=LineOf("command.gotomode");
    Check(gotoMode>=0 && IsVrvLive(kLINES[gotoMode]) && kLINES[gotoMode].page==4 && kLINES[gotoMode].game==2 &&
        kLINES[gotoMode].kind==kCHOICE && kLINES[gotoMode].set==SET_GOTO_MODE,
        "Go To mode lives on Page 4, defaults to Attack Move (2) and offers Forced/React/Attack");
    Values menuPrefs;menuPrefs["command.keepopen"]=1;menuPrefs["command.gotomode"]=1;
    Values menuRoundtrip;Parse(Text(menuPrefs),menuRoundtrip);
    Check(menuRoundtrip["command.keepopen"]==1 && menuRoundtrip["command.gotomode"]==1,"command preferences survive the player preference file");

	// The lines: a key once, a range holding the game's value, a set's
	// values for a choice, a row of their own in their column.
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		Check(*HelpOf(l)!=0,"every offered setting has semantic help");
		int descriptions=0;for(const auto &h:kSETTING_HELP)descriptions+=!strcmp(h.key,l.key);
		Check(descriptions==1,"each setting has exactly one explicit description");
		const auto help=HelpLines(std::string(l.label)+": "+HelpOf(l));
		Check(!help.empty() && help.size()<=2,"complete contextual help fits its reserved lines");
		std::string joined;for(const auto &part:help){if(!joined.empty())joined+=' ';joined+=part;CheckTinyText(part,820,12,Check);}
		Check(joined==std::string(l.label)+": "+HelpOf(l),"wrapping preserves every word of the explanation");
		{
			const int clicked=HelpLineAt(l.page,LineX(l)+4.f,LineY(l)+4.f);
			if(clicked!=i)std::fprintf(stderr,"click test: %s page %d column %d row %d -> line %d (%s)\n",
				l.key,l.page,l.column,l.row,clicked,clicked>=0?kLINES[clicked].key:"none");
			Check(clicked==i,"clicking a label selects exactly its row for help");
		}
		CheckTinyText(l.label,ValueX(l)-LineX(l),kLINE-2,Check);
		Check(ValueX(l)+ValueWidth(l)==LineX(l)+kLABEL_W+kVALUE_W,"a value's right edge stands where it always did, whatever its label");
		Check(ValueWidth(l)>=kVALUE_W,"a value's field is never smaller than the column");
		{
			const Set &shown=kSETS[l.set];
			for(int b=0;b<(l.kind==kNUMBER?1:shown.count);++b)
			{
				const std::string text=l.kind==kNUMBER?Shown(l,l.high):Shown(l,shown.values[b]);
				CheckTinyText(text,ValueWidth(l),kLINE-2,Check);
				if(static_cast<int>(text.size())*kWIDE_CHAR>ValueWidth(l))std::fprintf(stderr,"wide font: %s = %s\n",l.label,text.c_str());
				Check(static_cast<int>(text.size())*kWIDE_CHAR<=ValueWidth(l),"every value of a line fits its field in a wide font (T-693: tANDARD)");
			}
		}
		const Set &s = kSETS[l.set];
		Check(LineOf(l.key) == i && l.low < l.high && l.game >= l.low && l.game <= l.high, "a line's key is its own, its game's value inside its range");
		Check(l.page >= 1 && l.page < kPAGES && s.count >= 2 && s.count <= kBUTTONS_MAX, "a line is on a settings page with its buttons");
		Check((l.kind == kSWITCH) == (l.set == SET_SWITCH) && (l.kind == kNUMBER) == (l.set <= SET_DECIMAL || l.set == SET_DECAL_STEP || l.set == SET_RADAR_DENSITY), "a line's kind fits its buttons");
		if(l.kind != kNUMBER)
		{
			bool found = false;
			for(int b = 0; b < s.count; ++b) found = found || s.values[b] == l.game;
			Check(found, "a choice's game value is one of its buttons");
		}
		Check(l.target != kLIVE || !std::strncmp(l.key, "gameprefs.", 10) || IsVrvLive(l), "a live line is a gameprefs, wave, view or sat variable");
		for(int k = 0; k < i; ++k)
			Check(!(kLINES[k].page == l.page && kLINES[k].column == l.column && kLINES[k].row == l.row), "a line has its row");
	}
	Check(LineOf("Nothing") < 0 && kLINE_COUNT == 442 && LineOf("numbers.stack") >= 0 && LineOf("third.f1.bobble") >= 0 && LineOf("avionics.boxstyle") >= 0 && LineOf("rroute.map") >= 0 && LineOf("goto3d.ring") >= 0 && LineOf("pulse.on") >= 0,
		"release settings inventory includes Form, Paths, Routes and 3DMark pages and existing combat and cockpit controls");
	for(const char* key : {"formation.shape","formation.spacing","formation.columns","formation.slope",
		"formation.search","formation.footprint","formation.facing","formation.places","formation.marker",
		"formation.mshape","formation.mcolor","formation.malpha","formation.paths","formation.targets",
		"pulse.on","pulse.color","pulse.size","pulse.alpha","pulse.ms"}) {
		const int line = LineOf(key);
		Check(line >= 0 && IsVrvLive(kLINES[line]) && kLINES[line].page == 17,
			"formation and click-pulse settings belong to the live Form page");
	}
	for(const char* key : {"path.show","path.color","path.sat","path.alpha","path.width","path.style","path.rate",
		"path.end","path.endsize","path.endcolor","path.endalpha","path.targetend","path.tgendcol","path.move","path.attack","path.queued",
		"path.ringidle","path.combat","path.turrets","path.service","path.scav","path.builders","path.buildpaths",
		"path.pool","path.rings","path.attackring","path.followring","path.buildring","path.poolring",
		"path.scavring","path.ringstyle","path.ringw","path.ringanim","path.ringcolor","path.atkcol","path.ringalpha","path.ringsize","path.allies","path.idlealpha"}) {
		const int line = LineOf(key);
		Check(line >= 0 && IsVrvLive(kLINES[line]) && kLINES[line].page == 18,
			"path settings belong to their own live Paths page");
	}
	{
		// Mirrored master toggles stay bidirectionally synchronized across Sat / Form / Paths.
		Values linked;
		linked["formation.targets"] = 0.0f;
		SyncLinked(linked, "formation.targets");
		Check(ValueOf(linked, LineOf("path.rings")) == 0.0f, "turning Form > Target rings Off sets Paths > All rings Off");
		linked["path.rings"] = 1.0f;
		SyncLinked(linked, "path.rings");
		Check(ValueOf(linked, LineOf("formation.targets")) == 1.0f, "turning Paths > All rings Picked sets Form > Target rings On");
		linked["formation.paths"] = 0.0f;
		SyncLinked(linked, "formation.paths");
		Check(ValueOf(linked, LineOf("path.show")) == 0.0f, "turning Form > Direct paths Off sets Paths > Show paths Off");
		linked["sat.qpath"] = 0.0f;
		SyncLinked(linked, "sat.qpath");
		Check(ValueOf(linked, LineOf("path.queued")) == 0.0f, "turning Sat > Queue paths Off sets Paths > Queued paths Off");
		linked.erase("path.queued");
		SyncLinked(linked, "path.queued");
		Check(ValueOf(linked, LineOf("sat.qpath")) == 1.0f, "restoring Paths > Queued paths On restores Sat > Queue paths On");
		linked["formation.places"] = 1.0f;
		linked["path.end"] = 0.0f;
		SyncLinked(linked, "path.end");
		Check(ValueOf(linked, LineOf("formation.places")) == 0.0f, "turning Paths > Line end Off clears Form > Formation marks so formation slots obey Line end Off");
	}
	for(const char* key : {"rroute.show","rroute.map","rroute.cockpit","rroute.style","rroute.color","rroute.alpha",
		"rroute.width","rroute.dash","rroute.gap","rroute.cdash","rroute.cgap","rroute.clift",
		"rroute.fog","rroute.fogunseen","rroute.fogseen","rroute.fogsight","rroute.fogcheat",
		"rroute.mark","rroute.mshape","rroute.mcolor","rroute.malpha","rroute.msize","rroute.mwidth","rroute.cmsize",
		"rroute.move","rroute.attack","rroute.build","rroute.pool","rroute.calpha","rroute.cmcolor","rroute.idlea"}) {
		const int line = LineOf(key);
		Check(line >= 0 && IsVrvLive(kLINES[line]) && kLINES[line].page == 19,
			"radar route settings belong to their own live Routes page");
	}
	for(const char* key : {"rroute.goto3d","goto3d.scope","rroute.goto3dsize","goto3d.alpha","goto3d.idlea",
		"goto3d.color","goto3d.dscale","goto3d.anim","goto3d.animspd","goto3d.ring","goto3d.ringr","goto3d.ringw",
		"goto3d.ringcol","goto3d.glow","goto3d.glowa","goto3d.glowcol","goto3d.lift","goto3d.beam","goto3d.beamcol",
		"goto3d.beamh","goto3d.beama","goto3d.cross","goto3d.crosscol","goto3d.crosssz",
		"goto3d.arrow","goto3d.arrowcol","goto3d.arrowsz","goto3d.arrowy","goto3d.icon","goto3d.iconsz",
		"goto3d.icony","goto3d.icona","goto3d.icontint","goto3d.label","goto3d.labelcol","goto3d.labelsz",
		"goto3d.labely","goto3d.labelbg"}) {
		const int line = LineOf(key);
		Check(line >= 0 && IsVrvLive(kLINES[line]) && kLINES[line].page == 20,
			"3D Go To marker settings belong to their own live 3DMark page");
	}
	for(const char* key : {"ragdoll.pilot","ragdoll.walker","ragdoll.pilotkick","ragdoll.walkerkick"})
		Check(LineOf(key)<0,"experimental ragdoll settings stay out of the release menu");
	{
		// The Races page: a palette for each race, the HUD page editing the
		// picked one, and the race played last giving a mission its palette.
		Check(kPAGES == 21 && LineOf("race.hud") >= 0 && LineOf("race.edit") >= 0 && kLINES[LineOf("race.edit")].set == SET_RACE &&
			kLINES[LineOf("race.hud")].page == 12 && LineOf("race.3.on") >= 0, "the Races page offers a palette for each of the four races");
		Values v;
		Check(RaceEdited(v) == -1 && PlayRace(v) == -1 && SameLook(LookOf(v), LookOf(Values())), "the Races page is off: the player's own palette is edited and played");
		v["race.hud"] = 1; v["race.edit"] = 1; v["race.1.on"] = 1;
		Check(RaceEdited(v) == 1, "the Races page edits the picked race's palette");
		const Look scion = PresetLook(5, LookOf(v, -1));
		PutLook(v, scion);
		Check(SameLook(LookOf(v), scion), "a preset goes into the picked race's palette");
		Check(SameLook(LookOf(v, -1), LookOf(Values(), -1)), "the player's own palette stays as it was");
		Check(PlayRace(v) == -1, "no mission played yet: no race palette reaches the HUD");
		v["race.last"] = 1;
		Check(PlayRace(v) == 1 && SameLook(PlayLook(v), scion), "the race played last gives the next mission's HUD its palette");
		v["race.1.on"] = 0;
		Check(PlayRace(v) == -1 && SameLook(PlayLook(v), LookOf(v, -1)), "a race switched off keeps the player's own palette");
		v["race.1.on"] = 1;
		Values roundtrip;
		Check(Parse(Text(v), roundtrip) && SameLook(PlayLook(roundtrip), scion) && roundtrip["race.last"] == 1, "race palettes and the last race survive VRV-prefs.txt");
		Check(ValueKey(v, "race.ret.hue") == "race.1.ret.hue" && ValueKey(v, "race.1.on") == "race.1.on", "the reticle rows follow the picked race; the race switches do not");
		PutLookAt(roundtrip, PresetLook(0, LookOf(roundtrip, -1)), 2);
		Check(SameLook(LookOf(roundtrip, 2), PresetLook(0, LookOf(roundtrip, -1))) && SameLook(PlayLook(roundtrip), scion), "one race's palette changes alone");
		// T-998: per-race HUD parts, radar rim/colours/grid, crosshair, cursor, extras and fonts persist independently.
		Values full;
		full["race.hud"] = 1; full["race.edit"] = 1; full["race.last"] = 1; full["race.1.on"] = 1;
		Check(ValueKey(full, "colour.gauges") == "race.1.gauges", "HUD part switches route into the picked race when Race HUD is on");
		Check(ValueKey(full, "radar.lines.hue") == "race.1.radar.lines.hue" && ValueKey(full, "radar.sprite.style") == "race.1.radar.sprite.style" &&
			ValueKey(full, "radar.grid.density") == "race.1.radar.grid.density", "radar colours, rim and grid route into the picked race when Race HUD is on");
		Check(ValueKey(full, "race.xh.pack") == "race.1.xh.pack" && ValueKey(full, "race.cur.mode") == "race.1.cur.mode" &&
			ValueKey(full, "race.ex.bzui") == "race.1.ex.bzui" && ValueKey(full, "race.font.on") == "race.1.font.on", "Races page rows route into the picked race");
		Look partLook = scion; partLook.parts[2] = false; partLook.parts[4] = false;
		PutLookAt(full, partLook, 1);
		PutLookPartsAt(full, partLook, 1);
		full["radar.lines.style"] = 1; full["radar.lines.mode"] = 2; full["radar.lines.hue"] = 120;
		full["radar.sprite.style"] = 2; full["radar.sprite.mode"] = 2; full["radar.sprite.hue"] = 240;
		full["radar.grid.density"] = 200;
		CopyGlobalRadarToRace(full, 1);
		full["race.1.radar.lines.hue"] = 45; full["race.1.radar.sprite.style"] = 4; full["race.1.radar.grid.density"] = 400;
		full["race.1.xh.pack"] = 3; full["race.1.xh.size"] = 6;
		full["race.1.ret.on"] = 1; full["race.1.ret.mode"] = 3; full["race.1.ret.hue"] = 180;
		full["race.1.cur.on"] = 1; full["race.1.cur.mode"] = 2; full["race.1.cur.hue"] = 300; full["race.1.cur.size"] = 5;
		full["race.1.ex.bzui"] = 1; full["race.1.ex.icons"] = 3; full["race.1.ex.gauge"] = 1; full["race.1.ex.cursor"] = 0; full["race.1.ex.blackout"] = 1;
		full["race.1.font.on"] = 1;
		Values fullBack;
		Check(Parse(Text(full), fullBack) && fullBack == full, "all per-race HUD parts, radar, crosshair, cursor, extras and font keys survive VRV-prefs.txt");
		const Look loadedScion = LookOf(fullBack, 1), loadedGlobal = LookOf(fullBack, -1);
		Check(!loadedScion.parts[2] && !loadedScion.parts[4] && loadedScion.parts[0] && loadedGlobal.parts[2] && loadedGlobal.parts[4], "per-race HUD part overrides stay isolated from global");
		Check(PlayRadarRace(fullBack) == 1 && RaceHasRadar(fullBack, 1) && !RaceHasRadar(fullBack, 0), "PlayRadarRace activates only for races with radar profiles");
		Check(RadarTint(fullBack, false, 1).hue == 45 && RadarTint(fullBack, false, -1).hue == 120 &&
			RadarStyle(fullBack, true, 1) == 4 && RadarStyle(fullBack, true, -1) == 2 &&
			RadarValue(fullBack, 1, "radar.grid.density") == 400 && RadarValue(fullBack, -1, "radar.grid.density") == 200,
			"per-race radar lines, sprite rim and grid density stay isolated from global");
		const auto xh = RaceCrosshair(fullBack, 1);
		Check(xh.active && xh.pack == 3 && xh.size == 6 && xh.retOn && xh.retTint.mode == vrv::crosshair::kTINT_THEME &&
			xh.curOn && xh.curTint.mode == vrv::crosshair::kTINT_COLORIZE && xh.curTint.hue == 300 && xh.curSize == 5,
			"RaceCrosshair reads per-race pack, sizes and reticle/cursor tints");
		const auto ex = RaceExtras(fullBack, 1);
		Check(ex.active && ex.bzui == 1 && ex.icons == 3 && ex.gauge == 1 && ex.cursor == 0 && ex.blackout == 1 && RaceFontsOn(fullBack, 1) && !RaceFontsOn(fullBack, 0),
			"RaceExtras and RaceFontsOn read per-race overrides independently");
		int effEx[vrv::extras::kSWITCH_COUNT] = {};
		effEx[vrv::extras::SwitchOf("cursor")] = 1; effEx[vrv::extras::SwitchOf("lesssound")] = 1;
		vrv::extras::ApplyRaceOverrides(effEx, ex);
		Check(effEx[vrv::extras::SwitchOf("bzui")] == 1 && effEx[vrv::extras::SwitchOf("icons")] == 3 &&
			effEx[vrv::extras::SwitchOf("gauge")] == 1 && effEx[vrv::extras::SwitchOf("cursor")] == 0 &&
			effEx[vrv::extras::SwitchOf("blackout")] == 1 && effEx[vrv::extras::SwitchOf("lesssound")] == 1,
			"ApplyRaceOverrides overrides only visual Extras and preserves audio/gameplay Extras");
		Values badRace;
		Check(Parse(std::string(kFILE_HEAD) + "\nrace.1.radar.lines.hue 999\nrace.1.xh.size 99\nrace.1.ex.bzui 9\nrace.9.on 1\nrace.1.cur.mode 7\n", badRace) && badRace.empty(),
			"out-of-range and unknown per-race keys are rejected by VRV-prefs.txt parser");
	}
	{
		// T-842: the Bulletholes page picks a weapon category and a decal kind;
		// ten lines edit that profile; the main menu leaves them out.
		namespace d = vrv::decals;
		int editors = 0;
		for(const auto &line : kLINES) if(IsDecalEdit(line)) {
			++editors;
			Check(line.page == 10 && line.target == kLIVE && IsCombatVisual(line) && IsVrvLive(line) && !InMenu(line),
				"a decal editor line is live on the Bulletholes page and only there, not in the main menu");
			Check(LineY(line) + kBUTTON_H < vrv::hudtune::kHELP_Y, "a decal editor line ends above the help lines");
			const int field = d::EditField(line.key);
			if(field >= 0) Check(line.low == d::Low[field] && line.high == d::High[field], "an editor field's range is its profile field's");
		}
		Check(editors == 10 && d::EditField(d::kEDIT_SOURCE) < 0 && d::EditField(d::kEDIT_KIND) < 0, "two pickers and eight profile fields");
		const Line &weapon = kLINES[LineOf(d::kEDIT_SOURCE)], &kind = kLINES[LineOf(d::kEDIT_KIND)], &blend = kLINES[LineOf("decal.edit.blend")];
		Check(Shown(weapon, 0) == "Guns" && Shown(weapon, 8) == "Other" && Shown(kind, 2) == "Scorch" && Shown(kind, 4) == "Pilot blood" &&
			Shown(blend, -1) == "Base" && Shown(blend, 4) == "Overlay", "pickers and the blend show names");
		Check(Pressed(weapon, 8, 1) == 0 && Pressed(weapon, 0, 0) == 8 && Pressed(kind, 4, 1) == 0 && Pressed(blend, -1, 0) == 4,
			"pickers go round");
		for(int i = 0; i < kLINE_COUNT; ++i) for(int k = 0; k < i; ++k) if(kLINES[k].page == 10 && kLINES[i].page == 10 && kLINES[k].column == kLINES[i].column)
			Check(kLINES[k].row != kLINES[i].row, "the Bulletholes page keeps one line a row");
		// A weapon's own value is kept in VRV-prefs.txt; nonsense is not.
		Values v;
		v[d::Key(vrv::hitmarker::Gun, d::Scorch, d::On)] = 1;
		v[d::Key(vrv::hitmarker::Cannon, d::Hole, d::Size)] = 250;
		Values back;
		Check(Parse(Text(v), back) && back.size() == 2 && back[d::Key(vrv::hitmarker::Gun, d::Scorch, d::On)] == 1 &&
			back[d::Key(vrv::hitmarker::Cannon, d::Hole, d::Size)] == 250, "per-weapon decal settings survive the file");
		Check(Parse(std::string(kFILE_HEAD) + "\ndecal.gun.hole.size 9000\ndecal.gun.blood.on 0\ndecal.tank.hole.on 1\n", back) && back.empty(),
			"out-of-range, blood outside Other and unknown categories are dropped");
		// Picking and editing: the picked profile takes the value, a default is not kept.
		Values e;
		e[d::kEDIT_SOURCE] = vrv::hitmarker::Gun; e[d::kEDIT_KIND] = d::Scorch;
		d::Edited(e, nullptr);
		Check(e["decal.edit.on"] == 0 && e["decal.edit.size"] == 100, "Guns' scorch shows off by default (owner, 12.11.2026)");
		e["decal.edit.on"] = 1; d::Edited(e, "decal.edit.on");
		Check(e.count(d::Key(vrv::hitmarker::Gun, d::Scorch, d::On)) && e["decal.edit.on"] == 1, "turning Guns' scorch on is kept");
		e["decal.edit.on"] = 0; d::Edited(e, "decal.edit.on");
		Check(!e.count(d::Key(vrv::hitmarker::Gun, d::Scorch, d::On)), "back to the default is not kept");
		e[d::kEDIT_KIND] = d::Hole; e["holes.size"] = 300; d::Edited(e, nullptr);
		Check(e["decal.edit.size"] == 300 && e["decal.edit.on"] == 1, "a profile never set follows the shared lines");
		e["decal.edit.size"] = 120; d::Edited(e, "decal.edit.size");
		e[d::kEDIT_SOURCE] = vrv::hitmarker::Rocket; d::Edited(e, nullptr);
		Check(e["decal.edit.size"] == 300, "another category keeps its own");
		e[d::kEDIT_SOURCE] = vrv::hitmarker::Gun; d::Reset(e, d::Size);
		Check(e["decal.edit.size"] == 300 && !e.count(d::Key(vrv::hitmarker::Gun, d::Hole, d::Size)), "a field's Reset follows the shared line again");
		e[d::Key(vrv::hitmarker::Mortar, d::Crack, d::Alpha)] = 10; d::Reset(e, -1);
		for(const auto &key : e) { int s = 0, k = 0, f = 0; Check(!d::Decode(key.first, s, k, f), "the page's Reset clears every weapon's own decals"); }
	}
    Check(kLINES[LineOf("numbers.on")].game==0,"independent number page defaults off");
    Check(kLINES[LineOf("holes.life")].game==600 && kLINES[LineOf("holes.fade")].game==600 &&
        kLINES[LineOf("holes.limit")].game==262144 && kLINES[LineOf("holes.limit")].high==1048576,"ten-minute holes have large storage and a separate draw budget");
    Check(LineOf("holes.adapt")>=0 && kLINES[LineOf("holes.adapt")].game==100 && kLINES[LineOf("holes.adapt")].low==0 &&
        kLINES[LineOf("holes.adapt")].high==100 && kLINES[LineOf("holes.adapt")].page==10,"holes take the surface colour by default, 0..100 % on the Bulletholes page (T-827)");
    Check(LineOf("holes.metal")>=0 && kLINES[LineOf("holes.metal")].kind==kSWITCH && kLINES[LineOf("holes.metal")].game==1 &&
        kLINES[LineOf("holes.metalblend")].kind==kCHOICE && kLINES[LineOf("holes.metalblend")].game==0 && kLINES[LineOf("holes.metalblend")].high==4 &&
        kLINES[LineOf("holes.metalblend")].page==10,"metal holes default on, five blends to compare on the Bulletholes page (T-833)");
    Check(LineOf("holes.scorch")>=0 && kLINES[LineOf("holes.scorch")].kind==kSWITCH && kLINES[LineOf("holes.scorch")].game==1 &&
        kLINES[LineOf("holes.blood")].kind==kSWITCH && kLINES[LineOf("holes.blood")].game==1 &&
        kLINES[LineOf("holes.scorchsize")].game==100 && kLINES[LineOf("holes.scorchsize")].low==25 && kLINES[LineOf("holes.scorchsize")].high==400 &&
        kLINES[LineOf("holes.scorch")].page==10 && kLINES[LineOf("holes.scorchsize")].page==10 && kLINES[LineOf("holes.blood")].page==14,
        "scorch marks default on on Bulletholes and pilot death blood lives on the Pilots page (14)");
    Check(LineOf("holes.blooddrops")>=0 && kLINES[LineOf("holes.blooddrops")].kind==kSWITCH && kLINES[LineOf("holes.blooddrops")].game==1 &&
        LineOf("holes.bloodstack")>=0 && kLINES[LineOf("holes.bloodstack")].kind==kSWITCH && kLINES[LineOf("holes.bloodstack")].game==0 &&
        LineOf("holes.bloodteam")>=0 && kLINES[LineOf("holes.bloodteam")].kind==kCHOICE && kLINES[LineOf("holes.bloodteam")].game==2 &&
        kLINES[LineOf("holes.bloodteam")].low==0 && kLINES[LineOf("holes.bloodteam")].high==2 &&
        LineOf("holes.bloodalpha")>=0 && kLINES[LineOf("holes.bloodalpha")].kind==kNUMBER && kLINES[LineOf("holes.bloodalpha")].game==80 &&
        kLINES[LineOf("holes.bloodalpha")].low==0 && kLINES[LineOf("holes.bloodalpha")].high==100 &&
        LineOf("holes.bloodminalpha")>=0 && kLINES[LineOf("holes.bloodminalpha")].kind==kNUMBER && kLINES[LineOf("holes.bloodminalpha")].game==8 &&
        kLINES[LineOf("holes.bloodminalpha")].low==0 && kLINES[LineOf("holes.bloodminalpha")].high==100 &&
        LineOf("holes.bloodbright")>=0 && kLINES[LineOf("holes.bloodbright")].kind==kNUMBER && kLINES[LineOf("holes.bloodbright")].game==100 &&
        kLINES[LineOf("holes.bloodbright")].low==10 && kLINES[LineOf("holes.bloodbright")].high==200 &&
        LineOf("holes.bloodsize")>=0 && kLINES[LineOf("holes.bloodsize")].kind==kNUMBER && kLINES[LineOf("holes.bloodsize")].game==100 &&
        LineOf("holes.bloodminsize")>=0 && kLINES[LineOf("holes.bloodminsize")].kind==kNUMBER && kLINES[LineOf("holes.bloodminsize")].game==35 &&
        kLINES[LineOf("holes.bloodminsize")].low==10 && kLINES[LineOf("holes.bloodminsize")].high==100 &&
        LineOf("holes.bloodref")>=0 && kLINES[LineOf("holes.bloodref")].kind==kNUMBER && kLINES[LineOf("holes.bloodref")].game==200 &&
        kLINES[LineOf("holes.bloodref")].low==10 && kLINES[LineOf("holes.bloodref")].high==2000 &&
        LineOf("holes.bloodcd")>=0 && kLINES[LineOf("holes.bloodcd")].kind==kNUMBER && kLINES[LineOf("holes.bloodcd")].game==5 &&
        kLINES[LineOf("holes.bloodcd")].low==0 && kLINES[LineOf("holes.bloodcd")].high==120 &&
        LineOf("holes.blooddir")>=0 && kLINES[LineOf("holes.blooddir")].kind==kCHOICE && kLINES[LineOf("holes.blooddir")].game==0 &&
        kLINES[LineOf("holes.blooddir")].low==0 && kLINES[LineOf("holes.blooddir")].high==3 &&
        LineOf("holes.bloodlife")>=0 && kLINES[LineOf("holes.bloodlife")].kind==kNUMBER && kLINES[LineOf("holes.bloodlife")].game==600 &&
        kLINES[LineOf("holes.bloodlife")].low==1 && kLINES[LineOf("holes.bloodlife")].high==3600 &&
        LineOf("holes.bloodfade")>=0 && kLINES[LineOf("holes.bloodfade")].kind==kNUMBER && kLINES[LineOf("holes.bloodfade")].game==600 &&
        kLINES[LineOf("holes.bloodfade")].low==0 && kLINES[LineOf("holes.bloodfade")].high==3600 &&
        LineOf("holes.bloodrange")>=0 && kLINES[LineOf("holes.bloodrange")].kind==kNUMBER && kLINES[LineOf("holes.bloodrange")].game==600 &&
        kLINES[LineOf("holes.bloodrange")].low==25 && kLINES[LineOf("holes.bloodrange")].high==2000 &&
        LineOf("holes.bloodr")>=0 && kLINES[LineOf("holes.bloodr")].kind==kNUMBER && kLINES[LineOf("holes.bloodr")].game==80 &&
        LineOf("holes.bloodg")>=0 && kLINES[LineOf("holes.bloodg")].kind==kNUMBER && kLINES[LineOf("holes.bloodg")].game==10 &&
        LineOf("holes.bloodb")>=0 && kLINES[LineOf("holes.bloodb")].kind==kNUMBER && kLINES[LineOf("holes.bloodb")].game==8 &&
        LineOf("holes.bloodangle")>=0 && kLINES[LineOf("holes.bloodangle")].game==45 &&
        LineOf("holes.bloodheight")>=0 && kLINES[LineOf("holes.bloodheight")].game==6 &&
        LineOf("holes.bloodreach")>=0 && kLINES[LineOf("holes.bloodreach")].game==10 &&
        LineOf("holes.bloodspread")>=0 && kLINES[LineOf("holes.bloodspread")].game==100 &&
        LineOf("holes.bloodexit")>=0 && kLINES[LineOf("holes.bloodexit")].game==100 &&
        LineOf("holes.bloodon")>=0 && kLINES[LineOf("holes.bloodon")].kind==kCHOICE &&
        LineOf("holes.bloodtarget")>=0 && kLINES[LineOf("holes.bloodtarget")].kind==kCHOICE &&
        LineOf("holes.bloodwhen")>=0 && kLINES[LineOf("holes.bloodwhen")].kind==kCHOICE &&
        kLINES[LineOf("holes.bloodr")].low==0 && kLINES[LineOf("holes.bloodr")].high==255 &&
        kLINES[LineOf("holes.blooddrops")].page==13 && kLINES[LineOf("holes.bloodstack")].page==13 && kLINES[LineOf("holes.bloodteam")].page==13 &&
        kLINES[LineOf("holes.bloodalpha")].page==13 && kLINES[LineOf("holes.bloodminalpha")].page==13 && kLINES[LineOf("holes.bloodbright")].page==13 &&
        kLINES[LineOf("holes.bloodsize")].page==13 && kLINES[LineOf("holes.bloodminsize")].page==13 && kLINES[LineOf("holes.bloodref")].page==13 &&
        kLINES[LineOf("holes.bloodcd")].page==13 && kLINES[LineOf("holes.blooddir")].page==13 && kLINES[LineOf("holes.bloodlife")].page==13 &&
        kLINES[LineOf("holes.bloodfade")].page==13 && kLINES[LineOf("holes.bloodrange")].page==13 &&
        kLINES[LineOf("holes.bloodr")].page==13 && kLINES[LineOf("holes.bloodg")].page==13 && kLINES[LineOf("holes.bloodb")].page==13 &&
        kLINES[LineOf("holes.bloodangle")].page==15 && kLINES[LineOf("holes.bloodheight")].page==15 && kLINES[LineOf("holes.bloodreach")].page==15 &&
        kLINES[LineOf("holes.bloodspread")].page==15 && kLINES[LineOf("holes.bloodexit")].page==15 &&
        kLINES[LineOf("holes.bloodon")].page==13 && kLINES[LineOf("holes.bloodtarget")].page==13 && kLINES[LineOf("holes.bloodwhen")].page==13 &&
        LineOf("holes.pilotteam")>=0 && kLINES[LineOf("holes.pilotteam")].page==14 && kLINES[LineOf("holes.pilotteam")].game==2 &&
        LineOf("holes.pilotalpha")>=0 && kLINES[LineOf("holes.pilotalpha")].page==14 && kLINES[LineOf("holes.pilotalpha")].game==80 &&
        LineOf("holes.pilotbright")>=0 && kLINES[LineOf("holes.pilotbright")].page==14 && kLINES[LineOf("holes.pilotbright")].game==100 &&
        LineOf("holes.pilotsize")>=0 && kLINES[LineOf("holes.pilotsize")].page==14 && kLINES[LineOf("holes.pilotsize")].game==100 &&
        LineOf("holes.pilotr")>=0 && kLINES[LineOf("holes.pilotr")].page==14 && LineOf("holes.pilotg")>=0 && LineOf("holes.pilotb")>=0 &&
        LineOf("holes.pilotlife")>=0 && kLINES[LineOf("holes.pilotlife")].page==14 && kLINES[LineOf("holes.pilotlife")].game==600 &&
        LineOf("holes.pilotfade")>=0 && kLINES[LineOf("holes.pilotfade")].page==14 && LineOf("holes.pilotrange")>=0 && kLINES[LineOf("holes.pilotrange")].page==14,
        "20 hit-blood controls live on Blood (13), 11 pilot-blood controls on Pilots (14), and 5 spray-cone controls on Spray (15)");
    for(const auto& line:kLINES) {
        if(line.page==13 || line.page==14 || line.page==15) {
            Check(HasLiveSlider(line)==(line.kind==kNUMBER),"every numeric setting on Blood, Pilots and Spray has a live slider");
            Check(LineY(line)+(HasLiveSlider(line)?30:kBUTTON_H)<vrv::hudtune::kHELP_Y,"every Blood, Pilots and Spray row and slider ends above the help lines");
        }
        const bool isSprayKey=!strcmp(line.key,"holes.bloodangle") || !strcmp(line.key,"holes.bloodheight") ||
            !strcmp(line.key,"holes.bloodreach") || !strcmp(line.key,"holes.bloodspread") || !strcmp(line.key,"holes.bloodexit");
        if(IsCombatVisual(line))Check(IsVrvLive(line) && line.target==kLIVE &&
            line.page==((!strcmp(line.key,"holes.blood") || !strncmp(line.key,"holes.pilot",11))?14:isSprayKey?15:!strncmp(line.key,"holes.blood",11)?13:!strncmp(line.key,"numbers.",8)?11:10),
            "combat visual rows route to their own live presentation pages");
    }
	for(int view=0;view<2;++view) {
		const std::string prefix=view?"third.f3.":"third.f2.";
		for(const char* suffix:{"yunlock","rigid"}) {
			const int setting=LineOf((prefix+suffix).c_str());
			Check(setting>=0 && kLINES[setting].kind==kSWITCH && kLINES[setting].page==9 &&
				kLINES[setting].column==view && kLINES[setting].row==(!strcmp(suffix,"yunlock")?7:8) &&
				kLINES[setting].game==0 && IsVrvLive(kLINES[setting]),"each third-person view offers independent live default-off aim and camera switches");
		}
	}
	for(int view=0;view<2;++view) {
		const std::string prefix=view?"third.f3.":"third.f2.";
		const struct {const char* suffix;Kind kind;int row;float low,high,game;bool slider;} rows[]={
			{"laser",kSWITCH,2,0,1,0,false},{"single",kSWITCH,3,0,1,1,false},{"size",kNUMBER,6,25,400,100,true},
			{"pitch",kNUMBER,9,0,100,30,false},{"roll",kNUMBER,10,0,100,0,false},{"smooth",kNUMBER,11,0,95,0,false},{"lift",kNUMBER,12,0,20,0,false}};
		for(const auto& row:rows) {
			const int setting=LineOf((prefix+row.suffix).c_str());
			Check(setting>=0 && kLINES[setting].kind==row.kind && kLINES[setting].page==9 && kLINES[setting].column==view &&
				kLINES[setting].row==row.row && kLINES[setting].low==row.low && kLINES[setting].high==row.high && kLINES[setting].game==row.game &&
				HasLiveSlider(kLINES[setting])==row.slider && IsVrvLive(kLINES[setting]),"each third-person view has its own T-811 row with the agreed range and default");
		}
		for(int i=0;i<kLINE_COUNT;++i) if(kLINES[i].page==9 && kLINES[i].column==view)
			Check(LineY(kLINES[i])+(HasLiveSlider(kLINES[i])?30:kBUTTON_H)<vrv::hudtune::kHELP_Y,"every third-person row and slider ends above the help lines");
	}
	{
		Values radar;uint8_t red,green,blue;
		const int grid=LineOf("radar.grid.density");
		Check(grid>=0&&kLINES[grid].kind==kNUMBER&&kLINES[grid].target==kRADAR_GRID&&kLINES[grid].page==8&&kLINES[grid].game==100&&
			kLINES[grid].low==25&&kLINES[grid].high==400&&HasLiveSlider(kLINES[grid]),
			"radar geometry has its own saved slider, 25 to 400 %, with the stock 100 % default");
		const int airLine=LineOf("radar.air.line");
		Check(airLine>=0&&kLINES[airLine].kind==kSWITCH&&kLINES[airLine].target==kRADAR_GRID&&kLINES[airLine].page==8&&kLINES[airLine].game==1,
			"the airborne line has its own saved switch, on by default");
		for(int density : vrv::kRadarDensityStops){
			radar["radar.grid.density"]=static_cast<float>(density);Values back;
			Check(Parse(Text(radar),back)&&back==radar&&vrv::RadarDensityStop(density)==density,"every grid density stop round-trips independently from tint settings");
		}
		Check(vrv::RadarDensityStop(137)==100&&vrv::RadarDensityStop(24)==25&&vrv::RadarDensityStop(401)==400,
			"a percent between two stops, and one past the ends, round to the nearest stop");
		for(int style=0;style<vrv::hudtune::kSTYLE_COUNT;++style) {
			radar["radar.lines.style"]=static_cast<float>(style);
			RadarLineColour(radar,red,green,blue);
			const auto &base=vrv::hudtune::kSTYLES[style];
			Check(red==base.r&&green==base.g&&blue==base.b,"all original radar presets preserve their exact line RGB");
		}
		radar["radar.lines.mode"]=2;radar["radar.lines.hue"]=120;
		radar["radar.sprite.mode"]=2;radar["radar.sprite.hue"]=300;
		RadarLineColour(radar,red,green,blue);
		Check(red==0&&green==255&&blue==0&&RadarTint(radar,true).hue==300,"line and full-sprite hue are independent");
		radar["radar.lines.light"]=0;RadarLineColour(radar,red,green,blue);
		Check(red==0&&green==0&&blue==0,"zero line light reaches black");
		Values back;Check(Parse(Text(radar),back)&&back==radar,"radar layers round-trip without losing explicit defaults");
		const auto preview=PanelCfg("vrv_radar_lines_probe.dds","vrv_radar_sprite_probe.dds");
		Check(preview.find("Image(\"vrv_radar_lines_probe.dds\",0,0,96,80);")!=std::string::npos&&
			preview.find("Image(\"vrv_radar_sprite_probe.dds\",0,0,512,512);")!=std::string::npos,"native radar previews use their actual generated DDS dimensions");
		// T-802: the previews must not take the player's HUD look (GROUPICON is
		// tinted with it): their own white group, defined before its first use.
		const size_t defined=preview.find("DefineColorGroup(\"VRVPICTURE\")"),spriteUse=preview.find("ColorGroup(\"VRVPICTURE\"); Image(\"vrv_radar_sprite_probe.dds\"");
		Check(defined!=std::string::npos&&spriteUse!=std::string::npos&&defined<spriteUse&&
			preview.find("ColorGroup(\"VRVPICTURE\"); Image(\"vrv_radar_lines_probe.dds\"")!=std::string::npos&&
			preview.find("ColorGroup(\"GROUPICON\"); Image(\"vrv_radar")==std::string::npos,"radar previews draw in the white VRVPICTURE group, not the themed GROUPICON");
		Check(vrv::ui::PictureGroupCfg().find("Background(3, 255, 255, 255, 255);")!=std::string::npos&&
			vrv::ui::PictureGroupCfg().find("Gradient(0, 255, 255, 255, 255);")!=std::string::npos,"VRVPICTURE is white in every state");
	}
	// The Damage page holds three independent layers: edge icons (left),
	// reticle arrows (right), mask (left) and the shared colour (right).
	for(const char *key:{"damage.icons","damage.aim","damage.mask"}) {
		const int n=LineOf(key);
		Check(n>=0 && kLINES[n].page==7 && kLINES[n].kind==kSWITCH && kLINES[n].game==1,"each incoming-damage layer has its own switch");
	}
	for(const char *key:{"damage.aimsize","damage.aimlength","damage.aimthick","damage.aimradius",
		"damage.aimshiftx","damage.aimshifty","damage.aimalpha","damage.aimtime"}) {
		const int n=LineOf(key);
		Check(n>=0 && kLINES[n].page==7 && kLINES[n].column==1 && kLINES[n].row>=1 && kLINES[n].row<=8,
			"every reticle-arrow geometry control is a saved row of its own on the Damage page");
	}
	Check(kLINES[LineOf("damage.mask")].column==0 && kLINES[LineOf("damage.mask")].row==10 &&
		kLINES[LineOf("damage.softness")].row==14 && kLINES[LineOf("vrv.view.hitblue")].column==1 &&
		kLINES[LineOf("vrv.view.hitblue")].row==12, "the mask and shared colour rows leave room for both icon sections");
	for(const char *key:{"sat.view","sat.pitch","sat.yaw","sat.height","sat.fov","sat.zoom","sat.orbitspd",
		"sat.smoothon","sat.smooth","sat.anglesmooth","sat.minheight","sat.maxheight","sat.minzoom","sat.maxzoom"}) {
		const int n=LineOf(key);
		Check(n>=0 && kLINES[n].page==6,"every requested camera view control has a live and saved settings row");
	}
	for(int i=0;i<vrv::hitmarker::kTARGET_COUNT;++i) {
		const int index=LineOf(vrv::hitmarker::kTARGET_KEYS[i]);
		Check(index>=0 && kLINES[index].target==kHIT && kLINES[index].kind==kSWITCH &&
			kLINES[index].page==5 && kLINES[index].column==1 && kLINES[index].row==i+3 && kLINES[index].game==1,
			"every target category is an independent saved switch on the Hitmarks page");
	}
	int line = 0, button = 0;
	Check(Decode(Code(3, 5), line, button) && line == 3 && button == 5 && !Decode(Code(0, 14), line, button) && !Decode(0, line, button) &&
		!Decode(kLINE_COUNT * kBUTTONS_MAX + 1, line, button), "a button's code gives its line and place, no other");
	Check(DecodeLineReset(LineResetCode(7), line) && line == 7 && !DecodeLineReset(kALL_RESET_CODE, line) && !DecodeLineReset(LineResetCode(kLINE_COUNT), line),
		"a per-row reset button's code decodes to its line, distinct from AllReset");
	{
		unsigned short ramp[3][256] = {};
		BuildGammaRamp(100.0f, 100.0f, 1.0f, ramp);
		Check(ramp[0][0] == 0 && ramp[0][255] == 65280 && ramp[0][128] == 32768, "identity gamma ramp matches stock Win32 LUT");
		BuildGammaRamp(120.0f, 130.0f, 1.4f, ramp);
		Check(ramp[0][128] > 32768 && ramp[1][128] == ramp[0][128] && ramp[2][128] == ramp[0][128], "brightened/contrasted gamma ramp lifts midtones across RGB");
	}

	// A press: a step added (the hue goes round), kept to the range, a choice set.
	const Line &hue = kLINES[LineOf("colour.hue")], &sat = kLINES[LineOf("colour.saturation")], &share = kLINES[LineOf("AudioMultiplier_WEAPON")];
	Check(Pressed(hue, 170, 5) == -100 && Pressed(hue, -175, 0) == 95 && Pressed(hue, 179, 3) == -180, "the hue goes round");
	Check(Pressed(sat, 195, 4) == 200 && Pressed(sat, 5, 0) == 0, "a percent stays inside 0 to 200");
	Check(std::fabs(Pressed(share, 1.1f, 3) - 1.2f) < 1e-5f && std::fabs(Pressed(share, 0.0f, 2) - 0.01f) < 1e-5f, "a share steps by a tenth and a hundredth");
	const Line &teams = kLINES[LineOf("teams.colours")];
	Check(Pressed(teams, -1, 3) == 2 && Shown(teams, -1) == "Game's" && Shown(teams, 2) == "Teams", "a choice sets its value and shows its name");
	Check(Shown(kLINES[LineOf("ShowFPS")], 1) == "on" && Shown(share, 1.1f) == "1.10" && Shown(hue, -90) == "-90", "values as the panel shows them");

	// The status line (T-513): the game ended at a text of 128 (Light -> Std),
	// not at 127 (Gold -> Std). Every line's every text, with every value it
	// can show, stays inside kTEXT_MAX; Fit cuts anything else.
	using vrv::iface::Fit;
	using vrv::iface::kTEXT_MAX;
	Check(Fit(std::string(127, 'a')) == std::string(127, 'a') && Fit(nullptr).empty(), "a text that fits stays as it is");
	const std::string words = "HUD colours the game's own (Preset Light -> Standard): the HUD has them from the next mission (a restart too); After shows them.";
	Check(words.size() == 128 && Fit(words).size() <= kTEXT_MAX && Fit(words).compare(Fit(words).size() - 3, 3, "...") == 0 &&
		words.compare(0, Fit(words).size() - 3, Fit(words), 0, Fit(words).size() - 3) == 0, "the old Light -> Std line of 128 is cut after a whole word");
	Check(Fit(std::string(300, 'x')).size() == kTEXT_MAX, "a text without spaces is cut too");
	const std::vector<std::string> looks = [] {
		std::vector<std::string> out = { "the game's own", "your own" };
		for(const Preset &p : kPRESETS) out.push_back(p.name);
		return out;
	}();
	size_t longest = 0;
	const auto fits = [&longest](const std::string &text) { longest = text.size() > longest ? text.size() : longest; return text.size() <= kTEXT_MAX; };
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		const Set &s = kSETS[l.set];
		// What ValueText can give the line: a preset's name or Own, a button's
		// name, on/off, "?" for a value of no button, a number in its range or
		// (a live one) whatever the game holds.
		std::vector<std::string> values;
		if(IsPreset(l)) { values.push_back("Own"); for(const Preset &p : kPRESETS) values.push_back(p.name); }
		else if(l.kind != kNUMBER) { values = { "on", "off", "?" }; for(int b = 0; b < s.count; ++b) values.push_back(s.labels[b]); }
		else { values = { Shown(l, l.low), Shown(l, l.high), Shown(l, l.game) }; if(l.target == kLIVE) values.push_back("-2147483648"); }
		for(const std::string &was : values)
		{
			for(int b = 0; b < s.count; ++b) Check(fits(PickSaid(l, was, b)), "what Enter presses fits the status line");
			for(const std::string &now : values)
			{
				if(l.target == kLOOK) for(const std::string &look : looks) Check(fits(LookSaid(look.c_str(), l, was, now)), "a HUD colour's status fits");
				if(l.target == kTEAMS) for(int v = -1; v <= 2; ++v) Check(fits(TeamsSaid(now, v)), "a team colours status fits");
				if(l.target == kLIVE) for(const std::string &game : values) Check(fits(LiveSaid(l, was, now, game)), "a view status fits");
				if(l.target == kSTART) Check(fits(StartSaid(l, was, now, true)) && fits(StartSaid(l, was, now, false)), "a start-up status fits");
			}
		}
		Check(fits(ResetSaid(l.label, true, false)) && fits(ResetSaid(l.label, false, true)), "a line's reset fits");
	}
	for(int p = 0; p < kPAGES; ++p) Check(fits(ResetSaid(vrv::hudtune::kPAGE_LABELS[p], true, true)), "a page's reset fits");
	std::printf("status line: the longest text %u of %u\n", static_cast<unsigned>(longest), static_cast<unsigned>(kTEXT_MAX));

	// The look: presets, colours.
	Look parts = {};
	for(bool &p : parts.parts) p = true;
	for(int i = 0; i < 14; ++i) Check(PresetOf(PresetLook(i, parts)) == i, "a preset's look is that preset");
	Check(Plain(PresetLook(0, parts)) && !Plain(PresetLook(5, parts)), "Standard changes no colour");
	Look none = PresetLook(5, parts);
	for(bool &p : none.parts) p = false;
	Check(Plain(none), "no part: no colour changed");
	const Look shift = PresetLook(13, parts), dark = PresetLook(1, parts), gold = PresetLook(5, LookOf(Values()));
	Look still = PresetLook(0, parts);
	Check(Near(Apply(still, { 0, 127, 255, 127 }, true), 0, 127, 255) && Near(Apply(still, { 63, 95, 127, 0 }, false), 63, 95, 127), "the game's look keeps a colour");
	Check(Near(Apply(shift, { 0, 127, 255, 127 }, true), 255, 128, 0) && Apply(shift, { 0, 127, 255, 99 }, true).a == 99, "Invert turns the hue half round, the alpha stays");
	Check(Near(Apply(dark, { 255, 255, 255, 255 }, false), 255, 255, 255) && Near(Apply(dark, { 0, 127, 255, 127 }, true), 0, 70, 140), "Dark darkens backgrounds, not text");
	Look one = PresetLook(7, parts); // Green: one hue 120
	Check(Near(Apply(one, { 255, 255, 255, 255 }, false), 255, 255, 255) && Apply(one, { 0, 127, 255, 255 }, true).g > 200 && Apply(one, { 0, 127, 255, 255 }, true).r < 10,
		"One hue gives colours the hue and leaves white white");
	Look tint = PresetLook(0, parts);
	tint.blue = 50;
	Check(Near(Apply(tint, { 255, 255, 255, 255 }, false), 255, 255, 128), "a channel's tint");

	// The game's groups from 2.0.185's bzgame_init.cfg.
	Check(argc > 1, "the game's bzgame_init.cfg is given");
	std::ifstream in(argv[1], std::ios::binary);
	const std::string init((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	Groups groups;
	ParseGroups(init, groups);
	Check(groups.size() == 15 && groups["COMMANDTEXT"].size() == 48 && groups["DEFAULT"].size() == 24 && groups["HULLGAUGE"].size() == 12, "the game's 15 groups, each state's three colours");
	Check(Find(groups, "HULLGAUGE", 0, 0).g == 255 && Find(groups, "GROUPBACK", 1, 1).r == 127 && Find(groups, "LANCOLOR", 0, 1).r == 225, "a colour as the file has it");
	for(int p = 0; p < kPARTS; ++p)
		for(const char *name : kPART_GROUPS[p]) Check(!name || groups.count(name) || !std::strcmp(name, "HOLDER") || !std::strcmp(name, "SEGMENT") || !std::strncmp(name, "VRV", 3), "a part's groups are from init or the scrap/shell resources");
	Check(ColourBlock(groups, PresetLook(0, parts)).empty() && ColourBlock(groups, none).empty(), "no block for the game's own colours");
	const std::string block = ColourBlock(groups, gold);
	Check(block.find(kCOLOUR_MARK) != std::string::npos && block.find("DefineColorGroup(\"COMMANDTEXT\")") != std::string::npos &&
		block.find("\"WHITE\"") == std::string::npos && block.find("\"HULLGAUGE\"") != std::string::npos, "Gold recolours its parts including gauges by default, never WHITE");
	Groups again;
	ParseGroups(init + block, again);
	Check(GameText(init + block) == init && again == groups, "VRV's block is not read as the game's");
	Groups gilded;
	ParseGroups(block, gilded);
	Check(gilded.empty(), "the block alone is VRV's, nothing of the game's");
	{
		// The block read as a file of the game's: the colours the look gives.
		const std::string bare = block.substr(block.find("ConfigureInterface"));
		Groups seen;
		ParseGroups(bare, seen);
		// A non-text fill still serializes the exact colour transform. Text
		// groups additionally receive the contrast guard tested independently below.
		const Rgba c = Find(groups, "GROUPBACK", 1, 0), g = Apply(gold, c, true);
		Check(seen.size() == 14 && Near(Find(seen, "GROUPBACK", 1, 0), g.r, g.g, g.b) && Find(seen, "GROUPBACK", 1, 0).a == c.a, "the block holds each group's look");
	}
	// T-514: exercise the actual stock scrap controls and shipped shell groups,
	// including repeated menu/editor trips, switching presets and Standard.
	{
		Check(argc > 4, "scrap and VRV shell colour resource paths are given");
		auto read = [](const std::filesystem::path &path) {
			std::ifstream input(path, std::ios::binary);
			return std::string(std::istreambuf_iterator<char>(input), {});
		};
		ColourFiles originals = { { "bzgame_init.cfg", init }, { "bzgame_scrap.cfg", read(argv[3]) }, { "vrv_shell_colors.cfg", read(argv[4]) } };
		Check(!originals["bzgame_scrap.cfg"].empty() && !originals["vrv_shell_colors.cfg"].empty(), "real scrap and shell resources loaded");
		auto sources = [](const ColourFiles &files) {
			return ColourSources([&](const char *name) { const auto f = files.find(name); return f == files.end() ? std::string() : f->second; });
		};
		const ColourFiles gildedFiles = ProjectColours(originals, gold);
		Check(sources(gildedFiles) == originals, "projection strips back to exact original bytes, including controls");
		Check(ProjectColours(sources(gildedFiles), gold) == gildedFiles, "repeated trips do not compound colour or grow files");
		Check(ProjectColours(sources(gildedFiles), still) == originals, "Standard restores all indexed resources byte for byte");
		const Look green = PresetLook(7, LookOf(Values()));
		Check(ProjectColours(sources(gildedFiles), green) == ProjectColours(originals, green), "switching presets uses source RGB, not old transformed colours");
		for(const char *name : { "bzgame_scrap.cfg", "vrv_shell_colors.cfg" })
		{
			Groups originalGroups, result;
			ParseGroups(originals[name], originalGroups);
			const std::string &text = gildedFiles.at(name);
			const size_t at = text.find(kRESOURCE_BEGIN), control = text.find("CreateControl(");
			Check(at != std::string::npos && (control == std::string::npos || at < control), "resource override precedes construction of scrap/menu controls");
			ParseGroups(text, result);
			for(const auto &group : originalGroups) for(const Colour &colour : group.second)
			{
				const Rgba expected = group.first == "SEGMENT" ? colour.c : Apply(gold, colour.c, colour.kind != 0);
				const bool textGroup=group.first=="VRVBUTTON"||group.first=="VRVTEXT"||group.first=="VRVPANEL";
				const Rgba bg=Find(result,group.first.c_str(),1,colour.state),grad=Find(result,group.first.c_str(),2,colour.state);
				if(textGroup&&bg.a&&grad.a){
					Check(Find(result,group.first.c_str(),colour.kind,colour.state).a==expected.a,"shell contrast protection preserves each state's original alpha");
					const Rgba ink=Find(result,group.first.c_str(),0,colour.state);
					Check(Contrast(ink,bg)>=4.5&&Contrast(ink,grad)>=4.5,"shell labels retain numeric contrast at both gradient ends");
				}else Check(Find(result, group.first.c_str(), colour.kind, colour.state) == expected, "HOLDER/shell transform while canonical scrap SEGMENT stays untouched");
			}
			Check(result != originalGroups, "actual scrap HOLDER and shell RGB change");
		}
		for(int preset = 0; preset < 14; ++preset)
		{
			const Look look = PresetLook(preset, LookOf(Values()));
			Groups scrapSeen;
			ParseGroups(ProjectColours(originals, look).at("bzgame_scrap.cfg"), scrapSeen);
			if(preset){
				Groups shellSeen;ParseGroups(ProjectColours(originals,look).at("vrv_shell_colors.cfg"),shellSeen);
				for(const auto& group:shellSeen)for(const auto& c:group.second)if(c.kind==0){
					const Rgba bg=Find(shellSeen,group.first.c_str(),1,c.state),grad=Find(shellSeen,group.first.c_str(),2,c.state);
					if(bg.a&&grad.a)Check(Contrast(c.c,bg)>=4.5&&Contrast(c.c,grad)>=4.5,"shipped shell groups keep readable text in all transformed presets");
				}
			}
			Check(SameRgba(Find(scrapSeen, "SEGMENT", 1, 0), { 0, 255, 0, 102 }) &&
				SameRgba(Find(scrapSeen, "SEGMENT", 1, 1), { 0, 255, 0, 102 }) &&
				SameRgba(Find(scrapSeen, "SEGMENT", 1, 2), { 255, 255, 0, 102 }) &&
				SameRgba(Find(scrapSeen, "SEGMENT", 1, 3), { 255, 0, 0, 102 }),
				"scrap capacity segments keep canonical green, yellow and red in every preset");
		}
		Look noGauges = gold; noGauges.parts[2] = false;
		Check(ProjectColours(originals, noGauges).at("bzgame_scrap.cfg") == originals["bzgame_scrap.cfg"], "Gauges Off keeps the stock scrap colours");
		Look noMenus = gold; noMenus.parts[4] = false;
		Check(ProjectColours(originals, noMenus).at("vrv_shell_colors.cfg") == originals["vrv_shell_colors.cfg"], "Menus Off keeps the high contrast shell colours");
		Check(ProjectColours(ColourFiles(), gold).empty(), "missing resources remain absent");
	}
	Check(InitFiles("// x\r\nExec(\"bzgame_init_color.cfg\");\r\n// Exec(\"bzgame_init_old.cfg\");\r\nExec(\"bzgame_keys.cfg\");\r\n") == std::vector<std::string>{ "bzgame_init_color.cfg" },
		"the colour files bzgame_init.cfg runs, not a line commented out");
	const std::string swatches = SwatchGroups(groups, PresetLook(0, parts), gold);
	const std::regex swatch("DefineColorGroup\\(\"VRVPREFS[NA][0-4]\"\\)");
	Check(std::distance(std::sregex_iterator(swatches.begin(), swatches.end(), swatch), std::sregex_iterator()) == 2 * kPARTS &&
		swatches.size() + 4 <= 4096, "the preview's groups, now and after, fit their mount file");
	Check(swatches.find("Background(0, 0, 127, 255, 255);") != std::string::npos,
		"now: the game's command fill stays exact and opaque");
	for(int brightness:{0,20,100,170,200})for(int sampleHue:{0,40,120,280}) {
		Look extreme=PresetLook(5,LookOf(Values()));extreme.hue=sampleHue;extreme.saturation=110;extreme.brightness=brightness;
		Groups samples;ParseGroups(SwatchGroups(groups,extreme,extreme),samples);
		for(const auto& sample:samples)Check(Contrast(Find(samples,sample.first.c_str(),0,0),Find(samples,sample.first.c_str(),1,0))>=4.5,"preview labels survive extreme palette fills without recolouring gauge bars");
	}
	// T-795: the owner's own values (screenshot 03-04-37: One hue 40,
	// Saturation 110, Brightness 200, RGB 100, every part on). Before 0.4.0
	// the After preview lost "Hull 100" in its gauge box. Every preview label
	// and every guarded HUD text group keeps 4.5:1 on both fill ends.
	{
		Look owner=PresetLook(0,parts);owner.mode=1;owner.hue=40;owner.saturation=110;owner.brightness=200;owner.red=owner.green=owner.blue=100;
		for(bool& part:owner.parts)part=true;
		Groups samples;ParseGroups(SwatchGroups(groups,owner,owner),samples);
		int labels=0;
		for(const auto& sample:samples)for(int kind:{1,2}){
			const Rgba fill=Find(samples,sample.first.c_str(),kind,0);if(!fill.a)continue;++labels;
			Check(Contrast(Find(samples,sample.first.c_str(),0,0),fill)>=4.5,"T-795: the owner's values keep every preview label readable");
		}
		const std::string ownBlock=ColourBlock(groups,owner);
		Groups hud;ParseGroups(ownBlock.substr(ownBlock.find("ConfigureInterface")),hud);
		int texts=0;
		for(const char* name:{"COMMANDTEXT","GROUPBACK","LANCOLOR","BRIGHTMAGENTA","MAGENTA","DEFAULT"}){
			const auto g=hud.find(name);if(g==hud.end())continue;
			for(const Colour& ink:g->second)if(ink.kind==0){
				const Rgba bg=Find(hud,name,1,ink.state),grad=Find(hud,name,2,ink.state);
				if(!bg.a||!grad.a)continue;++texts;
				Check(Contrast(ink.c,bg)>=4.5&&Contrast(ink.c,grad)>=4.5,"T-795: HUD text keeps contrast at the owner's values");
			}
		}
		Check(labels>=kPARTS&&texts>0,"T-795: the owner's previews and HUD text groups were all checked");
	}
	Check(std::string(kCOLOUR_STREAM).find("AddDirRecurse(\"@mydocsdir\\Runtime\\Colours\"); AddStream(\"base\"); } SetActiveStream(\"vrv_colours\");") != std::string::npos,
		"the colour stream lies over the game's");
	// Native BLINK must retain distinct enabled states even when the selected
	// palette erases the original hue-only difference (SRC-451).
	for(int preset = 0; preset < 14; ++preset)
	{
		const Look look = PresetLook(preset, LookOf(Values()));
		Groups seen;
		ParseGroups(ProjectColours({ { "bzgame_init.cfg", init } }, look).at("bzgame_init.cfg"), seen);
		for(int low : { 0, 2 })
		{
			bool differs = false;
			for(int kind = 0; kind < 3; ++kind)
				differs = differs || !SameRgba(Find(seen, "MAGENTA", kind, low), Find(seen, "MAGENTA", kind, low + 1));
			Check(differs, "normal and hovered native blink states remain distinct in every preset");
		}
		for(const Colour &colour : groups["MAGENTA"])
			Check(Find(seen, "MAGENTA", colour.kind, colour.state).a == colour.c.a, "blink preservation retains original alpha in every state");
		Check(SameRgba(LookColour(groups, look, "MAGENTA", 1, 0), Find(seen, "MAGENTA", 1, 0)), "colour preview uses the same group transform as the native control");
		// T-529 / T-523: unit and weapon icons stay crisp foreground sprites across all
		// presets, disabled/darkened weapon slots stay distinctly dimmer, GROUPICON keeps
		// its red under-attack alert, and COMMANDTEXT distinguishes selected weapons.
		const auto lum = [](Rgba c) { return 0.299 * c.r + 0.587 * c.g + 0.114 * c.b; };
		const Rgba groupNorm = Find(seen, "GROUPICON", 1, 0), groupAttack = Find(seen, "GROUPICON", 1, 1);
		const Rgba cmdNorm = Find(seen, "COMMANDICON", 1, 0), cmdDis = Find(seen, "COMMANDICON", 1, 4), cmdDark = Find(seen, "COMMANDICON", 1, 12);
		Check(lum(groupNorm) >= 160.0 && lum(cmdNorm) >= 160.0, "enabled unit and weapon icons stay bright in every preset including Black and Dark");
		Check(lum(cmdNorm) > lum(cmdDis) * 1.7 && lum(cmdDis) > lum(cmdDark) * 1.7, "enabled, disabled and empty weapon icons keep clear brightness steps");
		Check(SameRgba(groupAttack, { 255, 0, 0, 255 }) && !SameRgba(groupNorm, groupAttack), "unit group under-attack red flash stays distinct in every preset");
		Check(!SameRgba(Find(seen, "COMMANDTEXT", 1, 0), Find(seen, "COMMANDTEXT", 1, 1)) &&
			!SameRgba(Find(seen, "COMMANDTEXT", 1, 2), Find(seen, "COMMANDTEXT", 1, 3)), "selected weapon slot stays distinct from unselected in every preset");
		if(preset > 0)
		{
			for(const char* group:{"LISTBOX","BLACKBLUE","DEFAULT","COMMANDTEXT"})
				for(int state=0;state<4;++state)for(int kind:{1,2})
					Check(Contrast(Find(seen,group,0,state),Find(seen,group,kind,state))>=4.5,
						"theme text remains readable against BOTH gradient ends, including selected map/race rows");
			for(int state:{0,1}) {
				const Rgba normal=Find(seen,"COMMANDTEXT",1,state),high=Find(seen,"COMMANDTEXT",1,state+2);
				Check(lum(high)>=lum(normal)+28.,"weapon hover/link indication has a visible luminance step in every custom theme");
			}
			Check(lum(Find(seen, "LISTBOX", 1, 1)) > lum(Find(seen, "LISTBOX", 1, 2)) + 20.0 &&
				lum(Find(seen, "LISTBOX", 1, 3)) > lum(Find(seen, "LISTBOX", 1, 1)), "selected LISTBOX radio button (VRV Orders) stays brighter than hover/unselected in every non-Standard preset");
		}
		Check(!SameRgba(Find(seen, "DEFAULT", 1, 0), Find(seen, "DEFAULT", 1, 1)) &&
			(preset == 0 || lum(Find(seen, "DEFAULT", 1, 1)) >= 85.0), "selected DEFAULT button stays visibly lit in every preset");
	}
	{
		const auto lum = [](Rgba c) { return 0.299 * c.r + 0.587 * c.g + 0.114 * c.b; };
		Look pitchBlack = PresetLook(2, LookOf(Values()));
		pitchBlack.brightness = 0; pitchBlack.red = 0; pitchBlack.green = 0; pitchBlack.blue = 0;
		Look deepBlue = PresetLook(0, LookOf(Values()));
		deepBlue.brightness = 10; deepBlue.red = 0; deepBlue.green = 0; deepBlue.blue = 100;
		Look boosted = PresetLook(1, LookOf(Values()));
		boosted.red = 200; boosted.green = 200; boosted.blue = 200;
		for(const Look &custom : { pitchBlack, deepBlue, boosted })
		{
			Groups seen;
			ParseGroups(ProjectColours({ { "bzgame_init.cfg", init } }, custom).at("bzgame_init.cfg"), seen);
			const Rgba cmdNorm = Find(seen, "COMMANDICON", 1, 0), cmdDis = Find(seen, "COMMANDICON", 1, 4), cmdDark = Find(seen, "COMMANDICON", 1, 12);
			Check(lum(Find(seen, "GROUPICON", 1, 0)) >= 159.0 && lum(cmdNorm) >= 159.0, "extreme custom brightness/channel sliders cannot crush enabled icons");
			Check(lum(cmdNorm) > lum(cmdDis) * 1.7 && lum(cmdDis) > lum(cmdDark) * 1.7, "extreme custom sliders preserve enabled > disabled > empty icon hierarchy");
			Check(Find(seen, "COMMANDICON", 1, 8).a == 127, "ghosted icon alpha is preserved");
			for(const char* group:{"LISTBOX","BLACKBLUE","DEFAULT","COMMANDTEXT"})
				for(int state=0;state<4;++state)for(int kind:{1,2})
					Check(Contrast(Find(seen,group,0,state),Find(seen,group,kind,state))>=4.5,
						"custom zero/boosted channel settings retain readable labels in every enabled state");
			for(const char* group:{"LISTBOX","BLACKBLUE","DEFAULT","COMMANDTEXT"})
			{
				const double inkStep=std::abs(lum(Find(seen,group,0,0))-lum(Find(seen,group,0,4)));
				const double fillStep=std::abs(lum(Find(seen,group,1,0))-lum(Find(seen,group,1,4)));
				Check(inkStep>=32||fillStep>=20,"extreme custom sliders visibly distinguish enabled/disabled controls through text or fill");
			}
		}
	}
	Look blackBackground = gold; blackBackground.brightness = 0;
	const auto labelPulse = LookGroup(blackBackground, "MAGENTA", groups["MAGENTA"]);
	Groups pulsing = { { "MAGENTA", labelPulse } };
	Check(!SameRgba(Find(pulsing, "MAGENTA", 0, 0), Find(pulsing, "MAGENTA", 0, 1)), "fully black backgrounds retain a label pulse");
	Check(LookGroup(still, "MAGENTA", groups["MAGENTA"]) == groups["MAGENTA"], "Standard retains every original blink-state byte");
	Check(LookGroup(gold, "MAGENTA", {}).empty(), "missing blink group remains empty");

	// VRV-prefs.txt.
	Values v;
	PutLook(v, gold);
	Check(v.size() == 6, "a preset keeps what is not the game's (Gold: all but its red)");
	Check(!v.count("colour.red") && v["colour.hue"] == 42 && v["colour.mode"] == 1, "the game's own values are not kept");
	PutLook(v, PresetLook(0, parts));
	Check(v.empty(), "Standard keeps nothing");
	v["colour.hue"] = -90; v["gameprefs.MaxVisibility"] = 800; v["ShowFPS"] = 1; v["TeamColorTeamA"] = 1; v["AudioMultiplier_WEAPON"] = 1.5f;
	Values back;
	Check(Parse(Text(v), back) && back == v, "VRV-prefs.txt reads back");
	Check(Parse("VRV-prefs 1\r\ncolour.hue 500\r\ncolour.preset 3\r\nOther 1\r\nShowFPS 1\r\nbroken\r\n", back) && back.size() == 1 && back["ShowFPS"] == 1, "unknown, out of range and the preset are left out");
	Check(!Parse("VRV-hud 1\n", back), "another file is not VRV-prefs.txt");
	Check(StartupLines(v) == "TeamColorTeamA = \"31 31 255 255\"\nShowFPS = true\nAudioMultiplier_WEAPON = 1.50\n", "the start-up lines as GamePrefs.ini writes them");
	Values look = v;
	Check(LookOf(look).hue == -90 && LookOf(look).saturation == 100 && LookOf(look).parts[0] && LookOf(look).parts[2], "the look from the player's values, gauges included by default");

	// The panel's file against the buttons the DLL finds.
	RacePreviewFiles racePreview = {
		"vrv_race_radar_lines_probe.dds", "vrv_race_radar_sprite_probe.dds",
		"vrv_race_reticle_probe.dds", "vrv_race_cursor_probe.dds", "vrv_race_font_probe.dds"
	};
	const std::string cfg = PanelCfg("vrv_radar_lines_probe.dds", "vrv_radar_sprite_probe.dds", "TINY", racePreview);
	const std::string raceSwatches = SwatchGroups(groups, still, gold, &gold);
	Check(raceSwatches.size() < 4096, "SwatchGroups including VRVRACE0..4 fits inside ExecRuntimeCfg 4096-byte buffer");
	for(int p = 0; p < kPARTS; ++p)
		Check(raceSwatches.find("DefineColorGroup(\"VRVRACE" + std::to_string(p) + "\")") != std::string::npos &&
			cfg.find("ColorGroup(\"VRVRACE" + std::to_string(p) + "\");") != std::string::npos,
			"Races page carries live HUD colour swatches VRVRACE0..4");
	for(const char *rv : kRACE_PREVIEW_VARS)
		Check(cfg.find(std::string("CreateString(\"") + rv + "\", \"\");") != std::string::npos &&
			cfg.find(std::string("UseVar(\"") + rv + "\");") != std::string::npos,
			"Races page creates and binds every live preview summary variable");
	for(const char *img : { "vrv_race_radar_lines_probe.dds", "vrv_race_radar_sprite_probe.dds", "vrv_race_reticle_probe.dds", "vrv_race_cursor_probe.dds", "vrv_race_font_probe.dds" })
		Check(cfg.find(std::string("ColorGroup(\"") + vrv::ui::kPICTURE_GROUP + "\"); Image(\"" + img + "\"") != std::string::npos,
			"Races page binds every live DDS preview texture under VRVPICTURE");
	size_t open = 0, close = 0;
	for(char c : cfg) { open += c == '{'; close += c == '}'; Check(static_cast<unsigned char>(c) < 127, "the panel's file is ASCII (the game reads ANSI)"); }
	Check(open == close, "the panel's file has its braces");
	Check(cfg.find("CreateControl(\"VrvGamePrefs\", \"WINDOW\")") != std::string::npos && cfg.find("\tSize(820, 420);") != std::string::npos, "the window is the HUD layout's size");
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const std::string var = std::string("CreateString(\"vrv.prefs.v") + std::to_string(i) + "\", \"\");";
		Check(cfg.find(var) != std::string::npos && cfg.find("UseVar(\"vrv.prefs.v" + std::to_string(i) + "\")") != std::string::npos, "a line's value is made and shown");
	}
	const std::regex control("CreateControl\\(\"([A-Za-z0-9]+)\", \"(BUTTON|STATIC)\"\\) \\{ Position\\((-?\\d+), (-?\\d+)\\); Size\\((\\d+), (\\d+)\\);( BorderSize\\((\\d+)\\);)?");
	const std::regex event("OnEvent\\(\"([A-Za-z0-9]+)\"\\) \\{ ([^}]*) \\}");
	std::map<std::string, std::string> commands;
	for(auto it = std::sregex_iterator(cfg.begin(), cfg.end(), event); it != std::sregex_iterator(); ++it) commands[(*it)[1]] = (*it)[2];
	// The pages one after another in the file: a control belongs to the last page opened.
	std::map<int, std::vector<std::pair<std::string, Box>>> drawn;
	std::set<std::string> names;
	const size_t guideStart=cfg.find("CreateControl(\"Hotkeys\",\"WINDOW\")");
	Check(guideStart!=std::string::npos,"the mode guide is a child of the existing settings window");
	size_t guideEnd=cfg.find('{',guideStart);int guideDepth=0;
	do {if(cfg[guideEnd]=='{')++guideDepth;else if(cfg[guideEnd]=='}')--guideDepth;++guideEnd;}while(guideDepth&&guideEnd<cfg.size());
	Check(guideDepth==0,"the guide has a complete native control scope");
	std::map<int,std::vector<std::pair<std::string,Box>>> guideDrawn;
	std::set<std::string> guideNames;
	for(auto it = std::sregex_iterator(cfg.begin(), cfg.end(), control); it != std::sregex_iterator(); ++it)
	{
		const auto &m = *it;
		const size_t at = static_cast<size_t>(m.position());
		const bool inGuide=at>guideStart&&at<guideEnd;
		int mode=-1;

		int page = 0;
		for(int p = 1; p < kPAGES; ++p)
		{
			const size_t start = cfg.find("CreateControl(\"Page" + std::to_string(p) + "\"");
			if(start < at) page = p;
		}
		const std::string name = m[1];
		if(name == "Help0" || name == "Help1" || name == "Defaults" || name == "Keys" || name == "HotkeyGuide" || name == "ResetScope" || name == "Status" || name == "PageReset" || name == "AllReset" || name == "Close" || name[0] == 'T') page = 0;
		const int border = m[7].matched ? std::stoi(m[8]) : 0;
		Check(m[2] == "STATIC" || border == kBORDER, "a button gives its border");
		const Box b = { std::stoi(m[3]) - border, std::stoi(m[4]) - border, std::stoi(m[5]) + 2 * border, std::stoi(m[6]) + 2 * border, m[2] == "BUTTON" ? 1 : 0 };
		const std::string body=cfg.substr(at,cfg.find('}',at)-at);std::smatch literal;
		if(body.find("UseVar(")==std::string::npos && std::regex_search(body,literal,std::regex("Text\\(\"([^\"]*)\"\\)")))
			CheckTinyText(literal[1],b.w-2*border,b.h-2*border,Check);
		if(inGuide){
			// Row controls repeat by name only inside different ModePage scopes.
			// Mode tabs are siblings of those pages, outside all row scopes.
			if(name.rfind("Mode",0)==0)mode=-1;
			else if(name.rfind("Row",0)==0){
				mode=-1;
				for(int j=0;j<vrv::hotkeys::Count;++j){
					const size_t start=cfg.find("CreateControl(\"ModePage"+std::to_string(j)+"\",\"WINDOW\")",guideStart);
					const size_t next=j+1<vrv::hotkeys::Count?cfg.find("CreateControl(\"Mode"+std::to_string(j+1)+"\",",start):guideEnd;
					if(at>start&&at<next)mode=j;
				}
				Check(mode>=0,"every help row belongs to a distinct mode page");
			}
			Check(guideNames.insert(std::to_string(mode)+name).second,"guide control names are unique inside their native scopes");
			Check(b.x>=0&&b.y>=0&&b.x+b.w<=820&&b.y+b.h<=(mode<0?296:240),"guide text and tabs fit their own parent");
			guideDrawn[mode].push_back({name,b});continue;
		}
		Check(names.insert(std::to_string(page) + name).second, "a control's name once a page");
		Check(b.x >= 0 && b.y >= 0 && b.x + b.w <= vrv::hudtune::kPANEL_W && b.y + b.h <= vrv::hudtune::kPANEL_H, "a control lies inside the window");
		drawn[page].push_back({ name, b });
	}
	// A line's live slider (HasLiveSlider) takes room on its page like any
	// control: the Radar page's texture preview once covered the Map stick's
	// (T-857). Its box with the border is the DLL's SliderBox.
	{
		const std::regex slider("CreateControl\\(\"([A-Za-z0-9]+Slider)\",\"SLIDER\"\\)\\{ColorGroup\\(\"LISTBOX\"\\);Position\\((-?\\d+),(-?\\d+)\\);Size\\((\\d+),(\\d+)\\);BorderSize\\((\\d+)\\);");
		int sliders = 0;
		for(auto it = std::sregex_iterator(cfg.begin(), cfg.end(), slider); it != std::sregex_iterator(); ++it)
		{
			const auto &m = *it;
			const size_t at = static_cast<size_t>(m.position());
			int page = 0;
			for(int p = 1; p < kPAGES; ++p)
				if(cfg.find("CreateControl(\"Page" + std::to_string(p) + "\"") < at) page = p;
			const int border = std::stoi(m[6]);
			const Box b = { std::stoi(m[2]) - border, std::stoi(m[3]) - border, std::stoi(m[4]) + 2 * border, std::stoi(m[5]) + 2 * border, 0 };
			Check(names.insert(std::to_string(page) + m[1].str()).second, "a slider's name once a page");
			Check(b.x >= 0 && b.y >= 0 && b.x + b.w <= vrv::hudtune::kPANEL_W && b.y + b.h <= vrv::hudtune::kPANEL_H, "a slider lies inside the window");
			Check(page > 0 && SliderLineAt(page, b.x + b.w * 0.5f, b.y + b.h * 0.5f) >= 0, "a drawn slider is where the DLL takes its clicks");
			drawn[page].push_back({ m[1].str(), b });
			++sliders;
		}
		int live = 0;
		for(int i = 0; i < kLINE_COUNT; ++i) live += HasLiveSlider(kLINES[i]) ? 1 : 0;
		Check(sliders == live && live > 0, "every live slider of the DLL is drawn and found");
	}
	std::set<int> guideCodes;
	for(const auto &c:guideDrawn[-1])if(c.second.code){
		std::smatch press;Check(std::regex_search(commands[c.first],press,std::regex("Cmd\\(\"vrv\\.prefs\\.press (\\d+)\"\\);")),"mode tab has a native event");
		const int code=std::stoi(press[1]);guideCodes.insert(code);
		Check(HotkeyGuideHit(c.second.x+c.second.w*.5f,c.second.y+c.second.h*.5f)==code,"drawn mode tab reaches its actual click command");
	}
	Check(guideCodes.size()==vrv::hotkeys::Count,"every mode has a working tab");
	for(int mode=0;mode<vrv::hotkeys::Count;++mode){
		Check(guideCodes.count(52010+mode)==1,"each mode tab has its own command");
		size_t rows=0;for(const auto* helpLine:vrv::hotkeys::Modes[mode].lines)rows+=helpLine!=nullptr;
		Check(guideDrawn[mode].size()==rows&&rows>0,"every documented line is rendered once in its mode");
		auto all=guideDrawn[-1];
		for(auto c:guideDrawn[mode]){c.second.y+=50;all.push_back(c);}
		all.insert(all.end(),drawn[0].begin(),drawn[0].end());
		for(size_t i=0;i<all.size();++i)for(size_t j=i+1;j<all.size();++j)
			Check(!Overlap(all[i].second,all[j].second,0),"each visible guide page, its tabs and shared footer do not overlap");
	}
	for(int page = 1; page < kPAGES; ++page)
	{
		// Every button of the DLL's at its place in the file, with its code.
		std::set<std::string> dll, file;
		for(const Box &b : Buttons(page)) dll.insert(std::to_string(b.code) + " " + std::to_string(b.x) + " " + std::to_string(b.y) + " " + std::to_string(b.w) + " " + std::to_string(b.h));
		for(int p : { 0, page })
			for(const auto &c : drawn[p])
			{
				if(!c.second.code) continue;
				int code = kCLOSE_CODE;
				if(c.first != "Close")
				{
					const std::smatch press = [&] { std::smatch m; std::regex_search(commands[c.first], m, std::regex("Cmd\\(\"vrv\\.prefs\\.press (\\d+)\"\\);")); return m; }();
					Check(!press.empty(), "a button tells the DLL its code");
					code = std::stoi(press[1]);
				}
				else Check(commands["Close"] == "Deactivate(\"|VrvGamePrefs\");", "Close hides the window");
				file.insert(std::to_string(code) + " " + std::to_string(c.second.x) + " " + std::to_string(c.second.y) + " " + std::to_string(c.second.w) + " " + std::to_string(c.second.h));
			}
		Check(dll == file, "the DLL's buttons are the file's");
		for(const Box &b : Buttons(page))
		{
			Check(HitCode(page, b.x + b.w * 0.5f, b.y + b.h * 0.5f) == b.code, "a click finds its button");
			if(b.code > 0 && b.code < kTAB_BASE)
			{
				Decode(b.code, line, button);
				Check(cfg.find("UseVar(\"vrv.prefs.cell\"); Value(" + std::to_string(b.code) + ");") != std::string::npos, "a line's button lights as the keys pick it");
			}
		}
		// No two controls on one another (a unit between two buttons).
		std::vector<std::pair<std::string, Box>> all = drawn[0];
		all.insert(all.end(), drawn[page].begin(), drawn[page].end());
		for(size_t i = 0; i < all.size(); ++i)
			for(size_t k = i + 1; k < all.size(); ++k)
			{
				const bool buttons = all[i].second.code && all[k].second.code;
				if(Overlap(all[i].second, all[k].second, buttons ? 1 : 0)) { std::fprintf(stderr, "%s and %s\n", all[i].first.c_str(), all[k].first.c_str()); Check(false, "two controls overlap"); }
			}
	}
	for(int p = 0; p < kPAGES; ++p)
		Check(cfg.find(std::string("UseVar(\"vrv.prefs.page\"); Value(") + std::to_string(p) + ");") != std::string::npos &&
			commands["T" + std::to_string(p)] == "Cmd(\"vrv.prefs.press " + std::to_string(kTAB_BASE + p) + "\");", "a tab lights on its page and asks for it");
	for(int p = 0; p < kPARTS; ++p)
		Check(cfg.find("ColorGroup(\"VRVPREFSN" + std::to_string(p) + "\");") != std::string::npos && cfg.find("ColorGroup(\"VRVPREFSA" + std::to_string(p) + "\");") != std::string::npos,
			"a part's swatches now and after");
	// The main menu's copy (T-507, MenuCfg): each line's variable made with
	// its range and set with its twin, the file the same size whatever the
	// values, a page's controls inside its window and on none other, a
	// preset's colour lines, a page's Reset the game's values, the tabs and
	// Back, and the Ctrl+. key named on every page.
	{
		float game[kLINE_COUNT], low[kLINE_COUNT], high[kLINE_COUNT];
		for(int i = 0; i < kLINE_COUNT; ++i)
		{
			const Line &l = kLINES[i];
			game[i] = l.game; low[i] = l.low; high[i] = l.high;
			Check(MenuValue(l, MenuInt(l, l.low)) == l.low && MenuValue(l, MenuInt(l, l.high)) == l.high && MenuValue(l, MenuInt(l, l.game)) == l.game,
				"a line's values are the menu's integers and back");
		}
		low[LineOf("gameprefs.VisibilityMult")] = 0.55f;
		const std::string menu = MenuCfg(game, game, 0), wide = MenuCfg(low, game, -1), tall = MenuCfg(high, game, 13);
		for(int p=0;p<kPARTS;++p)Check(menu.find("CreateControl(\"VrvColourPreview"+std::to_string(p)+"\"")!=menu.npos,"main-menu HUD colours has every native swatch target");
		Check(menu.find("BevelSize(2)")==menu.npos&&menu.find("BevelSize(5)")==menu.npos,"menu buttons and frames have square corners");
		// Native VarSys: a value cannot also be the scope of another value.
		// Accepting "colour.mode" and "colour.mode.was" crashes the engine
		// before the shell can display the menu (owner startup log, T-512).
		const std::regex declaration("Create(?:Integer|String)\\(\"([^\"]+)\"");
		std::set<std::string> variables;
		for(auto it = std::sregex_iterator(menu.begin(), menu.end(), declaration); it != std::sregex_iterator(); ++it)
			Check(variables.insert((*it)[1].str()).second, "each menu variable is declared once");
		for(const auto &name : variables)
			for(size_t dot = name.find('.'); dot != std::string::npos; dot = name.find('.', dot + 1))
				Check(!variables.count(name.substr(0, dot)), "a scalar menu variable cannot own another variable");
		Check(argc == 5, "the shipped first-launch settings file is supplied");
		std::ifstream shipped(argv[2], std::ios::binary);
		const std::string shippedMenu((std::istreambuf_iterator<char>(shipped)), std::istreambuf_iterator<char>());
		Check(shipped.is_open() && shippedMenu == menu, "the shipped menu is generated from the current Ctrl+. settings tables");
		Check(menu.size() == wide.size() && menu.size() == tall.size(), "the file keeps its size whatever the values");
		Check(MenuMark() > 0 && MenuMark() < 1000000 && menu.find(MenuSet(kMENU_MADE, MenuMark())) != std::string::npos, "the file names its table");
		Check(wide.find(MenuSet(MenuVar(LineOf("gameprefs.VisibilityMult")), 55)) != std::string::npos &&
			wide.find(MenuSet(MenuWas(LineOf("gameprefs.VisibilityMult")), 55)) != std::string::npos && wide.find(MenuSet(MenuVar(LineOf("colour.hue")), -180)) != std::string::npos,
			"a share in hundredths, a variable and its twin set alike");
		Check(menu.find(MenuSet(MenuVar(0), 0)) != std::string::npos && wide.find(MenuSet(MenuVar(0), -1)) != std::string::npos && wide.find(MenuWas(0)) == std::string::npos,
			"the preset lit, none for the player's own, no twin");
		for(int i = 0; i < kLINE_COUNT; ++i)
		{
			const Line &l = kLINES[i];
			const std::string var = MenuVar(i);
			// T-842: the per-weapon decal editor is in play only; no variable of its in the menu.
			if(!InMenu(l)) { Check(menu.find(var) == std::string::npos && menu.find(MenuWas(i)) == std::string::npos, "a line the menu leaves out has no variable there"); continue; }
			const int bottom = IsPreset(l) ? -1 : MenuInt(l, l.low);
			Check(menu.find("CreateInteger(\"" + var + "\", " + std::to_string(bottom) + ");\r\n\tSetIntegerRange(\"" + var + "\", " + std::to_string(bottom) + ", " +
				std::to_string(MenuInt(l, l.high)) + ");") != std::string::npos, "a line's variable made with its range");
			Check(IsPreset(l) || (menu.find("CreateInteger(\"" + MenuWas(i) + "\"") != std::string::npos && menu.find(MenuSet(MenuWas(i), MenuInt(l, l.game))) != std::string::npos),
				"a line's twin made and set");
			Check(menu.find(std::string("Text(\"") + l.label + "\");") != std::string::npos, "a line's name");
			if(l.kind == kNUMBER) Check(menu.find("\"SLIDER\"") != std::string::npos && menu.find("UseVar(\"" + var + "\"); }") != std::string::npos, "a number's slider");
			else
				for(int b = 0; b < kSETS[l.set].count; ++b)
					Check(menu.find("UseVar(\"" + var + "\"); Value(" + std::to_string(static_cast<int>(kSETS[l.set].values[b])) + ");") != std::string::npos, "a choice's radio buttons");
		}
		const std::regex menuControl("CreateControl\\(\"([A-Za-z0-9]+)\", \"(BUTTON|STATIC|SLIDER)\"\\) \\{ (ColorGroup\\(\"LISTBOX\"\\); )?Position\\((-?\\d+), (-?\\d+)\\); Size\\((\\d+), (\\d+)\\);( Font\\(\"[A-Za-z]+\"\\);)?( BorderSize\\((\\d+)\\);)?");
		const std::regex menuEvent("OnEvent\\(\"([A-Za-z0-9]+)\"\\) \\{ ?([^}]*) \\}");
		for(int page = 1; page < kPAGES; ++page)
		{
			const size_t start = menu.find(std::string("CreateControl(\"") + kMENU_WINDOWS[page] + "\", \"WINDOW\")");
			const size_t end = page + 1 < kPAGES ? menu.find(std::string("CreateControl(\"") + kMENU_WINDOWS[page + 1] + "\", \"WINDOW\")") : menu.find("Cmd(\"iface.deactivate");
			Check(start != std::string::npos && end != std::string::npos && start < end, "a page's window");
			const std::string text = menu.substr(start, end - start);
			Check(text.find(std::string("Title(\"") + kMENU_TITLES[page] + "\");") != std::string::npos && std::string(kMENU_TITLES[page]).find("Ctrl+.") != std::string::npos &&
				std::string(kMENU_NOTES[page][2]).find("Ctrl+.") != std::string::npos, "a page names the Ctrl+. key");
			std::map<std::string, std::string> menuCommands;
			for(auto it = std::sregex_iterator(text.begin(), text.end(), menuEvent); it != std::sregex_iterator(); ++it) menuCommands[(*it)[1]] = (*it)[2];
			std::vector<std::pair<std::string, Box>> menuDrawn;
			for(auto it = std::sregex_iterator(text.begin(), text.end(), menuControl); it != std::sregex_iterator(); ++it)
			{
				const auto &m = *it;
				const int border = m[9].matched ? std::stoi(m[10]) : 0;
				const Box b = { std::stoi(m[4]) - border, std::stoi(m[5]) - border, std::stoi(m[6]) + 2 * border, std::stoi(m[7]) + 2 * border, m[2] == "STATIC" ? 0 : 1 };
				Check(m[2] == "STATIC" || border == (m[2] == "BUTTON" ? kMENU_BUTTON_BORDER : 3), "a button's or slider's border");
				Check(b.x >= 0 && b.y >= 0 && b.x + b.w <= kMENU_W && b.y + b.h <= kMENU_H, "a control lies inside the page");
				menuDrawn.push_back({ m[1], b });
			}
			int lines = 0;
			for(const Line &l : kLINES) if(l.page == page && InMenu(l)) lines += 1 + (l.kind == kNUMBER ? 2 : kSETS[l.set].count);
			Check(static_cast<int>(menuDrawn.size()) == lines + 3 + 1 + (kPAGES - 1) + 1 + (page==1?2+2*kPARTS+2*kPALETTE_SLOTS:0), "every control of the page, including preview and five save/load pairs, read");
			for(size_t i = 0; i < menuDrawn.size(); ++i)
				for(size_t k = i + 1; k < menuDrawn.size(); ++k)
				{
					const bool buttons = menuDrawn[i].second.code && menuDrawn[k].second.code;
					if(Overlap(menuDrawn[i].second, menuDrawn[k].second, buttons ? 1 : 0)) { std::fprintf(stderr, "%s and %s\n", menuDrawn[i].first.c_str(), menuDrawn[k].first.c_str()); Check(false, "two controls of the main menu's page overlap"); }
				}
			for(int i = 0; i < kLINE_COUNT; ++i)
				if(kLINES[i].page == page && InMenu(kLINES[i]))
					Check(menuCommands["Reset"].find("Cmd(\"" + MenuVar(i) + " " + std::to_string(IsPreset(kLINES[i]) ? 0 : MenuInt(kLINES[i], game[i])) + "\");") != std::string::npos,
						"the page's Reset gives its lines the game's values");
				else Check(menuCommands["Reset"].find(MenuVar(i) + " ") == std::string::npos, "the page's Reset leaves the other pages");
			for(int p = 1; p < kPAGES; ++p)
				Check(text.find(std::string("UseVar(\"") + kMENU_PAGE + "\"); Value(" + std::to_string(p) + "); NotifyParent(\"Button::Select\", \"T" + std::to_string(p) + "\");") != std::string::npos &&
					menuCommands["T" + std::to_string(p)] == MenuGo(page, p) && MenuGo(page, p).find(std::string("FadeIn(\"|") + kMENU_WINDOWS[p] + "\");") != std::string::npos,
					"a tab lights on its page and shows it");
			Check(menuCommands["Back"] == MenuGo(page, 0) && MenuGo(page, 0).find("FadeIn(\"|VrvShellPlay\");") != std::string::npos, "Back shows the Play page");
			if(page == 1)
				for(int p = 0; p < 14; ++p)
				{
					const Look k = PresetLook(p, Look{});
					const std::string set = menuCommands["L0B" + std::to_string(p)];
					Check(set.find("Cmd(\"" + MenuVar(LineOf("colour.hue")) + " " + std::to_string(Wrapped(k.hue)) + "\");") != std::string::npos &&
						set.find("Cmd(\"" + MenuVar(LineOf("colour.brightness")) + " " + std::to_string(k.brightness) + "\");") != std::string::npos &&
						set.find("colour.command") == std::string::npos, "a preset sets the colour lines, its parts aside");
				}
		}
		for(int page = 1; page < kPAGES; ++page) Check(menu.find(std::string("Cmd(\"iface.deactivate ") + kMENU_WINDOWS[page] + "\");") != std::string::npos, "a page's window hidden until shown");
		int depth = 0;
		for(char c : menu) { depth += c == '{' ? 1 : c == '}' ? -1 : 0; Check(depth >= 0, "braces close in order"); }
		Check(depth == 0, "every brace closes");
	}
	std::printf("PASS: %d settings pages checks\n", checks);
	return 0;
}
