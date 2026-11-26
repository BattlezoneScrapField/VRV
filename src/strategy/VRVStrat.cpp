#include "../shared/DllBase.h"
#include "VRVStrat.h"
#include "shared/MpiDifficulty.h"
#include "../shared/DoubleStats.h"
#include "../shared/WorkshopBootstrap.h"
#include "../shared/EditorWheel.h"
#include "../shared/HitmarkerHost.h"
#include "../shared/ScrapRestoreHost.h"
#include "../shared/DamageDirectionHost.h"
#include "../shared/AnnouncerHost.h"
#include "../shared/FontToolHost.h"
#include "../shared/KillfeedHost.h"
#include "../shared/HudCursor.h"
#include "../shared/ServiceRefresh.h"

void Strategy02::ProcessCommand(unsigned long CRC)
{
	if(!m_Cpu.EscapeCommand(CRC)) DLLBase::ProcessCommand(CRC);
}

void Strategy02::PostRun(void)
{
	vrv::killfeed::Release();
	vrv::editorwheel::Stop();
	vrv::hudcursor::Stop();
	UnitOrders::ClearTacticalInput();
	UnitRadio::ObserveSelection({});
	ReleaseWorkshopRuntimeData();
}

void Strategy02::ChatMessageSent(int Sender, long SentTurn, const char *Message)
{
	m_MpiProbe.Observe(Sender,SentTurn,Message);
}
#include "../shared/StartKit.h"
#include "../shared/TRNAllies.h"
#include "../shared/DLLUtils.h"
#ifdef VRV_DIRECT_SOURCE_MAPS
#include "../instant/InstantMission.h"
#include "../shared/NativeMissionRouter.h"
#endif
#include "../shared/MapUtils.h"
#include "../shared/VrvLog.h"
#include "../shared/VrvTestHooks.h"
#include "../shared/ChillzoneHost.h"

#include <math.h>
#include <string.h>
#include <malloc.h>
#include <algorithm>
#include <limits.h>

#define VEHICLE_SPACING_DISTANCE (20.0f)

// ---------- Scoring Values-- these are delta scores, added to current score --------
const int ScoreDecrementForSpawnKill = 500;
const int ScoreForWinning = 100;

// Fixed spawn-kill scoring window in seconds, converted to simulation turns
// when scoring a death. This is independent of respawn invulnerability.
const int MaxSpawnKillTime = 15;

// -----------------------------------------------

// Max distance (in x,z dimensions) on a pilot respawn. Actual value
// used will vary with random numbers, and will be +/- this value
const float RespawnDistanceAwayXZRange = 32.f;
// Max distance (in y dimensions) on a pilot respawn. Actual value
// used will vary with random numbers, and will be [0..this value)
const float RespawnDistanceAwayYRange = 8.f;

// How high up to respawn a pilot
const float RespawnPilotHeight = 200.0f;

// How far allies will be from the commander's position
const float AllyMinRadiusAway = 30.0f;
const float AllyMaxRadiusAway = 60.0f;

// ivar118 formation: the commander this far ahead of the recycler, toward
// the map center; teammates this far apart beside the commander.
const float FORMATION_COMMANDER_AHEAD = 30.0f;
const float FORMATION_ALLY_SPACING = 15.0f;

// How long (in seconds) from noticing gameover, to the actual kicking
// out back to the shell.
const float endDelta = 10.0f;

// Tuning distances for GetSpawnpointForTeam()

// Friendly spawnpoint: Max distance away for ally
const float FRIENDLY_SPAWNPOINT_MAX_ALLY = 100.f;
// Friendly spawnpoint: Min distance away for enemy
const float FRIENDLY_SPAWNPOINT_MIN_ENEMY = 400.f;

// Random spawnpoint: min distance away for enemy
const float RANDOM_SPAWNPOINT_MIN_ENEMY = 450.f;

// Temporary strings for blasting stuff into for output. NOT to be
// used to store anything you care about.
static char TempMsgString[1024];

// Temporary name for blasting ODF names into while building
// them. *not* saved, do *not* count on its contents being valid
// next time the dll is called.
static char TempODFName[64];


// Don't do much in constructor; do in InitialSetup()
Strategy02::Strategy02(void)
{
	WantChatMessageSent = true; // Observer is inert unless explicitly enabled.
	WantPostPickupPowerup = true; // Chillzone's weapons (ChillzoneHost.h)
	EnableHighTPS(m_GameTPS);
	AllowRandomTracks(true); // If the user wants random music, we're fine with that.
	m_Cpu.SetReactiveGoto(true);
	m_Cpu.SetMenuOrders(true);

	b_count = &b_last - &b_first - 1;
	b_array = &b_first + 1;

	f_count = &f_last - &f_first - 1;
	f_array = &f_first +1;

	h_array = &h_first + 1;
	h_count = &h_last - &h_first - 1;

	i_count = &i_last - &i_first - 1;
	i_array = &i_first + 1;
	TRNAllies::SetupTRNAllies(GetMapTRNFilename());

	// ivar50 / ivar120 need the damage and shot callbacks.
	WantPreDamage = true;
	WantPostBulletInit = true;
}


const char *Strategy02::GetNextRandomVehicleODF(int Team)
{
	return GetPlayerODF(Team);
}


void Strategy02::AddObject(Handle h)
{
	vrv::hitmarker::ForgetObject(h);
	vrv::announcer::ObjectAdded(h);
#ifndef EDITOR
	char ODFName[64];
	GetObjInfo(h, Get_CFG, ODFName);

	// Chillzone: every craft fires the owner's weapons.
	KnowChill();
	if(m_Chill)
		vrv::chillzone::RemapWeapons(h);

#if 0
#ifdef _DEBUG
	// So we can test gameover logic better
	SetCurHealth(h, 1);
	SetMaxHealth(h, 1);
#endif
#endif

	// Changed NM 10/19/01 - all AI is at skill 3 now by default.
	// Changed NM 4/13/02 - except when starting things up. Then we drop a notch.

	int UseTurretSkill=m_TurretAISkill;
	int UseNonTurretSkill=m_NonTurretAISkill;
#if 0
	if(m_CreatingStartingVehicles)
	{
		if(UseTurretSkill >0)
			UseTurretSkill--;  // bottoms out at zero.
		if(UseNonTurretSkill >0)
			UseNonTurretSkill--;  // bottoms out at zero.
	}
#endif

	// Note: this is the proper way to determine if a handle points to a
	// turret. NM 1/29/05
	char ObjClass[64];
	GetObjInfo(h, Get_GOClass, ObjClass);
	bool isTurret = (_stricmp(ObjClass, "CLASS_TURRETTANK") == 0);

	SetSkill(h, isTurret ? UseTurretSkill : UseNonTurretSkill);

	// MPI: computer units get their own skills; a human recycler building
	// and human assault units drive the computer AIP switches. In every
	// mode: the ODF-driven unit features (patrols, minelayers, replace on
	// death...).
	{
		const float RandomNum = (m_Cpu.FindCPU(GetTeamNum(h)) >= 0) ? GetRandomFloat(1.0f) : 0.0f;
		m_Cpu.AddObject(h, ObjClass, ODFName, RandomNum);
	}

	// ivar120: a new empty ship is safe until someone gets in.
	if((m_RespawnInvulnerableSecs > 0) && IsCraftButNotPerson(h) && !HasPilot(h))
		NoteEmptyShip(h);

	// Nothing else to do for a turret.
	if(isTurret)
		return;

	// Also see if this is a new recycler vehicle (e.g. user upgraded
	// recycler building to vehicle)
	bool IsRecyVehicle = (_stricmp(ObjClass, "CLASS_RECYCLERVEHICLE") == 0);
	if(IsRecyVehicle)
	{
		int Team = GetTeamNum(h);
		// If we're not tracking a recycler vehicle for this team right
		// now, store it.
		if(m_RecyclerHandles[Team] == 0)
			m_RecyclerHandles[Team] = h;
	}

	// Special things for FFA Mode with Thugs. -GBD
	int Team = GetTeamNum(h);
	bool AddToList = true;
	if(!IsTeamplayOn())
	{
		// Scavenger code: added to handle thug scavs in FFA Alliance mode. -GBD
		if((_stricmp(ObjClass, "CLASS_SCAVENGER") == 0) || (_stricmp(ObjClass, "CLASS_SCAVENGERH") == 0))
		{
			AddToList = true;
			for (std::vector<ThugScavengerClass>::iterator iter = ThugScavengerList.begin(); iter != ThugScavengerList.end(); ++iter)
			{
				if(iter->ThugScavengerObject == h)
				{
					AddToList = false;
					break;
				}
			}
			if(AddToList)
			{
				ThugScavengerList.resize(ThugScavengerList.size()+1);
				ThugScavengerClass &sao = ThugScavengerList[ThugScavengerList.size()-1]; // No temporary being created, *much* faster
				memset(&sao, 0, sizeof(ThugScavengerClass)); // Zero things out at start.

				sao.ThugScavengerObject = h;
				sao.ScavengerTeam = Team;
			}
		}
		// Thug code, adding thugs to be thugified. (Thug pilots to switch to Commander's team after 15 seconds)
		else if((_stricmp(ObjClass, "CLASS_PERSON") == 0) && (!IsPlayer(h)))
		{
			for (std::vector<ThugPilotClass>::iterator iter = ThugPilotList.begin(); iter != ThugPilotList.end(); ++iter)
			{
				if(iter->ThugPilotObject == h)
				{
					AddToList = false;
					break;
				}
			}
			if(AddToList)
			{
				ThugPilotList.resize(ThugPilotList.size()+1);
				ThugPilotClass &sao = ThugPilotList[ThugPilotList.size()-1]; // No temporary being created, *much* faster
				memset(&sao, 0, sizeof(ThugPilotClass)); // Zero things out at start.

				sao.ThugPilotObject = h;
				sao.SwitchTickTimer = (15*m_GameTPS); // Set Timer, 15 seconds.
			}
		}
	}
#endif
}

void Strategy02::DeleteObject(Handle h)
{
	vrv::hitmarker::ForgetObject(h);
	vrv::announcer::ObjectRemoved(h);
	if(GetCurWorld()==0 && IsNetworkOn() && IsPerson(h) && DoesFileExist("vrv_boarding_trace.enable.txt"))
		VrvLog("BoardingProbe person removed: pilot=%d team=%d",h,GetTeamNum(h));
#ifndef EDITOR
	char ObjClass[64];
	GetObjInfo(h, Get_GOClass, ObjClass);
	m_Cpu.DeleteObject(h, ObjClass);
#endif
}

// Gets the initial player vehicle as selected in the shell
const char *Strategy02::GetInitialPlayerVehicleODF(int Team)
{
	return GetPlayerODF(Team);
}

// Given a race identifier, get the pilot back (used during a respawn)
const char *Strategy02::GetInitialPlayerPilotODF(char Race)
{
	const char *base = m_RespawnWithSniper ? "ispilo" : "isuser_m"; // isuser_m: the sniper-less pilot
	strcpy_s(TempODFName, base);
	TempODFName[0]=Race;
	// A race without its own pilot gets ISDF's rather than ending the game.
	if(!DoesODFExist(TempODFName))
		strcpy_s(TempODFName, base);
	return TempODFName;
}

// The pilot a team starts or respawns as. Its recycler, vehicle or
// building form, may name it: [GameObjectClass] PilotRespawnWithSniper /
// PilotRespawnWithOutSniper (VSR changelog). Otherwise the race's own
// pilot, or ISDF's when the race has none.
const char *Strategy02::PilotODFForTeam(int Team, bool WithSniper)
{
	if((Team > 0) && (Team < MAX_TEAMS))
	{
		int CmdTeam = Team;
		if(IsTeamplayOn() && (WhichTeamGroup(Team) >= 0))
			CmdTeam = GetCommanderTeam(Team);

		char RecyODF[64] = "";
		Handle Recy = 0;
		if((CmdTeam > 0) && (CmdTeam < MAX_TEAMS))
		{
			Recy = GetObjectByTeamSlot(CmdTeam, DLL_TEAM_SLOT_RECYCLER);
			if(Recy == 0)
				Recy = m_RecyclerHandles[CmdTeam];
		}
		if((Recy == 0) || !GetObjInfo(Recy, Get_CFG, RecyODF))
			strcpy_s(RecyODF, GetInitialRecyclerODF(GetTeamRaceSafe(CmdTeam)));

		if(GetRecyclerPilotODF(RecyODF, WithSniper, TempODFName, sizeof(TempODFName)))
			return TempODFName;
	}

	const char *base = WithSniper ? "ispilo" : "isuser_m"; // isuser_m: the sniper-less pilot
	strcpy_s(TempODFName, base);
	TempODFName[0] = GetTeamRaceSafe(Team);
	if(!DoesODFExist(TempODFName))
		strcpy_s(TempODFName, base);
	return TempODFName;
}

char Strategy02::GetTeamRaceSafe(int Team)
{
	char r = GetRaceOfTeam(Team);
	if((r >= 'a' && r <= 'z') || (r >= 'A' && r <= 'Z'))
		return (r >= 'A' && r <= 'Z') ? static_cast<char>(r - 'A' + 'a') : r;

	if(!IsNetworkOn())
	{
		const int localTeam = GetLocalPlayerTeamNumber();
		if(Team == 1 || Team == localTeam || (localTeam > 0 && WhichTeamGroup(Team) == WhichTeamGroup(localTeam)))
		{
			int ir = IFace_GetInteger("options.instant.myrace");
			if(ir >= 'a' && ir <= 'z') return static_cast<char>(ir);
			if(ir >= 'A' && ir <= 'Z') return static_cast<char>(ir - 'A' + 'a');
			char s[32] = "";
			IFace_GetString("options.instant.myrace", s, sizeof(s));
			if(s[0] >= 'a' && s[0] <= 'z') return s[0];
			if(s[0] >= 'A' && s[0] <= 'Z') return static_cast<char>(s[0] - 'A' + 'a');
			int idx = IFace_GetInteger("options.instant.myraceidx");
			static const char idxRaces[] = { 'i', 'f', 'e', 'c' };
			if(idx >= 0 && idx < 4) return idxRaces[idx];
			return 'i';
		}
		int hisRace = IFace_GetInteger("options.instant.hisrace");
		if(hisRace >= 'a' && hisRace <= 'z') return static_cast<char>(hisRace);
		if(hisRace >= 'A' && hisRace <= 'Z') return static_cast<char>(hisRace - 'A' + 'a');
		int hisIdx = IFace_GetInteger("options.instant.hisraceidx");
		static const char idxRaces[] = { 'i', 'f', 'e', 'c' };
		if(hisIdx >= 0 && hisIdx < 4) return idxRaces[hisIdx];
		return 'f';
	}
	return 'i';
}

// ivar120: keeps h safe for that many seconds or until someone gets in.
// A full list drops the entry closest to running out.
void Strategy02::NoteEmptyShip(Handle h)
{
	int slot = 0;
	for(int i = 0; i < MAX_EMPTY_SHIPS; ++i)
	{
		if((m_EmptyShip[i] == 0) || (m_EmptyShipUntil[i] <= m_ElapsedGameTime))
		{
			slot = i;
			break;
		}
		if(m_EmptyShipUntil[i] < m_EmptyShipUntil[slot])
			slot = i;
	}
	m_EmptyShip[slot] = h;
	m_EmptyShipUntil[slot] = m_ElapsedGameTime + (m_RespawnInvulnerableSecs * m_GameTPS);
}

