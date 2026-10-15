#ifndef WORLD_RULES_H__
#define WORLD_RULES_H__

#include <ScriptUtils.h>

// VSR world rules that apply to every team and game mode, written from
// VSR's public notes (docs/BEHAVIOR_SPEC.md sections 1, 3 and 4):
//
// - ivar121 "MorphTankAutoDeployType": a morph tank of a human team gets
//   CMD_MORPH_SETDEPLOYED (1), CMD_MORPH_SETUNDEPLOYED (2) or
//   CMD_MORPH_UNLOCK (3) as soon as it is built.
// - Aircraft, APCs and bombers play their "deploy" animation when they
//   deploy, and backwards when they undeploy.
// - Strategy: a nav beacon placed outside the map is moved back inside.
// - More than MAX_LOOSE_SCRAP loose scrap pieces: the oldest go away.
// - Ordnance with [OrdinanceClass] BZCClasslabel = "DLLAnchor" works like an
//   anchor round: what it hits is dragged ([AnchorRocketClass] accelDrag,
//   m/s^2) for [LeaderRoundClass] StickTime seconds, for the victims its
//   TeamFilter allows (1 own team, 2 allies, 4 enemies; 0 everyone).
// - Objects with BZCClasslabel = "comm": the "BZCloop" animation runs while
//   their team has power, "BZCoff" while it has none, and the local
//   player's team hears the satellite enabled / disabled voice
//   ([BettyVoice] EVENT_SOUND_13 / 16 of the race's event ODF, aevent.odf
//   when the race has none). The satellite view itself is the engine's.
// - Recycler undeploy: building "BZCundepl<n>" makes the team's base slot n
//   building play its "deploy" animation backwards and, after the vehicle
//   form's timeUndeploy (or at once without that animation), turn into its
//   vehicle form (the building ODF with 'v' for 'b' as its second letter).
//
// Lockstep-safe: game state, ODF data and the game's random numbers only;
// sounds and the interface are local.
class WorldRules
{
public:
	enum {
		MAX_ANIMATED = 128,
		MAX_NAVS = 16,
		MAX_ANCHORED = 32,
		MAX_ANCHOR_ODFS = 32,
		MAX_COMMS = 16,
		MAX_UNDEPLOYS = 8,
		MAX_MORPHS = 16,
		MAX_LOOSE_SCRAP = 1024,
	};

	WorldRules(void);
	void Init(void);

	// ivar121 (0 none, 1 morphed, 2 unmorphed, 3 unlocked).
	void SetMorphDeployType(int Type) { m_MorphDeployType = Type; }
	// Strategy games keep nav beacons inside the map.
	void SetKeepNavsInside(bool On) { m_KeepNavsInside = On; }

	// IsComputer: the object's team runs an AIP of the DLL.
	void AddObject(Handle h, const char *ODFName, const char *ObjClass, bool IsComputer);
	void Execute(int TPS);
	void PreOrdnanceHit(Handle Shooter, Handle Victim, int OrdnanceTeam, const char *OrdnanceODF);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);

private:
	int AnchorODF(const char *ODF);
	void UpdateAnimations(void);
	void UpdateNavs(void);
	void UpdateAnchors(int TPS);
	void UpdateComms(void);
	void UpdateUndeploys(int TPS);
	void StartUndeploy(Handle Order, int Team, int Slot);
	void CleanUpScrap(void);

	bool
		b_first,
		m_KeepNavsInside,
		m_WasDeployed[MAX_ANIMATED],
		m_CommPowered[MAX_COMMS],
		b_last;

	float
		f_first,
		m_AnchorDrag[MAX_ANCHORED],
		m_AnchorODFStick[MAX_ANCHOR_ODFS],
		m_AnchorODFDrag[MAX_ANCHOR_ODFS],
		f_last;

	Handle
		h_first,
		m_Animated[MAX_ANIMATED],
		m_Nav[MAX_NAVS],
		m_Anchored[MAX_ANCHORED],
		m_Comm[MAX_COMMS],
		m_UndeployBuilding[MAX_UNDEPLOYS],
		m_UndeployOrder[MAX_UNDEPLOYS],
		m_Morph[MAX_MORPHS],
		h_last;

	int
		i_first,
		m_TurnCounter,
		m_TPS, // turns per second, from Execute()
		m_MorphDeployType,
		m_NumAnimated,
		m_NumNavs,
		m_NumMorphs,
		m_NumAnchored,
		m_AnchorUntil[MAX_ANCHORED], // turn
		m_NumAnchorODFs,
		m_AnchorODFFilter[MAX_ANCHOR_ODFS], // -1: not an anchor
		m_AnchorODFNames[8 * MAX_ANCHOR_ODFS], // 32 bytes each
		m_NumComms,
		m_NumUndeploys,
		m_UndeployDone[MAX_UNDEPLOYS], // turn the building turns into a vehicle
		m_UndeployVehicle[8 * MAX_UNDEPLOYS], // vehicle ODF, 32 bytes each
		i_last;
};

#endif // WORLD_RULES_H__
