#pragma once
// Pure turret target priority classifier: Combat > Pilot > NonCombat.
// Used by EngineTurretTarget.h (native TurretTank / GunTower hooks) and
// UnitDefense.cpp (StationFire) so turrets and gun towers always prioritize
// combat threats in firing range over scavengers, constructors, service trucks,
// extractors, empty ships and non-combat buildings.
#include <cstdint>

namespace vrv { namespace turretprio {

enum class Tier : int {
    Combat = 0,     // Piloted combat vehicles, turrets, gun towers/spires, weapon mines
    Pilot = 1,      // Enemy pilots on foot (CLASS_PERSON)
    NonCombat = 2,  // Scavengers, constructors, service trucks, tugs, empty craft, buildings
};

// Verified 2.0.185 GameObjectClass FourCC signatures ([GameObjectClass + 0x20]).
inline constexpr uint32_t kFourccTurret         = 0x54555252u; // 'TURR' CLASS_TURRET (Gun Tower / Spire)
inline constexpr uint32_t kFourccWeaponMine     = 0x57504e4du; // 'WPNM' CLASS_MINE_WEAPON
inline constexpr uint32_t kFourccScavenger      = 0x53434156u; // 'SCAV' CLASS_SCAVENGER
inline constexpr uint32_t kFourccScavengerH     = 0x53435648u; // 'SCVH' CLASS_SCAVENGERH
inline constexpr uint32_t kFourccConstructor    = 0x434e5354u; // 'CNST' CLASS_CONSTRUCTIONRIG
inline constexpr uint32_t kFourccConstructorT   = 0x434e5454u; // 'CNTT' CLASS_CONSTRUCTIONRIGT
inline constexpr uint32_t kFourccService        = 0x53455256u; // 'SERV' CLASS_SERVICE
inline constexpr uint32_t kFourccServiceH       = 0x53525648u; // 'SRVH' CLASS_SERVICEH
inline constexpr uint32_t kFourccTug            = 0x54554700u; // 'TUG\0' CLASS_TUG
inline constexpr uint32_t kFourccRecyclerVeh    = 0x52454356u; // 'RECV' CLASS_RECYCLERVEHICLE
inline constexpr uint32_t kFourccRecyclerVehH   = 0x52454348u; // 'RECH' CLASS_RECYCLERVEHICLEH
inline constexpr uint32_t kFourccCommVehicle    = 0x43564548u; // 'CVEH' CLASS_COMMVEHICLE
inline constexpr uint32_t kFourccCommVehicleH   = 0x43564348u; // 'CVCH' CLASS_COMMVEHICLEH
inline constexpr uint32_t kFourccDeployBuilding = 0x44424c44u; // 'DBLD' CLASS_DEPLOYBUILDING
inline constexpr uint32_t kFourccDeployBuildingH= 0x44424c48u; // 'DBLH' CLASS_DEPLOYBUILDINGH
inline constexpr uint32_t kFourccDeployable     = 0x4445504cu; // 'DEPL' CLASS_DEPLOYABLE
inline constexpr uint32_t kFourccTrackedDeploy  = 0x544b4450u; // 'TKDP' CLASS_TRACKEDDEPLOYABLE
inline constexpr uint32_t kClassIdPerson        = 3u;

inline bool IsNonCombatSupportFourcc(uint32_t fourcc) {
    switch(fourcc) {
    case kFourccScavenger:
    case kFourccScavengerH:
    case kFourccConstructor:
    case kFourccConstructorT:
    case kFourccService:
    case kFourccServiceH:
    case kFourccTug:
    case kFourccRecyclerVeh:
    case kFourccRecyclerVehH:
    case kFourccCommVehicle:
    case kFourccCommVehicleH:
    case kFourccDeployBuilding:
    case kFourccDeployBuildingH:
    case kFourccDeployable:
    case kFourccTrackedDeploy:
        return true;
    default:
        return false;
    }
}

inline Tier ClassifyTarget(uint32_t fourcc, uint32_t classId, bool isCraft, bool isBuilding, bool hasPilot) {
    (void)isBuilding;
    if(fourcc == kFourccTurret || fourcc == kFourccWeaponMine)
        return Tier::Combat;
    if(isCraft) {
        if(!hasPilot || IsNonCombatSupportFourcc(fourcc))
            return Tier::NonCombat;
        return Tier::Combat;
    }
    if(classId == kClassIdPerson)
        return Tier::Pilot;
    return Tier::NonCombat;
}

inline bool IsBetterCandidate(Tier candTier, float candDistSq, Tier bestTier, float bestDistSq, bool hasBest) {
    if(!hasBest) return true;
    if(static_cast<int>(candTier) != static_cast<int>(bestTier))
        return static_cast<int>(candTier) < static_cast<int>(bestTier);
    return candDistSq < bestDistSq;
}

inline bool ShouldPreempt(Tier currentTier, Tier candidateTier) {
    return static_cast<int>(candidateTier) < static_cast<int>(currentTier);
}

} } // namespace vrv::turretprio