// Given a race identifier, get the recycler ODF back
const char *Strategy02::GetInitialRecyclerODF(char Race)
{
	const char* pContents = (!IsNetworkOn()) ? nullptr : DLLUtils::GetCheckedNetworkSvar(5, NETLIST_Recyclers);
	if((pContents != NULL) && (pContents[0] != '\0'))
	{
		strcpy_s(TempODFName, pContents);
	}
	else
	{
		char instantRecy[64] = "";
		IFace_GetString("options.instant.string1", instantRecy, sizeof(instantRecy));
		if(instantRecy[0] != '\0' && DoesODFExist(instantRecy))
			strcpy_s(TempODFName, instantRecy);
		else if(DoesODFExist("ivrecy_vsr"))
			strcpy_s(TempODFName, "ivrecy_vsr");
		else
			strcpy_s(TempODFName, "ivrecy_m");
	}
	if(Race >= 'a' && Race <= 'z')
		TempODFName[0] = Race;
	else if(Race >= 'A' && Race <= 'Z')
		TempODFName[0] = static_cast<char>(Race - 'A' + 'a');
	else
		TempODFName[0] = 'i';
	return TempODFName;
}

// Given a race identifier, get the scavenger ODF back
const char *Strategy02::GetInitialScavengerODF(char Race)
{
	strcpy_s(TempODFName, "ivscav");
	TempODFName[0]=Race;
	return TempODFName;
}

// Given a race identifier, get the constructor ODF back
const char *Strategy02::GetInitialConstructorODF(char Race)
{
	strcpy_s(TempODFName, "ivcons");
	TempODFName[0]=Race;
	return TempODFName;
}

// Given a race identifier, get the healer (service truck) ODF back
const char *Strategy02::GetInitialHealerODF(char Race)
{
	strcpy_s(TempODFName, "ivserv");
	TempODFName[0]=Race;
	return TempODFName;
}


// Helper function for SetupTeam(), returns an appropriate spawnpoint.
Vector Strategy02::GetSpawnpointForTeam(int Team)
{
	Vector spawnpointPosition;
	spawnpointPosition.x = spawnpointPosition.y = spawnpointPosition.z = 0.f;

	// Pick a random, ideally safe spawnpoint.
	SpawnpointInfo* pSpawnPointInfo;
	size_t i,count = GetAllSpawnpoints(pSpawnPointInfo, Team);

	// Designer didn't seem to put any spawnpoints on the map :(
	if(count == 0)
	{
		return spawnpointPosition;
	}

	// First pass: see if a spawnpoint exists with this team #
	//
	// Note: using a temporary array allocated on stack to keep track
	// of indices.
	size_t* pIndices = reinterpret_cast<size_t*>(_alloca(count * sizeof(size_t)));
	memset(pIndices, 0, count * sizeof(size_t));
	size_t indexCount = 0;
	for(i=0; i<count; ++i)
	{
		if(pSpawnPointInfo[i].m_Team == Team)
		{
			pIndices[indexCount++] = i;
		}
	}

	// Did we find any spawnpoints in the above search? If so,
	// randomize out of that list and return that
	if(indexCount > 0)
	{
		size_t index = 0;
		// Might be unnecessary, but make sure we return a valid index
		// in [0,indexCount)
		do
		{
			index = static_cast<size_t>(GetRandomFloat(static_cast<float>(indexCount)));
		} while(index >= indexCount);
		return pSpawnPointInfo[pIndices[index]].m_Position;
	}

	// Second pass: build up a list of spawnpoints that appear to have
	// allies close, randomly pick one of those.
	indexCount = 0;
	for(i=0; i<count; ++i)
	{
		if(((pSpawnPointInfo[i].m_DistanceToClosestSameTeam < m_FriendlySpawnMaxAlly) ||
			(pSpawnPointInfo[i].m_DistanceToClosestAlly < m_FriendlySpawnMaxAlly)) &&
		   (pSpawnPointInfo[i].m_DistanceToClosestEnemy >= m_FriendlySpawnMinEnemy))
		{
			pIndices[indexCount++] = i;
		}
	}

	// Did we find any spawnpoints in the above search? If so,
	// randomize out of that list and return that
	if(indexCount > 0)
	{
		size_t index = 0;
		// Might be unnecessary, but make sure we return a valid index
		// in [0,indexCount)
		do
		{
			index = static_cast<size_t>(GetRandomFloat(static_cast<float>(indexCount)));
		} while(index >= indexCount);
		return pSpawnPointInfo[pIndices[index]].m_Position;
	}

	// Third pass: Make up a list of spawnpoints that appear to have
	// no enemies close.
	indexCount = 0;
	for(i=0; i<count; ++i)
	{
		if(pSpawnPointInfo[i].m_DistanceToClosestEnemy >= m_RandomSpawnMinEnemy)
		{
			pIndices[indexCount++] = i;
		}
	}

	// Did we find any spawnpoints in the above search? If so,
	// randomize out of that list and return that
	if(indexCount > 0)
	{
		size_t index = 0;
		// Might be unnecessary, but make sure we return a valid index
		// in [0,indexCount)
		do
		{
			index = static_cast<size_t>(GetRandomFloat(static_cast<float>(indexCount)));
		} while(index >= indexCount);
		return pSpawnPointInfo[pIndices[index]].m_Position;
	}

	// If here, all spawnpoints have an enemy within
	// RANDOM_SPAWNPOINT_MIN_ENEMY.  Fallback to old code.
	return GetRandomSpawnpoint(Team);
}


// Sets up the side's commander's extra vehicles, such a recycler or
// more.  Does *not* create the player vehicle for them, 
// however. [That's to be done in SetupPlayer.]  Safe to be called
// multiple times for each player on that team
//
// If Teamplay is off, this function is called once per player.
//
// If Teamplay is on, this function is called only on the
// _defensive_ team number for an alliance. 
void Strategy02::SetupTeam(int Team)
{
#ifndef EDITOR
	if((Team<1) || (Team>=MAX_TEAMS))
		return;
	if(m_TeamIsSetUp[Team])
		return;

	// Chillzone: no recycler, no starting force, no scrap; each team has its
	// place on a ring about the map's start, where its player comes back.
	KnowChill();
	if(m_Chill)
	{
		float x = 0.0f, z = 0.0f;
		vrv::chillzone::Spot(Team, m_ChillX, m_ChillZ, x, z);
		m_TeamPos[3*Team+0] = x;
		m_TeamPos[3*Team+1] = TerrainFindFloor(x, z) + 2.5f;
		m_TeamPos[3*Team+2] = z;
		m_TeamIsSetUp[Team] = true;
		VrvLog("Chillzone: team %d starts at (%.0f, %.0f)", Team, x, z);
		return;
	}

	char TeamRace=GetTeamRaceSafe(Team);
	if(IsTeamplayOn())
		SetMPTeamRace(WhichTeamGroup(Team), TeamRace); // Lock this down to prevent changes.

	// VSR maps mark one base area per player for FFA and MPI: team N starts
	// at path "Player_N" (MI "FFA Path Instructions.txt", "Game Mode Map
	// Paths.txt"); else the map's spawnpoints decide.
	Vector spawnpointPosition;
	char PlayerPath[16];
	// Teamplay MPI: the human side's commander, whatever its team, at
	// Player_1.
	const bool HumanMpiSide = m_MpiMode && (IsTeamplayOn() || !IsNetworkOn()) && (WhichTeamGroup(Team) == WhichTeamGroup(1));
	sprintf_s(PlayerPath, "Player_%d", HumanMpiSide ? 1 : Team);
	if((m_MpiMode || !IsTeamplayOn()) && PathExists(PlayerPath))
		spawnpointPosition = PathStart(PlayerPath);
	else
		spawnpointPosition = GetSpawnpointForTeam(Team);

	// VSR: the recycler stands on the spawn point itself, and the
	// commander starts next to it. With ivar118 everything faces the map
	// center in a fixed symmetric formation: the commander in front of the
	// recycler, the starting vehicles on both sides behind it.
	Vector front(-spawnpointPosition.x, 0.0f, -spawnpointPosition.z);
	{
		const float len = sqrtf((front.x * front.x) + (front.z * front.z));
		if(len > 1.0f)
		{
			front.x /= len;
			front.z /= len;
		}
		else
			front = Vector(0.0f, 0.0f, 1.0f);
	}
	const Vector right(front.z, 0.0f, -front.x);

	Vector commanderPos;
	if(m_FaceCenter)
	{
		commanderPos = spawnpointPosition;
		commanderPos.x += front.x * FORMATION_COMMANDER_AHEAD;
		commanderPos.z += front.z * FORMATION_COMMANDER_AHEAD;
	}
	else
		commanderPos = GetPositionNear(spawnpointPosition, VEHICLE_SPACING_DISTANCE, 2*VEHICLE_SPACING_DISTANCE);
	commanderPos.y = TerrainFindFloor(commanderPos.x, commanderPos.z) + 2.5f;

	// Store position we created them at for later
	m_TeamPos[3*Team+0] = commanderPos.x;
	m_TeamPos[3*Team+1] = commanderPos.y;
	m_TeamPos[3*Team+2] = commanderPos.z;

	// Build the recycler, if it's not preplaced on the map. Its starting
	// variant ("_vsr") goes to the starting vehicles.
	char Variant[16] = "";
	Handle RecyH = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if(RecyH != 0)
	{
		char RecyODF[64];
		if(GetObjInfo(RecyH, Get_CFG, RecyODF))
			GetStartingVariant(RecyODF, Variant, sizeof(Variant));
	}
	else
	{
		Vector recyPos = spawnpointPosition;
		recyPos.y = TerrainFindFloor(recyPos.x, recyPos.z) + kfSPAWN_HEIGHT;
		const char *RecyODF = GetInitialRecyclerODF(TeamRace);
		GetStartingVariant(RecyODF, Variant, sizeof(Variant));
		int VehicleH;
		VehicleH = BuildObject(RecyODF, Team, recyPos);
		if(m_FaceCenter)
			FaceMapCenter(VehicleH);
		else
			SetRandomHeadingAngle(VehicleH);
		m_RecyclerHandles[Team] = VehicleH;
		SetGroup(VehicleH, 0);
	}

	VrvLog("Team %d: recycler at spawn point (%.0f, %.0f), commander at (%.0f, %.0f), %s, variant '%s'",
		Team, spawnpointPosition.x, spawnpointPosition.z, commanderPos.x, commanderPos.z,
		m_FaceCenter ? "formation facing the center" : "random facing", Variant);

	// Drop skill level while we build things.
	m_CreatingStartingVehicles=true;
	if(m_FaceCenter)
		StartKit::SpawnInFormation(Team, TeamRace, m_StartingVehiclesMask, spawnpointPosition, front, Variant);
	else
		StartKit::Spawn(Team, TeamRace, m_StartingVehiclesMask, spawnpointPosition, false, Variant);
	m_CreatingStartingVehicles=false;
	int rank = 0; // teammates placed in the formation so far

	SetScrap(Team, 40);

	// Modified spawn code to handle FFA Alliances with thugs. -GBD
	if(IsTeamplayOn()) 
	{
		for(int i=GetFirstAlliedTeam(Team); i <= GetLastAlliedTeam(Team); i++) 
		{
			if((i < 0) || (i >= MAX_TEAMS))
				continue; // m_TeamPos has room for teams 0..MAX_TEAMS-1 only
			if(i!=Team)
			{
				// Get a new position near the team's central position; in
				// the formation, beside the commander, left and right.
				Vector pos;
				if(m_FaceCenter)
				{
					const float side = (rank % 2) ? -1.0f : 1.0f;
					const float out = FORMATION_ALLY_SPACING * (float)((rank / 2) + 1);
					pos = commanderPos;
					pos.x += right.x * side * out;
					pos.z += right.z * side * out;
					pos.y = TerrainFindFloor(pos.x, pos.z) + 2.5f;
					++rank;
				}
				else
					pos = GetPositionNear(spawnpointPosition, AllyMinRadiusAway, AllyMaxRadiusAway);

				// In teamplay, store where offense players were created for respawns later
				m_TeamPos[3*i+0] = pos.x;
				m_TeamPos[3*i+1] = pos.y;
				m_TeamPos[3*i+2] = pos.z;
			} // Loop over allies not the commander
		}
	}
	else // FFA Mode. -GBD
	{
		for(int i = 0; i<MAX_TEAMS; i++)
		{
			if((i!=Team) && (m_AllyTeams[Team] == m_AllyTeams[i]))
			{
				Vector NewPosition = GetPositionNear(spawnpointPosition, AllyMinRadiusAway, AllyMaxRadiusAway);

				m_TeamPos[3*i+0]=NewPosition.x;
				m_TeamPos[3*i+1]=NewPosition.y;
				m_TeamPos[3*i+2]=NewPosition.z;
			}
		}
	}

#if 0//def _DEBUG
	// Test out spawn point safety
	{
		SpawnpointInfo* pSpawnPointInfo;
		size_t i,count = GetAllSpawnpoints(pSpawnPointInfo, 7 - Team);
	}
#endif

	m_TeamIsSetUp[Team] = true;
#endif // #ifndef EDITOR
}

// Given an index into the Player list, build everything for a given
// single player (i.e. a vehicle of some sorts), and set up the team
// as well as necessary
Handle Strategy02::SetupPlayer(int Team)
{
#ifndef EDITOR
	Handle PlayerH = 0;
	Vector spawnpointPosition;
	memset(&spawnpointPosition, 0, sizeof(spawnpointPosition));

	if((Team<0) || (Team>=MAX_TEAMS))
		return 0; // Sanity check... do NOT proceed

	m_SpawnedAtTime[Team] = m_ElapsedGameTime; // Note when they spawned in.

	int TeamBlock=WhichTeamGroup(Team);

	if(EditingSession())
	{
		// An editing session (T-1009) builds no recycler and no starting
		// vehicles, so a save keeps only what the player placed, but the player
		// still gets a craft of their own: the VRV runtime (jet, HUD, orders)
		// binds to it and the editor opens over the map.
		spawnpointPosition = GetSpawnpointForTeam(Team);
	}
	else if((!IsTeamplayOn()) || (TeamBlock<0))
	{
		// This player is their own commander; set up their equipment.
		if(!m_ThugFlag[Team]) // If this player is a commander. -GBD
		{
			SetupTeam(Team);
		}

		// Now put player near his recycler
		spawnpointPosition.x = m_TeamPos[3*Team+0];
		spawnpointPosition.z = m_TeamPos[3*Team+2];
		spawnpointPosition.y = TerrainFindFloor(spawnpointPosition.x, spawnpointPosition.z) + 2.5f;
	}
	else
	{
		// Teamplay. Gotta put them near their defensive player. Also, 
		// always ensure the recycler/etc has been set up for this
		// team if we know who they are
		SetupTeam(GetCommanderTeam(Team));

		// SetupTeam will fill in the m_TeamPos[] array of positions
		// for both the commander and offense players, so read out the
		// results
		spawnpointPosition.x = m_TeamPos[3*Team+0];
		spawnpointPosition.z = m_TeamPos[3*Team+2];
		spawnpointPosition.y = TerrainFindFloor(spawnpointPosition.x, spawnpointPosition.z) + 2.5f;
	} // Teamplay setup

	char playerOdf[64];
	const char *rawOdf = GetPlayerODF(Team);
	if(!rawOdf || !rawOdf[0]) rawOdf = "ivscout";
	char playerVariant[16] = "";
	Handle recyH = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if(recyH != 0)
	{
		char recyCfg[64];
		if(GetObjInfo(recyH, Get_CFG, recyCfg))
			GetStartingVariant(recyCfg, playerVariant, sizeof(playerVariant));
	}
	if(playerVariant[0] == '\0')
	{
		const char *recyOdf = GetInitialRecyclerODF(GetTeamRaceSafe(Team));
		if(recyOdf) GetStartingVariant(recyOdf, playerVariant, sizeof(playerVariant));
	}
	if(playerVariant[0] == '\0' && DoesODFExist("ivscout_vsr"))
		strcpy_s(playerVariant, "_vsr");

	if(!RaceVariantODF(playerOdf, sizeof(playerOdf), GetTeamRaceSafe(Team), rawOdf, playerVariant))
		strcpy_s(playerOdf, rawOdf);

	PlayerH = BuildObject(playerOdf, Team, spawnpointPosition);

	// The starting pilot is of the team's race (or the one its recycler
	// names) and carries the sniper rifle unless the sniper option is off.
	SetPilotClass(PlayerH, PilotODFForTeam(Team, m_SniperMode != 2));
	if(m_FaceCenter)
		FaceMapCenter(PlayerH);
	else
		SetRandomHeadingAngle(PlayerH);

	// If on team 0 (dedicated server team), make this object gone from the world
	if(!Team)
		MakeInert(PlayerH);

	return PlayerH;
#else
	return 0;
#endif // #ifndef EDITOR
}

