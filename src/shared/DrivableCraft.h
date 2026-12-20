#ifndef VRV_DRIVABLE_CRAFT_H__
#define VRV_DRIVABLE_CRAFT_H__
// T-1081: constructors, APCs, bombers, artillery (Archer) and service trucks a
// player can sit in.
//
// WorkshopBootstrap projects their ODFs (RuntimeFx.h ProjectDrivable):
// canRescue = true gives the native Pick Me Up and AIOnly = false lets a pilot
// take the seat. This module adds what the engine does not do by itself:
//  - Pick Me Up for constructors (VRV command row 8, the native slot 5 is
//    Demolish there): the craft drives to the player's pilot, and within
//    kBOARD_RANGE the pilot takes the seat. A service truck uses the native
//    Pick Me Up on 5; its medic rows are 6-8 (T-1091).
//  - A native Pick Me Up that arrives without the engine boarding the pilot
//    (a craft without a crew) ends the same way.
//  - A constructor driven by the player builds: Deploy opens its build list
//    (keys 1..0), a finished building packs the rig up (T-1085). The engine itself builds (EngineRigBuild.h, T-1082): it
//    pays, draws its own beams, extrude lines and Scion chrome, plays the
//    rig's sounds and places the building after its buildTime; undeploying or
//    leaving the site cancels and the engine refunds. A rig the engine cannot
//    drive here (a tracked ConstructionRigT) builds the VRV way: paid at the
//    start, the building placed after its buildTime.
//  - Constructors repair damaged friendly buildings for the share of the
//    building's price its health lacks (VRV row 7 Repair for an AI rig; C,
//    then F for the player's own rig), under the engine's construction effect.
//  - An APC, bomber or Archer its pilot leaves comes down to the ground; one
//    sent for its player (Pick Me Up) lands near the pilot.
//  - Fire in an APC releases its soldiers and calls them back; VRV keeps the
//    squad, so a landing never releases more of them (T-1083).
//  - Fire in a bomber drops its bomb; the Bomb Bay reloads it (T-1083).
//  - The service truck a player drives services as its AI would (T-1083).
// Lockstep: every change of game state runs in world 0 from synchronized
// input (the craft's native controls and deploy state, the VRV order stream),
// in the same order on every machine; UnitOrders saves the jobs (HNU4..HNU7).
#include <ScriptUtils.h>
#include <AiCmds.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#include "MapUtils.h"
#include "EngineRigBuild.h"

