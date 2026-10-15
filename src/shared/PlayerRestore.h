#ifndef PLAYER_RESTORE_H__
#define PLAYER_RESTORE_H__

#include <ScriptUtils.h>

// VSR's "restore player on rejoin" (ivar119, docs/BEHAVIOR_SPEC.md section
// 3): a player who leaves a strategy game and comes back gets their ship,
// position, stats, weapons and local ammo back instead of a new start.
//
// Once a second the ship of every human team is noted. When a team's player
// is gone for two checks in a row, the last note is kept as that slot's
// record. A joining player takes the record of the same name (mode 1) or of
// the same team slot (mode 2); the record is used once.
//
// Lockstep-safe: game state only (every machine sees the same players).
class PlayerRestore
{
public:
	enum { MODE_OFF = 0, MODE_BY_NAME = 1, MODE_BY_SLOT = 2 };

	PlayerRestore(void);
	void Init(int Mode);
	int Mode(void) const { return m_Mode; }

	// Once per Execute(). InvulnerableTicks[t]: turns of ivar120 protection
	// the team's player has left (noted with the ship).
	void Execute(int TPS, const int *InvulnerableTicks);

	// A player just joined on Team and got NewShip. Returns the restored
	// ship (already the player's), or 0 when there is nothing to restore.
	// RestoredInvulnerableTicks: the protection the player had left.
	Handle Restore(int Team, Handle NewShip, int &RestoredInvulnerableTicks);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);

private:
	enum { NAME_INTS = 8, WEAPONS = 5, LIVE = 0, SAVED = 1 };

	void Note(int Team, Handle h, int Slot, int InvulnerableTicks);
	char *Text(int *Ints) { return reinterpret_cast<char *>(Ints); }
	const char *Text(const int *Ints) const { return reinterpret_cast<const char *>(Ints); }
	int Index(int Team, int Slot) const { return 2 * Team + Slot; }

	float
		f_first,
		m_Matrix[2 * MAX_TEAMS][16],
		m_Health[2 * MAX_TEAMS],
		m_Ammo[2 * MAX_TEAMS],
		m_LocalAmmo[2 * MAX_TEAMS][WEAPONS],
		f_last;

	Handle
		h_first,
		m_Ship[2 * MAX_TEAMS],
		h_last;

	int
		i_first,
		m_Mode,
		m_TurnCounter,
		m_Valid[2 * MAX_TEAMS],
		m_MissingChecks[MAX_TEAMS],
		m_Score[2 * MAX_TEAMS],
		m_Kills[2 * MAX_TEAMS],
		m_Deaths[2 * MAX_TEAMS],
		m_WeaponMask[2 * MAX_TEAMS],
		m_Invulnerable[2 * MAX_TEAMS],
		m_ODF[2 * MAX_TEAMS][NAME_INTS],
		m_Pilot[2 * MAX_TEAMS][NAME_INTS],
		m_Name[2 * MAX_TEAMS][NAME_INTS],
		m_Weapon[2 * MAX_TEAMS][WEAPONS][NAME_INTS],
		i_last;
};

#endif // PLAYER_RESTORE_H__
