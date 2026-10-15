#ifndef PORTALS_H__
#define PORTALS_H__

#include <ScriptUtils.h>

// VSR-style portals, written from VSR's public changelog (BEHAVIOR_SPEC.md
// section 4). The engine's TelePortal class does nothing in BZCC; any
// object whose ODF has [GameObjectClass] BZCClasslabel = "portal" is
// driven here:
//
// - A ship or pilot within PortalTargetRange (default 10 m) of a portal
//   that CanEnter is moved to another portal that CanExit: on the same
//   TeleporterChannel (default 0, or "channel_<n>" from the portal's
//   label), the traveller's own team's portals first, else allied or team 0
//   ones; the nearest one, or a random one with RandomDestination
//   (RandomUsesChannels = false ignores channels).
// - A portal only sends when its ammo is full and is emptied by it, so
//   maxAmmo/addAmmo make a delay. TeleportFilter: 1 ships, 2 pilots, 3 both.
//   A traveller that just came out waits 3 seconds before the next portal
//   takes it, so it is not bounced straight back.
// - Exit: at the destination's first tap (or its center), or with the
//   offset the traveller had entering when ExitUsesCenter = false.
//   ExitVelocity multiplies the exit speed, or with ExitForwardOnly is the
//   speed along the portal's front; ExitKickAI pushes AI ships out. AI
//   ships then head to the destination's second tap.
// - PortalEffectIn / PortalEffectOut / PortalEffectVehicle are built at the
//   entry, the exit and the traveller's entry position.
// - BZCClasslabel = "portswitch" sets the nearest portal's channel to its
//   [TeleportalClass] PortalChannel. [GameObjectClass] CanTeleport = false
//   keeps a unit out.
//
// Lockstep-safe: game state, ODF data and GetRandomFloat() only.
class Portals
{
public:
	enum {
		MAX_PORTALS = 32,
		MAX_TRAVELLERS = 512,
	};

	Portals(void);
	void Init(void);

	void AddObject(Handle h, const char *ODFName, const char *ObjClass);
	void Execute(int TPS);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);

private:
	enum {
		P_CAN_ENTER = 1,
		P_CAN_EXIT = 2,
		P_RANDOM = 4,
		P_RANDOM_CHANNELS = 8,
		P_FORWARD_ONLY = 16,
		P_EXIT_CENTER = 32,
		P_KICK_AI = 64,
		P_SHOW_CHANNEL = 128,
	};

	void AddPortal(Handle h, const char *File);
	void SwitchChannel(Handle h, const char *File);
	void SetChannel(int p, int Channel);
	int PickDestination(int From, Handle Traveller) const;
	void Teleport(int From, int To, Handle Traveller);
	const char *Effect(int p, int Which) const;

	float
		f_first,
		m_Range[MAX_PORTALS],
		m_ExitVelocity[MAX_PORTALS],
		f_last;

	Handle
		h_first,
		m_Portal[MAX_PORTALS],
		m_Traveller[MAX_TRAVELLERS],
		h_last;

	int
		i_first,
		m_NumPortals,
		m_NumTravellers,
		m_TurnCounter,
		m_Channel[MAX_PORTALS],
		m_Flags[MAX_PORTALS],
		m_Filter[MAX_PORTALS],
		m_Cooldown[MAX_TRAVELLERS], // turn before which a traveller cannot use a portal again
		m_EffectInts[MAX_PORTALS * 3 * 8], // effect ODFs, 32 bytes each
		i_last;
};

#endif // PORTALS_H__
