#pragma once
#include <ScriptUtils.h>
#include <unordered_set>
#include <vector>

// The match's craft health and ammo multipliers (the menu's Health and Ammo
// sliders): 100..200 percent in steps of ten, 100 = nothing changes.
//
// The stored value is the slider's own unit, TENS OF PERCENT (10..20): the
// shell slider moves in whole units, and a label prints the value as <v>0%.
// Older saves and roll files hold the Off/On values 0 and 1 and are mapped
// (0 = 100%, 1 = 200%) by Percent().
namespace vrv { namespace doublestats {

inline const int kMIN_TENS = 10, kMAX_TENS = 20;

inline int s_HpPercent = 100;
inline int s_AmmoPercent = 100;
inline std::unordered_set<Handle> s_Processed;

// Any stored value -> a percentage in 100..200, rounded to ten.
inline int Percent(int raw)
{
	if (raw <= 0) return 100;
	if (raw == 1) return 200;			// the Off/On days: 1 was "on"
	if (raw < kMIN_TENS) return 100;	// 2..9: a stale or a mistyped value
	int pct = (raw <= kMAX_TENS) ? raw * 10 : raw;
	if (pct < 100) pct = 100;
	if (pct > 200) pct = 200;
	return (pct + 5) / 10 * 10;
}

inline int HpPercent() { return s_HpPercent; }
inline int AmmoPercent() { return s_AmmoPercent; }
inline bool HpActive() { return s_HpPercent != 100; }
inline bool AmmoActive() { return s_AmmoPercent != 100; }

inline long Scale(long value, int percent)
{
	return value > 0 ? value * percent / 100 : value;
}

inline void Apply(Handle h)
{
	if (GetCurWorld() != 0 || !h || !IsAround(h)) return;
	if (!HpActive() && !AmmoActive()) return;
	if (!s_Processed.insert(h).second) return; // already processed

	if (HpActive())
	{
		const long maxHp = GetMaxHealth(h), curHp = GetCurHealth(h);
		if (maxHp > 0)
		{
			SetMaxHealth(h, Scale(maxHp, s_HpPercent));
			SetCurHealth(h, Scale(curHp, s_HpPercent));
		}
	}

	if (AmmoActive())
	{
		const long maxAmmo = GetMaxAmmo(h), curAmmo = GetCurAmmo(h);
		if (maxAmmo > 0)
		{
			SetMaxAmmo(h, Scale(maxAmmo, s_AmmoPercent));
			SetCurAmmo(h, Scale(curAmmo, s_AmmoPercent));
		}
	}
}

inline void Remove(Handle h)
{
	if (GetCurWorld() != 0 || !h) return;
	s_Processed.erase(h);
}

inline void Init(int rawHp, int rawAmmo)
{
	if (GetCurWorld() != 0) return;
	s_HpPercent = Percent(rawHp);
	s_AmmoPercent = Percent(rawAmmo);
	s_Processed.clear();
	if (!HpActive() && !AmmoActive()) return;

	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	if (count > 0)
	{
		std::vector<Handle> handles(count);
		if (GetAllGameObjectHandles(count, handles.data()))
		{
			for (Handle h : handles)
			{
				if (h && IsAround(h))
				{
					Apply(h);
				}
			}
		}
	}
}

// On PostLoad: record all existing entities from the save as processed
// so that the multiplier is never reapplied to loaded objects.
inline void NotePostLoad(int rawHp, int rawAmmo)
{
	if (GetCurWorld() != 0) return;
	s_HpPercent = Percent(rawHp);
	s_AmmoPercent = Percent(rawAmmo);
	s_Processed.clear();
	if (!HpActive() && !AmmoActive()) return;

	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	if (count > 0)
	{
		std::vector<Handle> handles(count);
		if (GetAllGameObjectHandles(count, handles.data()))
		{
			for (Handle h : handles)
			{
				if (h && IsAround(h))
				{
					s_Processed.insert(h);
				}
			}
		}
	}
}

inline void Reset()
{
	if (GetCurWorld() != 0) return;
	s_HpPercent = 100;
	s_AmmoPercent = 100;
	s_Processed.clear();
}

}} // namespace vrv::doublestats
