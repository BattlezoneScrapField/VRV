#ifndef VRV_JET_BOOST_H__
#define VRV_JET_BOOST_H__

// Alt jet (UnitOrders::PlayerHover): a jetpack for the player's hover craft.
// Pressing Alt near the ground lights a burn: each turn while Alt stays held,
// for at most the burn time, the thrust is added to the craft's vertical
// velocity; the game's own physics (gravity, hover springs) does the rest, so
// the craft is pushed up and arcs back down by itself. No height is aimed at
// or held. One burn per press: after a burn Alt must be let go, and a new
// burn starts only near the ground again, never in the air.
// Engine-free, so the fixture runs it as it is.
namespace JetBoost
{
struct State
{
	int burnLeft; // turns of the burn left, 0 none
	bool armed;   // Alt was let go since the last burn
};
inline void Reset(State &s) { s.burnLeft = 0; s.armed = true; }
// One turn: the vertical speed (m/s) to add. Thrust m/s per second, Burn
// tenths of a second, Ground metres over the ground a burn may start from.
inline float Turn(State &s, bool Held, float HeightOverGround, int Thrust, int Burn, int Ground, int TPS)
{
	if(TPS <= 0)
		TPS = 10;
	if(!Held)
	{
		s.burnLeft = 0;
		s.armed = true;
		return 0.0f;
	}
	if(s.armed && (HeightOverGround <= (float)Ground))
	{
		s.armed = false;
		s.burnLeft = (Burn * TPS + 5) / 10;
		if(s.burnLeft < 1)
			s.burnLeft = 1;
	}
	if(s.burnLeft <= 0)
		return 0.0f;
	--s.burnLeft;
	return (float)Thrust / (float)TPS;
}
}

#endif
