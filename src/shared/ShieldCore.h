#ifndef VRV_SHIELD_CORE_H__
#define VRV_SHIELD_CORE_H__

// Shields (UnitOrders::Shields): every craft carries a shield that takes all
// damage before its hull does, a share of its hull (the owner: 10 % to start
// with, so that nobody is much stronger than before). Every hit, through the
// shield or not, starts the recharge again; once it has run without a hit
// the shield is whole again. A shield broken to nothing comes back so,
// whole, after the recharge with no hit in it. The same for every craft and
// every player: in a network game it is the game's simulation, so the rules
// are the same on every machine.
// Engine-free, so the fixture runs it as it is.
namespace Shield
{
struct Rules
{
	bool on;
	int percent;  // of the craft's hull
	int recharge; // seconds without a hit until it is whole again
};
inline Rules DefaultRules() { Rules r = { true, 10, 60 }; return r; }
struct State
{
	float capacity; // hull points it holds whole
	float points;   // hull points it holds now
	int rechargeLeft; // turns until it is whole again, 0 none running
};
inline void Start(State &s, long MaxHull, const Rules &r)
{
	s.capacity = (MaxHull > 0) ? (float)MaxHull * (float)r.percent / 100.0f : 0.0f;
	s.points = s.capacity;
	s.rechargeLeft = 0;
}
// A hit of Damage hull points: what the shield takes (Absorbed) and what
// goes on to the hull (returned). Broke: it took the last of the shield.
inline float Hit(State &s, float Damage, const Rules &r, int TPS, float &Absorbed, bool &Broke)
{
	Absorbed = 0.0f;
	Broke = false;
	if(Damage <= 0.0f)
		return Damage;
	if(TPS <= 0)
		TPS = 10;
	s.rechargeLeft = r.recharge * TPS;
	if(s.points <= 0.0f)
		return Damage;
	Absorbed = (Damage < s.points) ? Damage : s.points;
	s.points -= Absorbed;
	if(s.points <= 0.0f)
	{
		s.points = 0.0f;
		Broke = true;
	}
	return Damage - Absorbed;
}
// One turn of the recharge. True when the shield came back whole from
// nothing this turn (the player's screen flashes for it).
inline bool Turn(State &s)
{
	if(s.rechargeLeft <= 0)
		return false;
	if(--s.rechargeLeft > 0)
		return false;
	const bool back = s.points <= 0.0f;
	s.points = s.capacity;
	return back && (s.capacity > 0.0f);
}
// Which quarter of the shield is left (4 whole, 0 none): a hit that takes it
// into another quarter shows on the craft (UnitOrders::ShieldShimmer), so a
// stream of fire shows it going down without a show for every round.
inline int Quarter(float Points, float Capacity)
{
	if((Capacity <= 0.0f) || (Points <= 0.0f))
		return 0;
	const int q = (int)(Points * 4.0f / Capacity + 0.999f);
	return (q > 4) ? 4 : q;
}
// A shield's look is objects (UnitOrders::ShieldShimmer), and the engine ends
// the game at 4096 objects in the world. Every craft on the map breaking at
// once (T-683: the game's own Da Bomb, 14 glints a craft) made 2783 in one
// turn. So a turn has so many, about two craft's worth, and the rest go
// unseen. 0.35 s of life at 20 turns a second keeps fewer than 200 alive.
const int kGLINTS_PER_TURN = 28;
// How many of Wanted glints the turn still has room for.
inline int TakeGlints(int &Left, int Wanted)
{
	const int granted = (Wanted < Left) ? Wanted : Left;
	if(granted <= 0)
		return 0;
	Left -= granted;
	return granted;
}
// How much of the shield is there, 0 .. 1.
inline float Share(const State &s)
{
	return (s.capacity > 0.0f) ? s.points / s.capacity : 0.0f;
}
// How far the recharge has run, 0 just hit .. 1 whole (Recharge turns long).
inline float Recharged(const State &s, int RechargeTurns)
{
	return ((s.rechargeLeft <= 0) || (RechargeTurns <= 0)) ? 1.0f : 1.0f - (float)s.rechargeLeft / (float)RechargeTurns;
}
}

#endif
