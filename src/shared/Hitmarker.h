#ifndef VRV_HITMARKER_H
#define VRV_HITMARKER_H
// The hitmarker (T-551): a short X around the reticle for damage the local
// player dealt. Three classes, as the owner asked: a hit that took health,
// a heavy one (more than 40 % of the victim's hull in one attack) and a kill.
// The game itself has no post-damage event (SetPreDamageCallback runs before
// armour and health are applied, and not every family of damage reaches it),
// so the mission DLL notes each hit as the engine is about to apply it and
// measures the loss from the victim's own hull on the next turn
// (HitmarkerHost.cpp): only a measured loss makes a mark, and a kill the
// engine reports (ObjectKilled) outranks it.
//
// Only the arithmetic and the pictures live here, in plain code, so that they
// are tested without the game (tools/tests/HitmarkerTests.cpp): which class a
// measured loss is, which mark outranks which, how long each shows, and the
// X's pixels and DDS. The host shows them through the interface's static
// controls, as the jet's and shield's bands (GaugeHud.h) are shown.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "HitmarkerStyle.h"
#include "HitmarkerSound.h"

namespace vrv { namespace hitmarker {

// A mark's class; the order is its priority (a kill over a heavy hit over a
// hit), so Worse() is a maximum.
enum Kind { kNONE = -1, kNORMAL = 0, kHEAVY = 1, kKILL = 2 };
static const int kKIND_COUNT = 3;

// A mark's colour choices (the settings page's buttons): white, amber, red
// and cyan.
struct Colour { int r, g, b; };
static const Colour kCOLOURS[8] = {
	{ 236, 236, 236 }, { 255, 190, 60 }, { 255, 62, 48 }, { 96, 220, 255 },
	{ 100, 255, 120 }, { 200, 120, 255 }, { 255, 130, 200 }, { 255, 230, 60 } };
static const char *const kCOLOUR_NAMES[8] = { "White", "Amber", "Red", "Cyan", "Green", "Purple", "Pink", "Yellow" };
static const int kCOLOUR_COUNT = 8;
// The Extractor has a class of its own in BZCC (CLASS_EXTRACTOR, Extractor.h):
// the Scion scrap maker. It is neither a building nor plain "other", so it
// gets the switch the owner asked for instead of riding another category.
enum TargetKind { kCOMBAT, kSERVICE, kPILOT, kBUILDING, kEXTRACTOR, kOTHER, kTARGET_COUNT };
static const char *const kTARGET_KEYS[kTARGET_COUNT] = {
	"hit.targets.combat", "hit.targets.service", "hit.targets.pilots", "hit.targets.buildings",
	"hit.targets.extractor", "hit.targets.other" };
inline TargetKind TargetOf(bool Person, bool Building, bool Craft, const char *Class)
{
	if(Person) return kPILOT;
	if(Class && !std::strcmp(Class, "CLASS_EXTRACTOR")) return kEXTRACTOR;
	if(Building) return kBUILDING;
	// T-635: at the death callback the craft flag can already be gone while the
	// class string is still readable. A service vehicle then must not fall into
	// "other", so the support classes are matched before the craft fallback.
	static const char *const support[] = { "CLASS_SCAVENGER", "CLASS_SCAVENGERH", "CLASS_SERVICE", "CLASS_SERVICEH",
		"CLASS_CONSTRUCTIONRIG", "CLASS_CONSTRUCTIONRIGT", "CLASS_RECYCLERVEHICLE", "CLASS_COMMVEHICLE", "CLASS_TUG" };
	if(Class) for(const char *name : support) if(!std::strcmp(Class,name)) return kSERVICE;
	if(!Craft) return kOTHER;
	return kCOMBAT;
}

// What a kill is. T-647: for all that dies with no pilot in it, buildings too, the
// flags are gone at the death callback (a mark on a dead craft must stay "other",
// above): it fell into "other", off by default, and the Killfeed never showed it.
inline TargetKind KillTarget(TargetKind Seen, const char *Class)
{
	if(Seen != kOTHER || !Class) return Seen;
	static const char *const buildings[] = { "CLASS_ARMORY", "CLASS_BARRACKS", "CLASS_BOMBERBAY", "CLASS_BUILDING", "CLASS_COMMBUNKER",
		"CLASS_COMMTOWER", "CLASS_DEPLOYBUILDING", "CLASS_DEPLOYBUILDINGH", "CLASS_FACTORY", "CLASS_I76BUILDING", "CLASS_JAMMER", "CLASS_PLANT",
		"CLASS_POWERED", "CLASS_RECYCLER", "CLASS_SHIELDTOWER", "CLASS_SILO", "CLASS_SPRAYBUILDING", "CLASS_SUPPLYDEPOT", "CLASS_TECHCENTER",
		"CLASS_TURRET" };
	for(const char *name : buildings) if(!std::strcmp(Class,name)) return kBUILDING;
	static const char *const combat[] = { "CLASS_APC", "CLASS_ARTILLERY", "CLASS_ASSAULTHOVER", "CLASS_ASSAULTTANK", "CLASS_BOMBER", "CLASS_CRAFT",
		"CLASS_HOVER", "CLASS_HOWITZER", "CLASS_MINELAYER", "CLASS_MORPHTANK", "CLASS_SAV", "CLASS_TRACKEDDEPLOYABLE", "CLASS_TRACKEDVEHICLE",
		"CLASS_TURRETTANK", "CLASS_WALKER", "CLASS_WINGMAN" };
	for(const char *name : combat) if(!std::strcmp(Class,name)) return kCOMBAT;
	return !std::strcmp(Class,"CLASS_PERSON") ? kPILOT : kOTHER;
}

// Scrap and powerups are picked up, not killed, whatever their flags say.
inline bool NeverKilled(const char *Class)
{
	return Class && (!std::strcmp(Class,"CLASS_SCRAP") || !std::strcmp(Class,"CLASS_POWERUP") || !std::strcmp(Class,"CLASS_SCRAPDEPOSIT"));
}

// The player's settings (VRV-prefs.txt, the Ctrl+. Hitmarkers page). Off
// until the player turns them on: a mark reveals damage they may not see.
struct Settings : Style
{
	bool enabled = false;
	bool sounds = false;
	int volume = 70;             // % of the game's own interface loudness
	bool targets[kTARGET_COUNT] = { true, true, true, true, true, true };
	Styles profiles;
	sound::Settings soundSettings;
};
inline const Style &ForWeapon(const Settings&s,WeaponKind category,const std::string&weapon={})
{
	const auto it=s.profiles.weapons.find(WeaponKey(weapon));
	if(it!=s.profiles.weapons.end() && it->second.custom)return it->second.style;
	const auto &p=s.profiles.categories[category];
	return p.custom?p.style:static_cast<const Style&>(s);
}
inline Settings WithStyle(Settings s,const Style&style) {static_cast<Style&>(s)=style;return s;}
// The settings' keys in VRV-prefs.txt (GamePrefs.h kLINES, the Ctrl+.
// Hitmarkers page) and their defaults.
static const char *const kKEY_ENABLED = "hit.enabled";
static const char *const kKEY_SIZE = "hit.size";
static const char *const kKEY_GAP = "hit.gap";
static const char *const kKEY_STROKE = "hit.stroke";
static const char *const kKEY_NORMAL = "hit.colour.normal";
static const char *const kKEY_HEAVY = "hit.colour.heavy";
static const char *const kKEY_KILL = "hit.colour.kill";
static const char *const kKEY_ANIMATE = "hit.animate";
static const char *const kKEY_SOUNDS = "hit.sounds";
static const char *const kKEY_VOLUME = "hit.volume";
static const char *const kKEY_PREVIEW = "hit.preview";

inline int ClampInt(int Value, int Low, int High) { return Value < Low ? Low : (Value > High ? High : Value); }
inline bool Same(const Settings &a, const Settings &b)
{
	for(int i=0;i<kTARGET_COUNT;++i) if(a.targets[i]!=b.targets[i]) return false;
	return SameStyle(a,b) && sound::Same(a.soundSettings,b.soundSettings) && SaveStyles(a,a.profiles)==SaveStyles(b,b.profiles) &&
		a.enabled == b.enabled && a.sounds == b.sounds && a.volume == b.volume;
}
inline Settings Clamped(Settings s)
{
	static_cast<Style&>(s)=ClampStyle(s);
	for(auto &p:s.profiles.categories)p.style=ClampStyle(p.style);
	for(auto &p:s.profiles.weapons)p.second.style=ClampStyle(p.second.style);
	s.volume = ClampInt(s.volume, 0, 100);
	s.soundSettings=sound::Clamped(s.soundSettings);
	return s;
}

// The class of a measured loss: a kill the engine reported; else a loss of
// more than 40 % of the hull (exactly 40 % is a normal hit); else a normal
// hit. None without a loss (armour or shield absorbed it, or a repair).
inline Kind Classify(long HpBefore, long HpAfter, long MaxHp, bool Killed)
{
	if(Killed) return kKILL;
	if((HpBefore <= 0) || (MaxHp <= 0)) return kNONE;
	const int64_t lost = (int64_t)HpBefore - HpAfter;
	if(lost <= 0) return kNONE;
	return ((lost * 100) > ((int64_t)MaxHp * 40)) ? kHEAVY : kNORMAL;
}

inline Kind Worse(Kind A, Kind B) { return (A > B) ? A : B; }

// One outstanding health interval per victim. Every PreDamage callback,
// including another attacker's or a repair, closes the preceding interval
// before recording its own. Never estimate per-shot damage from raw values.
struct DamageTracker
{
	struct Pending { int victim = 0; long before = 0, maximum = 0; WeaponKind category=UnknownWeapon;std::string weapon; };
	static const int kCAPACITY = 32;
	Pending pending[kCAPACITY];
	Kind best = kNONE;
	int confirmations = 0;
	WeaponKind category=UnknownWeapon;
	std::string weapon;
	void Confirm(Kind kind,WeaponKind source,const std::string&id) {
		if(kind>=best){best=kind;category=source;weapon=id;}++confirmations;
	}
	bool Contains(int victim) const
	{
		for(const auto &hit : pending) if(victim && hit.victim == victim) return true;
		return false;
	}

