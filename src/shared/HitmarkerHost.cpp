// The hitmarker in the game (Hitmarker.h, T-551): the hits the local player
// deals, measured on the victim's hull the turn after the engine applied
// them, and the X around the reticle their classes show.
//
// The engine's only damage event is the pre-damage callback: it runs before
// armour and shields, so a hit there is not proof of lost hull. Each one is
// noted with the victim's hull at that moment; the next turn reads the hull
// again and only a measured loss makes a hull mark. Confirmed shield
// absorption also produces a normal hit. A kill the engine reports
// (ObjectKilled) outranks the measurement and needs no hull of its own.
//
// Presentation only: nothing here changes damage, orders or the simulation,
// and a saved game carries none of it.
#include <ScriptUtils.h>
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <vector>
#include "CrosshairSize.h"
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include "MapUtils.h"
#include "HitmarkerHost.h"
#include "HostPolicy.h"
#include "CombatEvents.h"
#include "Untouchable.h"
#include "LocalSoundPool.h"
#include "ProfilePath.h"
#include "SatelliteRtsHost.h"
#include "VrvLog.h"
#include "FrameGuard.h"
#include "PresentationDiskCache.h"
#include "WorkshopBootstrap.h"

namespace vrv { namespace hitmarker {
void ResetEditor();

namespace {

namespace fs = std::filesystem;

struct State
{
	Settings settings;
	Style presented,rendered;
	bool renderedValid=false;
	// Catalog remembers weapons seen before a delayed projectile lands.
	struct Weapon {std::string odf,ordnance;WeaponKind category=UnknownWeapon;};
	std::map<std::string,Weapon> catalog;
	struct Impact {int owner=0;std::string ordnance;double at=0;};
	std::map<int,Impact> impacts;
	double catalogTime=-1;
	DamageTracker damage;
	Timeline timeline;
	bool previewing = false; // a class shown from the settings page, no damage
	bool previewPinned=false;
	float previewX=0,previewY=0;
	bool started = false;
	bool ready = false;        // its cfg is mounted (else nothing can be shown)
	bool stale = false;        // the files are of other settings
	bool suppressed = false;   // a network game was told once why no mark shows
	bool offLogged = false;
	int generation = 0;
	std::string root;          // the window now: |VrvHitmark<generation>
	std::string shown;         // the frame's control lit now
	float scale = 2.0f;
	int reticleHalf = 16;
	int renderedSide = 0; // logical control size; editor samples may shrink to fit
	struct CachedStyle { Style style; int side; std::string root; };
	std::vector<CachedStyle> styleCache;
	size_t styleBytes=0;
	bool soundMissing[kKIND_COUNT] = {};
    int soundNotes[kKIND_COUNT]={};
	std::vector<audio::Clip> localSounds;audio::Pools soundPools;
	struct SoundVariant {std::string name;float rate=0;};
	std::map<std::string,SoundVariant> soundVariants;
	size_t soundBytes=0;
	std::vector<DLLAudioHandle> soundHandles;
	std::string soundError;
	double lastSound = -1000.0;
	Kind lastSoundKind = kNONE;
};
State &S() { static State s; return s; }

std::string ReadAll(const fs::path &Path)
{
	std::ifstream in(Path, std::ios::binary);
	return in ? std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) : std::string();
}

// The reticle the mission draws: the crosshair size the game started with
// (CrosshairSize.h; the reticles are made for the next start).
int MissionReticlePercent()
{
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return 100;
	const std::string text = ReadAll(fs::path(profile) / L"VRV-crosshair.txt");
	int pack = 0, size = vrv::crosshair::kSIZE_OWN;
	if(!vrv::crosshair::ParseSettings(text, pack, size)) return 100;
	return vrv::crosshair::Percent(size);
}

// A setting's value: the profile's, else the table's own (GamePrefs.h).
float Val(const gameprefs::Values &Values, const char *Key, float Fallback)
{
	const int line = gameprefs::LineOf(Key);
	return (line < 0) ? Fallback : gameprefs::ValueOf(Values, line);
}

void Hide()
{
	State &s = S();
	if(!s.ready) return;
	if(!s.shown.empty()) { IFace_Deactivate(s.shown.c_str()); s.shown.clear(); }
	if(!s.root.empty() && IFace_IsActive(s.root.c_str())) IFace_Deactivate(s.root.c_str());
}
// The cfg makes every frame's control visible; the window shows one at a
// time, so they are all hidden once, when its files are in place.
void HideFrames()
{
	State &s = S();
	if(s.ready && !s.root.empty())
		for(int k = 0; k < kKIND_COUNT; ++k)
			for(int f = 0; f < FrameCount(s.rendered); ++f)
			{
				const std::string name = s.root + "." + FrameControl((Kind)k, f);
				IFace_Deactivate(name.c_str());
			}
	s.shown.clear();
}

void Show()
{
	State &s = S();
	int frame = 0;
	if(!s.ready || (s.previewPinned && s.stale) || !(s.settings.enabled || s.previewing) ||
		(!s.previewing && !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Hitmarkers)) ||
		IFace_GetInteger("options.entered") != 0 || vrv::satrts::IsSatelliteActive() ||
		!FrameAt(s.timeline, GetTime(), s.presented, frame))
	{
		// Retain the last trigger's motion phase through the short invisible
		// gap between shots. FrameAt still gives every flash a finite lifetime.
		s.previewing = false;
		Hide();
		return;
	}
	if(s.root.empty()) return;
	float x=0,y=0;
	if(s.previewing && s.previewPinned){x=s.previewX;y=s.previewY;}
	else if(!Vrv185GetReticleScreenPosition(x,y)) {Hide();return;}
	const int half=s.renderedSide>0?static_cast<int>(s.renderedSide*s.scale+.5f)/2:BoxPixels(WithStyle(s.settings,s.rendered),s.reticleHalf,s.scale)/2;
	if(!Vrv185IFaceSetPosition(s.root.c_str(),static_cast<int>(std::floor(x+0.5f))-half,
		static_cast<int>(std::floor(y+0.5f))-half)) {Hide();return;}
	const std::string name = s.root + "." + FrameControl(s.timeline.kind, frame);
	if(name == s.shown) return;
	if(!IFace_IsActive(s.root.c_str())) {
		IFace_Activate(s.root.c_str());
		// Parent activation can activate its children. Hide them afterwards,
		// then enable exactly the requested class and frame.
		HideFrames();
	}
	if(!s.shown.empty()) IFace_Deactivate(s.shown.c_str());
	IFace_Activate(name.c_str());
	s.shown = name;
}
void FollowReticle() {if(S().started && S().timeline.kind!=kNONE) Show();}

void StopSounds()
{
	for(const auto handle:S().soundHandles)if(handle)StopAudio(handle);
	S().soundHandles.clear();
}
bool SoundPlayback(Kind which,const std::string&source,int rate,std::string&file,float&playRate,int variant=-1)
{
	State&s=S();file=source;playRate=static_cast<float>(rate);
	const auto&variation=s.settings.soundSettings.voice[static_cast<int>(which)];
	if(!sound::Active(variation))return true;
	std::string key=source;
	for(const auto&f:sound::Fields)key+=':'+std::to_string(sound::Value(variation,f.key));
	// Eight independently sampled variants per clip/configuration, reused
	// during the mission. This avoids generating a WAV on every rapid hit.
	key+=':'+std::to_string(variant<0?std::uniform_int_distribution<int>(0,7)(s.soundPools.random):variant%8);
	auto found=s.soundVariants.find(key);
	if(found==s.soundVariants.end()) {
		if(s.soundVariants.size()>=2048 || s.soundBytes>=64*1024*1024)return false;
		size_t size=0;LoadFile(source.c_str(),nullptr,size);
		if(!size || size>32*1024*1024)return false;
		std::string bytes(size,'\0');if(!LoadFile(source.c_str(),&bytes[0],size)||size!=bytes.size())return false;
		sound::Pcm original,rendered;float hz=0;
		if(!sound::Decode(bytes,original))return false;
		const auto pick=sound::Choose(variation,s.soundPools.random);
		if(!sound::Render(original,pick,rendered,hz))return false;
		bytes=sound::Encode(rendered);
		if(bytes.empty()||bytes.size()>64*1024*1024-s.soundBytes)return false;
		std::string mounted;if(!MountHitmarkerSound(bytes,mounted))return false;
		found=s.soundVariants.emplace(key,State::SoundVariant{mounted,hz}).first;s.soundBytes+=bytes.size();
		VrvLog("Hitmarker sound variant: %s -> %s, pitch %d%% length %d%% cutoff %d ms",source.c_str(),mounted.c_str(),pick.pitch,pick.stretch,pick.cutoff);
	}
	file=found->second.name;playRate=found->second.rate;return true;
}

void WarmSounds()
{
	State& s=S();if(!s.settings.sounds || s.settings.volume<=0)return;
	for(int k=0;k<kKIND_COUNT;++k) {
		if(!sound::Active(s.settings.soundSettings.voice[k]))continue;
		const Kind kind=static_cast<Kind>(k);
		const auto group=s.soundPools.groups.find(SoundId(kind));
		const auto sources=group==s.soundPools.groups.end()?std::vector<std::string>{SoundFile(kind)}:group->second;
		for(const auto& source:sources)if(DoesFileExist(source.c_str()))
			for(int variant=0;variant<8;++variant) {
				std::string file;float rate=0;
				if(!SoundPlayback(kind,source,44100,file,rate,variant))break;
			}
	}
}

void Play(Kind Which)
{
	State &s = S();
	if(Which<kNORMAL||Which>kKILL)return;
	s.soundError.clear();
	if(!s.settings.sounds || (s.settings.volume <= 0) ||
		(!s.previewing && !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::HitSounds))) return;
	const double now = GetTime();
	// A rapid-fire stream of hits is one stream of marks: a lower mark's
	// sound does not cut a better one just heard, and a hit right after a
	// hit stays quiet.
	if(((now - s.lastSound) < kSOUND_REPEAT) && (Which <= s.lastSoundKind)) return;
	const int index = (int)Which;
	const audio::Clip*clip=s.soundPools.Find(std::string("@")+SoundId(Which),s.localSounds,true);
    const std::string source = clip?clip->name:SoundFile(Which);
    if(!clip && s.soundPools.groups.count(SoundId(Which))) {
        s.soundError="No playable clip in this sound's configured folder pool.";
        if(s.soundNotes[index]++<3)VrvLog("Hitmarker audio: no playable local %s clip",SoundId(Which));
        return;
    }
    if(DoesFileExist(source.c_str())) {
        std::string file;float rate=0;
        if(!SoundPlayback(Which,source,clip?clip->rate:44100,file,rate)) {
            s.soundError="Variation unavailable: PCM mono clip up to 8 seconds; runtime cache up to 64 MiB.";
            if(s.soundNotes[index]++<3)VrvLog("Hitmarker sound variation unavailable: %s (PCM mono clip must be at most 8 seconds; runtime cache up to 64 MiB)",source.c_str());
            return;
        }
        for(auto it=s.soundHandles.begin();it!=s.soundHandles.end();) {if(!IsAudioPlaying(*it))it=s.soundHandles.erase(it);else ++it;}
        if(s.soundHandles.size()>=16){StopAudio(s.soundHandles.front());s.soundHandles.erase(s.soundHandles.begin());}
        const auto handle=StartAudio2D2(file.c_str(), Volume(Which, s.settings.volume), 0.0f, rate, false, false, false, true);
        if(s.soundNotes[index]++<3)VrvLog("Hitmarker audio: %s -> %s at %.1f Hz (%s)",SoundId(Which),file.c_str(),rate,handle?"started":"failed");
        if(!handle){s.soundError="The game could not start this sound.";return;}
        s.soundHandles.push_back(handle);
    }
	else if(!s.soundMissing[index])
	{
		s.soundMissing[index] = true;
		VrvLog("Hitmarker: no %s among the game's files; %s stays silent", source.c_str(), SoundId(Which));
	}
	if(!DoesFileExist(source.c_str()))s.soundError="The selected sound file is unavailable.";
	s.lastSound = now;
	s.lastSoundKind = Which;
}

