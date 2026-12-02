#include "HoverAces.h"
#include "HostPolicy.h"
#include "VrvLog.h"
#include "VrvPreferences.h"
#include "NativeHover.h"
#include "EnginePhysics.h"
#include "RetreatBoost.h"
#include <AiCmds.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <cmath>

// The settings in the order of their variables: Instant Action page 2 uses
// options.instant.bool<kFIRST_INSTANT_BOOL + NUM_OPTIONS * group + option>
// (the shell's bool slots are integer variables; the page widens their
// ranges), multiplayer network.session.ivar<kFIRST_NETVAR + option> for
// ENEMY and kALLY_NETVAR (on, chance) for ALLY. Keep them, and the ranges,
// equal to $HoverOptions in tools/New-InstantPages.ps1 and the defaults in
// tools/New-SkirmishMaps.ps1.
enum
{
	OPT_ON,
	OPT_CHANCE,
	OPT_HEIGHT,
	OPT_BOB,
	OPT_HOVER,
	OPT_REST,
	OPT_RANGE,
	OPT_LIFT,
	NUM_OPTIONS
};
static const struct { int Min, Max, Default; } kOPTION[NUM_OPTIONS] = {
	{ 0, 1, 1 },      // on
	{ 0, 100, 30 },   // chance, percent (the Flying preset's)
	{ 4, 30, 12 },    // height, metres
	{ 0, 6, 2 },      // bob, metres
	{ 2, 60, 11 },    // air time, seconds
	{ 0, 30, 4 },     // rest, seconds
	{ 50, 500, 220 }, // range, metres
	{ 2, 12, 6 },     // lift, metres per second
};
static const int kFIRST_INSTANT_BOOL = 4;
static const int kFIRST_NETVAR = 105;
// ALLY in multiplayer: on (1 = off) and chance; its other settings are
// ENEMY's. Only these two netvars next to ENEMY's are free.
static const int kALLY_NETVAR[2] = { 113, 114 };
static const char *kGROUP_NAME[HoverAces::NUM_GROUPS] = { "enemy", "ally" };
static_assert(NUM_OPTIONS == HoverAces::NUM_SETTINGS, "HoverAces::NUM_SETTINGS must count the options");

// One bob (up and down) takes this long.
static const int kBOB_SECONDS = 8;
// Fastest sink, as a share of the fastest climb.
static const float kSINK_SHARE = 0.67f;
// Vertical speed toward the wanted height, per metre off.
static const float kLIFT_GAIN = 1.5f;
// Share of the gap to that speed closed every turn.
static const float kLIFT_BLEND = 0.3f;
// Never aim lower than this over the ground.
static const float kMIN_HEIGHT = 1.0f;
// HVA5 saves suspension ownership; HVA4 added landing ownership.
static const int kSAVE_TAG3 = 0x33415648;
static const int kSAVE_TAG4 = 0x34415648;
static const int kSAVE_TAG = 0x35415648;
// The rhythm offset of a craft (turns), from its roll.
static const int kOFFSET_SPREAD = 997;

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

