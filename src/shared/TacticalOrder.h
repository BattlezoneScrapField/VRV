#ifndef VRV_TACTICAL_ORDER_H__
#define VRV_TACTICAL_ORDER_H__
#include <stdint.h>
#include <vector>

namespace VrvOrders {
enum Action { Hunt = 1, Defend, Secure, Role, Follow, AutoDeploy };
// An already authorized simulation command. Units are local resolved handles,
// never wire identities. Collection, sender authentication and scheduling are
// adapter responsibilities. Application must validate current ownership again.
struct Command {
	Action action = Hunt;
	int team = 0, mode = 0, repair = 0, share = 0, role = 0;
	std::vector<int32_t> units;
};
}
#endif
