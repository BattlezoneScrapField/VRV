#include "UnitRadio.h"
#include "MapUtils.h"
#include "UnitOrders.h"
#include "VrvLog.h"

#include <AiCmds.h>

#include <string.h>

#include <vector>
#include <set>

static std::set<int> &RadioSelection()
{
	static std::set<int> selection;
	return selection;
}

void UnitRadio::ObserveSelection(const std::vector<Handle>& Units)
{
	RadioSelection().clear();
	for(Handle h:Units) if(h) RadioSelection().insert(h & 0xFFFFF);
}

static bool SelectedForRadio(Handle h)
{
	return IsNetworkOn() ? RadioSelection().count(h & 0xFFFFF)!=0 : IsSelected(h);
}

// A command change counts as the player's order when it happens before VRV's
// own orders on a unit the player currently has selected (or just deselected
// by issuing the order).
static const float kSELECTED_SECONDS = 0.6f;
// Minimum gap between two player order reports on the same unit (avoids squad echo).
static const float kREPORT_GAP_SECONDS = 0.4f;
// Minimum gap between Talkative auto-unit reports.
static const float kAUTO_GAP_SECONDS = 1.8f;
// Ignore factory rally rollout right after a unit is built.
static const float kSPAWN_GRACE_SECONDS = 2.0f;
// A Go To whose place moves this far is a new order.
static const float kNEW_PLACE = 5.0f;
// The section of VRV's ODF copies with the game's reports, and its keys in
// report order (GBD's ODF.md, [CraftClass] *Msg).
static const char *kRADIO_SECTION = "VrvRadio";
static const char *const kREPORT_KEY[] = { "goMsg", "goObjectMsg", "followMsg", "followMeMsg", "attackMsg", "repairMsg",
	"reloadMsg", "rescueMsg", "recycleMsg", "holdMsg", "user1Msg", "user2Msg", "otherMsg", "killedMsg" };

UnitRadio::UnitRadio(void)
{
	Init();
}

void UnitRadio::Init(void)
{
	memset(m_Type, 0, sizeof(m_Type));
	m_NumTypes = 0;
	memset(m_Unit, 0, sizeof(m_Unit));
	m_NumUnits = 0;
	m_Team = -1;
	m_RefreshTurn = 0;
	m_Sound = 0;
	m_SoundIs3D = false;
	m_LastReportTurn = -1000000;
	m_Spoke = false;
}

static bool NativeOrderRadio(Handle h)
{
	// These producers are outside New-AiOverrides' quiet craft classes.
	// Their native acknowledgements already play, including construction
	// start/upgrade and recycler deployment. Do not synthesize a second reply.
	char cls[64] = "";
	GetObjInfo(h, Get_GOClass, cls);
	return (_stricmp(cls, "CLASS_RECYCLER") == 0) || (_stricmp(cls, "CLASS_RECYCLERVEHICLE") == 0) ||
		(_stricmp(cls, "CLASS_RECYCLERVEHICLEH") == 0) || (_stricmp(cls, "CLASS_CONSTRUCTIONRIG") == 0) ||
		(_stricmp(cls, "CLASS_CONSTRUCTIONRIGT") == 0);
}

// The unit's ODF with its reports, read once per ODF. -1 when unknown.
int UnitRadio::TypeOf(Handle h)
{
	if(NativeOrderRadio(h)) return -1;
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg) || (cfg[0] == '\0'))
		return -1;
	CleanODFName(cfg);
	if(cfg[0] == '\0')
		return -1;
	for(int t = 0; t < m_NumTypes; ++t)
		if(_stricmp(m_Type[t].odf, cfg) == 0)
			return t;
	if(m_NumTypes >= MAX_TYPES)
		return -1;
	Type &T = m_Type[m_NumTypes];
	memset(&T, 0, sizeof(T));
	strcpy_s(T.odf, cfg);
	for(int r = 0; r < NUM_REPORTS; ++r)
	{
		char value[64] = "";
		if(GetODFStringInherited(cfg, kRADIO_SECTION, kREPORT_KEY[r], value, sizeof(value)) &&
			(value[0] != '\0') && (_stricmp(value, "vrv_quiet.wav") != 0) && (strlen(value) < WAV_SIZE))
		{
			strcpy_s(T.wav[r], value);
			T.radio = true;
		}
		else if(GetODFStringInherited(cfg, "CraftClass", kREPORT_KEY[r], value, sizeof(value)) &&
			(value[0] != '\0') && (_stricmp(value, "vrv_quiet.wav") != 0) && (strlen(value) < WAV_SIZE))
		{
			strcpy_s(T.wav[r], value);
			T.radio = true;
		}
	}
	return m_NumTypes++;
}

