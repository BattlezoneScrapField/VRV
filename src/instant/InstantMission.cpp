#include <string.h>
#include <stdio.h>
#include <math.h>

#include "../shared/Taunts.h"
#include "../shared/WorkshopBootstrap.h"
#include "../shared/DoubleStats.h"
#include "InstantMission.h"

void instantMission::ProcessCommand(unsigned long CRC)
{
	if(!m_Cpu.EscapeCommand(CRC)) DLLBase::ProcessCommand(CRC);
}
#include "../shared/MapUtils.h"
#include "../shared/TRNAllies.h"
#include "../shared/VrvLog.h"
#include "../shared/VrvTestHooks.h"
#include "../shared/MapCreatorHost.h"
#include "../shared/ChillzoneHost.h"
#include "../shared/ServiceRefresh.h"
#include "../shared/PreparationShell.h"
#include "../shared/EditorWheel.h"
#include "../shared/HitmarkerHost.h"
#include "../shared/ScrapRestoreHost.h"
#include "../shared/DamageDirectionHost.h"
#include "../shared/AnnouncerHost.h"
#include "../shared/FontToolHost.h"
#include "../shared/KillfeedHost.h"
#include "../shared/HudCursor.h"
#include "../shared/SatelliteRtsHost.h"

/*
InstantMission

Just add water!!
*/

const int kRACE_ISDF = 105; // ascii for 'i'
const int kRACE_SCION = 102; // ascii for 'f'


// A computer commander goes for a player.
static void CommanderTaunt(const char *TeamName)
{
	DoTauntAs(TAUNTS_Attack, TeamName);
}

// Constructor
instantMission::instantMission(void)
{
	WantPreDamage = true; // shields (UnitOrders::ShieldDamage)
#ifdef VRV_TEST_HOOKS
	WantPostBulletInit = true;
#endif
	EnableHighTPS(m_GameTPS);
	AllowRandomTracks(true); // If the user wants random music, we're fine with that.
	b_count = &b_last - &b_first - 1;
	b_array = &b_first + 1;

	f_count = &f_last - &f_first - 1;
	f_array = &f_first + 1;

	h_count = &h_last - &h_first - 1;
	h_array = &h_first + 1;

	i_count = &i_last - &i_first - 1;
	i_array = &i_first + 1;

	m_CustomAIPStr = (char*)(&m_CustomAIPInts[0]);
	m_CustomAIPStrLen = sizeof(m_CustomAIPInts);
	// A loaded game skips Setup(): its Esc menu has VRV Orders as well.
	m_Cpu.SetMenuOrders(true);
	TRNAllies::SetupTRNAllies(GetMapTRNFilename());
	m_Cpu.SetTauntHandler(CommanderTaunt);
	WantPostPickupPowerup = true; // Chillzone's weapons (ChillzoneHost.h)
}


// The ODF a starting unit is built as: ODF1 (preferred, if found) or
// ODF2, with the race letter. Both sides take the variant of the human
// recycler (ivscout -> ivscout_vsr, VSR's hover physics) when that ODF
// exists, as VSR's Instant Action spawns VSR variants instead of stock.
void instantMission::StartingODF(char *Out, size_t OutSize, int aTeam, int aRace, const char *ODF1, const char *ODF2) const
{
	const char *variant = m_Variant;
	if(RaceVariantODF(Out, OutSize, aRace, ODF1, variant))
		return;
	if(!RaceVariantODF(Out, OutSize, aRace, ODF2, variant))
		RaceODF(Out, OutSize, aRace, ODF1, ODF2);
}

// Builds a starting vehicle on the specified team with either ODF1
// (preferred, if found) or ODF2 as its name, modified by the
// race. Sets group, if specified. Returns the handle
Handle instantMission::BuildStartingVehicle(int aTeam, int aRace, const char *ODF1, const char *ODF2, const char *Where, int aGrp)
{
	if(!PathExists(Where))
		return 0;

	char TempODF[64];
	StartingODF(TempODF, sizeof(TempODF), aTeam, aRace, ODF1, ODF2);

	Handle h = BuildObject(TempODF, aTeam, Where);
	if((h != 0) && (aGrp >= 0))
		SetGroup(h, aGrp);
	return h;
}

Handle instantMission::BuildStartingVehicleNear(int aTeam, int aRace, const char *ODF1, const char *ODF2, const char *Where,
	const Vector &Near, float MinRadius, float MaxRadius, int aGrp)
{
	if((Where != NULL) && PathExists(Where))
		return BuildStartingVehicle(aTeam, aRace, ODF1, ODF2, Where, aGrp);

	char TempODF[64];
	StartingODF(TempODF, sizeof(TempODF), aTeam, aRace, ODF1, ODF2);

	Handle h = BuildObject(TempODF, aTeam, GroundNearForODF(TempODF, Near, MinRadius, MaxRadius));
	if((h != 0) && (aGrp >= 0))
		SetGroup(h, aGrp);
	return h;
}


void instantMission::NotePlanChange(bool Changed)
{
	if(!Changed)
		return;
	if(m_SetFirstAIP)
		Taunt(TAUNTS_Random);
	m_SetFirstAIP=true;
}

void instantMission::Taunt(int Type)
{
	DoTauntAs((TauntTypes)Type, m_Cpu.LeaderName(0));
}


