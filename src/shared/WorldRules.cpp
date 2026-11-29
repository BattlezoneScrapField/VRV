#include "WorldRules.h"
#include "BettyPreferences.h"
#include "MapUtils.h"
#include "VrvLog.h"

#include <AiCmds.h>

#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

// Loose scrap is counted this often, in seconds.
static const int kSCRAP_CHECK_SECONDS = 10;
// A cleanup brings loose scrap this far below the limit.
static const int kSCRAP_CLEANUP_MARGIN = 64;
// Nav beacons are kept this far inside the map edge.
static const float kNAV_EDGE = 10.0f;

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

static int StartsWithNoCase(const char *Text, const char *Prefix)
{
	return _strnicmp(Text, Prefix, strlen(Prefix)) == 0;
}

// Plays h's "deploy" animation forward, or from its end backward.
static float PlayDeploy(Handle h, bool Backward)
{
	const float frames = SetAnimation(h, "deploy", 1);
	if(frames <= 0.0f)
		return 0.0f;
	SetAnimationFrame(h, "deploy", Backward ? (int)frames : 0);
	StartAnimation(h);
	return frames;
}


WorldRules::WorldRules(void)
{
	Init();
}

void WorldRules::Init(void)
{
	memset(&b_first, 0, (&b_last - &b_first) * sizeof(bool));
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
}

void WorldRules::AddObject(Handle h, const char *ODFName, const char *ObjClass, bool IsComputer)
{
	const int team = GetTeamNum(h);

	// Deploy animations of aircraft, APCs and bombers.
	if(IsClass(ObjClass, "CLASS_AIR") || IsClass(ObjClass, "CLASS_APC") || IsClass(ObjClass, "CLASS_BOMBER"))
	{
		int a = 0;
		while((a < m_NumAnimated) && IsAround(m_Animated[a]))
			++a;
		if(a < MAX_ANIMATED)
		{
			if(a == m_NumAnimated)
				++m_NumAnimated;
			m_Animated[a] = h;
			m_WasDeployed[a] = IsDeployed(h);
		}
	}

	if(m_KeepNavsInside && IsClass(ObjClass, "CLASS_NAVBEACON") && (m_NumNavs < MAX_NAVS))
		m_Nav[m_NumNavs++] = h;

	if((ODFName == NULL) || (ODFName[0] == '\0'))
		return;

	// BZCundepl<n>: base slot n goes back to its vehicle form.
	if(StartsWithNoCase(ODFName, "BZCundepl"))
	{
		const int slot = atoi(ODFName + 9);
		StartUndeploy(h, team, (slot > 0) ? slot : DLL_TEAM_SLOT_RECYCLER);
		return;
	}

	// Satellite comm objects.
	char label[32];
	if(GetODFStringInherited(ODFName, "GameObjectClass", "BZCClasslabel", label, sizeof(label)) &&
		(_stricmp(label, "comm") == 0) && (m_NumComms < MAX_COMMS))
	{
		const int c = m_NumComms++;
		m_Comm[c] = h;
		m_CommPowered[c] = (GetPower(team) >= 0);
		SetAnimation(h, m_CommPowered[c] ? "BZCloop" : "BZCoff", 0);
		StartAnimation(h);
	}
}

void WorldRules::StartUndeploy(Handle Order, int Team, int Slot)
{
	if(m_NumUndeploys >= MAX_UNDEPLOYS)
		return;
	const int u = m_NumUndeploys++;
	m_UndeployOrder[u] = Order;
	m_UndeployBuilding[u] = 0;
	m_UndeployDone[u] = m_TurnCounter + 1;
	char *vehicle = reinterpret_cast<char *>(&m_UndeployVehicle[8 * u]);
	vehicle[0] = '\0';

	const Handle building = ((Team > 0) && (Team < MAX_TEAMS)) ? GetObjectByTeamSlot(Team, Slot) : 0;
	char odf[64];
	if((building == 0) || !IsBuilding(building) || !GetObjInfo(building, Get_CFG, odf) || (strlen(odf) >= 32))
		return; // nothing to undeploy; the order object just goes away
	if((odf[1] == 'b') || (odf[1] == 'B'))
		odf[1] = 'v';
	if(!DoesODFExist(odf))
		return;

	float undeployTime = 0.0f;
	char file[48];
	sprintf_s(file, "%s.odf", odf);
	if(OpenODF(file))
	{
		if(!GetODFFloat(file, "DeployableClass", "timeUndeploy", &undeployTime, 0.0f))
			GetODFFloat(file, "CraftClass", "timeUndeploy", &undeployTime, 0.0f);
		CloseODF(file);
	}
	strcpy_s(vehicle, 32, odf);
	m_UndeployBuilding[u] = building;

	const int tps = (m_TPS > 0) ? m_TPS : 10;
	if(PlayDeploy(building, true) > 0.0f)
		m_UndeployDone[u] = m_TurnCounter + 1 + (int)(undeployTime * tps);
	VrvLog("Team %d: base slot %d undeploys into %s", Team, Slot, vehicle);
}