// Aces bank through native angular velocity rather than teleporting their
// matrices. Read the AI's controls; preserve its yaw rate and all controls.
// No extra controller history is needed for save/load or lockstep joins.
static void ApplyHoverAttitude(Handle h, float Climb, float MaxClimb, int TPS)
{
	if(TPS<=0) return;
	Matrix pose; GetPosition(h,pose);
	const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
	if(!(length>0.1f) || !std::isfinite(length) || !std::isfinite(pose.front.y) ||
		!std::isfinite(pose.right.y) || !std::isfinite(pose.up.y)) return;
	const float fx=pose.front.x/length, fz=pose.front.z/length;
	const float rx=fz, rz=-fx;
	const VehicleControls controls=GetControls(h);
	const float rise=(MaxClimb>0) ? Climb/MaxClimb : 0;
	float pitchWanted=0.12f*controls.pitch+0.08f*rise-0.05f*controls.braccel;
	float bankWanted=-0.18f*(controls.strafe+0.35f*controls.steer);
	if(!std::isfinite(pitchWanted) || !std::isfinite(bankWanted)) return;
	if(pitchWanted>0.17f) pitchWanted=0.17f;
	if(pitchWanted< -0.17f) pitchWanted=-0.17f;
	if(bankWanted>0.22f) bankWanted=0.22f;
	if(bankWanted< -0.22f) bankWanted=-0.22f;
	float nose=pose.front.y;
	if(nose>1) nose=1; if(nose< -1) nose=-1;
	const float pitch=asinf(nose), bank=atan2f(pose.right.y,pose.up.y);
	Vector omega=GetOmega(h);
	if(!std::isfinite(omega.x) || !std::isfinite(omega.y) || !std::isfinite(omega.z)) return;
	const float blend=1.0f-powf(0.85f,10.0f/(float)TPS);
	float pitchRate=-(omega.x*rx+omega.z*rz), bankRate=omega.x*fx+omega.z*fz;
	pitchRate+=(1.8f*(pitchWanted-pitch)-pitchRate)*blend;
	bankRate+=(1.8f*(bankWanted-bank)-bankRate)*blend;
	const float tiltRate=sqrtf(pitchRate*pitchRate+bankRate*bankRate);
	if(tiltRate>0.35f) { pitchRate*=0.35f/tiltRate; bankRate*=0.35f/tiltRate; }
	omega.x=-pitchRate*rx+bankRate*fx;
	omega.z=-pitchRate*rz+bankRate*fz;
	SetOmega(h,omega);
}

static int &Field(HoverAces::Settings &s, int Option)
{
	switch(Option)
	{
	case OPT_ON: return s.On;
	case OPT_CHANCE: return s.Chance;
	case OPT_HEIGHT: return s.Height;
	case OPT_BOB: return s.Bob;
	case OPT_HOVER: return s.HoverSeconds;
	case OPT_REST: return s.RestSeconds;
	case OPT_RANGE: return s.Range;
	default: return s.Lift;
	}
}

static int ClampOption(int Option, int Value)
{
	if(Value < kOPTION[Option].Min)
		return kOPTION[Option].Min;
	if(Value > kOPTION[Option].Max)
		return kOPTION[Option].Max;
	return Value;
}

void HoverAces::Defaults(Settings &s)
{
	for(int i = 0; i < NUM_OPTIONS; ++i)
		Field(s, i) = kOPTION[i].Default;
}

static int FirstInstantBool(int Group)
{
	return kFIRST_INSTANT_BOOL + NUM_OPTIONS * ((Group == HoverAces::ALLY) ? 1 : 0);
}

static void ReadInstantOptions(int Group, int *Value)
{
	const int first = FirstInstantBool(Group);
	for(int i = 0; i < NUM_OPTIONS; ++i)
	{
		char varName[64];
		sprintf_s(varName, "options.instant.bool%d", first + i);
		Value[i] = IFace_GetInteger(varName);
	}
}

void HoverAces::FromInstantOptions(int Group, Settings &s)
{
	const int first = FirstInstantBool(Group);
	int value[NUM_OPTIONS];
	ReadInstantOptions(Group, value);
	// The page and the map .inf only make values within the ranges. Anything
	// else was never set by them (a game started from the command line gets
	// what the profile held): use the defaults.
	for(int i = 0; i < NUM_OPTIONS; ++i)
	{
		if((value[i] < kOPTION[i].Min) || (value[i] > kOPTION[i].Max))
		{
			VrvLog("Hover aces (%s): page values not set (bool%d = %d), defaults", kGROUP_NAME[(Group == ALLY) ? 1 : 0], first + i, value[i]);
			Defaults(s);
			return;
		}
	}
	for(int i = 0; i < NUM_OPTIONS; ++i)
		Field(s, i) = value[i];
}