// And set up extra race-specific vehicles at pathpoints in the map.
void instantMission::SetupExtraVehicles(void)
{
	int pathCount;
	char **pathNames;
	GetAiPaths(pathCount, pathNames);

	char cCPUTeamRace = (char) m_CPUTeamRace;
	char cHumanTeamRace = (char) m_HumanTeamRace;
	size_t len;

	for (int i = 0; i < pathCount; ++i)
	{
		char *Label = pathNames[i];
		if(strncmp(Label, "mpi", 3)==0)
		{
			// Starts with MPI. Process it.
			const int MaxODFLen = 64;
			char ODF1[MaxODFLen];
			char ODF2[MaxODFLen];
			// MUST pre-clear these - compiler can't tell that ODF2 is
			// sometimes used uninitialized. NM 3/9/07
			memset(ODF1, 0, sizeof(ODF1));
			memset(ODF2, 0, sizeof(ODF2));

			char *pUnderscore = strchr(Label, '_');
			if(pUnderscore == NULL)
				continue; // Misformat! No _ found! Bail!

			char *pUnderscore2 = strchr(pUnderscore+1, '_');
			if(pUnderscore2 == NULL)
			{
				// Only 1 underscore in the name, e.g. (mpic#_ivturr). Copy
				// everything after it to the first name.
				strcpy_s(ODF1, pUnderscore+1);
			}
			else
			{
				// 2 underscores in the name, e.g. (mpic#_ivturr_fvturr). Copy
				// everything between them to ODF1, rest to ODF2.
				len = (pUnderscore2 - pUnderscore) - 1;
				if(len > (sizeof(ODF2) - 1))
					len = (sizeof(ODF2) - 1);
				strncpy_s(ODF1, pUnderscore+1, len);
				strcpy_s(ODF2, pUnderscore2+1);
			}

			len = strlen(ODF1);
			if((len > 0) && (ODF1[len-1] == '_'))
				ODF1[len-1] = '\0';
			len = strlen(ODF2);
			if((len > 0) && (ODF2[len-1] == '_'))
				ODF2[len-1] = '\0';

			// For the CPU?
			if(strncmp(Label, "mpic", 4)==0)
			{
				if(ODF1[0] == cCPUTeamRace)
					BuildObject(ODF1, m_CompTeam, Label);
				else if(ODF2[0] == cCPUTeamRace)
					BuildObject(ODF2, m_CompTeam, Label);
			}
			else if(strncmp(Label, "mpiC", 4)==0)
			{
				if(ODF1[0])
				{
					ODF1[0]= cCPUTeamRace;
					BuildObject(ODF1, m_CompTeam, Label);
				}
				else if(ODF2[0])
				{
					ODF2[0] = cCPUTeamRace;
					BuildObject(ODF2, m_CompTeam, Label);
				}
			}
			else if(strncmp(Label, "mpih", 4)==0)
			{
				// For the human side
				Handle h = 0;
				if(ODF1[0] == cHumanTeamRace)
				{
					h=BuildObject(ODF1, m_StratTeam, Label);
					SetBestGroup(h);
				}
				else if(ODF2[0] == cHumanTeamRace)
				{
					h=BuildObject(ODF2, m_StratTeam, Label);
					SetBestGroup(h);
				}
			}
			else if(strncmp(Label, "mpiH", 4)==0)
			{
				// For the human side
				Handle h = 0;
				if(ODF1[0])
				{
					ODF1[0] = cHumanTeamRace;
					h=BuildObject(ODF1, m_StratTeam, Label);
					SetBestGroup(h);
				}
				else if(ODF2[0])
				{
					ODF2[0] = cHumanTeamRace;
					h=BuildObject(ODF2, m_StratTeam, Label);
					SetBestGroup(h);
				}
			}
		}
	}
}


void instantMission::Setup(void)
{
	SetAutoGroupUnits(false);

	/*
	Here's where you set the values at the start.
	*/
	m_StartDone=false;
	VrvLog("Mission TPS: %d", m_GameTPS);
	m_TimeCount=1;
	m_FriendReinforcementTime=2500;
	m_EndCounter=0;
	m_CompTeam=5;
	m_StratTeam=1;  // the default
	m_DllFlag=GetInstantFlag();
	m_Obj1=(-1);

	m_TurnCounter=0;

	m_Skirmish=0;
	m_MpiRules=false;
	m_Cpu.Init();
	// Instant Action is always a local game; its Esc menu has VRV Orders.
	m_Cpu.SetReactiveGoto(true);
	m_Cpu.SetMenuOrders(true);

	m_Powerup1=NULL;
	m_Powerup2=NULL;
	m_Powerup3=NULL;
	m_Powerup4=NULL;

	PreloadODF("ivrecy");
	PreloadODF("fvrecy");
	PreloadODF("ivrecycpu");
	PreloadODF("fvrecycpu");

	m_LastTauntPrintedAt=-2000; // Force first message to be printed (after the computers start)
}


// Note: *NEVER* remove this object from within the AddObject() call.
// It can cause crashes. If you must delete it, wait until the next
// Execute() or something.  NM 3/22/02
void instantMission::AddObject(Handle h)
{
	vrv::hitmarker::ForgetObject(h);
	vrv::announcer::ObjectAdded(h);
	// Always grab the ODF name out, if possible. Makes life much easier
	// in here.
	char ODFName[64];
	if(GetObjInfo(h, Get_CFG, ODFName))
	{
		// Local varb is now setup...
	}
	else
	{
		// Failed to get anything. Uhoh. Clear this so our strcmps will be
		// guaranteed to fail.
		ODFName[0] = 0;
	}

	char ObjClass[64];
	GetObjInfo(h, Get_GOClass, ObjClass);

	// Always get one random # in 0..1, for scion shield randomization
	float fRandomNum = GetRandomFloat(1.0f);

	int Team = GetTeamNum(h);

	if((Team == m_StratTeam) && (_stricmp(ObjClass, "CLASS_RECYCLERVEHICLE") == 0))
		m_Recycler = h;

	// Computer units, the human recycler building (AIP stage switch) and
	// human assault units (anti-assault plans).
	NotePlanChange(m_Cpu.AddObject(h, ObjClass, ODFName, fRandomNum));

	// Chillzone: the map's units as the map makes them, with the owner's
	// weapons; none of Instant Action's skill or team changes.
	KnowSandbox();
	if(m_Chill)
	{
		vrv::chillzone::RemapWeapons(h);
		return;
	}

#ifdef _DEBUG
	if(m_Cpu.FindCPU(Team) >= 0)
	{
		// Nerf for testing.
		SetSkill(h, 0);
		SetMaxHealth(h, 50);
		SetCurHealth(h, 50);
		SetMaxAmmo(h, 50);
		SetCurAmmo(h, 50);
	}
#endif

	if((m_MyGoal==0) && (Team == m_StratTeam))
	{
		// if it's artillery bomber/ go to late game tactics
		if((_stricmp(ObjClass, "CLASS_ARTILLERY") == 0) ||
			(_stricmp(ObjClass, "CLASS_BOMBER") == 0))
		{
			NotePlanChange(m_Cpu.StartLateGame());
		}

		if( (_stricmp(ObjClass, "CLASS_HOVER") == 0) || // Seems depreciated. -GBD
			(_stricmp(ObjClass, "CLASS_WINGMAN") == 0) || // Use CLASS_WINGMAN now. -GBD
			(_stricmp(ObjClass, "CLASS_MORPHTANK") == 0) ||
			(_stricmp(ObjClass, "CLASS_ASSAULTTANK") == 0) ||
			(_stricmp(ObjClass, "CLASS_SERVICE") == 0) ||
			(_stricmp(ObjClass, "CLASS_WALKER") == 0))
		{
			SetSkill(h, 3-m_Difficulty);
			SetTeamNum(h, 1);
		}
	}
}

void instantMission::DeleteObject(Handle h)
{
	vrv::hitmarker::ForgetObject(h);
	vrv::announcer::ObjectRemoved(h);
	char ObjClass[64];
	GetObjInfo(h, Get_GOClass, ObjClass);
	m_Cpu.DeleteObject(h, ObjClass);
}