namespace vrv { namespace drivable {

// Shared object sequence first, local handle bits last: a tie between equal
// candidates must not depend on this peer's object-scan order.
inline bool HandleBefore(Handle a, Handle b)
{
	if(a == b) return false;
	const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
	return (sa != sb) ? (sa < sb) : (a < b);
}

enum Kind { NONE = 0, RIG, APC, BOMBER, ARTILLERY, SERVICE };

inline Kind KindOfClass(const char *cls)
{
	if(!cls || !cls[0]) return NONE;
	if(!_stricmp(cls, "CLASS_CONSTRUCTIONRIG") || !_stricmp(cls, "CLASS_CONSTRUCTIONRIGT")) return RIG;
	if(!_stricmp(cls, "CLASS_APC")) return APC;
	if(!_stricmp(cls, "CLASS_BOMBER")) return BOMBER;
	if(!_stricmp(cls, "CLASS_ARTILLERY")) return ARTILLERY;
	if(!_stricmp(cls, "CLASS_SERVICE") || !_stricmp(cls, "CLASS_SERVICEH")) return SERVICE;
	return NONE;
}
inline Kind KindOf(Handle h)
{
	char cls[64] = "";
	if(!h || !IsAround(h) || !GetObjInfo(h, Get_GOClass, cls)) return NONE;
	return KindOfClass(cls);
}
// The VRV row offers Pick Me Up where the native panel has none: the native
// slot 5 is Demolish on a constructor. A service truck shows the native Pick Me
// Up on 5 (T-1091 screenshot), and its row 8 is Base medics.
inline bool NeedsPickupRow(Kind kind) { return kind == RIG; }
// VSR flies these: they hover high until deployed, which sets them down.
inline bool IsFlyer(Kind kind) { return kind == APC || kind == BOMBER || kind == ARTILLERY; }

inline float HeightOf(Handle h)
{
	const Vector at = GetPosition(h);
	return at.y - TerrainFindFloor(at.x, at.z);
}
inline float FlatDistance(Handle a, Handle b)
{
	const Vector p = GetPosition(a), q = GetPosition(b);
	return std::hypot(p.x - q.x, p.z - q.z);
}
inline float SpaceDistance(Handle a, Handle b)
{
	const Vector p = GetPosition(a), q = GetPosition(b);
	return std::sqrt((p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y) + (p.z - q.z) * (p.z - q.z));
}
// Not destroyed. IsAlive2 is false for an empty craft that needs a pilot (no
// AI process: T-1081 probe v5, an APC after its crew bailed out), and
// constructors and service trucks need one (RuntimeFx.h ProjectDrivable).
inline bool Intact(Handle h) { return h && IsAround(h) && GetCurHealth(h) > 0; }
inline void KeepSquad(Handle apc); // below, with the APC squads: a landing VRV makes keeps the soldiers aboard

// ---------------------------------------------------------------- boarding
static const float kBOARD_RANGE = 14.0f;   // hull centre to pilot, across
static const float kBOARD_HEIGHT = 8.0f;   // and up/down
static const float kFLYER_BOARD_RANGE = 32.0f;  // a landed flyer: the pilot walks no farther
static const float kFLYER_BOARD_HEIGHT = 12.0f;
static const float kFLYER_LANDED = 9.0f;   // a flyer this low stands on the ground
static const float kFLYER_LAND_NEAR = 25.0f; // a flyer coming for its pilot sets down this close
static const float kFLYER_ADOPT = 60.0f;     // VRV takes a native Pick Me Up over this close
                                             // (the engine's crew bailed out at 26-29 m, probe v5)
static const int kPICKUP_SECONDS = 150;    // a craft that never arrives gives up
static const int kMAX_PICKUPS = 16;

struct Pickup
{
	int team = 0;
	Handle craft = 0;
	int until = 0;       // turn the job expires
	int crewOut = 0;     // turn its own crew was sent out (0: none aboard)
	float aimX = 0.0f, aimZ = 0.0f; // where the craft was last sent
	int ordered = 0;     // turn of that Go To
	int landed = 0;      // turn a flyer was last told to set down
};
inline std::vector<Pickup> &Pickups() { static std::vector<Pickup> list; return list; }

inline bool InBoardRange(Handle craft, Handle pilot)
{
	const Vector a = GetPosition(craft), b = GetPosition(pilot);
	const float across = std::hypot(a.x - b.x, a.z - b.z), up = std::fabs(a.y - b.y);
	// A landed APC, bomber or Archer is big and sets down where it can: the
	// pilot it came for gets in from farther away.
	if(IsFlyer(KindOf(craft)) && HeightOf(craft) <= kFLYER_LANDED)
		return across <= kFLYER_BOARD_RANGE && up <= kFLYER_BOARD_HEIGHT;
	return across <= kBOARD_RANGE && up <= kBOARD_HEIGHT;
}

// The team's pilot on foot takes the craft's seat. World 0 only.
inline bool Board(int team, Handle craft)
{
	const Handle pilot = GetPlayerHandle(team);
	if(!pilot || !IsPerson(pilot) || !IsAlive2(pilot) || !Intact(craft) ||
		GetTeamNum(craft) != team || IsPlayer(craft) || HasPilot(craft))
		return false;
	char cfg[64] = "";
	if(!GetObjInfo(pilot, Get_CFG, cfg) || !cfg[0]) return false;
	SetPilotClass(craft, cfg);
	SetAsUser(craft, team);
	RemoveObject(pilot);
	return true;
}

inline Pickup *FindPickup(Handle craft)
{
	for(auto &job : Pickups()) if(job.craft == craft) return &job;
	return nullptr;
}

// A Pick Me Up order on one craft. Returns false when it cannot go.
inline bool StartPickup(int team, Handle craft, int turn, int tps)
{
	if(team <= 0 || team >= MAX_TEAMS || tps <= 0 || !Intact(craft) ||
		GetTeamNum(craft) != team || IsPlayer(craft) || KindOf(craft) == NONE)
		return false;
	auto &list = Pickups();
	// One craft comes for a pilot: a new order replaces the team's last one.
	for(size_t i = 0; i < list.size();)
	{
		if(list[i].team == team || list[i].craft == craft) list.erase(list.begin() + i);
		else ++i;
	}
	if(static_cast<int>(list.size()) >= kMAX_PICKUPS) return false;
	Pickup job;
	job.team = team;
	job.craft = craft;
	job.until = turn + kPICKUP_SECONDS * tps;
	list.push_back(job);
	if(KindOf(craft) == APC) KeepSquad(craft);
	return true;
}

// Events the caller reports to the local player.
enum Event { EV_NONE = 0, EV_BOARDED, EV_PICKUP_GAVE_UP, EV_PICKUP_LOST };
struct Note { int team; Event event; Handle craft; };

inline void StartLanding(Handle craft, int turn, int tps); // below, with the empty-craft landings

// World 0, every turn. Drives the craft to the pilot, sends out a crew that
// sits in it, seats the pilot. Native Pick Me Up orders on drivable craft that
// reach the pilot without the engine boarding are completed too.
template<class Report>
inline void UpdatePickups(int turn, int tps, Report report)
{
	if(tps <= 0) return;
	auto &list = Pickups();
	for(size_t i = 0; i < list.size();)
	{
		Pickup &job = list[i];
		const Handle craft = job.craft;
		const Handle pilot = GetPlayerHandle(job.team);
		bool done = false;
		if(!Intact(craft) || GetTeamNum(craft) != job.team)
		{
			report(Note{ job.team, EV_PICKUP_LOST, craft });
			done = true;
		}
		else if(pilot == craft)
			done = true; // the engine seated the pilot itself
		else if(turn > job.until)
		{
			report(Note{ job.team, EV_PICKUP_GAVE_UP, craft });
			done = true;
		}
		else if(pilot && IsAlive2(pilot))
		{
			// A pilot in another craft is followed; the seat waits for the pilot on foot.
			const bool flyer = IsFlyer(KindOf(craft));
			const bool down = flyer && (IsDeployed(craft) || IsDeploying(craft));
			if(IsPerson(pilot) && InBoardRange(craft, pilot))
			{
				if(HasPilot(craft))
				{
					// A crew aboard steps out first; the seat is the player's next turn.
					if(!job.crewOut) { Stop(craft, 1); HopOut(craft); job.crewOut = turn; }
					else if(turn - job.crewOut > 3 * tps) { report(Note{ job.team, EV_PICKUP_GAVE_UP, craft }); done = true; }
				}
				else if(Board(job.team, craft))
				{
					report(Note{ job.team, EV_BOARDED, craft });
					done = true;
				}
			}
			else if(flyer && IsPerson(pilot) && !down && !job.crewOut && FlatDistance(craft, pilot) <= kFLYER_LAND_NEAR &&
				HeightOf(craft) > kFLYER_LANDED && (job.landed == 0 || turn - job.landed >= 2 * tps))
			{
				// A VSR APC, bomber or Archer cruises high: near the pilot it
				// sets down (deploys), and the pilot gets in on the ground. A
				// crewed craft on its Go To ignores a bare Deploy() (T-1082
				// probe: the bomber and the Archer hung 80 m over the pilot
				// until the Go To ended); a deploy order at the Go To's
				// priority replaces it, as for the CPU's recycler. The bomber's
				// crew still flies on at 85 m under that order (T-1082 probe 2:
				// cmd 10, 25-36 m/s, circling 8-60 m around the pilot), so on
				// its next pass the crew bails out as in the engine's own rescue
				// and the empty craft is landed (Deploy works on an empty VSR
				// flyer, T-1081 probe v4); the pilot boards it on the ground.
				if(!HasPilot(craft)) Deploy(craft);
				else if(job.landed == 0) SetCommand(craft, CMD_DEPLOY, 1);
				else
				{
					Stop(craft, 1);
					HopOut(craft);
					job.crewOut = turn ? turn : 1;
					StartLanding(craft, turn, tps);
				}
				job.landed = turn ? turn : 1;
			}
			else if(!job.crewOut && !down && !(job.landed && turn - job.landed < 2 * tps) &&
				(turn - job.ordered >= tps || job.ordered == 0))
			{
				// Refresh the Go To once a second when the pilot moved away from the
				// last aim point; a craft that stands still is sent again.
				const Vector at = GetPosition(pilot);
				const float moved = std::hypot(at.x - job.aimX, at.z - job.aimZ);
				const int cmd = GetCurrentCommand(craft);
				if(job.ordered == 0 || moved > 6.0f || (cmd != CMD_GO && cmd != CMD_RESCUE))
				{
					Goto(craft, at, 1);
					job.aimX = at.x;
					job.aimZ = at.z;
				}
				job.ordered = turn;
			}
		}
		if(done) list.erase(list.begin() + i);
		else ++i;
	}
}

// A native Pick Me Up (CMD_RESCUE) on a drivable craft that has reached the
// team's pilot: seat the pilot when the engine does not. Craft is the one rescue
// unit UnitOrders keeps per team (UpdatePickMeUp), so no world scan. World 0.
template<class Report>
inline void CompleteNativeRescue(int team, Handle craft, Report report)
{
	const Handle pilot = GetPlayerHandle(team);
	if(!pilot || !IsPerson(pilot) || !IsAlive2(pilot) || !craft || craft == pilot || !IsAround(craft)) return;
	if(GetTeamNum(craft) != team || GetCurrentCommand(craft) != CMD_RESCUE) return;
	if(KindOf(craft) == NONE || HasPilot(craft) || FindPickup(craft) || !InBoardRange(craft, pilot)) return;
	if(Board(team, craft)) report(Note{ team, EV_BOARDED, craft });
}

// A native Pick Me Up by an APC, bomber or Archer. VSR flies them high, and
// the engine's crew bails out in the air (T-1081 probe v5: APC at 77 m, 26 m
// from the pilot, the pilot left on the ground). Near the pilot VRV takes the
// order over: a Go To replaces the rescue before the crew jumps, and
// UpdatePickups sets the craft down by the pilot, sends its crew out and
// seats the pilot. World 0.
inline bool AdoptFlyerRescue(int team, Handle craft, int turn, int tps)
{
	const Handle pilot = GetPlayerHandle(team);
	if(!pilot || !IsPerson(pilot) || !IsAlive2(pilot) || !craft || craft == pilot || !Intact(craft)) return false;
	if(GetTeamNum(craft) != team || GetCurrentCommand(craft) != CMD_RESCUE || !IsFlyer(KindOf(craft)) || FindPickup(craft)) return false;
	if(FlatDistance(craft, pilot) > kFLYER_ADOPT) return false;
	if(!StartPickup(team, craft, turn, tps)) return false;
	Pickup *job = FindPickup(craft);
	const Vector at = GetPosition(pilot);
	Goto(craft, at, 1);
	if(job) { job->aimX = at.x; job->aimZ = at.z; job->ordered = turn ? turn : 1; }
	return true;
}

// ---------------------------------------------------------- rig building
static const int kMAX_JOBS = 16;
static const int kITEMS = 10;
static const int kUPGRADE_ITEM = kITEMS + 1; // a job that upgrades the building at its site (Z)
static const float kSITE_LEAVE = 6.0f; // the rig may not move farther from where it started

struct RigJob
{
	int team = 0;
	Handle rig = 0;
	int item = 0;          // 1..10
	char odf[48] = {};
	float siteX = 0, siteY = 0, siteZ = 0;
	float frontX = 0, frontZ = 1;
	float rigX = 0, rigZ = 0;
	int start = 0, done = 0, cost = 0;
	int native = 0;        // the engine builds (EngineRigBuild.h); done is then an estimate
	float seconds = 0.0f;  // the engine's buildTime of the item
};
inline std::vector<RigJob> &Jobs() { static std::vector<RigJob> list; return list; }

inline RigJob *FindJob(Handle rig)
{
	for(auto &job : Jobs()) if(job.rig == rig) return &job;
	return nullptr;
}

// A building the driven rig takes down (X; see "upgrade and demolish" below).
static const int kMAX_DEMOLITIONS = 16;
struct Demolition
{
	int team = 0;
	Handle rig = 0, target = 0;
	int started = 0, done = 0; // turns
	int value = 0;             // scrap the team gets at the end
	int shown = 0;             // the rig shows the construction effect over the building
	float rigX = 0, rigZ = 0;  // where the rig stood
};
inline std::vector<Demolition> &Demolitions() { static std::vector<Demolition> list; return list; }
inline Demolition *FindDemolition(Handle rig)
{
	for(auto &job : Demolitions()) if(job.rig == rig) return &job;
	return nullptr;
}

struct Offer
{
	char odf[48];
	char name[48];
	int cost;
	float seconds;
	bool listed;     // the rig has this slot
	bool unlocked;   // the team has what it needs
};

inline void UnitName(const char *odf, char *out, size_t size)
{
	out[0] = '\0';
	if(!GetODFStringInherited(odf, "GameObjectClass", "unitName", out, static_cast<int>(size)) || !out[0])
		strcpy_s(out, size, odf);
}

// The rig's build list (slots 1..10 -> out[0..9]).
inline int Offers(Handle rig, int team, Offer (&out)[kITEMS])
{
	memset(out, 0, sizeof(out));
	char cfg[64] = "";
	if(!rig || !GetObjInfo(rig, Get_CFG, cfg) || !cfg[0]) return 0;
	const CachedODFInfo *info = GetCachedODFInfo(cfg);
	if(!info || !info->exists) return 0;
	int listed = 0;
	for(int slot = 1; slot <= kITEMS; ++slot)
	{
		const char *odf = info->buildItems[slot];
		if(!odf[0]) continue;
		const CachedODFInfo *item = GetCachedODFInfo(odf);
		if(!item || !item->exists) continue;
		Offer &o = out[slot - 1];
		strcpy_s(o.odf, odf);
		UnitName(odf, o.name, sizeof(o.name));
		o.cost = item->scrapCost > 0 ? item->scrapCost : 0;
		o.seconds = item->buildTime > 0.0f ? item->buildTime : 10.0f;
		o.listed = true;
		o.unlocked = CanTeamBuildODF(team, odf);
		++listed;
	}
	return listed;
}

// A building takes whole 32 m squares, a Kiln four of them (T-1086; 24 m between
// the middles of two let them grow into each other). A site is free when the
// engine has nothing registered on its squares, no constructor builds on them
// and the rig stands outside them.
inline constexpr float kPLAIN_HALF = 24.0f; // half a building the engine gives no squares for

inline bool Solid(Handle h)
{
	char cls[64] = "";
	GetObjInfo(h, Get_GOClass, cls);
	// Loose scrap, powerups, ordnance and beacons never block a site.
	return _stricmp(cls, "CLASS_SCRAP") && _strnicmp(cls, "CLASS_POWERUP", 13) && _stricmp(cls, "CLASS_ORDNANCE") &&
		_stricmp(cls, "CLASS_NAVBEACON");
}

// A flat, clear building site for odf ahead of the rig, the rig's facing
// snapped to a quarter turn the way the engine places buildings. site is what to
// ask the engine for, the very middle of the squares it gives. Deterministic:
// the same fixed candidate order on every machine. World 0.
inline bool FindSite(Handle rig, const char *odf, Vector &site, Vector &front)
{
	using buildsite::Squares;
	Matrix pose;
	GetPosition(rig, pose);
	float fx = pose.front.x, fz = pose.front.z;
	const float level = std::sqrt(fx * fx + fz * fz);
	if(!std::isfinite(level) || level < 0.01f) return false;
	const float aheadX = fx / level, aheadZ = fz / level;
	if(std::fabs(fx) >= std::fabs(fz)) { fx = fx >= 0.0f ? 1.0f : -1.0f; fz = 0.0f; }
	else { fz = fz >= 0.0f ? 1.0f : -1.0f; fx = 0.0f; }
	front = Vector(fx, 0.0f, fz);
	const float facing[3] = { fx, 0.0f, fz }, square = rigbuild::SquareSize();
	const auto preview = [&](float x, float z, float (&placed)[3], Squares &squares) {
		const float ask[3] = { x, TerrainFindFloor(x, z), z };
		return std::isfinite(ask[1]) && rigbuild::Preview(static_cast<int>(rig), odf, ask, facing, placed, &squares);
	};
	// Where the engine puts it; a rig the engine does not build for (a tracked
	// one) takes the asked place.
	const float askX = pose.posit.x + aheadX * 40.0f, askZ = pose.posit.z + aheadZ * 40.0f;
	float first[3] = { askX, 0.0f, askZ };
	Squares at;
	const bool native = preview(askX, askZ, first, at);
	if(!native) at = buildsite::Around(askX, askZ, kPLAIN_HALF, square);

	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	handles.resize(count ? count : 1);
	if(count && !GetAllGameObjectHandles(count, handles.data())) count = 0;
	std::vector<Squares> held;   // under construction, not registered yet
	for(size_t i = 0; i < count; ++i)
	{
		Squares s;
		if(handles[i] && handles[i] != rig && IsAround(handles[i]) && rigbuild::UnderWay(static_cast<int>(handles[i]), s)) held.push_back(s);
	}
	for(const auto &job : Jobs())
		if(!job.native) held.push_back(buildsite::Around(job.siteX, job.siteZ, kPLAIN_HALF, square));

	const auto open = [&](const Squares &s, float x, float z) {
		if(BuildingFootprintDelta(x, z, 8.0f) > 1.25f || rigbuild::Taken(s)) return false;
		for(const Squares &other : held) if(buildsite::Overlap(s, other)) return false;
		for(size_t i = 0; i < count; ++i)
		{
			const Handle h = handles[i];
			if(!h || h == rig || !IsAround(h) || IsPerson(h) || IsCraftButNotPerson(h)) continue;
			const Vector p = GetPosition(h);
			if(buildsite::Gap(s, square, p.x, p.z) <= 0.0f && Solid(h)) return false;
		}
		if(!native) return true;
		// The engine has the last word on where it stands and what it takes.
		float placed[3];
		Squares there;
		return preview(x, z, placed, there) && std::fabs(placed[0] - x) < 0.5f && std::fabs(placed[2] - z) < 0.5f &&
			there.x0 == s.x0 && there.z0 == s.z0 && there.x1 == s.x1 && there.z1 == s.z1;
	};
	Squares taken;
	float x = 0.0f, z = 0.0f;
	if(!buildsite::Pick(at, first[0], first[2], square, pose.posit.x, pose.posit.z, aheadX, aheadZ, open, taken, x, z)) return false;
	site = Vector(x, TerrainFindFloor(x, z), z);
	return true;
}

// REFUSED: the engine turned the build down (power, prerequisites, a unique
// building already standing).
enum StartResult { STARTED = 0, NO_RIG, NO_ITEM, LOCKED, NO_SCRAP, NO_ROOM, BUSY, FULL, REFUSED };

// The team's pilot in Rig orders slot Item (1..10). World 0.
inline StartResult Start(int team, Handle rig, int item, int turn, int tps, RigJob *out = nullptr)
{
	if(team <= 0 || team >= MAX_TEAMS || tps <= 0 || !Intact(rig) ||
		GetPlayerHandle(team) != rig || KindOf(rig) != RIG)
		return NO_RIG;
	if(item < 1 || item > kITEMS) return NO_ITEM;
	if(FindJob(rig) || FindDemolition(rig)) return BUSY;
	if(static_cast<int>(Jobs().size()) >= kMAX_JOBS) return FULL;
	Offer offers[kITEMS];
	Offers(rig, team, offers);
	const Offer &offer = offers[item - 1];
	if(!offer.listed) return NO_ITEM;
	if(!offer.unlocked) return LOCKED;
	if(GetScrap(team) < offer.cost) return NO_SCRAP;
	Vector site, front;
	if(!FindSite(rig, offer.odf, site, front)) return NO_ROOM;
	RigJob job;
	job.team = team;
	job.rig = rig;
	job.item = item;
	strcpy_s(job.odf, offer.odf);
	job.siteX = site.x; job.siteY = site.y; job.siteZ = site.z;
	job.frontX = front.x; job.frontZ = front.z;
	const Vector at = GetPosition(rig);
	job.rigX = at.x; job.rigZ = at.z;
	job.start = turn;
	// The engine's own build: it pays and draws the rig's beams (ISDF, Hadean)
	// or the rising chrome (Scion). A rig it cannot drive here builds the VRV way.
	float seconds = offer.seconds;
	const int before = GetScrap(team);
	const float place[3] = { site.x, site.y, site.z }, facing[3] = { front.x, 0.0f, front.z };
	float placed[3] = { site.x, site.y, site.z };
	const rigbuild::BeginResult begun = rigbuild::Begin(static_cast<int>(rig), job.odf, place, facing, &seconds, &placed);
	if(begun == rigbuild::REFUSED || begun == rigbuild::BAD_PLACE)
	{
		// A build the engine paid for and then dropped gave back only the
		// scrapValue: nothing may be lost on a refusal.
		const int lost = before - GetScrap(team);
		if(lost > 0) AddScrap(team, lost);
		return begun == rigbuild::REFUSED ? REFUSED : NO_ROOM;
	}
	job.native = begun == rigbuild::BEGUN ? 1 : 0;
	if(job.native) { job.siteX = placed[0]; job.siteY = placed[1]; job.siteZ = placed[2]; }
	if(!std::isfinite(seconds) || seconds <= 0.0f) seconds = offer.seconds;
	job.seconds = seconds;
	job.done = turn + (std::max)(1, static_cast<int>(std::lround(seconds * tps)));
	if(job.native) job.cost = (std::max)(0, before - GetScrap(team));
	else
	{
		job.cost = offer.cost;
		if(job.cost > 0) AddScrap(team, -job.cost);
	}
	Jobs().push_back(job);
	if(out) *out = job;
	return STARTED;
}

enum JobEvent { JOB_BUILT = 1, JOB_CANCELLED, JOB_FAILED };
struct JobNote { int team; JobEvent event; Handle rig; Handle building; char odf[48]; int cost; int upgrade; };

// World 0, every turn: a job whose rig left, undeployed or died refunds; a
// finished one places the building. An engine build places itself; this only
// cancels it when the rig walks off or undeploys (the engine refunds) and
// reports how it ended. The pilot stepping out of a deployed rig leaves the
// build running, as for the engine's own rigs.
template<class Report>
inline void UpdateJobs(int turn, Report report)
{
	auto &list = Jobs();
	for(size_t i = 0; i < list.size();)
	{
		RigJob &job = list[i];
		JobNote note{ job.team, JOB_BUILT, job.rig, 0, {}, job.cost, job.item == kUPGRADE_ITEM ? 1 : 0 };
		strcpy_s(note.odf, job.odf);
		bool done = false;
		const bool alive = Intact(job.rig) && GetTeamNum(job.rig) == job.team;
		float moved = 1.0e9f;
		if(alive) { const Vector at = GetPosition(job.rig); moved = std::hypot(at.x - job.rigX, at.z - job.rigZ); }
		if(job.native)
		{
			const rigbuild::State state = alive ? rigbuild::Query(static_cast<int>(job.rig)) : rigbuild::State{};
			if(!alive || !state.rig)
			{
				// The build went with the rig; nothing comes back.
				note.event = JOB_CANCELLED;
				note.cost = 0;
				report(note);
				done = true;
			}
			else if(moved > kSITE_LEAVE || IsUnDeploying(job.rig))
			{
				// CancelBuild gives back only the ODF's scrapValue; the
				// player gets the whole price back, as on the VRV path.
				const int before = GetScrap(job.team);
				rigbuild::Cancel(static_cast<int>(job.rig));
				const int back = GetScrap(job.team) - before;
				if(job.cost > back) AddScrap(job.team, job.cost - back);
				note.event = JOB_CANCELLED;
				report(note);
				done = true;
			}
			else if(!state.active && !state.pending)
			{
				// FinishBuild leaves the elapsed time at the build's length;
				// anything else stopped it (the engine refunded a paid one).
				note.event = state.elapsed + 0.05f >= job.seconds ? JOB_BUILT : JOB_CANCELLED;
				report(note);
				done = true;
			}
		}
		else if(!alive || moved > kSITE_LEAVE || IsUnDeploying(job.rig))
		{
			if(job.cost > 0) AddScrap(job.team, job.cost);
			note.event = JOB_CANCELLED;
			report(note);
			done = true;
		}
		else if(turn >= job.done)
		{
			// Front on a quarter turn; right = up x front.
			const Matrix m(Vector(job.frontZ, 0.0f, -job.frontX), Vector(0.0f, 1.0f, 0.0f), Vector(job.frontX, 0.0f, job.frontZ),
				Vector(job.siteX, TerrainFindFloor(job.siteX, job.siteZ), job.siteZ));
			const Handle built = BuildObject(job.odf, job.team, m);
			if(built)
			{
				note.building = built;
				note.event = JOB_BUILT;
			}
			else
			{
				if(job.cost > 0) AddScrap(job.team, job.cost);
				note.event = JOB_FAILED;
			}
			report(note);
			done = true;
		}
		if(done) list.erase(list.begin() + i);
		else ++i;
	}
}

// Share of the job finished (0..1), -1 without one.
inline float Progress(Handle rig, int turn)
{
	const RigJob *job = FindJob(rig);
	if(job && job->native)
	{
		const rigbuild::State state = rigbuild::Query(static_cast<int>(rig));
		const float length = state.duration > 0.0f ? state.duration : job->seconds;
		if(!state.rig || !(length > 0.0f)) return -1.0f;
		if(!state.active && !state.pending) return 1.0f;
		const float share = state.elapsed / length;
		return share < 0.0f ? 0.0f : share > 1.0f ? 1.0f : share;
	}
	if(!job || job->done <= job->start) return -1.0f;
	const float share = static_cast<float>(turn - job->start) / static_cast<float>(job->done - job->start);
	return share < 0.0f ? 0.0f : share > 1.0f ? 1.0f : share;
}

// ---------------------------------------------------------------- repairs
// A constructor brings a damaged friendly building back to full health. The
// price is the building's scrapCost times the share of health it lacks when the
// repair begins (a 50-scrap Gun Tower at half health: 25), paid then; health
// comes back once a second, a full repair taking the building's buildTime (at
// least kREPAIR_MIN_SECONDS). The rig moving away, the building dying or the
// rig dying stops it and refunds the share not yet restored. An AI constructor
// drives to the building first; the player's own one must stand in reach.
static const int kMAX_REPAIRS = 16;
static const float kREPAIR_REACH = 45.0f;      // rig to building centre, across
static const float kREPAIR_LEAVE = 55.0f;      // farther stops a repair under way
static const int kREPAIR_TRAVEL_SECONDS = 150; // an AI rig that never arrives gives up
static const int kREPAIR_MIN_SECONDS = 8;

struct Repair
{
	int team = 0;
	Handle rig = 0, target = 0;
	int until = 0;    // travel gives up at this turn
	int ordered = 0;  // turn of the last Go To
	int started = 0;  // turn the repair began; 0 while the rig travels
	int cost = 0;     // scrap paid
	int total = 0;    // health to restore
	int healed = 0;
	int step = 0;     // health per second
	int driven = 0;   // the team's player sat in the rig at the order
	int shown = 0;    // the rig shows the engine's construction effect over the target
};
inline std::vector<Repair> &Repairs() { static std::vector<Repair> list; return list; }

inline Repair *FindRepair(Handle rig)
{
	for(auto &job : Repairs()) if(job.rig == rig) return &job;
	return nullptr;
}

// After a load the engine brings back the rigs' construction effects with the
// save; one a repair no longer owns (the VRV state did not load) is taken off
// once, in UpdateDrivable (SweepShows).
inline bool &SweepPending() { static bool pending = false; return pending; }

// A structure of the team or an ally: buildings and gun towers.
inline bool IsRepairable(int team, Handle h)
{
	if(!h || !IsAround(h) || IsPerson(h) || GetCurHealth(h) <= 0 || GetMaxHealth(h) <= 0) return false;
	const int owner = GetTeamNum(h);
	if(owner <= 0 || (owner != team && !IsTeamAllied(team, owner))) return false;
	if(IsBuilding(h)) return true;
	char cls[64] = "";
	return GetObjInfo(h, Get_GOClass, cls) && !_stricmp(cls, "CLASS_TURRET");
}
inline bool IsDamaged(Handle h) { return GetCurHealth(h) > 0 && GetCurHealth(h) < GetMaxHealth(h); }

// The price of restoring Target now, and how long a full repair takes.
inline int RepairCost(Handle target, int *missing = nullptr, int *seconds = nullptr)
{
	const long most = GetMaxHealth(target), now = GetCurHealth(target);
	const long lack = most > 0 && now < most ? most - now : 0;
	char cfg[64] = "";
	const CachedODFInfo *info = GetObjInfo(target, Get_CFG, cfg) && cfg[0] ? GetCachedODFInfo(cfg) : nullptr;
	const int scrap = info && info->exists && info->scrapCost > 0 ? info->scrapCost : 0;
	const float build = info && info->exists && info->buildTime > 0.0f ? info->buildTime : 0.0f;
	if(missing) *missing = static_cast<int>(lack);
	if(seconds) *seconds = (std::max)(kREPAIR_MIN_SECONDS, static_cast<int>(std::lround(build)));
	if(!lack || !scrap) return 0;
	const long long share = (static_cast<long long>(scrap) * lack + most / 2) / most;
	return share < 1 ? 1 : static_cast<int>(share);
}

// This machine's pick of a structure for an order: the player's target when
// accept takes it, else the one the player looks at, else (nearest > 0) the
// one nearest the rig within that range. Local input only; the chosen handle
// travels in the order.
template<class Accept>
inline Handle PickStructure(int team, Handle rig, Accept accept, float nearest)
{
	const Handle player = GetPlayerHandle(team);
	const Handle locked = GetUserTarget(team);
	if(locked && accept(locked)) return locked;
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	static std::vector<Handle> all;
	all.resize(count ? count : 1);
	if(!count || !GetAllGameObjectHandles(count, all.data())) return 0;
	Vector eye = player ? GetPosition(player) : Vector(0, 0, 0), look(0, 0, 1);
	if(player) GetLookFront(player, look);
	Handle seen = 0, closest = 0;
	float bestDot = 0.985f, bestNear = nearest;
	const Vector from = GetPosition(rig);
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = all[i];
		if(!h || !accept(h)) continue;
		const Vector at = GetPosition(h);
		if(player)
		{
			const float dx = at.x - eye.x, dy = at.y - eye.y, dz = at.z - eye.z;
			const float range = std::sqrt(dx * dx + dy * dy + dz * dz);
			if(range > 1.0f && range < 500.0f)
			{
				const float dot = (dx * look.x + dy * look.y + dz * look.z) / range;
				if(dot > bestDot) { bestDot = dot; seen = h; }
			}
		}
		const float d = std::hypot(at.x - from.x, at.z - from.z);
		if(d < bestNear) { bestNear = d; closest = h; }
	}
	return seen ? seen : closest;
}

// A Repair order's pick: a damaged friendly structure, the nearest within 400 m.
inline Handle PickRepairTarget(int team, Handle rig)
{
	return PickStructure(team, rig, [team](Handle h) { return IsRepairable(team, h) && IsDamaged(h); }, 400.0f);
}

enum RepairResult { REPAIR_STARTED = 0, REPAIR_COMING, REPAIR_NO_RIG, REPAIR_NO_TARGET, REPAIR_WHOLE,
	REPAIR_TOO_FAR, REPAIR_NO_SCRAP, REPAIR_BUSY, REPAIR_FULL };
enum RepairEvent { RP_BEGAN = 1, RP_DONE, RP_STOPPED, RP_NO_SCRAP, RP_GAVE_UP };
struct RepairNote { int team; RepairEvent event; Handle rig; Handle target; int cost; int refund; };

// The constructor's own construction loop (both races' rigs carry "cons";
// the engine plays it while a rig builds). Visual only.
inline void RepairAnimation(Handle rig)
{
	if(!rig || !IsAround(rig)) return;
	if(SetAnimation(rig, "cons", 0) > 0.0f) StartAnimation(rig);
}

// The engine's construction effect follows the repair: the share of the
// health owed by now, by the clock the repair heals on.
inline float RepairShare(const Repair &job, int turn, int tps)
{
	if(!job.started || job.total <= 0 || job.step <= 0 || tps <= 0 || turn <= job.started) return 0.0f;
	const float share = static_cast<float>(turn - job.started) * static_cast<float>(job.step) /
		(static_cast<float>(job.total) * static_cast<float>(tps));
	return share > 1.0f ? 1.0f : share;
}
inline void HideRepair(Repair &job)
{
	if(job.shown) rigbuild::Hide(static_cast<int>(job.rig));
	job.shown = 0;
}

// The rig stands in reach: pay and start. World 0.
inline bool BeginRepair(Repair &job, int turn)
{
	int missing = 0, seconds = kREPAIR_MIN_SECONDS;
	const int cost = RepairCost(job.target, &missing, &seconds);
	if(missing <= 0) return false;
	if(GetScrap(job.team) < cost) return false;
	if(cost > 0) AddScrap(job.team, -cost);
	job.cost = cost;
	job.total = missing;
	job.healed = 0;
	const long most = GetMaxHealth(job.target);
	job.step = static_cast<int>((std::max)(1L, (most + seconds - 1) / seconds));
	job.started = turn ? turn : 1;
	if(!job.driven && IsAround(job.rig)) LookAt(job.rig, job.target, 1);
	RepairAnimation(job.rig);
	// The beams (ISDF, Hadean) or the chrome (Scion) of a build over the
	// building, unpaid and held short of finishing (EngineRigBuild.h Show).
	job.shown = rigbuild::Show(static_cast<int>(job.rig), static_cast<int>(job.target)) ? 1 : 0;
	return true;
}

// A Repair order of Team's Rig on Target. World 0.
inline RepairResult OrderRepair(int team, Handle rig, Handle target, int turn, int tps, RepairNote *began = nullptr)
{
	if(team <= 0 || team >= MAX_TEAMS || tps <= 0 || !rig || !IsAround(rig) || !IsAlive2(rig) ||
		GetTeamNum(rig) != team || KindOf(rig) != RIG)
		return REPAIR_NO_RIG;
	const bool driven = GetPlayerHandle(team) == rig;
	if(!driven && IsPlayer(rig)) return REPAIR_NO_RIG;
	if(!IsRepairable(team, target)) return REPAIR_NO_TARGET;
	if(!IsDamaged(target)) return REPAIR_WHOLE;
	if(FindJob(rig) || FindDemolition(rig)) return REPAIR_BUSY;
	for(const auto &job : Demolitions()) if(job.target == target) return REPAIR_BUSY;
	auto &list = Repairs();
	for(const auto &job : list) if(job.rig != rig && job.target == target) return REPAIR_BUSY;
	const int cost = RepairCost(target);
	if(GetScrap(team) < cost) return REPAIR_NO_SCRAP;
	const bool inReach = FlatDistance(rig, target) <= kREPAIR_REACH;
	if(driven && !inReach) return REPAIR_TOO_FAR;
	for(size_t i = 0; i < list.size(); ++i)
		if(list[i].rig == rig)
		{
			// A new order replaces the rig's last one; a repair under way refunds what is left.
			Repair &old = list[i];
			if(old.started && old.total > 0 && old.cost > 0)
				AddScrap(old.team, static_cast<int>(static_cast<long long>(old.cost) * (old.total - old.healed) / old.total));
			HideRepair(old);
			list.erase(list.begin() + i);
			break;
		}
	if(static_cast<int>(list.size()) >= kMAX_REPAIRS) return REPAIR_FULL;
	Repair job;
	job.team = team;
	job.rig = rig;
	job.target = target;
	job.driven = driven ? 1 : 0;
	job.until = turn + kREPAIR_TRAVEL_SECONDS * tps;
	if(inReach)
	{
		if(!BeginRepair(job, turn)) return REPAIR_NO_SCRAP;
		list.push_back(job);
		if(began) *began = RepairNote{ team, RP_BEGAN, rig, target, job.cost, 0 };
		return REPAIR_STARTED;
	}
	Goto(rig, GetPosition(target), 1);
	job.ordered = turn ? turn : 1;
	list.push_back(job);
	return REPAIR_COMING;
}

// World 0, every turn.
template<class Report>
inline void UpdateRepairs(int turn, int tps, Report report)
{
	if(tps <= 0) return;
	auto &list = Repairs();
	for(size_t i = 0; i < list.size();)
	{
		Repair &job = list[i];
		RepairNote note{ job.team, RP_STOPPED, job.rig, job.target, job.cost, 0 };
		const auto refund = [&]()
		{
			if(!job.started || job.total <= 0 || job.cost <= 0) return 0;
			const int back = static_cast<int>(static_cast<long long>(job.cost) * (job.total - job.healed) / job.total);
			if(back > 0) AddScrap(job.team, back);
			return back;
		};
		bool done = false;
		// A rig its driver stepped out of keeps repairing; one that never got
		// there needs its crew to drive.
		const bool rigOk = (job.started ? Intact(job.rig) : job.rig && IsAround(job.rig) && IsAlive2(job.rig)) &&
			GetTeamNum(job.rig) == job.team;
		const bool targetOk = IsRepairable(job.team, job.target);
		if(!rigOk || !targetOk)
		{
			note.refund = refund();
			report(note);
			done = true;
		}
		else if(!job.started)
		{
			const int cmd = GetCurrentCommand(job.rig);
			const bool reordered = turn - job.ordered > tps && cmd != CMD_GO && cmd != CMD_NONE;
			if(GetPlayerHandle(job.team) == job.rig || reordered || turn > job.until)
			{
				// The player took the seat, gave a new order, or the rig never got there.
				note.event = turn > job.until ? RP_GAVE_UP : RP_STOPPED;
				report(note);
				done = true;
			}
			else if(FlatDistance(job.rig, job.target) <= kREPAIR_REACH)
			{
				if(!IsDamaged(job.target)) { note.event = RP_DONE; report(note); done = true; }
				else if(!BeginRepair(job, turn)) { note.event = RP_NO_SCRAP; note.cost = RepairCost(job.target); report(note); done = true; }
				else { note.event = RP_BEGAN; note.cost = job.cost; report(note); }
			}
			else if(cmd == CMD_NONE && turn - job.ordered >= 3 * tps)
			{
				// Stopped short (blocked): send it again.
				Goto(job.rig, GetPosition(job.target), 1);
				job.ordered = turn;
			}
		}
		else if(FlatDistance(job.rig, job.target) > kREPAIR_LEAVE)
		{
			note.refund = refund();
			report(note);
			done = true;
		}
		else
		{
			// Health owed by the whole seconds since the start, whatever turn
			// phase this runs in (a start stamped by another counter is clamped).
			if(job.started > turn) job.started = turn;
			const long due = (std::min)(static_cast<long>(job.total),
				static_cast<long>(job.step) * static_cast<long>((turn - job.started) / tps));
			const long lack = GetMaxHealth(job.target) - GetCurHealth(job.target);
			const int give = static_cast<int>((std::min)(due - job.healed, lack));
			if(give > 0) { AddHealth(job.target, give); job.healed += give; }
			if(job.healed >= job.total || GetCurHealth(job.target) >= GetMaxHealth(job.target))
			{
				note.event = RP_DONE;
				note.refund = refund();
				report(note);
				done = true;
			}
			else if(job.shown) rigbuild::Hold(static_cast<int>(job.rig), RepairShare(job, turn, tps));
		}
		if(done) { HideRepair(job); list.erase(list.begin() + i); }
		else ++i;
	}
}

// Once after a load: a rig showing an unpaid build that no repair owns.
inline void SweepShows()
{
	SweepPending() = false;
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	if(!count) return;
	std::vector<Handle> all(count);
	if(!GetAllGameObjectHandles(count, all.data())) return;
	for(size_t i = 0; i < count && i < all.size(); ++i)
	{
		const Handle h = all[i];
		if(!h || KindOf(h) != RIG) continue;
		const rigbuild::State state = rigbuild::Query(static_cast<int>(h));
		if(!state.pending || !state.active || state.paid) continue;
		const Repair *job = FindRepair(h);
		if(job && job->shown) continue;
		const Demolition *down = FindDemolition(h);
		if(down && down->shown) continue;
		rigbuild::Hide(static_cast<int>(h));
	}
}

// Share of the rig's repair done (0..1), -1 without one under way.
inline float RepairProgress(Handle rig)
{
	const Repair *job = FindRepair(rig);
	if(!job || !job->started || job->total <= 0) return -1.0f;
	return static_cast<float>(job->healed) / static_cast<float>(job->total);
}

// ------------------------------------------------------ upgrade and demolish
// T-1082 (owner): the constructor the player drives upgrades (Z) and
// demolishes (X) the team's own buildings the way the engine's own rigs do
// (CMD_UPGRADE 30, CMD_DEMOLISH 31; the AI's tasks 0xb6a97 and 0xb6e91 in
// public 2.0.185). Both need the rig standing deployed with the building in
// reach (kREPAIR_REACH across), and stop when the rig moves or packs up.
//  Upgrade: the engine's own build of the class the building's ODF names in
//  upgradeName (EngineRigBuild.h Upgrade). The upgrade's full price is paid,
//  the construction effect rises over the building, and FinishBuild puts the
//  upgrade in its place under the same handle with the same share of health.
//  A RigJob with item kUPGRADE_ITEM follows it like any engine build.
//  Demolish: the engine's rule. The rig works for the building's buildTime,
//  then the team gets the building's scrapValue and the building goes.
//  CanDemolish = false ([BuildingClass], [TurretCraftClass]) keeps it. The
//  construction effect over the building runs backwards meanwhile.

// A building or gun tower of the team itself.
inline bool IsOwnStructure(int team, Handle h)
{
	return IsRepairable(team, h) && GetTeamNum(h) == team;
}

inline bool CanDemolish(Handle h)
{
	char cfg[64] = "", value[16] = "";
	if(!h || !GetObjInfo(h, Get_CFG, cfg) || !cfg[0]) return false;
	if(!GetODFStringInherited(cfg, IsBuilding(h) ? "BuildingClass" : "TurretCraftClass", "CanDemolish", value, sizeof(value)))
		return true;
	const char c = value[0];
	return !(c == '0' || c == 'f' || c == 'F' || c == 'n' || c == 'N');
}

// The building an upgrade of target makes (the engine's class, a building:
// a recycler building names its vehicle, ibrecy_12svsr -> ivrecy_12svsr).
inline bool UpgradeOf(Handle target, char (&odf)[48], int *cost = nullptr)
{
	odf[0] = '\0';
	if(!target || !IsAround(target) || !rigbuild::UpgradeName(static_cast<int>(target), odf)) return false;
	const CachedODFInfo *info = GetCachedODFInfo(odf);
	if(!info || !info->exists || !info->isBuilding) { odf[0] = '\0'; return false; }
	if(cost) *cost = info->scrapCost > 0 ? info->scrapCost : 0;
	return true;
}

// The Z and X rows' picks: the player's target, else the building looked at;
// Z also takes the nearest upgradable one in reach, X never guesses.
inline Handle PickUpgradeTarget(int team, Handle rig)
{
	return PickStructure(team, rig, [team](Handle h)
	{
		char odf[48];
		return IsOwnStructure(team, h) && UpgradeOf(h, odf);
	}, kREPAIR_REACH);
}
inline Handle PickDemolishTarget(int team, Handle rig)
{
	return PickStructure(team, rig, [team](Handle h) { return IsOwnStructure(team, h); }, 0.0f);
}

// The rig, its building or the building's site is taken by another order.
inline bool StructureBusy(Handle rig, Handle target)
{
	if(FindJob(rig) || FindDemolition(rig) || FindRepair(rig)) return true;
	const Vector where = GetPosition(target);
	for(const auto &job : Jobs())
		if(job.item == kUPGRADE_ITEM && std::hypot(job.siteX - where.x, job.siteZ - where.z) < 1.0f) return true;
	for(const auto &job : Demolitions()) if(job.target == target) return true;
	for(const auto &job : Repairs()) if(job.target == target) return true;
	return false;
}

inline bool DrivenRig(int team, Handle rig, int tps)
{
	return team > 0 && team < MAX_TEAMS && tps > 0 && Intact(rig) && GetPlayerHandle(team) == rig && KindOf(rig) == RIG;
}

enum UpgradeResult { UPGRADE_STARTED = 0, UPGRADE_NO_RIG, UPGRADE_NO_TARGET, UPGRADE_NONE, UPGRADE_UNDEPLOYED,
	UPGRADE_TOO_FAR, UPGRADE_NO_SCRAP, UPGRADE_BUSY, UPGRADE_FULL, UPGRADE_REFUSED };

// The team's pilot in Rig upgrades Target (Z). World 0.
inline UpgradeResult OrderUpgrade(int team, Handle rig, Handle target, int turn, int tps, RigJob *out = nullptr)
{
	if(!DrivenRig(team, rig, tps)) return UPGRADE_NO_RIG;
	if(!IsOwnStructure(team, target)) return UPGRADE_NO_TARGET;
	char odf[48] = "";
	int cost = 0;
	if(!UpgradeOf(target, odf, &cost)) return UPGRADE_NONE;
	{
		// The ODF names the upgrade the engine resolved.
		char cfg[64] = "", named[64] = "";
		if(!GetObjInfo(target, Get_CFG, cfg) || !GetODFStringInherited(cfg, "GameObjectClass", "upgradeName", named, sizeof(named)))
			return UPGRADE_NONE;
		CleanODFName(named);
		if(_stricmp(named, odf) != 0) return UPGRADE_NONE;
	}
	if(!IsDeployed(rig) && !IsDeploying(rig)) return UPGRADE_UNDEPLOYED;
	if(FlatDistance(rig, target) > kREPAIR_REACH) return UPGRADE_TOO_FAR;
	if(StructureBusy(rig, target)) return UPGRADE_BUSY;
	if(static_cast<int>(Jobs().size()) >= kMAX_JOBS) return UPGRADE_FULL;
	if(GetScrap(team) < cost) return UPGRADE_NO_SCRAP;
	const Vector where = GetPosition(target);
	Matrix pose;
	GetPosition(target, pose);
	const int before = GetScrap(team);
	float seconds = 0.0f;
	const rigbuild::BeginResult begun = rigbuild::Upgrade(static_cast<int>(rig), static_cast<int>(target), &seconds);
	if(begun != rigbuild::BEGUN)
	{
		// Whatever the engine took and did not give back is returned.
		const int lost = before - GetScrap(team);
		if(lost > 0) AddScrap(team, lost);
		return begun == rigbuild::NO_CLASS ? UPGRADE_NONE : UPGRADE_REFUSED;
	}
	RigJob job;
	job.team = team;
	job.rig = rig;
	job.item = kUPGRADE_ITEM;
	strcpy_s(job.odf, odf);
	job.siteX = where.x; job.siteY = where.y; job.siteZ = where.z;
	job.frontX = pose.front.x; job.frontZ = pose.front.z;
	const Vector at = GetPosition(rig);
	job.rigX = at.x; job.rigZ = at.z;
	job.start = turn;
	job.native = 1;
	if(!std::isfinite(seconds) || seconds <= 0.0f)
	{
		const CachedODFInfo *info = GetCachedODFInfo(odf);
		seconds = info && info->buildTime > 0.0f ? info->buildTime : 10.0f;
	}
	job.seconds = seconds;
	job.done = turn + (std::max)(1, static_cast<int>(std::lround(seconds * tps)));
	job.cost = (std::max)(0, before - GetScrap(team));
	Jobs().push_back(job);
	if(out) *out = job;
	return UPGRADE_STARTED;
}

// What demolishing target gives back and how long it takes: the engine's
// class values, else the ODF's.
inline void DemolishTerms(Handle target, int &value, float &seconds)
{
	value = 0;
	seconds = 0.0f;
	if(rigbuild::DemolishTerms(static_cast<int>(target), value, seconds)) return;
	char cfg[64] = "", text[32] = "";
	if(!GetObjInfo(target, Get_CFG, cfg) || !cfg[0]) return;
	if(GetODFStringInherited(cfg, "GameObjectClass", "scrapValue", text, sizeof(text))) value = (std::max)(0, atoi(text));
	const CachedODFInfo *info = GetCachedODFInfo(cfg);
	seconds = info && info->exists && info->buildTime > 0.0f ? info->buildTime : 0.0f;
}

enum DemolishResult { DEMOLISH_STARTED = 0, DEMOLISH_NO_RIG, DEMOLISH_NO_TARGET, DEMOLISH_LOCKED, DEMOLISH_UNDEPLOYED,
	DEMOLISH_TOO_FAR, DEMOLISH_BUSY, DEMOLISH_FULL };
enum DemolishEvent { DM_DONE = 1, DM_STOPPED, DM_LOST };
struct DemolishNote { int team; DemolishEvent event; Handle rig; Handle target; int value; };

// The team's pilot in Rig demolishes Target (X). World 0.
inline DemolishResult OrderDemolish(int team, Handle rig, Handle target, int turn, int tps, Demolition *out = nullptr)
{
	if(!DrivenRig(team, rig, tps)) return DEMOLISH_NO_RIG;
	if(!IsOwnStructure(team, target)) return DEMOLISH_NO_TARGET;
	if(!CanDemolish(target)) return DEMOLISH_LOCKED;
	if(!IsDeployed(rig) && !IsDeploying(rig)) return DEMOLISH_UNDEPLOYED;
	if(FlatDistance(rig, target) > kREPAIR_REACH) return DEMOLISH_TOO_FAR;
	if(StructureBusy(rig, target)) return DEMOLISH_BUSY;
	if(static_cast<int>(Demolitions().size()) >= kMAX_DEMOLITIONS) return DEMOLISH_FULL;
	Demolition job;
	job.team = team;
	job.rig = rig;
	job.target = target;
	float seconds = 0.0f;
	DemolishTerms(target, job.value, seconds);
	job.started = turn ? turn : 1;
	job.done = job.started + (std::max)(1, static_cast<int>(std::lround(seconds * tps)));
	const Vector at = GetPosition(rig);
	job.rigX = at.x; job.rigZ = at.z;
	RepairAnimation(rig);
	job.shown = rigbuild::Show(static_cast<int>(rig), static_cast<int>(target)) ? 1 : 0;
	if(job.shown) rigbuild::Hold(static_cast<int>(rig), 1.0f);
	Demolitions().push_back(job);
	if(out) *out = job;
	return DEMOLISH_STARTED;
}

inline float DemolishShare(const Demolition &job, int turn)
{
	if(job.done <= job.started) return 1.0f;
	const float share = static_cast<float>(turn - job.started) / static_cast<float>(job.done - job.started);
	return share < 0.0f ? 0.0f : share > 1.0f ? 1.0f : share;
}
inline void HideDemolition(Demolition &job)
{
	if(job.shown) rigbuild::Hide(static_cast<int>(job.rig));
	job.shown = 0;
}

// World 0, every turn.
template<class Report>
inline void UpdateDemolitions(int turn, Report report)
{
	auto &list = Demolitions();
	for(size_t i = 0; i < list.size();)
	{
		Demolition &job = list[i];
		DemolishNote note{ job.team, DM_STOPPED, job.rig, job.target, 0 };
		bool done = false;
		const bool rigOk = Intact(job.rig) && GetTeamNum(job.rig) == job.team;
		const bool targetOk = job.target && IsAround(job.target) && GetCurHealth(job.target) > 0 && GetTeamNum(job.target) == job.team;
		float moved = 1.0e9f;
		if(rigOk) { const Vector at = GetPosition(job.rig); moved = std::hypot(at.x - job.rigX, at.z - job.rigZ); }
		if(!targetOk)
		{
			note.event = DM_LOST;
			report(note);
			done = true;
		}
		else if(!rigOk || moved > kSITE_LEAVE || IsUnDeploying(job.rig) || (!IsDeployed(job.rig) && !IsDeploying(job.rig)))
		{
			report(note);
			done = true;
		}
		else if(turn >= job.done)
		{
			HideDemolition(job);
			if(job.value > 0) AddScrap(job.team, job.value);
			note.event = DM_DONE;
			note.value = job.value;
			report(note);   // the building still stands for its name
			RemoveObject(job.target);
			done = true;
		}
		else if(job.shown) rigbuild::Hold(static_cast<int>(job.rig), 1.0f - DemolishShare(job, turn));
		if(done) { HideDemolition(job); list.erase(list.begin() + i); }
		else ++i;
	}
}

// ------------------------------------------------------------- packing up
// T-1085 (owner): a building finished, the rig its player drives packs up by
// itself, as if the player pressed Deploy: the list closes and it drives on. An
// upgrade or a demolition leaves it standing for the next target in reach. The
// press goes into the craft's own controls in world 0 on every machine; a rig
// its player packed up first, or gave new work, is left alone.
static const int kPACK_UP_SECONDS = 3; // pressed until it took, at most this long
struct PackUp { Handle rig = 0; int until = 0; };
inline PackUp *PackUps() { static PackUp list[MAX_TEAMS]; return list; }
inline void StartPackUp(int team, Handle rig, int turn, int tps)
{
	if(team <= 0 || team >= MAX_TEAMS || !rig || GetPlayerHandle(team) != rig || !IsDeployed(rig)) return;
	PackUps()[team] = PackUp{ rig, turn + kPACK_UP_SECONDS * tps };
}
// done(team, rig, packed) ends each one its player still sits in.
template<class Done>
inline void UpdatePackUps(int turn, Done done)
{
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		PackUp &p = PackUps()[team];
		if(!p.rig) continue;
		const bool driven = GetPlayerHandle(team) == p.rig && Intact(p.rig);
		const bool standing = driven && IsDeployed(p.rig);
		if(!standing || turn > p.until || FindJob(p.rig) || FindRepair(p.rig) || FindDemolition(p.rig))
		{
			if(driven) done(team, p.rig, !standing);
			p = PackUp{};
			continue;
		}
#if defined(VRV_PUBLIC_185)
		Vrv185PressDeploy(p.rig);
#else
		VehicleControls press = {};
		press.deploy = 1;
		SetControls(p.rig, press, CTRL_DEPLOY);
#endif
	}
}

