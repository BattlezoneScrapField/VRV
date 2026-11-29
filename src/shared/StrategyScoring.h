#ifndef VRV_STRATEGY_SCORING_H
#define VRV_STRATEGY_SCORING_H

#include "MapUtils.h"
#include "VrvLog.h"
#include <climits>
#include <cstdio>
#include <cstring>

namespace vrv { namespace strategyscore {

// The public engine can expose INT_MAX for unpriced object types. Use the
// inherited ODF cost when the native value is invalid.
inline int ScrapCost(Handle object)
{
	const int native = GetActualScrapCost(object);
	if(native >= 0 && native < INT_MAX)
		return native;

	char cfg[64] = "";
	GetObjInfo(object, Get_CFG, cfg);
	const CachedODFInfo* info = GetCachedODFInfo(cfg);
	const int fallback = info && info->exists ? info->scrapCost : 0;
	const int cost = fallback >= 0 && fallback < INT_MAX ? fallback : 0;
	VrvLog("Score cost: unit %d (%s), invalid SDK cost %d; ODF cost %d, using %d",
		object, cfg, native, fallback, cost);
	return cost;
}

inline void ScoreDeath(Handle victim, Handle killer, bool victimIsPerson,
	bool countAiKills, bool countAiPoints)
{
	const bool victimIsPlayer = IsPlayer(victim);
	const bool killerIsPlayer = IsPlayer(killer);
	const auto relationship = GetTeamRelationship(victim, killer);
	const int cost = ScrapCost(victim);
	const int direction = (relationship == TEAMRELATIONSHIP_SAMETEAM ||
		relationship == TEAMRELATIONSHIP_ALLIEDTEAM) ? -1 : 1;

	if(victimIsPlayer)
	{
		AddScore(victim, -cost);
		if(victimIsPerson)
			AddDeaths(victim, 1);
	}
	else
	{
		if(countAiKills)
			AddDeaths(victim, 1);
		if(countAiPoints)
			AddScore(victim, -cost);
	}
	if(killerIsPlayer || countAiKills)
		AddKills(killer, direction);
	if(killerIsPlayer || countAiPoints)
		AddScore(killer, direction * cost);
}

inline void ScoreEjection(Handle craft)
{
	// Leaving a camera pod has no score cost.
	char objectClass[64] = "";
	GetObjInfo(craft, Get_GOClass, objectClass);
	if(IsPlayer(craft) && _strnicmp(objectClass, "CLASS_COMMVEHICLE", 17) != 0)
		AddScore(craft, -ScrapCost(craft));
}

inline void ScoreSpawnKill(Handle victim, Handle killer)
{
	char message[1024];
	sprintf_s(message, "Spawn kill by %s on %s\n", GetPlayerName(killer), GetPlayerName(victim));
	AddToMessagesBox(message);
	AddScore(killer, -500);
}

} }

#endif
