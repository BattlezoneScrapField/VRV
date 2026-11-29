#pragma once

// VRV: the ground scrap bonus (T-916, owner request SRC-798; T-1013). While
// the pocket service charges are all spent (PocketService.h), the next ground
// scrap the player's craft takes gives back a tenth of what its hull and its
// ammo are missing: the fuller the craft, the smaller the gain, and a whole
// craft gets nothing and spends nothing. One bonus every 30 s (T-1013), and a
// hit in the last 30 s blocks it, as does having taken the bonus. The HUD
// shows it as the Portable Service Pod row (GaugeHud.h PspHudFiles,
// UnitOrders::PocketHud): the row turns into "use scrap", and the fill bar
// runs white while it is blocked.
//
// Pure rules: no engine calls, so tools/tests/ScrapRestoreTests.cpp runs this
// same header that the mission DLL compiles. The engine side (a scrap pickup
// from the mission's ObjectKilled, the hull and ammo it restores) is
// ScrapRestoreHost.h.
#include <cmath>
#include <map>
#include <vector>
#include "PocketService.h"

namespace vrv
{
	namespace scrap
	{
		static const float kRESTORE = 0.10f;  // of what is missing
		static const double kCOOLDOWN = 30.0; // seconds between two bonuses (T-1013)
		static const double kHIT_BLOCK = 30.0; // seconds after a hit (T-1013)
		// The engine names the craft that took the scrap in ObjectKilled. When
		// it names none, the player's craft must stand this close to the scrap
		// at the pickup instant: the magnet brings it in, so it is a few
		// metres away, and a scavenger collecting farther off is no pickup of
		// the player's.
		static const float kPICKUP_RANGE = 12.0f;
		// The owner's rule for the Q absorb (T-933, SRC-814): the craft must
		// be close enough to a loose scrap to eat it — 15 m. Farther than this
		// there is no absorb and no bonus is spent; the piece is spent with
		// the absorb (T-927, SRC-808).
		static const float kABSORB_RANGE = 15.0f;

		struct State
		{
			double cooldown = 0.0;
		};

		inline void Tick(State &S, double Seconds)
		{
			if(Seconds <= 0.0)
				return;
			S.cooldown -= Seconds;
			// Frame times are sums of 1/TPS rounded in binary; a cooldown
			// within a nanosecond of zero is over, never stuck just above it.
			if(S.cooldown < 1e-9)
				S.cooldown = 0.0;
		}

		// A hit within the last kHIT_BLOCK seconds forbids the bonus (T-1013:
		// 30 s, its own block, longer than the charge's 15 s). LastHit 0:
		// never hit.
		inline bool HitBlocked(double Now, double LastHit)
		{
			return (LastHit > 0.0) && (Now >= LastHit) && ((Now - LastHit) < kHIT_BLOCK);
		}

		// One pool's new value: a tenth of what is missing comes back, rounded
		// to the nearest whole point, so a fuller pool gains less and a pool
		// missing a few points gains nothing at all (no bonus is spent on it).
		// The engine's pools are whole points (SetCurHealth/SetCurAmmo).
		inline long Restored(long Current, long Max)
		{
			if(Max <= Current)
				return Current; // whole, or no maximum to speak of
			const long gain = (long)((Max - Current) * kRESTORE + 0.5f);
			return (gain > 0) ? (Current + gain) : Current;
		}

		// Something to give back: a hurt hull, or a dry ammo pool. An ammo-less
		// unit (a person, a building) counts as full ammo.
		inline bool NeedsRestore(long Health, long MaxHealth, long Ammo, long MaxAmmo)
		{
			return (Restored(Health, MaxHealth) > Health) || (Restored(Ammo, MaxAmmo) > Ammo);
		}

		// Charges: the pocket's carried charges; the bonus is the empty
		// pocket's fallback.
		inline bool Ready(const State &S, double Now, double LastHit, int Charges, bool Missing)
		{
			return (Charges <= 0) && Missing && (S.cooldown <= 0.0) && !HitBlocked(Now, LastHit);
		}

		inline bool Take(State &S, double Now, double LastHit, int Charges, bool Missing)
		{
			if(!Ready(S, Now, LastHit, Charges, Missing))
				return false;
			S.cooldown = kCOOLDOWN;
			return true;
		}

		// Seconds the bonus is still blocked (T-931, SRC-812/813): the 30 s
		// cooldown or the 30 s hit block, whichever lasts longer. 0: free.
		// The value feeds the fill only; the HUD shows no digits.
		inline double BlockLeft(const State &S, double Now, double LastHit)
		{
			double left = (S.cooldown > 0.0) ? S.cooldown : 0.0;
			if((LastHit > 0.0) && (Now >= LastHit))
			{
				const double hit = kHIT_BLOCK - (Now - LastHit);
				if(hit > left)
					left = hit;
			}
			return (left > 0.0) ? left : 0.0;
		}

		// The scrap fill's lit segments (T-926, SRC-807; T-1013): the 30 s
		// cooldown or the 30 s hit block, whichever lasts longer, each against
		// its own length. 0: nothing blocks.
		inline int RingArcs(const State &S, double Now, double LastHit, int Segments)
		{
			if(Segments <= 0)
				return 0;
			const double left = BlockLeft(S, Now, LastHit);
			if(left <= 0.0)
				return 0;
			double span = kCOOLDOWN;
			if((LastHit > 0.0) && (Now >= LastHit))
			{
				const double hit = kHIT_BLOCK - (Now - LastHit);
				if((hit > 0.0) && (hit >= left))
					span = kHIT_BLOCK;
			}
			if(left >= span)
				return 0;
			int lit = static_cast<int>(std::floor((1.0 - left / span) * Segments));
			if(lit < 0)
				lit = 0;
			if(lit > Segments)
				lit = Segments;
			return lit;
		}

		// One bonus timer per craft, by its lockstep handle. A new craft
		// starts ready; the session clears the map (AnnouncerHost), as the
		// pocket pool is cleared.
		inline std::map<int, State> &States()
		{
			static std::map<int, State> states;
			return states;
		}

		inline State &Of(int Handle)
		{
			return States()[Handle];
		}

		inline void Forget(int Handle)
		{
			States().erase(Handle);
		}

		inline void Reset()
		{
			States().clear();
		}

		// Saved scrap cooldowns waiting between LoadTail and PostLoadTail for
		// handle conversion; left untouched by Reset().
		static const int kMAX_SAVED = 4096;
		struct SavedState
		{
			int handle = 0;
			double cooldown = 0.0;
		};
		inline std::vector<SavedState> &Pending()
		{
			static std::vector<SavedState> pending;
			return pending;
		}
	}
}
