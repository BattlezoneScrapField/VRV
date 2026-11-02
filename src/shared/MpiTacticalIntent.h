#ifndef VRV_MPI_TACTICAL_INTENT_H__
#define VRV_MPI_TACTICAL_INTENT_H__
#include "MpiIntent.h"
#include "TacticalOrder.h"

namespace VrvMpi {
// Exact tactical payload schemas. This decoder supplies no transport authority
// or application turn; call it from the journal's proven commit/application path.
// Hunt: [0, mode 0..3, repair 1..50], or [role 8|16|32, 0, 0].
// Defend: []; Secure: [mode 0..2, turret share 10..100].
inline bool ResolveTacticalIntent(const Intent &intent, const ObjectRegistry &registry,
	uint8_t authorizedTeam, uint32_t acceptedRevision, VrvOrders::Command &output)
{
	if(!ValidHeader(intent) || intent.team != authorizedTeam || intent.revision != acceptedRevision ||
		intent.selection.empty()) return false;
	VrvOrders::Command command;
	command.team = intent.team;
	if(intent.action == Hunt) {
		if(intent.values.size() != 3) return false;
		const int role = intent.values[0];
		if(role == 0) {
			if(intent.values[1] < 0 || intent.values[1] > 3 || intent.values[2] < 1 || intent.values[2] > 50) return false;
			command.action = VrvOrders::Hunt; command.mode = intent.values[1]; command.repair = intent.values[2];
		} else {
			if((role != 8 && role != 16 && role != 32 && role != 64) || intent.values[1] || intent.values[2]) return false;
			command.action = VrvOrders::Role; command.role = role;
		}
	} else if(intent.action == Defend) {
		if(!intent.values.empty()) return false;
		command.action = VrvOrders::Defend;
	} else if(intent.action == Secure) {
		if(intent.values.size() != 2 || intent.values[0] < 0 || intent.values[0] > 2 ||
			intent.values[1] < 10 || intent.values[1] > 100) return false;
		command.action = VrvOrders::Secure; command.mode = intent.values[0]; command.share = intent.values[1];
	} else return false; // Other action families need their own typed simulation adapters.
	if(!ResolveSelection(registry,intent,command.units)) return false;
	output = std::move(command);
	return true;
}
}
#endif
