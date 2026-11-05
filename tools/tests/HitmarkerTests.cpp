// The hitmarker without the game (Hitmarker.h, T-551): which class a
// measured loss of a victim's hull is, which mark outranks which, how long
// it shows, and the X's pictures: its box, its arms clear of the reticle,
// hard texels in the class's colour, and the DDS the interface takes.
#include "Hitmarker.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace vrv::hitmarker;

static int checks = 0;
static void Check(bool ok, const char *text) { ++checks; if(!ok) { fprintf(stderr, "FAIL: %s\n", text); exit(1); } }

// A DDS's header (Hitmarker.h Dds: DX10, RGBA, one mip) and its pixels.
struct Sheet { int w = 0, h = 0; unsigned dxgi = 0; std::vector<unsigned char> rgba; };
static bool ReadSheet(const std::string &bytes, Sheet &out)
{
	out = Sheet();
	if(bytes.size() < 148 || memcmp(bytes.data(), "DDS ", 4)) return false;
	unsigned head[32] = {};
	memcpy(head, bytes.data(), 128);
	if(head[1] != 124 || memcmp(bytes.data() + 84, "DX10", 4)) return false;
	out.h = (int)head[3];
	out.w = (int)head[4];
	memcpy(&out.dxgi, bytes.data() + 128, 4);
	const size_t need = (size_t)out.w * out.h * 4;
	if(bytes.size() != 148 + need) return false;
	out.rgba.assign(bytes.begin() + 148, bytes.end());
	return true;
}
static bool Pixel(const Sheet &d, int x, int y, unsigned char r, unsigned char g, unsigned char b)
{
	const unsigned char *p = &d.rgba[((size_t)y * d.w + x) * 4];
	return p[0] == r && p[1] == g && p[2] == b && p[3] == 255;
}
static bool Clear(const Sheet &d, int x, int y) { return d.rgba[((size_t)y * d.w + x) * 4 + 3] == 0; }
static int Opaque(const Sheet &d)
{
	int n = 0;
	for(size_t i = 0; i < d.rgba.size(); i += 4) if(d.rgba[i + 3]) ++n;
	return n;
}