// ------------------------------------------------------- empty craft land
// An APC, bomber or Archer a pilot leaves stays at the height it was driven
// (owner's report). VSR flies them: deployed means set down on the ground,
// and the engine itself deploys one whose crew steps out for a Pick Me Up
// (T-1081 probe: a bomber at 40 m reached 6 m in 3 s). A player stepping out
// gets no such landing, so the empty craft is deployed here. Pushing it down
// with SetVelocity/SetPosition does not work: its hover holds the height
// (probe v3: an APC stayed at 77 m for 20 s). A deployed craft is not told to
// deploy again (that may lift it); one deployed high is followed until it is
// down (a bomber deploys at 10.8 m and sinks to 6 m, probe v4). World 0.
static const float kLAND_CLEARANCE = 1.5f;   // above the floor counts as landed
static const float kLAND_DEPLOYED = 12.0f;   // deployed and this low: down
static const int kLAND_SECONDS = 30;
static const int kLAND_TRIES = 3;            // Deploy again if it did not take
static const int kMAX_LANDINGS = 32;
struct Landing { Handle craft = 0; int until = 0; int check = 0; float was = 0.0f; int step = 0; };
inline std::vector<Landing> &Landings() { static std::vector<Landing> list; return list; }
inline bool InLanding(Handle craft)
{
	for(const auto &l : Landings()) if(l.craft == craft) return true;
	return false;
}

