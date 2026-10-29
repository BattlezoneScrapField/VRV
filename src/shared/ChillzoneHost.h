#pragma once
// The game's side of Chillzone (Chillzone.h, T-493) for InstantMission and
// Strategy02: is the loaded map Chillzone, the craft a player rides, and the
// owner's weapons in place of the game's on every craft of the map.
#include <ScriptUtils.h>
#include "Chillzone.h"
#include "MapCreatorHost.h"
#include "VrvLog.h"
#include <memory>

namespace vrv { namespace chillzone {

// The loaded map's .inf when it is Chillzone, else nothing.
inline bool LoadedMap(std::string *inf = nullptr)
{
	const auto text = vrv::mapcreator::MissionInf();
	if(!Chill(text)) return false;
	if(inf) *inf = text;
	return true;
}

// The weapons' recipe as the item has it, read once a mission.
inline const Recipe *LoadedRecipe()
{
	static std::unique_ptr<Recipe> recipe;
	static bool read = false;
	if(read) return recipe.get();
	read = true;
	try
	{
		size_t count = 0;
		LoadFile(kRECIPE, nullptr, count);
		if(!count || count > vrv::runtime::MaxFileBytes) throw std::runtime_error("recipe missing");
		std::string text(count, '\0');
		if(!LoadFile(kRECIPE, &text[0], count)) throw std::runtime_error("recipe unreadable");
		text.resize(count);
		recipe = std::make_unique<Recipe>(ParseRecipe(text));
	}
	catch(const std::exception &error)
	{
		VrvLog("Chillzone: the game's weapons stay (%s)", error.what());
	}
	return recipe.get();
}

// The owner's weapon in each slot that holds one of the game's (a powerup
// just picked up, a unit the map made). Only in the real world: the others
// copy it.
inline int RemapWeapons(Handle h)
{
	const Recipe *recipe = LoadedRecipe();
	if(!recipe || GetCurWorld() != 0 || !IsCraftButNotPerson(h)) return 0;
	int changed = 0;
	for(int slot = 0; slot < 5; ++slot)
	{
		char weapon[64] = "";
		if(!GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0Config + slot), weapon) || !weapon[0]) continue;
		const auto mapped = Mapped(*recipe, weapon);
		if(mapped.empty()) continue;
		GiveWeapon(h, slot, mapped.c_str());
		++changed;
	}
	return changed;
}

// A craft holds where the map put it (the owner's wish): Hold, as key 4 of
// the command panel gives it, at the player's priority, so a player's craft
// joins the command bar's groups as after any order of the player's (at the
// computer's priority they stayed out of every group). A turret deploys and
// fires at what comes into reach. VRV's mission silences the order radio
// (RuntimeAi.h ProjectRadio). Not the players' own craft. Only in the real
// world, like the weapons.
inline bool Hold(Handle h)
{
	if(GetCurWorld() != 0 || !IsCraftButNotPerson(h) || IsPlayer(h)) return false;
	Stop(h, 0);
	return true;
}

// Every craft of the map, at its first turn: the owner's weapons (most came
// with them from the map's own kinds, the rest change now) and Hold.
inline void StartMapCraft()
{
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	if(!count) return;
	std::vector<Handle> objects(count);
	if(!GetAllGameObjectHandles(count, objects.data())) return;
	objects.resize(count);
	int crafts = 0, weapons = 0, owners = 0, held = 0;
	for(const Handle h : objects)
	{
		if(const int changed = RemapWeapons(h)) { ++crafts; weapons += changed; }
		for(int slot = 0; slot < 5; ++slot)
		{
			char weapon[64] = "";
			if(GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0Config + slot), weapon) && !_strnicmp(weapon, "vrvcz_", 6)) { ++owners; break; }
		}
		if(Hold(h)) ++held;
	}
	VrvLog("Chillzone: %d craft fire vacuum34's weapons (%d weapon(s) of %d craft changed now), %d craft hold",
		owners, weapons, crafts, held);
}

// The player changes into the race's craft where they sit.
inline Handle RideInto(Handle old, const Ride &ride)
{
	char craft[64] = "";
	if(!old || !GetObjInfo(old, Get_CFG, craft)) return old;
	if(!_stricmp(craft, ride.odf)) return old;
	if(!DoesODFExist(ride.odf)) { VrvLog("Chillzone: no %s here, the player stays in %s", ride.odf, craft); return old; }
	const int team = GetTeamNum(old);
	Matrix where;
	GetPosition(old, where);
	const Handle ship = BuildObject(ride.odf, team, where);
	if(!ship) return old;
	SetAsUser(ship, team);
	RemoveObject(old);
	return ship;
}

} }