// The player's own craft or person (the local player's), never an ally's.
bool LocalOwner(int Owner)
{
	if(!Owner) return false;
	const int team = GetLocalPlayerTeamNumber();
	const Handle me = GetPlayerHandle(team);
	if(Owner == me) return true;
	if(GetTeamNum(Owner) != team) return false;
	return IsPlayer(Owner) != 0;
}

bool Hostile(int Owner, int Victim)
{
	if(!Owner || !Victim || (Owner == Victim)) return false;
	const int mine = GetTeamNum(Owner), theirs = GetTeamNum(Victim);
	if(!mine || !theirs || (mine == theirs)) return false;
	if(IsTeamAllied(mine, theirs)) return false;
	// MPI fog-of-war contract: never confirm hits against enemies out of sight.
	if(IsNetworkOn() && (!IsAround(Victim) || !IsVisibleTo(Victim, GetLocalPlayerTeamNumber())))
		return false;
	return true;
}
bool TargetEnabled(int Victim)
{
	char cls[64]="";
	GetObjInfo(Victim,Get_GOClass,cls);
	return S().settings.targets[TargetOf(IsPerson(Victim),IsBuilding(Victim),IsCraftButNotPerson(Victim),cls)];
}

// Local presentation only: in MPI, governed by the host policy flags (Hitmarkers
// and HitSounds) and strictly restricted to visible targets in Hostile().
bool Allowed()
{
	State &s = S();
	if(IsNetworkOn())
	{
		const bool allowed = vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Hitmarkers) ||
			vrv::hostpolicy::SessionEffective(vrv::hostpolicy::HitSounds);
		if(!allowed && !s.suppressed) { s.suppressed = true; VrvLog("Hitmarker: disabled by host policy"); }
		return allowed;
	}
	return true;
}