void UnitRadio::Remember(Unit &U, int Cmd, Handle Who, const Vector &Where)
{
	U.cmd = Cmd;
	U.who = Who;
	U.x = Where.x;
	U.z = Where.z;
}

// The local player's craft with VRV's radio: new ones are taken as they are,
// gone ones dropped.
void UnitRadio::Refresh(int Turn)
{
	const int team = GetLocalPlayerTeamNumber();
	if(team != m_Team)
	{
		m_NumUnits = 0;
		m_Team = team;
	}
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		count = 0;
	const Handle me = GetPlayerHandle(team);
	bool seen[MAX_UNITS] = { false };
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == me) || (GetTeamNum(h) != team) || !IsCraftButNotPerson(h) || !IsAlive2(h))
			continue;
		int u = 0;
		while((u < m_NumUnits) && (m_Unit[u].h != h))
			++u;
		if(u < m_NumUnits)
		{
			seen[u] = true;
			continue;
		}
		const int type = TypeOf(h);
		if((type < 0) || !m_Type[type].radio || (m_NumUnits >= MAX_UNITS))
			continue;
		Unit &U = m_Unit[m_NumUnits];
		memset(&U, 0, sizeof(U));
		U.h = h;
		U.type = type;
		U.selected = SelectedForRadio(h) ? Turn : -1;
		U.spawnTurn = (Turn <= 15) ? -1000 : Turn;
		U.reported = -1000000;
		Remember(U, GetCurrentCommand(h), GetCurrentWho(h), GetCurrentCommandWhere(h));
		U.playerCmd = -1;
		U.playerWho = 0;
		seen[m_NumUnits++] = true;
	}
	int kept = 0;
	for(int u = 0; u < m_NumUnits; ++u)
		if(seen[u])
			m_Unit[kept++] = m_Unit[u];
	m_NumUnits = kept;
}

bool UnitRadio::Changed(const Unit &U, int Cmd, Handle Who, const Vector &Where) const
{
	if((Cmd == CMD_SCAVENGE) && (U.cmd == CMD_SCAVENGE))
		return false;
	if((Cmd == CMD_HUNT) && (U.cmd == CMD_HUNT))
		return false;
	if((Cmd != U.cmd) || (Who != U.who))
		return true;
	if((Cmd == CMD_GO) && (Who == 0))
		return DistanceXZ(Where, Vector(U.x, 0.0f, U.z)) > kNEW_PLACE;
	return false;
}

int UnitRadio::ReportFor(const Unit &U, int Cmd, Handle Who) const
{
	const Type &T = m_Type[U.type];
	switch(Cmd)
	{
	case CMD_NONE:
		return R_NONE;
	case CMD_GO:
		return (Who != 0) ? R_GO_OBJECT : R_GO;
	case CMD_FOLLOW:
		return ((Who != 0) && (Who == GetPlayerHandle(m_Team))) ? R_FOLLOW_ME : R_FOLLOW;
	case CMD_ATTACK:
	case CMD_SERVICE:
		return R_ATTACK;
	case CMD_HUNT:
		if(T.wav[R_ATTACK][0] != '\0')
			return R_ATTACK;
		if(T.wav[R_USER1][0] != '\0')
			return R_USER1;
		return R_OTHER;
	case CMD_DEFEND:
		return (Who == 0) ? R_HOLD : R_FOLLOW;
	case CMD_GET_REPAIR:
		return R_REPAIR;
	case CMD_GET_RELOAD:
		return R_RELOAD;
	case CMD_RESCUE:
		return R_RESCUE;
	case CMD_RECYCLE:
		return R_RECYCLE;
	case CMD_STOP:
		return R_HOLD;
	case CMD_SCAVENGE:
		// A scavenger's ODF has no user1Msg, so R_USER1 fell back to the
		// generic otherMsg ("Whatever you say"); the original game answers
		// Scavenge with the Go line ("Yes sir").
		return R_GO;
	case CMD_DEPLOY:
		return R_USER1;
	case CMD_UNDEPLOY:
		return R_USER2;
	case CMD_UPGRADE:
	{
		char objClass[64] = "";
		GetObjInfo(U.h, Get_GOClass, objClass);
		if((_stricmp(objClass, "CLASS_CONSTRUCTIONRIG") == 0) ||
			(_stricmp(objClass, "CLASS_CONSTRUCTIONRIGT") == 0))
			return R_USER1; // Same acknowledgement as starting a construction job.
		return R_OTHER;
	}
	}
	return R_OTHER;
}