// Internal one-time setup
void Strategy02::Init(void)
{
	Handle PlayerH = 0;
	Handle PlayerEntryH = 0;

	// Ensure variables pre-init'd to zero at the start

	if(i_array)
		memset(i_array, 0, i_count*sizeof(int));
	if(f_array)
		memset(f_array, 0, f_count*sizeof(float));
	if(h_array)
		memset(h_array, 0, h_count*sizeof(Handle));
	if(b_array)
		memset(b_array, 0, b_count*sizeof(bool));
#ifndef EDITOR

	StartKit::ReadList();

	m_FriendlySpawnMaxAlly = FRIENDLY_SPAWNPOINT_MAX_ALLY;
	m_FriendlySpawnMinEnemy = FRIENDLY_SPAWNPOINT_MIN_ENEMY;
	m_RandomSpawnMinEnemy = RANDOM_SPAWNPOINT_MIN_ENEMY;

	// Read from the map's .trn file whether we respawn at altitude or
	// not.
	{
		const char* pMapName = GetVarItemStr("network.session.svar0");
		char mapTrnFile[128];
		strcpy_s(mapTrnFile, pMapName);
		char* pDot = strrchr(mapTrnFile, '.');
		if(pDot)
		{
			*pDot = 0;
			strcat_s(mapTrnFile, ".trn");
			OpenODF(mapTrnFile);
			GetODFBool(mapTrnFile, "DLL", "RespawnAtLowAltitude", &m_RespawnAtLowAltitude, false);
			// VSR: maps can tune the "safe" spawnpoint distances.
			GetODFFloat(mapTrnFile, "DLL", "FriendlySpawnpointMaxAllyRange", &m_FriendlySpawnMaxAlly, FRIENDLY_SPAWNPOINT_MAX_ALLY);
			GetODFFloat(mapTrnFile, "DLL", "FriendlySpawnpointMinEnemyRange", &m_FriendlySpawnMinEnemy, FRIENDLY_SPAWNPOINT_MIN_ENEMY);
			GetODFFloat(mapTrnFile, "DLL", "RandomSpawnpointMinEnemyRange", &m_RandomSpawnMinEnemy, RANDOM_SPAWNPOINT_MIN_ENEMY);
			CloseODF(mapTrnFile);
		}
	}

	// Set up some variables based on how things appear in the world
	m_DidInit=true;
	m_KillLimit = GetVarItemInt("network.session.ivar0");
	m_TotalGameTime = GetVarItemInt("network.session.ivar1");
	// Skip ivar2-- player limit. Assume the netmgr takes care of that.
	// ivar4 (vehicle prefs 1) read elsewhere.
	m_StartingVehiclesMask = GetVarItemInt("network.session.ivar7");
	if(!IsNetworkOn() && m_StartingVehiclesMask == 0)
	{
		int pf = IFace_GetInteger("shell.instant.playerforce");
		if(pf == 0) m_StartingVehiclesMask = 3;
		else if(pf == 1) m_StartingVehiclesMask = 51;
		else if(pf == 2) m_StartingVehiclesMask = -1;
		else m_StartingVehiclesMask = 51;
	}

	m_bIsFriendlyFireOn = (GetVarItemInt("network.session.ivar32") != 0);

	// MPI (ivar12 = 1): humans against computer teams, run by CpuDirector
	// as in the 1.3 MPI DLL. With teamplay the humans are team 1's group;
	// in FFA every human team plays for itself (FFA MPI), the computers on
	// Enemy_11..15, and the FFA alliances (ivar60/67-80) stand.
	m_Cpu.Init();
	vrv::doublestats::Init(GetVarItemInt("network.session.ivar122"),
		GetVarItemInt("network.session.ivar123"));
	vrv::parallelscrap::SetEnabled(GetVarItemInt("network.session.ivar56") != 0 ? 1 : 0);
	if(vrv::doublestats::HpActive() || vrv::doublestats::AmmoActive())
		VrvLog("Stats: health %d%%, ammo %d%% (MPI)", vrv::doublestats::HpPercent(), vrv::doublestats::AmmoPercent());
	m_MpiMode = (GetVarItemInt("network.session.ivar12") != 0) || !IsNetworkOn();
	if(m_MpiMode) vrv::orders::mpiDifficulty=vrv::difficulty::Normalize(GetVarItemInt("network.session.ivar115"));
	// ivar23 is the human scrap cheat in MPI, but an FFA alliance value
	// without teamplay.
	m_HumanScrapCheat = (m_MpiMode && (IsTeamplayOn() || !IsNetworkOn())) ? GetVarItemInt("network.session.ivar23") : 0;
	if(m_HumanScrapCheat < 0)
		m_HumanScrapCheat = 0;
	else if(m_HumanScrapCheat > 3)
		m_HumanScrapCheat = 3;

	// ST Capture (ivar53 = 4): hold every capture point to win.
	m_CaptureMode = (GetVarItemInt("network.session.ivar53") == 4) ? 1 : 0;
	m_CaptureSeconds = GetVarItemInt("network.session.ivar54");
	if(m_CaptureSeconds <= 0)
		m_CaptureSeconds = 60;
	else if(m_CaptureSeconds < 30)
		m_CaptureSeconds = 30;
	else if(m_CaptureSeconds > 120)
		m_CaptureSeconds = 120;

	// Override the bitfields set in the shell, so that you start with
	// 2 turrets, or nothing. MPI uses all the bits.
	if(m_StartingVehiclesMask && !m_MpiMode)
		m_StartingVehiclesMask = 3;

	m_PointsForAIKill=(GetVarItemInt("network.session.ivar14") != 0);
	m_KillForAIKill=(GetVarItemInt("network.session.ivar15") != 0);
	// VSR's sniper option: 2 off, 0 sniper rifle at start only, 1 also on respawn.
	m_SniperMode = GetVarItemInt("network.session.ivar16");
	if((m_SniperMode < 0) || (m_SniperMode > 2))
		m_SniperMode = 2;
	m_RespawnWithSniper = (m_SniperMode == 1);

	// VSR ST options: player friendly fire (ivar50), no starting loose
	// scrap (ivar117), spawn facing the map center (ivar118), respawn
	// invulnerability in seconds (ivar120).
	m_PlayerFriendlyFire = (GetVarItemInt("network.session.ivar50") != 0);
	m_FaceCenter = (GetVarItemInt("network.session.ivar118") > 0);
	// ivar55 (VSR default 0): an allied AI pilot getting into an empty
	// allied ship joins the ship's team, so the ship stays with its owner.
	// Other values let the ship go over to the pilot's team.
	m_AlliedPilotTakesShip = (GetVarItemInt("network.session.ivar55") != 0);
	// ivar119: restore players on rejoin, 1 by name, 2 by slot.
	m_Restore.Init(GetVarItemInt("network.session.ivar119"));
	m_Cpu.SetKeepNavsInside(true);
	// VRV tactical orders, reactive Go To and autonomous roles run in MP and SP:
	m_Cpu.SetReactiveGoto(true);
	m_Cpu.SetMenuOrders(true);
	m_RespawnInvulnerableSecs = GetVarItemInt("network.session.ivar120");
	if(m_RespawnInvulnerableSecs < 0)
		m_RespawnInvulnerableSecs = 0;
	if(GetVarItemInt("network.session.ivar117") == 1)
		m_Cpu.RemoveLooseScrap();

	m_TurretAISkill = GetVarItemInt("network.session.ivar17");
	if(m_TurretAISkill<0)
		m_TurretAISkill=0;
	else if(m_TurretAISkill>3)
		m_TurretAISkill=3;
	m_NonTurretAISkill = GetVarItemInt("network.session.ivar18");
	if(m_NonTurretAISkill<0)
		m_NonTurretAISkill=0;
	else if(m_NonTurretAISkill>3)
		m_NonTurretAISkill=3;

	// Remvoed m_alliances, now just uses "m_HasAllies[TEAM]" flag set below. -GBD
	/*
	if(IsTeamplayOn())
	{
		m_Alliances = 0; // clear this 
	}

	else 
	*/
	
	// Redone ally code. -GBD
	// Note: currently ivar23 must be >0 for allies to send units to eachother. -GBD
	memset(m_AllyTeams, 0, sizeof(m_AllyTeams));
	if(!IsTeamplayOn())
	{
		// Grab the "Team" numbers. 
		m_AllyTeams[1] = GetVarItemInt("network.session.ivar60");
		m_AllyTeams[2] = GetVarItemInt("network.session.ivar67");
		m_AllyTeams[3] = GetVarItemInt("network.session.ivar68");
		m_AllyTeams[4] = GetVarItemInt("network.session.ivar69");
		m_AllyTeams[5] = GetVarItemInt("network.session.ivar70");
		m_AllyTeams[6] = GetVarItemInt("network.session.ivar71");
		m_AllyTeams[7] = GetVarItemInt("network.session.ivar72");
		m_AllyTeams[8] = GetVarItemInt("network.session.ivar73");
		m_AllyTeams[9] = GetVarItemInt("network.session.ivar74");
		m_AllyTeams[10] = GetVarItemInt("network.session.ivar75");
		m_AllyTeams[11] = GetVarItemInt("network.session.ivar76");
		m_AllyTeams[12] = GetVarItemInt("network.session.ivar77");
		m_AllyTeams[13] = GetVarItemInt("network.session.ivar78");
		m_AllyTeams[14] = GetVarItemInt("network.session.ivar79");
		m_AllyTeams[15] = GetVarItemInt("network.session.ivar80");

		// Thug bools. 0 = Commander, 1 = Thug.
		m_ThugFlag[1] = GetVarItemInt("network.session.ivar81");
		m_ThugFlag[2] = GetVarItemInt("network.session.ivar82");
		m_ThugFlag[3] = GetVarItemInt("network.session.ivar83");
		m_ThugFlag[4] = GetVarItemInt("network.session.ivar84");
		m_ThugFlag[5] = GetVarItemInt("network.session.ivar85");
		m_ThugFlag[6] = GetVarItemInt("network.session.ivar86");
		m_ThugFlag[7] = GetVarItemInt("network.session.ivar87");
		m_ThugFlag[8] = GetVarItemInt("network.session.ivar88");
		m_ThugFlag[9] = GetVarItemInt("network.session.ivar89");
		m_ThugFlag[10] = GetVarItemInt("network.session.ivar90");
		m_ThugFlag[11] = GetVarItemInt("network.session.ivar91");
		m_ThugFlag[12] = GetVarItemInt("network.session.ivar92");
		m_ThugFlag[13] = GetVarItemInt("network.session.ivar93");
		m_ThugFlag[14] = GetVarItemInt("network.session.ivar94");
		m_ThugFlag[15] = GetVarItemInt("network.session.ivar95");

		// The ally values index m_TeamHasCommander[] below; anything outside
		// 0..MAX_TEAMS-1 from a map .inf or the shell means "no ally".
		for(int t = 1; t < MAX_TEAMS; t++)
			if((m_AllyTeams[t] < 0) || (m_AllyTeams[t] >= MAX_TEAMS))
				m_AllyTeams[t] = 0;

		// Loop over all teams, and ally them if they're set to be allies. 
		for(int x = 1; x < MAX_TEAMS; x++)
		{
			for(int y = 1; y < MAX_TEAMS; y++)
			{
				if((m_AllyTeams[x] > 0) && (x != y) && (m_AllyTeams[x] == m_AllyTeams[y]))
				{
					Ally(x, y);
					m_HasAllies[x] = true;
				}
			}
		}	// Finshed looping.

		// Setup their commander.
		for(int i = 1; i < MAX_TEAMS; i++)
		{
			if(!m_TeamHasCommander[m_AllyTeams[i]]) // This team has no set commander, lets find one. 
			{
				for(int x = 0; x < MAX_TEAMS;x++)
				{
					if((!m_ThugFlag[x]) && (m_AllyTeams[i] == m_AllyTeams[x])) // This is a commander, set them for their team. 
					{
						m_TeamHasCommander[m_AllyTeams[i]] = true;
						break; //found one.
					}
				}

				if(!m_TeamHasCommander[m_AllyTeams[i]]) // Uh oh, no commander set. Pick the first player.
				{
					for(int p = 0; p < MAX_TEAMS; p++)
					{
						if(m_AllyTeams[p] == m_AllyTeams[i]) // This player is on same team. flag them.
						{
							m_ThugFlag[p] = false;
							m_TeamHasCommander[m_AllyTeams[i]] = true;
							break; // found one.
						}
					}
				}
			}
		}
	}

	// Old code. This was such a clunky method :( -GBD
	/*
	else
	{
		m_Alliances = GetVarItemInt("network.session.ivar23");
		switch (m_Alliances)
		{
		// Original Teams
		case 1: // 1+2 vs 3+4
			Ally(1, 2);
			Ally(2, 1);
			Ally(3, 4);
			Ally(4, 3);
			break;

		case 2: // 1+3 vs 2+4
			Ally(1, 3);
			Ally(3, 1);
			Ally(2, 4);
			Ally(4, 2);
			break;

		case 3: // 1+4 vs 2+3
			Ally(1, 4);
			Ally(4, 1);
			Ally(2, 3);
			Ally(3, 2);
			break;

		// Mass Pairs
		case 11: // vs 13+14
			Ally(13, 14);
			Ally(14, 13);
		case 12: // vs 11+12
			Ally(11, 12);
			Ally(12, 11);
		case 13: // vs 9+10
			Ally( 9, 10);
			Ally(10,  9);
		case 14: // vs 7+8
			Ally( 7,  8);
			Ally( 8,  7);
		case 15: // 1+2 vs 3+4 vs 5+6
			Ally( 5,  6);
			Ally( 6,  5);
			Ally( 3,  4);
			Ally( 4,  3);
			Ally( 1,  2);
			Ally( 2,  1);
			break;

		// Mass Triads
		case 16: // vs 10+11+12
			Ally(10, 11);
			Ally(10, 12);
			Ally(11, 10);
			Ally(11, 12);
			Ally(12, 10);
			Ally(12, 11);
		case 17: // vs 7+8+9
			Ally( 7,  8);
			Ally( 7,  9);
			Ally( 8,  7);
			Ally( 8,  9);
			Ally( 9,  7);
			Ally( 9,  8);
		case 18: // 1+2+3 vs 4+5+6
			Ally( 4,  5);
			Ally( 4,  6);
			Ally( 5,  4);
			Ally( 5,  6);
			Ally( 6,  4);
			Ally( 6,  5);
			Ally( 1,  2);
			Ally( 1,  3);
			Ally( 2,  1);
			Ally( 2,  3);
			Ally( 3,  1);
			Ally( 3,  2);
			break;

		// Mass Quartets
		case 19: // vs 9+10+11+12
			Ally( 9, 10);
			Ally( 9, 11);
			Ally( 9, 12);
			Ally(10,  9);
			Ally(10, 11);
			Ally(10, 12);
			Ally(11,  9);
			Ally(11, 10);
			Ally(11, 12);
			Ally(12,  9);
			Ally(12, 10);
			Ally(12, 11);
		case 20: // 1+2+3+4 vs 5+6+7+8
			Ally( 5,  6);
			Ally( 5,  7);
			Ally( 5,  8);
			Ally( 6,  5);
			Ally( 6,  7);
			Ally( 6,  8);
			Ally( 7,  5);
			Ally( 7,  6);
			Ally( 7,  8);
			Ally( 8,  5);
			Ally( 8,  6);
			Ally( 8,  7);
			Ally( 1,  2);
			Ally( 1,  3);
			Ally( 1,  4);
			Ally( 2,  1);
			Ally( 2,  3);
			Ally( 2,  4);
			Ally( 3,  1);
			Ally( 3,  2);
			Ally( 3,  4);
			Ally( 4,  1);
			Ally( 4,  2);
			Ally( 4,  3);
			break;

		// Mass Mixed Quartets
		case 21: // vs 9+10+11+12
			Ally( 9, 10);
			Ally( 9, 11);
			Ally( 9, 12);
			Ally(10,  9);
			Ally(10, 11);
			Ally(10, 12);
			Ally(11,  9);
			Ally(11, 10);
			Ally(11, 12);
			Ally(12,  9);
			Ally(12, 10);
			Ally(12, 11);
		case 22: // 1+3+5+7 vs 2+4+6+8
			Ally( 2,  4);
			Ally( 2,  6);
			Ally( 2,  8);
			Ally( 4,  2);
			Ally( 4,  6);
			Ally( 4,  8);
			Ally( 6,  2);
			Ally( 6,  4);
			Ally( 6,  8);
			Ally( 8,  2);
			Ally( 8,  4);
			Ally( 8,  6);
			Ally( 1,  3);
			Ally( 1,  5);
			Ally( 1,  7);
			Ally( 3,  1);
			Ally( 3,  5);
			Ally( 3,  7);
			Ally( 5,  1);
			Ally( 5,  3);
			Ally( 5,  7);
			Ally( 7,  1);
			Ally( 7,  3);
			Ally( 7,  5);
			break;

		// Heptets
		case 23: // 1+2+3+4+5+6+7 vs 8+9+10+11+12+13+14
			Ally( 1,  2);
			Ally( 1,  3);
			Ally( 1,  4);
			Ally( 1,  5);
			Ally( 1,  6);
			Ally( 1,  7);
			Ally( 2,  1);
			Ally( 2,  3);
			Ally( 2,  4);
			Ally( 2,  5);
			Ally( 2,  6);
			Ally( 2,  7);
			Ally( 3,  1);
			Ally( 3,  2);
			Ally( 3,  4);
			Ally( 3,  5);
			Ally( 3,  6);
			Ally( 3,  7);
			Ally( 4,  1);
			Ally( 4,  2);
			Ally( 4,  3);
			Ally( 4,  5);
			Ally( 4,  6);
			Ally( 4,  7);
			Ally( 5,  1);
			Ally( 5,  2);
			Ally( 5,  3);
			Ally( 5,  4);
			Ally( 5,  6);
			Ally( 5,  7);
			Ally( 6,  1);
			Ally( 6,  2);
			Ally( 6,  3);
			Ally( 6,  4);
			Ally( 6,  5);
			Ally( 6,  7);
			Ally( 7,  1);
			Ally( 7,  2);
			Ally( 7,  3);
			Ally( 7,  4);
			Ally( 7,  5);
			Ally( 7,  6);
			Ally( 8,  9);
			Ally( 8, 10);
			Ally( 8, 11);
			Ally( 8, 12);
			Ally( 8, 13);
			Ally( 8, 14);
			Ally( 9,  8);
			Ally( 9, 10);
			Ally( 9, 11);
			Ally( 9, 12);
			Ally( 9, 13);
			Ally( 9, 14);
			Ally(10,  8);
			Ally(10,  9);
			Ally(10, 11);
			Ally(10, 12);
			Ally(10, 13);
			Ally(10, 14);
			Ally(11,  8);
			Ally(11,  9);
			Ally(11, 10);
			Ally(11, 12);
			Ally(11, 13);
			Ally(11, 14);
			Ally(12,  8);
			Ally(12,  9);
			Ally(12, 10);
			Ally(12, 11);
			Ally(12, 13);
			Ally(12, 14);
			Ally(13,  8);
			Ally(13,  9);
			Ally(13, 10);
			Ally(13, 11);
			Ally(13, 12);
			Ally(13, 14);
			Ally(14,  8);
			Ally(14,  9);
			Ally(14, 10);
			Ally(14, 11);
			Ally(14, 12);
			Ally(14, 13);
			break;

		// Mixed Heptets
		case 24: // 1+3+5+7+9+11+13 vs 2+4+6+8+10+12+14
			Ally( 1,  3);
			Ally( 1,  5);
			Ally( 1,  7);
			Ally( 1,  9);
			Ally( 1, 11);
			Ally( 1, 13);
			Ally( 3,  1);
			Ally( 3,  5);
			Ally( 3,  7);
			Ally( 3,  9);
			Ally( 3, 11);
			Ally( 3, 13);
			Ally( 5,  1);
			Ally( 5,  3);
			Ally( 5,  7);
			Ally( 5,  9);
			Ally( 5, 11);
			Ally( 5, 13);
			Ally( 7,  1);
			Ally( 7,  3);
			Ally( 7,  5);
			Ally( 7,  9);
			Ally( 7, 11);
			Ally( 7, 13);
			Ally( 9,  1);
			Ally( 9,  3);
			Ally( 9,  5);
			Ally( 9,  7);
			Ally( 9, 11);
			Ally( 9, 13);
			Ally(11,  1);
			Ally(11,  3);
			Ally(11,  5);
			Ally(11,  7);
			Ally(11,  9);
			Ally(11, 13);
			Ally(13,  1);
			Ally(13,  3);
			Ally(13,  5);
			Ally(13,  7);
			Ally(13,  9);
			Ally(13, 11);
			Ally( 2,  4);
			Ally( 2,  6);
			Ally( 2,  8);
			Ally( 2, 10);
			Ally( 2, 12);
			Ally( 2, 14);
			Ally( 4,  2);
			Ally( 4,  6);
			Ally( 4,  8);
			Ally( 4, 10);
			Ally( 4, 12);
			Ally( 4, 14);
			Ally( 6,  2);
			Ally( 6,  4);
			Ally( 6,  8);
			Ally( 6, 10);
			Ally( 6, 12);
			Ally( 6, 14);
			Ally( 8,  2);
			Ally( 8,  4);
			Ally( 8,  6);
			Ally( 8, 10);
			Ally( 8, 12);
			Ally( 8, 14);
			Ally(10,  2);
			Ally(10,  4);
			Ally(10,  6);
			Ally(10,  8);
			Ally(10, 12);
			Ally(10, 14);
			Ally(12,  2);
			Ally(12,  4);
			Ally(12,  6);
			Ally(12,  8);
			Ally(12, 10);
			Ally(12, 14);
			Ally(14,  2);
			Ally(14,  4);
			Ally(14,  6);
			Ally(14,  8);
			Ally(14, 10);
			Ally(14, 12);
			break;

		// Quintet
		case 25: // 1+2+3+4+5 vs 6+7+8+9+10
			Ally( 1,  2);
			Ally( 1,  3);
			Ally( 1,  4);
			Ally( 1,  5);
			Ally( 2,  1);
			Ally( 2,  3);
			Ally( 2,  4);
			Ally( 2,  5);
			Ally( 3,  1);
			Ally( 3,  2);
			Ally( 3,  4);
			Ally( 3,  5);
			Ally( 4,  1);
			Ally( 4,  2);
			Ally( 4,  3);
			Ally( 4,  5);
			Ally( 5,  1);
			Ally( 5,  2);
			Ally( 5,  3);
			Ally( 5,  4);
			Ally( 6,  7);
			Ally( 6,  8);
			Ally( 6,  9);
			Ally( 6, 10);
			Ally( 7,  6);
			Ally( 7,  8);
			Ally( 7,  9);
			Ally( 7, 10);
			Ally( 8,  6);
			Ally( 8,  7);
			Ally( 8,  9);
			Ally( 8, 10);
			Ally( 9,  6);
			Ally( 9,  7);
			Ally( 9,  8);
			Ally( 9, 10);
			Ally(10,  6);
			Ally(10,  7);
			Ally(10,  8);
			Ally(10,  9);
			break;

		case 26: // 1+3+5+7+9 vs 2+4+6+8+10
			Ally( 1,  3);
			Ally( 1,  5);
			Ally( 1,  7);
			Ally( 1,  9);
			Ally( 3,  1);
			Ally( 3,  5);
			Ally( 3,  7);
			Ally( 3,  9);
			Ally( 5,  1);
			Ally( 5,  3);
			Ally( 5,  7);
			Ally( 5,  9);
			Ally( 7,  1);
			Ally( 7,  3);
			Ally( 7,  5);
			Ally( 7,  9);
			Ally( 9,  1);
			Ally( 9,  3);
			Ally( 9,  5);
			Ally( 9,  7);
			Ally( 2,  4);
			Ally( 2,  6);
			Ally( 2,  8);
			Ally( 2, 10);
			Ally( 4,  2);
			Ally( 4,  6);
			Ally( 4,  8);
			Ally( 4, 10);
			Ally( 6,  2);
			Ally( 6,  4);
			Ally( 6,  8);
			Ally( 6, 10);
			Ally( 8,  2);
			Ally( 8,  4);
			Ally( 8,  6);
			Ally( 8, 10);
			Ally(10,  2);
			Ally(10,  4);
			Ally(10,  6);
			Ally(10,  8);
			break;

		case 0:
		default:
			m_Alliances = 0; // clear this in case it wasn't in 0..3 or 11..26
		}
	} // Teamplay is off
	*/

	// Chillzone: everybody on one side and friendly fire always on, the
	// map's own opponents ([VRV] hostile) stay opponents; no starting force;
	// the map's craft hold where the map put them.
	KnowChill();
	if(m_Chill)
	{
		m_bIsFriendlyFireOn = true;
		m_PlayerFriendlyFire = true;
		m_StartingVehiclesMask = 0;
		ApplyChillAllies();
		vrv::chillzone::StartMapCraft();
	}

	m_RecyInvulnerabilityTime = GetVarItemInt("network.session.ivar25");
	m_RecyInvulnerabilityTime *= 60 * m_GameTPS; // convert from minutes to ticks (10 ticks per second)

	// The BZN has a player in the world. We need to delete them, as
	// this code (either on this machine or remote machines) handles
	// creation of the proper vehicles in the right places for
	// everyone.
	PlayerEntryH=GetPlayerHandle();
	if(PlayerEntryH) 
		RemoveObject(PlayerEntryH);

	// Do all the one-time server side init of varbs. These varbs are
	// saved out and read in on clientside, if saved in the proper
	// place above. This needs to be done after toasting the initial
	// vehicle
	if((ImServer()) || (!IsNetworkOn()))
	{
		m_ElapsedGameTime = 0;
		if(!m_RemainingGameTime)
			m_RemainingGameTime = m_TotalGameTime * 60 * m_GameTPS; // convert minutes to 1/10 seconds
	}

	// And build the local player for the server
	int LocalTeamNum=GetLocalPlayerTeamNumber(); // Query this from game
	PlayerH=SetupPlayer(LocalTeamNum);
	SetAsUser(PlayerH, LocalTeamNum);
	AddPilotByHandle(PlayerH);
#endif // #ifndef EDITOR
}