void WorldRules::UpdateUndeploys(int TPS)
{
	for(int u = 0; u < m_NumUndeploys; ++u)
	{
		if(m_TurnCounter < m_UndeployDone[u])
			continue;
		const Handle building = m_UndeployBuilding[u];
		const char *vehicle = reinterpret_cast<const char *>(&m_UndeployVehicle[8 * u]);
		if((building != 0) && IsAround(building) && (vehicle[0] != '\0'))
		{
			Matrix m;
			GetPosition(building, m);
			const int team = GetTeamNum(building);
			const float health = GetHealth(building);
			RemoveObject(building);
			const Handle v = BuildObject(vehicle, team, m);
			if((v != 0) && (health > 0.0f))
				SetCurHealth(v, (long)(health * GetMaxHealth(v)));
		}
		if((m_UndeployOrder[u] != 0) && IsAround(m_UndeployOrder[u]))
			RemoveObject(m_UndeployOrder[u]);

		// Drop entry u.
		--m_NumUndeploys;
		m_UndeployOrder[u] = m_UndeployOrder[m_NumUndeploys];
		m_UndeployBuilding[u] = m_UndeployBuilding[m_NumUndeploys];
		m_UndeployDone[u] = m_UndeployDone[m_NumUndeploys];
		memcpy(&m_UndeployVehicle[8 * u], &m_UndeployVehicle[8 * m_NumUndeploys], 32);
		--u;
	}
}

void WorldRules::UpdateAnimations(void)
{
	for(int a = 0; a < m_NumAnimated; ++a)
	{
		const Handle h = m_Animated[a];
		if((h == 0) || !IsAround(h))
		{
			m_Animated[a] = 0;
			continue;
		}
		const bool deployed = IsDeployed(h);
		if(deployed != m_WasDeployed[a])
		{
			m_WasDeployed[a] = deployed;
			PlayDeploy(h, !deployed);
		}
	}
	while((m_NumAnimated > 0) && (m_Animated[m_NumAnimated - 1] == 0))
		--m_NumAnimated;
}

void WorldRules::UpdateNavs(void)
{
	float minX = GetTerrainMinX();
	float maxX = GetTerrainMaxX();
	float minZ = GetTerrainMinZ();
	float maxZ = GetTerrainMaxZ();
	if((maxX <= minX) || (maxZ <= minZ))
	{
		// No [Size] in the .trn: a 4096 x 4096 map.
		minX = minZ = -2048.0f;
		maxX = maxZ = 2048.0f;
	}
	minX += kNAV_EDGE;
	minZ += kNAV_EDGE;
	maxX -= kNAV_EDGE;
	maxZ -= kNAV_EDGE;

	for(int n = 0; n < m_NumNavs; ++n)
	{
		const Handle h = m_Nav[n];
		m_Nav[n] = 0;
		if(!IsAround(h))
			continue;
		Matrix m;
		GetPosition(h, m);
		const Vector old = m.posit;
		if(m.posit.x < minX) m.posit.x = minX;
		if(m.posit.x > maxX) m.posit.x = maxX;
		if(m.posit.z < minZ) m.posit.z = minZ;
		if(m.posit.z > maxZ) m.posit.z = maxZ;
		if((m.posit.x != old.x) || (m.posit.z != old.z))
		{
			m.posit.y = TerrainFindFloor(m.posit.x, m.posit.z);
			SetPosition(h, m);
		}
	}
	m_NumNavs = 0;
}

