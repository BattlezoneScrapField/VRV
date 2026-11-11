#pragma once

// What the computer tactics (CpuTactics::GoAll) do with each craft of a
// raid, patrol, ambush or escort they send to a spot. GoAll runs once a
// second.
//
// T-741: the engine ends a reached Go To with command 0 (CMD_NONE), and the
// old rule then gave the craft the same Go To again every second for as long
// as its group had not moved on (a patrol's centre not within 50 m of the
// waypoint, a raid's not within 130 m of home, an escort while the
// constructor waits). Probe patrolspin (.saipen/evidence/T-741): each new
// Go To at the spot made a scout turn and wobble round the point. A craft
// that stands at its spot with no order (or held by a Stop) is now left
// alone. Not held with a Stop: Stop(h, 1) leaves the command at 0 too, so a
// Stop every second turned it as much as the Go To did (probe run 2).
namespace vrv
{
	namespace tactics
	{
		// A craft within this of its spot has arrived (GoAll spreads a group's
		// spots 12 m apart; the engine stops a scout 1-3 m from the point).
		static const float kAT_SPOT = 20.0f;
		// A Go To still pointing within this of the spot is the same order.
		static const float kSAME_GOTO = 15.0f;

		enum GoStep { GO_KEEP = 0, GO_SEND = 1 };

		// Going: its command is a Go To, WhereOff how far that Go To points
		// from the spot; Idle: no command; Holding: a Stop; AtOff: how far the
		// craft stands from the spot. OldRule: the rule before T-741 (probes).
		inline GoStep NextGo(bool Going, float WhereOff, bool Idle, bool Holding, float AtOff, bool OldRule = false)
		{
			if(Going && (WhereOff < kSAME_GOTO))
				return GO_KEEP;
			if(!OldRule && (AtOff < kAT_SPOT) && (Idle || Holding))
				return GO_KEEP;
			return GO_SEND;
		}
	}
}
