#include "Portals.h"
#include "WorldObjectIndex.h"
#include "VrvLog.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Push given to AI ships leaving a portal with ExitKickAI, in m/s.
static const float kKICK_SPEED = 15.0f;
// An AI order that ends this far beyond the entrance's range still counts
// as an order into the portal (VSR: collision radius + 25 m).
static const float kGOTO_TOLERANCE = 25.0f;

static const char *kEffectKeys[3] = { "PortalEffectIn", "PortalEffectOut", "PortalEffectVehicle" };

// Shared object sequence first, local handle bits last: equal-distance portals
// and random candidate order must not follow a peer's registration order.
static bool PortalHandleBefore(Handle a, Handle b)
{
	if(a == b) return false;
	const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
	return (sa != sb) ? (sa < sb) : (a < b);
}

static float Distance3(const Vector &a, const Vector &b)
{
	const float dx = a.x - b.x;
	const float dy = a.y - b.y;
	const float dz = a.z - b.z;
	return sqrtf(dx*dx + dy*dy + dz*dz);
}

// ODF values of a portal can sit under [TeleportalClass] or, as some
// changelog entries spell it, [TeleporterClass].
static bool PortalBool(const char *File, const char *Name, bool Default)
{
	bool value = Default;
	if(!GetODFBool(File, "TeleportalClass", Name, &value, Default))
		GetODFBool(File, "TeleporterClass", Name, &value, Default);
	return value;
}

static float PortalFloat(const char *File, const char *Name, float Default)
{
	float value = Default;
	if(!GetODFFloat(File, "TeleportalClass", Name, &value, Default))
		GetODFFloat(File, "TeleporterClass", Name, &value, Default);
	return value;
}

static int PortalInt(const char *File, const char *Name, int Default)
{
	int value = Default;
	if(!GetODFInt(File, "TeleportalClass", Name, &value, Default))
		GetODFInt(File, "TeleporterClass", Name, &value, Default);
	return value;
}


Portals::Portals(void)
{
	Init();
}

void Portals::Init(void)
{
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
}

const char *Portals::Effect(int p, int Which) const
{
	return reinterpret_cast<const char *>(&m_EffectInts[(p * 3 + Which) * 8]);
}

void Portals::SetChannel(int p, int Channel)
{
	m_Channel[p] = Channel;
	if(m_Flags[p] & P_SHOW_CHANNEL)
	{
		char name[32];
		sprintf_s(name, "Portal %d", Channel);
		SetObjectiveName(m_Portal[p], name);
	}
}

void Portals::AddPortal(Handle h, const char *File)
{
	int p = 0;
	while((p < m_NumPortals) && IsAround(m_Portal[p]))
		++p;
	if(p >= MAX_PORTALS)
		return;
	if(p == m_NumPortals)
		++m_NumPortals;

	m_Portal[p] = h;
	m_Flags[p] =
		(PortalBool(File, "CanEnter", true) ? P_CAN_ENTER : 0) |
		(PortalBool(File, "CanExit", true) ? P_CAN_EXIT : 0) |
		(PortalBool(File, "RandomDestination", false) ? P_RANDOM : 0) |
		(PortalBool(File, "RandomUsesChannels", true) ? P_RANDOM_CHANNELS : 0) |
		(PortalBool(File, "ExitForwardOnly", false) ? P_FORWARD_ONLY : 0) |
		(PortalBool(File, "ExitUsesCenter", true) ? P_EXIT_CENTER : 0) |
		(PortalBool(File, "ExitKickAI", false) ? P_KICK_AI : 0) |
		(PortalBool(File, "ShowChannel", true) ? P_SHOW_CHANNEL : 0);
	m_Range[p] = PortalFloat(File, "PortalTargetRange", 10.0f);
	m_ExitVelocity[p] = PortalFloat(File, "ExitVelocity", 0.0f);
	m_Filter[p] = PortalInt(File, "TeleportFilter", 3);

	for(int e = 0; e < 3; ++e)
	{
		char *effect = reinterpret_cast<char *>(&m_EffectInts[(p * 3 + e) * 8]);
		char value[64];
		value[0] = '\0';
		if(!GetODFString(File, "TeleportalClass", kEffectKeys[e], sizeof(value), value, ""))
			GetODFString(File, "TeleporterClass", kEffectKeys[e], sizeof(value), value, "");
		strcpy_s(effect, 32, (strlen(value) < 32) ? value : "");
	}

	// The channel: a "channel_<n>" label wins over TeleporterChannel.
	int channel = PortalInt(File, "TeleporterChannel", 0);
	const char *label = GetLabel(h);
	if((label != NULL) && (_strnicmp(label, "channel_", 8) == 0))
		channel = atoi(label + 8);
	SetChannel(p, channel);
}