void instantMission::CreateObjectives()
{
	m_GoalVal=GetInstantGoal();
	switch (m_GoalVal)
	{
	case 0:  //ctf
		m_Obj1=BuildObject("apcamr", 0, "flag");
		if(m_Obj1!=NULL)
		{
			SetObjectiveOn(m_Obj1);
			SetObjectiveName(m_Obj1, "Capture Target");
			ClearObjectives();
			AddObjective("inst0101.otf", WHITE, 7.0f);
		}
		break;
	case 1: // attack
		m_Obj1=BuildObject("mbruin01", m_CompTeam, "objective1");
		if(m_Obj1!=NULL)
		{
			SetObjectiveOn(m_Obj1);
			SetObjectiveName(m_Obj1, "Destroy Target");  // later this could be health/ ammo
			ClearObjectives();
			AddObjective("inst0102.otf", WHITE, 7.0f);
			// we need to know if the goal is
			// protect-destory
		}
		else (m_Obj1=(-1));  // it never existed

		break;
	case 2: // defend
		m_Obj1=BuildObject("mbruin01", 1, "objective2");
		if(m_Obj1!=NULL)
		{
			SetObjectiveOn(m_Obj1);
			SetObjectiveName(m_Obj1, "Protect Target");
			ClearObjectives();
			AddObjective("inst0103.otf", WHITE, 7.0f);
		}
		break;
	}
	/*
	Again, if this is a strategy instant action..
	some variables should be passed
	*/
}

void instantMission::TestObjectives()
{
	if(m_EndCounter != 0)
		return;

	// Win when every hostile computer is out. With no hostile computer
	// at all (everyone allied) only the human recycler can end the game.
	if(m_Cpu.UpdateDefeats() == 0)
	{
		Taunt(TAUNTS_CPURecyDestroyed);
		vrv::announcer::ObserveResult(true);
		SucceedMission(GetTime()+5.0f, "instantw.txt");
		m_EndCounter++;
		return;
	}

	if(!IsAlive(m_Recycler))
	{
		// Fix for mantis #335 - track if recycler was upgraded or
		// otherwise changed handle.
		Handle tempH = GetObjectByTeamSlot(m_StratTeam, DLL_TEAM_SLOT_RECYCLER);
		if(tempH != 0)
		{
			m_Recycler = tempH;
		}
		else
		{
			Taunt(TAUNTS_HumanRecyDestroyed);
			vrv::announcer::ObserveResult(false);
			FailMission(GetTime()+5.0f, "instantl.txt");
			m_EndCounter++;
		}
	}
}


void instantMission::PostRun(void)
{
	vrv::killfeed::Release();
	vrv::editorwheel::Stop();
	vrv::hudcursor::Stop();
	UnitOrders::ClearTacticalInput();
	UnitRadio::ObserveSelection({});
	ReleaseWorkshopRuntimeData();
}

void instantMission::Execute(void)
{
	EnsureWorkshopRuntimeUi();
	m_ElapsedGameTime++;
	m_Player=GetPlayerHandle();
	m_TurnCounter++;
	// The hitmarker: the hits noted since the last turn measured now.
	vrv::hitmarker::Turn();
	// Service pods taken since the last turn owe their refresh (T-928).
	vrv::servicefx::Flush();
	DoGenericStrategy();
	VrvTestScenario(m_TurnCounter, m_GameTPS);
}


bool instantMission::Load(bool missionSave)
{
	if(GetCurWorld() == 0) vrv::hitmarker::Begin();
	if(GetCurWorld() == 0) vrv::damagedirection::Begin();
	vrv::announcer::Begin();
	vrv::killfeed::Begin();
	vrv::fonttool::Begin();
	// Always do this to hook up clients with the taunt engine as well.
	InitTaunts(&m_ElapsedGameTime, &m_LastTauntPrintedAt, &m_GameTPS, "Computer Team");

	if(missionSave)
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
		Setup();
		return true;
	}

	bool ret = true;

	// bools
	if(b_array != NULL)
		ret=ret && Read(b_array, b_count);

	// floats
	if(f_array != NULL)
		ret=ret && Read(f_array, f_count);

	// Handles
	if(h_array != NULL)
		ret=ret && Read(h_array, h_count);

	// ints
	if(i_array != NULL)
		ret=ret && Read(i_array, i_count);

	ret=ret && m_Cpu.Load(missionSave);
	ret=ret && m_Cpu.LoadTail(missionSave);
	return ret;
}

bool instantMission::Save(bool missionSave)
{
	// Always do this to hook up clients with the taunt engine as well.
	InitTaunts(&m_ElapsedGameTime, &m_LastTauntPrintedAt, &m_GameTPS, "Computer Team");

	if(missionSave)
		return true;

	bool ret = true;

	// bools
	if(b_array != NULL)
		ret=ret && Write(b_array, b_count);

	// floats
	if(f_array != NULL)
		ret=ret && Write(f_array, f_count);

	// Handles
	if(h_array != NULL)
		ret=ret && Write(h_array, h_count);

	// ints
	if(i_array != NULL)
		ret=ret && Write(i_array, i_count);

	ret=ret && m_Cpu.Save(missionSave);
	ret=ret && m_Cpu.SaveTail(missionSave);
	return ret;
}

bool instantMission::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;

	if(h_array != NULL)
		ConvertHandles(h_array, h_count);

	const bool ret = m_Cpu.PostLoad(missionSave);
	// The Esc menu shows this game's hover aces from the first look of the
	// poll (Execute), after the runtime UI has given the menu's variables
	// their ranges: set here, before it, every value read back as 1 and the
	// loaded game took 1 % of craft, +-1 m and 1 s down from the menu.
	const bool loaded = m_Cpu.PostLoadTail(missionSave) && ret;
	if(loaded) m_Cpu.ApplyInstantTeamColors();
	return loaded;
}


static int GetInstantInt(int Index)
{
	char varName[64];
	sprintf_s(varName, "options.instant.int%d", Index);
	return IFace_GetInteger(varName);
}

// Values the map .inf sets as floats; returned rounded to an integer.
static int GetInstantFloatAsInt(int Index)
{
	char varName[64];
	sprintf_s(varName, "options.instant.float%d", Index);
	const float value = IFace_GetFloat(varName);
	return (int)((value < 0.0f) ? (value - 0.5f) : (value + 0.5f));
}

// Race variables of computers #11..#14. The shell's radio buttons need
// integer variables, so these use the integer slots the .inf does not set.
// Keep equal to $ExtraRaceInts in tools/New-InstantPages.ps1.
static const int kExtraRaceInts[CpuDirector::MAX_CPUS - CpuDirector::MAX_MPI_CPUS] = { 4, 6, 27, 31 };