void HoverAces::FromNetVars(int Group, Settings &s)
{
	Defaults(s);
	for(int i = 0; i < NUM_OPTIONS; ++i)
	{
		int netVar = kFIRST_NETVAR + i;
		if((Group == ALLY) && (i <= OPT_CHANCE))
			netVar = kALLY_NETVAR[i];
		char varName[64];
		sprintf_s(varName, "network.session.ivar%d", netVar);
		const int value = GetVarItemInt(varName);
		if(value <= 0)
			continue;
		// The on netvar switches the aces off with 1; the others are values.
		Field(s, i) = (i == OPT_ON) ? ((value == 1) ? 0 : 1) : ClampOption(i, value);
	}
}

HoverAces::HoverAces(void) : m_PollPrimed(false)
{
	Init();
}

HoverAces::~HoverAces(void)
{
	vrv::hover::ForgetPrediction(this);
	if(m_PollPrimed && !IsNetworkOn())
		VrvPreferences::Changed(m_PreferencesSeen, VrvPreferences::ORDERS, VrvPreferences::COUNT);
}

void HoverAces::Init(void)
{
	vrv::hover::ForgetPrediction(this);
	memset(m_PredictionReady,0,sizeof(m_PredictionReady));
	for(auto& world:m_NativePrediction) for(auto& plan:world) plan=NativePrediction{};
	m_PredictionTurn=m_PredictionOffset=0;m_PredictionTPS=10;
	static_assert(_countof(m_PreferencesSeen)==VrvPreferences::COUNT,"Hover preference history must fit every setting");
	if(m_PollPrimed && !IsNetworkOn())
		VrvPreferences::Changed(m_PreferencesSeen, VrvPreferences::ORDERS, VrvPreferences::COUNT);
	for(int g = 0; g < NUM_GROUPS; ++g)
		Defaults(m_Settings[g]);
	memset(m_SettingsAnnounced, 0, sizeof(m_SettingsAnnounced));
	m_NumCraft = 0;
	memset(m_Handle, 0, sizeof(m_Handle));
	memset(m_Roll, 0, sizeof(m_Roll));
	memset(m_Engaged, 0, sizeof(m_Engaged));
	memset(m_Landed, 0, sizeof(m_Landed));
	memset(m_NativeBase, 0, sizeof(m_NativeBase));
	memset(m_NativeOwned, 0, sizeof(m_NativeOwned));
	memset(m_Announced, 0, sizeof(m_Announced));
	memset(m_PositionSeen, 0, sizeof(m_PositionSeen));
	m_PollTurn = 0;
	m_PollPrimed = false;
	m_LoadedSettings = false;
	VrvPreferences::Defaults(m_PreferencesSeen);
	memset(m_Seen, 0, sizeof(m_Seen));
}

void HoverAces::SetSettings(int Group, const Settings &s)
{
	if((Group < 0) || (Group >= NUM_GROUPS))
		return;
	Settings S = s;
	bool changed = false;
	for(int i = 0; i < NUM_OPTIONS; ++i)
	{
		Field(S, i) = ClampOption(i, Field(S, i));
		changed = changed || Field(S, i) != Field(m_Settings[Group], i);
	}
	m_Settings[Group] = S;
	// Shared network rules are applied every turn. Announce the initial
	// settings and real changes without opening the log twice per turn.
	if(!changed && m_SettingsAnnounced[Group])
		return;
	m_SettingsAnnounced[Group] = true;
	if(!S.On)
	{
		VrvLog("Hover aces (%s): off", kGROUP_NAME[Group]);
		return;
	}
	VrvLog("Hover aces (%s): %d%% of hover craft, %d m +-%d, %d s up / %d s down, enemy within %d m, lift %d m/s",
		kGROUP_NAME[Group], S.Chance, S.Height, S.Bob, S.HoverSeconds, S.RestSeconds, S.Range, S.Lift);
}