// A portswitch sets the nearest portal's channel.
void Portals::SwitchChannel(Handle h, const char *File)
{
	const int channel = PortalInt(File, "PortalChannel", 0);
	Vector pos;
	GetPosition(h, pos);
	int nearest = -1;
	float nearestDist = 1.0e30f;
	for(int p = 0; p < m_NumPortals; ++p)
	{
		if(!IsAround(m_Portal[p]))
			continue;
		Vector portalPos;
		GetPosition(m_Portal[p], portalPos);
		const float d = Distance3(pos, portalPos);
		if(d < nearestDist || (d == nearestDist && nearest >= 0 && PortalHandleBefore(m_Portal[p], m_Portal[nearest])))
		{
			nearestDist = d;
			nearest = p;
		}
	}
	if(nearest >= 0)
		SetChannel(nearest, channel);
}

void Portals::AddObject(Handle h, const char *ODFName, const char *ObjClass)
{
	if((ODFName == NULL) || (ODFName[0] == '\0') ||
		(_strnicmp(ObjClass, "CLASS_SCRAP", 11) == 0) || (_strnicmp(ObjClass, "CLASS_POWERUP", 13) == 0))
		return;

	const bool isTraveller = IsCraftOrPerson(h) ||
		(_stricmp(ObjClass, "CLASS_TORPEDO") == 0) || (_stricmp(ObjClass, "CLASS_SEEKER") == 0);
	char file[96];
	sprintf_s(file, "%s.odf", ODFName);
	if(!OpenODF(file))
		return;

	char label[64];
	label[0] = '\0';
	GetODFString(file, "GameObjectClass", "BZCClasslabel", sizeof(label), label, "");
	if(_stricmp(label, "portal") == 0)
		AddPortal(h, file);
	else if(_stricmp(label, "portswitch") == 0)
		SwitchChannel(h, file);
	else if(isTraveller)
	{
		bool canTeleport = true;
		GetODFBool(file, "GameObjectClass", "CanTeleport", &canTeleport, true);
		if(canTeleport)
		{
			int t = 0;
			while((t < m_NumTravellers) && IsAround(m_Traveller[t]))
				++t;
			if(t < MAX_TRAVELLERS)
			{
				m_Traveller[t] = h;
				m_Cooldown[t] = 0;
				if(t == m_NumTravellers)
					++m_NumTravellers;
			}
		}
	}
	CloseODF(file);
}

// Where a traveller entering portal From comes out: its team's portals
// first, then allied or team 0 ones; nearest, or random.
int Portals::PickDestination(int From, Handle Traveller) const
{
	const int team = GetTeamNum(Traveller);
	const bool random = (m_Flags[From] & P_RANDOM) != 0;
	const bool channels = !random || (m_Flags[From] & P_RANDOM_CHANNELS);
	Vector fromPos;
	GetPosition(m_Portal[From], fromPos);

	for(int pass = 0; pass < 2; ++pass)
	{
		int candidates[MAX_PORTALS];
		int numCandidates = 0;
		int nearest = -1;
		float nearestDist = 1.0e30f;
		for(int p = 0; p < m_NumPortals; ++p)
		{
			if((p == From) || !(m_Flags[p] & P_CAN_EXIT) || !IsAround(m_Portal[p]))
				continue;
			if(channels && (m_Channel[p] != m_Channel[From]))
				continue;
			const int portalTeam = GetTeamNum(m_Portal[p]);
			const bool own = (portalTeam == team);
			const bool friendly = own || (portalTeam == 0) || IsTeamAllied(team, portalTeam);
			if((pass == 0) ? !own : (own || !friendly))
				continue;
			candidates[numCandidates++] = p;
			Vector pos;
			GetPosition(m_Portal[p], pos);
			const float d = Distance3(fromPos, pos);
			if(d < nearestDist || (d == nearestDist && nearest >= 0 && PortalHandleBefore(m_Portal[p], m_Portal[nearest])))
			{
				nearestDist = d;
				nearest = p;
			}
		}
		if(numCandidates == 0)
			continue;
		if(!random)
			return nearest;
		// One random draw per non-empty search, with candidates in a shared
		// sequence order so every peer maps the draw to the same portal.
		for(int a = 1; a < numCandidates; ++a)
		{
			const int value = candidates[a];
			int b = a;
			while(b > 0 && PortalHandleBefore(m_Portal[value], m_Portal[candidates[b - 1]]))
			{
				candidates[b] = candidates[b - 1];
				--b;
			}
			candidates[b] = value;
		}
		int i = (int)GetRandomFloat((float)numCandidates);
		if(i >= numCandidates)
			i = numCandidates - 1;
		return candidates[(i < 0) ? 0 : i];
	}
	return -1;
}

