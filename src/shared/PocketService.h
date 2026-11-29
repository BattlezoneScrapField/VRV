#pragma once

// Pocket service pod charges (T-911, owner request SRC-794; T-1013): a craft
// carries two service charges that repair its hull and reload its ammo as a
// service pod does — the stock pod's 1500/1500, not a whole hull. They come
// back only while the craft stands at a service bay with its hull and ammo
// already whole, or one per service pod the craft drives over (T-914; one
// charge per pod since T-928); Q spends one with 60 s before the next
// (T-1013), and a craft hit in the last 15 s cannot spend one at all. The
// computer spends them on its own repair trips when it has not been hit. The
// mission DLL saves the pool with the craft's handles, so a loaded save keeps
// it.
//
// Pure rules and one registry per craft: no engine types, so
// tools/tests/PocketServiceTests.cpp runs this same header that the mission
// DLL compiles (Test-Automation.ps1).
#include <cmath>
#include <map>
#include <vector>

namespace vrv
{
	namespace pocket
	{
		static const int kMAX_CHARGES = 2;
		static const double kUSE_COOLDOWN = 60.0; // seconds between two uses (T-1013)
		static const double kHIT_BLOCK = 15.0;    // seconds after a hit
		// What one charge gives back: the stock service pod's serviceUp
		// (bz2r_res ISDF apserv.odf, 1500 health and 1500 ammo), not a whole
		// hull (owner, T-1013: "as if a real Service Pod was used").
		static const long kSERVICE_HEAL = 1500;
		// The engine's service pods reach a few craft lengths; the bay a
		// craft must stand at to stock up is the same reach a Defend trip
		// finds its pod at (CpuTactics kSERVICE_HOME, 150 m).
		static const float kBAY_RANGE = 150.0f;

		struct State
		{
			int charges = kMAX_CHARGES;
			double cooldown = 0.0;
		};

		// A save's pool: the records as they stand in the file, raw handles
		// until the objects are back and UnitOrders::PostLoadTail converts
		// them. Not the live pool: the session clears that one when it begins,
		// after the tail is read (AnnouncerHost), so these wait apart from it.
		// Every live craft has a record, so a save of a big mission may need
		// thousands; the engine's own unit bound is the ceiling.
		struct SavedCharge
		{
			int handle = 0, charges = 0, cooldown = 0;
		};
		static const int kMAX_SAVED = 65536;
		inline std::vector<SavedCharge> &Pending()
		{
			static std::vector<SavedCharge> pending;
			return pending;
		}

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

		// A hit within the last kHIT_BLOCK seconds forbids a use. LastHit 0:
		// never hit.
		inline bool HitBlocked(double Now, double LastHit)
		{
			return (LastHit > 0.0) && (Now >= LastHit) && ((Now - LastHit) < kHIT_BLOCK);
		}

		inline bool Ready(const State &S, double Now, double LastHit)
		{
			return (S.charges > 0) && (S.cooldown <= 0.0) && !HitBlocked(Now, LastHit);
		}

		// Zero disables that threshold. Full pools and craft without a pool
		// never trigger a charge, even with the slider at 100%.
		inline bool AtServiceThreshold(long Current, long Maximum, int Percent)
		{
			return (Percent > 0) && (Percent <= 100) && (Maximum > 0) && (Current < Maximum) &&
				(static_cast<long long>(Current) * 100 <= static_cast<long long>(Maximum) * Percent);
		}

		inline bool NeedsAutoService(long Health, long MaxHealth, long Ammo, long MaxAmmo, int HpPercent, int AmmoPercent)
		{
			return AtServiceThreshold(Health, MaxHealth, HpPercent) || AtServiceThreshold(Ammo, MaxAmmo, AmmoPercent);
		}

		inline bool Use(State &S, double Now, double LastHit)
		{
			if(!Ready(S, Now, LastHit))
				return false;
			--S.charges;
			S.cooldown = kUSE_COOLDOWN;
			return true;
		}

