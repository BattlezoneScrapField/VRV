#pragma once

// VRV: the engine side of the ground scrap bonus (ScrapRestore.h, T-916,
// SRC-798). The game calls the mission's ObjectKilled for a scrap a craft
// takes as well as for a craft's death (EXPLOSION_WAVE.md, T-517), so the
// pickup arrives there exactly once, with the scrap still named. The killer
// is the craft that took it when the engine names one; a scavenger's or a
// computer craft's collection names that craft and gives the player nothing.
// Without a killer a human-piloted craft must stand within kPICKUP_RANGE of
// the scrap (GetPosition2: GetPosition reads (0, 0, 0) in ObjectKilled).
// In a network game every peer must reach the same answer, so the taker is a
// synchronized handle and never this peer's own player (T-945).
//
// A bonus changes the lockstep world, so world 0 only, as the pocket charges
// do. The rules themselves are ScrapRestore.h, which has no engine calls.
#include <string.h>
#include <ScriptUtils.h>
#include "CombatEvents.h"
#include "PocketService.h"
#include "ScrapRestore.h"
#include "VrvLog.h"

namespace vrv
{
	namespace scrap
	{
		// The last hit on a craft, as the damage hook recorded it (0: never hit).
		inline double LastHitOf(Handle h)
		{
			const auto &hits = combat::LastHits();
			const auto it = hits.find(h);
			return (it != hits.end()) ? it->second.at : 0.0;
		}

		// The player's pools in the whole points the rules work in.
		inline long HealthOf(Handle h) { return GetCurHealth(h); }
		inline long MaxHealthOf(Handle h) { return GetMaxHealth(h); }
		inline long AmmoOf(Handle h) { return GetCurAmmo(h); }
		// T-1083: a bomber's ammunition is its bomb load, which the Bomb Bay
		// gives back, and an APC's is its soldiers (InternalSoldiersAreAmmo),
		// which VRV keeps (DrivableCraft.h); the pocket and the scrap bonus never
		// refill either (probe seatfire-1: the auto pocket reloaded a bomb 1 s
		// after the drop).
		inline long MaxAmmoOf(Handle h)
		{
			char cls[64] = "";
			if(GetObjInfo(h, Get_GOClass, cls) && (!_stricmp(cls, "CLASS_BOMBER") || !_stricmp(cls, "CLASS_APC")))
				return 0;
			return GetMaxAmmo(h);
		}

		inline bool MissingOf(Handle h)
		{
			return NeedsRestore(HealthOf(h), MaxHealthOf(h), AmmoOf(h), MaxAmmoOf(h));
		}

		// The human-piloted craft nearest the scrap within kPICKUP_RANGE, in
		// canonical shared-sequence order when distances tie. World 0 only.
		inline Handle NearestPlayerCraft(Handle Scrap)
		{
			if((GetCurWorld() != 0) || !Scrap)
				return 0;
			size_t count = 0;
			GetAllGameObjectHandles(count, nullptr);
			if(!count)
				return 0;
			std::vector<Handle> handles(count);
			if(!GetAllGameObjectHandles(count, handles.data()))
				return 0;
			Vector at(0, 0, 0);
			GetPosition2(Scrap, at);
			Handle nearest = 0;
			float nearestDistance = 0.0f;
			unsigned nearestSequence = 0;
			for(Handle h : handles)
			{
				if((h == 0) || (h == Scrap) || !IsAround(h) || !IsAlive2(h))
					continue;
				if(!IsPlayer(h) || !(IsCraftButNotPerson(h) || IsPerson(h)))
					continue;
				Vector here(0, 0, 0);
				GetPosition(h, here);
				const float dx = here.x - at.x, dy = here.y - at.y, dz = here.z - at.z;
				const float distance = dx * dx + dy * dy + dz * dz;
				// The low twenty bits are the shared object sequence; upper
				// slot bits are local to a peer and may not order a decision.
				const unsigned sequence = static_cast<unsigned>(h) & 0xfffffu;
				if(!nearest || (distance < nearestDistance) ||
					((distance == nearestDistance) && (sequence < nearestSequence)))
				{
					nearest = h;
					nearestDistance = distance;
					nearestSequence = sequence;
				}
			}
			return ((nearest != 0) && (nearestDistance <= kPICKUP_RANGE * kPICKUP_RANGE)) ? nearest : 0;
		}

