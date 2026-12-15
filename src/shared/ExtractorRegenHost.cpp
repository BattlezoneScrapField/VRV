// Engine side of ExtractorRegenHost.h (T-972 / SRC-852, aura: T-980). Runs in
// the lockstep world from CpuDirector::Execute; the damage timestamp comes
// from the same world-0 PreDamage boundary the hitmarker already observes.
#include "ExtractorRegenHost.h"
#include "MapUtils.h"
#include "VrvLog.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

namespace {

// SRC-852: one percent every 30 seconds, beginning 90 seconds after the
// last attack. All timers are in turns, so they work at any TPS.
// T-980: the upgraded extractor's aura. The full rate near the tower,
// nothing at the horizon; between the two it falls off linearly.
const int kTAG = 0x32584552; // "REX2"
const int kTAG_MORE = 0x33584552; // "REX3": the same block, then another (T-1105)
// Rates are in thousandths of the per-step percent: kSELF_RATE 2000 means
// 2% of the maximum every step. (Percent * 1000 / 1000 == percent.)
const int kSELF_RATE = 2000; // own hull: 2% per step
const int kAURA_RATE = 2000; // allied hull and ammo: 2% per step at the peak
const float kAURA_FULL_M = 100.0f;
const float kAURA_RANGE_M = 500.0f;

// An extractor provides virtual_class_extractor_upgraded, read through the
// ODF inheritance chain the same way the killfeed's icon picks its art.
bool ProvidesUpgradedExtractor(const char *ODFName)
{
	if((ODFName == NULL) || (ODFName[0] == '\0'))
		return false;
	char count[64];
	if(!GetODFStringInherited(ODFName, "GameObjectClass", "provideCount", count, sizeof(count)))
		return false;
	char *end = NULL;
	const long providers = strtol(count, &end, 10);
	if((end == count) || (*end != '\0') || (providers <= 0) || (providers > 32))
		return false;
	for(long i = 1; i <= providers; ++i)
	{
		char name[64];
		sprintf_s(name, sizeof(name), "provideName%ld", i);
		char tag[64];
		if(GetODFStringInherited(ODFName, "GameObjectClass", name, tag, sizeof(tag)) &&
			(_stricmp(tag, "virtual_class_extractor_upgraded") == 0))
			return true;
	}
	return false;
}

// The aura's reach: full strength inside kAURA_FULL_M, linearly down to
// nothing at kAURA_RANGE_M, zero beyond. In thousandths of the peak.
int AuraFalloffPermille(float d)
{
	if(d <= kAURA_FULL_M) return 1000;
	if(d >= kAURA_RANGE_M) return 0;
	return static_cast<int>((kAURA_RANGE_M - d) * 1000.0f / (kAURA_RANGE_M - kAURA_FULL_M));
}

// What a 30-second window owes by its phase (1..30), in whole points: the
// share of the full window amount this second is due. The phase carries
// the rounding, so a slow trickle never jumps.
long long OwedAmount(long long full, int phase)
{
	return full * phase / 30;
}

bool Allied(int Team, Handle h)
{
	const int t = GetTeamNum(h);
	return (t != 0) && ((t == Team) || IsTeamAllied(Team, t));
}

// Hull step: adds the wanted points, capped by the room left. Returns what
// was actually added.
long HealShare(Handle h, const long max, long long want)
{
	const long room = max - GetCurHealth(h);
	if((room <= 0) || (want <= 0)) return 0;
	long amount = (long)((want > room) ? room : want);
	AddHealth(h, amount);
	return amount;
}

// Ammo step: adds the wanted rounds, capped by the magazine room.
// Returns what was actually added; 0 for objects without ammo.
long AmmoShare(Handle h, long long want)
{
	const long max = GetMaxAmmo(h);
	if((max <= 0) || (want <= 0)) return 0;
	const long room = max - GetCurAmmo(h);
	if(room <= 0) return 0;
	long amount = (long)((want > room) ? room : want);
	AddAmmo(h, amount);
	return amount;
}

} // namespace

void ExtractorRegenHost::Init(void)
{
	memset(m_Handle, 0, sizeof(m_Handle));
	memset(m_Elapsed, 0, sizeof(m_Elapsed));
	memset(m_Upgraded, 0, sizeof(m_Upgraded));
	for(int i = 0; i < MAX_EXTRACTORS; ++i) m_LastHit[i] = -1;
	m_Turn = 0;
	m_More = false;
}