void HoverAces::AddObject(Handle h, const char *ObjClass, const char *ODFName, int Group)
{
	if((Group < 0) || (Group >= NUM_GROUPS))
		return;
	// T-772: Cerberi craft inherit VSR Hover 1.2 physics like the other races:
	// accept their cv* vehicles even when the engine class name differs.
	const bool cerberi = ODFName && ODFName[0] == 'c' && ODFName[1] == 'v' && !IsBuilding(h);
	if(!cerberi && !IsClass(ObjClass, "CLASS_WINGMAN") && !IsClass(ObjClass, "CLASS_HOVER") && !IsClass(ObjClass, "CLASS_MORPHTANK"))
		return;
	if(strstr(ODFName, "mbike") != NULL)
		return; // VSR keeps mortar bikes out of its hover physics
	bool isAssault = false;
	if(GetODFBool(ODFName, "GameObjectClass", "isAssault", &isAssault) && isAssault)
		return; // Heavy assault units never hover like aces
	if(strstr(ODFName, "arch") != NULL || strstr(ODFName, "lancer") != NULL)
		return;
	for(int a = 0; a < m_NumCraft; ++a)
		if(m_Handle[a] == h)
			return;

	// One synced random number per hover craft, whatever the settings: the
	// same draw on every machine, and a later chance applies to it too.
	const float r = GetRandomFloat(1.0f);

	int a = 0;
	while((a < m_NumCraft) && (m_Handle[a] != 0))
		++a;
	if(a >= MAX_CRAFT)
		return;
	if(a == m_NumCraft)
		++m_NumCraft;
	m_Handle[a] = h;
	m_Roll[a] = r;
	m_Engaged[a] = false;
	m_Landed[a] = false;
	m_NativeBase[a] = 0;
	m_NativeOwned[a] = false;
	m_PredictionReady[a] = false;
	m_Announced[a] = false;
	m_PositionSeen[a] = false;
	const Settings &S = m_Settings[Group];
	if(S.On && ((r * 100.0f) < (float)S.Chance))
		VrvLog("Hover ace (%s): team %d %s (%d)", kGROUP_NAME[Group], GetTeamNum(h), ODFName, h);
}