// Called from Execute, m_GameTPS of a second has elapsed. Update everything.
void Strategy02::UpdateGameTime(void)
{
#ifndef EDITOR
	m_ElapsedGameTime++;

	// Are we in a time limited game?
	if(m_RemainingGameTime>0)
	{
		m_RemainingGameTime--;
		if(!(m_RemainingGameTime % m_GameTPS))
		{
			// Convert tenth-of-second ticks to hour/minutes/seconds format.
			int Seconds = m_RemainingGameTime / m_GameTPS;
			int Minutes = Seconds / 60;
			int Hours = Minutes / 60;
			// Lop seconds and minutes down to 0..59 once we've grabbed
			// non-remainder out.
			Seconds %= 60;
			Minutes %= 60;

			if(Hours)
				sprintf_s(TempMsgString, "Time Left %d:%02d:%02d\n", Hours, Minutes, Seconds);
			else
				sprintf_s(TempMsgString, "Time Left %d:%02d\n", Minutes, Seconds);
			SetTimerBox(TempMsgString);

			// Also print this out more visibly at important times....
			if(Hours == 0)
			{
				// Every 5 minutes down to 10 minutes, then every minute
				// thereafter.
				if((Seconds == 0) && ((Minutes <= 10) || (!(Minutes % 5))))
					AddToMessagesBox(TempMsgString);
				else
				{
					// Every 5 seconds when under a minute is remaining.
					if((Minutes == 0) && (!(Seconds % 5)))
						AddToMessagesBox(TempMsgString);
				}
			}
		}

		// Game over due to timeout?
		if(!m_RemainingGameTime)
		{
			NoteGameoverByTimelimit();
			DoGameover(10.0f);
		}

	}
	else { 
		// Infinite time game. Periodically update ingame clock.
		if(!(m_ElapsedGameTime % m_GameTPS))
		{

			// Convert tenth-of-second ticks to hour/minutes/seconds format.
			int Seconds = m_ElapsedGameTime / m_GameTPS;
			int Minutes = Seconds / 60;
			int Hours = Minutes / 60;
			// Lop seconds and minutes down to 0..59 once we've grabbed
			// non-remainder out.
			Seconds %= 60;
			Minutes %= 60;

			if(Hours)
				sprintf_s(TempMsgString, "Mission Time %d:%02d:%02d\n", Hours, Minutes, Seconds);
			else
				sprintf_s(TempMsgString, "Mission Time %d:%02d\n", Minutes, Seconds);
			SetTimerBox(TempMsgString);
		}
	}
#endif // #ifndef EDITOR
}

// Old code. -GBD
/*
// Tests if an allied team (A1, A2) has won over the other allied
// team (B1, B2) Sets gameover if true.
void Strategy02::TestAlliedGameover(int A1, int A2, int B1, int B2, bool *TeamIsFunctioning)
{
#ifndef EDITOR
	// No need to do anything more...
	if(m_GameOver)
		return;

	// Either A1 or A2 is still around, either B1 or B2 was
	// set up, and both enemies are gone = win
	if(((TeamIsFunctioning[A1]) || (TeamIsFunctioning[A2])) &&
		((m_TeamIsSetUp[B1]) || (m_TeamIsSetUp[B2])) && 
		((!TeamIsFunctioning[B1]) && (!TeamIsFunctioning[B2])))
	{
		// Give points
		AddScore(GetPlayerHandle(A1), ScoreForWinning);
		AddScore(GetPlayerHandle(A2), ScoreForWinning);
		// We can only report 1 winner, default to team A1 if they're
		// still around
		if(TeamIsFunctioning[A1])
			NoteGameoverByLastWithBase(GetPlayerHandle(A1));
		else
			NoteGameoverByLastWithBase(GetPlayerHandle(A2));

		DoGameover(endDelta);
		m_GameOver=true;
	}
#endif // #ifndef EDITOR
}
*/