inline bool NeedsLanding(Kind kind) { return IsFlyer(kind); }

inline void StartLanding(Handle craft, int turn, int tps)
{
	if(!craft || !IsAround(craft) || !NeedsLanding(KindOf(craft)) || tps <= 0) return;
	for(auto &l : Landings()) if(l.craft == craft) return;
	if(static_cast<int>(Landings().size()) >= kMAX_LANDINGS) return;
	Landings().push_back(Landing{ craft, turn + kLAND_SECONDS * tps, turn, HeightOf(craft), 0 });
	if(KindOf(craft) == APC) KeepSquad(craft);
}

// Landed(craft, height, deploys) reports each craft that set down or gave up;
// deploys counts the Deploy calls it took.
template<class Landed>
inline void UpdateLandings(int turn, int tps, Landed landed)
{
	if(tps <= 0) return;
	auto &list = Landings();
	for(size_t i = 0; i < list.size();)
	{
		Landing &l = list[i];
		const Handle h = l.craft;
		bool done = !h || !IsAround(h) || HasPilot(h) || IsPlayer(h);
		if(!done)
		{
			const float height = HeightOf(h);
			const bool deployed = IsDeployed(h), deploying = IsDeploying(h);
			if(!std::isfinite(height) || turn > l.until || (deployed && height <= kLAND_DEPLOYED) ||
				(height <= kLAND_CLEARANCE && !deploying))
			{
				landed(h, height, l.step);
				done = true;
			}
			else if(turn >= l.check && !deployed && !deploying && l.step < kLAND_TRIES)
			{
				Deploy(h);
				++l.step;
				l.check = turn + 2 * tps;
			}
		}
		if(done) list.erase(list.begin() + i);
		else ++i;
	}
}