void HoverAces::Execute(int Turn, int TPS, const int *TeamGroup)
{
	vrv::hover::jetProtected.clear();
	if(m_NumCraft == 0)
		return;
	if(TPS <= 0)
		TPS = 10;
	if(IsNetworkOn()) {
		m_PredictionTurn=Turn;m_PredictionTPS=TPS;
		for(int team=0;team<MAX_TEAMS;++team) m_PredictionGroup[team]=TeamGroup[team];
		vrv::hover::RegisterPrediction(this,
			[](void* owner,int world,int turn) {static_cast<HoverAces*>(owner)->PredictNative(world,turn);},
			[](void* owner,int sequence,int world) {static_cast<HoverAces*>(owner)->CopyNativePrediction(sequence,world);});
	}

	// Craft whose roll is over every side's chance are not aces now: no
	// engine calls for them, only the once-a-second sweep of dead craft.
	float maxChance = 0.0f;
	for(int g = 0; g < NUM_GROUPS; ++g)
		if(m_Settings[g].On && ((float)m_Settings[g].Chance > maxChance))
			maxChance = (float)m_Settings[g].Chance;
	const bool sweep = (Turn % TPS) == 0;

	const int bob = kBOB_SECONDS * TPS;
	for(int a = 0; a < m_NumCraft; ++a)
	{
		const Handle h = m_Handle[a];
		if(h == 0)
			continue;
		const bool candidate = (m_Roll[a] * 100.0f) < maxChance;
		if(!candidate && !sweep && !m_NativeOwned[a])
			continue;
		if(!IsAround(h) || !IsAlive2(h))
		{
			m_Handle[a] = 0;
			m_NativeOwned[a] = false;
			continue;
		}
		float* nativeAltitude=IsNetworkOn()?vrv::physics::HoverAltitude(h):nullptr;
		m_PredictionReady[a]=nativeAltitude!=nullptr;
		if(nativeAltitude) m_PredictionBase[a]=m_NativeOwned[a]?m_NativeBase[a]:*nativeAltitude;
		const auto releaseNative=[&]() {
			vrv::hover::Step(nativeAltitude,m_NativeBase[a],m_NativeOwned[a],false,false,0,0,0,TPS);
		};
		if(!candidate)
		{ releaseNative(); continue; }
		// The settings of the side it is on now (a sniped craft changes
		// sides); a craft a player flies is left alone.
		const int team = GetTeamNum(h);
		m_PredictionTeam[a]=team;
		const int group = ((team > 0) && (team < MAX_TEAMS)) ? TeamGroup[team] : NO_GROUP;
		if((group < 0) || (group >= NUM_GROUPS))
		{ releaseNative(); continue; }
		const Settings &S = m_Settings[group];
		if(!S.On || ((m_Roll[a] * 100.0f) >= (float)S.Chance) || IsPlayer(h))
		{ releaseNative(); continue; }
		vrv::hover::jetProtected.insert(h&0xfffff);
		const int hover = S.HoverSeconds * TPS;
		const int cycle = hover + S.RestSeconds * TPS;
		const float maxClimb = (float)S.Lift;
		const float maxSink = maxClimb * kSINK_SHARE;
		const int t = Turn + ((int)(m_Roll[a] * 99700.0f) % kOFFSET_SPREAD);
		if((t % TPS) == 0)
			m_Engaged[a] = (GetNearestEnemy(h, true, true, (float)S.Range) != 0);
		if(IsDeployed(h))
		{ releaseNative(); continue; }
		const int cmd = GetCurrentCommand(h);
		const bool retreating = vrv::retreatboost::IsManagedRetreat(h) || (cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD);
		const bool lifting = !retreating && m_Engaged[a] && ((t % cycle) < hover);
		const int p = t % bob;
		const float wave = cosf(6.28318530718f * (float)p / (float)bob);
		float wanted = lifting ? (float)S.Height + (float)S.Bob * wave : 2.5f;
		if(vrv::hover::Step(nativeAltitude,m_NativeBase[a],m_NativeOwned[a],true,lifting,wanted,maxClimb,maxSink,TPS))
		{
			if(!m_Announced[a] && lifting) {
				m_Announced[a]=true;
				VrvLog("Hover ace: unit %d uses native predicted suspension",h);
			}
			continue;
		}

		Vector pos;
		GetPosition(h, pos);
		const Vector previous = m_PositionSeen[a] ? m_LastPosition[a] : pos;
		m_LastPosition[a] = pos;
		m_PositionSeen[a] = true;
		const float ground = TerrainFindFloor(pos.x, pos.z);
		Vector vel = GetVelocity(h);
		// Hand landing to native suspension once per rest phase, with room to
		// absorb the descent. A native bounce must not restart downward assist.
		if(lifting) m_Landed[a]=false;
		else
		{
			if(pos.y-ground<=6.0f || (pos.y-ground<=10.0f && vel.y>=0.0f)) m_Landed[a]=true;
			if(m_Landed[a]) continue;
		}
		if(wanted < kMIN_HEIGHT)
			wanted = kMIN_HEIGHT;
		float climb = (wanted - (pos.y - ground)) * kLIFT_GAIN;
		if(climb > maxClimb)
			climb = maxClimb;
		if(climb < -maxSink)
			climb = -maxSink;
		const float blend = 1.0f-powf(1.0f-kLIFT_BLEND,10.0f/(float)TPS);
		vel.y += (climb - vel.y) * blend;
		if(!lifting)
		{
			// Brake before native suspension takes over, rather than handing it
			// a fast downward impact which would itself create a visible bounce.
			float landingSpeed=(pos.y-ground-4.0f)*0.75f;
			if(landingSpeed<1.5f) landingSpeed=1.5f;
			if(landingSpeed>maxSink) landingSpeed=maxSink;
			if(vel.y < -landingSpeed) vel.y=-landingSpeed;
		}
		SetVelocity(h, vel);
		// Leave ground clearance and landing recovery to native suspension.
		if(lifting && pos.y-ground>6.0f) ApplyHoverAttitude(h,climb,maxClimb,TPS);
		// Preserve distinct interpolation endpoints after the scripted velocity
		// change. Never move the true position or feed display history into AI.
		const float dx=pos.x-previous.x, dy=pos.y-previous.y, dz=pos.z-previous.z;
		if(IsNetworkOn() && dx*dx+dy*dy+dz*dz < 100.0f*100.0f)
			SetInterpolablePosition(h, &previous, &pos);
		if(!m_Announced[a])
		{
			m_Announced[a] = true;
			VrvLog("Hover ace: unit %d hovers (%.0f m up)", h, pos.y - ground);
		}
	}
	while((m_NumCraft > 0) && (m_Handle[m_NumCraft - 1] == 0))
		--m_NumCraft;
}

