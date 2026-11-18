#pragma once
// Engine side of IdleMines.h (T-335): CpuDirector runs it every turn in the
// lockstep world, for every side (computer and human teams alike, the human
// players' own ships excepted). Saved after the APC block ("TG" tag, see
// AiDispatch::SaveApcs), before CpuTactics' block.
#include <ScriptUtils.h>
#include "IdleMines.h"

class IdleMinesHost
{
public:
	// Whether another controller runs h (Defend, Hunt, Heal, the tactics, a
	// dispatcher role): such a craft is never taken.
	typedef bool (*Busy)(const void *Owner, Handle h);
	// The hardpoints a craft may fire (AiDispatch::WeaponCap).
	typedef int (*CapFn)(void *Context, Handle h);

	IdleMinesHost(void) : m_Busy(nullptr), m_BusyOwner(nullptr) { Init(); }
	void Init(void);
	void SetBusy(Busy Check, const void *Owner) { m_Busy = Check; m_BusyOwner = Owner; }
	void Execute(int Turn, int TPS, CapFn Cap, void *Context);
	// The order is this planner's own (UnitRadio keeps it off the air).
	bool OwnsOrder(Handle h, int Cmd) const;
	bool Save(void);
	bool Load(void);
	void PostLoad(void);

private:
	void Plan(int n, Handle h, int Turn, int TPS, int Slot, float Spacing, float Cost);
	vrv::idlemines::Traffic m_Traffic[vrv::idlemines::kTEAMS];
	vrv::idlemines::Jobs m_Jobs;
	int m_Logged; // not saved: log lines this session
	Busy m_Busy;
	const void *m_BusyOwner;
};
