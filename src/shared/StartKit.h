#ifndef START_KIT_H__
#define START_KIT_H__

#include <ScriptUtils.h>

// The strategy "starting vehicles" a player picks in the lobby. The shell
// lists the choices in NETLIST_StratStarting; the lobby sends the picks as a
// bitmask (bit i = list entry i), so the list holds at most 32 entries.
//
// Written for VRV; replaces the template's StartingVehicles module with the
// same save layout (entry count, then 64 bytes per entry).
namespace StartKit
{
	// Reads the shell list once per mission. Call it from the mission's
	// constructor on every machine, before Load.
	void ReadList(void);

	// Builds team's picked vehicles near Where, each on the ground. With
	// FaceCenter they look at the map center, else in a random direction.
	// Variant is the ODF suffix of the team's recycler ("_vsr"): a listed
	// vehicle is built as that variant when the ODF exists.
	void Spawn(int Team, char TeamRace, int Bitmask, const Vector &Where, bool FaceCenter = false, const char *Variant = NULL);

	// VSR's fixed formation (ivar118): Where is the recycler, Front points
	// at the map center. Pairs stand left and right behind the recycler,
	// each pair a row further back and further out, all facing the center.
	void SpawnInFormation(int Team, char TeamRace, int Bitmask, const Vector &Where, const Vector &Front, const char *Variant = NULL);

	// The host's list goes out with the game state, so a joining machine
	// spawns from the same list as the host.
	void Save(bool MissionSave);
	void Load(bool MissionSave, const int *PrefetchedCount = NULL);
}

#endif // START_KIT_H__
