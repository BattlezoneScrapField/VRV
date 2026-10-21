#ifndef VRV_JET_BOOST_H__
#define VRV_JET_BOOST_H__

// Alt jet (UnitOrders::PlayerHover): a jetpack for the player's hover craft.
// Pressing Alt near the ground lights a burn: each turn while Alt stays held,
// for at most the burn time, the thrust is added to the craft's vertical
// velocity; the game's own physics (gravity, hover springs) does the rest, so
// the craft is pushed up and arcs back down by itself. No height is aimed at
// or held. One burn per press: after a burn Alt must be let go, the cooldown
// (counted from the burn's start) must have run out, and a new burn starts
// only near the ground again, never in the air.
// Engine-free, so the fixture runs it as it is.
namespace JetBoost
{
struct State
{
	int burnLeft;  // turns of the burn left, 0 none
	int coolLeft;  // turns until the next burn may start, 0 ready
	int coolTotal; // the cooldown the last burn started, turns
	bool armed;    // Alt was let go since the last burn
};
inline void Reset(State &s) { s.burnLeft = 0; s.coolLeft = 0; s.coolTotal = 0; s.armed = true; }
// Tenths of a second in turns, at least one for a nonzero time.
inline int Turns(int Tenths, int TPS)
{
	const int turns = (Tenths * TPS + 5) / 10;
	return ((Tenths > 0) && (turns < 1)) ? 1 : turns;
}
// One turn: the vertical speed (m/s) to add. Thrust m/s per second, Burn and
// Cool tenths of a second, Ground metres over the ground a burn may start from.
inline float Turn(State &s, bool Held, float HeightOverGround, int Thrust, int Burn, int Cool, int Ground, int TPS)
{
	if(TPS <= 0)
		TPS = 10;
	if(s.coolLeft > 0)
		--s.coolLeft;
	if(!Held)
	{
		s.burnLeft = 0;
		s.armed = true;
		return 0.0f;
	}
	if(s.armed && (s.coolLeft == 0) && (HeightOverGround <= (float)Ground))
	{
		s.armed = false;
		s.burnLeft = Turns(Burn > 0 ? Burn : 1, TPS);
		s.coolTotal = s.coolLeft = Turns(Cool, TPS);
	}
	if(s.burnLeft <= 0)
		return 0.0f;
	--s.burnLeft;
	return (float)Thrust / (float)TPS;
}
// How far the cooldown has run, 0 just lit .. 1 ready.
inline float Readiness(const State &s)
{
	return ((s.coolLeft <= 0) || (s.coolTotal <= 0)) ? 1.0f : 1.0f - (float)s.coolLeft / (float)s.coolTotal;
}
}

#endif