// ---------------------------------------------------- driven service truck
// T-1083: a service truck repairs and rearms through its AI process
// (ServiceProcess), and that process does not run while a player drives it
// (probe driveduty run 2: a Gun Tower and an empty tank within 9 m of the
// driven truck gained nothing). The truck a player drives services as its AI
// would: one patient at a time within its [ServiceTruck] supplyRange
// (buildings a little further: the range counts from their wall), at
// supplyRate per second (else healthRate and ammoRate), the kinds its
// serviceCraft, serviceBuildings, servicePilots, serviceSTs and serviceAllies
// allow, and free, as the native truck. The patient is chosen from the
// synchronized world alone: the one in range that lacks the largest share of
// hull (ammunition counts half), nearer first on a tie. It keeps the truck
// until it is full or leaves the range. World 0 on every machine; nothing is
// saved (the next scan finds the patient again).
static const float kSERVICE_WALL = 12.0f;    // buildings: centre to wall, added to supplyRange
static const float kSERVICE_LEAVE = 6.0f;    // a patient keeps the truck this far past the range
struct ServiceTerms
{
	float range = 20.0f, health = 0.0f, ammo = 0.0f;
	bool craft = true, buildings = true, pilots = false, trucks = false, allies = false;
};
inline ServiceTerms TermsOf(Handle truck)
{
	struct Cached { char cfg[64]; ServiceTerms terms; };
	static std::vector<Cached> cache;
	char cfg[64] = "";
	if(!truck || !GetObjInfo(truck, Get_CFG, cfg) || !cfg[0]) return ServiceTerms{};
	for(const auto &c : cache) if(!_stricmp(c.cfg, cfg)) return c.terms;
	ServiceTerms t;
	const auto number = [&cfg](const char *key, float &out)
	{
		char v[32] = "";
		if(GetODFStringInherited(cfg, "ServiceTruck", key, v, sizeof(v)))
		{
			const float f = static_cast<float>(atof(v));
			if(std::isfinite(f) && f >= 0.0f) out = f;
		}
	};
	const auto flag = [&cfg](const char *key, bool &out)
	{
		char v[16] = "";
		if(GetODFStringInherited(cfg, "ServiceTruck", key, v, sizeof(v))) out = v[0] == '1' || v[0] == 't' || v[0] == 'T';
	};
	float supply = 0.0f;
	number("supplyRange", t.range); number("healthRate", t.health); number("ammoRate", t.ammo); number("supplyRate", supply);
	if(supply > 0.0f) t.health = t.ammo = supply;
	flag("serviceCraft", t.craft); flag("serviceBuildings", t.buildings); flag("servicePilots", t.pilots);
	flag("serviceSTs", t.trucks); flag("serviceAllies", t.allies);
	if(cache.size() < 32) { Cached c{}; strcpy_s(c.cfg, cfg); c.terms = t; cache.push_back(c); }
	return t;
}