// The report's sound, with the game's fallbacks (ODF.md: followMeMsg is
// followMsg if not set, otherMsg stands in for the others). Kills have
// none. NULL: silent.
const char *UnitRadio::Wav(const Unit &U, int Report) const
{
	if((Report < 0) || (Report >= NUM_REPORTS))
		return NULL;
	const Type &T = m_Type[U.type];
	if(T.wav[Report][0] != '\0')
		return T.wav[Report];
	if(Report == R_KILLED)
		return NULL;
	if((Report == R_FOLLOW_ME) && (T.wav[R_FOLLOW][0] != '\0'))
		return T.wav[R_FOLLOW];
	if((Report == R_GO_OBJECT) && (T.wav[R_GO][0] != '\0'))
		return T.wav[R_GO];
	if((Report == R_RELOAD) && (T.wav[R_REPAIR][0] != '\0'))
		return T.wav[R_REPAIR];
	if(T.wav[R_OTHER][0] != '\0')
		return T.wav[R_OTHER];
	if(T.wav[R_FOLLOW][0] != '\0')
		return T.wav[R_FOLLOW];
	if(T.wav[R_GO][0] != '\0')
		return T.wav[R_GO];
	if(T.wav[R_ATTACK][0] != '\0')
		return T.wav[R_ATTACK];
	return NULL;
}

// Plays a unit report over the 2D radio (AudioMessage, audible in satellite
// view and anywhere on the map) with 3D fallback on the player's craft.
bool UnitRadio::Play(Handle h, const char *Wav, bool Interrupt)
{
	if((Wav == NULL) || (Wav[0] == '\0'))
		return false;
	char preserved[96]; sprintf_s(preserved,"vrv_voice_%s",Wav);
	if(DoesFileExist(preserved)) Wav=preserved;
	if(m_Sound != 0)
	{
		const bool playing = m_SoundIs3D ? IsAudioPlaying(m_Sound) : !IsAudioMessageDone(m_Sound);
		if(playing)
		{
			if(!Interrupt)
				return false;
			if(m_SoundIs3D)
				StopAudio(m_Sound);
			else
				StopAudioMessage(m_Sound);
		}
		m_Sound = 0;
	}
	m_Sound = AudioMessage(Wav);
	if(m_Sound != 0)
	{
		m_SoundIs3D = false;
		m_Spoke = true;
		return true;
	}
	const Handle me = GetPlayerHandle(m_Team);
	m_Sound = StartAudio3D(Wav, (me != 0) ? me : h, AUDIO_CAT_UNIT_DLG, false, false);
	m_SoundIs3D = (m_Sound != 0);
	m_Spoke = (m_Sound != 0);
	return m_Sound != 0;
}