		// The engine reports a scrap picked up: Scrap is the scrap object,
		// Taker the killer the engine named (0: none). True when a human
		// player's craft took it and the bonus was spent.
		inline bool ObservePickup(int World, Handle Scrap, Handle Taker)
		{
			if((World != 0) || !Scrap)
				return false;
			// The entity type is the query the explosion wave proved readable
			// here (T-517); the object class is accepted too.
			char cls[64] = "";
			if(!GetObjInfo(Scrap, Get_EntityType, cls) ||
				(_stricmp(cls, "CLASS_ID_SCRAP") != 0 && _stricmp(cls, "CLASS_SCRAP") != 0))
				return false;
			// Who took it is synchronized world state: the engine's killer,
			// when it names a human-piloted craft. Never GetPlayerHandle(),
			// which answers differently on each peer.
			Handle me = 0;
			if(Taker && (Taker != Scrap) && IsAround(Taker) && IsCraftOrPerson(Taker))
			{
				// A scavenger or a computer craft: no player bonus.
				if(!IsPlayer(Taker) || !(IsCraftButNotPerson(Taker) || IsPerson(Taker)))
					return false;
				me = Taker;
			}
			else
			{
				// The engine named no live taker: only a pickup at a human
				// craft's own hull counts, which is where the magnet leaves it.
				me = NearestPlayerCraft(Scrap);
				if(!me)
					return false;
			}
			if(!IsAlive2(me))
				return false;
			const long health = HealthOf(me), maxHealth = MaxHealthOf(me);
			const long ammo = AmmoOf(me), maxAmmo = MaxAmmoOf(me);
			const bool missing = NeedsRestore(health, maxHealth, ammo, maxAmmo);
			auto &state = Of(me);
			const double now = GetTime();
			const int charges = vrv::pocket::Of(me).charges;
			if(!Take(state, now, LastHitOf(me), charges, missing))
				return false;
			const long newHealth = Restored(health, maxHealth), newAmmo = Restored(ammo, maxAmmo);
			if(newHealth > health)
				SetCurHealth(me, newHealth);
			if(newAmmo > ammo)
				SetCurAmmo(me, newAmmo);
			VrvLog("Scrap bonus: craft %d takes scrap %d, hull %d->%d ammo %d->%d, next in %.0f s",
				me, Scrap, health, newHealth, ammo, newAmmo, kCOOLDOWN);
			return true;
		}

		// The loose piece a Q absorb would spend (T-927, SRC-808; T-933,
		// SRC-814): the nearest live scrap within kABSORB_RANGE of the craft,
		// not removed yet. The owner's rule is that Q eats a scrap lying on
		// the ground, so a craft with no piece in reach gets no absorb at all
		// and must not spend the bonus; 0 says so. World 0 only.
		inline Handle NearestLoose(Handle Unit)
		{
			if((GetCurWorld() != 0) || !Unit || !IsAround(Unit))
				return 0;
			size_t count = 0;
			GetAllGameObjectHandles(count, nullptr);
			if(!count)
				return 0;
			std::vector<Handle> handles(count);
			if(!GetAllGameObjectHandles(count, handles.data()))
				return 0;
			Vector here;
			GetPosition(Unit, here);
			Handle nearest = 0;
			float nearestDistance = 0.0f;
			for(Handle h : handles)
			{
				if((h == 0) || (h == Unit) || !IsAround(h))
					continue;
				char cls[64] = "";
				if(!GetObjInfo(h, Get_EntityType, cls) ||
					(_stricmp(cls, "CLASS_ID_SCRAP") != 0 && _stricmp(cls, "CLASS_SCRAP") != 0))
					continue;
				Vector at;
				GetPosition(h, at);
				const float dx = at.x - here.x, dy = at.y - here.y, dz = at.z - here.z;
				const float distance = dx * dx + dy * dy + dz * dz;
				// Equal distances still pick the same piece on every peer.
				const unsigned sequence = static_cast<unsigned>(h) & 0xfffffu;
				const unsigned nearestSequence = static_cast<unsigned>(nearest) & 0xfffffu;
				if(!nearest || (distance < nearestDistance) ||
					((distance == nearestDistance) && (sequence < nearestSequence)))
				{
					nearest = h;
					nearestDistance = distance;
				}
			}
			if(!nearest || (nearestDistance > kABSORB_RANGE * kABSORB_RANGE))
				return 0;
			return nearest;
		}

		// Takes the piece NearestLoose named off the map, as the absorb does
		// (T-927, SRC-808). False when it is already gone.
		inline bool ConsumeLoose(Handle Scrap)
		{
			if(!Scrap || !IsAround(Scrap))
				return false;
			RemoveObject(Scrap);
			return true;
		}

		// Every craft's timer runs once a turn, as the pocket's cooldown does.
		inline void Turn(double Seconds)
		{
			for(auto &entry : States())
				Tick(entry.second, Seconds);
		}
	}
}