void instantMission::FillCpuSettings(CpuDirector::Settings &s, const Vector &HumanBase, char *CPURecy, size_t CPURecySize)
{
	memset(&s, 0, sizeof(s));

	// Which computers did the shell ask for? Computer #1 always plays;
	// #2..#14 only with a race selected, within this map's capacity.
	// Old option pages without a capacity retain their 10-CPU limit.
	const int capacity = GetInstantFloatAsInt(0);
	s.FfaSkirmish = m_Skirmish && (capacity > 0) &&
		(IFace_GetInteger("options.instant.bool2") != 0);
	const int maxCPUs = s.FfaSkirmish ? CpuDirector::MAX_CPUS : CpuDirector::MAX_MPI_CPUS;
	s.NumWanted = (capacity > 0) ? ((capacity < maxCPUs) ? capacity : maxCPUs) : maxCPUs;
	for(int k = 0; k < s.NumWanted; ++k)
	{
		if(k < CpuDirector::MAX_MPI_CPUS)
		{
			s.WantedRace[k] = (k == 0) ? m_CPUTeamRace : GetInstantInt(6 + k);
			s.WantedGroup[k] = GetInstantInt(17 + k);
		}
		else
		{
			// int0..3 are no longer skills: Difficulty on the main screen
			// sets those. Keep all option indices within the engine's 0..31.
			const int race = GetInstantInt(kExtraRaceInts[k - CpuDirector::MAX_MPI_CPUS]);
			s.WantedRace[k] = ((race >= 'a') && (race <= 'z')) ? race : 0;
			s.WantedGroup[k] = GetInstantInt(k - CpuDirector::MAX_MPI_CPUS);
		}
	}

	// Note: contents of options.instant.string# not copied to member
	// varbs. They are only used in creating an object, and then that
	// object will save enough data to reload successfully later.
	IFace_GetString("options.instant.string2", CPURecy, (int)CPURecySize);
	s.RecyclerODF = CPURecy;
	s.AIPBase = m_CustomAIPStr;
	s.HumanRace = m_HumanTeamRace;

	// The computers' starting units take the variant of the human
	// recycler (ivrecy_vsr: "_vsr"), as VSR's starting units do.
	s.Variant = m_Variant;

	s.MpiRules = m_MpiRules;
	if(m_MpiRules)
	{
		// VRV's one-screen Instant Action: Difficulty is the computers' AI
		// skill (Easy 1, Medium 2, Hard 3), Computer Force their force and
		// scrap cheat (Small 1, Medium 2, Large 3); the human side's units
		// play at skill 3, as in MPI. The first AIP switch comes from the
		// map .inf (float1, ivar26).
		s.TurretSkill = m_Difficulty + 1;
		s.Skill = m_Difficulty + 1;
		s.HumanTurretSkill = 3;
		s.HumanSkill = 3;
		s.Force = m_CompForce + 1;
		s.FirstAIPSwitch = GetInstantFloatAsInt(1);
	}
	else
	{
		// The map page only: skill from the difficulty, the force from
		// Computer Force; units of the human side keep their skill.
		s.TurretSkill = m_Difficulty + 1;
		s.Skill = m_Difficulty + 1;
		s.HumanTurretSkill = -1;
		s.HumanSkill = -1;
		s.Force = m_CompForce;
		s.FirstAIPSwitch = CpuDirector::DEFAULT_FIRST_AIP_SWITCH;
	}
	s.NumHumans = 1;
	// The computers' brain follows Difficulty (CpuTactics: Easy, Medium, Hard).
	s.Brain = 1 + ((m_Difficulty < 0) ? 0 : ((m_Difficulty > 2) ? 2 : m_Difficulty));
	VrvTestBrain(s.Brain);
	// Computer Scrap (options.instant.bool21, VRV's main page): 0 None,
	// 1 None, 2 Low, 3 High, 4 Max; anything else is Normal. Maps without
	// VRV's pages keep the force-based income.
	if(m_VrvPages)
	{
		static const int kScrapLevels[] = { CpuTactics::SCRAP_NONE, CpuTactics::SCRAP_LOW, CpuTactics::SCRAP_NORMAL,
			CpuTactics::SCRAP_HIGH, CpuTactics::SCRAP_MAX };
		const int choice = IFace_GetInteger("options.instant.bool21");
		s.ScrapLevel = 1 + (((choice >= 0) && (choice <= 4)) ? kScrapLevels[choice] : CpuTactics::SCRAP_NONE);
	}

	s.HumanGroup = IFace_GetInteger("options.instant.int16");
	if(s.HumanGroup <= 0)
		s.HumanGroup = 1;
	s.AiCommander = (IFace_GetInteger("options.instant.bool3") != 0);
	// T-739: Enhance AI weapons, the switch on the Instant Action page (and
	// PLAY NOW's roll), Off by default: the computers start with stock weapons.
	s.EnhanceAIWeapons = (IFace_GetInteger("vrv.match.enhanceaiweapons") != 0);
	// Hover aces: VRV's page 2 (its maps set options.instant.bool1), else
	// the defaults.
	if(m_Skirmish && (IFace_GetInteger("options.instant.bool1") != 0))
	{
		HoverAces::FromInstantOptions(HoverAces::ENEMY, s.Hover);
		HoverAces::FromInstantOptions(HoverAces::ALLY, s.HoverAlly);
	}
	else
	{
		HoverAces::Defaults(s.Hover);
		HoverAces::Defaults(s.HoverAlly);
	}
	s.SetAlliances = true;

	// The human side: the strat team (commander), plus team 1 when the
	// player is a pilot under an AI commander.
	s.HumanTeams[s.NumHumanTeams++] = m_StratTeam;
	if(m_StratTeam != 1)
		s.HumanTeams[s.NumHumanTeams++] = 1;
	s.HumanBases[s.NumHumanBases++] = HumanBase;
}


void instantMission::SetupStockCPU(const CpuDirector::Settings &s)
{
	m_Cpu.SetupSingle(m_CompTeam, m_CPUTeamRace, s);

	// Build initial items for CPU team based on selections. The first
	// ODF listed is preferred, the second one really should be there
	// as a fallback
	Handle recy;
	if(s.RecyclerODF[0])
		recy=BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, s.RecyclerODF, "*vrecy", "RecyclerEnemy");
	else
		recy=BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vrecycpu", "*vrecy", "RecyclerEnemy");
	m_Cpu.SetRecycler(0, recy);

	BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vturr", "*vturr", "turretEnemy1");
	BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vturr", "*vturr", "turretEnemy2");

	if(m_CompForce>0)
	{
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*bspir", "*vturr", "gtow2");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*bspir", "*vturr", "gtow3");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vsent", "*vscout", "SentryEnemy1");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vsent", "*vscout", "SentryEnemy2");
	}
	if(m_CompForce>1)
	{
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*bspir", "*vturr", "gtow4");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*bspir", "*vturr", "gtow5");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vtank", "*vtank", "tankEnemy1");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vtank", "*vtank", "tankEnemy2");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vtank", "*vtank", "tankEnemy3");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vtank", "*vtank", "TankEnemy3");
		BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vsent", "*vscout", "SentryEnemy3");
	}
	BuildStartingVehicle(m_CompTeam, m_CPUTeamRace, "*vscav", "*vscav", "ScavengerEnemy");

	SetScrap(m_CompTeam, 40);
}


