#include "PlayerRestore.h"
#include "VrvLog.h"

#include <stdio.h>
#include <string.h>

// A team's player has to be missing this many checks (seconds) in a row
// before the slot counts as left; a pilot respawn never takes that long.
static const int kMISSING_CHECKS = 2;

static void CopyName(int *Dest, const char *Source)
{
	char *out = reinterpret_cast<char *>(Dest);
	out[0] = '\0';
	if(Source != NULL)
		strncpy_s(out, 32, Source, _TRUNCATE);
}


PlayerRestore::PlayerRestore(void)
{
	Init(MODE_OFF);
}

void PlayerRestore::Init(int Mode)
{
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
	m_Mode = ((Mode == MODE_BY_NAME) || (Mode == MODE_BY_SLOT)) ? Mode : MODE_OFF;
}

void PlayerRestore::Note(int Team, Handle h, int Slot, int InvulnerableTicks)
{
	const int r = Index(Team, Slot);
	m_Ship[r] = h;
	m_Valid[r] = 1;

	Matrix m;
	GetPosition(h, m);
	memcpy(m_Matrix[r], &m, sizeof(m_Matrix[r]));
	m_Health[r] = GetHealth(h);
	m_Ammo[r] = GetAmmo(h);
	m_Score[r] = GetScore(h);
	m_Kills[r] = GetKills(h);
	m_Deaths[r] = GetDeaths(h);
	m_WeaponMask[r] = GetWeaponMask(h);
	m_Invulnerable[r] = InvulnerableTicks;

	char buf[64];
	buf[0] = '\0';
	GetObjInfo(h, Get_CFG, buf);
	CopyName(m_ODF[r], buf);
	CopyName(m_Pilot[r], IsPerson(h) ? "" : GetPilotClass(h));
	CopyName(m_Name[r], GetPlayerName(h));
	for(int w = 0; w < WEAPONS; ++w)
	{
		buf[0] = '\0';
		GetObjInfo(h, (ObjectInfoType)(Get_Weapon0Config + w), buf);
		CopyName(m_Weapon[r][w], buf);
		m_LocalAmmo[r][w] = GetCurLocalAmmo(h, w);
	}
}

void PlayerRestore::Execute(int TPS, const int *InvulnerableTicks)
{
	if(m_Mode == MODE_OFF)
		return;
	if(TPS <= 0)
		TPS = 10;
	if((++m_TurnCounter % TPS) != 0)
		return;

	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		const Handle h = GetPlayerHandle(t);
		const int live = Index(t, LIVE);
		if(h != 0)
		{
			Note(t, h, LIVE, (InvulnerableTicks != NULL) ? InvulnerableTicks[t] : 0);
			m_MissingChecks[t] = 0;
			continue;
		}
		if(!m_Valid[live] || (++m_MissingChecks[t] < kMISSING_CHECKS))
			continue;

		// The player left: the last note becomes the slot's record.
		const int saved = Index(t, SAVED);
		m_Ship[saved] = m_Ship[live];
		memcpy(m_Matrix[saved], m_Matrix[live], sizeof(m_Matrix[saved]));
		m_Health[saved] = m_Health[live];
		m_Ammo[saved] = m_Ammo[live];
		memcpy(m_LocalAmmo[saved], m_LocalAmmo[live], sizeof(m_LocalAmmo[saved]));
		m_Score[saved] = m_Score[live];
		m_Kills[saved] = m_Kills[live];
		m_Deaths[saved] = m_Deaths[live];
		m_WeaponMask[saved] = m_WeaponMask[live];
		m_Invulnerable[saved] = m_Invulnerable[live];
		memcpy(m_ODF[saved], m_ODF[live], sizeof(m_ODF[saved]));
		memcpy(m_Pilot[saved], m_Pilot[live], sizeof(m_Pilot[saved]));
		memcpy(m_Name[saved], m_Name[live], sizeof(m_Name[saved]));
		memcpy(m_Weapon[saved], m_Weapon[live], sizeof(m_Weapon[saved]));
		m_Valid[saved] = 1;
		m_Valid[live] = 0;
		VrvLog("Team %d: %s left in %s; kept for a rejoin", t, Text(m_Name[saved]), Text(m_ODF[saved]));
	}
}

Handle PlayerRestore::Restore(int Team, Handle NewShip, int &RestoredInvulnerableTicks)
{
	RestoredInvulnerableTicks = 0;
	if((m_Mode == MODE_OFF) || (Team < 1) || (Team >= MAX_TEAMS) || (NewShip == 0))
		return 0;

	int r = -1;
	if(m_Mode == MODE_BY_SLOT)
	{
		if(m_Valid[Index(Team, SAVED)])
			r = Index(Team, SAVED);
	}
	else
	{
		const char *name = GetPlayerName(NewShip);
		for(int t = 1; (name != NULL) && (name[0] != '\0') && (t < MAX_TEAMS); ++t)
		{
			const int s = Index(t, SAVED);
			if(m_Valid[s] && (_stricmp(Text(m_Name[s]), name) == 0))
			{
				r = s;
				break;
			}
		}
	}
	if((r < 0) || (Text(m_ODF[r])[0] == '\0') || !DoesODFExist(Text(m_ODF[r])))
		return 0;
	// The old ship, when it is still in the world on this team; else a new
	// one as it was.
	Handle ship = m_Ship[r];
	if((ship == 0) || !IsAround(ship) || IsPlayer(ship) || (GetTeamNum(ship) != Team))
	{
		Matrix m;
		memcpy(&m, m_Matrix[r], sizeof(m));
		ship = BuildObject(Text(m_ODF[r]), Team, m);
		if(ship == 0)
			return 0;
		if(m_Health[r] > 0.0f)
			SetCurHealth(ship, (long)(m_Health[r] * GetMaxHealth(ship)));
		SetCurAmmo(ship, (long)(m_Ammo[r] * GetMaxAmmo(ship)));
		if(Text(m_Pilot[r])[0] != '\0')
			SetPilotClass(ship, Text(m_Pilot[r]));
		for(int w = 0; w < WEAPONS; ++w)
			if(Text(m_Weapon[r][w])[0] != '\0')
				GiveWeapon(ship, w, Text(m_Weapon[r][w]));
		if(m_WeaponMask[r] != 0)
			SetWeaponMask(ship, m_WeaponMask[r]);
	}
	for(int w = 0; w < WEAPONS; ++w)
		SetCurLocalAmmo(ship, m_LocalAmmo[r][w], w);

	// Spawn can fail (for example with no available object/group capacity).
	// Consume the saved rejoin record only once a usable ship exists.
	m_Valid[r] = 0;
	SetAsUser(ship, Team);
	if(NewShip != ship)
		RemoveObject(NewShip);
	SetScore(ship, m_Score[r]);
	SetKills(ship, m_Kills[r]);
	SetDeaths(ship, m_Deaths[r]);
	RestoredInvulnerableTicks = m_Invulnerable[r];
	VrvLog("Team %d: restored %s in %s", Team, Text(m_Name[r]), Text(m_ODF[r]));
	return ship;
}


// --------------------------------------------------------------------------
// Load / save

bool PlayerRestore::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool PlayerRestore::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool PlayerRestore::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	return true;
}
