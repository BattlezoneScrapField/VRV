#ifndef VRV_WRECK_SPLIT_H
#define VRV_WRECK_SPLIT_H
#include <cmath>

// Split wrecks (the owner; docs/WRECK_SPLIT.md): a craft's wreck may break
// into two pieces, or three after a very heavy killing blow, the piece the
// blow struck breaking off where it struck, smaller for a weaker blow, and
// the pieces fly apart. Engine-free: ClassicWrecks.cpp feeds it the killing
// blow and lockstep random numbers; the pieces' meshes are cut ahead of
// time at the fractions below, so a plan only names one of them.
namespace vrv { namespace split {

// The cuts every wreck mesh is cut at: along the hull's long axis, as a
// fraction of its length from the back (or from the left, where the box is
// wider than long); across it, of its width from the left; three pieces at
// thirds of its length.
static const float kLongCuts[] = { 0.25f, 0.375f, 0.5f, 0.625f, 0.75f };
static const float kSideCuts[] = { 0.3f, 0.5f, 0.7f };
static const int kLONG_CUTS = 5, kSIDE_CUTS = 3;

struct Rules
{
	float chance;      // a split at all, from any killing blow
	float heavyChance; // from a blow of `heavy` power and more
	float heavy;       // power (the blow's damage over the craft's max hull) of a heavy blow
	float threeShare;  // of heavy blows' splits, the share into three
	float middle;      // of splits, the share straight through the middle
	float kick;        // m/s the pieces fly apart at power 1 (0.5 .. 1.5 times by power)
};
inline Rules DefaultRules(void) { return { 0.25f, 0.85f, 0.6f, 0.5f, 0.1f, 4.0f }; }

// The killing blow: its damage over the craft's max hull (0 when unknown),
// and where it struck in the hull box's own axes (x right, y up, z front),
// each -1 .. 1 of the half-extent; known: a place at all.
struct Blow
{
	float power;
	float at[3];
	bool known;
};

enum { WHOLE = 0, LONG = 1, SIDE = 2, THIRDS = 3 };
struct Plan
{
	int kind;   // WHOLE, LONG (two pieces along the long axis), SIDE (two across it), THIRDS
	int cut;    // LONG: index into kLongCuts; SIDE: into kSideCuts
	int broken; // the piece the blow broke off: 0 at the back (left), 1 at the front (right); THIRDS 0 .. 2
	float kick; // m/s the pieces fly apart
};

inline float Clamp01(float v) { return (v < 0.0f) ? 0.0f : (v > 1.0f) ? 1.0f : v; }
// The long axis of a box of half-extents Half: z (2) unless x (0) is
// longer; never the height.
inline int LongAxis(const float Half[3]) { return (Half[0] > Half[2]) ? 0 : 2; }
inline int NearestCut(const float *Cuts, int Count, float Fraction)
{
	int best = 0;
	for(int i = 1; i < Count; ++i)
		if(std::fabs(Cuts[i] - Fraction) < std::fabs(Cuts[best] - Fraction))
			best = i;
	return best;
}

// Where a blow from a point struck a hull box: Local is the point in the
// box's own axes from its centre, Half the box's half-extents. At gets
// where the line from the centre to the point leaves the box, -1 .. 1 of
// each half-extent; false (At all 0) for a point at the centre.
inline bool StruckAt(const float Local[3], const float Half[3], float At[3])
{
	float reach = 0.0f;
	for(int i = 0; i < 3; ++i)
	{
		At[i] = 0.0f;
		if((Half[i] > 0.0f) && (std::fabs(Local[i]) / Half[i] > reach))
			reach = std::fabs(Local[i]) / Half[i];
	}
	if(!(reach > 1.0e-4f))
		return false;
	for(int i = 0; i < 3; ++i)
		if(Half[i] > 0.0f)
		{
			const float a = Local[i] / Half[i] / reach;
			At[i] = (a < -1.0f) ? -1.0f : (a > 1.0f) ? 1.0f : a;
		}
	return true;
}

// R1 .. R3: lockstep random numbers, 0 .. 1 (R1 whether, R2 three pieces,
// R3 through the middle, and which end where the blow's place is unknown).
inline Plan Decide(const Blow &B, const float Half[3], float R1, float R2, float R3, const Rules &R)
{
	Plan plan = { WHOLE, 0, 0, 0.0f };
	const float power = (B.power > 0.0f) ? B.power : 0.0f;
	const float heavy = (R.heavy > 0.0f) ? Clamp01(power / R.heavy) : 1.0f;
	// Most wrecks stay whole; the harder the killing blow, the likelier a split.
	const float chance = R.chance + (R.heavyChance - R.chance) * heavy * heavy;
	if(R1 >= chance)
		return plan;
	plan.kick = R.kick * (0.5f + Clamp01(power));
	const int longAxis = LongAxis(Half), sideAxis = 2 - longAxis;
	const float along = B.known ? B.at[longAxis] : 0.0f, across = B.known ? B.at[sideAxis] : 0.0f;
	if((heavy >= 1.0f) && (R2 < R.threeShare))
	{
		plan.kind = THIRDS;
		plan.broken = (along < -1.0f / 3.0f) ? 0 : (along > 1.0f / 3.0f) ? 2 : 1;
		return plan;
	}
	// The piece struck breaks off: an end of the hull, a quarter of it from
	// a light blow up to half from a heavy one; a side (left or right) where
	// the blow struck the side in the middle third of the length. Now and
	// then the hull breaks straight through the middle.
	const bool sideways = B.known && (std::fabs(across) > std::fabs(along)) && (std::fabs(along) < 1.0f / 3.0f);
	const float where = sideways ? across : along;
	const float size = 0.25f + 0.25f * heavy;
	const bool centre = R3 < R.middle;
	const float roll = centre ? ((R.middle > 0.0f) ? R3 / R.middle : 0.5f) : ((R.middle < 1.0f) ? (R3 - R.middle) / (1.0f - R.middle) : 0.5f);
	const bool front = (B.known && (std::fabs(where) >= 0.15f)) ? (where > 0.0f) : (roll >= 0.5f);
	const float cut = centre ? 0.5f : front ? 1.0f - size : size;
	plan.kind = sideways ? SIDE : LONG;
	plan.cut = sideways ? NearestCut(kSideCuts, kSIDE_CUTS, cut) : NearestCut(kLongCuts, kLONG_CUTS, cut);
	plan.broken = front ? 1 : 0;
	return plan;
}

} }
#endif