void instantMission::SetupHumanForce(const Vector &HumanBase)
{
	// --------------------------------------------------------
	// Build initial items for Human team based on selections. Labelled
	// paths are used when the map has them; otherwise units go around
	// HumanBase.
	int grp=GetFirstEmptyGroup();

	// If there is a custom human m_Recycler, use that.
	char CustomHumanRecy[64];
	HumanRecyclerODF(CustomHumanRecy, sizeof(CustomHumanRecy));
	if(CustomHumanRecy[0])
		m_Recycler=BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, CustomHumanRecy, "*vrecy", "Recycler", HumanBase, 0.0f, 0.0f, grp);
	else
		m_Recycler=BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vrecy", "*vrecy", "Recycler", HumanBase, 0.0f, 0.0f, grp);

	// MPI: the starting force comes from the starting list, as in a
	// multiplayer game; Player Force picks VSR's Small / Large / Huge.
	if(m_MpiRules && BuildStartingList(HumanBase))
		return;

	grp=GetFirstEmptyGroup();
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vscav", "*vscav", "Scavenger", HumanBase, 30.0f, 50.0f, grp);

	grp=GetFirstEmptyGroup();
	// GBD 2.0.200: wider starting distance keeps turrets from blocking recycler deploy.
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vturr", "*vturr", "Turret1", HumanBase, 40.0f, 65.0f, grp);
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vturr", "*vturr", "Turret2", HumanBase, 40.0f, 65.0f, grp);
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vturr", "*vturr", "Turret3", HumanBase, 40.0f, 65.0f, grp);

	grp=GetFirstEmptyGroup();
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vscout", "*vscout", "Scout1", HumanBase, 30.0f, 55.0f, grp);
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vscout", "*vscout", "Scout2", HumanBase, 20.0f, 40.0f, grp);
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vscout", "*vscout", "Scout3", HumanBase, 20.0f, 40.0f, grp);

	grp=GetFirstEmptyGroup();
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vtank", "*vtank", "Tank1", HumanBase, 20.0f, 40.0f, grp);
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vtank", "*vtank", "Tank2", HumanBase, 20.0f, 40.0f, grp);
	BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vtank", "*vtank", "Tank3", HumanBase, 20.0f, 40.0f, grp);
	if(m_MyForce>1)
	{
		BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vtank", "*vtank", "tank1", HumanBase, 20.0f, 40.0f, grp);
		BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vtank", "*vtank", "tank2", HumanBase, 20.0f, 40.0f, grp);
		BuildStartingVehicleNear(m_StratTeam, m_HumanTeamRace, "*vtank", "*vtank", "tank3", HumanBase, 20.0f, 40.0f, grp);
	}
}


bool instantMission::BuildStartingList(const Vector &HumanBase)
{
	// options.instant.string3: the list (stratstartingvsr.odf), with one
	// [StratStarting] cfg<n> per unit; Player Force picks which of them
	// to build, bit n-1 for cfg<n> (3 small, 51 medium, -1 everything).
	char list[64];
	IFace_GetString("options.instant.string3", list, sizeof(list));
	if((list[0] == '\0') && DoesFileExist("stratstartingvsr.odf"))
		strcpy_s(list, "stratstartingvsr.odf");
	if((list[0] == '\0') || !DoesFileExist(list) || !OpenODF(list))
		return false;

	// Player Force, as VSR's MPI starting force buttons (ivar7): Small 3
	// (two turrets), Medium 51 (and two scavengers), Large -1 (everything).
	static const int kForceMasks[3] = { 3, 51, -1 };
	const int mask = kForceMasks[(m_MyForce < 0) ? 0 : ((m_MyForce > 2) ? 2 : m_MyForce)];
	int built = 0;
	std::vector<Handle> startingUnits;
	for(int n = 1; n <= 32; ++n)
	{
		char key[16];
		char cfg[64];
		sprintf_s(key, "cfg%d", n);
		cfg[0] = '\0';
		GetODFString(list, "StratStarting", key, sizeof(cfg), cfg, "");
		if(cfg[0] == '\0')
			break;
		if(!(mask & (1 << (n - 1))))
			continue;
		char odf[80];
		if(!RaceVariantODF(odf, sizeof(odf), m_HumanTeamRace, cfg, m_Variant))
			continue;
		Handle h = BuildObject(odf, m_StratTeam, GroundNearForODF(odf, HumanBase, 30.0f, 120.0f));
		SetRandomHeadingAngle(h);
		SetBestGroup(h);
		++built;
		startingUnits.push_back(h);
	}
	CloseODF(list);
	SetStartingSquadGroups(startingUnits);
	VrvLog("Human starting force: %d unit(s) from %s (mask %d)", built, list, mask);
	return true;
}


// Builds ammo and repair powerups at the map's labelled spots, if any.
static void BuildPowerupSpots(void)
{
	static const char *ammoPaths[] = { "ammo1", "ammo2", "ammo3" };
	static const char *repairPaths[] = { "repair1", "repair2", "repair3" };
	for(int p = 0; p < 3; ++p)
	{
		if(PathExists(ammoPaths[p]))
			BuildObject("apammo", 0, ammoPaths[p]);
		if(PathExists(repairPaths[p]))
			BuildObject("aprepa", 0, repairPaths[p]);
	}
}

// A Map Creator map's first turn: the chosen craft, and the menu back on its
// own page after the map, opened by shell.single.launch (T-450). No cheats and
// no editor: a sandbox is played like any local game, and the editor opens only
// once the player switches the test cheats on (Ctrl+comma, T-787).
void instantMission::SandboxStart(void)
{
	vrv::maps::ResetPreparationCampaignRoute(GetModuleHandleW(nullptr));
	vrv::mapcreator::RideChosenCraft(vrv::mapcreator::MissionInf());
	SetScrap(1, 40);
	AddToMessagesBox("Map Creator: Shift+F9 shows the paths; drag each to its place. Save in the editor's top bar.");
	VrvLog("Map Creator: %s plays as a sandbox%s (jet, shields, HUD; no computers, no base, no end)",
		GetMissionFilename() ? GetMissionFilename() : "?", m_Editing ? " for editing" : "");
}

// Chillzone's first turn (T-493): the craft of the race on the main screen
// (ISDF Scout, Scion Drone, Hadean Xypos), the owner's weapons on every
// craft, every craft of the map on Hold, no cheats. Difficulty and the
// starting forces do not apply.
void instantMission::ChillStart(void)
{
	vrv::maps::ResetPreparationCampaignRoute(GetModuleHandleW(nullptr));
	int race = IFace_GetInteger("options.instant.myrace");
	const auto &ride = vrv::chillzone::RideOf(race);
	m_HumanTeamRace = ride.race;
	m_Player = vrv::chillzone::RideInto(GetPlayerHandle(), ride);
	vrv::chillzone::StartMapCraft();
	AddToMessagesBox("Chillzone: vacuum34's training ground. No computers, no end; the spawners bring the units back.");
	VrvLog("Chillzone: %s plays as a training ground in %s (%s, race %c)", GetMissionFilename() ? GetMissionFilename() : "?",
		ride.label, ride.odf, static_cast<char>(ride.race));
}

void instantMission::KnowSandbox(void)
{
	if(m_SandboxKnown)
		return;
	m_SandboxKnown = true;
	const std::string inf = vrv::mapcreator::MissionInf();
	m_Chill = vrv::chillzone::Chill(inf);
	// T-837: a map opened for editing (Map Creator's Open, or loaded while the
	// editor was open) never runs its strategy: no recycler or computers built
	// into it at each load, so a save keeps only what the player placed.
	m_Editing = !m_Chill && MapEditing();
	m_Sandbox = m_Chill || m_Editing || vrv::mapcreator::SandboxMap(inf);
}