void Note(const char *What, Kind K, int Victims)
{
	State &s = S();
	VrvLog("Hitmarker: %s %s, %d victim(s), reticle %d units, scale %.2f%s", What,
		(K == kKILL) ? "kill" : (K == kHEAVY) ? "heavy hit" : "hit", Victims, s.reticleHalf * 2, s.scale,
		s.settings.enabled ? "" : " (marks are off)");
}
// A hit's contribution to the log: only the first few, so that a minigun
// does not fill VRV.log; heavy hits and kills always do.
int g_NormalNotes = 0;
void NoteHit(Kind K, int Victims)
{
	if((K == kNORMAL) && (++g_NormalNotes > 3)) return;
	Note("shown:", K, Victims);
}

void Rebuild(const std::vector<Style>& warm = {});
bool PrepareStyle(const Style&style)
{
	State&s=S();s.presented=style;
	const int natural=BoxSideUnits(WithStyle(s.settings,style),s.reticleHalf,s.scale);
	const int side=s.previewPinned?(std::min)(natural,180):natural;
	if(!s.renderedValid || !SameStyle(style,s.rendered) || s.renderedSide!=side)s.stale=true;
	if(s.stale)Rebuild();
	return !s.stale && s.ready && s.renderedValid && s.renderedSide==side && SameStyle(style,s.rendered);
}