// If Recycler invulnerability is on, then does the job of it.
void Strategy02::ExecuteRecyInvulnerability(void)
{
	// No need to do anything more...
	if((m_GameOver) || (m_RecyInvulnerabilityTime == 0))
		return;

	int i;
	Handle recyHandle = 0; // for this team, either vehicle or building
	for(i=0;i<MAX_TEAMS;i++)
	{
		if(m_TeamIsSetUp[i])
		{

			// Check if recycler vehicle still exists. Side effect to
			// note: IsAliveAndPilot zeroes the handle if pilot missing;
			// that'd be bad for us here if we want to manually remove
			// it. Thus, we have a sacrificial copy of it the game can
			// obliterate w/o hurting anything.
			Handle TempH = m_RecyclerHandles[i];
			if((!IsAlive(TempH)) || (TempH==0))
				recyHandle = GetObjectByTeamSlot(i, DLL_TEAM_SLOT_RECYCLER);
			else
				recyHandle = m_RecyclerHandles[i];

			if(recyHandle && DLLUtils::IsRecycler(recyHandle))
			{
				SetCurHealth(recyHandle, GetMaxHealth(recyHandle));
			}

		} // m_TeamIsSetUp[i]
	} // i loop over all teams

	// Print periodic message about recycler invulnerability time left
	if((m_RecyInvulnerabilityTime == 1) ||
		((m_RecyInvulnerabilityTime % (60 * m_GameTPS)) == 0) ||
		((m_RecyInvulnerabilityTime < (60 * m_GameTPS)) && ((m_RecyInvulnerabilityTime % (15 * m_GameTPS)) == 0)))
	{

		if(m_RecyInvulnerabilityTime == 1)
		{
			sprintf_s(TempMsgString, "Recyclers are now vulnerable. Happy hunting.");
		}
		else if(m_RecyInvulnerabilityTime > (60 * m_GameTPS))
		{
			sprintf_s(TempMsgString, "Recycler invulnerability expires in %d minutes", m_RecyInvulnerabilityTime / (60 * m_GameTPS));
		}
		else
		{
			sprintf_s(TempMsgString, "Recycler invulnerability expires in %d seconds", m_RecyInvulnerabilityTime / m_GameTPS);
		}

		AddToMessagesBox2(TempMsgString, RGB(255, 0, 255)); // bright purple (ARGB)
	}

	// Reduce timer
	--m_RecyInvulnerabilityTime;
}


// New Alliance TeamWinning Code. -GBD
void Strategy02::ExecuteCheckIfGameOver(void)
{
#ifndef EDITOR
	// No need to do anything more...
	if((m_GameOver) || (m_ElapsedGameTime < (m_GameTPS)))
		return;
	// Chillzone has no recyclers and no end.
	if(m_Chill)
		return;

	// Check for a gameover by no recycler & factory
	int i, NumFunctioningTeams=0;
	bool TeamIsFunctioning[MAX_TEAMS];

	memset(TeamIsFunctioning, 0, sizeof(TeamIsFunctioning));

	for(i=0;i<MAX_TEAMS;i++)
	{
		if(m_TeamIsSetUp[i])
		{
			bool Functioning=false; // Assume so for now.
			//AlliesFunctioning[m_AllyTeams[i]] = false; // Assume so for now. -GBD
			
			// Check if recycler vehicle still exists. Side effect to
			// note: IsAliveAndPilot zeroes the handle if pilot missing;
			// that'd be bad for us here if we want to manually remove
			// it. Thus, we have a sacrificial copy of it the game can
			// obliterate w/o hurting anything.
			Handle TempH = m_RecyclerHandles[i];

			// Added to allow recycler upgrading? -GBD
			if(!IsAround(TempH))
				TempH = GetObjectByTeamSlot(i, DLL_TEAM_SLOT_RECYCLER);

			// Use the side effect of IsAlive as well, hence the TempH == 0 -GBD
            if((!TempH) || (!IsAlive(TempH)))
				m_RecyclerHandles[i]=0; // Clear this out for later
			else
				Functioning=true;

			// Set this here. -GBD
			Handle RecyH = 0;

			// Check vehicle if it is around, else, check the buuilding -GBD
			//if(IsAround(TempH)) // This could let you drive it. :) -GBD
			if((IsAlive(TempH)) || (TempH!=0))
				RecyH = TempH;
			else
			{
				RecyH = GetObjectByTeamSlot(i, DLL_TEAM_SLOT_RECYCLER);
				//m_RecyclerHandles[i]=0; // Clear this out for later
			}

			if(!IsAround(RecyH)) // Uh oh, no Recycler? Look for Factory. -GBD
				RecyH = GetObjectByTeamSlot(i, DLL_TEAM_SLOT_FACTORY);

			if(RecyH)
				Functioning=true;
			//else
			//	AlliesFunctioning[m_AllyTeams[i]] = false; // If Allied team is dead, flag as so -GBD

			TeamIsFunctioning[i] = Functioning;


			// Moved Respawn check here to look for allies too. -GBD
			// Note deployed location first time it deploys, also every 25.6 seconds
			if((!m_NotedRecyclerLocation[i]) || (!(m_ElapsedGameTime & 0xFF)))
			{
				// Grab out allie's Recy for respawn placement if ours is dead.
				if(!RecyH) // Uh oh, your recy+factory are dead. Look for ones on allied teams.
				{
					for(int x=1;x<MAX_TEAMS;x++) // Loop through all teams. 
					{
						// If the team is set, and it's not the same team as the first loop, and they're allied, then we found one. 
						if((i != x) && (IsTeamAllied(i, x)))
						{
							RecyH = GetObjectByTeamSlot(x, DLL_TEAM_SLOT_RECYCLER);
							if(!RecyH) // Uh oh, no Recycler? Look for Factory.
								RecyH = GetObjectByTeamSlot(x, DLL_TEAM_SLOT_FACTORY);

							if(RecyH)
								break; // We found one, and they're alive. Abort X loop early. 
						}
					}
				}
				

				if(RecyH) // The above functions found something...-GBD
				{
					m_NotedRecyclerLocation[i] = true;
					Vector RecyPos;
					GetPosition(RecyH, RecyPos);
					m_TeamPos[3*i+0] = RecyPos.x;
					m_TeamPos[3*i+1] = RecyPos.y;
					m_TeamPos[3*i+2] = RecyPos.z;
					// Apply this to thugs also.
					if(IsTeamplayOn())
					{
						for(int jj=GetFirstAlliedTeam(i);jj<=GetLastAlliedTeam(i);jj++)
						{
							// In teamplay, store where offense players were created for respawns later
							m_TeamPos[3*jj+0]=RecyPos.x;
							m_TeamPos[3*jj+1]=RecyPos.y;
							m_TeamPos[3*jj+2]=RecyPos.z;
						} // Loop over allies not the commander
					}
				} // Note deployed location
			}

		} // Team is set up
	} // loop over functioning teams

	// Count the sides still in the game. In teamplay every functioning team
	// counts; the team group logic below names the winner. Without
	// teamplay, teams that share an ally value form one side and every
	// other team is a side of its own. (The 1.3.7.2 version counted inside
	// the team loop with the same loop variable, so only the first team was
	// ever checked.)
	int WinnerTeam = -1;
	{
		bool SideCounted[2*MAX_TEAMS+1];
		memset(SideCounted, 0, sizeof(SideCounted));
		for(i=0;i<MAX_TEAMS;i++)
		{
			if(!TeamIsFunctioning[i])
				continue;
			const int Side = SideOfTeam(i);
			if(!SideCounted[Side])
			{
				SideCounted[Side] = true;
				NumFunctioningTeams++;
				WinnerTeam = i;
			}
		}
	}

	// Keep track if we ever had several teams playing. Don't need
	// to check for gameover if so-- 
	if(NumFunctioningTeams>1)
	{
		m_HadMultipleFunctioningTeams=true;
		return; // Exit function early
	}

	// Easy Gameover case: nobody's got a functioning base. End everything now.
#ifndef SERVER
	if((NumFunctioningTeams==0) && (m_ElapsedGameTime > (5 * m_GameTPS)))
	{
		NoteGameoverByNoBases();
		DoGameover(endDelta);
		m_GameOver=true;
	}
	else
#endif
	{
		if((m_HadMultipleFunctioningTeams) && (NumFunctioningTeams==1))
		{
			// Ok, at one point we had >1 teams playing, now we've got
			// 1. They're the winner.

			// In teamplay, report the team as the winner
			if(IsTeamplayOn())
			{
				int WinningTeamgroup=-1;
				for(i=0;i<MAX_TEAMS;i++)
				{
					if(TeamIsFunctioning[i])
					{
						if(WinningTeamgroup == -1)
						{
							WinningTeamgroup = WhichTeamGroup(i);
							NoteGameoverByLastTeamWithBase(WinningTeamgroup);
							vrv::announcer::ObserveResult(WhichTeamGroup(GetLocalPlayerTeamNumber())==WinningTeamgroup);
						}
					}
				}

				// Also, give all players on winning team points...
				for(i=0;i<MAX_TEAMS;i++)
				{
					if(WhichTeamGroup(i) == WinningTeamgroup)
						AddScore(GetPlayerHandle(i), ScoreForWinning);
				}
				DoGameover(endDelta);
				m_GameOver=true;
			} // Teamplay is on
			else if(WinnerTeam >= 0) // Non-teamplay: the one side left wins
			{
                const int local=GetLocalPlayerTeamNumber();
                vrv::announcer::ObserveResult(local==WinnerTeam || IsTeamAllied(local,WinnerTeam) || (m_AllyTeams[local]>0 && m_AllyTeams[local]==m_AllyTeams[WinnerTeam]));
				if(m_AllyTeams[WinnerTeam] > 0)
				{
					sprintf_s(TempMsgString, "Team %d has won, killed all enemies.", m_AllyTeams[WinnerTeam]); // Tell who won. -GBD
					NoteGameoverWithCustomMessage(TempMsgString); // Custom message ftw. -GBD
					for(int j=1;j<MAX_TEAMS;j++) // Give score to the whole alliance. -GBD
						if(m_AllyTeams[j] == m_AllyTeams[WinnerTeam])
							AddScore(GetPlayerHandle(j), ScoreForWinning);
				}
				else
				{
					NoteGameoverByLastWithBase(GetPlayerHandle(WinnerTeam));
					AddScore(GetPlayerHandle(WinnerTeam), ScoreForWinning);
				}
				DoGameover(endDelta);
				m_GameOver=true;
			} // Non-teamplay.

		} // Winner
	}
#endif // #ifndef EDITOR
}

// Which side a team plays for when counting the sides left. Teamplay:
// its team group; FFA: its alliance, or the team alone; MPI computers are
// all one side.
int Strategy02::SideOfTeam(int Team) const
{
	if(m_MpiMode && (IsTeamplayOn() || !IsNetworkOn()) && (m_Cpu.FindCPU(Team) >= 0))
		return 2 * MAX_TEAMS;
	if(IsTeamplayOn())
	{
		const int Group = WhichTeamGroup(Team);
		return (Group >= 0) ? (MAX_TEAMS + Group) : Team;
	}
	return (m_AllyTeams[Team] > 0) ? (MAX_TEAMS + m_AllyTeams[Team]) : Team;
}

// MPI computer teams: race of computer #1 from ivar13 (#2..#10 from
// ivar96..104), AIP set from svar3, recycler from svar12, skills from
// ivar21/22, force (scrap cheat) from ivar24, first AIP switch from ivar26.
// Only map data and netvars go in, so every machine builds the same.
void Strategy02::SetupCpuTeams(void)
{
	m_CpuStarted = true;

	CpuDirector::Settings s;
	memset(&s, 0, sizeof(s));

	const char *pRecy = DLLUtils::GetCheckedNetworkSvar(12, NETLIST_Recyclers);
	s.RecyclerODF = (pRecy != NULL) ? pRecy : "";
	static char spRecyODF[64] = "";
	if(s.RecyclerODF[0] == '\0')
	{
		IFace_GetString("options.instant.string1", spRecyODF, sizeof(spRecyODF));
		if(spRecyODF[0] != '\0' && DoesODFExist(spRecyODF))
			s.RecyclerODF = spRecyODF;
		else if(DoesODFExist("ivrecycpu"))
			s.RecyclerODF = "ivrecycpu";
	}

	const char *pAIP = DLLUtils::GetCheckedNetworkSvar(3, NETLIST_AIPs);
	s.AIPBase = (pAIP != NULL) ? pAIP : "";
	static char spAIPBase[64] = "";
	if(s.AIPBase[0] == '\0')
	{
		IFace_GetString("options.instant.string0", spAIPBase, sizeof(spAIPBase));
		if(spAIPBase[0] != '\0')
			s.AIPBase = spAIPBase;
		else
			s.AIPBase = "vsr_";
	}

	s.NumWanted = CpuDirector::MAX_MPI_CPUS;
	for(int k = 0; k < s.NumWanted; ++k)
	{
		char varName[64];
		sprintf_s(varName, "network.session.ivar%d", (k == 0) ? 13 : (95 + k));
		int Race = GetVarItemInt(varName);
		if((Race < 'a') || (Race > 'z'))
			Race = 0;
		if(k == 0 && Race == 0 && !IsNetworkOn())
		{
			int hisRace = IFace_GetInteger("options.instant.hisrace");
			if(hisRace >= 'a' && hisRace <= 'z') Race = hisRace;
		}
		if(k == 0)
		{
			// Computer #1 always plays; ISDF when the shell set no usable race.
			char recy[64];
			RaceODF(recy, sizeof(recy), Race ? Race : 'i', s.RecyclerODF[0] ? s.RecyclerODF : "*vrecycpu", "*vrecy");
			if((Race == 0) || !DoesODFExist(recy))
				Race = 'i';
		}
		s.WantedRace[k] = Race;
		s.WantedGroup[k] = 2;
	}

	s.HumanRace = GetTeamRaceSafe(1);

	// The computers' recycler and starting units take the variant of the
	// human recycler (svar5 ivrecy_vsr: "_vsr"), so a VSR AIP set finds
	// the units it builds.
	char Variant[16];
	GetStartingVariant(GetInitialRecyclerODF(s.HumanRace ? s.HumanRace : 'i'), Variant, sizeof(Variant));
	s.Variant = Variant;

	s.MpiRules = true;
	s.Force = GetVarItemInt("network.session.ivar24");
	if(s.Force == 0 && !IsNetworkOn())
		s.Force = IFace_GetInteger("shell.instant.computerforce");
	// Native MPI labels ivar24 as the CPU scrap cheat. Zero means no
	// bonus, including the old force-independent MPI reinforcement income.
	if(s.Force==0) s.ScrapLevel=1+CpuTactics::SCRAP_NONE;
	s.TurretSkill = GetVarItemInt("network.session.ivar21");
	s.Skill = GetVarItemInt("network.session.ivar22");
	if(s.Skill <= 0 && !IsNetworkOn())
	{
		int diff = IFace_GetInteger("shell.instant.difficulty");
		s.Skill = (diff >= 0) ? diff : 1;
		s.TurretSkill = s.Skill;
	}
	s.HumanTurretSkill = -1; // AddObject() already uses ivar17/18 for the humans
	s.HumanSkill = -1;
	s.NumHumans = CountPlayers();
	s.FirstAIPSwitch = GetVarItemInt("network.session.ivar26");
	if(s.FirstAIPSwitch <= 0) s.FirstAIPSwitch = 180;
	s.HumanGroup = 1;
	// AI Commander (ivar124, as in AI_Unit's MPI shell; VSR does not use it).
	// Concurrent scrap is ivar56 (RuntimeData.h kMpiConcurrentScrapVar, T-821).
	s.AiCommander = (GetVarItemInt("network.session.ivar124") != 0);
	// T-739: Enhance AI weapons, the MPI NOW switch (RuntimeData.h
	// kMpiEnhanceWeaponsVar): a session integer, so every machine agrees.
	s.EnhanceAIWeapons = (GetVarItemInt("network.session.ivar57") != 0);
	// Hover aces: ivar105 = 1 switches the hostile computers' off,
	// ivar106..112 set them; ivar113 = 1 switches the human side's off,
	// ivar114 is its chance (0 = default); see HoverAces.h.
	HoverAces::FromNetVars(HoverAces::ENEMY, s.Hover);
	HoverAces::FromNetVars(HoverAces::ALLY, s.HoverAlly);

	// Reserve the whole human teamplay side, or the FFA lobby's player
	// slots (including explicit slot-to-team assignments and live players).
	bool human[MAX_TEAMS] = { false };
	if(IsTeamplayOn())
	{
		int first = GetFirstAlliedTeam(1), last = GetLastAlliedTeam(1);
		if((first < 1) || (last >= MAX_TEAMS) || (first > last))
		{
			first = 1;
			last = 5;
		}
		for(int t = first; t <= last; ++t)
			human[t] = true;
	}
	else
	{
		int limit = GetVarItemInt("network.session.ivar2");
		if((limit < 1) || (limit >= MAX_TEAMS))
			limit = (CountPlayers() > 0) ? CountPlayers() : 1;
		for(int slot = 1; (slot <= limit) && (slot < MAX_TEAMS); ++slot)
		{
			char var[64];
			sprintf_s(var, "network.session.ivar%d", 34 + slot);
			const int assigned = GetVarItemInt(var);
			human[((assigned > 0) && (assigned < MAX_TEAMS)) ? assigned : slot] = true;
		}
	}
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if(GetPlayerHandle(t) != 0)
			human[t] = true;
		if(!human[t])
			continue;
		s.HumanTeams[s.NumHumanTeams++] = t;
		const Handle recy = GetObjectByTeamSlot(t, DLL_TEAM_SLOT_RECYCLER);
		if(recy != 0)
			GetPosition(recy, s.HumanBases[s.NumHumanBases++]);
		else if(m_TeamIsSetUp[t])
			s.HumanBases[s.NumHumanBases++] = Vector(m_TeamPos[3*t], m_TeamPos[3*t+1], m_TeamPos[3*t+2]);
		else if(!IsTeamplayOn())
		{
			char path[32];
			sprintf_s(path, "Player_%d", t);
			if(PathExists(path))
				s.HumanBases[s.NumHumanBases++] = PathStart(path);
		}
	}
	s.SetAlliances = IsTeamplayOn();
	if((s.NumHumanBases == 0) && PathExists("Player_1"))
		s.HumanBases[s.NumHumanBases++] = PathStart("Player_1");
	m_Cpu.Setup(s);
	m_Cpu.ApplyInstantTeamColors();

	// Tell the players when the map had no room for every computer.
	{
		int Wanted = 0;
		for(int k = 0; k < s.NumWanted; ++k)
			if((k == 0) || (s.WantedRace[k] != 0))
				++Wanted;
		if(m_Cpu.NumCPUs() < Wanted)
		{
			sprintf_s(TempMsgString, "Not enough spawn points: %d of %d computer team(s) placed.", m_Cpu.NumCPUs(), Wanted);
			AddToMessagesBox(TempMsgString);
		}
	}

	// The game-over check counts the computer bases like any other team.
	for(int k = 0; k < m_Cpu.NumCPUs(); ++k)
	{
		const int Team = m_Cpu.Team(k);
		m_TeamIsSetUp[Team] = true;
		m_RecyclerHandles[Team] = m_Cpu.Recycler(k);
	}

	m_Cpu.Start();
}