void instantMission::PostPickupPowerup(const int curWorld, Handle me, Handle powerupHandle)
{
	if(m_Chill && curWorld == 0)
		vrv::chillzone::RemapWeapons(me);
}

PrePickupPowerupReturnCodes instantMission::PrePickupPowerup(const int curWorld, Handle me, Handle powerupHandle)
{
	// T-928: the pod is still alive here; one pod stocks one pocket charge.
	vrv::servicefx::PrePickedUp(curWorld, me, powerupHandle);
	return PREPICKUPPOWERUP_ALLOW;
}

// The game moves a craft a pilot of a human team gets into to that team's
// first empty group; UnitOrders puts it back at its next look (T-785).
// World 0 only (lockstep), and the entry is always allowed.
PreGetInReturnCodes instantMission::PreGetIn(const int curWorld, Handle pilotHandle, Handle emptyCraftHandle)
{
	if(curWorld == 0)
		m_Cpu.NoteBoarding(pilotHandle, emptyCraftHandle);
	return PREGETIN_ALLOW;
}

void instantMission::DoGenericStrategy()
{
	m_TimeCount++;

	KnowSandbox();
	if(m_Sandbox)
	{
		if(!m_StartDone)
		{
			m_StartDone = true;
			if(m_Chill)
				ChillStart();
			else
				SandboxStart();
		}
		if(IsAround(m_Player)) GetPosition(m_Player, m_SandboxSpot);
		// Chillzone's units take no VRV job: the map's hold, the spawners'
		// stay as the spawners make them.
		m_Cpu.SetLeaveNewUnits(m_Chill);
		// The core runs in the director's turn; with no computer set up it
		// commands nothing. No powerups, no objectives, no end.
		m_Cpu.Execute(m_GameTPS);
		return;
	}

	if(!m_StartDone)
	{
		m_StartDone=true;

		m_MyGoal=GetInstantGoal();

		// Style notes: we copy out all the options.instant.* varbs we
		// want into class member variables the first chance we get. If
		// the user exits to windows, and reloads a savegame, only these
		// class member variables will be reloaded. The options.* will be
		// lost.

		// true if the user can respawn if died (kill/snipe)
		m_CanRespawn = IFace_GetInteger("options.instant.bool0");

		// Clear this on entry. It might be filled in below.
		memset(m_CustomAIPStr, 0, m_CustomAIPStrLen);

		// Stock IA maps place everything at labelled paths. Anything else
		// (VSR IA maps, wrapped multiplayer maps) is set up as a skirmish.
		m_Skirmish = PathExists("RecyclerEnemy") ? 0 : 1;
		// FFA uses team 1 for the human commander. A pilot-mode choice
		// left over from an old IA map must not reserve team 3 as well.
		if(m_Skirmish && (IFace_GetInteger("options.instant.bool2") != 0))
			m_MyGoal = 1;

		// A skirmish is single player MPI: it always plays by the MPI
		// rules. VRV's option pages (options.instant.bool1, set by the
		// map .inf) carry the MPI settings; without them the map page's
		// Difficulty and Computer Force stand in.
		m_MpiRules = (m_Skirmish != 0);
		m_VrvPages = m_MpiRules; // the VRV rows of the Instant Action screen
		// Health and ammo multipliers, 100..200% (the sliders hold tens of
		// percent; DoubleStats.h Percent maps an old Off/On 0/1 too).
		const int hpPercent = IFace_GetInteger("vrv.match.doublehp");
		const int ammoPercent = IFace_GetInteger("vrv.match.doubleammo");
		vrv::doublestats::Init(hpPercent, ammoPercent);
		vrv::parallelscrap::SetEnabled(IFace_GetInteger("vrv.match.concurrentextractor") != 0 ? 1 : 0);
		VrvLog("Stats: health %d%%, ammo %d%%", vrv::doublestats::HpPercent(), vrv::doublestats::AmmoPercent());
		m_HumanScrapCheat = IFace_GetInteger("options.instant.int5");
		// The 1.3 IA respawns with the sniper rifle.
		m_SniperMode = m_MpiRules ? IFace_GetInteger("options.instant.int28") : 1;
		if((m_SniperMode < 0) || (m_SniperMode > 2))
			m_SniperMode = 1;
if(m_HumanScrapCheat < 0)
			m_HumanScrapCheat = 0;
		if(m_HumanScrapCheat > 3)
			m_HumanScrapCheat = 3;

		// Where the human base goes on a skirmish map.
		Vector HumanBase;
		GetPosition(GetPlayerHandle(), HumanBase);
		if(m_Skirmish && PathExists("Player_1"))
			HumanBase = PathStart("Player_1");

		m_AwareV13 = IFace_GetInteger("options.instant.awarev13");
#ifdef _DEBUG
		m_AwareV13 = true;
#endif
		if(m_AwareV13)
		{

			// Using custom AIPs? Read from string. A skirmish without a choice
			// plays VSR's standard plans.
			IFace_GetString("options.instant.string0", m_CustomAIPStr, m_CustomAIPStrLen);
			if(m_Skirmish && (m_CustomAIPStr[0] == '\0') && DoesFileExist("vsr_i11_0.aip"))
				strcpy_s(m_CustomAIPStr, m_CustomAIPStrLen, "vsr_");

			m_CPUTeamRace = IFace_GetInteger("options.instant.hisrace");
			m_HumanTeamRace = IFace_GetInteger("options.instant.myrace");
#ifdef _DEBUG
			if(m_CPUTeamRace == 0)
				m_CPUTeamRace = 'i';
			if(m_HumanTeamRace == 0)
				m_HumanTeamRace = 'i';
#endif
		}
		else
		{
			// Old way of determining sides
			int mySide=GetInstantMySide();
			if(mySide == 1) { // CPU Scion, Human ISDF
				m_CPUTeamRace = kRACE_SCION;
				m_HumanTeamRace = kRACE_ISDF;
			}
			else
			{
				m_CPUTeamRace = kRACE_ISDF;
				m_HumanTeamRace = kRACE_SCION;
			}
		}

		VrvTestAip(m_CustomAIPStr, m_CustomAIPStrLen);

		m_MyForce=GetInstantMyForce();
		m_CompForce=GetInstantCompForce();
		m_Difficulty=GetInstantDifficulty();
		{
			char recy1[64], recy2[64], list[64];
			IFace_GetString("options.instant.string1", recy1, sizeof(recy1));
			IFace_GetString("options.instant.string2", recy2, sizeof(recy2));
			IFace_GetString("options.instant.string3", list, sizeof(list));
			VrvLog("Shell: AIP set '%s', recyclers '%s'/'%s', list '%s', capacity %d, FFA %d, sniper %d, VSR mode %d, AI commander %d; map page force %d/%d, difficulty %d",
				m_CustomAIPStr, recy1, recy2, list, GetInstantFloatAsInt(0), IFace_GetInteger("options.instant.bool2"),
				GetInstantInt(28), GetInstantInt(29), IFace_GetInteger("options.instant.bool3"),
				m_MyForce, m_CompForce, m_Difficulty);
		}

		if(m_Skirmish)
		{
			// A skirmish started without the shell (command line, a
			// broken .inf) still gets two real races instead of none.
			if(m_HumanTeamRace == 0)
				m_HumanTeamRace = kRACE_ISDF;
			if(m_CPUTeamRace == 0)
				m_CPUTeamRace = kRACE_SCION;
		}
		NoteHumanVariant();

		// Override whatever craft the BZN had for the m_Player, make them
		// a scout of the correct race: the human recycler's variant
		// (ivscout_vsr: VSR's hover physics), else the stock one.
		if(m_AwareV13 || m_Skirmish)
		{
			Handle PlayerH = GetPlayerHandle();
			_ASSERTE(PlayerH != 0);
			int PlayerTeam = GetTeamNum(PlayerH);
			Vector PlayerPos;
			GetPosition(PlayerH, PlayerPos);
			if(m_Skirmish)
				PlayerPos = GroundNear(HumanBase, 15.0f, 25.0f);

			char NewPlayerODF[64];
			StartingODF(NewPlayerODF, sizeof(NewPlayerODF), m_StratTeam, m_HumanTeamRace, "*vscout", "*vscout");

			char OldODFName[64];
			if(GetObjInfo(PlayerH, Get_CFG, OldODFName))
			{
				// Scripted IA may intentionally start on foot. A wrapped
				// skirmish is Commander mode even if its BZN embeds a pilot.
				if(!m_Skirmish && OldODFName[1] == 's')
					PilotODF(NewPlayerODF, sizeof(NewPlayerODF), m_SniperMode != 2);
			}
			VrvLog("Human ship %s (recycler variant '%s')", NewPlayerODF, m_Variant);

			// Remove old object
			RemoveObject(PlayerH);
			// Build new object
			Handle NewPlayerH = BuildObject(NewPlayerODF, PlayerTeam, PlayerPos);

			SetAsUser(NewPlayerH, PlayerTeam);

			// MPI: the pilot who bails out of the starting craft carries
			// the sniper rifle or not.
			if(m_MpiRules)
			{
				char StartPilot[64];
				PilotODF(StartPilot, sizeof(StartPilot), m_SniperMode != 2);
				SetPilotClass(NewPlayerH, StartPilot);
			}
		}

		if(m_MyGoal==0)
		{
			m_StratTeam=3;
			Ally(3, 1);
			Ally(1, 3);

			if(PathExists("tankEnemy1"))
			{
				Handle atk = 0;
				if(m_CPUTeamRace == kRACE_SCION)
				{
					atk=BuildObject("fvsent", m_CompTeam, "tankEnemy1");
				}
				else
					atk=BuildObject("ivmisl", m_CompTeam, "tankEnemy1");

				Attack(atk, m_Player);  // spice up the start
			}

			// add power ups here.. or have a function for it.
		}
		else
		{
			m_StratTeam=1;
		}

		CpuDirector::Settings cpuSettings;
		char cpuRecy[64];
		FillCpuSettings(cpuSettings, HumanBase, cpuRecy, sizeof(cpuRecy));
		if(m_Skirmish)
		{
			m_Cpu.Setup(cpuSettings);
			if(m_Cpu.NumCPUs() > 0)
			{
				m_CompTeam = m_Cpu.Team(0);
				m_CPUTeamRace = m_Cpu.Race(0);
			}
		}
		else
			SetupStockCPU(cpuSettings);
		// The Esc menu shows this game's hover aces; later changes apply.
		if(m_Skirmish && !IsNetworkOn())
			m_Cpu.PrimeHoverOptions();

		SetupExtraVehicles();

		SetupHumanForce(HumanBase);
		m_Cpu.ApplyInstantTeamColors();

		// Only old-style maps w/ opposite races can do thug mode
		if(!m_AwareV13)
		{
			if(m_MyGoal==0)
			{
				// check my team..
				if(m_HumanTeamRace == kRACE_ISDF)
				{
					SetPlan("isdfteam.aip", m_StratTeam);
				}
				else
				{
					SetPlan("scionteam.aip", m_StratTeam);
				}
			}
		} // Not aware of 1.3

		// AIP 0, or straight to 1/3 when a human recycler building
		// already stands.
		NotePlanChange(m_Cpu.Start());
		Taunt(TAUNTS_GameStart);

		BuildPowerupSpots();
		// objectives .. later make this optional
		//		CreateObjectives();
		SetScrap(1, 40);
	}

	// Hover aces settings changed in the Esc menu (skirmish maps; the menu
	// is local, so never in a network game).
	if(m_Skirmish && !IsNetworkOn())
		m_Cpu.PollHoverOptions(m_GameTPS);

	// Computer scrap and plan switches (siege, anti-assault, first stage).
	int HumanScrapPeriod = 0;
	NotePlanChange(m_Cpu.Execute(m_GameTPS));

	// Only the explicit Scrap Bonus setting grants income; force alone does
	// not grant the player an undisclosed IA bonus.
	HumanScrapPeriod = (m_HumanScrapCheat > 0) ? ((10 * m_GameTPS) - (m_HumanScrapCheat * 20)) : 0;
	if((HumanScrapPeriod > 0) && ((m_TimeCount % HumanScrapPeriod) == 0))
		AddScrap(m_StratTeam, 1);
	if(m_TimeCount%m_FriendReinforcementTime==0)
		BuildPowerupSpots();

	if(m_MyGoal==0)
	{
		m_PowerupCounter++;
		if((m_PowerupCounter % (20 * m_GameTPS))==0)
		{
			if(!IsAround(m_Powerup1) && PathExists("power1"))
			{
				m_Powerup1=BuildObject("apshdw", 0, "power1");
			}
			if(!IsAround(m_Powerup2) && PathExists("power2"))
			{
				m_Powerup2=BuildObject("apsstb", 0, "power2");
			}
			if(!IsAround(m_Powerup3) && PathExists("power3"))
			{
				m_Powerup3=BuildObject("apffld", 0, "power3");
			}
			if(!IsAround(m_Powerup4) && PathExists("power4"))
			{
				m_Powerup4=BuildObject("apspln", 0, "power4");
			}
		}
	}

	TestObjectives();
}