// The anchor data of an ordnance ODF, cached by name. -1: not an anchor.
int WorldRules::AnchorODF(const char *ODF)
{
	if((ODF == NULL) || (ODF[0] == '\0') || (strlen(ODF) >= 32))
		return -1;
	for(int i = 0; i < m_NumAnchorODFs; ++i)
	{
		if(_stricmp(reinterpret_cast<const char *>(&m_AnchorODFNames[8 * i]), ODF) == 0)
			return (m_AnchorODFFilter[i] >= 0) ? i : -1;
	}
	if(m_NumAnchorODFs >= MAX_ANCHOR_ODFS)
		return -1;

	const int i = m_NumAnchorODFs++;
	strcpy_s(reinterpret_cast<char *>(&m_AnchorODFNames[8 * i]), 32, ODF);
	m_AnchorODFFilter[i] = -1;

	char label[32];
	if(!GetODFStringInherited(ODF, "OrdinanceClass", "BZCClasslabel", label, sizeof(label)) ||
		(_stricmp(label, "DLLAnchor") != 0))
		return -1;

	float stick = 3.0f;
	float drag = 10.0f;
	int filter = 0;
	char file[48];
	sprintf_s(file, "%s.odf", ODF);
	if(OpenODF(file))
	{
		GetODFFloat(file, "LeaderRoundClass", "StickTime", &stick, 3.0f);
		GetODFFloat(file, "AnchorRocketClass", "accelDrag", &drag, 10.0f);
		GetODFInt(file, "AnchorRocketClass", "TeamFilter", &filter, 0);
		CloseODF(file);
	}
	m_AnchorODFStick[i] = stick;
	m_AnchorODFDrag[i] = drag;
	m_AnchorODFFilter[i] = (filter > 0) ? filter : 0;
	VrvLog("Anchor ordnance %s: stick %.1f s, drag %.1f, team filter %d", ODF, stick, drag, filter);
	return i;
}

void WorldRules::PreOrdnanceHit(Handle Shooter, Handle Victim, int OrdnanceTeam, const char *OrdnanceODF)
{
	if((Victim == 0) || !IsCraftOrPerson(Victim))
		return;
	const int i = AnchorODF(OrdnanceODF);
	if(i < 0)
		return;

	const int filter = m_AnchorODFFilter[i];
	if(filter != 0)
	{
		const int team = GetTeamNum(Victim);
		int bit = 4;
		if(team == OrdnanceTeam)
			bit = 1;
		else if((team != 0) && IsTeamAllied(team, OrdnanceTeam))
			bit = 2;
		if(!(filter & bit))
			return;
	}

	const int tps = (m_TPS > 0) ? m_TPS : 10;
	const int until = m_TurnCounter + (int)(m_AnchorODFStick[i] * tps);
	int a = 0;
	while((a < m_NumAnchored) && (m_Anchored[a] != Victim))
		++a;
	if(a == m_NumAnchored)
	{
		if(m_NumAnchored >= MAX_ANCHORED)
			return;
		++m_NumAnchored;
	}
	m_Anchored[a] = Victim;
	m_AnchorUntil[a] = until;
	m_AnchorDrag[a] = m_AnchorODFDrag[i];
}

void WorldRules::UpdateAnchors(int TPS)
{
	for(int a = 0; a < m_NumAnchored; ++a)
	{
		const Handle h = m_Anchored[a];
		if((h == 0) || !IsAround(h) || (m_TurnCounter >= m_AnchorUntil[a]))
		{
			--m_NumAnchored;
			m_Anchored[a] = m_Anchored[m_NumAnchored];
			m_AnchorUntil[a] = m_AnchorUntil[m_NumAnchored];
			m_AnchorDrag[a] = m_AnchorDrag[m_NumAnchored];
			m_Anchored[m_NumAnchored] = 0;
			--a;
			continue;
		}
		Vector v = GetVelocity(h);
		const float speed = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
		if(speed <= 0.0f)
			continue;
		const float slower = speed - (m_AnchorDrag[a] / (float)TPS);
		const float scale = (slower > 0.0f) ? (slower / speed) : 0.0f;
		v.x *= scale;
		v.y *= scale;
		v.z *= scale;
		SetVelocity(h, v);
	}
}