int main()
{
	// ---- The class of a measured loss -------------------------------------
	Check(Classify(100, 90, 100, false) == kNORMAL, "a tenth of the hull is a hit");
	Check(Classify(100, 60, 100, false) == kNORMAL, "exactly 40 % is a hit");
	Check(Classify(100, 59, 100, false) == kHEAVY, "more than 40 % is a heavy hit");
	Check(Classify(100, 100, 100, false) == kNONE, "no loss, no mark");
	Check(Classify(100, 120, 100, false) == kNONE, "a repair is no mark");
	Check(Classify(100, 0, 100, true) == kKILL, "a kill outranks the loss");
	Check(Classify(100, 100, 100, true) == kKILL, "a kill without a measured loss still is one");
	Check(Classify(0, 0, 0, false) == kNONE, "no hull, no mark");
	Check(Classify(100, 0, 0, false) == kNONE, "no maximum hull, no mark");
	Check(Classify(10, 3, 10, false) == kHEAVY, "small hulls divide the same way");
	Check(Classify(1000, 599, 1000, false) == kHEAVY, "401 of 1000 is heavy");
	Check(Classify(2000000000L, 1100000000L, 2000000000L, false) == kHEAVY, "large hull arithmetic cannot overflow x86 long");

	// Regression: raw proportional shares masked large early hits and stole
	// another attacker's damage. Resolve each observed interval independently.
	DamageTracker damage;
	damage.Observe(1, 1000, 1000, true);
	damage.Observe(1, 500, 1000, true);
	damage.Resolve(1, 490);
	Check(damage.best == kHEAVY && damage.confirmations == 2, "500 then 10 damage preserves the first heavy hit");
	damage = DamageTracker();
	damage.Observe(1, 1000, 1000, true);
	damage.Observe(1, 750, 1000, true);
	damage.Resolve(1, 500);
	Check(damage.best == kNORMAL && damage.confirmations == 2, "two 25 percent hits never accumulate into heavy");
	damage = DamageTracker();
	damage.Observe(1, 1000, 1000, true);
	damage.Observe(1, 1000, 1000, false);
	damage.Resolve(1, 400);
	Check(damage.best == kNONE, "absorbed local shot cannot steal a foreign 60 percent hit");
	damage.Observe(1, 400, 1000, true);
	damage.Observe(1, 350, 1000, false);
	damage.Resolve(1, 800);
	Check(damage.best == kNORMAL && damage.confirmations == 1, "repair boundary preserves only prior measured damage");
	damage = DamageTracker();
	damage.Observe(1, 1000, 1000, true);
	damage.Kill(1, true);
	damage.Resolve(1, 0);
	Check(damage.best == kKILL && damage.confirmations == 1, "kill replaces unresolved damage with one confirmation");
	damage = DamageTracker();
	damage.Observe(1, 1000, 1000, true);
	damage.Kill(1, false);
	damage.Resolve(1, 0);
	Check(damage.best == kNONE, "foreign killer invalidates unresolved local damage");
	damage.Observe(1, 1000, 1000, true);
	damage.Forget(1);
	damage.Resolve(1, 100);
	Check(damage.best == kNONE && !damage.Contains(1), "deleted or reused handle cannot inherit an earlier shot");
	damage.Observe(1, 1000, 1000, true);
	damage.Resolve(1, 0, false);
	Check(damage.best == kNONE, "despawn without confirmed kill is not a hit");
	damage = DamageTracker();
	damage.Observe(1, 1000, 1000, true);
	damage.Observe(2, 1000, 1000, true);
	damage.Resolve(1, 900);
	damage.Resolve(2, 590);
	Check(damage.best == kHEAVY && damage.confirmations == 2, "separate splash victims retain separate health measurements");
	damage = DamageTracker();
	for(int i = 1; i <= DamageTracker::kCAPACITY + 1; ++i) damage.Observe(i, 1000, 1000, true);
	Check(damage.Contains(1) && !damage.Contains(DamageTracker::kCAPACITY + 1), "bounded overflow drops new evidence without replacing another target");
	damage = DamageTracker();
	Check(damage.best == kNONE && !damage.Contains(1), "load resets evidence and presentation result");

	// ---- Priority and the mark on screen ----------------------------------
	Check(Worse(kNORMAL, kNORMAL) == kNORMAL, "a class is its own worse");
	Check(Worse(kNORMAL, kHEAVY) == kHEAVY && Worse(kKILL, kHEAVY) == kKILL, "a kill is the worst");
	Check(!Accept(kKILL, kNORMAL) && !Accept(kKILL, kHEAVY), "a kill's mark is not cut short");
	Check(Accept(kNORMAL, kKILL) && Accept(kNORMAL, kHEAVY), "a hit yields to a heavy hit or a kill");
	Check(Accept(kHEAVY, kKILL) && !Accept(kHEAVY, kNORMAL), "a heavy hit yields to a kill only");
	Check(Accept(kNORMAL, kNORMAL), "a hit refreshes its own mark");
	Check(!Accept(kNONE, kNONE) && Accept(kNONE, kNORMAL), "nothing shows without a class");

	Timeline t;
	int frame = -1;
	Check(!FrameAt(t, 10.0, true, frame), "an empty timeline shows nothing");
	Trigger(t, kNORMAL, 10.0);
	Check(FrameAt(t, 10.0, true, frame) && frame == 0, "a hit shows at once");
	Check(FrameAt(t, 10.099, true, frame) && frame == 0, "a hit holds its frame");
	Check(!FrameAt(t, 10.11, true, frame), "a hit is over at 100 ms");
	Trigger(t, kHEAVY, 20.0);
	Check(FrameAt(t, 20.0, true, frame) && frame == 0, "a heavy hit's first frame");
	Check(FrameAt(t, 20.06, true, frame) && frame == 1, "a heavy hit steps out");
	Check(FrameAt(t, 20.12, true, frame) && frame == 2, "a heavy hit's last frame");
	Check(!FrameAt(t, 20.16, true, frame), "a heavy hit is over at 150 ms");
	Trigger(t, kKILL, 30.0);
	Check(FrameAt(t, 30.12, true, frame) && frame == 1, "a kill steps out too");
	Check(!FrameAt(t, 30.21, true, frame), "a kill is over at 200 ms");
	Check(FrameAt(t, 30.199, false, frame) && frame == 0, "a static mark holds one frame");
	for(int kind=0;kind<kKIND_COUNT;++kind) {
		Trigger(t,static_cast<Kind>(kind),40.0);
		Check(FrameAt(t,40.01,false,frame) && frame==0,"animation off uses a single static frame");
		Check(!FrameAt(t,40.0+kDURATION_MS[kind]/1000.0+0.001,false,frame),
			"animation off still expires every class at its normal duration");
		Check(!FrameAt(t,39.0,false,frame),"static mark cannot survive a reversed timeline");
	}

	// ---- The box and the pixels -------------------------------------------
	Settings s;
	Check(TargetOf(true,false,false,"CLASS_PERSON")==kPILOT,"pilots have their own target category");
	Check(TargetOf(false,true,true,"CLASS_RECYCLER")==kBUILDING,"deployed buildings do not inherit the craft category");
	Check(TargetOf(false,false,true,"CLASS_EXTRACTOR")==kEXTRACTOR,"the Scion Extractor has its own target switch");
	for(const char *cls : {"CLASS_SCAVENGER","CLASS_SERVICEH","CLASS_CONSTRUCTIONRIGT","CLASS_RECYCLERVEHICLE","CLASS_COMMVEHICLE","CLASS_TUG"})
		Check(TargetOf(false,false,true,cls)==kSERVICE,"service vehicles share a separate category across races");
	Check(TargetOf(false,false,true,"CLASS_HOVER")==kCOMBAT,"remaining combat craft include tanks and scouts");
	for(const char *cls : { "CLASS_RECYCLER", "CLASS_FACTORY", "CLASS_PLANT", "CLASS_COMMTOWER", "CLASS_TURRET", "CLASS_ARMORY", "CLASS_BARRACKS", "CLASS_SUPPLYDEPOT", "CLASS_JAMMER", "CLASS_COMMBUNKER", "CLASS_BOMBERBAY" })
		Check(KillTarget(TargetOf(false,false,false,cls),cls)==kBUILDING,"T-647: a building whose flags are gone at its death is a building's kill");
	for(const char *cls : { "CLASS_WINGMAN", "CLASS_MORPHTANK", "CLASS_TURRETTANK", "CLASS_ASSAULTTANK", "CLASS_WALKER", "CLASS_APC", "CLASS_ARTILLERY", "CLASS_MINELAYER", "CLASS_BOMBER" })
		Check(KillTarget(TargetOf(false,false,false,cls),cls)==kCOMBAT,"T-647: a combat craft whose flags are gone at its death is a combat kill");
	Check(KillTarget(kOTHER,"CLASS_SIGN")==kOTHER&&KillTarget(kOTHER,nullptr)==kOTHER&&KillTarget(kSERVICE,"CLASS_RECYCLER")==kSERVICE,"what is neither stays other, and a known kind stays what it is");
	Check(NeverKilled("CLASS_SCRAP")&&NeverKilled("CLASS_POWERUP")&&NeverKilled("CLASS_SCRAPDEPOSIT")&&!NeverKilled("CLASS_PLANT")&&!NeverKilled(nullptr),"scrap and powerups are picked up, not killed");
	Check(TargetOf(false,false,false,nullptr)==kOTHER,"other damageable objects have a separate switch");
	// T-635: the death callback can already report craft=0 for a service truck.
	for(const char *cls : {"CLASS_SERVICE","CLASS_SERVICEH","CLASS_SCAVENGER","CLASS_CONSTRUCTIONRIG"})
		Check(TargetOf(false,false,false,cls)==kSERVICE,"a service truck without a live craft flag is still a service target");
	Check(TargetOf(false,false,false,"CLASS_HOVER")==kOTHER,"a dead combat craft does not become a combat target on the class alone");
	for(int i=0;i<kTARGET_COUNT;++i) Check(s.targets[i],"all target categories stay on by default");
	Settings filtered=s;filtered.targets[kPILOT]=false;
	Check(!Same(s,filtered),"a changed target filter is a real settings change");
	Check(Clamped([] { Settings c; c.size = 999; c.gap = -3; c.stroke = 9; c.colour[0] = 7; c.volume = -1; return c; }()).size == 300, "size is kept to 300 %");
	Check(Clamped([] { Settings c; c.stroke = 9; return c; }()).stroke == 8, "stroke is kept to 8");
	Check(Clamped([] { Settings c; c.colour[2] = 9; return c; }()).colour[2] == kCOLOUR_COUNT - 1, "a colour is one of the choices");
	Check(ReticleHalfUnits(100) == 16 && ReticleHalfUnits(200) == 32 && ReticleHalfUnits(50) == 8, "the reticle's half in units");
	Check(GapUnits([]{ Settings c; c.gap = 4; return c; }(), 2.0f) == 2, "4 px of gap at 2 px a unit");
	Check(GapUnits([]{ Settings c; c.gap = 4; return c; }(), 1.0f) == 4, "4 px of gap at 1 px a unit");
	Check(GapUnits([]{ Settings c; c.gap = 1; return c; }(), 2.0f) == 1, "a gap is never less than a unit");
	Check(GapUnits([]{ Settings c; c.gap = 0; return c; }(), 2.0f) == 0, "no gap, none");

	const int half = ReticleHalfUnits(100);
	const int side = BoxSideUnits(s, half, 2.0f);
	Check(side % 2 == 0, "the box is an even number of units");
	Check(BoxPixels(s, half, 2.0f) == side * 2, "the box is whole pixels at 2.0");
	Check(BoxPixels(s, half, 1.5f) % 3 == 0, "the box is whole pixels at 1.5");
	Check(BoxPixels(s, half, 2.5f) == (int)(side * 2.5f + 0.5f), "the box is whole pixels at 2.5");
	Check(ArmUnits(s, kNORMAL) == 9 && ArmUnits(s, kHEAVY) == 12 && ArmUnits(s, kKILL) == 15, "the arms grow by class");
	Check(ArmUnits([]{ Settings c; c.size = 200; return c; }(), kNORMAL) == 18, "the size scales the arms");

	Sheet normal;
	Check(ReadSheet(XDds(s, kNORMAL, 0, 2.0f, half), normal), "the hit's texture is a DX10 DDS");
	Check(normal.dxgi == 29 && normal.w == BoxPixels(s, half, 2.0f) && normal.h == normal.w, "the hit's texture is the box, sRGB");
	const int middle = (normal.w - 1) / 2;
	Check(Clear(normal, middle, middle), "the middle is clear: the reticle shows through");
	// The arms start at the gap: a pixel on the diagonal inside it is clear.
	const int inner = (half + GapUnits(s, 2.0f)) * 2;
	Check(Clear(normal, middle + inner / 2, middle + inner / 2), "inside the gap nothing shows");
	Check(Pixel(normal, middle + inner + 4, middle + inner + 4, 236, 236, 236), "the arm is the colour chosen");
	Check(Clear(normal, middle + (inner + ArmUnits(s, kNORMAL) * 2) + 4, middle + (inner + ArmUnits(s, kNORMAL) * 2) + 4), "the arm ends");
	Sheet amber;
	Settings heavy = s; heavy.colour[1] = 1;
	Check(ReadSheet(XDds(heavy, kHEAVY, 0, 2.0f, half), amber), "the heavy hit's texture");
	Check(Pixel(amber, middle + inner + 5, middle + inner + 5, 255, 190, 60), "the heavy hit's own colour");
	Sheet thick;
	Settings strokes = s; strokes.stroke = 3;
	Check(ReadSheet(XDds(strokes, kNORMAL, 0, 2.0f, half), thick) && Opaque(thick) > Opaque(normal), "a thicker stroke is more texels");
	Sheet wide;
	Settings bigger = s; bigger.size = 200;
	Check(ReadSheet(XDds(bigger, kNORMAL, 0, 2.0f, half), wide) && wide.w > normal.w && Opaque(wide) > Opaque(normal), "a bigger size is a bigger X");
	Sheet kill2;
	Settings expansion=s;expansion.animation=Step;expansion.amplitude=6;
	Check(ReadSheet(XDds(expansion, kKILL, 7, 2.0f, half), kill2), "expansion frames have a valid texture");
	Check(XDds(s,kNORMAL,0,2.0f,half)!=XDds(s,kNORMAL,2,2.0f,half),"normal tip flutter changes the actual pixels");
	Settings horizontal=s;horizontal.angle=0;horizontal.length[0]=64;
	Sheet rotated;Check(ReadSheet(XDds(horizontal,kNORMAL,0,2.0f,half),rotated),"horizontal maximum-length arms have a valid texture");
	const int reach=(int)((half+GapUnits(horizontal,2.0f)+ArmUnits(horizontal,kNORMAL))*2*1.41421356f);
	Check(rotated.w/2>reach,"arm rotation cannot clip the long horizontal tips");
	Settings extreme=s;extreme.size=300;extreme.gap=128;extreme.stroke=8;extreme.length[0]=64;extreme.amplitude=12;extreme.angle=0;
	Sheet bounded;Check(ReadSheet(XDds(extreme,kNORMAL,0,5.0f,48),bounded) && bounded.w<=1024,"extreme customization has bounded raster memory without dropping its texture");
	Check(XDds([] { Settings c; c.enabled = true; return c; }(), kNORMAL, 0, 0.0f, half).size() > 148, "a scale of zero still makes a picture");

	// ---- The mission's files ----------------------------------------------
	const auto files = Files(s, 2.0f, half);
	Check(files.size() == 25, "the file and eight frames per damage class");
	Check(files.count("vrv_hitmark.cfg") == 1, "the interface file");
	int frames = 0;
	for(const auto &file : files)
		if(file.first.size() > 4 && file.first.compare(file.first.size() - 4, 4, ".dds") == 0) ++frames;
	Check(frames == 24, "normal, heavy and kill each animate");
	const std::string &cfg = files.at("vrv_hitmark.cfg");
	Check(cfg.find("CreateControl(\"VrvHitmark\", \"STATIC\")") != std::string::npos, "the window's name");
	Check(cfg.find("Geometry(\"LEFT\", \"TOP\")") != std::string::npos && cfg.find("HCENTRE") == std::string::npos,
		"the window follows the native reticle's absolute position rather than screen centre");
	Check(cfg.find("CreateControl(\"N0\"") != std::string::npos && cfg.find("CreateControl(\"K2\"") != std::string::npos, "the frame controls");
	Check(cfg.find("\\r\\n") == std::string::npos && cfg.find("\r\n") != std::string::npos, "the file is lines, not escapes");
	const std::string normalTexture=TexturePrefix(s,2.0f,half,"VrvHitmark")+"vrv_hitmark_n0.dds";
	Check(files.at(normalTexture).size() > 148, "a frame's texture");
	const auto changed=Files(s,2.0f,half,"VrvHitmark17","new.cfg");
	Check(!changed.count(normalTexture),"a rebuilt texture cannot reuse the engine's cached name");
	Settings recoloured=s;recoloured.colour[0]=2;
	Check(TexturePrefix(recoloured,2.0f,half,"VrvHitmark")!=TexturePrefix(s,2.0f,half,"VrvHitmark"),"a colour change between missions cannot reuse a cached texture");
	for(int k=0;k<3;++k)for(int f=0;f<8;++f)
		Check(cfg.find("iface.deactivate |VrvHitmark."+FrameControl(static_cast<Kind>(k),f))!=std::string::npos,"every frame is initially hidden, including red kill frames");
	int braces = 0;
	for(char c : cfg) braces += (c == '{') ? 1 : (c == '}') ? -1 : 0;
	Check(braces == 0, "the interface file's braces close");
	int images = 0;
	for(const auto &file : files)
	{
		if(file.first == "vrv_hitmark.cfg" || file.first.size() < 5 || file.first.compare(file.first.size() - 4, 4, ".dds")) continue;
		const std::string image = "Image(\"" + file.first.substr(0, file.first.size() - 4) + ".tga\")";
		Check(cfg.find(image) != std::string::npos, "every texture has its control");
		++images;
	}
	Check(images == 24, "every animated texture has one control");
	Check(FrameTexture(kKILL, 2) == "vrv_hitmark_k2" && FrameControl(kHEAVY, 1) == "H1" && FrameControl(kNORMAL, 0) == "N0", "a frame's texture and control names");

	Settings custom=s;custom.profiles.categories[Gun].custom=true;custom.profiles.categories[Gun].style.colour[0]=4;
	custom.profiles.weapons["gmini"].custom=true;custom.profiles.weapons["gmini"].style.length[0]=31;
	Check(ForWeapon(custom,Gun,"gmini.odf").length[0]==31,"individual weapon overrides category");
	Check(ForWeapon(custom,Gun,"other").colour[0]==4,"category overrides shared style");
	Check(ForWeapon(custom,Cannon,"other").colour[0]==s.colour[0],"unmodified categories inherit shared style");
	const auto saved=SaveStyles(custom,custom.profiles);Settings loaded=s;
	Check(LoadStyles(saved,loaded,loaded.profiles) && SaveStyles(loaded,loaded.profiles)==saved,"all category and weapon settings survive a round trip");
	const auto before=SaveStyles(loaded,loaded.profiles);
	Check(!LoadStyles("VRV-HITMARKERS 99\n",loaded,loaded.profiles) && SaveStyles(loaded,loaded.profiles)==before,"invalid versions preserve current styles");
	Check(!LoadStyles("VRV-HITMARKERS 1\nweapon...custom=1\n",loaded,loaded.profiles),"unsafe weapon ids cannot enter persistence");
	for(int i=0;i<WeaponCount;++i)Check(WeaponCategory(WeaponKeys[i])==i,"every native hardpoint category has its own profile");
	DamageTracker attributed;attributed.Observe(1,1000,1000,true,Rocket,"grocket");attributed.Resolve(1,900);
	Check(attributed.category==Rocket && attributed.weapon=="grocket","resolved health interval retains projectile weapon identity");
	attributed.Observe(2,1000,1000,true,Cannon,"gcannon");attributed.Kill(2,true);
	Check(attributed.best==kKILL && attributed.category==Cannon && attributed.weapon=="gcannon","kill inherits the lethal pending weapon");
	Trigger(t,kNORMAL,50);FrameAt(t,50,s,frame);const int first=frame;
	Trigger(t,kNORMAL,50.08);Check(FrameAt(t,50.08,s,frame) && frame!=first,"continuous normal hits cannot lock animation to its first frame");
	s.animate=false;Check(FrameAt(t,50.09,s,frame) && frame==0,"disabled advanced animation is static");
	s.animate=true;s.duration=200;Check(FrameAt(t,50.25,s,frame),"duration control extends a normal flash");
	Check(!FrameAt(t,50.29,s,frame),"extended flash still expires");

    // Opacity has its own finite lifetime, independent of motion/repeat phase.
    Settings fading;fading.animate=false;fading.fadeIn=25;fading.fadeOut=50;fading.easing=0;
    Check(FadeOpacity(fading,0)==0 && FadeOpacity(fading,1)==0,"fade has transparent endpoints");
    Check(std::abs(FadeOpacity(fading,0.125f)-0.5f)<0.001f && FadeOpacity(fading,0.3f)==1,"fade in reaches the configured peak before fade out");
    Check(std::abs(FadeOpacity(fading,0.75f)-0.5f)<0.001f,"fade out covers its configured fraction of a flash");
    Timeline fadeTimeline;Trigger(fadeTimeline,kNORMAL,60);
    int fadeFirst=0,fadePeak=0,fadeLast=0;
    Check(FrameAt(fadeTimeline,60,fading,fadeFirst) && fadeFirst==56,"fade in starts with a transparent bank even when motion is disabled");
    Check(FrameAt(fadeTimeline,60.03,fading,fadePeak) && fadePeak==0,"stationary geometry reaches full opacity");
    Check(FrameAt(fadeTimeline,60.09,fading,fadeLast) && fadeLast>0,"stationary geometry fades before expiration");
    Check(!FrameAt(fadeTimeline,60.101,fading,frame),"fade cannot extend the flash lifetime");
    Trigger(fadeTimeline,kNORMAL,60.08);
    Check(FrameAt(fadeTimeline,60.08,fading,frame) && frame==fadeFirst,"repeat hits restart opacity independently from accumulated motion");
    Sheet faded,transparent,full;
    Check(ReadSheet(XDds(fading,kNORMAL,0,2,half),full) && ReadSheet(XDds(fading,kNORMAL,32,2,half),faded) && ReadSheet(XDds(fading,kNORMAL,56,2,half),transparent),"all fade banks are valid DDS");
    unsigned peak=0;for(size_t i=3;i<faded.rgba.size();i+=4)peak=(std::max)(peak,static_cast<unsigned>(faded.rgba[i]));
    Check(peak>0 && peak<255 && Opaque(faded)==Opaque(full) && Opaque(transparent)==0,"fade changes alpha while retaining the configured geometry");
    const auto fadeFiles=Files(fading,2,half);
    Check(fadeFiles.size()==193,"fade palette includes every class and motion frame");
    const auto&fadeCfg=fadeFiles.at("vrv_hitmark.cfg");
    Check(fadeCfg.find("iface.deactivate |VrvHitmark.K63")!=std::string::npos && fadeCfg.find("CreateControl(\"N56\"")!=std::string::npos,"transparent and kill fade frames are created and initially hidden");
    Check(TexturePrefix(fading,2,half,"test")!=TexturePrefix(Settings(),2,half,"test"),"fade settings cannot reuse the old opaque texture cache");
    extreme.fadeOut=100;
    Check(ReadSheet(XDds(extreme,kNORMAL,1,5,48),bounded) && bounded.w<=256,"extreme fade palettes keep bounded texture memory");
    Settings shaped;shaped.easing=2;shaped.cycles=2;shaped.tipStart=70;shaped.fadeIn=20;shaped.fadeOut=80;
    const auto shapedText=SaveStyles(shaped,shaped.profiles);Settings shapedLoaded;
    Check(LoadStyles(shapedText,shapedLoaded,shapedLoaded.profiles) && SameStyle(shaped,shapedLoaded),"fade, easing, cycle count and tip region all survive persistence");
    Settings oldLoaded;
    Check(LoadStyles("VRV-HITMARKERS 1\nbase.duration=150\n",oldLoaded,oldLoaded.profiles) && oldLoaded.fadeIn==0 && oldLoaded.fadeOut==0,"old profiles retain instant appearance and disappearance");
    Check(Eased(0,1)==0 && Eased(1,1)==1 && Eased(0.25f,1)>0.25f && Eased(0.25f,2)<0.25f,"easing has exact endpoints and changes the motion curve");
    Settings waveA;waveA.amplitude=10;waveA.length[0]=40;Settings waveB=waveA;waveB.cycles=2;
    Check(XDds(waveA,kNORMAL,2,2,half)!=XDds(waveB,kNORMAL,2,2,half),"cycle count changes visible tip motion");
    waveB=waveA;waveB.tipStart=80;
    Check(XDds(waveA,kNORMAL,2,2,half)!=XDds(waveB,kNORMAL,2,2,half),"bend start restricts motion to the outer arm portion");

	// ---- Sound and its volume ---------------------------------------------
	Check(!strcmp(SoundId(kNORMAL), "hit_mark") && !strcmp(SoundId(kHEAVY), "hit_crit") && !strcmp(SoundId(kKILL), "hit_kill"), "the three event ids");
	Check(SoundFile(kHEAVY) == "hit_crit.wav", "the sound the host looks for");
	Check(fabsf(Volume(kNORMAL, 100) - 0.6f) < 0.001f && fabsf(Volume(kKILL, 100) - 0.9f) < 0.001f, "a kill is louder than a hit");
	Check(Volume(kNORMAL, 0) == 0.0f && Volume(kNORMAL, 1000) == Volume(kNORMAL, 100), "the volume is kept to 0..100");

	printf("PASS: %d hitmarker checks.\n", checks);
	return 0;
}
