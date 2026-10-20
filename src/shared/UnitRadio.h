#ifndef UNIT_RADIO_H__
#define UNIT_RADIO_H__

#include <ScriptUtils.h>
#include <vector>

// The radio of the local player's own units. VRV's ODF copies silence every
// order report of the units VRV gives orders to, and keep the game's
// reports in [VrvRadio] (tools/New-AiOverrides.ps1): at priority 0 a unit
// reports VRV's orders as if the player had given them, and VRV gives
// orders all the time. This plays the reports again, as the game would:
//
// - for the player's orders: a command that changed between two of VRV's
//   turns (CpuDirector::Execute) on a unit the player had selected within
//   kSELECTED_SECONDS (the game clears the selection with the order), and
//   that is not the order the player gave it last coming back by itself
//   (a service truck back on Heal All after a repair);
// - with Talkative (Esc > VRV Orders), for VRV's own orders too: a command
//   that changed during VRV's turn;
// - the kill report when the target of such an Attack dies.
//
// One report a turn, the player's first; VRV's only while nothing plays;
// a unit that reported an order of the player's stays quiet for
// kREPORT_GAP_SECONDS, while the game turns the order into its own steps
// (Follow Me becomes Defend near the player).
// Sound only, on the machine of the player whose units they are: no game
// state, nothing saved (lockstep-safe).
class UnitOrders;

class UnitRadio
{
public:
	UnitRadio(void);
	void Init(void);
	// Local presentation only: bridge visual-world selection identities to
	// the sound observer in simulation, without changing any game state.
	static void ObserveSelection(const std::vector<Handle>& Units);

	// Around the turn's orders: changes before them are the player's, the
	// ones during them VRV's.
	void BeforeOrders(int Turn, int TPS, const UnitOrders &Orders);
	void AfterOrders(int Turn, int TPS, const UnitOrders &Orders);

private:
	enum { MAX_UNITS = 256, MAX_TYPES = 160, WAV_SIZE = 40 };
	enum { R_GO, R_GO_OBJECT, R_FOLLOW, R_FOLLOW_ME, R_ATTACK, R_REPAIR, R_RELOAD, R_RESCUE, R_RECYCLE, R_HOLD,
		R_USER1, R_USER2, R_OTHER, R_KILLED, NUM_REPORTS, R_NONE = -1 };

	struct Type
	{
		char odf[64];
		bool radio;                       // it has [VrvRadio]
		char wav[NUM_REPORTS][WAV_SIZE];  // "" none
	};
	struct Unit
	{
		Handle h;
		int type;
		int cmd;        // the command and its target last seen
		Handle who;
		float x, z;     // and its place (Go To)
		int selected;   // turn the player last had it selected, -1 never
		int spawnTurn;  // turn the unit was first seen
		int playerCmd;  // the order the player gave it last
		Handle playerWho;
		Handle attack;  // the target of an Attack whose kill is reported, 0 none
		int reported;   // turn of its last report for a player's order
	};

	void Refresh(int Turn);
	int TypeOf(Handle h);
	bool Changed(const Unit &U, int Cmd, Handle Who, const Vector &Where) const;
	int ReportFor(const Unit &U, int Cmd, Handle Who) const;
	const char *Wav(const Unit &U, int Report) const;
	bool Play(Handle h, const char *Wav, bool Interrupt);
	void Remember(Unit &U, int Cmd, Handle Who, const Vector &Where);

	Type m_Type[MAX_TYPES];
	int m_NumTypes;
	Unit m_Unit[MAX_UNITS];
	int m_NumUnits;
	int m_Team;
	int m_RefreshTurn;
	int m_Sound;          // AudioMessage / DLLAudioHandle playing, 0 none
	bool m_SoundIs3D;     // true when m_Sound came from StartAudio3D
	int m_LastReportTurn; // turn of the last radio report played
	bool m_Spoke;         // a report started this turn
};

#endif // UNIT_RADIO_H__