void CatalogWeapons(int owner)
{
	if(!owner)return;
	State&s=S();
	for(int slot=0;slot<5;++slot) {
		char odf[64]={},ord[64]={},category[64]={};
		if(!GetObjInfo(owner,static_cast<ObjectInfoType>(Get_Weapon0ODF+slot),odf))continue;
		const std::string id=WeaponKey(odf);if(id.empty() || s.catalog.count(id) || s.catalog.size()>=128)continue;
		GetODFStringInherited(odf,"WeaponClass","ordName",ord,sizeof(ord),"WeaponClass");
		GetODFStringInherited(odf,"WeaponClass","wpnCategory",category,sizeof(category),"WeaponClass");
		s.catalog[id]={id,WeaponKey(ord),WeaponCategory(category)};
		VrvLog("Hitmarker weapon: %s ord=%s category=%s",id.c_str(),WeaponKey(ord).c_str(),WeaponKeys[WeaponCategory(category)]);
	}
}
State::Weapon WeaponForOrdnance(const std::string&id)
{
	State&s=S();
	if(id.empty())return {};
	// Read the source's ODF, never the currently selected weapon mask.
	// A rocket can arrive after the player changes weapons.
	State::Weapon match;int matches=0;
	for(const auto&entry:s.catalog)if(entry.second.ordnance==id || entry.first==id){match=entry.second;++matches;}
	if(matches==1)return match;
	// Ambiguous shared ordnance has no provable individual weapon profile.
	if(matches>1){WeaponKind cat=match.category;for(const auto&e:s.catalog)if(e.second.ordnance==id && e.second.category!=cat)return {};return {"","",cat};}
	return {};
}
State::Weapon DamageWeapon(int owner,int source)
{
	CatalogWeapons(owner);char odf[64]={};
	return source && GetObjInfo(source,Get_ODF,odf)?WeaponForOrdnance(WeaponKey(odf)):State::Weapon();
}
State::Weapon WeaponAtDamage(int owner,int source,int victim)
{
	const auto direct=DamageWeapon(owner,source);
	const auto it=S().impacts.find(victim);
	State::Weapon witnessed;
	if(it!=S().impacts.end()) {
		// Exact same simulation instant, consumed once. Never infer a weapon
		// from a stale previous impact or the player's current weapon mask.
		if(it->second.owner==owner && std::abs(GetTime()-it->second.at)<0.0001)witnessed=WeaponForOrdnance(it->second.ordnance);
		S().impacts.erase(it);
	}
	return direct.category!=UnknownWeapon || !direct.odf.empty()?direct:witnessed;
}