	void Resolve(int victim, long after, bool exists = true)
	{
		for(auto &hit : pending)
			if(victim && hit.victim == victim)
			{
				const Kind kind = exists ? Classify(hit.before, after, hit.maximum, false) : kNONE;
				if(kind != kNONE) Confirm(kind,hit.category,hit.weapon);
				hit = Pending();
				return;
			}
	}
	void Observe(int victim, long before, long maximum, bool eligible,WeaponKind source=UnknownWeapon,const std::string&id={})
	{
		Resolve(victim, before);
		if(!victim || !eligible) return;
		for(auto &hit : pending)
			if(!hit.victim) { hit = { victim, before, maximum, source, id }; return; }
		// Overflow drops this interval; it never overwrites another victim.
	}
	void Forget(int victim) { Resolve(victim, 0, false); }
	void Kill(int victim, bool eligible)
	{
		WeaponKind source=UnknownWeapon;std::string id;
		for(const auto&hit:pending)if(hit.victim==victim){source=hit.category;id=hit.weapon;break;}
		Forget(victim); // a foreign kill also invalidates our unresolved shot
		if(eligible) Confirm(kKILL,source,id);
	}
};

// Where the damage's source stands: the local player's own craft or person
// (the host keeps marks to local, unnetworked games), and a hostile victim.
inline bool Ours(bool OwnerIsLocalPlayer, bool VictimHostile) { return OwnerIsLocalPlayer && VictimHostile; }

// How long a mark shows and how it steps outward, in HUD units a step: a
// hit is a clean flash; a heavy hit and a kill step out, a kill farther.
static const int kDURATION_MS[kKIND_COUNT] = { 100, 150, 200 };
static const int kFRAMES[kKIND_COUNT] = { 1, 3, 3 };
static const int kSTEP_UNITS[kKIND_COUNT] = { 0, 1, 2 };
// The arms' length beyond the gap, in HUD units at 100 %.
static const int kARM_UNITS[kKIND_COUNT] = { 9, 12, 15 };

// The game draws a reticle sheet's frame 32 HUD units wide at the crosshair
// size's 100 % (CrosshairSize.h: 128 units of sheet, four frames a side).
static const int kRETICLE_UNITS = 32;
inline int ReticleHalfUnits(int Percent) { return (kRETICLE_UNITS * ClampInt(Percent, 50, 300) / 100) / 2; }

// The gap in HUD units at the HUD's scale (a unit is Scale pixels).
inline int GapUnits(const Settings &s, float Scale)
{
	if(s.gap <= 0) return 0;
	const float unit = (Scale > 0.0f) ? Scale : 1.0f;
	const int units = (int)((float)s.gap / unit + 0.5f);
	return (units < 1) ? 1 : units;
}
inline int ArmUnits(const Settings &s, Kind k) { return (s.length[k] * s.size + 50) / 100; }

// The X's box, a side in HUD units, from the reticle's half-width: the same
// for every class, so their controls lie on one another. Even, so it is a
// whole number of pixels at every HUD scale of the Options (0.5 steps).
inline int BoxSideUnits(const Settings &s, int ReticleHalf, float Scale)
{
	const int arm=(std::max)(ArmUnits(s,kNORMAL),(std::max)(ArmUnits(s,kHEAVY),ArmUnits(s,kKILL)));
	const float angle=s.angle*0.017453293f;
	const float turn=s.animation==Twist?s.amplitude*0.025f:0;
	float projection=(std::max)(fabsf(std::cos(angle)),fabsf(std::sin(angle)));
	if(turn>0)projection=1; // Include extrema crossed between sampled angles.
	const int reach = static_cast<int>(std::ceil((ReticleHalf+GapUnits(s,Scale)+arm+s.amplitude)*1.41421356f*projection))+s.amplitude+s.stroke;
	return 2 * (((reach + 1) / 2) * 2);
}
// The box at a scale, in pixels.
inline int BoxPixels(const Settings &s, int ReticleHalf, float Scale)
{
	const float scale = (Scale > 0.0f) ? Scale : 1.0f;
	return (int)((float)BoxSideUnits(s, ReticleHalf, scale) * scale + 0.5f);
}

// An uncompressed DDS, DX10 R8G8B8A8_UNORM_SRGB, one mip: the game shows
// its colours as they are (UNORM data it lifts as a 2.2 gamma, T-508).
inline std::string Dds(int W, int H, const std::vector<unsigned char> &Rgba)
{
	std::string bytes(148, '\0');
	unsigned value = 0;
	const auto put = [&](size_t At, unsigned Value) { memcpy(&bytes[At], &Value, 4); };
	memcpy(&bytes[0], "DDS ", 4);
	value = 124; put(4, value);
	value = 0x0000100F; put(8, value); // caps, height, width, pitch, pixel format
	value = (unsigned)H; put(12, value);
	value = (unsigned)W; put(16, value);
	value = (unsigned)W * 4; put(20, value);
	value = 1; put(28, value);
	value = 32; put(76, value);
	value = 4; put(80, value); // FourCC
	memcpy(&bytes[84], "DX10", 4);
	value = 0x1000; put(108, value); // texture
	value = 29; put(128, value);     // DXGI_FORMAT_R8G8B8A8_UNORM_SRGB
	value = 3; put(132, value);      // 2D
	value = 1; put(140, value);      // one image
	bytes.append((const char *)Rgba.data(), Rgba.size());
	return bytes;
}

// The X of class K, frame F (0 the first): its arms start at Inner pixels
// from the middle, a stroke of Thick pixels along their diagonals.
static const int kANIMATION_FRAMES=8;
static const int kFADE_LEVELS=8;
inline int FrameCount(const Style&s){return kANIMATION_FRAMES*((s.fadeIn || s.fadeOut)?kFADE_LEVELS:1);}
inline float Eased(float t,int easing) {
	t=std::clamp(t,0.0f,1.0f);
	if(easing==1)return 1-(1-t)*(1-t);
	if(easing==2)return t*t*(3-2*t);
	if(easing==3)return t+std::sin(t*6.2831853f)*(1-t)*0.18f;
	return t;
}
inline float FadeOpacity(const Style&s,float progress) {
	float alpha=1;
	if(s.fadeIn>0)alpha=(std::min)(alpha,Eased(progress*100/s.fadeIn,s.easing));
	if(s.fadeOut>0)alpha=(std::min)(alpha,Eased((1-progress)*100/s.fadeOut,s.easing));
	return std::clamp(alpha,0.0f,1.0f);
}
inline std::string XDds(const Settings &s, Kind k, int F, float Scale, int ReticleHalf)
{
	const int pixels = BoxPixels(s, ReticleHalf, Scale);
	if(pixels<=0)return {};
	// Extreme legal combinations must not allocate 24 multi-thousand-pixel
	// RGBA sheets. Keep the full control size and cap only raster resolution.
	const int side=(std::min)(pixels,FrameCount(s)>8?256:1024);
	const float scale = ((Scale > 0.0f) ? Scale : 1.0f)*static_cast<float>(side)/pixels;
	const int strokes = (s.stroke > 0) ? s.stroke : 1;
	const float thick = (float)strokes * scale;
	const int fade=F/kANIMATION_FRAMES;
	F%=kANIMATION_FRAMES;
	const float motion=Eased(F/static_cast<float>(kANIMATION_FRAMES-1),s.easing);
	const float phase=Eased(F/static_cast<float>(kANIMATION_FRAMES),s.easing)*6.2831853f*s.cycles;
	const float wave=std::sin(phase);
	float offset=0,angle=s.angle*0.017453293f;
	if(s.animate) {
		if(s.animation==Step)offset=s.amplitude*motion;
		else if(s.animation==Pulse)offset=s.amplitude*(1-wave)*0.5f;
		else if(s.animation==Contract)offset=s.amplitude*(1-motion);
		else if(s.animation==Twist)angle+=wave*s.amplitude*0.025f;
	}
	const float inner = (float)(ReticleHalf + GapUnits(s, Scale) + offset) * scale;
	const float arm = (float)ArmUnits(s, k) * scale;
	const Colour c = kCOLOURS[ClampInt(s.colour[k], 0, kCOLOUR_COUNT - 1)];
	std::vector<unsigned char> rgba((size_t)side * side * 4, 0);
	const float middle = (float)(side - 1) * 0.5f;
	// Keep the inner ends fixed. Flutter bends only the outer portion, so
	// repeated hits animate the tips without shaking the aiming point.
	const float vx=std::cos(angle),vy=std::sin(angle),diagonal=1.41421356f;
	for(int y = 0; y < side; ++y)
		for(int x = 0; x < side; ++x)
		{
			const float dx = fabsf((float)x - middle), dy = fabsf((float)y - middle);
			const float along=(dx*vx+dy*vy)/diagonal;
			if((along < inner-0.5f) || (along > inner+arm+0.5f))continue;
			const float progress=std::clamp((along-inner)/(std::max)(arm,1.0f),0.0f,1.0f);
			const float tip=std::clamp((progress-s.tipStart*0.01f)/(1-s.tipStart*0.01f),0.0f,1.0f);
			const float bend=s.animate && s.animation==Flutter?wave*s.amplitude*scale*tip*tip:0;
			if(fabsf(-dx*vy+dy*vx-bend)>thick*0.5f)continue;
			unsigned char *pixel = &rgba[((size_t)y * side + x) * 4];
			pixel[0] = (unsigned char)c.r;
			pixel[1] = (unsigned char)c.g;
			pixel[2] = (unsigned char)c.b;
			pixel[3] = (unsigned char)(255*s.opacity/100*(kFADE_LEVELS-1-fade)/(kFADE_LEVELS-1));
		}
	return Dds(side, side, rgba);
}

// A frame's texture name and the control it shows in.
inline std::string FrameTexture(Kind k, int F)
{
	char name[64];
	snprintf(name, sizeof(name), "vrv_hitmark_%c%d", (k == kKILL) ? 'k' : (k == kHEAVY) ? 'h' : 'n', F);
	return name;
}
inline std::string FrameControl(Kind k, int F)
{
	char name[16];
	snprintf(name, sizeof(name), "%c%d", (k == kKILL) ? 'K' : (k == kHEAVY) ? 'H' : 'N', F);
	return name;
}
inline std::string TexturePrefix(const Settings&s,float scale,int half,const std::string&root)
{
	// Content identity also survives mission restarts (generation starts at
	// zero again while the engine's texture cache can survive the mission).
	uint32_t hash=2166136261u;
	for(const auto&f:StyleFields){hash^=static_cast<uint32_t>(StyleValue(s,f.key));hash*=16777619u;}
	hash^=static_cast<uint32_t>(scale*100);hash*=16777619u;hash^=static_cast<uint32_t>(half);
	return root+"_"+std::to_string(hash)+"_";
}

// The mission's files: the interface file (Root's window, a control a frame
// of each class, all of them in its box) and each frame's texture. Written
// by the mission DLL for the HUD scale and the reticle this mission draws.
inline std::map<std::string, std::string> Files(const Settings &SettingsIn, float Scale, int ReticleHalf,
	const std::string &Root = "VrvHitmark", const std::string &Cfg = "vrv_hitmark.cfg", int DisplaySide = 0)
{
	const Settings s = Clamped(SettingsIn);
	std::map<std::string, std::string> files;
	char line[512];
	const int natural = BoxSideUnits(s, ReticleHalf, Scale);
	const int side = DisplaySide>0?(std::min)(natural,DisplaySide):natural;
	int n = snprintf(line, sizeof(line), "// VRV: the hitmarker (Hitmarker.h, T-551), written by the mission DLL\r\n"
		"// for the HUD scale %.2f and a reticle %d units wide.\r\n"
		"CreateControl(\"%s\", \"STATIC\")\r\n{\r\n\tGeometry(\"LEFT\", \"TOP\");\r\n\tPosition(0, 0);\r\n"
		"\tSize(%d, %d);\r\n\tStyle(\"TRANSPARENT\");\r\n", Scale, ReticleHalf * 2, Root.c_str(), side, side);
	std::string cfg(line, (n > 0) ? (size_t)n : 0);
	for(int k = 0; k < kKIND_COUNT; ++k)
		for(int f = 0; f < FrameCount(s); ++f)
		{
			// The engine retains texture objects after a stream is replaced.
			// A generation-specific name makes colour/geometry edits visible.
			const std::string texture = TexturePrefix(s,Scale,ReticleHalf,Root)+FrameTexture((Kind)k, f);
			files[texture + ".dds"] = XDds(s, (Kind)k, f, Scale, ReticleHalf);
			n = snprintf(line, sizeof(line), "\tCreateControl(\"%s\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(0, 0); Size(%d, %d); Image(\"%s.tga\"); }\r\n",
				FrameControl((Kind)k, f).c_str(), side, side, texture.c_str());
			cfg.append(line, (n > 0) ? (size_t)n : 0);
		}
	cfg += "}\r\n";
	// Explicitly deactivate all child controls after creation. In particular,
	// the last (red kill) frame must never remain behind a normal frame.
	for(int k=0;k<kKIND_COUNT;++k)for(int f=0;f<FrameCount(s);++f)
		cfg+="Cmd(\"iface.deactivate |"+Root+"."+FrameControl((Kind)k,f)+"\");\r\n";
	cfg+="Cmd(\"iface.deactivate |"+Root+"\");\r\n";
	files[Cfg] = cfg;
	return files;
}

// What shows now: the class and the moment it started.
struct Timeline
{
	Kind kind = kNONE;
	double start = 0.0;
	double motion = 0.0;
	unsigned repeats=0;
};
// A newer mark shows unless a better one is still up (a kill is not cut
// short by a hit; a kill or a heavy hit replaces a hit at once). The same
// class refreshes its own mark rather than stacking another.
inline bool Accept(Kind Now, Kind Next)
{
	if(Next == kNONE) return false;
	if(Now == kNONE) return true;
	if(Next > Now) return true;
	return Next == Now;
}
// The frame showing at Now (seconds); false once the mark is over.
inline bool FrameAt(const Timeline &t, double Now, bool Animate, int &Frame)
{
	if(t.kind == kNONE) return false;
	const double length = kDURATION_MS[t.kind] / 1000.0;
	const double gone = Now - t.start;
	if((gone < 0.0) || (gone >= length)) return false;
	if(!Animate) { Frame = 0; return true; }
	const int frames = kFRAMES[t.kind];
	Frame = (int)(gone * frames / length);
	if(Frame >= frames) Frame = frames - 1;
	return true;
}
inline void Trigger(Timeline &t, Kind k, double Now)
{
	if(t.kind==k && Now>=t.start && Now-t.start<=0.6)++t.repeats;
	else {t.motion=Now;t.repeats=0;}
	t.kind = k;
	t.start = Now;
}
inline bool FrameAt(const Timeline&t,double now,const Style&s,int&frame)
{
	if(t.kind==kNONE || now<t.start || now-t.start>=kDURATION_MS[t.kind]*s.duration/100000.0)return false;
	frame=0;
	const double elapsed=(s.retrigger?now-t.motion:now-t.start)*s.speed/100.0;
	if(s.animate)frame=static_cast<int>(elapsed/0.035)%kANIMATION_FRAMES;
	// At the game's 10 Hz turn rate, each confirmed hit must move a tip
	// even when every render lands at the start of a refreshed flash.
	if(s.animate && s.retrigger)frame=(frame+static_cast<int>(t.repeats*3))%kANIMATION_FRAMES;
	const float progress=static_cast<float>((now-t.start)/(kDURATION_MS[t.kind]*s.duration/100000.0));
	const int opacity=static_cast<int>(FadeOpacity(s,progress)*(kFADE_LEVELS-1)+0.5f);
	frame+=(kFADE_LEVELS-1-opacity)*kANIMATION_FRAMES;
	return true;
}

// The sound of a class (its event's id; the host looks for <id>.wav among
// the game's data and stays silent when it is not there).
inline const char *SoundId(Kind k) { return (k == kKILL) ? "hit_kill" : (k == kHEAVY) ? "hit_crit" : "hit_mark"; }
inline std::string SoundFile(Kind k) { return std::string(SoundId(k)) + ".wav"; }

// How loud a class sounds at the player's volume (percent), of the game's
// own interface loudness; never silent for a class that has a file.
inline float Volume(Kind k, int Percent)
{
	const float loud = (k == kKILL) ? 0.9f : (k == kHEAVY) ? 0.8f : 0.6f;
	const int percent = ClampInt(Percent, 0, 100);
	return loud * (float)percent * 0.01f;
}
// A hit's own sound within this many seconds of the last one is dropped (a
// rapid-fire weapon is one stream of marks, not a stream of clicks); a kill
// or heavy hit is never dropped for a lower one.
static const double kSOUND_REPEAT = 0.06;

} }
#endif