void Portals::Teleport(int From, int To, Handle Traveller)
{
	const Handle from = m_Portal[From];
	const Handle to = m_Portal[To];

	Matrix mat;
	GetPosition(Traveller, mat);
	const Vector entry = mat.posit;
	Vector fromPos;
	GetPosition(from, fromPos);

	// Exit point: the destination's first tap, or its center.
	Vector exitBase;
	const Handle exitTap = GetTap(to, 0);
	if(exitTap != 0)
		GetPosition(exitTap, exitBase);
	else
		GetPosition(to, exitBase);
	Vector exitPos = exitBase;
	if(!(m_Flags[To] & P_EXIT_CENTER))
	{
		exitPos.x += entry.x - fromPos.x;
		exitPos.y += entry.y - fromPos.y;
		exitPos.z += entry.z - fromPos.z;
	}

	Vector velocity = GetVelocity(Traveller);
	Vector front;
	GetFront(to, front);
	if(m_Flags[To] & P_FORWARD_ONLY)
	{
		velocity.x = front.x * m_ExitVelocity[To];
		velocity.y = front.y * m_ExitVelocity[To];
		velocity.z = front.z * m_ExitVelocity[To];
	}
	else if(m_ExitVelocity[To] > 0.0f)
	{
		velocity.x *= m_ExitVelocity[To];
		velocity.y *= m_ExitVelocity[To];
		velocity.z *= m_ExitVelocity[To];
	}
	const bool isAI = !IsPlayer(Traveller);
	if(isAI && (m_Flags[To] & P_KICK_AI))
	{
		velocity.x += front.x * kKICK_SPEED;
		velocity.y += front.y * kKICK_SPEED;
		velocity.z += front.z * kKICK_SPEED;
	}

	if(Effect(From, 0)[0])
		BuildObject(Effect(From, 0), 0, fromPos);
	if(Effect(From, 2)[0])
		BuildObject(Effect(From, 2), 0, entry);

	mat.posit = exitPos;
	SetPosition(Traveller, mat);
	vrv::worldindex::InvalidateSpatial(GetCurWorld());
	SetLastCurrentPosition(Traveller, mat, mat); // no streak across the map
	SetVelocity(Traveller, velocity);

	if(Effect(To, 1)[0])
		BuildObject(Effect(To, 1), 0, exitPos);

	// AI ships move on to the destination's second tap, but only when their
	// own order led into the entrance portal (within its range + 25 m), so a
	// trip by accident keeps the orders they had.
	const Handle dropTap = GetTap(to, 1);
	bool meantToGo = false;
	if(isAI && IsCraftOrPerson(Traveller) && (dropTap != 0))
	{
		const Vector where = GetCurrentCommandWhere(Traveller);
		const Handle who = GetCurrentWho(Traveller);
		const float tolerance = m_Range[From] + kGOTO_TOLERANCE;
		meantToGo = (who == from) || (Distance3(where, fromPos) <= tolerance);
	}
	if(meantToGo)
	{
		Vector drop;
		GetPosition(dropTap, drop);
		Goto(Traveller, drop, 0);
	}

	SetCurAmmo(from, 0);
}

void Portals::Execute(int TPS)
{
	++m_TurnCounter;
	for(int p = 0; p < m_NumPortals; ++p)
	{
		const Handle portal = m_Portal[p];
		if(!(m_Flags[p] & P_CAN_ENTER) || !IsAround(portal))
			continue;
		const long maxAmmo = GetMaxAmmo(portal);
		if((maxAmmo > 0) && (GetCurAmmo(portal) < maxAmmo))
			continue;

		Vector portalPos;
		GetPosition(portal, portalPos);
		const int portalTeam = GetTeamNum(portal);
		for(int t = 0; t < m_NumTravellers; ++t)
		{
			const Handle h = m_Traveller[t];
			if(!IsAround(h))
			{
				m_Traveller[t] = 0;
				continue;
			}
			if(m_TurnCounter < m_Cooldown[t])
				continue;
			const bool person = IsPerson(h);
			if(!(m_Filter[p] & (person ? 2 : 1)))
				continue;
			Vector pos;
			GetPosition(h, pos);
			if(Distance3(pos, portalPos) > m_Range[p])
				continue;
			// Enemy portals do not take you anywhere.
			const int team = GetTeamNum(h);
			if((portalTeam != 0) && (portalTeam != team) && !IsTeamAllied(team, portalTeam))
				continue;
			const int to = PickDestination(p, h);
			if(to < 0)
				continue;
			Teleport(p, to, h);
			m_Cooldown[t] = m_TurnCounter + 3 * ((TPS > 0) ? TPS : 10);
			break; // one traveller per portal and turn; the ammo resets anyway
		}
	}

	while((m_NumTravellers > 0) && (m_Traveller[m_NumTravellers - 1] == 0))
		--m_NumTravellers;
}


// --------------------------------------------------------------------------
// Load / save

bool Portals::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool Portals::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool Portals::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	return true;
}