void Resolve()
{
	State &s = S();
	for(const auto &hit : s.damage.pending)
		if(hit.victim)
		{
			const int victim = hit.victim;
			const bool exists = IsAround(victim);
			s.damage.Resolve(victim, exists ? GetCurHealth(victim) : 0, exists);
		}
	const Kind best = s.damage.best;
	const int victims = s.damage.confirmations;
	s.damage.best = kNONE;
	s.damage.confirmations = 0;
	if(best == kNONE) return;
	if(!Allowed() || !s.settings.enabled)
	{
		if(!s.settings.enabled && !s.offLogged) { s.offLogged = true; Note("readied, but off:", best, victims); }
		return;
	}
	// A mark still on screen yields only to a better one. A hit refreshes a
	// hit; a heavy hit replaces it; a kill is never cut short by a hit.
	int frame = 0;
	const Kind now = FrameAt(s.timeline, GetTime(), s.presented, frame) ? s.timeline.kind : kNONE;
	if(!Accept(now, best))
	{
		if(now == kKILL) VrvLog("Hitmarker: %s while a kill's mark shows, kept", (best == kHEAVY) ? "a heavy hit" : "a hit");
		return;
	}
	const Style style=ForWeapon(s.settings,s.damage.category,s.damage.weapon);
	s.previewing=false;s.previewPinned=false;
	if(!PrepareStyle(style))return;
	Trigger(s.timeline, best, GetTime());
	Show();
	Play(best);
	NoteHit(best, victims);
}

