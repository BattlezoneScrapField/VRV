#pragma once
#include <vector>
#include <cstring>
using Handle=int;
using DPID=unsigned long;
using EjectKillRetCodes=int;
using PreSnipeReturnCodes=int;
using PreGetInReturnCodes=int;
using PrePickupPowerupReturnCodes=int;
struct Matrix {};
struct Vector {};
struct DAMAGE {float value=0;};
constexpr int TRUE=1,FALSE=0,DLLHandled=0,DoEjectPilot=1,DoRespawnSafest=2;
constexpr int PRESNIPE_KILLPILOT=1,PREGETIN_ALLOW=1,PREPICKUPPOWERUP_ALLOW=1;
inline bool IsPlayer(Handle) {return false;}
struct RouteRecord {bool integer;std::vector<char> bytes;};
inline std::vector<RouteRecord> routeRecords;
inline size_t routeCursor=0,writeLimit=10000;
inline bool network=false;
inline bool IsNetworkOn() {return network;}
inline bool Write(int* value,int count) {
    if(count!=1 || routeRecords.size()>=writeLimit) return false;
    RouteRecord record{true,std::vector<char>(sizeof(int))};std::memcpy(record.bytes.data(),value,sizeof(int));
    routeRecords.push_back(record);return true;
}
inline bool Read(int* value,int count) {
    if(count!=1 || routeCursor>=routeRecords.size()) return false;
    const auto& record=routeRecords[routeCursor];
    if(!record.integer || record.bytes.size()!=sizeof(int)) return false;
    std::memcpy(value,record.bytes.data(),sizeof(int));++routeCursor;return true;
}
inline bool Read(char* value,int bytes) {
    if(routeCursor>=routeRecords.size()) return false;
    const auto& record=routeRecords[routeCursor];
    if(record.integer || record.bytes.size()!=static_cast<size_t>(bytes)) return false;
    std::memcpy(value,record.bytes.data(),bytes);++routeCursor;return true;
}