struct Duty { Handle truck = 0, patient = 0; int scan = 0; long healed = 0, armed = 0; };
inline Duty *Duties() { static Duty duty[MAX_TEAMS]; return duty; }

// How much a patient lacks (0 full), or a negative value: not one this truck serves.
inline float ServiceNeed(Handle truck, int team, const ServiceTerms &terms, Handle h, float &reach)
{
	if(!h || h == truck || !Intact(h)) return -1.0f;
	const int other = GetTeamNum(h);
	if(other != team && !(terms.allies && other > 0 && IsTeamAllied(team, other))) return -1.0f;
	const bool building = IsBuilding(h), person = !building && IsPerson(h);
	const bool craft = !building && !person && IsCraftButNotPerson(h);
	if(building ? !terms.buildings : person ? !terms.pilots : !craft || !terms.craft) return -1.0f;
	if(craft && !terms.trucks && KindOf(h) == SERVICE) return -1.0f;
	reach = terms.range + (building ? kSERVICE_WALL : 0.0f);
	const long hp = GetCurHealth(h), hpMax = GetMaxHealth(h);
	const long ammo = GetCurAmmo(h), ammoMax = (terms.ammo > 0.0f && craft) ? GetMaxAmmo(h) : 0;
	float need = 0.0f;
	if(terms.health > 0.0f && hpMax > 0 && hp < hpMax) need += 1.0f - static_cast<float>(hp) / static_cast<float>(hpMax);
	if(ammoMax > 0 && ammo < ammoMax) need += 0.5f * (1.0f - static_cast<float>(ammo) / static_cast<float>(ammoMax));
	return need;
}

// Called every `every` turns (UnitOrders runs it every kCHECK_TURNS).
// Served(team, truck, patient, event): 1 a new patient, 2 the patient is full,
// 3 the patient left the range or was lost.
template<class Served>
inline void UpdateDrivenService(int turn, int tps, int every, Served served)
{
	if(tps <= 0 || every <= 0) return;
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		Duty &d = Duties()[team];
		const Handle me = GetPlayerHandle(team);
		const bool driving = me && Intact(me) && KindOf(me) == SERVICE;
		if(!driving || d.truck != me)
		{
			if(d.truck && d.patient) served(team, d.truck, d.patient, 3);
			d = Duty{};
			if(!driving) continue;
			d.truck = me;
		}
		const ServiceTerms terms = TermsOf(me);
		if(terms.health <= 0.0f && terms.ammo <= 0.0f) continue;
		if(d.patient)
		{
			float reach = 0.0f;
			const float need = ServiceNeed(me, team, terms, d.patient, reach);
			if(need < 0.0f || SpaceDistance(me, d.patient) > reach + kSERVICE_LEAVE)
			{
				served(team, me, d.patient, 3);
				d.patient = 0; d.scan = turn + tps;
			}
			else if(need <= 0.0f)
			{
				served(team, me, d.patient, 2);
				d.patient = 0; d.scan = turn;
			}
		}
		if(!d.patient && turn >= d.scan)
		{
			d.scan = turn + tps;
			size_t count = 0;
			GetAllGameObjectHandles(count, NULL);
			std::vector<Handle> all(count);
			Handle best = 0;
			float bestNeed = 0.0f, bestDistance = 0.0f;
			if(count && GetAllGameObjectHandles(count, all.data()))
				for(size_t i = 0; i < count && i < all.size(); ++i)
				{
					// Distance first: most of the map is out of reach.
					const float distance = SpaceDistance(me, all[i]);
					if(distance > terms.range + kSERVICE_WALL) continue;
					float reach = 0.0f;
					const float need = ServiceNeed(me, team, terms, all[i], reach);
					if(need <= 0.0f || distance > reach) continue;
					const bool better = !best || need > bestNeed + 0.001f ||
						(need > bestNeed - 0.001f &&
							(distance < bestDistance || (distance == bestDistance && HandleBefore(all[i], best))));
					if(better)
					{
						best = all[i]; bestNeed = need; bestDistance = distance;
					}
				}
			if(best)
			{
				d.patient = best; d.healed = 0; d.armed = 0;
				served(team, me, best, 1);
			}
		}
		if(!d.patient) continue;
		// Whole points owed since the last call, the same on every machine:
		// rate * turns / tps summed without loss (T-1083 probe 4: a per-turn
		// share called every second turn gave half the rate).
		const auto share = [turn, tps, every](float rate)
		{
			const long long r = static_cast<long long>(rate + 0.5f);
			const long long now = turn > 0 ? turn : 0, was = turn - every > 0 ? turn - every : 0;
			return static_cast<long>((r * now) / tps - (r * was) / tps);
		};
		const long hp = GetCurHealth(d.patient), hpMax = GetMaxHealth(d.patient);
		const long heal = (terms.health > 0.0f && hp < hpMax) ? (std::min)(share(terms.health), hpMax - hp) : 0;
		if(heal > 0) { SetCurHealth(d.patient, hp + heal); d.healed += heal; }
		if(terms.ammo > 0.0f && IsCraftButNotPerson(d.patient))
		{
			const long ammo = GetCurAmmo(d.patient), ammoMax = GetMaxAmmo(d.patient);
			const long arm = (ammoMax > 0 && ammo < ammoMax) ? (std::min)(share(terms.ammo), ammoMax - ammo) : 0;
			if(arm > 0) { SetCurAmmo(d.patient, ammo + arm); d.armed += arm; }
		}
	}
}
inline Handle DrivenPatient(int team) { return team > 0 && team < MAX_TEAMS ? Duties()[team].patient : 0; }

// ---------------------------------------------------------- seat triggers
// T-1083: an APC and a bomber carry no weapon (the APC's fire does nothing,
// probe driveduty-2; the bomber's weaponMask is 00000), so fire in their seat
// is VRV's: the APC's soldiers go out or come back, the bomber drops its
// bomb. UnitOrders samples the synchronized controls every turn (a click can
// be shorter than kCHECK_TURNS) and handles the presses in UpdateDrivable.
// A new seat waits for the trigger to be let go, and a press within
// kTRIGGER_GAP of the last one is the same click (probe seatfire-1: a click
// read twice released the soldiers and called them back at once). World 0.
// The APC's Deploy is sampled too: the engine's own release of the squad
// follows it (kDEPLOY_RELEASE).
static const double kTRIGGER_GAP = 0.4;
static const double kDEPLOY_RELEASE = 2.0;
struct Trigger { Handle craft = 0; unsigned char held = 1, pressed = 0; double last = -1.0, deployAt = -1.0; };
inline Trigger *Triggers() { static Trigger trigger[MAX_TEAMS]; return trigger; }
inline void SampleTriggers()
{
	if(GetCurWorld() != 0) return;
	const double now = GetTime();
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		Trigger &t = Triggers()[team];
		const Handle me = GetPlayerHandle(team);
		if(me != t.craft) { t.craft = me; t.held = 1; t.pressed = 0; t.deployAt = -1.0; }
		if(!me) continue;
		const Kind kind = KindOf(me);
		if(kind != APC && kind != BOMBER) continue;
		const auto controls = GetControls(me);
		if(kind == APC && controls.deploy) t.deployAt = now;
		const bool fire = controls.fire != 0;
		if(fire && !t.held && (t.last < 0.0 || now - t.last >= kTRIGGER_GAP || now < t.last)) { t.pressed = 1; t.last = now; }
		t.held = fire ? 1 : 0;
	}
}
inline bool TakePress(int team)
{
	if(team <= 0 || team >= MAX_TEAMS) return false;
	Trigger &t = Triggers()[team];
	const bool pressed = t.pressed != 0;
	t.pressed = 0;
	return pressed;
}
inline bool DeployedLately(int team, Handle craft)
{
	if(team <= 0 || team >= MAX_TEAMS) return false;
	const Trigger &t = Triggers()[team];
	const double now = GetTime();
	return t.craft == craft && t.deployAt >= 0.0 && now >= t.deployAt && now - t.deployAt <= kDEPLOY_RELEASE;
}

// ---------------------------------------------------------------- APC squad
// T-1083 (owner: the pilots did not get back in, and the deploys spat out
// more and more of them). An APC's soldiers belong to its AI process
// (APCProcess): it releases them on landing and waits for them before it
// lifts off. With a player in the seat that process does not run: every
// Deploy releases a full squad again (probe driveduty-5: 4 soldiers each
// time, ammo still 1/1) and none comes back. VRV keeps the squad of each APC
// a player drives, calls for a pickup or that VRV lands:
//  - fire (a click) releases the soldiers aboard in a ring around the APC, no
//    higher than its SoldierAltitude; the next click calls them back: they
//    run to the APC and board within kSQUAD_BOARD of it; after its
//    maxUndeployTime the ones within kSQUAD_PULL board at once, as the native
//    APC pulls in its stragglers;
//  - Deploy only lands and lifts off: the squad the engine releases on the
//    player's Deploy (or on one VRV gives to land an empty APC) stays aboard,
//    it is taken back at once, and the APC's ammunition (its soldiers) is
//    held at 0 while a player drives it;
//  - soldiers lost are replaced by the team's Recycler, one every
//    kSQUAD_REFILL seconds while the APC stands by it (CanReloadAtRecycler).
// An AI crew in the APC takes the squad back to its own process. World 0;
// UnitOrders saves the squads (HNU6).
static const int kMAX_SQUADS = 16;
static const int kSQUAD_MAX = 16;            // soldierCount is at most 16 (ODF.md)
static const float kSQUAD_RING = 13.0f;      // released soldiers stand this far out
static const float kSQUAD_BOARD = 8.0f;      // a soldier called back boards this close (walks there first)
static const float kSQUAD_BOARD_HEIGHT = 10.0f;
static const float kSQUAD_PULL = 150.0f;     // after maxUndeployTime these board at once
static const float kSQUAD_ADOPT = 40.0f;     // a new soldier this close belongs to the APC
static const float kSQUAD_RELOAD = 60.0f;    // APC to its Recycler, to replenish
static const int kSQUAD_REFILL = 3;          // seconds a soldier
static const int kMAX_NEWBORNS = 64;

struct SquadTerms { char soldier[48] = ""; int count = 0; float altitude = 50.0f, recall = 20.0f; bool recycler = true; };
inline SquadTerms SquadTermsOf(Handle apc)
{
	struct Cached { char cfg[64]; SquadTerms terms; };
	static std::vector<Cached> cache;
	char cfg[64] = "";
	if(!apc || !GetObjInfo(apc, Get_CFG, cfg) || !cfg[0]) return SquadTerms{};
	for(const auto &c : cache) if(!_stricmp(c.cfg, cfg)) return c.terms;
	SquadTerms t;
	char v[48] = "";
	if(GetODFStringInherited(cfg, "APCClass", "soldierType", v, sizeof(v))) strcpy_s(t.soldier, v);
	t.count = 1; // ODF.md default
	if(GetODFStringInherited(cfg, "APCClass", "soldierCount", v, sizeof(v))) t.count = atoi(v);
	t.count = (std::max)(0, (std::min)(t.count, kSQUAD_MAX));
	const auto number = [&cfg, &v](const char *key, float &out)
	{
		if(GetODFStringInherited(cfg, "APCClass", key, v, sizeof(v)))
		{
			const float f = static_cast<float>(atof(v));
			if(std::isfinite(f) && f > 0.0f) out = f;
		}
	};
	number("SoldierAltitude", t.altitude);
	number("maxUndeployTime", t.recall);
	if(GetODFStringInherited(cfg, "APCClass", "CanReloadAtRecycler", v, sizeof(v)))
		t.recycler = !(v[0] == '0' || v[0] == 'f' || v[0] == 'F');
	if(cache.size() < 32) { Cached c{}; strcpy_s(c.cfg, cfg); c.terms = t; cache.push_back(c); }
	return t;
}