void instantMission::PreOrdnanceHit(Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF)
{
	vrv::hitmarker::ObserveOrdnance(shooterHandle,victimHandle,pOrdnanceODF);
	m_Cpu.PreOrdnanceHit(shooterHandle, victimHandle, ordnanceTeam, pOrdnanceODF);
}

#ifdef VRV_TEST_HOOKS
void instantMission::PostBulletInit(Handle shooterHandle, const Matrix &ordnanceMat, const Vector &ordnanceVel, int ordnanceTeam, float ordnanceLifespan, const char* pOrdnanceODF)
{
	(void)ordnanceTeam; (void)ordnanceLifespan;
	VrvTestNoteBullet(shooterHandle, ordnanceMat, ordnanceVel, pOrdnanceODF);
}
#endif

void instantMission::PreDamage(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg)
{
	(void)pContext;
	// The hitmarker's evidence (Hitmarker.h): the hull before the engine
	// applies the damage; the next turn measures what it lost.
	if(curWorld == 0)
		vrv::hitmarker::ObserveDamage(dmg.owner, h, GetCurHealth(h), GetMaxHealth(h), dmg.value,dmg.source);
#ifdef VRV_TEST_HOOKS
	if(curWorld == 0) VrvTestNoteDamage(h, dmg.owner, dmg.value);
#endif
	vrv::damagedirection::ObserveDamage(curWorld,h,dmg.owner,dmg.source,dmg.value);
	const float beforeShield=dmg.value;
	dmg.value = m_Cpu.ShieldDamage(curWorld, h, dmg.value, dmg.damageType == DAMAGE_TYPE_SCRIPT);
	if(curWorld==0)vrv::hitmarker::ObserveShieldDamage(dmg.owner,h,beforeShield-dmg.value,dmg.source);
	// T-972: only hull damage counts as an attack on an extractor. A repair
	// (negative), a zero/harmless hit and a shot stopped by the shield do not.
	if(curWorld==0 && dmg.value > 0.0f)
		m_Cpu.ObserveExtractorDamage(h, m_GameTPS);
}