// The marks' files again for the settings now (the page changed a size, a
// gap, a stroke or a colour): a new stream over the mission's, as the target
// bars follow their view (WorkshopBootstrap FollowTargetView).
void Rebuild(const std::vector<Style>& warm)
{
	State &s = S();
	if(!s.started) return;
	const auto sideFor = [&](const Style& style) {
		return BoxSideUnits(WithStyle(s.settings, style), s.reticleHalf, s.scale);
	};
	const int natural = sideFor(s.presented);
	const int side = s.previewPinned ? (std::min)(natural, 180) : natural;
	const auto matches = [](const State::CachedStyle& entry, const Style& style, int size) {
		return entry.side == size && SameStyle(entry.style, style);
	};
	const std::string cfg = "vrv_hitmark" + std::to_string(s.generation + 1) + ".cfg";
	std::vector<State::CachedStyle> pending;
	std::map<std::string, std::string> files;
	size_t bytes = 0;
	bool limit = false;
	const std::wstring profile = vrv::profile::Folder();
	vrv::prescache::DiskBundleCache diskCache;
	if(!profile.empty()) {
		diskCache.rootDir = fs::path(profile) / L"PresentationCache";
		diskCache.maxSlots = 32;
	}
	const auto add = [&](const Style& style, int size) {
		const auto same = [&](const State::CachedStyle& entry) { return matches(entry, style, size); };
		if(std::any_of(s.styleCache.begin(), s.styleCache.end(), same) ||
		   std::any_of(pending.begin(), pending.end(), same)) return;
		if(s.styleCache.size() + pending.size() >= 256) { limit = true; return; }
		const std::string root = "VrvHitmark" + std::to_string(s.generation + 1 + pending.size());
		const Settings eff = WithStyle(s.settings, style);
		std::map<std::string, std::string> styleFiles;
		std::string depKey;
		bool cacheHit = false;
		if(!diskCache.rootDir.empty()) {
			char kbuf[256];
			std::snprintf(kbuf, sizeof(kbuf),
				"hm-v1|%s|%s|%d,%d,%d,%d,%d,%d,%d|%.4f|%d|%d",
				root.c_str(), cfg.c_str(),
				eff.size, eff.gap, eff.stroke, eff.colour[0], eff.colour[1], eff.colour[2], eff.animate?1:0,
				static_cast<double>(s.scale), s.reticleHalf, size);
			depKey = kbuf;
			cacheHit = diskCache.Load("hitmarker-v1", depKey, styleFiles);
		}
		if(!cacheHit) {
			styleFiles = Files(eff, s.scale, s.reticleHalf, root, cfg, size);
			if(!styleFiles.empty() && !depKey.empty()) diskCache.Store("hitmarker-v1", depKey, styleFiles);
		}
		if(styleFiles.find(cfg) == styleFiles.end()) return;
		size_t addedBytes = 0;
		for(const auto& file : styleFiles) addedBytes += file.second.size();
		if(addedBytes > 256U*1024U*1024U - s.styleBytes - bytes) { limit = true; return; }
		files[cfg] += styleFiles.at(cfg);
		styleFiles.erase(cfg);
		files.merge(styleFiles);
		pending.push_back({style, size, "|" + root});
		bytes += addedBytes;
	};
	add(s.presented, side);
	for(const auto& style : warm) add(style, sideFor(style));
	if(limit) VrvLog("Hitmarker: style cache limit reached; keeping existing controls");
	if(!pending.empty()) {
		// All style controls use the same mounted resources. Execute their CFG
		// once, after the complete file set is visible.
		if(MountHitmarkerFiles(files, cfg, s.generation + 1)) {
			s.generation += static_cast<int>(pending.size());
			s.styleCache.insert(s.styleCache.end(), pending.begin(), pending.end());
			s.styleBytes += bytes;
			VrvLog("Hitmarker: the files made again, %s (%zu styles, reticle %d units, HUD scale %.2f)",
				cfg.c_str(), pending.size(), s.reticleHalf * 2, s.scale);
		} else {
			VrvLog("Hitmarker: the files stay as they were (the runtime stream could not be mounted)");
		}
	}
	s.stale = true;
	for(const auto& cached : s.styleCache) if(matches(cached, s.presented, side)) {
		Hide();
		IFace_Deactivate(s.root.c_str());
		s.root = cached.root;
		s.rendered = cached.style;
		s.renderedSide = side;
		s.ready = s.renderedValid = true;
		s.stale = false;
		HideFrames();
		return;
	}
}

// Prepare configured weapon graphics while loading or editing the UI. A gun
// and delayed rocket alternating in combat only select their existing roots.
void WarmStyles()
{
	State& s=S();if(!s.started || !s.settings.enabled)return;
	WarmSounds();
	std::vector<Style> warm = {s.settings};
	for(const auto& category:s.settings.profiles.categories)
		if(category.custom)warm.push_back(category.style);
	for(const auto& weapon:s.settings.profiles.weapons)
		if(weapon.second.custom)warm.push_back(weapon.second.style);
	Rebuild(warm);
	Hide();
}

} // namespace

Settings SettingsFromValues(const std::map<std::string, float> &Values)
{
	Settings s;
	s.enabled = Val(Values, kKEY_ENABLED, 0.0f) != 0.0f;
	s.size = (int)(Val(Values, kKEY_SIZE, 100.0f) + 0.5f);
	s.gap = (int)(Val(Values, kKEY_GAP, 4.0f) + 0.5f);
	s.stroke = (int)(Val(Values, kKEY_STROKE, 1.0f) + 0.5f);
	s.colour[0] = (int)(Val(Values, kKEY_NORMAL, 0.0f) + 0.5f);
	s.colour[1] = (int)(Val(Values, kKEY_HEAVY, 1.0f) + 0.5f);
	s.colour[2] = (int)(Val(Values, kKEY_KILL, 2.0f) + 0.5f);
	s.animate = Val(Values, kKEY_ANIMATE, 1.0f) != 0.0f;
	s.sounds = Val(Values, kKEY_SOUNDS, 0.0f) != 0.0f;
	s.volume = (int)(Val(Values, kKEY_VOLUME, 70.0f) + 0.5f);
	for(int i=0;i<kTARGET_COUNT;++i) s.targets[i]=Val(Values,kTARGET_KEYS[i],1.0f)!=0;
	const auto folder=vrv::profile::Folder();
	if(!folder.empty()) {
		const auto text=ReadAll(fs::path(folder)/L"VRV-hitmarkers.txt");
		if(!text.empty() && !LoadStyles(text,s,s.profiles))VrvLog("Hitmarker: invalid extended settings; using base settings");
		const auto sounds=ReadAll(fs::path(folder)/L"VRV-hitmark-sounds.txt");
		if(!sounds.empty() && !sound::Load(sounds,s.soundSettings))VrvLog("Hitmarker: invalid sound variation settings; variations remain off");
	}
	return Clamped(s);
}