struct Squad
{
	Handle apc = 0;
	int team = 0;
	int aboard = 0;
	int recall = 0;   // turn the soldiers were called back (0: not called)
	int refill = 0;   // turn the next soldier joins at the Recycler (0: none due)
	int out = 0;      // soldiers released, in soldier[]
	Handle soldier[kSQUAD_MAX] = {};
};
inline std::vector<Squad> &Squads() { static std::vector<Squad> list; return list; }
inline std::vector<Handle> &Newborns() { static std::vector<Handle> list; return list; }
inline bool &SquadSpawning() { static bool on = false; return on; }
inline Squad *FindSquad(Handle apc)
{
	for(auto &s : Squads()) if(s.apc == apc) return &s;
	return nullptr;
}
// The APC's squad, kept from now on (full when it is new).
inline Squad *TrackSquad(Handle apc)
{
	if(Squad *s = FindSquad(apc)) return s;
	if(!Intact(apc) || KindOf(apc) != APC || static_cast<int>(Squads().size()) >= kMAX_SQUADS) return nullptr;
	const SquadTerms terms = SquadTermsOf(apc);
	if(!terms.soldier[0] || terms.count <= 0) return nullptr;
	Squad s;
	s.apc = apc; s.team = GetTeamNum(apc); s.aboard = terms.count;
	Squads().push_back(s);
	return &Squads().back();
}
inline void KeepSquad(Handle apc) { TrackSquad(apc); }
// UnitOrders::AddObject, world 0: a person that may be an APC's soldier.
inline void NoteNewPerson(Handle h)
{
	if(!h || SquadSpawning() || Squads().empty() || static_cast<int>(Newborns().size()) >= kMAX_NEWBORNS) return;
	if(IsPerson(h)) Newborns().push_back(h);
}

enum SquadEvent { SQ_NONE = 0, SQ_OUT, SQ_RECALL, SQ_ABOARD, SQ_EMPTY, SQ_REFILLED, SQ_JOINED, SQ_TAKEN_BACK, SQ_DROPPED };
struct SquadNote { int team; Handle apc; SquadEvent event; int aboard, out; };

// Sixteen directions round a circle: the release ring with no trigonometry,
// so every machine places the soldiers alike.
static const float kRING[16][2] = {
	{ 1.0f, 0.0f }, { 0.92388f, 0.38268f }, { 0.70711f, 0.70711f }, { 0.38268f, 0.92388f },
	{ 0.0f, 1.0f }, { -0.38268f, 0.92388f }, { -0.70711f, 0.70711f }, { -0.92388f, 0.38268f },
	{ -1.0f, 0.0f }, { -0.92388f, -0.38268f }, { -0.70711f, -0.70711f }, { -0.38268f, -0.92388f },
	{ 0.0f, -1.0f }, { 0.38268f, -0.92388f }, { 0.70711f, -0.70711f }, { 0.92388f, -0.38268f } };

inline int ReleaseSquad(Squad &s, const SquadTerms &terms)
{
	const Vector at = GetPosition(s.apc);
	const int n = (std::min)(s.aboard, kSQUAD_MAX - s.out);
	int made = 0;
	SquadSpawning() = true;
	for(int i = 0; i < n; ++i)
	{
		const float *dir = kRING[(i * 16 / n) % 16];
		const float x = at.x + dir[0] * kSQUAD_RING, z = at.z + dir[1] * kSQUAD_RING;
		const float floor = TerrainFindFloor(x, z);
		const float y = (std::max)(floor + 1.0f, (std::min)(at.y - 3.0f, floor + terms.altitude));
		const Handle h = BuildObject(terms.soldier, s.team, Vector(x, y, z));
		if(!h) continue;
		s.soldier[s.out++] = h;
		++made;
	}
	SquadSpawning() = false;
	s.aboard -= made;
	s.recall = 0;
	return made;
}
inline int RecallSquad(Squad &s, int turn)
{
	s.recall = turn ? turn : 1;
	for(int i = 0; i < s.out; ++i) Retreat(s.soldier[i], s.apc, 1);
	return s.out;
}
inline bool SoldierAtApc(Handle apc, Handle soldier)
{
	const Vector a = GetPosition(apc), b = GetPosition(soldier);
	return std::hypot(a.x - b.x, a.z - b.z) <= kSQUAD_BOARD && std::fabs(a.y - b.y) <= kSQUAD_BOARD_HEIGHT;
}

// The player's click in the APC it drives. World 0.
template<class Report>
inline void SquadClick(int team, Handle apc, int turn, Report report)
{
	Squad *s = TrackSquad(apc);
	if(!s) return;
	if(s->out > 0)
	{
		const int n = RecallSquad(*s, turn);
		report(SquadNote{ team, apc, SQ_RECALL, s->aboard, n });
	}
	else if(s->aboard <= 0) report(SquadNote{ team, apc, SQ_EMPTY, 0, 0 });
	else
	{
		const int n = ReleaseSquad(*s, SquadTermsOf(apc));
		report(SquadNote{ team, apc, SQ_OUT, s->aboard, n });
	}
}

// World 0, every `every` turns: soldiers the engine released, soldiers lost,
// soldiers coming back, the Recycler's replacements.
template<class Report>
inline void UpdateSquads(int turn, int tps, int every, Report report)
{
	if(tps <= 0 || every <= 0) return;
	auto &list = Squads();
	auto &born = Newborns();
	std::sort(born.begin(), born.end(), HandleBefore);
	for(const Handle h : born)
	{
		if(!h || !IsAround(h) || !IsPerson(h)) continue;
		char cfg[64] = "";
		if(!GetObjInfo(h, Get_CFG, cfg) || !cfg[0]) continue;
		const int team = GetTeamNum(h);
		Squad *owner = nullptr;
		float best = kSQUAD_ADOPT;
		for(auto &s : list)
		{
			if(s.team != team || !Intact(s.apc) || _stricmp(SquadTermsOf(s.apc).soldier, cfg)) continue;
			const float d = SpaceDistance(h, s.apc);
			if(d <= best && (!owner || d < best || HandleBefore(s.apc, owner->apc))) { best = d; owner = &s; }
		}
		if(!owner) continue;
		// The engine releases a squad on the player's Deploy, landing or lifting
		// off, and on a Deploy VRV gives an empty APC it lands (probe
		// seatfire-2: 4 more at each press). Fire is the squad's control, so
		// those stay aboard. Any other soldier (a Barracks', a Recycler's) is
		// left alone.
		const bool driven = GetPlayerHandle(owner->team) == owner->apc;
		const bool engines = driven ? DeployedLately(owner->team, owner->apc) : (FindPickup(owner->apc) || InLanding(owner->apc));
		if(!engines) continue;
		RemoveObject(h);
		report(SquadNote{ owner->team, owner->apc, SQ_TAKEN_BACK, owner->aboard, owner->out });
	}
	born.clear();
	for(size_t i = 0; i < list.size();)
	{
		Squad &s = list[i];
		if(!Intact(s.apc) || GetTeamNum(s.apc) != s.team || (HasPilot(s.apc) && !IsPlayer(s.apc) && !FindPickup(s.apc)))
		{
			// The AI crew's own process takes the soldiers aboard as its ammunition.
			if(Intact(s.apc) && GetTeamNum(s.apc) == s.team) SetCurAmmo(s.apc, s.aboard > 0 ? GetMaxAmmo(s.apc) : 0);
			report(SquadNote{ s.team, s.apc, SQ_DROPPED, s.aboard, s.out });
			list.erase(list.begin() + i);
			continue;
		}
		// Empty ammunition keeps the engine from releasing a squad of its own.
		if(GetPlayerHandle(s.team) == s.apc && GetCurAmmo(s.apc) != 0) SetCurAmmo(s.apc, 0);
		int kept = 0;
		for(int k = 0; k < s.out; ++k)
		{
			const Handle h = s.soldier[k];
			if(h && IsAround(h) && GetCurHealth(h) > 0 && GetTeamNum(h) == s.team) s.soldier[kept++] = h;
		}
		for(int k = kept; k < s.out; ++k) s.soldier[k] = 0;
		s.out = kept;
		const SquadTerms terms = SquadTermsOf(s.apc);
		if(s.recall)
		{
			const bool late = turn - s.recall >= static_cast<int>(terms.recall * static_cast<float>(tps));
			for(int k = 0; k < s.out;)
			{
				const Handle h = s.soldier[k];
				if(SoldierAtApc(s.apc, h) || (late && FlatDistance(s.apc, h) <= kSQUAD_PULL))
				{
					RemoveObject(h);
					++s.aboard;
					s.soldier[k] = s.soldier[--s.out];
					s.soldier[s.out] = 0;
				}
				else ++k;
			}
			if(!s.out || late)
			{
				s.recall = 0;
				report(SquadNote{ s.team, s.apc, SQ_ABOARD, s.aboard, s.out });
			}
			else if(turn > s.recall && (turn - s.recall) % (3 * tps) < every)
				for(int k = 0; k < s.out; ++k) Retreat(s.soldier[k], s.apc, 1); // the APC may have moved
		}
		if(terms.recycler && !s.recall && s.aboard + s.out < terms.count && HeightOf(s.apc) <= kFLYER_LANDED)
		{
			const Handle recycler = GetObjectByTeamSlot(s.team, DLL_TEAM_SLOT_RECYCLER);
			if(recycler && Intact(recycler) && FlatDistance(s.apc, recycler) <= kSQUAD_RELOAD)
			{
				if(!s.refill) s.refill = turn + kSQUAD_REFILL * tps;
				else if(turn >= s.refill)
				{
					++s.aboard;
					s.refill = s.aboard + s.out < terms.count ? turn + kSQUAD_REFILL * tps : 0;
					if(!s.refill) report(SquadNote{ s.team, s.apc, SQ_REFILLED, s.aboard, s.out });
				}
			}
			else s.refill = 0;
		}
		else s.refill = 0;
		++i;
	}
}
inline const Squad *SquadOf(Handle apc) { return FindSquad(apc); }

// ------------------------------------------------------------ driven bomber
// The bomber drops its bomb from its AI process (BomberProcess: an attack
// order, then a reload at the Bomb Bay); a player in the seat had no way to
// drop one (weaponMask 00000). Fire drops the bomber's [BomberClass]
// bombName (the Day Wrecker: a power-up that falls and blows up where it
// lands) under the bomber when it flies at least kBOMB_MIN_HEIGHT up and its
// ammunition is full: that is the load, and the drop empties it. Landed
// within kBOMB_BAY_REACH of its team's Bomb Bay the load comes back in the
// bomber's reloadTime, as for the AI; ammunition pods and service trucks load
// it too, the pocket service and the scrap bonus never do (ScrapRestoreHost.h
// MaxAmmoOf). World 0.
static const float kBOMB_MIN_HEIGHT = 20.0f;
static const float kBOMB_DROP = 6.0f;        // below the hull centre
static const float kBOMB_BAY_REACH = 40.0f;
struct BombTerms { char bomb[48] = "apwrck"; float reload = 5.0f; };
inline BombTerms BombTermsOf(Handle bomber)
{
	struct Cached { char cfg[64]; BombTerms terms; };
	static std::vector<Cached> cache;
	char cfg[64] = "";
	if(!bomber || !GetObjInfo(bomber, Get_CFG, cfg) || !cfg[0]) return BombTerms{};
	for(const auto &c : cache) if(!_stricmp(c.cfg, cfg)) return c.terms;
	BombTerms t;
	char v[48] = "";
	if(GetODFStringInherited(cfg, "BomberClass", "bombName", v, sizeof(v)) && v[0]) strcpy_s(t.bomb, v);
	if(GetODFStringInherited(cfg, "BomberClass", "reloadTime", v, sizeof(v)))
	{
		const float f = static_cast<float>(atof(v));
		if(std::isfinite(f) && f > 0.0f) t.reload = f;
	}
	if(cache.size() < 32) { Cached c{}; strcpy_s(c.cfg, cfg); c.terms = t; cache.push_back(c); }
	return t;
}
enum BombResult { BOMB_AWAY = 0, BOMB_NOT_LOADED, BOMB_LOW, BOMB_FAILED };
inline BombResult DropBomb(int team, Handle bomber, Handle *made)
{
	if(made) *made = 0;
	if(!Intact(bomber) || KindOf(bomber) != BOMBER) return BOMB_FAILED;
	const long ammo = GetCurAmmo(bomber), full = GetMaxAmmo(bomber);
	if(full > 0 && ammo < full) return BOMB_NOT_LOADED;
	if(IsDeployed(bomber) || IsDeploying(bomber) || HeightOf(bomber) < kBOMB_MIN_HEIGHT) return BOMB_LOW;
	const BombTerms terms = BombTermsOf(bomber);
	Vector at = GetPosition(bomber);
	at.y -= kBOMB_DROP;
	const Handle bomb = DoesODFExist(terms.bomb) ? BuildObject(terms.bomb, team, at) : 0;
	if(!bomb) return BOMB_FAILED;
	if(full > 0) SetCurAmmo(bomber, 0);
	if(made) *made = bomb;
	return BOMB_AWAY;
}
// World 0, every `every` turns. Loaded(team, bomber) when the load is back.
template<class Loaded>
inline void UpdateBombLoads(int turn, int tps, int every, Loaded loaded)
{
	if(tps <= 0 || every <= 0) return;
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		const Handle me = GetPlayerHandle(team);
		if(!me || KindOf(me) != BOMBER || HeightOf(me) > kFLYER_LANDED) continue;
		const long ammo = GetCurAmmo(me), full = GetMaxAmmo(me);
		if(full <= 0 || ammo >= full) continue;
		const Handle bay = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_BOMBERBAY);
		if(!bay || !Intact(bay) || FlatDistance(me, bay) > kBOMB_BAY_REACH) continue;
		// The whole load in reloadTime: points owed since the last call, without loss.
		const long long span = static_cast<long long>(BombTermsOf(me).reload * static_cast<float>(tps) + 0.5f);
		const long long den = span > 0 ? span : 1, now = turn > 0 ? turn : 0, was = turn - every > 0 ? turn - every : 0;
		const long owed = static_cast<long>((static_cast<long long>(full) * now) / den - (static_cast<long long>(full) * was) / den);
		const long add = (std::min)(owed, full - ammo);
		if(add > 0) SetCurAmmo(me, ammo + add);
		if(ammo + (add > 0 ? add : 0) >= full) loaded(team, me);
	}
}