void HoverAces::PredictNative(int World, int NativeTurn)
{
	if(World==0) {m_PredictionOffset=m_PredictionTurn-NativeTurn;return;}
	if(World<1 || World>2) return;
	const bool policyOn=vrv::hostpolicy::SessionEffective(vrv::hostpolicy::HoverAces);
	for(const auto& plan:m_NativePrediction[World-1]) {
		if(!plan.sequence || plan.tps<=0) continue;
		const int TPS=plan.tps,Turn=NativeTurn+plan.offset;
		const Handle h=GetHandle(plan.sequence);
		if(!h || (h&0xfffff)!=plan.sequence || !IsAround(h) || !IsAlive2(h)) continue;
		float* altitude=vrv::physics::HoverAltitude(h);
		if(!altitude) continue;
		float base=plan.base;bool owned=true;
		if(!policyOn || IsPlayer(h) || IsDeployed(h)) {
			vrv::hover::Step(altitude,base,owned,false,false,0,0,0,TPS);continue;
		}
		const Settings& S=plan.settings;
		const int hover=S.HoverSeconds*TPS,cycle=hover+S.RestSeconds*TPS;
		if(cycle<=0) continue;
		const int t=Turn+(static_cast<int>(plan.roll*99700.0f)%kOFFSET_SPREAD);
		const int cmd=GetCurrentCommand(h);
		const bool retreating=vrv::retreatboost::IsManagedRetreat(h) || (cmd==CMD_GET_REPAIR) || (cmd==CMD_GET_RELOAD);
		const bool lifting=!retreating && plan.engaged && (t%cycle)<hover;
		const int bob=kBOB_SECONDS*TPS;
		const float wave=cosf(6.28318530718f*static_cast<float>(t%bob)/static_cast<float>(bob));
		const float wanted=lifting?static_cast<float>(S.Height)+static_cast<float>(S.Bob)*wave:base;
		vrv::hover::Step(altitude,base,owned,plan.enabled,lifting,wanted,static_cast<float>(S.Lift),S.Lift*kSINK_SHARE,TPS);
	}
}

void HoverAces::CopyNativePrediction(int Sequence, int World)
{
	if(World<1 || World>2) return;
	const bool policyOn=vrv::hostpolicy::SessionEffective(vrv::hostpolicy::HoverAces);
	for(int a=0;a<m_NumCraft;++a) {
		if(!m_Handle[a] || (m_Handle[a]&0xfffff)!=Sequence || !m_PredictionReady[a]) continue;
		NativePrediction plan;
		plan.sequence=Sequence;plan.tps=m_PredictionTPS;plan.offset=m_PredictionOffset;
		plan.base=m_PredictionBase[a];plan.roll=m_Roll[a];plan.engaged=m_Engaged[a];
		const int team=m_PredictionTeam[a];
		const int group=team>0 && team<MAX_TEAMS?m_PredictionGroup[team]:NO_GROUP;
		if(group>=0 && group<NUM_GROUPS) {
			plan.settings=m_Settings[group];
			plan.enabled=policyOn && plan.settings.On && plan.roll*100.0f<plan.settings.Chance;
		}
		// The plan is pinned to this world's native snapshot. Later world-zero
		// settings/engagement changes must not leak backward into its catch-up.
		m_NativePrediction[World-1][a]=plan;
		return;
	}
}

