#ifndef VRV_JET_BOOST_H__
#define VRV_JET_BOOST_H__
#include <cmath>

// Jet (UnitOrders::PlayerJets): a thruster under the players' hover craft.
// Pressing the jet key lights a burn: each turn while it stays held (or,
// latched, until the burn ends), for at most the burn time, the thrust is
// added to the craft's velocity along its own up (UnitOrders): off the
// ground it pushes up, off a wall away from it, tilted in the air the way
// the craft leans, so a pilot who learns it speeds up when needed. The
// game's own physics (gravity, hover springs) does the rest. No height is
// aimed at or held. One burn per press: after a burn the key must be let go
// and the cooldown must have run out. The cooldown is the burn's share of a
// full one (the owner): a whole burn waits the whole cooldown, a tap a
// short one; it grows while the burn lasts and runs once it ends. A start
// height above the ground (Ground) can still hold a burn back; the game's
// rules leave it at 0, anywhere (the owner: veterans will use it).
// Engine-free, so the fixture runs it as it is.
namespace JetBoost
{
// Pilot catapult: 45 degrees above the horizontal look direction, with the
// same impulse magnitude and burn/cooldown clock as a craft's own-up Jet.
inline bool Impulse(bool pilot,float push,const float* up,const float* front,float (&out)[3])
{
	if(!std::isfinite(push) || push<0)return false;
	if(pilot) {
		const float length=std::sqrt(front[0]*front[0]+front[2]*front[2]);
		if(!std::isfinite(length) || length<0.0001f)return false;
		const float along=push*0.7071067811865475f;
		out[0]=front[0]/length*along;out[1]=along;out[2]=front[2]/length*along;
	} else for(int i=0;i<3;++i) {
		if(!std::isfinite(up[i]))return false;
		out[i]=up[i]*push;
	}
	return true;
}
struct State
{
	int burnLeft;  // turns of the burn left, 0 none
	int burnTotal; // turns the burn had when it was lit
	int burnUsed;  // turns of it burnt
	int coolLeft;  // turns until the next burn may start, 0 ready
	int coolTotal; // the cooldown the last burn earned, turns
	bool armed;    // the key was let go since the last burn
};
inline void Reset(State &s) { s.burnLeft = 0; s.burnTotal = 0; s.burnUsed = 0; s.coolLeft = 0; s.coolTotal = 0; s.armed = true; }
// What a jet does. A local game takes the player's own (Esc > Play > Jet >>);
// a network game one set for every player (NetworkRules), latched, so that
// a press counts whole whether the game reports the key held or pressed
// (and so earns the whole cooldown).
struct Rules
{
	bool on;
	int thrust, burn, ground, cool; // m/s per second, tenths of a second, metres (0 anywhere), tenths (after a whole burn)
	bool latch;                     // a press burns the whole burn time
};
// The owner's: 60 m/s each second for at most 0.6 s, 10 s after a whole burn.
inline Rules DefaultRules() { Rules r = { true, 60, 6, 0, 100, false }; return r; }
inline Rules NetworkRules() { Rules r = DefaultRules(); r.latch = true; return r; }
// Tenths of a second in turns, at least one for a nonzero time.
inline int Turns(int Tenths, int TPS)
{
	const int turns = (Tenths * TPS + 5) / 10;
	return ((Tenths > 0) && (turns < 1)) ? 1 : turns;
}
// One turn: the speed (m/s) to add along the craft's up. Thrust m/s per
// second, Burn and Cool tenths of a second (Cool after a whole burn), Ground
// metres over the ground a burn may start from (0: anywhere); Latch: a lit
// burn runs to its end with the key let go.
inline float Turn(State &s, bool Held, float HeightOverGround, int Thrust, int Burn, int Cool, int Ground, int TPS, bool Latch = false)
{
	if(TPS <= 0)
		TPS = 10;
	if(!Held)
	{
		s.armed = true;
		if(!Latch)
			s.burnLeft = 0;
	}
	else if(s.armed && (s.burnLeft == 0) && (s.coolLeft == 0) && ((Ground <= 0) || (HeightOverGround <= (float)Ground)))
	{
		s.armed = false;
		s.burnTotal = s.burnLeft = Turns(Burn > 0 ? Burn : 1, TPS);
		s.burnUsed = 0;
		s.coolTotal = s.coolLeft = 0;
	}
	if(s.burnLeft <= 0)
	{
		if(s.coolLeft > 0)
			--s.coolLeft;
		return 0.0f;
	}
	--s.burnLeft;
	++s.burnUsed;
	// The cooldown so far: the share of the burn used, of a whole one (rounded up).
	s.coolTotal = s.coolLeft = (Turns(Cool, TPS) * s.burnUsed + s.burnTotal - 1) / s.burnTotal;
	return (float)Thrust / (float)TPS;
}
inline float Turn(State &s, bool Held, float HeightOverGround, const Rules &r, int TPS)
{
	return Turn(s, Held, HeightOverGround, r.thrust, r.burn, r.cool, r.ground, TPS, r.latch);
}
// How far the cooldown has run, 0 burning or just burnt .. 1 ready.
inline float Readiness(const State &s)
{
	return ((s.coolLeft <= 0) || (s.coolTotal <= 0)) ? 1.0f : 1.0f - (float)s.coolLeft / (float)s.coolTotal;
}

// The jet keys: two Windows key codes the player binds on VRV's page, as the
// game's own Controls page binds its actions (UnitOrders::JetKeys). After the
// page asks for a key, the first key or mouse button pressed is taken, any
// at all (F13 to F24 too). A key already down as the page asks (the
// click itself) counts only once let go and pressed again. The left mouse
// button works the menu and is never a jet key; the left and right Shift,
// Ctrl and Alt are taken as Shift, Ctrl and Alt, the Windows keys never.
// Esc gives up: the old key stays.
enum { KEY_ESCAPE = 0x1B, KEY_COUNT = 256 };
struct Bind
{
	int slot;                     // the key asked for, 1 or 2; 0 none
	unsigned char up[KEY_COUNT];  // 1: seen let go since the page asked
};
inline void BindStart(Bind &b, int Slot)
{
	b.slot = Slot;
	for(int key = 0; key < KEY_COUNT; ++key) b.up[key] = 0;
}
inline bool Bindable(int Key)
{
	return (Key > 0x01) && (Key < 0xFF) && (Key != 0x03) && (Key != KEY_ESCAPE) && (Key != 0x5B) && (Key != 0x5C) &&
		((Key < 0xA0) || (Key > 0xA5)) && (Key != 0xE7);
}
// One look at the keys; Down(key) is whether the key is down now. The key
// pressed, -1 for Esc, 0 none yet.
template<class Down> inline int BindPick(Bind &b, Down down)
{
	for(int key = 1; key < KEY_COUNT; ++key)
	{
		if((key != KEY_ESCAPE) && !Bindable(key))
			continue;
		if(!down(key)) b.up[key] = 1;
		else if(b.up[key]) return (key == KEY_ESCAPE) ? -1 : key;
	}
	return 0;
}
}

#endif