// ----------------------------------------------------------------- saving
// Handles are converted by the caller after a load (ConvertHandles).
// withDemolitions: the HNU5 save tail carries the demolitions last (HNU4 not);
// withDuties: HNU6 carries the driven service trucks' patients after them.
// withSeats: HNU7 carries the landings under way, the seat triggers, the rigs
// packing up and the soldiers born since the last check last. A machine that
// joins while an APC its player left comes down must take the squad the engine
// releases then back like every other machine, or its world holds soldiers the
// others do not.
template<class Transfer>
inline bool TransferState(bool loading, Transfer transfer, bool withDemolitions = true, bool withDuties = true, bool withSeats = true)
{
	if(loading)
	{
		SweepPending() = true;
		Landings().clear();
		Newborns().clear();
		for(int t = 0; t < MAX_TEAMS; ++t) { Triggers()[t] = Trigger{}; PackUps()[t] = PackUp{}; }
	}
	int pickups = static_cast<int>(Pickups().size());
	if(!transfer(&pickups, 1) || pickups < 0 || pickups > kMAX_PICKUPS) return false;
	if(loading) Pickups().assign(pickups, Pickup{});
	for(auto &job : Pickups())
	{
		int ints[6] = { job.team, static_cast<int>(job.craft), job.until, job.crewOut, job.ordered, job.landed };
		float floats[2] = { job.aimX, job.aimZ };
		if(!transfer(ints, 6) || !transfer(reinterpret_cast<int *>(floats), 2)) return false;
		if(loading)
		{
			if(ints[0] <= 0 || ints[0] >= MAX_TEAMS) return false;
			job.team = ints[0]; job.craft = static_cast<Handle>(ints[1]); job.until = ints[2];
			job.crewOut = ints[3]; job.ordered = ints[4]; job.landed = ints[5]; job.aimX = floats[0]; job.aimZ = floats[1];
		}
	}
	int jobs = static_cast<int>(Jobs().size());
	if(!transfer(&jobs, 1) || jobs < 0 || jobs > kMAX_JOBS) return false;
	if(loading) Jobs().assign(jobs, RigJob{});
	for(auto &job : Jobs())
	{
		int ints[7] = { job.team, static_cast<int>(job.rig), job.item, job.start, job.done, job.cost, job.native };
		float floats[8] = { job.siteX, job.siteY, job.siteZ, job.frontX, job.frontZ, job.rigX, job.rigZ, job.seconds };
		char odf[48] = {};
		strcpy_s(odf, job.odf);
		if(!transfer(ints, 7) || !transfer(reinterpret_cast<int *>(floats), 8) ||
			!transfer(reinterpret_cast<int *>(odf), static_cast<int>(sizeof(odf) / sizeof(int))))
			return false;
		if(loading)
		{
			odf[sizeof(odf) - 1] = '\0';
			if(ints[0] <= 0 || ints[0] >= MAX_TEAMS || ints[2] < 1 || ints[2] > kUPGRADE_ITEM || ints[4] < ints[3] || ints[5] < 0) return false;
			for(float f : floats) if(!std::isfinite(f)) return false;
			job.team = ints[0]; job.rig = static_cast<Handle>(ints[1]); job.item = ints[2];
			job.start = ints[3]; job.done = ints[4]; job.cost = ints[5]; job.native = ints[6] ? 1 : 0;
			job.siteX = floats[0]; job.siteY = floats[1]; job.siteZ = floats[2];
			job.frontX = floats[3]; job.frontZ = floats[4]; job.rigX = floats[5]; job.rigZ = floats[6]; job.seconds = floats[7];
			strcpy_s(job.odf, odf);
		}
	}
	int repairs = static_cast<int>(Repairs().size());
	if(!transfer(&repairs, 1) || repairs < 0 || repairs > kMAX_REPAIRS) return false;
	if(loading) Repairs().assign(repairs, Repair{});
	for(auto &job : Repairs())
	{
		int ints[12] = { job.team, static_cast<int>(job.rig), static_cast<int>(job.target), job.until, job.ordered,
			job.started, job.cost, job.total, job.healed, job.step, job.driven, job.shown };
		if(!transfer(ints, 12)) return false;
		if(loading)
		{
			if(ints[0] <= 0 || ints[0] >= MAX_TEAMS || ints[6] < 0 || ints[7] < 0 || ints[8] < 0 || ints[8] > ints[7] || ints[9] < 0) return false;
			job.team = ints[0]; job.rig = static_cast<Handle>(ints[1]); job.target = static_cast<Handle>(ints[2]);
			job.until = ints[3]; job.ordered = ints[4]; job.started = ints[5]; job.cost = ints[6];
			job.total = ints[7]; job.healed = ints[8]; job.step = ints[9]; job.driven = ints[10] ? 1 : 0; job.shown = ints[11] ? 1 : 0;
		}
	}
	if(!withDemolitions)
	{
		if(loading) { Demolitions().clear(); for(int t = 0; t < MAX_TEAMS; ++t) Duties()[t] = Duty{}; }
		return true;
	}
	int demolitions = static_cast<int>(Demolitions().size());
	if(!transfer(&demolitions, 1) || demolitions < 0 || demolitions > kMAX_DEMOLITIONS) return false;
	if(loading) Demolitions().assign(demolitions, Demolition{});
	for(auto &job : Demolitions())
	{
		int ints[7] = { job.team, static_cast<int>(job.rig), static_cast<int>(job.target), job.started, job.done, job.value, job.shown };
		float floats[2] = { job.rigX, job.rigZ };
		if(!transfer(ints, 7) || !transfer(reinterpret_cast<int *>(floats), 2)) return false;
		if(loading)
		{
			if(ints[0] <= 0 || ints[0] >= MAX_TEAMS || ints[4] < ints[3] || ints[5] < 0) return false;
			for(float f : floats) if(!std::isfinite(f)) return false;
			job.team = ints[0]; job.rig = static_cast<Handle>(ints[1]); job.target = static_cast<Handle>(ints[2]);
			job.started = ints[3]; job.done = ints[4]; job.value = ints[5]; job.shown = ints[6] ? 1 : 0;
			job.rigX = floats[0]; job.rigZ = floats[1];
		}
	}
	if(!withDuties)
	{
		if(loading) { for(int t = 0; t < MAX_TEAMS; ++t) Duties()[t] = Duty{}; Squads().clear(); Newborns().clear(); }
		return true;
	}
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		Duty &d = Duties()[t];
		int ints[5] = { static_cast<int>(d.truck), static_cast<int>(d.patient), d.scan, static_cast<int>(d.healed), static_cast<int>(d.armed) };
		if(!transfer(ints, 5)) return false;
		if(loading)
		{
			if(ints[3] < 0 || ints[4] < 0) return false;
			d.truck = static_cast<Handle>(ints[0]); d.patient = static_cast<Handle>(ints[1]); d.scan = ints[2];
			d.healed = ints[3]; d.armed = ints[4];
		}
	}
	// HNU6 also carries the APC squads: 6 ints and kSQUAD_MAX soldiers each.
	int squads = static_cast<int>(Squads().size());
	if(!transfer(&squads, 1) || squads < 0 || squads > kMAX_SQUADS) return false;
	if(loading) { Squads().assign(squads, Squad{}); Newborns().clear(); }
	for(auto &s : Squads())
	{
		int ints[6 + kSQUAD_MAX] = { static_cast<int>(s.apc), s.team, s.aboard, s.recall, s.refill, s.out };
		for(int k = 0; k < kSQUAD_MAX; ++k) ints[6 + k] = static_cast<int>(s.soldier[k]);
		if(!transfer(ints, 6 + kSQUAD_MAX)) return false;
		if(loading)
		{
			if(ints[1] <= 0 || ints[1] >= MAX_TEAMS || ints[2] < 0 || ints[2] > kSQUAD_MAX || ints[5] < 0 || ints[5] > kSQUAD_MAX) return false;
			s.apc = static_cast<Handle>(ints[0]); s.team = ints[1]; s.aboard = ints[2];
			s.recall = ints[3]; s.refill = ints[4]; s.out = ints[5];
			for(int k = 0; k < kSQUAD_MAX; ++k) s.soldier[k] = k < s.out ? static_cast<Handle>(ints[6 + k]) : 0;
		}
	}
	if(!withSeats) return true;
	int landings = static_cast<int>(Landings().size());
	if(!transfer(&landings, 1) || landings < 0 || landings > kMAX_LANDINGS) return false;
	if(loading) Landings().assign(landings, Landing{});
	for(auto &l : Landings())
	{
		int ints[4] = { static_cast<int>(l.craft), l.until, l.check, l.step };
		if(!transfer(ints, 4) || !transfer(reinterpret_cast<int *>(&l.was), 1)) return false;
		if(loading)
		{
			if(ints[3] < 0 || ints[3] > kLAND_TRIES || !std::isfinite(l.was)) return false;
			l.craft = static_cast<Handle>(ints[0]); l.until = ints[1]; l.check = ints[2]; l.step = ints[3];
		}
	}
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		Trigger &t = Triggers()[team];
		int ints[3] = { static_cast<int>(t.craft), t.held, t.pressed };
		double times[2] = { t.last, t.deployAt };
		if(!transfer(ints, 3) || !transfer(reinterpret_cast<int *>(times), static_cast<int>(sizeof(times) / sizeof(int)))) return false;
		if(loading)
		{
			if(!std::isfinite(times[0]) || !std::isfinite(times[1])) return false;
			t.craft = static_cast<Handle>(ints[0]); t.held = ints[1] ? 1 : 0; t.pressed = ints[2] ? 1 : 0;
			t.last = times[0]; t.deployAt = times[1];
		}
	}
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		PackUp &p = PackUps()[team];
		int ints[2] = { static_cast<int>(p.rig), p.until };
		if(!transfer(ints, 2)) return false;
		if(loading) { p.rig = static_cast<Handle>(ints[0]); p.until = ints[1]; }
	}
	int born = static_cast<int>(Newborns().size());
	if(!transfer(&born, 1) || born < 0 || born > kMAX_NEWBORNS) return false;
	if(loading) Newborns().assign(born, 0);
	for(auto &h : Newborns())
	{
		int value = static_cast<int>(h);
		if(!transfer(&value, 1)) return false;
		if(loading) h = static_cast<Handle>(value);
	}
	return true;
}
template<class Convert>
inline void ConvertAll(Convert convert)
{
	for(auto &job : Pickups()) convert(job.craft);
	for(auto &job : Jobs()) convert(job.rig);
	for(auto &job : Repairs()) { convert(job.rig); convert(job.target); }
	for(auto &job : Demolitions()) { convert(job.rig); convert(job.target); }
	for(int t = 1; t < MAX_TEAMS; ++t) { convert(Duties()[t].truck); convert(Duties()[t].patient); }
	for(auto &s : Squads()) { convert(s.apc); for(int k = 0; k < s.out; ++k) convert(s.soldier[k]); }
	for(auto &l : Landings()) convert(l.craft);
	for(int t = 1; t < MAX_TEAMS; ++t) { convert(Triggers()[t].craft); convert(PackUps()[t].rig); }
	for(auto &h : Newborns()) convert(h);
}
inline void Reset()
{
	Pickups().clear(); Jobs().clear(); Repairs().clear(); Demolitions().clear(); Landings().clear(); SweepPending() = true;
	for(int t = 0; t < MAX_TEAMS; ++t) { Duties()[t] = Duty{}; Triggers()[t] = Trigger{}; PackUps()[t] = PackUp{}; }
	Squads().clear(); Newborns().clear();
}

} }
#endif
