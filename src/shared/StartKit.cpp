#include "StartKit.h"
#include "MapUtils.h"

#include <string.h>

namespace StartKit
{
	// One lobby bit per entry.
	static const int kMaxEntries = 32;
	// Bytes per saved entry; part of the save layout.
	static const int kEntryBytes = 64;

	// Random placement: this close to Where at least, four times that at most.
	static const float kScatterMin = 30.0f;
	static const float kScatterMax = 4.0f * kScatterMin;

	// ivar118 formation, in meters from the recycler.
	static const float kPairSideFirst = 25.0f;
	static const float kPairSideStep = 15.0f;
	static const float kPairBackFirst = 10.0f;
	static const float kPairBackStep = 15.0f;

	static char s_Odf[kMaxEntries][kEntryBytes];
	static int s_Count = 0;
	static bool s_Read = false;

	void ReadList(void)
	{
		if(s_Read)
			return;

		memset(s_Odf, 0, sizeof(s_Odf));
		s_Count = 0;
		bool gap = false;
		for(int i = 0; i < kMaxEntries; ++i)
		{
			const char *odf = GetNetworkListItem(NETLIST_StratStarting, i);
			if(odf != NULL)
				strncpy_s(s_Odf[i], odf, _TRUNCATE);

			// The lobby numbers the entries up to the first empty one.
			if(s_Odf[i][0] == '\0')
				gap = true;
			else if(!gap)
				++s_Count;
		}

		if(s_Count == 0)
		{
			char list[64] = "";
			if(!IsNetworkOn())
				IFace_GetString("options.instant.string3", list, sizeof(list));
			if((list[0] == '\0') && DoesFileExist("stratstartingvsr.odf"))
				strcpy_s(list, "stratstartingvsr.odf");
			if((list[0] == '\0') && DoesFileExist("stratstarting.odf"))
				strcpy_s(list, "stratstarting.odf");
			if(list[0] && DoesFileExist(list) && OpenODF(list))
			{
				for(int i = 0; i < kMaxEntries; ++i)
				{
					char key[16];
					sprintf_s(key, "cfg%d", i + 1);
					char cfg[kEntryBytes] = "";
					GetODFString(list, "StratStarting", key, sizeof(cfg), cfg, "");
					if(cfg[0] == '\0')
						break;
					strncpy_s(s_Odf[i], cfg, _TRUNCATE);
					++s_Count;
				}
				CloseODF(list);
			}
		}

		if(s_Count == 0)
		{
			strncpy_s(s_Odf[0], "*vturr", _TRUNCATE);
			strncpy_s(s_Odf[1], "*vturr", _TRUNCATE);
			strncpy_s(s_Odf[2], "*vscav", _TRUNCATE);
			strncpy_s(s_Odf[3], "*vscav", _TRUNCATE);
			s_Count = 4;
		}
		s_Read = true;
	}

	// Builds list entry Index for Team at Pos and returns the new object.
	static Handle BuildEntry(int Index, int Team, char TeamRace, const Vector &Pos, const char *Variant)
	{
		char odf[kEntryBytes + 16];
		RaceVariantODF(odf, sizeof(odf), TeamRace, s_Odf[Index], Variant);
		Vector spawnPos = Pos;
		if(IsBuildingODF(odf))
			spawnPos.y = TerrainFindFloor(spawnPos.x, spawnPos.z);
		return BuildObject(odf, Team, spawnPos);
	}

	void Spawn(int Team, char TeamRace, int Bitmask, const Vector &Where, bool FaceCenter, const char *Variant)
	{
		if(!s_Read)
			return;

		std::vector<Handle> built;
		for(int i = 0; i < s_Count; ++i)
		{
			if((Bitmask & (1 << i)) == 0)
				continue;

			char odf[kEntryBytes + 16];
			RaceVariantODF(odf, sizeof(odf), TeamRace, s_Odf[i], Variant);
			const Handle h = BuildObject(odf, Team, GroundNearForODF(odf, Where, kScatterMin, kScatterMax));
			if(FaceCenter)
				FaceMapCenter(h);
			else
				SetRandomHeadingAngle(h);
			SetBestGroup(h);
			built.push_back(h);
		}
		SetStartingSquadGroups(built);
	}

	void SpawnInFormation(int Team, char TeamRace, int Bitmask, const Vector &Where, const Vector &Front, const char *Variant)
	{
		if(!s_Read)
			return;

		// Front turned a quarter to the right, on the ground plane.
		const float rightX = Front.z;
		const float rightZ = -Front.x;
		int placed = 0;
		std::vector<Handle> built;
		for(int i = 0; i < s_Count; ++i)
		{
			if((Bitmask & (1 << i)) == 0)
				continue;

			const int row = placed / 2;
			const float side = (placed % 2 == 0) ? 1.0f : -1.0f;
			const float out = side * (kPairSideFirst + kPairSideStep * (float)row);
			const float back = kPairBackFirst + kPairBackStep * (float)row;
			++placed;

			Vector pos = Where;
			pos.x += rightX * out - Front.x * back;
			pos.z += rightZ * out - Front.z * back;
			pos.y = TerrainFindFloor(pos.x, pos.z) + kfSPAWN_HEIGHT;
			// A formation slot on a hill or past a cliff edge: a scattered spot
			// on the recycler's ground instead (T-1096).
			if(!OnStartGround(Where, TerrainFindFloor(Where.x, Where.z), pos.x, pos.z))
				pos = StartGroundNear(Where, kScatterMin, kScatterMax);

			const Handle h = BuildEntry(i, Team, TeamRace, pos, Variant);
			FaceMapCenter(h);
			SetBestGroup(h);
			built.push_back(h);
		}
		SetStartingSquadGroups(built);
	}

	void Save(bool MissionSave)
	{
		if(MissionSave)
			return;

		Write(&s_Count, 1);
		for(int i = 0; i < s_Count; ++i)
			Write(s_Odf[i], kEntryBytes);
	}

	void Load(bool MissionSave, const int *PrefetchedCount)
	{
		if(MissionSave)
			return;

		if(PrefetchedCount) s_Count = *PrefetchedCount;
		else Read(&s_Count, 1);
		if(s_Count < 0)
			s_Count = 0;
		if(s_Count > kMaxEntries)
			s_Count = kMaxEntries;
		for(int i = 0; i < s_Count; ++i)
			Read(s_Odf[i], kEntryBytes);
	}
}