static Settings SettingsFromProfile()
{
	gameprefs::Values values;
	const std::wstring profile = vrv::profile::Folder();
	if(!profile.empty())
	{
		const fs::path path = fs::path(profile) / L"VRV-prefs.txt";
		if(fs::exists(path)) gameprefs::Parse(ReadAll(path), values);
	}
	return SettingsFromValues(values);
}

void Begin()
{
    if(GetCurWorld()!=0)return;
    if(combat::healthObservers.begin)combat::healthObservers.begin();
	ResetEditor();
	State &s = S();
	StopSounds();
	s = State();
	s.started = true;
	Vrv185SetReticleDrawCallback(FollowReticle);
	s.settings = SettingsFromProfile();
    const auto soundFolder=fs::path(vrv::profile::Folder())/L"Announcer";
    audio::Scan(soundFolder,s.localSounds,s.soundPools);
    static std::wstring mountedAnnouncerDir;
    if(!s.localSounds.empty() && mountedAnnouncerDir != soundFolder.wstring()) {
        if(ExecRuntimeCfg("ConfigureFileSystem(){ConfigureStream(\"base\"){AddDirRecurse(\"@mydocsdir\\Announcer\");}}"))
            mountedAnnouncerDir = soundFolder.wstring();
    }
	s.presented=s.rendered=s.settings;s.renderedValid=true;
	s.scale = RuntimeHudScale();
	if(!(s.scale > 0.0f)) s.scale = 2.0f;
	s.reticleHalf = ReticleHalfUnits(MissionReticlePercent());
	s.root = "|VrvHitmark";
	// Indexed cfg bytes do not mean IFace controls survived a save/load.
    // Always create a fresh generation on the first presentation/UI tick.
    s.ready = false;
    s.stale = true;
	HideFrames();
	Hide();
	VrvLog("Hitmarker: %s; a %d-unit reticle, HUD scale %.2f; size %d%%, gap %d px, stroke %d, sounds %s at %d%%%s",
		s.settings.enabled ? "on" : "off", s.reticleHalf * 2, s.scale, s.settings.size, s.settings.gap, s.settings.stroke,
		s.settings.sounds ? "on" : "off", s.settings.volume, s.stale ? "; the files are made at the first UI tick" : "");
}

void SetSettings(const Settings &SettingsIn)
{
	State &s = S();
	const Settings next = Clamped(SettingsIn);
	bool filters=false;
	for(int i=0;i<kTARGET_COUNT;++i) filters=filters || next.targets[i]!=s.settings.targets[i];
	const bool files = !Same(next,s.settings);
	s.settings = next;
	s.offLogged = false;
	if(files && s.started) {ResetEvidence();s.presented=next;s.stale=true;WarmStyles();}
	if(!next.enabled || filters) ResetEvidence();
}

const Settings &Current() { return S().settings; }

void ObserveDamage(int Owner, int Victim, long HpBefore, long MaxHp, float Value,int Source)
{
	if(GetCurWorld()==0)combat::Measure(Owner,Victim,HpBefore,MaxHp,Value);
	if(GetCurWorld()==0) {combat::NoteHit(Owner,Victim,Value,GetTime());combat::Damage(Owner,Victim,Source,Value);if(std::isfinite(Value)&&Value>0.0f)vrv::untouchable::NoteDamage(Victim);}
	State &s = S();
	if(!s.started || (GetCurWorld() != 0) || !Victim) return;
	if(!Allowed() || !s.settings.enabled) return;
	// Observe all sources, even healing and blocked attacks, so a later
	// attack cannot be charged to the preceding local player's shot.
	const bool eligible=Value > 0.0f && LocalOwner(Owner) && Hostile(Owner, Victim) && TargetEnabled(Victim);
	const auto weapon=eligible?WeaponAtDamage(Owner,Source,Victim):State::Weapon();
	if(!eligible)s.impacts.erase(Victim);
	s.damage.Observe(Victim, HpBefore, MaxHp,eligible,weapon.category,weapon.odf);
}
void ObserveOrdnance(int Owner,int Victim,const char*Ordnance)
{
	if(GetCurWorld()==0) combat::Ordnance(Owner,Victim,Ordnance);
	State&s=S();if(!s.started || GetCurWorld()!=0 || !Victim || !s.settings.enabled || !Allowed())return;
	s.impacts.erase(Victim);
	const auto id=WeaponKey(Ordnance?Ordnance:"");
	if(id.empty() || !LocalOwner(Owner) || !Hostile(Owner,Victim) || !TargetEnabled(Victim))return;
	CatalogWeapons(Owner);
	if(s.impacts.size()<64)s.impacts[Victim]={Owner,id,GetTime()};
}