bool ExtractorRegenHost::Find(Handle h, int &slot) const
{
	if(h == 0) return false;
	for(int i = 0; i < MAX_EXTRACTORS; ++i)
		if(m_Handle[i] == h) { slot = i; return true; }
	return false;
}

void ExtractorRegenHost::AddObject(Handle h, const char *ODFName)
{
	if(h == 0) return;
	const bool upgraded = ProvidesUpgradedExtractor(ODFName);
	int slot = 0;
	if(Find(h, slot)) { m_Upgraded[slot] = upgraded; return; }
	for(int i = 0; i < MAX_EXTRACTORS; ++i)
		if(m_Handle[i] == 0)
		{
			m_Handle[i] = h;
			m_LastHit[i] = -1;
			m_Elapsed[i] = 0;
			m_Upgraded[i] = upgraded;
			return;
		}
}

void ExtractorRegenHost::ObserveDamage(Handle h, int TPS)
{
	int slot = 0;
	if(!Find(h, slot)) return;
	(void)TPS;
	m_LastHit[slot] = m_Turn;
	m_Elapsed[slot] = 0;
}

void ExtractorRegenHost::Execute(int TPS)
{
	++m_Turn;
	if(TPS <= 0) return;
	const int wait = 90 * TPS;
	const int step = 30 * TPS;

	// T-980: the standing auras, collected once per turn (persistent vectors avoid per-tick allocs).
	static std::vector<Handle> auraSource;
	static std::vector<Vector> auraPos;
	static std::vector<int> auraTeam;
	auraSource.clear();
	auraPos.clear();
	auraTeam.clear();
	for(int i = 0; i < MAX_EXTRACTORS; ++i)
	{
		const Handle h = m_Handle[i];
		if(h == 0) continue;
		if(!IsAround(h) || !IsAlive2(h))
		{
			m_Handle[i] = 0;
			m_LastHit[i] = -1;
			m_Elapsed[i] = 0;
			m_Upgraded[i] = false;
			continue;
		}
		if(m_Upgraded[i])
		{
			Vector pos;
			GetPosition(h, pos);
			auraSource.push_back(h);
			auraPos.push_back(pos);
			auraTeam.push_back(GetTeamNum(h));
		}
	}
	const bool onStep = (m_Turn % step) == 0;
	// The aura drips every second: one thirtieth of the window's share is
	// due now, and the window's phase carries the rounding.
	const bool onAuraTick = !auraPos.empty() && ((m_Turn % TPS) == 0);
	const int seconds = m_Turn / TPS;
	const int phase = (seconds % 30) + 1;
	const int prevPhase = ((seconds + 29) % 30) + 1;

	// An upgraded extractor heals itself 2% every 30 s from the first turn;
	// being attacked does not stop it. Every other allied object around it,
	// buildings included, regains hull and ammo in a steady trickle; the
	// towers themselves are healed once below, not twice.
	if(onAuraTick)
	{
		long healedTotal = 0, fedTotal = 0;
		int patients = 0;
		static std::vector<Handle> objects;
		size_t count = 0;
		GetAllGameObjectHandles(count, NULL);
		objects.resize(count);
		if(count > 0 && GetAllGameObjectHandles(count, &objects[0]))
		{
			for(size_t i = 0; i < count; ++i)
			{
				const Handle h = objects[i];
				if(!IsAround(h) || !IsAlive2(h)) continue;
				bool source = false;
				for(size_t a = 0; a < auraSource.size(); ++a)
					if(auraSource[a] == h) { source = true; break; }
				if(source) continue;
				Vector pos;
				GetPosition(h, pos);
				int falloff = 0;
				for(size_t a = 0; a < auraPos.size(); ++a)
				{
					if(!Allied(auraTeam[a], h)) continue;
					const float dx = pos.x - auraPos[a].x;
					const float dy = pos.y - auraPos[a].y;
					const float dz = pos.z - auraPos[a].z;
					const int here = AuraFalloffPermille(sqrtf(dx * dx + dy * dy + dz * dz));
					if(here > falloff) falloff = here;
				}
				if(falloff <= 0) continue;
				const long max = GetMaxHealth(h);
				long long wantHull = 0;
				if(max > 0)
				{
					const long long full = static_cast<long long>(max) * kAURA_RATE * falloff / 100000000;
					if(full > 0)
					{
						wantHull = OwedAmount(full, phase) - OwedAmount(full, prevPhase);
						// A window wrap, or a rate that just changed: pay the
						// plain per-second share instead of a jump.
						const long long nominal = full / 30;
						if((wantHull < 0) || (wantHull > nominal * 2 + 1)) wantHull = nominal;
					}
				}
				long long wantAmmo = 0;
				const long ammoMax = GetMaxAmmo(h);
				if(ammoMax > 0)
				{
					const long long full = static_cast<long long>(ammoMax) * kAURA_RATE * falloff / 100000000;
					if(full > 0)
					{
						wantAmmo = OwedAmount(full, phase) - OwedAmount(full, prevPhase);
						const long long nominal = full / 30;
						if((wantAmmo < 0) || (wantAmmo > nominal * 2 + 1)) wantAmmo = nominal;
					}
				}
				const long healed = (max > 0) ? HealShare(h, max, wantHull) : 0;
				const long fed = AmmoShare(h, wantAmmo);
				if((healed > 0) || (fed > 0))
				{
					healedTotal += healed;
					fedTotal += fed;
					++patients;
				}
			}
		}
		if(patients > 0)
			VrvLog("Extractor regen: the aura dripped %ld hp and %ld ammo over %d allied objects",
				healedTotal, fedTotal, patients);
	}
	// The towers themselves: their own 2%, exactly once per step.
	if(onStep)
	{
		for(int i = 0; i < MAX_EXTRACTORS; ++i)
		{
			const Handle h = m_Handle[i];
			if((h == 0) || !m_Upgraded[i]) continue;
			const long max = GetMaxHealth(h);
			if(max <= 0 || GetHealth(h) >= 1.0f) continue;
			long long want = static_cast<long long>(max) * kSELF_RATE / 100000;
			if(want <= 0) want = 1;
			if(HealShare(h, max, want) > 0)
				VrvLog("Extractor regen: upgraded extractor %d restored 2%% of its hull", h);
		}
	}

	// T-972: a plain extractor mends itself 90 s after the last attack.
	for(int i = 0; i < MAX_EXTRACTORS; ++i)
	{
		const Handle h = m_Handle[i];
		if((h == 0) || m_Upgraded[i]) continue;
		if(m_LastHit[i] < 0) continue;
		const int silent = m_Turn - m_LastHit[i];
		if(silent < wait) { m_Elapsed[i] = 0; continue; }
		// The first step lands at the 90 s mark; later ones every 30 s.
		++m_Elapsed[i];
		if(m_Elapsed[i] < step && silent > wait) continue;
		m_Elapsed[i] = 0;
		const long max = GetMaxHealth(h);
		if(max <= 0 || GetHealth(h) >= 1.0f) continue;
		long long want = max / 100;
		if(want <= 0) want = 1;
		const long amount = HealShare(h, max, want);
		if(amount > 0)
			VrvLog("Extractor regen: object %d restored 1%% (%ld of %ld hp) after %d s without attacks",
				h, amount, max, 90);
	}
}

