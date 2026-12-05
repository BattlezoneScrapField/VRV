#ifndef VRV_UNTOUCHABLE_H
#define VRV_UNTOUCHABLE_H
#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstring>
#include <unordered_map>
#include <vector>

// T-1016 (SRC-889): Cumulative "Untouchable" mobility buff for all mobile
// units (combat and service). While a unit has not been damaged and is
// actually moving, it builds a linear bonus up to +25% over 5 minutes (300 s),
// multiplying movement and agility stats and reducing effective weight/gravity
// for longer air glide. Any damage at all (including shield-absorbed hits)
// immediately resets the bonus to 0 and locks accumulation for 30 s.
namespace vrv { namespace untouchable {

static constexpr double kRAMP_SECONDS = 300.0;
static constexpr float kMAX_BONUS = 0.25f;
static constexpr double kHIT_LOCKOUT = 30.0;
static constexpr float kMIN_MOVE_SPEED = 1.25f;   // m/s: ignores stationary hover bob/jitter
static constexpr float kMAX_STEP_SPEED = 250.0f;  // m/s: ignores teleports/spawns
static constexpr int kHOVER_FIELDS = 18;
static constexpr int kTRACKED_FIELDS = 6;
static constexpr int kHUD_SEGMENTS = 10;
static constexpr int kMAX_SAVED = 2048;

enum class UnitKind { None, Hover, Tracked, Other };

inline bool SameClass(const char *a, const char *b)
{
	if(!a || !b) return false;
	while(*a && *b)
	{
		if(std::tolower(static_cast<unsigned char>(*a)) != std::tolower(static_cast<unsigned char>(*b)))
			return false;
		++a; ++b;
	}
	return (*a == '\0') && (*b == '\0');
}

inline UnitKind Classify(const char *goClass, bool isCraft, bool isPerson)
{
	if(!isCraft && !isPerson)
		return UnitKind::None;
	if(goClass && (SameClass(goClass, "CLASS_COMMVEHICLE") || SameClass(goClass, "CLASS_COMMVEHICLEH")))
		return UnitKind::None; // Video Editor Camera Pods keep their own physics overrides.
	if(goClass)
	{
		// Exact BZCC Get_GOClass strings (ScriptUtilsExtention.h / VSR ODFs).
		static const char *const kTracked[] = {
			"CLASS_TRACKEDVEHICLE", "CLASS_ASSAULTTANK", "CLASS_SERVICE",
			"CLASS_SCAVENGER", "CLASS_RECYCLERVEHICLE", "CLASS_CONSTRUCTIONRIGT",
			"CLASS_DEPLOYBUILDING", "CLASS_TRACKEDDEPLOYABLE"
		};
		for(const char *name : kTracked)
			if(SameClass(goClass, name))
				return UnitKind::Tracked;
		static const char *const kHover[] = {
			"CLASS_HOVER", "CLASS_WINGMAN", "CLASS_MORPHTANK", "CLASS_ASSAULTHOVER",
			"CLASS_TURRETTANK", "CLASS_SCAVENGERH", "CLASS_SERVICEH", "CLASS_RECYCLERVEHICLEH",
			"CLASS_CONSTRUCTIONRIG", "CLASS_DEPLOYBUILDINGH", "CLASS_TUG", "CLASS_APC",
			"CLASS_ARTILLERY", "CLASS_HOWITZER", "CLASS_MINELAYER", "CLASS_SAV", "CLASS_BOMBER"
		};
		for(const char *name : kHover)
			if(SameClass(goClass, name))
				return UnitKind::Hover;
	}
	return UnitKind::Other;
}

// Reduced-gravity air glide applies strictly to genuinely airborne HoverCraft
// above their hover cushion with non-trivial vertical motion. Never applied to
// TrackedVehicle (e.g. Service Trucks, Scavengers, Assault Tanks, Recyclers),
// Walkers, or grounded/pad-parked craft.
inline bool AirborneGlideEligible(UnitKind kind, float posY, float floorY, float hoverAltitude, float velY)
{
	if(kind != UnitKind::Hover)
		return false;
	if(!std::isfinite(posY) || !std::isfinite(floorY) || !std::isfinite(velY))
		return false;
	const float cushion = (std::isfinite(hoverAltitude) && (hoverAltitude >= 0.0f) && (hoverAltitude <= 50.0f))
		? hoverAltitude : 2.0f;
	return (posY > floorY + cushion + 0.75f) && ((velY < -0.25f) || (velY > 0.75f));
}

struct State
{
	UnitKind kind = UnitKind::None;
	double moveSeconds = 0.0;
	double lockout = 0.0;
	bool hasPos = false;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	bool hasHover = false;
	float hoverBase[kHOVER_FIELDS] = {};
	float hoverLast[kHOVER_FIELDS] = {};
	bool hasTracked = false;
	float trackedBase[kTRACKED_FIELDS] = {};
	float trackedLast[kTRACKED_FIELDS] = {};
	float lastAppliedBonus = -1.0f;
	float loadedAppliedBonus = 0.0f;
	bool lastDeployed = false;
	bool lastPiloted = true;
};

struct SavedState
{
	int handle = 0;
	State state;
};

inline double Charge(const State &s)
{
	if((s.lockout > 0.0) || !(s.moveSeconds > 0.0))
		return 0.0;
	const double c = s.moveSeconds / kRAMP_SECONDS;
	return (c >= 1.0) ? 1.0 : c;
}

inline float Bonus(const State &s)
{
	return static_cast<float>(Charge(s) * kMAX_BONUS);
}

inline float GravityFactor(const State &s)
{
	return 1.0f - Bonus(s);
}

inline void NoteDamage(State &s)
{
	s.moveSeconds = 0.0;
	s.lockout = kHIT_LOCKOUT;
}

inline void Step(State &s, float x, float y, float z, double dt)
{
	if(!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) || !std::isfinite(dt) || (dt <= 0.0) || (dt > 5.0))
		return;
	if(s.lockout > 0.0)
	{
		s.lockout = (s.lockout > dt) ? (s.lockout - dt) : 0.0;
	}
	else if(s.hasPos)
	{
		const float dx = x - s.x, dy = y - s.y, dz = z - s.z;
		const float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
		if((dist >= kMIN_MOVE_SPEED * static_cast<float>(dt)) && (dist <= kMAX_STEP_SPEED * static_cast<float>(dt)))
		{
			s.moveSeconds += dt;
			if(s.moveSeconds > kRAMP_SECONDS)
				s.moveSeconds = kRAMP_SECONDS;
		}
	}
	s.x = x; s.y = y; s.z = z;
	s.hasPos = true;
}

// While a craft has no pilot inside, preserve its individual Untouchable
// progress without accumulating movement or dropping its state. Any active
// damage lockout continues counting down while unpiloted, and position
// sampling resets so empty-hull drift never grants free charge on re-entry.
inline void PauseUnpiloted(State &s, double dt)
{
	s.hasPos = false;
	s.lastPiloted = false;
	if(std::isfinite(dt) && (dt > 0.0) && (dt <= 5.0) && (s.lockout > 0.0))
		s.lockout = (s.lockout > dt) ? (s.lockout - dt) : 0.0;
}

inline void ApplyHover(State &s, float *fields)
{
	if(!fields)
		return;
	// HoverParameters order (CameraPodPhysics.h):
	// 0:setAltitude, 1:accelDragStop, 2:accelDragFull, 3:alphaTrack, 4:alphaDamp,
	// 5:pitchPitch, 6:pitchThrust, 7:rollStrafe, 8:rollSteer,
	// 9:velocForward, 10:velocReverse, 11:velocStrafe, 12:accelThrust,
	// 13:accelBrake, 14:omegaSpin, 15:omegaTurn, 16:alphaSteer, 17:accelJump.
	static constexpr int kScaled[] = { 1, 3, 4, 9, 10, 11, 12, 13, 14, 15, 16, 17 };
	if(!s.hasHover)
	{
		// After a save/join load, the native engine already serialized the boosted
		// hover parameters. Recover the true unboosted baseline before applying
		// Bonus(s) so repeated saves/joins never double-compound physics floats.
		const float denom = (std::isfinite(s.loadedAppliedBonus) && (s.loadedAppliedBonus > 0.0f) && (s.loadedAppliedBonus <= kMAX_BONUS + 1e-4f))
			? (1.0f + s.loadedAppliedBonus) : 1.0f;
		for(int i = 0; i < kHOVER_FIELDS; ++i)
			s.hoverBase[i] = s.hoverLast[i] = fields[i];
		if(denom > 1.0f)
		{
			for(int idx : kScaled)
				if(std::isfinite(fields[idx]))
					s.hoverBase[idx] = fields[idx] / denom;
		}
		s.hasHover = true;
		s.loadedAppliedBonus = 0.0f;
	}
	const float mult = 1.0f + Bonus(s);
	for(int idx : kScaled)
	{
		if(!std::isfinite(fields[idx]))
			continue;
		if(std::fabs(fields[idx] - s.hoverLast[idx]) > 1e-4f)
			s.hoverBase[idx] = fields[idx];
		const float next = s.hoverBase[idx] * mult;
		fields[idx] = next;
		s.hoverLast[idx] = next;
	}
}

inline void ApplyTracked(State &s, float *fields)
{
	if(!fields)
		return;
	// TrackedParameters order (object+0x854..0x868):
	// 0:omegaSpin, 1:omegaTurn, 2:alphaSteer, 3:velocForward, 4:velocReverse, 5:accelThrust.
	if(!s.hasTracked)
	{
		const float denom = (std::isfinite(s.loadedAppliedBonus) && (s.loadedAppliedBonus > 0.0f) && (s.loadedAppliedBonus <= kMAX_BONUS + 1e-4f))
			? (1.0f + s.loadedAppliedBonus) : 1.0f;
		for(int i = 0; i < kTRACKED_FIELDS; ++i)
		{
			s.trackedLast[i] = fields[i];
			s.trackedBase[i] = ((denom > 1.0f) && std::isfinite(fields[i])) ? (fields[i] / denom) : fields[i];
		}
		s.hasTracked = true;
		s.loadedAppliedBonus = 0.0f;
	}
	const float mult = 1.0f + Bonus(s);
	for(int idx = 0; idx < kTRACKED_FIELDS; ++idx)
	{
		if(!std::isfinite(fields[idx]))
			continue;
		if(std::fabs(fields[idx] - s.trackedLast[idx]) > 1e-4f)
			s.trackedBase[idx] = fields[idx];
		const float next = s.trackedBase[idx] * mult;
		fields[idx] = next;
		s.trackedLast[idx] = next;
	}
}

// HUD fill matching Jet & Shield: 0..10 completed vivid #3932FF segments, plus
// the next actively charging segment (1..10) shown in translucent #3932FF while
// building up without damage lockout.
inline void HudSegments(const State &s, int &fullSegments, int &chargingSegment)
{
	const double c = Charge(s);
	if(!(c > 0.0))
	{
		fullSegments = 0;
		chargingSegment = 0;
		return;
	}
	fullSegments = (c >= 1.0 - 1e-6) ? kHUD_SEGMENTS : static_cast<int>(std::floor(c * kHUD_SEGMENTS + 1e-6));
	if(fullSegments < 0) fullSegments = 0;
	if(fullSegments > kHUD_SEGMENTS) fullSegments = kHUD_SEGMENTS;
	chargingSegment = ((s.lockout <= 0.0) && (fullSegments < kHUD_SEGMENTS) &&
		(c > (static_cast<double>(fullSegments) / kHUD_SEGMENTS) + 1e-6)) ? (fullSegments + 1) : 0;
}

inline std::unordered_map<int, State> &States()
{
	static std::unordered_map<int, State> states;
	return states;
}

inline std::unordered_map<int, int> &SeqHandles()
{
	static std::unordered_map<int, int> seqHandles;
	return seqHandles;
}

inline std::vector<SavedState> &Pending()
{
	static std::vector<SavedState> pending;
	return pending;
}

inline void IndexHandle(int handle)
{
	if(!handle)
		return;
	SeqHandles()[handle & 0xfffff] = handle;
}

inline const State *FindState(int handle)
{
	if(!handle)
		return nullptr;
	const auto &states = States();
	auto it = states.find(handle);
	if(it != states.end())
		return &it->second;
	// Prediction worlds 1/2 carry distinct upper world bits with the same
	// low-20-bit object sequence as world 0.
	const auto seqIt = SeqHandles().find(handle & 0xfffff);
	if(seqIt == SeqHandles().end())
		return nullptr;
	it = states.find(seqIt->second);
	return (it != states.end()) ? &it->second : nullptr;
}

inline void NoteDamage(int handle)
{
	if(!handle)
		return;
	IndexHandle(handle);
	NoteDamage(States()[handle]);
}

inline void Forget(int handle)
{
	if(!handle)
		return;
	auto &seq = SeqHandles();
	const auto seqIt = seq.find(handle & 0xfffff);
	if(seqIt != seq.end() && seqIt->second == handle)
		seq.erase(seqIt);
	States().erase(handle);
}

inline void Reset()
{
	States().clear();
	SeqHandles().clear();
}

inline float BonusOf(int handle)
{
	const State *st = FindState(handle);
	return st ? Bonus(*st) : 0.0f;
}

inline UnitKind KindOf(int handle)
{
	const State *st = FindState(handle);
	return st ? st->kind : UnitKind::None;
}

inline bool ReadState(int handle, State &out)
{
	const State *st = FindState(handle);
	if(!st)
		return false;
	out = *st;
	return true;
}

} }
#endif