void ObserveShieldDamage(int Owner,int Victim,float Absorbed,int Source)
{
	State &s=S();
	if(!s.started || GetCurWorld()!=0 || !Allowed() || !s.settings.enabled ||
		!std::isfinite(Absorbed) || Absorbed<=0 || !LocalOwner(Owner) ||
		!Hostile(Owner,Victim) || !TargetEnabled(Victim))return;
	// ObserveDamage already consumed this impact's weapon witness. Preserve
	// it while the pending hull interval remains independent of shield loss.
	auto weapon=DamageWeapon(Owner,Source);
	for(const auto &hit:s.damage.pending)if(hit.victim==Victim){
		weapon.category=hit.category;weapon.odf=hit.weapon;break;
	}
	s.damage.Confirm(kNORMAL,weapon.category,weapon.odf);
}

void ObserveKill(int Victim, int Killer)
{
	if(GetCurWorld()==0)combat::MeasureKill(Victim);
	State &s = S();
	if(!s.started || (GetCurWorld() != 0) || !Victim) return;
	if(!Allowed() || !s.settings.enabled) return;
	if(!Killer) Killer = combat::Attacker(Victim, GetTime());
	// The actual killer wins. Another attacker's kill cancels our pending
	// interval rather than treating a vanished hull as local damage.
	s.damage.Kill(Victim, LocalOwner(Killer) &&
		(s.damage.Contains(Victim) || (Hostile(Killer, Victim) && TargetEnabled(Victim))));
}

void ForgetObject(int Victim)
{
	if(GetCurWorld()==0)combat::MeasureForget(Victim);
	if(GetCurWorld() == 0) {S().damage.Forget(Victim);S().impacts.erase(Victim);}
}

void ResetEvidence()
{
	State &s = S();
	s.damage = DamageTracker();
	s.impacts.clear();
	s.timeline = Timeline();
	s.previewing = false;
	s.previewPinned=false;
	Hide();
}

void Turn()
{
	if(!S().started || (GetCurWorld() != 0)) return;
	if(combat::healthObservers.turn)combat::healthObservers.turn();
	CatalogWeapons(GetPlayerHandle(GetLocalPlayerTeamNumber()));
	Resolve();
	S().impacts.clear();
	Show();
}

void Update()
{
	State &s = S();
	if(!s.started || (GetCurWorld() != 0)) return;
	EditorUpdate();
	if(IFace_GetInteger("options.entered") != 0) { Hide(); return; }
	if(s.stale) {
		if(s.settings.enabled && !s.previewing) WarmStyles();
		else if(s.previewing) Rebuild();
		else s.stale = false;
	}
	if(s.started) Show();
}

void Preview(Kind Which)
{
	State &s = S();
	if(!s.started || (Which == kNONE)) return;
	// Shown even while the marks are off: the page's preview is a look at
	// what turning them on gives, and it changes nothing in the profile.
	s.previewing = true;
	s.previewPinned=false;
	if(!PrepareStyle(s.settings))return;
	Trigger(s.timeline, Which, GetTime());
	Show();
	Play(Which);
	VrvLog("Hitmarker: preview %s", SoundId(Which));
}

void Release()
{
	if(GetCurWorld()==0 && combat::healthObservers.end)combat::healthObservers.end();
	State &s = S();
	StopSounds();
	EditorHide();
	Vrv185SetReticleDrawCallback(nullptr);
	Hide();
	s = State();
}

#include "HitmarkerEditor.inc"

} }