// The menu shows the game's settings: they go into the menu's variables
// (a game loaded from the main menu, or started from the command line, finds
// them unset or another game's), and only what changes after that counts.
void HoverAces::PrimeInstantOptions(void)
{
	if(!m_PollPrimed && !m_LoadedSettings && !IsNetworkOn())
	{
		int profile[VrvPreferences::COUNT];
		if(VrvPreferences::Load(profile))
		{
			VrvPreferences::Apply(profile, VrvPreferences::ORDERS, VrvPreferences::COUNT,true);
			for(int g = 0; g < NUM_GROUPS; ++g)
			{
				Settings settings;
				FromInstantOptions(g, settings);
				SetSettings(g, settings);
			}
		}
	}
	for(int g = 0; g < NUM_GROUPS; ++g)
	{
		const int first = FirstInstantBool(g);
		for(int i = 0; i < NUM_OPTIONS; ++i)
		{
			char varName[64];
			sprintf_s(varName, "options.instant.bool%d", first + i);
			const int value = Field(m_Settings[g], i);
			IFace_SetInteger(varName, value);
			m_Seen[g][i] = value;
		}
	}
	m_PollPrimed = true;
	if(!IsNetworkOn())
		VrvPreferences::Capture(m_PreferencesSeen, VrvPreferences::ORDERS, VrvPreferences::COUNT);
	VrvLog("Hover aces: the menu shows enemy %s %d%%, ally %s %d%%",
		m_Settings[ENEMY].On ? "on" : "off", m_Settings[ENEMY].Chance, m_Settings[ALLY].On ? "on" : "off", m_Settings[ALLY].Chance);
}

void HoverAces::PollInstantOptions(int TPS)
{
	if(TPS <= 0)
		TPS = 10;
	if((++m_PollTurn % TPS) != 0)
		return;
	if(!m_PollPrimed)
	{
		PrimeInstantOptions();
		return;
	}
	for(int g = 0; g < NUM_GROUPS; ++g)
	{
		int value[NUM_OPTIONS];
		ReadInstantOptions(g, value);
		// A value outside its range was never the player's (seen in play:
		// every Advanced slider at 1, knobs off their tracks): the menu gets
		// the setting in force back, and nothing is taken from it.
		const int first = FirstInstantBool(g);
		for(int i = 0; i < NUM_OPTIONS; ++i)
		{
			if((value[i] >= kOPTION[i].Min) && (value[i] <= kOPTION[i].Max))
				continue;
			char varName[64];
			sprintf_s(varName, "options.instant.bool%d", first + i);
			VrvLog("Hover aces (%s): bool%d = %d is out of range, the menu shows %d again", kGROUP_NAME[(g == ALLY) ? 1 : 0],
				first + i, value[i], Field(m_Settings[g], i));
			value[i] = Field(m_Settings[g], i);
			IFace_SetInteger(varName, value[i]);
		}
		if(memcmp(value, m_Seen[g], sizeof(value)) == 0)
			continue;
		// Each value the menu changed, within its range, on top of the
		// settings in force.
		Settings s = m_Settings[g];
		int taken = 0;
		for(int i = 0; i < NUM_OPTIONS; ++i)
		{
			if((value[i] == m_Seen[g][i]) || (value[i] < kOPTION[i].Min) || (value[i] > kOPTION[i].Max))
				continue;
			Field(s, i) = value[i];
			++taken;
		}
		memcpy(m_Seen[g], value, sizeof(value));
		if(taken == 0)
			continue;
		VrvLog("Hover aces (%s): %d value(s) changed in the menu", kGROUP_NAME[g], taken);
		SetSettings(g, s);
	}
	if(!IsNetworkOn())
		VrvPreferences::Changed(m_PreferencesSeen, VrvPreferences::ORDERS, VrvPreferences::COUNT);
}


