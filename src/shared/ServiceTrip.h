#pragma once

// Where a computer craft goes when it leaves a fight for ammo or repair
// (CpuTactics::ServiceUnits).
//
// T-846 (owner 12.11.2026, "Scions just turn in place and do nothing"; VRV.log
// VRV-20261112-203746, .saipen/evidence/T-846): the tactics sent a dry or hurt
// craft off with CMD_GET_RELOAD / CMD_GET_REPAIR and who 0, trusting the
// engine to find the service. Five of seven Scion reload craft in that game
// stayed within 0-7 m between sampled endpoints; one retained command 13 and
// who 0 for 408 s at the recorded 30 TPS, turning at up to 172 deg/s. The team had
// service pods, a Dower (supply depot) and a Stronghold (armory). Only the
// craft's own regeneration ended it. The player's Defend trips to a pod (a Go
// To the pod) came back whole; scavenger trips to a service bay came back
// unrepaired. So the tactics now drive the craft to a pod that serves the
// need, and without one send it home instead of waiting in the field.
namespace vrv
{
	namespace servicetrip
	{
		struct Pod
		{
			int h; // the pod's handle (int: no SDK types in this header)
			float x, z;
			bool ammo, repair;
		};

		// What an engine pod class serves (ScriptUtils.h names; there is no
		// CLASS_POWERUP_AMMO, T-839).
		inline bool Serves(const char *Class, bool &Ammo, bool &Repair)
		{
			Ammo = Repair = false;
			if(Class == nullptr)
				return false;
			const auto same = [](const char *a, const char *b) {
				for(; *a && *b; ++a, ++b)
				{
					const char x = (*a >= 'a' && *a <= 'z') ? char(*a - 32) : *a;
					const char y = (*b >= 'a' && *b <= 'z') ? char(*b - 32) : *b;
					if(x != y) return false;
				}
				return *a == *b;
			};
			if(same(Class, "CLASS_POWERUP_SERVICE"))
				Ammo = Repair = true;
			else if(same(Class, "CLASS_POWERUP_RELOAD"))
				Ammo = true;
			else if(same(Class, "CLASS_POWERUP_REPAIR"))
				Repair = true;
			return Ammo || Repair;
		}

		// The pod for a craft at (X, Z): the nearest within Range that serves
		// its need (hurt: repair; else ammo). A pod already Taken by another
		// craft this round only when no other serves. Equal distances go by
		// the pod's place, never by handle or scan order, so every peer sends
		// the craft to the same pod. -1: none.
		inline int Choose(const Pod *Pods, int Count, float X, float Z, bool Hurt, float Range,
			const int *Taken = nullptr, int NumTaken = 0)
		{
			for(int pass = 0; pass < 2; ++pass)
			{
				int best = -1;
				float bestD2 = Range * Range;
				for(int i = 0; i < Count; ++i)
				{
					const Pod &p = Pods[i];
					if(Hurt ? !p.repair : !p.ammo)
						continue;
					if(pass == 0)
					{
						bool taken = false;
						for(int k = 0; (k < NumTaken) && !taken; ++k)
							taken = Taken[k] == p.h;
						if(taken)
							continue;
					}
					const float dx = p.x - X, dz = p.z - Z;
					const float d2 = dx * dx + dz * dz;
					if(d2 > bestD2)
						continue;
					if((best >= 0) && (d2 == bestD2) &&
						((p.x > Pods[best].x) || ((p.x == Pods[best].x) && (p.z >= Pods[best].z))))
						continue;
					best = i;
					bestD2 = d2;
				}
				if(best >= 0)
					return best;
			}
			return -1;
		}
	}
}