void Strategy02::ExecuteMpi(void)
{
	// T-1012: this tick builds the computers' bases and starting forces over
	// the map (setup below); an editing session is the map as it is in the
	// file, so it must not run or the enemies come back at every load.
	if(EditingSession())
		return;
	if(!m_CpuStarted)
		SetupCpuTeams();

	if((m_ElapsedGameTime % (10 * m_GameTPS)) == 0)
	{
		m_Cpu.SetNumHumans(CountPlayers());

		// MPI is humans against the computers: a human on another team
		// group is out (as in the 1.3 MPI DLL). FFA has no team groups.
		const int HumanGroup = WhichTeamGroup(1);
		for(int t = 1; IsTeamplayOn() && (t < MAX_TEAMS); t++)
		{
			Handle h = GetPlayerHandle(t);
			if((h != 0) && (WhichTeamGroup(t) != HumanGroup))
			{
				Damage(h, (1<<28)+1);
				AddToMessagesBox("MPI is humans against the computer teams: no joining a computer team!");
			}
		}
	}

	m_Cpu.Execute(m_GameTPS);
	m_Cpu.UpdateDefeats();

	// MPI human scrap cheat, for the commander of the human side.
	const int HumanScrapPeriod = (m_HumanScrapCheat > 0) ? ((10 * m_GameTPS) - (m_HumanScrapCheat * 20)) : 0;
	if((HumanScrapPeriod > 0) && ((m_ElapsedGameTime % HumanScrapPeriod) == 0))
		AddScrap(1, 1);
}

void Strategy02::SetupCapture(void)
{
	m_CaptureSetUp = true;

	const char *trn = GetMapTRNFilename();
	bool random = false;
	int radius = 50;
	char targets[MAX_CAPTURE_POINTS][64];
	memset(targets, 0, sizeof(targets));
	if((trn != NULL) && OpenODF(trn))
	{
		GetODFBool(trn, "DLL", "CaptureIsRandom", &random, false);
		GetODFInt(trn, "DLL", "CaptureRadius", &radius, 50);
		for(int n = 0; n < MAX_CAPTURE_POINTS; ++n)
		{
			char key[32];
			sprintf_s(key, "CaptureTarget%d", n + 1);
			GetODFString(trn, "DLL", key, sizeof(targets[n]), targets[n], "");
		}
		CloseODF(trn);
	}
	m_CaptureRadius = (radius > 5) ? radius : 50;

	// Points: capturegoal1..16, in order, as many as the map has.
	int numGoals = 0;
	for(int n = 0; n < MAX_CAPTURE_POINTS; ++n)
	{
		char path[32];
		sprintf_s(path, "capturegoal%d", n + 1);
		if(!PathExists(path))
			break;
		++numGoals;
	}

	// CaptureIsRandom: the objects go to the points in a random order.
	int order[MAX_CAPTURE_POINTS];
	for(int n = 0; n < MAX_CAPTURE_POINTS; ++n)
		order[n] = n;
	if(random)
	{
		for(int n = numGoals - 1; n > 0; --n)
		{
			int m = (int)GetRandomFloat((float)(n + 1));
			if(m > n)
				m = n;
			const int t = order[n];
			order[n] = order[m];
			order[m] = t;
		}
	}

	m_NumCapturePoints = 0;
	for(int n = 0; n < numGoals; ++n)
	{
		const char *odf = targets[order[n]];
		if((odf[0] == '\0') || !DoesODFExist(odf))
			odf = "VSRcap5"; // the pillar: a point without a perk
		char path[32];
		sprintf_s(path, "capturegoal%d", n + 1);
		const Handle h = BuildObject(odf, 0, path);
		if(h == 0)
			continue;
		const int p = m_NumCapturePoints++;
		m_CapturePoint[p] = h;
		m_CaptureOwner[p] = -1;
		m_CaptureSide[p] = -1;
		m_CaptureProgress[p] = 0;
		SetObjectiveOn(h);
	}
	VrvLog("ST Capture: %d point(s), %d s to capture, radius %d m", m_NumCapturePoints, m_CaptureSeconds, m_CaptureRadius);
}

// Once a second: a side alone at a point it does not hold counts up; after
// m_CaptureSeconds the point (and its perk) is that side's. A contested
// point stands still, an empty one counts back down. The side holding all
// points wins.
void Strategy02::ExecuteCapture(void)
{
	if(!m_CaptureSetUp)
		SetupCapture();
	if(m_GameOver || (m_NumCapturePoints == 0) || ((m_ElapsedGameTime % m_GameTPS) != 0))
		return;

	for(int p = 0; p < m_NumCapturePoints; ++p)
	{
		const Handle point = m_CapturePoint[p];
		if(!IsAround(point))
			continue;

		int side = -1;
		int sideTeam = 0;
		bool contested = false;
		for(int t = 1; t < MAX_TEAMS; ++t)
		{
			if(CountUnitsNearObject(point, (Dist)m_CaptureRadius, t, NULL) <= 0)
				continue;
			const int s = SideOfTeam(t);
			if(side < 0)
			{
				side = s;
				sideTeam = t;
			}
			else if(s != side)
				contested = true;
		}

		if(side < 0)
		{
			if(m_CaptureProgress[p] > 0)
				--m_CaptureProgress[p];
			continue;
		}
		if(contested || (side == m_CaptureOwner[p]))
			continue;

		if(m_CaptureSide[p] != side)
		{
			m_CaptureSide[p] = side;
			m_CaptureProgress[p] = 0;
		}
		if(++m_CaptureProgress[p] < m_CaptureSeconds)
			continue;

		// Captured: the point joins the side's commander team.
		const int owner = IsTeamplayOn() ? GetCommanderTeam(sideTeam) : sideTeam;
		m_CaptureOwner[p] = side;
		m_CaptureSide[p] = -1;
		m_CaptureProgress[p] = 0;
		SetTeamNum(point, ((owner > 0) && (owner < MAX_TEAMS)) ? owner : sideTeam);

		// The point's unitName ("Healing Crystal"), else its ODF name.
		char name[64];
		char cfg[64];
		strcpy_s(name, "a point");
		if(GetObjInfo(point, Get_CFG, cfg))
		{
			char file[96];
			strcpy_s(name, cfg);
			sprintf_s(file, "%s.odf", cfg);
			if(OpenODF(file))
			{
				GetODFString(file, "GameObjectClass", "unitName", sizeof(name), name, cfg);
				CloseODF(file);
			}
		}
		sprintf_s(TempMsgString, "Team %d captured %s.", owner, name);
		AddToMessagesBox(TempMsgString);
	}

	// One side holding every point wins.
	const int first = m_CaptureOwner[0];
	if(first < 0)
		return;
	for(int p = 1; p < m_NumCapturePoints; ++p)
		if(m_CaptureOwner[p] != first)
			return;

	int winnerTeam = -1;
	for(int t = 1; t < MAX_TEAMS; ++t)
		if(SideOfTeam(t) == first)
		{
			if(winnerTeam < 0)
				winnerTeam = t;
			AddScore(GetPlayerHandle(t), ScoreForWinning);
		}
	sprintf_s(TempMsgString, "Team %d captured every point.", (winnerTeam > 0) ? winnerTeam : 0);
	NoteGameoverWithCustomMessage(TempMsgString);
    if(winnerTeam>0){const int local=GetLocalPlayerTeamNumber();vrv::announcer::ObserveResult(local==winnerTeam || IsTeamAllied(local,winnerTeam));}
	DoGameover(endDelta);
	m_GameOver = true;
}

void Strategy02::Execute(void)
{
	const int timingWorld=vrv::motion::trace.Enabled()?GetCurWorld():-1;
	const auto firstExecuteStart=m_DidInit?0:vrv::motion::Trace::Now();
	EnsureWorkshopRuntimeUi();
	if (!m_DidInit)
	{
		const auto initStarted=vrv::motion::Trace::Now();
		Init();
		VrvLog("Mission first execute timing (ms): runtime UI %llu, init %llu",
			static_cast<unsigned long long>((initStarted-firstExecuteStart)/1000),
			static_cast<unsigned long long>((vrv::motion::Trace::Now()-initStarted)/1000));
	}
#ifndef EDITOR
	// Chillzone after a load or a join: its alliances are not in the save.
	// Its units take no VRV job.
	KnowChill();
	ApplyChillAllies();
	m_Cpu.SetLeaveNewUnits(m_Chill);

	// If Recycler invulnerability is on, then does the job of it.
	{vrv::motion::Scope phase(vrv::motion::Phase::RecyInvulnerability,timingWorld,m_ElapsedGameTime);ExecuteRecyInvulnerability();}

	// Check for absence of recycler & factory, gameover if so. An editing
	// session (T-1009) has no recycler on purpose and never ends the game.
	if(!EditingSession())
		{vrv::motion::Scope phase(vrv::motion::Phase::Gameover,timingWorld,m_ElapsedGameTime);ExecuteCheckIfGameOver();}

	// Do this as well...
	UpdateGameTime();
	// The hitmarker (Hitmarker.h): the hits noted since the last turn are
	// measured on their victims' hulls now, and the marks' frames advance.
	vrv::hitmarker::Turn();
	// Service pods taken since the last turn owe their refresh (T-928).
	vrv::servicefx::Flush();
	for(int i=0;i<m_BoardingObserved;) {
		const BoardingObservation observation=m_BoardingObservation[i];
		if(m_ElapsedGameTime<observation.checkTurn) {++i;continue;}
		const bool around=IsAround(observation.craft);
		VrvLog("BoardingProbe result: pilot=%d personAround=%d craft=%d craftAround=%d craftHasPilot=%d craftTeam=%d",
			observation.pilot,IsAround(observation.pilot)?1:0,observation.craft,around?1:0,
			around&&HasPilot(observation.craft)?1:0,around?GetTeamNum(observation.craft):0);
		m_BoardingObservation[i]=m_BoardingObservation[--m_BoardingObserved];
	}
	// Development builds only (build.cmd test): the in-game scenarios.
	VrvTestScenario((int)m_ElapsedGameTime, m_GameTPS);

	if(m_MpiMode)
		ExecuteMpi();
	else
		m_Cpu.Execute(m_GameTPS); // ODF-driven unit features only

	// ivar119: note every player's ship; the protection a pilot has left
	// stops counting while its player is away.
	{
		vrv::motion::Scope phase(vrv::motion::Phase::PlayerRestore,timingWorld,m_ElapsedGameTime);
		int InvulnerableTicks[MAX_TEAMS];
		for(int t = 0; t < MAX_TEAMS; ++t)
		{
			InvulnerableTicks[t] = 0;
			if((m_InvulnerablePilot[t] != 0) && (m_InvulnerableUntil[t] > m_ElapsedGameTime))
				InvulnerableTicks[t] = m_InvulnerableUntil[t] - m_ElapsedGameTime;
		}
		m_Restore.Execute(m_GameTPS, InvulnerableTicks);
	}

	if(m_CaptureMode)
		ExecuteCapture();

// If FFA mode is on, run this. -GBD
	if(!IsTeamplayOn()) {
		vrv::motion::Scope phase(vrv::motion::Phase::ScavengerManagement,timingWorld,m_ElapsedGameTime);
		ScavengerManagementCode(); // Scavenger Management, yay.
	}

#endif // #ifndef EDITOR
}

bool Strategy02::AddPlayer(DPID id, int Team, bool IsNewPlayer)
{
	vrv::announcer::PlayerAdded(id, Team);
#ifndef EDITOR
	if (!m_DidInit)
	{
		Init();
	}

	if(IsNewPlayer)
	{
		// An editing session (T-1009) gives a craft to the local player only.
		// The other teams of a map save keep nothing, so the map on screen is
		// the one in the file: no enemy craft standing in for a base that was
		// never built.
		if(EditingSession() && Team != GetLocalPlayerTeamNumber())
			return 1;
		Handle PlayerH=SetupPlayer(Team);
		SetAsUser(PlayerH, Team);
		AddPilotByHandle(PlayerH);

		// ivar119: a rejoining player gets back the ship they left in, with
		// what was left of their respawn protection.
		int InvulnerableTicks = 0;
		const Handle Restored = m_Restore.Restore(Team, PlayerH, InvulnerableTicks);
		if((Restored != 0) && (InvulnerableTicks > 0) && (Team > 0) && (Team < MAX_TEAMS))
		{
			m_InvulnerablePilot[Team] = Restored;
			m_InvulnerableUntil[Team] = m_ElapsedGameTime + InvulnerableTicks;
		}
	}

#endif // #ifndef EDITOR
	return 1; // BOGUS: always assume successful
}

void Strategy02::DeletePlayer(DPID id)
{
	vrv::announcer::PlayerRemoved(id);
}

