#pragma once
// Pure target priority classifier: Combat > Service > Building > Pilot.
// Pilots (CLASS_ID_PERSON / IsPerson) are ALWAYS lowest priority, last in line.
// Used by EngineTurretTarget.h (native turret, gun tower, and combat unit hooks)
// and the DLL AI target pickers (ObjectScan.h, CpuTactics, UnitDefense) so
// turrets, towers, and combat units always engage combat threats first, then
// scavengers/constructors/service trucks, then buildings, and pilots only when
// no other enemy target is available.
#include <cstdint>
#include <cstring>

namespace vrv { namespace turretprio {

enum class Tier : int {
    Combat = 0,     // Piloted combat vehicles, turrets, gun towers/spires, weapon mines, torpedoes
    Service = 1,    // Scavengers, constructors, service trucks, tugs, empty craft, deployables
    Building = 2,   // Static structures: factories, power plants, armories, silos, extractors
    Pilot = 3,      // Enemy pilots on foot or jetpacking (CLASS_ID_PERSON / IsPerson) — ALWAYS last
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

// Verified 2.0.185 [GameObject + 0x2EC] CLASS_ID_* enum (switch at 0x00EB97B8):
// 0=NONE, 1=CRAFT, 2=VEHICLE, 3=TORPEDO, 4=POWERUP, 5=PERSON, 6=ANIMAL,
// 7=STRUCT, 8=BUILDING, 9=SIGN, 10=SCRAP, 11=DEPOSIT, 12=BEACON.
inline constexpr uint32_t kClassIdTorpedo       = 3u;
inline constexpr uint32_t kClassIdPerson        = 5u;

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

// Same support taxonomy by class label, for the DLL-side target pickers that
// read Get_GOClass strings instead of the engine's FourCC.
inline bool IsSupportClassLabel(const char *cls) {
    if(!cls || !cls[0]) return false;
    static const char *const kSupport[] = {
        "CLASS_SCAVENGER", "CLASS_SCAVENGERH",
        "CLASS_CONSTRUCTIONRIG", "CLASS_CONSTRUCTIONRIGT",
        "CLASS_SERVICE", "CLASS_SERVICEH",
        "CLASS_TUG",
        "CLASS_RECYCLERVEHICLE", "CLASS_RECYCLERVEHICLEH",
        "CLASS_COMMVEHICLE", "CLASS_COMMVEHICLEH",
        "CLASS_DEPLOYBUILDING", "CLASS_DEPLOYBUILDINGH",
        "CLASS_DEPLOYABLE", "CLASS_TRACKEDDEPLOYABLE",
    };
    for(const char *name : kSupport)
        if(std::strcmp(cls, name) == 0) return true;
    return false;
}

inline Tier ClassifyTarget(uint32_t fourcc, uint32_t classId, bool isCraft, bool isBuilding,
    bool hasPilot, bool isPerson = false) {
    if(isPerson || classId == kClassIdPerson)
        return Tier::Pilot;
    if(fourcc == kFourccTurret || fourcc == kFourccWeaponMine || classId == kClassIdTorpedo)
        return Tier::Combat;
    if(isCraft) {
        if(!hasPilot || IsNonCombatSupportFourcc(fourcc))
            return Tier::Service;
        return Tier::Combat;
    }
    if(isBuilding)
        return Tier::Building;
    return Tier::Service;
}

// DLL-side classification: one object handle resolved to its class label, the
// SDK's IsPerson/IsBuilding/HasPilot answers and the craft flag.
inline Tier ClassifyClassLabel(const char *cls, bool isPerson, bool isBuilding, bool isCraft, bool hasPilot) {
    if(isPerson || (cls && std::strcmp(cls, "CLASS_PERSON") == 0))
        return Tier::Pilot;
    // A gun tower/spire and a mobile turret are combat, whatever building flag
    // the engine reports for the fixed one.
    if(cls && (std::strcmp(cls, "CLASS_TURRET") == 0 || std::strcmp(cls, "CLASS_TURRETTANK") == 0))
        return Tier::Combat;
    if(IsSupportClassLabel(cls))
        return Tier::Service;
    if(isCraft)
        return hasPilot ? Tier::Combat : Tier::Service;
    if(isBuilding)
        return Tier::Building;
    return Tier::Service;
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
