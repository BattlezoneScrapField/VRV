#pragma once
#include <ScriptUtils.h>
#include "EngineMessages.h"
#include <vector>
#include <cmath>
#include <cstring>
#include <algorithm>

namespace vrv { namespace mdm {

struct Bomb
{
	Handle handle = 0;
	int team = 0;
	int ticks = 0;
	float closestDist = 1e9f;
	Vector lastPos{0.0f, 0.0f, 0.0f};
	bool isAi = true;
};

inline std::vector<Bomb>& ActiveBombs()
{
	static std::vector<Bomb> bombs;
	return bombs;
}

inline void Detonate(Handle bomb)
{
	if(!bomb || !IsAround(bomb)) return;
	unsigned char* image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(image)
	{
		using DetonateFn = void (__fastcall*)(int);
		auto* fn = reinterpret_cast<DetonateFn>(image + 0xf3a43);
		fn(bomb);
	}
	Damage(bomb, 9999);
}

// Whether a human-piloted craft of the bomb's team stood within 7 m when it
// appeared. IsPlayer on the craft and the positions are synchronized world
// state; GetPlayerHandle() and GetLocalPlayerTeamNumber() answer per peer and
// made one machine skip a bomb the other detonated (T-945).
inline bool PlayerLaunched(Handle Bomb, int Team)
{
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	if(!count) return false;
	std::vector<Handle> handles(count);
	if(!GetAllGameObjectHandles(count, handles.data())) return false;
	for(Handle h : handles)
	{
		if((h == 0) || (h == Bomb) || !IsAround(h) || (GetTeamNum(h) != Team)) continue;
		if(!IsPlayer(h) || !(IsCraftButNotPerson(h) || IsPerson(h))) continue;
		if(GetDistance(h, Bomb) < 7.0f) return true;
	}
	return false;
}

inline void Add(Handle h)
{
	// AddObject arrives in every world with that world's handles. The list
	// below must hold the lockstep objects only, so take additions from the
	// authoritative world and let its DeleteObject remove them.
	if(GetCurWorld() != 0) return;
	if(!h || !IsAround(h)) return;
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg) || _strnicmp(cfg, "mdmgun", 6) != 0) return;
	char cls[64] = "";
	GetObjInfo(h, Get_GOClass, cls);
	if(_stricmp(cls, "CLASS_BOUNCEBOMB") != 0 && _stricmp(cls, "bouncebomb") != 0) return;

	Bomb b;
	b.handle = h;
	b.team = GetTeamNum(h);
	GetPosition(h, b.lastPos);
	b.ticks = 0;
	b.closestDist = 1e9f;
	b.isAi = !PlayerLaunched(h, b.team);
	ActiveBombs().push_back(b);
}

inline void Remove(Handle h)
{
	if(GetCurWorld() != 0) return;
	auto& bombs = ActiveBombs();
	bombs.erase(std::remove_if(bombs.begin(), bombs.end(), [h](const Bomb& b) {
		return b.handle == h;
	}), bombs.end());
}

inline void Update(int TPS = 10)
{
	if(GetCurWorld() != 0) return;
	if(TPS <= 0) TPS = 10;
	auto& bombs = ActiveBombs();
	for(size_t i = 0; i < bombs.size();)
	{
		Bomb& b = bombs[i];
		if(!b.handle || !IsAround(b.handle))
		{
			bombs.erase(bombs.begin() + i);
			continue;
		}
		if(!b.isAi)
		{
			++i;
			continue;
		}
		++b.ticks;
		// Arm delay: allow 0.4s to clear the launching craft
		if(b.ticks < (TPS * 4 / 10))
		{
			GetPosition(b.handle, b.lastPos);
			++i;
			continue;
		}

		Vector curPos;
		GetPosition(b.handle, curPos);
		const float dx = curPos.x - b.lastPos.x;
		const float dy = curPos.y - b.lastPos.y;
		const float dz = curPos.z - b.lastPos.z;
		const float speed = std::sqrt(dx * dx + dy * dy + dz * dz) * static_cast<float>(TPS);
		b.lastPos = curPos;

		// Scan for nearest enemy craft and building
		Handle hBomb = b.handle;
		Handle enemyCraft = GetNearestEnemy(hBomb, false, false, 250.0f);
		Handle enemyBld = GetNearestBuilding(hBomb);
		if(enemyBld != 0 && IsAround(enemyBld))
		{
			if(GetTeamRelationship(hBomb, enemyBld) != TEAMRELATIONSHIP_ENEMYTEAM)
				enemyBld = 0;
		}

		const float distCraft = (enemyCraft != 0 && IsAround(enemyCraft)) ? static_cast<float>(GetDistance(hBomb, enemyCraft)) : 1e9f;
		const float distBld = (enemyBld != 0 && IsAround(enemyBld)) ? static_cast<float>(GetDistance(hBomb, enemyBld)) : 1e9f;
		const float dist = (std::min)(distCraft, distBld);

		if(dist < b.closestDist)
			b.closestDist = dist;

		bool shouldDetonate = false;
		// 1. Direct proximity: right on top of enemy craft or building (within 18m)
		if(dist <= 18.0f)
			shouldDetonate = true;
		// 2. Closest approach passed: was within 28m and is now flying/bouncing away
		else if(b.closestDist <= 28.0f && dist > b.closestDist + 1.5f)
			shouldDetonate = true;
		// 3. Resting on ground near enemy (speed < 3.0 m/s and within 35m)
		else if(b.ticks > (TPS * 3 / 2) && speed < 3.0f && dist <= 35.0f)
			shouldDetonate = true;

		if(shouldDetonate)
		{
			Detonate(b.handle);
			bombs.erase(bombs.begin() + i);
		}
		else
		{
			++i;
		}
	}
}

inline void Reset()
{
	ActiveBombs().clear();
}

} }