bool ExtractorRegenHost::Save(bool more)
{
	int tag = more ? kTAG_MORE : kTAG;
	return Write(&tag, 1) &&
		Write(m_Handle, MAX_EXTRACTORS) &&
		Write(m_LastHit, MAX_EXTRACTORS) &&
		Write(m_Elapsed, MAX_EXTRACTORS) &&
		Write(m_Upgraded, MAX_EXTRACTORS) &&
		Write(&m_Turn, 1);
}

bool ExtractorRegenHost::Load(void)
{
	Init();
	int tag = 0;
	if(!Read(&tag, 1) || (tag != kTAG && tag != kTAG_MORE)) return false;
	if(!Read(m_Handle, MAX_EXTRACTORS) ||
		!Read(m_LastHit, MAX_EXTRACTORS) ||
		!Read(m_Elapsed, MAX_EXTRACTORS) ||
		!Read(m_Upgraded, MAX_EXTRACTORS) ||
		!Read(&m_Turn, 1))
	{
		Init();
		return false;
	}
	for(int i = 0; i < MAX_EXTRACTORS; ++i)
		if(m_LastHit[i] < -1 || m_Elapsed[i] < 0)
		{
			m_Handle[i] = 0;
			m_LastHit[i] = -1;
			m_Elapsed[i] = 0;
			m_Upgraded[i] = false;
		}
	m_More = (tag == kTAG_MORE);
	return true;
}

void ExtractorRegenHost::PostLoad(void)
{
	ConvertHandles(m_Handle, MAX_EXTRACTORS);
}