EjectKillRetCodes instantMission::PlayerEjected(Handle DeadObjectHandle)
{
	// Always allow user to eject
	return DoEjectPilot;
}

void instantMission::NoteHumanVariant(void)
{
	char humanRecy[64];
	HumanRecyclerODF(humanRecy, sizeof(humanRecy));
	if(humanRecy[0] == '\0')
		strcpy_s(humanRecy, "*vrecy");
	humanRecy[0] = (char)m_HumanTeamRace;
	GetStartingVariant(humanRecy, m_Variant, sizeof(m_Variant));
}

void instantMission::HumanRecyclerODF(char *Out, size_t OutSize) const
{
	IFace_GetString("options.instant.string1", Out, (int)OutSize);
	// A skirmish started without the shell plays VSR's standard recycler.
	if((Out[0] == '\0') && m_Skirmish && DoesODFExist("ivrecy_vsr"))
		strcpy_s(Out, OutSize, "ivrecy_vsr");
}

void instantMission::PilotODF(char *Out, size_t OutSize, bool Sniper) const
{
	// The pilot the human recycler (vehicle or building) names.
	char recy[64];
	recy[0] = '\0';
	Handle h = m_Recycler;
	if(!IsAround(h) || !GetObjInfo(h, Get_CFG, recy))
	{
		HumanRecyclerODF(recy, sizeof(recy));
		if(recy[0] != '\0')
			recy[0] = (char)m_HumanTeamRace;
	}
	if(GetRecyclerPilotODF(recy, Sniper, Out, OutSize))
		return;

	const char *base = Sniper ? "ispilo" : "isuser_m";
	strcpy_s(Out, OutSize, base);
	Out[0] = (char)m_HumanTeamRace;
	if(!DoesODFExist(Out))
		strcpy_s(Out, OutSize, base);
}

// Local user died. Do (optional) respawn or fail mission
EjectKillRetCodes instantMission::PlayerDied(int DeadObjectHandle, bool bSniped)
{

	// Player (local or remote human) is dead
	if(!IsPerson(DeadObjectHandle))
	{
		// Craft died. If it wasn't a snipe, then just kick the pilot out
		if(!bSniped)
			return DoEjectPilot;
	}

	// Local m_Player got killed (pilot or snipe). Do respawn as needed
	// GBD 2.0.200: exit stuck Satellite view if the local pilot died while logged in.
	if(vrv::satrts::IsSatelliteActive())
		vrv::satrts::ExitSatellite();

	// A sandbox has no recycler and no end: the pilot comes back where the
	// player last was.
	if(m_Sandbox)
	{
		Vector Where = GetPositionNear(m_SandboxSpot, 10.0f, 30.0f);
		Where.y += 30.0f;
		char PlayerODF[64];
		PilotODF(PlayerODF, sizeof(PlayerODF), false);
		// Chillzone: back in the race's craft, on the ground.
		if(m_Chill && DoesODFExist(vrv::chillzone::RideOf(m_HumanTeamRace).odf))
		{
			strcpy_s(PlayerODF, vrv::chillzone::RideOf(m_HumanTeamRace).odf);
			Where.y = TerrainFindFloor(Where.x, Where.z) + 2.5f;
		}
		Handle PlayerH = BuildObject(PlayerODF, 1, Where);
		SetAsUser(PlayerH, 1);
		AddPilotByHandle(PlayerH);
		return DLLHandled;
	}

	if(m_CanRespawn && IsAlive(m_Recycler))
	{
		// Respawn them near their m_Recycler, up in the air.
		Vector Where;
		GetPosition(m_Recycler, Where);

		Where=GetPositionNear(Where, 10.0f, 50.0f);
		Where.y += 50.0f;

		char PlayerODF[64];
		PilotODF(PlayerODF, sizeof(PlayerODF), m_SniperMode == 1);
		Handle PlayerH=BuildObject(PlayerODF, 1, Where);
		SetAsUser(PlayerH, 1);
		AddPilotByHandle(PlayerH);

		Taunt(TAUNTS_HumanShipDestroyed);
	}
	else
	{
		// User can't respawn. Game over, man
		vrv::announcer::ObserveResult(false);
		FailMission(GetTime() + 3.0f);
	}

	// Both cases of the above report that we handled things
	return DLLHandled;
}

EjectKillRetCodes instantMission::ObjectKilled(int DeadObjectHandle, int KillersHandle)
{
	vrv::announcer::ObserveKill(DeadObjectHandle, KillersHandle);
	// The hitmarker's kill (Hitmarker.h): the engine's own killer, the local
	// player's only.
	vrv::hitmarker::ObserveKill(DeadObjectHandle, KillersHandle);
	// The ground scrap bonus (ScrapRestore.h, T-916, SRC-798): the engine calls
	// this for a picked-up scrap too, the taker named as its killer.
	vrv::scrap::ObservePickup(GetCurWorld(), DeadObjectHandle, KillersHandle);
	if(!IsPlayer(DeadObjectHandle)) { // J.Random AI-controlled Object is toast
		// Should we eject a pilot instead?
		bool bWasDeadPilot = IsPerson(DeadObjectHandle);

		if(!bWasDeadPilot)
			return DoEjectPilot;
		else
			return DLLHandled;
	}
	else
	{
		return PlayerDied(DeadObjectHandle, false);
	}
}

EjectKillRetCodes instantMission::ObjectSniped(int DeadObjectHandle, int KillersHandle)
{
	vrv::hitmarker::ObserveKill(DeadObjectHandle, KillersHandle);
	vrv::announcer::ObserveKill(DeadObjectHandle, KillersHandle, true);
	if(!IsPlayer(DeadObjectHandle))
	{
		// J.Random AI-controlled Object is toast
		return DLLHandled;
	}
	else
	{
		return PlayerDied(DeadObjectHandle, true);
	} // Player dead
}