// --------------------------------------------------------------------------
// Load / save: the settings, then the aces.

bool HoverAces::Save(bool missionSave)
{
	if(missionSave)
		return true;
	if(!IsNetworkOn() && m_PollPrimed)
		PollInstantOptions(1); // Include edits made while the Escape menu paused play.
	int head[2 + NUM_GROUPS * NUM_OPTIONS];
	head[0] = kSAVE_TAG;
	head[1] = m_NumCraft;
	for(int g = 0; g < NUM_GROUPS; ++g)
		for(int i = 0; i < NUM_OPTIONS; ++i)
			head[2 + NUM_OPTIONS * g + i] = Field(m_Settings[g], i);
	bool ret = Write(head, 2 + NUM_GROUPS * NUM_OPTIONS);
	if(m_NumCraft > 0)
	{
		ret = ret && Write(m_Handle, m_NumCraft);
		ret = ret && Write(m_Roll, m_NumCraft);
		ret = ret && Write(m_Engaged, m_NumCraft);
		ret = ret && Write(m_Landed, m_NumCraft);
		ret = ret && Write(m_NativeBase, m_NumCraft);
		ret = ret && Write(m_NativeOwned, m_NumCraft);
	}
	return ret;
}

bool HoverAces::Load(bool missionSave)
{
	Init();
	if(missionSave)
		return true;
	int head[2 + NUM_GROUPS * NUM_OPTIONS];
	memset(head, 0, sizeof(head));
	if(!Read(head, 2 + NUM_GROUPS * NUM_OPTIONS) || (head[0] != kSAVE_TAG && head[0] != kSAVE_TAG4 && head[0] != kSAVE_TAG3) || (head[1] < 0) || (head[1] > MAX_CRAFT))
	{
		// A save from before hover aces had settings: no aces in it.
		VrvLog("Hover aces: none saved in this game");
		return true;
	}
	for(int g = 0; g < NUM_GROUPS; ++g)
	{
		Settings s;
		for(int i = 0; i < NUM_OPTIONS; ++i)
			Field(s, i) = head[2 + NUM_OPTIONS * g + i];
		SetSettings(g, s);
	}
	m_NumCraft = head[1];
	bool ret = true;
	if(m_NumCraft > 0)
	{
		ret = ret && Read(m_Handle, m_NumCraft);
		ret = ret && Read(m_Roll, m_NumCraft);
		ret = ret && Read(m_Engaged, m_NumCraft);
		if(head[0]!=kSAVE_TAG3) ret = ret && Read(m_Landed, m_NumCraft);
		if(head[0]==kSAVE_TAG) {
			ret = ret && Read(m_NativeBase, m_NumCraft);
			ret = ret && Read(m_NativeOwned, m_NumCraft);
		}
	}
	if(!ret)
		Init();
	else
		m_LoadedSettings = true;
	for(int a = 0; a < m_NumCraft; ++a)
	{
		if(!(m_Roll[a] >= 0.0f) || (m_Roll[a] >= 1.0f))
			m_Roll[a] = 0.999f;
		if(!std::isfinite(m_NativeBase[a]) || m_NativeBase[a]<0 || m_NativeBase[a]>1000) {
			Init(); return false;
		}
	}
	return ret;
}

bool HoverAces::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	if(m_NumCraft > 0)
		ConvertHandles(m_Handle, m_NumCraft);
	return true;
}
