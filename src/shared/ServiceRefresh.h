#pragma once

// VRV: the green-blue refresh a service pod gives (T-912, owner SRC-795).
// A unit picks a service pod up by driving over it: the engine's own
// PrePickupPowerup callback (ScriptUtils.h, DllBasePrePickupPowerupCallback)
// runs just before the craft takes the pod, with the pod still in the world,
// so that is where the pocket hears about it and where the refresh is noted
// (T-928). The engine's post-pickup hook (EngineApi.cpp PickupEvent) cannot
// classify the pod: by the time its virtual pickup call returns, the pod may
// already be out of the world (T-928).
// A pocket service charge (PocketService.h, T-911) restores the hull and ammo
// the same way the pod does, so it shows the same refresh. The effect itself
// is Data/Effects/vrv_service_refresh.odf: no damage, no sound; the engine's
// own soundPickup stays the pod's.
//
// World 0 only, as every effect VRV builds in play (the shield glint, the
// jet's puffs): both worlds see the pickup in lockstep, and a second copy in
// the presentation world would be a duplicate. Preloaded through RuntimeFx.h
// ProjectPreloadCarriers for a network game.
#include <ScriptUtils.h>
#include "ServiceTrip.h"
#include "MapUtils.h"
#include "PocketService.h"
#include "VrvLog.h"

namespace vrv
{
	namespace servicefx
	{
		static const char kEFFECT[] = "vrv_service_refresh";

		// A service pod's ODF root class (RuntimeFx.h ProjectServicePods names
		// the same): classLabel "servicepod" on the file or an ancestor it
		// inherits. Anything else is no service pod.
		inline bool ServicePodOdf(const char *Odf)
		{
			char current[64] = "";
			if(Odf == nullptr)
				return false;
			strcpy_s(current, Odf);
			CleanODFName(current);
			for(int depth = 0; (depth < 8) && current[0]; ++depth)
			{
				char file[96];
				sprintf_s(file, "%s.odf", current);
				if(!OpenODF(file))
					return false;
				char label[64] = "";
				GetODFString(file, "GameObjectClass", "classLabel", sizeof(label), label, "");
				CloseODF(file);
				CleanODFName(label);
				if(!label[0])
					return false;
				if(_stricmp(label, "servicepod") == 0)
					return true;
				if(_stricmp(label, current) == 0)
					return false; // its own label: a loop, no further ancestor
				strcpy_s(current, label);
			}
			return false;
		}

		// Is this handle a service pod? The engine's class is the first and
		// cheapest word (ServiceTrip.h: CLASS_POWERUP_SERVICE, and the reload
		// and repair pods that serve one need each); the ODF's own root class
		// answers when the class string is unavailable at the pickup instant.
		inline bool ServicePod(Handle Powerup)
		{
			if(!Powerup || !IsAround(Powerup))
				return false;
			char cls[64] = "";
			if(GetObjInfo(Powerup, Get_GOClass, cls) && cls[0])
			{
				bool ammo = false, repair = false;
				return servicetrip::Serves(cls, ammo, repair);
			}
			char odf[64] = "";
			return Vrv185GetEntityOdf(Powerup, odf, sizeof(odf)) && ServicePodOdf(odf);
		}

		// The refresh itself, on the unit that took it: at the middle of the
		// hull, a little above its base, so the wash and the motes around it
		// read on the craft and not under the ground.
		inline void Emit(Handle Unit)
		{
			if(!Unit || !IsAround(Unit))
				return;
			Matrix pose;
			GetPosition(Unit, pose);
			const Vector at(pose.posit.x, pose.posit.y + 1.6f, pose.posit.z);
			BuildExplosion(kEFFECT, at, Unit);
		}

	// Effects owed to units that just took a pod. The pickup callback runs
	// inside the engine's collision test, so the refresh is built on the
	// next Execute instead of inside it (ScriptUtils.h,
	// PrePickupPowerup).
	inline std::vector<Handle> &PendingUnits()
	{
		static std::vector<Handle> units;
		return units;
	}

	// Pods each craft has already been credited (T-936). The engine calls
	// PrePickupPowerup every frame the craft overlaps the pod while the
	// callback keeps allowing the pickup (a full pocket never takes it), so
	// the same (craft, pod) pair arrives thousands of times; one pod owes one
	// credit and one refresh, never one per callback. The pod handle stays
	// meaningful only while the pod is alive, so dead pods drop off the list
	// when it grows past its cap.
	inline bool Credited(Handle Recipient, Handle Powerup)
	{
		struct Pair { Handle recipient, pod; };
		static std::vector<Pair> pairs;
		for(const Pair &p : pairs)
			if((p.recipient == Recipient) && (p.pod == Powerup))
				return true;
		if(pairs.size() >= 256)
			pairs.erase(pairs.begin());
		pairs.push_back({Recipient, Powerup});
		return false;
	}

	inline void Flush()
	{
		if(GetCurWorld() != 0)
			return;
		auto &units = PendingUnits();
		for(Handle unit : units)
			Emit(unit);
		units.clear();
	}

	// The engine's PrePickupPowerup, before the craft takes the powerup:
	// the handle is alive here, unlike after the pickup (the engine may
	// already have freed it, T-928). One pod stocks one charge (T-928)
	// and owes the unit one refresh, credited once even though the engine
	// repeats the callback while the craft stands on the pod (T-936).
	// World 0 only (see the top).
	inline void PrePickedUp(int World, Handle Recipient, Handle Powerup)
	{
		if((World != 0) || !Recipient || !ServicePod(Powerup))
			return;
		if(Credited(Recipient, Powerup))
			return;
		auto &state = vrv::pocket::Of(Recipient);
		const bool stocked = vrv::pocket::StockOne(state);
		VrvLog("Pocket service: craft %d takes service pod %d, charges %d of %d%s", Recipient, Powerup,
			state.charges, vrv::pocket::kMAX_CHARGES, stocked ? "" : " (already whole)");
		auto &units = PendingUnits();
		if(units.size() < 64)
			units.push_back(Recipient);
	}
	}
}