		// The cooldown ring's lit arcs (T-918): the blocking timer is the use
		// cooldown or the hit block, whichever lasts longer, each against its
		// own length, so a hit shows a countdown too. 0: nothing blocks.
		inline int RingArcs(const State &S, double Now, double LastHit, int Segments)
		{
			if(Segments <= 0)
				return 0;
			double left = (S.cooldown > 0.0) ? S.cooldown : 0.0, span = kUSE_COOLDOWN;
			if((LastHit > 0.0) && (Now >= LastHit))
			{
				const double hit = kHIT_BLOCK - (Now - LastHit);
				if(hit > left)
				{
					left = hit;
					span = kHIT_BLOCK;
				}
			}
			if((left <= 0.0) || (left >= span))
				return 0;
			int lit = static_cast<int>(std::floor((1.0 - left / span) * Segments));
			if(lit < 0)
				lit = 0;
			if(lit > Segments)
				lit = Segments;
			return lit;
		}

		// The disc of the charge the next use spends (T-920, SRC-802): a use
		// takes the highest carried one, so the right-hand lit disc goes out
		// first and only its ring is drawn. 0: no charge carried.
		inline int NextDisc(int Charges)
		{
			if(Charges <= 0)
				return 0;
			return (Charges < kMAX_CHARGES) ? Charges : kMAX_CHARGES;
		}

		// The disc whose ring shows the use cooldown (T-920, SRC-802; T-935,
		// SRC-816). With a charge carried it is the disc the next use spends.
		// With the pocket empty there is no next use, and the scrap indicator's
		// own ring is the single cooldown on screen, so the pocket draws none:
		// the ring T-931 put on the first disc duplicated the scrap one, which
		// the owner saw as two counters at once. 0: no disc carries the ring.
		inline int RingDisc(int Charges)
		{
			return NextDisc(Charges);
		}

		// A picked-up service pod stocks one charge (T-914, SRC-796; one per
		// pod since T-928, SRC-809): the pod's own repair still happens in
		// the engine. False when the pocket was already whole.
		inline bool StockOne(State &S)
		{
			if(S.charges >= kMAX_CHARGES)
				return false;
			++S.charges;
			return true;
		}

		// Serviced at a bay with nothing left to repair or reload: the craft
		// stocks up to two at once. Any other state leaves the charges alone.
		inline bool Refill(State &S, bool AtBay, bool HullFull, bool AmmoFull)
		{
			if(!AtBay || !HullFull || !AmmoFull || (S.charges >= kMAX_CHARGES))
				return false;
			S.charges = kMAX_CHARGES;
			return true;
		}

		// The computer's own service trip: hurt or dry of ammo.
		inline bool NeedsService(float Health, float Ammo, float MaxAmmo)
		{
			return (Health < 0.30f) || ((MaxAmmo > 0.0f) && (Ammo <= 0.10f));
		}

		// T-1030 (SRC-903): while an AI craft is already driving back to base
		// or a pod for repair/rearm, keep activating available pocket charges
		// across the entire trip until restored to the repair-done threshold.
		inline bool NeedsTripService(float Health, float Ammo, float MaxAmmo)
		{
			return (Health < 0.90f) || ((MaxAmmo > 0.0f) && (Ammo < 0.85f));
		}

		// One charge pool per craft, by its lockstep handle. A new craft
		// starts whole; the session clears the map (AnnouncerHost).
		inline std::map<int, State> &Charges()
		{
			static std::map<int, State> charges;
			return charges;
		}

		// Fast-skip check (T-1030): false immediately when a craft has already
		// spent all charges, without allocating a map entry or trying to use.
		inline bool HasCharges(int Handle)
		{
			if(!Handle)
				return false;
			const auto it = Charges().find(Handle);
			return (it == Charges().end()) || (it->second.charges > 0);
		}

		inline State &Of(int Handle)
		{
			return Charges()[Handle];
		}

		inline void Forget(int Handle)
		{
			Charges().erase(Handle);
		}

		inline void Reset()
		{
			Charges().clear();
		}
	}
}
