#ifndef VRV_HUNT_TACTICS_H__
#define VRV_HUNT_TACTICS_H__
#include <ScriptUtils.h>
#include <vector>
class UnitDefense;
class HealAll;

// Explicit order cohorts, independent of legacy fighter/save-array limits.
// All decisions use the accepted order and world state; local UI is outside.
class HuntTactics
{
public:
	enum Mode { CHAOS, GROUP, ADAPTIVE, DESTROY };
	HuntTactics() { Init(); }
	void Init() { m_Members.clear(); m_Groups.clear(); m_NextID=1; m_NextTurn=0; m_CurrentTurn=0; m_AreaValid=false; m_HeavyTargetsTurn=-1; m_HeavyTargets.clear(); }
	int Start(int Team, const std::vector<Handle> &Units, int Mode, int Turn, int TPS, UnitDefense &Defense, int RepairPercent, const HealAll *Medics=nullptr);
	// Execution uses the settings each cohort was ordered with, never a caller's
	// local menu: every peer of a network game must run the same values.
	void Execute(int Turn, int TPS, UnitDefense &Defense, bool Force=false, const HealAll *Medics=nullptr);
	void HeavyMoveFire();
	void Cancel(Handle h);
	bool HasJob(Handle h) const;
	bool Owns(Handle h, int Cmd, Handle Who) const;
	bool Restore(Handle h);
	bool Save() { return Transfer(false); }
	bool Load() { Init(); return Transfer(true); }
	void PostLoad();
	size_t Size() const { return m_Members.size(); }
	int Cohort(Handle h) const;
	bool Destroying(Handle h) const {
		for(const auto& member:m_Members) if(member.h==h)
			for(const auto& group:m_Groups) if(group.id==member.group) return group.mode==DESTROY;
		return false;
	}
	// T-1030 (SRC-903): true while a Hunt member is driving to a pod/bay/base
	// for repair or rearm (excludes repairDepot==3 field-medic wait).
	bool OnRepairTrip(Handle h) const {
		if(!h) return false;
		for(const auto& member:m_Members)
			if(member.h==h && member.repairSpot!=0 && member.repairDepot!=3) return true;
		return false;
	}
	template<class Emit>
	void ForEachRepairTrip(Emit &&emit) const {
		for(const auto &member : m_Members)
			if(member.h && (member.repairSpot != 0) && (member.repairDepot != 3))
				emit(member.h, member.repairSpot, member.goal);
	}

private:
	struct Member
	{
		Handle h, target, lastWho, repairSpot;
		// The target that drew it up a cliff wall, left alone while it stands
		// above (OnWall in HuntTactics.cpp); 0 none.
		Handle avoid;
		int group, slot, lastCmd, orderTurn, progressTurn, stalls, searchStep;
		int repairTurn, repairRetry, repairDepot, graceTurn, flankUntil;
		int medicRetry; // next field-service retry turn; saved since HGT4
		float speed, targetHealth;
		int damageTurn;
		int heavy, role; // Adaptive: 0 main force, 1 scout, 2 flank.
		Vector goal, progress;
		Member() : h(0),target(0),lastWho(0),repairSpot(0),avoid(0),group(0),slot(0),lastCmd(-1),orderTurn(0),
			progressTurn(0),stalls(0),searchStep(0),repairTurn(0),repairRetry(0),repairDepot(0),graceTurn(0),flankUntil(0),medicRetry(0),speed(24),heavy(0),
			goal(0,0,0),progress(0,0,0) { role=0; targetHealth=1; damageTurn=0; }
	};
	struct Group
	{
		int id,team,mode,turn;
		// The repair threshold that arrived with the order. Each peer executes a
		// cohort with this value, never its own menu: a client whose setting
		// differs would otherwise send its craft to repair on other turns.
		int repair;
		Handle target;
		Vector anchor;
		Group() : id(0),team(0),mode(CHAOS),turn(-1),repair(25),target(0),anchor(0,0,0) {}
	};
	struct Target { Handle h; int team,base,claims; Vector pos; char cls[64]; float health; bool unique,building; };
	std::vector<Member> m_Members;
	std::vector<Group> m_Groups;
	int m_NextID, m_NextTurn, m_CurrentTurn;
	// Derived from the current map, never added to historical save records.
	float m_MinX, m_MaxX, m_MinZ, m_MaxZ;
	bool m_AreaValid;
	int m_HeavyTargetsTurn;
	std::vector<Target> m_HeavyTargets;
	bool RefreshArea();
	bool Inside(const Vector &Point) const;
	bool Ground(const Vector &Wanted, Vector &Out) const;
	bool FormationGoal(const Vector &From,const Vector &Wanted,int Cohort,Vector &Out) const;
	bool ChaosGoal(Member &M, const Group &G, int Count, const Vector &From, UnitDefense &Defense, Vector &Out);
	bool Transfer(bool Loading);
	bool Resupply(Member &M,int Team,int Turn,int TPS,UnitDefense &Defense,int RepairPercent,const HealAll *Medics);
	void Move(Member &M,const Vector &Goal,int Turn,bool Formation=false);
	void Fire(Member &M,Handle Target,int Turn);
	Handle Pick(int Team,const Vector &From,const std::vector<Target> &Targets,bool Bases,int MaxClaims,UnitDefense &Defense,float MaxRange=0,Handle Avoid=0,bool Formation=false) const;
	void Collect(std::vector<Target> &Targets,bool Buildings=false) const;
	void Destroy(Group &G,const std::vector<Target> &Targets,int Turn,int TPS,UnitDefense &Defense,const HealAll *Medics=nullptr);
};
#endif