// Rebuilds pilot
EjectKillRetCodes Strategy02::RespawnPilot(Handle DeadObjectHandle, int Team)
{
#ifdef EDITOR
	return DLLHandled;
#else
	Vector spawnpointPosition;

	// Only use safest place if invalid team #
	if((Team<1) || (Team>=MAX_TEAMS))
	{
		spawnpointPosition = GetSafestSpawnpoint();
	}
	else
	{
		// Use last noted position for the team
		spawnpointPosition.x = m_TeamPos[3*Team+0];
		spawnpointPosition.y = m_TeamPos[3*Team+1];
		spawnpointPosition.z = m_TeamPos[3*Team+2];
		m_SpawnedAtTime[Team] = m_ElapsedGameTime; // Note when they spawned in.
	}

	Vector OldPos;
	// As this object was just killed, gotta use the slower search for its
	// position.
	GetPosition2(DeadObjectHandle, OldPos);

	// Find out how far we are away from starting location... use
	// default if couldn't get position of DeadObjectHandle
	float respawnHeight = RespawnPilotHeight;
	if((fabsf(OldPos.x) > 0.01f) && (fabsf(OldPos.z) > 0.01f))
	{
		// Position valid. Use it.
		const float dx = OldPos.x - spawnpointPosition.x;
		const float dz = OldPos.z - spawnpointPosition.z;
		// How far this person died from where we'll respawn them
		const float distanceAway = sqrtf((dx * dx) + (dz * dz));
		if(distanceAway < 100.f)
		{
			respawnHeight = 35.f; // 1.2 used 25.f here
		}
		else
		{
			// Min of 40, max varies by # of allies. More penalty for
			// dying far away from your team
			const int numAllies = DLLUtils::CountAlliedPlayers(Team);
			respawnHeight = 30.f + (sqrtf(distanceAway) * 1.25f);
			const float minRespawnHeight = 40.0f;
			const float maxRespawnHeight = 72.0f + (15.0f * numAllies);

			if(respawnHeight < minRespawnHeight)
				respawnHeight = minRespawnHeight;
			else if(respawnHeight > maxRespawnHeight)
				respawnHeight = maxRespawnHeight;
		}
   	}
	if(m_RespawnAtLowAltitude)
	{
		respawnHeight = 2.0f;
	}

	// Randomize starting position somewhat. This gives a range of +/-
	// RespawnDistanceAwayXZRange
	spawnpointPosition.x += (GetRandomFloat(1.f) - 0.5f) * (2.f * RespawnDistanceAwayXZRange);
	spawnpointPosition.z += (GetRandomFloat(1.f) - 0.5f) * (2.f * RespawnDistanceAwayXZRange);

	// Don't allow a spawn underground - just in case there's a cliff
	// near the starting spawnpointPosition position, we need to keep y above the
	// ground.
	{
		const float curFloor = TerrainFindFloor(spawnpointPosition.x, spawnpointPosition.z) + 2.5f;
		if(spawnpointPosition.y < curFloor)
		{
			spawnpointPosition.y = curFloor;
		}
	}
	spawnpointPosition.y += respawnHeight; // Bounce them in the air to prevent multi-kills
	spawnpointPosition.y += GetRandomFloat(1.f) * RespawnDistanceAwayYRange;

	Handle NewPerson = 0;
	if(m_Chill && (Team > 0))
	{
		// Chillzone: back in the player's own craft, on the ground.
		spawnpointPosition.y = TerrainFindFloor(spawnpointPosition.x, spawnpointPosition.z) + 2.5f;
		NewPerson = BuildObject(GetPlayerODF(Team), Team, spawnpointPosition);
		SetPilotClass(NewPerson, PilotODFForTeam(Team, false));
	}
	if(!NewPerson)
		NewPerson = BuildObject(PilotODFForTeam(Team, m_RespawnWithSniper != 0), Team, spawnpointPosition);
	SetAsUser(NewPerson, Team);
	AddPilotByHandle(NewPerson);
	SetRandomHeadingAngle(NewPerson);

	// ivar120: the respawned pilot cannot be hurt for a while, until they
	// get into a ship or fire.
	if((m_RespawnInvulnerableSecs > 0) && (Team > 0) && (Team < MAX_TEAMS))
	{
		m_InvulnerablePilot[Team] = NewPerson;
		m_InvulnerableUntil[Team] = m_ElapsedGameTime + (m_RespawnInvulnerableSecs * m_GameTPS);
	}

	// If on team 0 (dedicated server team), make this object gone from the world
	if(!Team)
	{
		MakeInert(NewPerson);
	}

	return DLLHandled; // Dead pilots get handled by DLL
#endif // #ifndef EDITOR
}

// Unpriced kinds can expose INT_MAX as the native prototype's scrap cost.
// Negating it produces the reported -2147483647 allied-kill score. Both SDK
// cost getters read the same field in the current engine, so use the existing
// inherited ODF cache as fallback, or no points when no valid cost exists.
static int ScoringScrapCost(Handle h)
{
	const int native = GetActualScrapCost(h);
	if(native >= 0 && native < INT_MAX) return native;
	char cfg[64] = "";
	GetObjInfo(h, Get_CFG, cfg);
	const CachedODFInfo *info = GetCachedODFInfo(cfg);
	const int fallback = info && info->exists ? info->scrapCost : 0;
	const int cost = fallback >= 0 && fallback < INT_MAX ? fallback : 0;
	VrvLog("Score cost: unit %d (%s), invalid SDK cost %d; ODF cost %d, using %d",
		h, cfg, native, fallback, cost);
	return cost;
}

// Helper function for ObjectKilled/Sniped
EjectKillRetCodes Strategy02::DeadObject(int DeadObjectHandle, int KillersHandle, bool isDeadPerson, bool isDeadAI)
{
#ifdef EDITOR
	return DLLHandled;
#else
	// Get team number of the dead object
	const int deadObjectTeam = GetTeamNum(DeadObjectHandle);

	// An object is a player if it's a local or remotely-controlled player
	// (i.e. not AI)
	const bool deadObjectIsPlayer = IsPlayer(DeadObjectHandle);
	const bool killerObjectIsPlayer = IsPlayer(KillersHandle);

	const TEAMRELATIONSHIP relationship = GetTeamRelationship(DeadObjectHandle, KillersHandle);

	const int deadObjectScrapCost = ScoringScrapCost(DeadObjectHandle);

	// If the dead unit is directly controlled by a player (i.e. not
	// one of their AI units)
	if(deadObjectIsPlayer)
	{
		// Score goes down by the scrap cost of unit that died
		AddScore(DeadObjectHandle, -deadObjectScrapCost);

		// Scoring: One death for players if they die as a pilot.
		if(isDeadPerson)
		{
			AddDeaths(DeadObjectHandle, 1);
		}
	}
	else
	{
		if(m_KillForAIKill)
			AddDeaths(DeadObjectHandle, 1);
		if(m_PointsForAIKill)
			AddScore(DeadObjectHandle, -deadObjectScrapCost);
	}

	// If the killer was a human (directly, not via their AI units), then
	// they get a kill and some score points.
	if(killerObjectIsPlayer)
	{
		if((relationship == TEAMRELATIONSHIP_SAMETEAM) || 
		   (relationship == TEAMRELATIONSHIP_ALLIEDTEAM))
		{
			// Being a jerk to same or allied team loses a kill
			AddKills(KillersHandle, -1);
			// And killer loses score
			AddScore(KillersHandle, -deadObjectScrapCost);
		}
		else
		{
			AddKills(KillersHandle, 1);
			// And, bump their score by the scrap cost of what they just killed
			AddScore(KillersHandle, deadObjectScrapCost);
		}
	}
	else
	{
		if((relationship == TEAMRELATIONSHIP_SAMETEAM) || 
		   (relationship == TEAMRELATIONSHIP_ALLIEDTEAM))
		{
			if(m_KillForAIKill)
				AddKills(KillersHandle, -1);
			if(m_PointsForAIKill)
				AddScore(KillersHandle, -deadObjectScrapCost);
		}
		else
		{
			if(m_KillForAIKill)
				AddKills(KillersHandle, 1);
			if(m_PointsForAIKill)
				AddScore(KillersHandle, deadObjectScrapCost);
		}
	}

	// Was this a spawn kill?
	// Spawnkill is a non-suicide, on a human by another human.  Added
	// check for !isDeadAI NM 11/25/06 - APC soldiers dying around the
	// same time as their human player would trip this up.
	const int spawnKillTime = MaxSpawnKillTime * m_GameTPS; // 15 seconds
	const bool isSpawnKill = (DeadObjectHandle != KillersHandle) && 
		(!isDeadAI) &&
		(deadObjectTeam > 0) && (deadObjectTeam < MAX_TEAMS) && 
		(m_SpawnedAtTime[deadObjectTeam] > 0) &&
		((m_ElapsedGameTime - m_SpawnedAtTime[deadObjectTeam]) < spawnKillTime);

	// If this was a spawnkill, register that on the killers score
	if(isSpawnKill)
	{
		sprintf_s(TempMsgString, "Spawn kill by %s on %s\n", 
				  GetPlayerName(KillersHandle), GetPlayerName(DeadObjectHandle));
		AddToMessagesBox(TempMsgString);
		AddScore(KillersHandle, -ScoreDecrementForSpawnKill);
	}

	// Check to see if we have a m_KillLimit winner
	if((m_KillLimit) && (GetKills(KillersHandle) >= m_KillLimit))
	{
		NoteGameoverByKillLimit(KillersHandle);
        const int local=GetLocalPlayerTeamNumber(),winner=GetTeamNum(KillersHandle);
        vrv::announcer::ObserveResult(local==winner || IsTeamAllied(local,winner));
		DoGameover(10.0f);
	}

	if(deadObjectTeam == 0)
		return DoEjectPilot; // Someone on neutral team always gets default behavior

	if(isDeadAI)
	{
		// Snipe?
		if(isDeadPerson)
			return DLLHandled;
		else // Nope. Eject.
			return DoEjectPilot;
	}
	else  // Not DeadAI, i.e. a human!
	{
		// If this was a dead pilot, we need to build another pilot back
		// at base. Otherwise, we just eject a pilot from the
		// craft. [This is strat, nobody gets a craft for free when they
		// lose one.]
		if(isDeadPerson)
			return RespawnPilot(DeadObjectHandle, deadObjectTeam);
		else 
			return DoEjectPilot;
	}
#endif // #ifndef EDITOR
}

EjectKillRetCodes Strategy02::PlayerEjected(Handle DeadObjectHandle)
{
#ifdef EDITOR
	return DLLHandled;
#else
	int deadObjectTeam=GetTeamNum(DeadObjectHandle);
	if(deadObjectTeam==0)
		return DLLHandled; // Invalid team. Do nothing

	// Tweaked scoring - if a player bails out, no deaths/kills are
	// registered.  But, their score should go down by the scrap cost
	// of the vehicle they just left. Bailing out of a camera pod (a comm
	// vehicle) costs nothing (VSR).
	char ObjClass[64] = "";
	GetObjInfo(DeadObjectHandle, Get_GOClass, ObjClass);
	if(IsPlayer(DeadObjectHandle) && (_strnicmp(ObjClass, "CLASS_COMMVEHICLE", 17) != 0))
	{
		AddScore(DeadObjectHandle, -ScoringScrapCost(DeadObjectHandle));
	}

	return DoEjectPilot; // Tell main code to allow the ejection
#endif // #ifndef EDITOR
}

EjectKillRetCodes Strategy02::ObjectKilled(int DeadObjectHandle, int KillersHandle)
{
	vrv::announcer::ObserveKill(DeadObjectHandle, KillersHandle);
#ifdef EDITOR
	return DLLHandled;
#else
	// The hitmarker's kill (Hitmarker.h): the engine's own killer, the local
	// player's craft only; a kill outranks the loss measured for it.
	vrv::hitmarker::ObserveKill(DeadObjectHandle, KillersHandle);

	// The ground scrap bonus (ScrapRestore.h, T-916, SRC-798): the engine calls
	// this for a picked-up scrap too, the taker named as its killer.
	vrv::scrap::ObservePickup(GetCurWorld(), DeadObjectHandle, KillersHandle);

	const bool isDeadAI = !IsPlayer(DeadObjectHandle);
	const bool isDeadPerson = IsPerson(DeadObjectHandle);

	// Sanity check for multiworld
	if(GetCurWorld() != 0)
		return DoEjectPilot;

	const int deadObjectTeam = GetTeamNum(DeadObjectHandle);
	if(deadObjectTeam == 0)
		return DoEjectPilot; // Someone on neutral team always gets default behavior

	// If a person died, respawn them, etc
	return DeadObject(DeadObjectHandle, KillersHandle, isDeadPerson, isDeadAI);
#endif // #ifndef EDITOR
}


EjectKillRetCodes Strategy02::ObjectSniped(int DeadObjectHandle, int KillersHandle)
{
	vrv::hitmarker::ObserveKill(DeadObjectHandle, KillersHandle);
	vrv::announcer::ObserveKill(DeadObjectHandle, KillersHandle, true);
#ifdef EDITOR
	return DLLHandled;
#else
	bool isDeadAI=!IsPlayer(DeadObjectHandle);

	if(GetCurWorld() != 0)
	{
		return DLLHandled;
	}

	// Dead person means we must always respawn a new person
	return DeadObject(DeadObjectHandle, KillersHandle, true, isDeadAI);
#endif // #ifndef EDITOR
}

bool Strategy02::Load(bool missionSave)
{
	return LoadData(missionSave, nullptr);
}

bool Strategy02::LoadWithStartKitCount(int Count)
{
	return LoadData(false, &Count);
}

bool Strategy02::LoadData(bool missionSave, const int *PrefetchedCount)
{
    // Both Load and the native router's prefetched legacy-save route enter here.
    if(GetCurWorld()==0) vrv::hitmarker::Begin();
    if(GetCurWorld()==0) vrv::damagedirection::Begin();
    vrv::announcer::Begin();
    vrv::killfeed::Begin();
    vrv::fonttool::Begin();
	EnableHighTPS(m_GameTPS);
	SetAutoGroupUnits(false);

	// Make sure we always call this
	StartKit::Load(missionSave, PrefetchedCount);

	// We're a 1.3 DLL.
	WantBotKillMessages();

	// Do this for everyone as well. An editing session shows no objective (T-1009).
	if(!EditingSession())
	{
		ClearObjectives();
		AddObjective("mpobjective_st.otf", WHITE, -1.0f); // negative time means don't change display to show it
	}

	if (missionSave)
	{
		int i;

		// init bools
		if((b_array) && (b_count))
			for (i = 0; i < b_count; i++)
				b_array[i] = false;

		// init floats
		if((f_array) && (f_count))
			for (i = 0; i < f_count; i++)
				f_array[i] = 0.0f;

		// init handles
		if((h_array) && (h_count))
			for (i = 0; i < h_count; i++)
				h_array[i] = 0;

		// init ints
		if((i_array) && (i_count))
			for (i = 0; i < i_count; i++)
				i_array[i] = 0;

		m_Cpu.Load(missionSave);
		return true;
	}

	// Load for FFA Thug helpers. -GBD
	int size;
	Read(&size, 1);
	ThugScavengerList.resize(size);
	if(size)
		Read(&ThugScavengerList.front(), sizeof(ThugScavengerClass)*size);

	Read(&size, 1);
	ThugPilotList.resize(size);
	if(size)
		Read(&ThugPilotList.front(), sizeof(ThugPilotClass)*size);

	bool ret = true;

	// bools
	if (b_array != NULL)
		Read(b_array, b_count);

	// floats
	if (f_array != NULL)
		Read(f_array, f_count);

	// Handles
	if (h_array != NULL)
		Read(h_array, h_count);

	// ints
	if (i_array != NULL)
		Read(i_array, i_count);

	ret = m_Cpu.Load(missionSave) && ret;
	ret = m_Restore.Load(missionSave) && ret;
	ret = m_Cpu.LoadTail(missionSave) && ret;
	return ret;
}

bool Strategy02::PostLoad(bool missionSave)
{
	if (missionSave)
		return true;

	// PostLoad for FFA Thug helpers. -GBD
	for (std::vector<ThugScavengerClass>::iterator iter = ThugScavengerList.begin(); iter != ThugScavengerList.end(); ++iter)
	{
		ThugScavengerClass &sao = *iter;
		ConvertHandles(&sao.ThugScavengerObject, 1);
	}
	for (std::vector<ThugPilotClass>::iterator iter = ThugPilotList.begin(); iter != ThugPilotList.end(); ++iter)
	{
		ThugPilotClass &sao = *iter;
		ConvertHandles(&sao.ThugPilotObject, 1);
	}

	bool ret = true;

	ConvertHandles(h_array, h_count);

	ret = m_Cpu.PostLoad(missionSave) && ret;
	ret = m_Restore.PostLoad(missionSave) && ret;
	ret = m_Cpu.PostLoadTail(missionSave) && ret;
	if(ret && m_MpiMode) m_Cpu.ApplyInstantTeamColors();
	// Older MPI saves recorded the old local-only automation switch as off.
	m_Cpu.SetReactiveGoto(true);
	return ret;
}