void UnitRadio::BeforeOrders(int Turn, int TPS, const UnitOrders &Orders)
{
	if(IsNetworkOn() && GetCurWorld()!=0) return;
	const int tps = (TPS > 0) ? TPS : 10;
	m_Spoke = false;
	if(Turn >= m_RefreshTurn)
	{
		Refresh(Turn);
		m_RefreshTurn = Turn + 1;
	}
	const int selectedTurns = (int)(kSELECTED_SECONDS * tps);
	const int gapTurns = (int)(kREPORT_GAP_SECONDS * tps);
	const int spawnGraceTurns = (int)(kSPAWN_GRACE_SECONDS * tps);
	for(int u = 0; u < m_NumUnits; ++u)
	{
		Unit &U = m_Unit[u];
		if(!IsAround(U.h))
			continue;
		const bool selectedNow = SelectedForRadio(U.h);
		if(selectedNow)
			U.selected = Turn;
		// The target of a reported Attack is dead.
		if((U.attack != 0) && (U.cmd == CMD_ATTACK) && (U.who == U.attack) && !IsAlive2(U.attack))
		{
			if(!m_Spoke && !Orders.SilentHuntOrder(U.h,U.cmd,U.who) && (Orders.Talkative() || !Orders.IsAutonomousOrder(U.h, U.cmd, U.who)))
			{
				if(Play(U.h, Wav(U, R_KILLED), false))
					m_LastReportTurn = Turn;
			}
			U.attack = 0;
		}
		const int cmd = GetCurrentCommand(U.h);
		const Handle who = GetCurrentWho(U.h);
		const Vector where = GetCurrentCommandWhere(U.h);
		if(!Changed(U, cmd, who, where))
			continue;
		if(cmd != CMD_ATTACK)
			U.attack = 0;

		// Ignore the engine's internal Follow <-> Defend transition on the same target.
		const bool followDefendStep = (who != 0) && (who == U.who) &&
			(((cmd == CMD_DEFEND) && (U.cmd == CMD_FOLLOW)) || ((cmd == CMD_FOLLOW) && (U.cmd == CMD_DEFEND)));
		// Ignore initial factory rally rollout on a brand-new un-selected unit.
		const bool factoryRollout = ((Turn - U.spawnTurn) <= spawnGraceTurns) && (U.selected < 0) && (cmd == CMD_GO);
		const bool recentlySelected = (U.selected >= 0) && ((Turn - U.selected) <= selectedTurns);
		const bool autoOrder = Orders.IsAutonomousOrder(U.h, cmd, who);
		// A selected unit whose native AI auto-engaged an enemy (the player did not issue an
		// Attack order, which closes the command menu and deselects the unit) stays quiet.
		const bool nativeAutoEngage = selectedNow && (cmd == CMD_ATTACK) &&
			((U.cmd == CMD_NONE) || (U.cmd == CMD_HUNT) || (U.cmd == CMD_DEFEND) || (U.cmd == CMD_FOLLOW) || (U.cmd == CMD_DEPLOY));

		if((cmd != CMD_NONE) && !followDefendStep && !factoryRollout && recentlySelected && !autoOrder && !nativeAutoEngage)
		{
			U.playerCmd = cmd;
			U.playerWho = who;
			if(cmd == CMD_ATTACK)
				U.attack = who;
			if(!m_Spoke && ((Turn - U.reported) >= gapTurns) && ((Turn - m_LastReportTurn) >= 2))
			{
				const int report = ReportFor(U, cmd, who);
				const char *wav = Wav(U, report);
				if(Play(U.h, wav, true))
				{
					U.reported = Turn;
					m_LastReportTurn = Turn;
					VrvLog("Radio: unit %d (%s) took order %d from the player: %s", U.h, m_Type[U.type].odf, cmd, wav);
				}
			}
		}
		if(!selectedNow)
			U.selected = -1;
		Remember(U, cmd, who, where);
	}
}

void UnitRadio::AfterOrders(int Turn, int TPS, const UnitOrders &Orders)
{
	if(IsNetworkOn() && GetCurWorld()!=0) return;
	const int tps = (TPS > 0) ? TPS : 10;
	const int selectedTurns = (int)(kSELECTED_SECONDS * tps);
	const int autoGapTurns = (int)(kAUTO_GAP_SECONDS * tps);
	const bool talkative = Orders.Talkative();
	const bool shift4 = Orders.Shift4JustPressed();
	for(int u = 0; u < m_NumUnits; ++u)
	{
		Unit &U = m_Unit[u];
		if(!IsAround(U.h))
			continue;
		const bool selectedNow = SelectedForRadio(U.h);
		if(selectedNow)
			U.selected = Turn;
		const int cmd = GetCurrentCommand(U.h);
		const Handle who = GetCurrentWho(U.h);
		const Vector where = GetCurrentCommandWhere(U.h);
		if(!Changed(U, cmd, who, where))
			continue;
		if(cmd != CMD_NONE)
		{
			// Only an actual Shift+4 press on a selected unit reports as a hotkey order.
			const bool playerHotkey = shift4 && !m_Spoke && (U.selected >= 0) && ((Turn - U.selected) <= selectedTurns) &&
				((Turn - U.reported) >= tps) && ((Turn - m_LastReportTurn) >= tps);
			if(playerHotkey)
			{
				const char *wav = Wav(U, ReportFor(U, cmd, who));
				if(Play(U.h, wav, true))
				{
					U.reported = Turn;
					m_LastReportTurn = Turn;
					VrvLog("Radio: unit %d (%s) took Shift+4 Defend from the player: %s", U.h, m_Type[U.type].odf, wav);
				}
			}
			else if(talkative && !Orders.SilentHuntOrder(U.h,cmd,who))
			{
				U.attack = (cmd == CMD_ATTACK) ? who : 0;
				if(!m_Spoke && ((Turn - m_LastReportTurn) >= autoGapTurns))
				{
					if(Play(U.h, Wav(U, ReportFor(U, cmd, who)), false))
						m_LastReportTurn = Turn;
				}
			}
			else
			{
				U.attack = 0;
			}
		}
		if(!selectedNow)
			U.selected = -1;
		Remember(U, cmd, who, where);
	}
}
