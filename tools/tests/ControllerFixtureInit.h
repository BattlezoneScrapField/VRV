#ifndef VRV_CONTROLLER_FIXTURE_INIT_H__
#define VRV_CONTROLLER_FIXTURE_INIT_H__
#include <vector>
#include <string.h>

// The fixture declarations expose private fields. Clear only plain-data
// regions; controller/vector constructors must retain their ownership.
template<class T, size_t N> inline void InitFixtureStore(T (&store)[N], size_t) {
	memset(store, 0, sizeof(store));
}
template<class T> inline void InitFixtureStore(std::vector<T> &store, size_t initial) {
	store.assign(initial, T());
}
#ifdef UNIT_DEFENSE_H__
inline void InitDefenseFixture(UnitDefense &defense) {
	InitFixtureStore(defense.m_Unit, 192);
	InitFixtureStore(defense.m_Turret, 96);
	defense.m_NumUnits = 0;
	char *begin = (char*)&defense.m_NumTurrets;
	char *end = (char*)&defense.m_SecureMode + sizeof(defense.m_SecureMode);
	memset(begin, 0, end - begin);
	defense.m_FallbackScanTurn = -1;
	defense.m_FallbackScanAll.clear();
}
#endif
#ifdef UNIT_ORDERS_H__
inline void InitOrdersFixture(UnitOrders &orders) {
	memset((void*)&orders, 0, (char*)&orders.m_Defense - (char*)&orders);
	char *begin = (char*)&orders.m_Heal + sizeof(orders.m_Heal);
	memset(begin, 0, (char*)&orders.m_Hunt - begin);
}
#endif
#endif