bool Strategy02::Save(bool missionSave)
{
	// Make sure we always call this
	StartKit::Save(missionSave);

	if (missionSave)
		return true;

	// Save for FFA Thug helpers. -GBD
	int size = int(ThugScavengerList.size());
	Write(&size, 1);
	if(size)
		Write(&ThugScavengerList.front(), sizeof(ThugScavengerClass)*size);

	size = int(ThugPilotList.size());
	Write(&size, 1);
	if(size)
		Write(&ThugPilotList.front(), sizeof(ThugPilotClass)*size);

	bool ret = true;

	// bools
	if (b_array != NULL)
		Write(b_array, b_count);

	// floats
	if (f_array != NULL)
		Write(f_array, f_count);

	// Handles
	if (h_array != NULL)
		Write(h_array, h_count);

	// ints
	if (i_array != NULL)
		Write(i_array, i_count);

	ret = m_Cpu.Save(missionSave) && ret;
	ret = m_Restore.Save(missionSave) && ret;
	ret = m_Cpu.SaveTail(missionSave) && ret;
	return ret;
}


void Strategy02::PreDamage(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg)
{
	// The hitmarker's evidence (Hitmarker.h): the hull as the engine is about
	// to apply the damage; the next turn measures what it lost. World 0 only,
	// as the kills are (ObjectKilled's own sanity check).
	if(curWorld == 0)
		vrv::hitmarker::ObserveDamage(dmg.owner, h, GetCurHealth(h), GetMaxHealth(h), dmg.value,dmg.source);
#ifdef VRV_TEST_HOOKS
	if(curWorld == 0) VrvTestNoteDamage(h, dmg.owner, dmg.value);
#endif

	const int victimTeam = GetTeamNum(h);

	// A freshly respawned pilot (ivar120).
	if((victimTeam > 0) && (victimTeam < MAX_TEAMS) && (m_InvulnerablePilot[victimTeam] == h))
	{
		if(m_ElapsedGameTime < m_InvulnerableUntil[victimTeam])
		{
			dmg.value = 0.0f;
			return;
		}
		m_InvulnerablePilot[victimTeam] = 0;
	}

	// A new empty ship (ivar120), until someone gets in.
	for(int i = 0; i < MAX_EMPTY_SHIPS; ++i)
	{
		if(m_EmptyShip[i] != h)
			continue;
		if((m_ElapsedGameTime < m_EmptyShipUntil[i]) && !HasPilot(h) && !IsPlayer(h))
		{
			dmg.value = 0.0f;
			return;
		}
		m_EmptyShip[i] = 0;
		break;
	}

	// Player friendly fire off (ivar50 = 0, with friendly fire on for the
	// rest): human players do not hurt their own side.
	if(m_bIsFriendlyFireOn && !m_PlayerFriendlyFire && (dmg.owner != 0) && (dmg.owner != h) && IsPlayer(dmg.owner))
	{
		const int ownerTeam = GetTeamNum(dmg.owner);
		if((ownerTeam == victimTeam) || IsTeamAllied(ownerTeam, victimTeam))
			dmg.value = 0.0f;
	}

	// Shields (UnitOrders::ShieldDamage): what still lands, before the hull.
	if(m_MpiMode && IsNetworkOn())
		dmg.value=vrv::difficulty::Apply(vrv::orders::mpiDifficulty,h,dmg.owner,dmg.value,
			[](int team){return GetPlayerHandle(team);},[](int unit){return IsPlayer(unit);},
			[](int a,int b){return static_cast<int>(GetTeamRelationship(a,b));});
	vrv::damagedirection::ObserveDamage(curWorld,h,dmg.owner,dmg.source,dmg.value);
	const float beforeShield=dmg.value;
	dmg.value = m_Cpu.ShieldDamage(curWorld, h, dmg.value, dmg.damageType == DAMAGE_TYPE_SCRIPT);
	if(curWorld==0)vrv::hitmarker::ObserveShieldDamage(dmg.owner,h,beforeShield-dmg.value,dmg.source);
	// T-972: only hull damage counts as an attack on an extractor. A repair
	// (negative), a zero/harmless hit and a shot stopped by the shield do not.
	if(curWorld==0 && dmg.value > 0.0f)
		m_Cpu.ObserveExtractorDamage(h, m_GameTPS);
}

void Strategy02::PreOrdnanceHit(Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)
{
	vrv::hitmarker::ObserveOrdnance(shooterHandle,victimHandle,pOrdnanceODF);
	m_Cpu.PreOrdnanceHit(shooterHandle, victimHandle, ordnanceTeam, pOrdnanceODF);
}

void Strategy02::PostBulletInit(Handle shooterHandle, const Matrix &ordnanceMat, const Vector &ordnanceVel, int ordnanceTeam, float ordnanceLifespan, const char* pOrdnanceODF)
{
#ifdef VRV_TEST_HOOKS
	VrvTestNoteBullet(shooterHandle, ordnanceMat, ordnanceVel, pOrdnanceODF);
#endif
	const int team = GetTeamNum(shooterHandle);
	if((team > 0) && (team < MAX_TEAMS) && (m_InvulnerablePilot[team] == shooterHandle))
		m_InvulnerablePilot[team] = 0;
}

// Notification to the DLL: a sniper shell has hit a piloted
// craft.The exe passes the current world, shooters handle, victim
// handle, and the ODF string of the ordnance involved in the
// snipe. Returns a code detailing what to do.
//
// !! Note : If DLLs want to do any actions to the world based on this
// PreSnipe callback, they should (1) Ensure curWorld == 0 (lockstep)
// -- do NOTHING if curWorld is != 0, and (2) probably queue up an
// action to do in the next Execute() call.
PreSnipeReturnCodes Strategy02::PreSnipe(const int curWorld, Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)
{
	// If Friendly Fire is off, then see if we should disallow the snipe
	if(!m_bIsFriendlyFireOn)
	{
		const TEAMRELATIONSHIP relationship = GetTeamRelationship(shooterHandle, victimHandle);
		if(//(relationship == TEAMRELATIONSHIP_SAMETEAM) || 
		   (relationship == TEAMRELATIONSHIP_ALLIEDTEAM))
		{
			// Allow snipes of items on team 0/perceived team 0, as long
			// as they're not a local/remote player
			if(IsPlayer(victimHandle) || (GetTeamNum(victimHandle) != 0))
			{
				return PRESNIPE_ONLYBULLETHIT;
			}
		}
		// Friendly fire is off, and we're about to kill the pilot of the hit object.
		// Set its team to 0. The write belongs to the authoritative world; the
		// callback answer stays the same on every peer.
		if(curWorld == 0)
			SetPerceivedTeam(victimHandle, 0);
	}

	// If we got here, allow the pilot to be killed
	return PRESNIPE_KILLPILOT;
}


// Notification to the DLL: called when a pilot tries to enter an
// empty craft, and all other checks (i.e. craft is empty, masks
// match, etc) have passed. DLLs can prevent that pilot from entering
// the craft if desired.
//
// !! Note : If DLLs want to do any actions to the world based on this
// PreSnipe callback, they should (1) Ensure curWorld == 0 (lockstep)
// -- do NOTHING if curWorld is != 0, and (2) probably queue up an
// action to do in the next Execute() call.
PreGetInReturnCodes Strategy02::PreGetIn(const int curWorld, Handle pilotHandle, Handle emptyCraftHandle)
{
	// Is this an AI pilot getting into an allied craft? If so, change
	// the pilot's team to be the same as the craft, so that the craft
	// remains with its owning team. If a local or remotely-controlled
	// player tries to get in, behave as before.
	const TEAMRELATIONSHIP relationship = GetTeamRelationship(pilotHandle, emptyCraftHandle);
	if((relationship == TEAMRELATIONSHIP_ALLIEDTEAM) &&
	   (!IsPlayer(pilotHandle)) && (!m_AlliedPilotTakesShip) && (curWorld == 0))
	{
		SetTeamNum(pilotHandle, GetTeamNum(emptyCraftHandle));
	}
	// The game regroups the craft on entry; VRV puts it back next look (T-785).
	if(curWorld == 0)
		m_Cpu.NoteBoarding(pilotHandle, emptyCraftHandle);
	if(curWorld==0 && IsNetworkOn() && DoesFileExist("vrv_boarding_trace.enable.txt")) {
		VrvLog("BoardingProbe attempt: pilot=%d team=%d player=%d craft=%d team=%d relationship=%d",
			pilotHandle,GetTeamNum(pilotHandle),IsPlayer(pilotHandle)?1:0,emptyCraftHandle,
			GetTeamNum(emptyCraftHandle),(int)relationship);
		if(m_BoardingObserved<8)
			m_BoardingObservation[m_BoardingObserved++]={pilotHandle,emptyCraftHandle,m_ElapsedGameTime+1};
	}

	// Always allow the entry
	return PREGETIN_ALLOW;
}


// Chillzone ([VRV] chill, ChillzoneHost.h, T-493), read from the map's own
// .inf on every machine, after a load or a join too.
void Strategy02::KnowChill(void)
{
	if(m_ChillKnown)
		return;
	m_ChillKnown = true;
	std::string inf;
	m_Chill = vrv::chillzone::LoadedMap(&inf);
	if(!m_Chill)
		return;
	m_ChillX = vrv::chillzone::Number(inf, "spawnx", 0.0f);
	m_ChillZ = vrv::chillzone::Number(inf, "spawnz", 0.0f);
	m_ChillHostile = vrv::chillzone::Hostile(inf);
	VrvLog("Chillzone: a friendly free-for-all about (%.0f, %.0f), %d opponent team(s) of the map", m_ChillX, m_ChillZ,
		static_cast<int>(m_ChillHostile.size()));
}

void Strategy02::ApplyChillAllies(void)
{
	if(!m_Chill || m_ChillAllied)
		return;
	m_ChillAllied = true;
	int teams = 0;
	for(int a = 1; a < MAX_TEAMS; ++a)
	{
		if(m_ChillHostile.count(a))
			continue;
		++teams;
		for(int b = 1; b < MAX_TEAMS; ++b)
			if((a != b) && !m_ChillHostile.count(b))
				Ally(a, b);
	}
	VrvLog("Chillzone: %d teams allied, friendly fire on", teams);
}

void Strategy02::PostPickupPowerup(const int curWorld, Handle me, Handle powerupHandle)
{
	if(m_Chill && (curWorld == 0))
		vrv::chillzone::RemapWeapons(me);
}

PrePickupPowerupReturnCodes Strategy02::PrePickupPowerup(const int curWorld, Handle me, Handle powerupHandle)
{
	// T-928: the pod is still alive here; one pod stocks one pocket charge.
	vrv::servicefx::PrePickedUp(curWorld, me, powerupHandle);
	return PREPICKUPPOWERUP_ALLOW;
}

DLLBase *BuildMission(void)
{
	PrepareWorkshopRuntimeData();
#ifdef VRV_DIRECT_SOURCE_MAPS
	// The Workshop catalogue can reference subscribed strategy maps directly.
	// Their original BZN still names Strategy02.dll; no rewritten BZN is needed.
	if(DoesFileExist("vrv_runtime.list"))
	{
		// The current IA map description supplies this flag only for a new
		// local mission. Saved games select their class from their own stream.
		const bool instant=!IsNetworkOn() && IFace_GetInteger("options.instant.bool1")!=0;
		VrvLog("Mission route: native router (new IA %d)",instant);
		return new vrv::NativeMissionRouter<instantMission,Strategy02>(instant);
	}
#endif
	return new Strategy02;
}

// Thug Scavenger Management code. -GBD
// This code micro manages FFA Alliance Thug's Scavengers, and pilots, to ensure they get treated properly.
// Scavenger. Handles swapping Team from Thug to Commander when it deploys into a pool.
void Strategy02::ScavengerManagementCode(void)
{
	ThugScavengerList.erase(std::remove_if(ThugScavengerList.begin(), ThugScavengerList.end(), ShouldRemoveThugScavengerObject), ThugScavengerList.end());

	for (std::vector<ThugScavengerClass>::iterator iter = ThugScavengerList.begin(); iter != ThugScavengerList.end(); ++iter)
	{
		int Team = GetTeamNum(iter->ThugScavengerObject);
		//iter->ScavCurrScrap = GetScavengerCurScrap(iter->ThugScavengerObject);
		// First off, is this a commander's team?
		if ((!m_ThugFlag[Team]) && (iter->ScavengerTeam != Team))
		{
			iter->ScavengerTeam = Team;

			//	sprintf_s(TempMsgString, "Set Scavenger on Team: %d Index: %d as Commadner Team", Team, iter-ThugScavengerList.begin());
			//	PrintConsoleMessage(TempMsgString);
		}
		else // Thug team, handle scrap swapping.
		{
			int ScavScrap = GetScavengerCurScrap(iter->ThugScavengerObject);

			if (ScavScrap > 0)
			{
				int CurrScrap = GetScrap(iter->ScavengerTeam);
				int MaxScrap = GetMaxScrap(iter->ScavengerTeam);

				//	if(Logging)
				//		FormatConsoleMessage("Scrap Info for Scavenger on Team: %d Index: %d: ScavScrap: %d CurrScrap: %d MaxScrap: %d", Team, iter-ThugScavengerList.begin(), ScavScrap, CurrScrap, MaxScrap); 

				if ((CurrScrap + ScavScrap) > MaxScrap)
				{
					int TempCurrScrap = (MaxScrap - CurrScrap);
					int TempScavScrap = (ScavScrap - TempCurrScrap);

					AddScrap(iter->ScavengerTeam, TempCurrScrap);
					SetScavengerCurScrap(iter->ThugScavengerObject, TempScavScrap);

					//	sprintf_s(TempMsgString, "Scav Moving Scrap %d from Team: %d to Team: %d, Scrap: %d, %d", TempCurrScrap, Team, iter->ScavengerTeam, GetScrap(Team), GetScrap(iter->ScavengerTeam));
					//	PrintConsoleMessage(TempMsgString);
				}
				else
				{
					AddScrap(iter->ScavengerTeam, ScavScrap);
					SetScavengerCurScrap(iter->ThugScavengerObject, 0);
					//iter->ScavCurrScrap = 0; // Clear this too.

					//	sprintf_s(TempMsgString, "Scav Moving Scrap %d from Team: %d to Team: %d, Scrap: %d, %d", ScavScrap, Team, iter->ScavengerTeam, GetScrap(Team), GetScrap(iter->ScavengerTeam));
					//	PrintConsoleMessage(TempMsgString);
				}
			}

			if ((Team != iter->ScavengerTeam) && (IsDeployed(iter->ThugScavengerObject)))
				SetTeamNum(iter->ThugScavengerObject, iter->ScavengerTeam);
		}
	}

	ThugPilotList.erase(std::remove_if(ThugPilotList.begin(), ThugPilotList.end(), ShouldRemoveThugPilotObject), ThugPilotList.end());

	// Loop over Thug Pilots.
	for (std::vector<ThugPilotClass>::iterator iter = ThugPilotList.begin(); iter != ThugPilotList.end(); ++iter)
	{
		int Team = GetTeamNum(iter->ThugPilotObject);

		if ((m_ThugFlag[Team]) && (iter->SwitchTickTimer <= 0))
		{
			int CommanderTeam = 1;
			for (int x = 1; x<MAX_TEAMS; x++)
			{
				if ((m_AllyTeams[Team] == m_AllyTeams[x]) && (!m_ThugFlag[x]))
					CommanderTeam = x;
			}

			if (Team != CommanderTeam)
				SetTeamNum(iter->ThugPilotObject, CommanderTeam);
		}
		--iter->SwitchTickTimer;
	}
}