void WorldRules::UpdateComms(void)
{
	int localTeam = GetLocalPlayerTeamNumber();
	if(IsTeamplayOn() && (localTeam > 0))
		localTeam = GetCommanderTeam(localTeam);

	for(int c = 0; c < m_NumComms; ++c)
	{
		const Handle h = m_Comm[c];
		if((h == 0) || !IsAround(h))
		{
			--m_NumComms;
			m_Comm[c] = m_Comm[m_NumComms];
			m_CommPowered[c] = m_CommPowered[m_NumComms];
			m_Comm[m_NumComms] = 0;
			--c;
			continue;
		}
		const int team = GetTeamNum(h);
		const bool powered = (GetPower(team) >= 0);
		if(powered == m_CommPowered[c])
			continue;
		m_CommPowered[c] = powered;
		SetAnimation(h, powered ? "BZCloop" : "BZCoff", 0);
		StartAnimation(h);

		// Betty tells the comm's own side (local sound only).
		if((team != localTeam) || (team <= 0))
			continue;
		if(!vrv::betty::Current().TriggersEnabled(IsNetworkOn())) continue;
		char eventFile[32];
		sprintf_s(eventFile, "%cevent.odf", GetRaceOfTeam(team));
		if(!DoesFileExist(eventFile))
			strcpy_s(eventFile, "aevent.odf");
		if(!OpenODF(eventFile))
			continue;
		char sound[64];
		sound[0] = '\0';
		GetODFString(eventFile, "BettyVoice", powered ? "EVENT_SOUND_13" : "EVENT_SOUND_16", sizeof(sound), sound, "");
		CloseODF(eventFile);
		if(sound[0] != '\0')
			StartSoundEffect(sound);
	}
}

void WorldRules::CleanUpScrap(void)
{
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if(count <= (size_t)MAX_LOOSE_SCRAP)
		return;
	handles.resize(count);
	if(!GetAllGameObjectHandles(count, &handles[0]))
		return;

	struct ScrapEntry { Handle h; Vector pos; unsigned seq; };
	std::vector<ScrapEntry> scrap;
	char objClass[64];
	for(size_t i = 0; i < count; ++i)
	{
		if(GetObjInfo(handles[i], Get_GOClass, objClass) && IsClass(objClass, "CLASS_SCRAP"))
		{
			Vector pos(0.0f, 0.0f, 0.0f);
			GetPosition(handles[i], pos);
			scrap.push_back({ handles[i], pos, static_cast<unsigned>(handles[i]) & 0xfffffu });
		}
	}
	if(scrap.size() <= (size_t)MAX_LOOSE_SCRAP)
		return;

	// MPI determinism: sort canonically by shared sequence and world position so
	// every peer removes the exact same excess scrap pieces regardless of local table order.
	std::sort(scrap.begin(), scrap.end(), [](const ScrapEntry &a, const ScrapEntry &b) {
		if(a.seq != b.seq) return a.seq < b.seq;
		if(a.pos.x != b.pos.x) return a.pos.x < b.pos.x;
		if(a.pos.z != b.pos.z) return a.pos.z < b.pos.z;
		if(a.pos.y != b.pos.y) return a.pos.y < b.pos.y;
		return a.h < b.h;
	});

	const size_t extra = scrap.size() - (MAX_LOOSE_SCRAP - kSCRAP_CLEANUP_MARGIN);
	for(size_t i = 0; i < extra; ++i)
		RemoveObject(scrap[i].h);
	VrvLog("Loose scrap: %d pieces, removed the oldest %d", (int)scrap.size(), (int)extra);
}

void WorldRules::Execute(int TPS)
{
	if(TPS <= 0)
		TPS = 10;
	m_TPS = TPS;
	++m_TurnCounter;

	UpdateAnimations();
	if(m_NumNavs > 0)
		UpdateNavs();
	UpdateAnchors(TPS);
	UpdateUndeploys(TPS);
	if((m_TurnCounter % TPS) == 0)
		UpdateComms();
	if((m_TurnCounter % (kSCRAP_CHECK_SECONDS * TPS)) == 0)
		CleanUpScrap();
}


// --------------------------------------------------------------------------
// Load / save

bool WorldRules::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&b_first + 1, (int)(&b_last - &b_first - 1));
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool WorldRules::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&b_first + 1, (int)(&b_last - &b_first - 1));
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool WorldRules::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	return true;
}
