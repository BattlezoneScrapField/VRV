#include "WeaponFx.h"
#include "EngineWeaponRefresh.h"
#include "RuntimeFx.h"
#include "TurretPriority.h"
#include "IdleAutoDefend.h"
#include "GotoMarker.h"
#include "AutoBuildLoadout.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

namespace {
int checks = 0;
void Check(bool ok, const char *why) {
    ++checks;
    if (!ok) {
        std::fprintf(stderr, "FAIL SessionFixesTests: %s\n", why);
        std::exit(1);
    }
}
}

int main() {
    // 1. WeaponFx RetargetSectionRefs & EngineWeaponRefresh::Prepare (minigun preloaded FX)
    {
        const std::string odf =
            "[ExplosionClass]\n"
            "particleClass1 = \"xbulcar.core\"\n"
            "particleClass2 = \"xbulcar.sparks\"\n"
            "particleClass3 = \"otherfx.smoke\"\n"
            "[core]\n"
            "simulateBase = \"sim_null\"\n"
            "[sparks]\n"
            "simulateBase = \"sim_null\"\n";
        const std::string retargeted = vrv::runtime::weaponfx::RetargetSectionRefs(odf, "xbulcar", "vrvd_gun_xbulcar");
        Check(retargeted.find("\"vrvd_gun_xbulcar.core\"") != std::string::npos,
              "RetargetSectionRefs rewrites self-referenced particleClass1 to alias stem");
        Check(retargeted.find("\"vrvd_gun_xbulcar.sparks\"") != std::string::npos,
              "RetargetSectionRefs rewrites self-referenced particleClass2 to alias stem");
        Check(retargeted.find("\"otherfx.smoke\"") != std::string::npos,
              "RetargetSectionRefs preserves external section references");

        std::map<std::string, std::string> projected;
        projected["xbulcar.odf"] = odf;
        projected["bullet.odf"] = "[OrdnanceClass]\nxplGround = \"xbulcar\"\nrenderName = \"bullet.render\"\n[render]\n";
        projected["gchain_c.odf"] = "[WeaponClass]\nflashName = \"gchain_c.flash\"\n[flash]\n";
        std::set<std::string> preloaded = { "xbulcar", "bullet", "gchain_c" };
        auto plan = vrv::weaponrefresh::Prepare(projected, [&](const std::string &stem) {
            return preloaded.count(stem) != 0;
        });
        Check(projected.count("vrvrfx_xbulcar.odf") == 1,
              "Prepare stages fresh shadow ODF for preloaded explosion");
        Check(projected.at("vrvrfx_xbulcar.odf").find("\"vrvrfx_xbulcar.core\"") != std::string::npos,
              "Prepare retargets shadow explosion section references");
        Check(plan.explosions.size() == 1 && plan.explosions[0].stem == "xbulcar" &&
              plan.explosions[0].shadowStem == "vrvrfx_xbulcar",
              "Prepare records explosion shadow mapping");
        Check(plan.ordnances.size() == 1 && plan.ordnances[0].stem == "bullet" &&
              plan.ordnances[0].xplGround == "vrvrfx_xbulcar" &&
              plan.ordnances[0].renderName == "vrvrfx_bullet.render",
              "Prepare records ordnance explosion and render shadow mappings");
        Check(plan.weapons.size() == 1 && plan.weapons[0].stem == "gchain_c" &&
              plan.weapons[0].flashName == "vrvrfx_gchain_c.flash",
              "Prepare records weapon muzzle flash shadow mapping");
    }

    // 2. Constructor Empty Scout: Recycler buildTime + buildItem injection
    {
        std::map<std::string, std::string> originals;
        originals["ivscout.odf"] = "[GameObjectClass]\nclassLabel = \"wingman\"\nscrapCost = 50\nbuildTime = 15.0\n";
        originals["ivscout_vsr.odf"] = "[GameObjectClass]\nclassLabel = \"ivscout\"\nbuildTime = 10.0\n";
        originals["ivcons.odf"] = "[GameObjectClass]\nclassLabel = \"constructionrig\"\n[ConstructionRigClass]\nbuildItem1 = \"ibpgen\"\nbuildItem2 = \"ibfact\"\n";
        originals["ivcons_vsr.odf"] = "[GameObjectClass]\nclassLabel = \"ivcons\"\n[ConstructionRigClass]\n"
            "buildItem1 = \"ibpgen_vsr\"\nbuildItem2 = \"ibfact_vsr\"\nbuildItem3 = \"ibcbun_vsr\"\n"
            "buildItem4 = \"ibarmo_vsr\"\nbuildItem5 = \"ibsbay_vsr\"\nbuildItem6 = \"ibgtow_vsr\"\n"
            "buildItem7 = \"ibtrain_vsr\"\nbuildItem8 = \"ibbomb_vsr\"\nbuildItem9 = \"ibtcen_vsr\"\n";
        originals["ivconscpu.odf"] = "[GameObjectClass]\nclassLabel = \"constructionrig\"\n[ConstructionRigClass]\nbuildItem1 = \"ibpgen\"\n";
        originals["ivconsfull.odf"] = "[GameObjectClass]\nclassLabel = \"constructionrig\"\n[ConstructionRigClass]\n"
            "buildItem1=\"a\"\nbuildItem2=\"b\"\nbuildItem3=\"c\"\nbuildItem4=\"d\"\nbuildItem5=\"e\"\n"
            "buildItem6=\"f\"\nbuildItem7=\"g\"\nbuildItem8=\"h\"\nbuildItem9=\"i\"\nbuildItem10=\"j\"\n";
        auto read = [&](const std::string &name) -> std::string {
            auto it = originals.find(vrv::runtime::Lower(name));
            return it != originals.end() ? it->second : std::string();
        };
        std::map<std::string, std::string> scouts;
        const int scoutCount = vrv::runtime::ProjectConstructorScouts(originals, scouts);
        Check(scoutCount == 2 && scouts.count("ivrvscouts.odf") == 1 && scouts.count("ivrvscoutv.odf") == 1,
              "ProjectConstructorScouts emits stock and VSR aliases");
        Check(scouts.at("ivrvscouts.odf").find("buildTime = 15") != std::string::npos,
              "stock Empty Scout inherits 15s Recycler buildTime");
        Check(scouts.at("ivrvscoutv.odf").find("buildTime = 10") != std::string::npos,
              "VSR Empty Scout inherits 10s Recycler buildTime");
        Check(scouts.at("ivrvscoutv.odf").find("buildRequire = \"N\"") != std::string::npos,
              "Empty Scout allows placement on any terrain via buildRequire=N");

        std::map<std::string, std::string> rigProjected = scouts;
        vrv::runtime::ProjectConstructorBuildItems(originals, rigProjected, read);
        Check(rigProjected.count("ivcons.odf") == 1 &&
              rigProjected.at("ivcons.odf").find("buildItem3 = \"ivrvscouts\"") != std::string::npos,
              "stock ISDF constructor receives ivrvscouts in first free slot");
        Check(rigProjected.count("ivcons_vsr.odf") == 1 &&
              rigProjected.at("ivcons_vsr.odf").find("buildItem10 = \"ivrvscoutv\"") != std::string::npos,
              "VSR ISDF constructor receives ivrvscoutv in slot 10");
        Check(rigProjected.count("ivconscpu.odf") == 0,
              "CPU constructor rigs are never modified");
        Check(rigProjected.count("ivconsfull.odf") == 0,
              "full 10-slot constructor rigs are never clobbered");
    }

    // 3. TurretPriority: combat units always outrank pilots and non-combat targets
    {
        using namespace vrv::turretprio;
        Check(ClassifyTarget(0x57494e47u, 1u, true, false, true) == Tier::Combat, "Piloted Wingman is Combat");
        Check(ClassifyTarget(0x57494e47u, 1u, true, false, false) == Tier::NonCombat, "Empty Wingman is NonCombat");
        Check(ClassifyTarget(kFourccTurret, 0u, false, true, false) == Tier::Combat, "Gun Tower / Spire is Combat");
        Check(ClassifyTarget(kFourccWeaponMine, 0u, false, false, false) == Tier::Combat, "Weapon Mine is Combat");
        Check(ClassifyTarget(0u, kClassIdPerson, false, false, false) == Tier::Pilot, "Person is Pilot");
        Check(ClassifyTarget(kFourccScavenger, 1u, true, false, true) == Tier::NonCombat, "Scavenger is NonCombat");
        Check(ClassifyTarget(kFourccConstructor, 1u, true, false, true) == Tier::NonCombat, "Constructor is NonCombat");
        Check(ClassifyTarget(kFourccService, 1u, true, false, true) == Tier::NonCombat, "Service Truck is NonCombat");
        Check(ClassifyTarget(kFourccRecyclerVeh, 1u, true, false, true) == Tier::NonCombat, "Recycler is NonCombat");
        Check(ClassifyTarget(0x5047454eu, 0u, false, true, false) == Tier::NonCombat, "Building is NonCombat");
        Check(IsBetterCandidate(Tier::Combat, 10000.0f, Tier::Pilot, 100.0f, true),
              "Combat outranks closer Pilot");
        Check(IsBetterCandidate(Tier::Pilot, 10000.0f, Tier::NonCombat, 100.0f, true),
              "Pilot outranks closer NonCombat");
        Check(ShouldPreempt(Tier::NonCombat, Tier::Combat), "Combat target preempts NonCombat target");
        Check(ShouldPreempt(Tier::Pilot, Tier::Combat), "Combat target preempts Pilot target");
        Check(!ShouldPreempt(Tier::Combat, Tier::Combat), "Combat target is not preempted by another Combat target");
        Check(!ShouldPreempt(Tier::Combat, Tier::NonCombat), "NonCombat never preempts Combat");
    }

    // 4. IdleAutoDefend: 5-minute safe idle triggers Defend, resets on enemy/move/combat
    {
        vrv::idledefend::Tracker tr;
        const int tps = 20;
        auto tick = [&](int h, int sec, float x, float z, float shot, bool elig, bool safe) {
            tr.BeginSweep();
            const bool fired = tr.Observe(h, x, z, shot, elig, safe, sec * tps, tps);
            tr.EndSweep();
            return fired;
        };
        Check(!tick(100, 0, 10.0f, 20.0f, 0.0f, true, true), "starts tracking at t=0");
        Check(!tick(100, 299, 12.0f, 22.0f, 0.0f, true, true), "does not trigger before 300s");
        Check(tick(100, 300, 12.0f, 22.0f, 0.0f, true, true), "triggers Defend at >= 300s safe idle");
        Check(!tick(100, 305, 12.0f, 22.0f, 0.0f, true, true), "respects retry backoff after trigger");
        // Moving > 14m resets the timer
        Check(!tick(101, 0, 0.0f, 0.0f, 0.0f, true, true), "unit 101 starts at t=0");
        Check(!tick(101, 200, 20.0f, 0.0f, 0.0f, true, true), "moving 20m resets anchor and clock");
        Check(!tick(101, 450, 20.0f, 0.0f, 0.0f, true, true), "250s after move is still below 300s");
        Check(tick(101, 501, 20.0f, 0.0f, 0.0f, true, true), "301s after move triggers Defend");
        // Enemy nearby resets timer
        Check(!tick(102, 0, 0.0f, 0.0f, 0.0f, true, true), "unit 102 starts at t=0");
        Check(!tick(102, 250, 0.0f, 0.0f, 0.0f, true, false), "enemy nearby clears safe idle");
        Check(!tick(102, 400, 0.0f, 0.0f, 0.0f, true, true), "restarts clock once safe again");
        Check(tick(102, 701, 0.0f, 0.0f, 0.0f, true, true), "triggers 300s after becoming safe again");
    }

    // 5. GotoMarker: 3D world marker passes + 2D dashed Map Radar + 3D Cockpit Radar clipping
    {
        auto flat = [](float, float) { return 10.0f; };
        vrv::gotomarker::Mesh ground, sky;
        vrv::gotomarker::IconMesh icon;
        Check(vrv::gotomarker::BuildWorldMarkerPasses(
                  { 100.0f, 10.0f, 200.0f }, { 100.0f, 60.0f, 140.0f },
                  2, 1.0f, true, 0.5f, 0.5f, flat, ground, sky, icon),
              "BuildWorldMarkerPasses succeeds for F2 unit with icon texture");
        Check(ground.vertexCount > 60 && ground.indexCount > 120,
              "ground pass builds glow disc, 8-segment ring, and cyan crosshair");
        Check(sky.vertexCount > 30 && sky.indexCount > 60,
              "sky pass builds down-arrow and F2 label");
        Check(icon.vertexCount == 4 && icon.indexCount == 12,
              "icon pass builds double-sided billboard quad for unit hologram");
        Check(ground.vertexCount <= static_cast<int>(ground.vertices.size()) &&
              sky.vertexCount <= static_cast<int>(sky.vertices.size()),
              "every pass fits strictly inside standard vrv::marker::Mesh capacity");

        // 2D dashed polyline & green '+' cross
        const float px[3] = { 0.0f, 30.0f, 60.0f };
        const float py[3] = { 0.0f, 0.0f, 40.0f };
        std::vector<vrv::gotomarker::Line2D> dashes, cross;
        vrv::gotomarker::BuildDashedPolyline2D(px, py, 3, 6.0f, 4.5f, dashes);
        vrv::gotomarker::BuildPlusCross2D(60.0f, 40.0f, 4.5f, cross);
        Check(dashes.size() >= 6, "BuildDashedPolyline2D emits multiple dashes along polyline");
        Check(cross.size() == 4, "BuildPlusCross2D emits 2px horizontal and vertical bars");

        // 3D Cockpit Radar circle clipping & route generation
        float x1 = 0, z1 = 0, x2 = 0, z2 = 0;
        Check(vrv::gotomarker::ClipSegmentToCircle(-200.0f, 0.0f, 200.0f, 0.0f, 0.0f, 0.0f, 100.0f, x1, z1, x2, z2),
              "ClipSegmentToCircle clips chord crossing radar disc");
        Check(std::fabs(x1 - (-100.0f)) < 0.1f && std::fabs(x2 - 100.0f) < 0.1f,
              "ClipSegmentToCircle endpoints land exactly on circle boundary");
        Check(!vrv::gotomarker::ClipSegmentToCircle(200.0f, 200.0f, 300.0f, 200.0f, 0.0f, 0.0f, 100.0f, x1, z1, x2, z2),
              "ClipSegmentToCircle rejects segments outside radar disc");

        vrv::radarroutes::Snapshot snap{};
        snap.count = 1;
        snap.routes[0].unit = 42;
        snap.routes[0].count = 2;
        snap.routes[0].x[0] = 0.0f; snap.routes[0].z[0] = 0.0f;
        snap.routes[0].x[1] = 80.0f; snap.routes[0].z[1] = 0.0f;
        snap.routes[0].destX = 80.0f; snap.routes[0].destZ = 0.0f;
        snap.routes[0].hasDest = true;
        vrv::radarroutes::Publish(snap);
        vrv::radarroutes::Snapshot copy{};
        vrv::radarroutes::Copy(copy);
        Check(copy.count == 1 && copy.routes[0].unit == 42, "radarroutes Publish/Copy round-trips cleanly");

        std::vector<vrv::gotomarker::Line3D> cockpitLines;
        vrv::gotomarker::BuildCockpitRadarRoutes(copy, 0.0f, 0.0f, 200.0f, cockpitLines);
        Check(cockpitLines.size() >= 4, "BuildCockpitRadarRoutes produces dashed route and destination '+'");
        vrv::radarroutes::Clear();
        vrv::radarroutes::Copy(copy);
        Check(copy.count == 0, "radarroutes Clear empties snapshot");
        // Verify F10 label fits inside MeshStorage<280, 420> without clipping.
        vrv::gotomarker::Mesh g10, s10;
        vrv::gotomarker::IconMesh i10;
        const bool ok10 = vrv::gotomarker::BuildWorldMarkerPasses(
            { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 10, 1.0f, false, 0.5f, 0.5f,
            [](float, float) { return 10.0f; }, g10, s10, i10);
        Check(ok10 && s10.vertexCount < 280 && s10.indexCount < 420 && s10.indexCount == 366,
              "BuildWorldMarkerPasses fits F10 label inside MeshStorage<280, 420> without clipping");
    }

    // 6. AutoBuildLoadout: "<odf>:%X" team-clone resolution preserves Factory/Recycler weapon mods
    {
        char buf[64] = "";
        Check(vrv::autobuild::FormatTeamOdf("ivtank_vsr", 1, buf, sizeof(buf)) && std::string(buf) == "ivtank_vsr:1",
              "FormatTeamOdf formats team 1 with :1");
        Check(vrv::autobuild::FormatTeamOdf("ivtank_vsr", 10, buf, sizeof(buf)) && std::string(buf) == "ivtank_vsr:A",
              "FormatTeamOdf formats team 10 with uppercase hex :A matching Factory::Init %s:%X");
        Check(vrv::autobuild::FormatTeamOdf("ivscout_vsr:3", 15, buf, sizeof(buf)) && std::string(buf) == "ivscout_vsr:F",
              "FormatTeamOdf strips existing suffix and formats team 15 with :F");
        Check(!vrv::autobuild::FormatTeamOdf("ivtank_vsr", 0, buf, sizeof(buf)) &&
              !vrv::autobuild::FormatTeamOdf("ivtank_vsr", 16, buf, sizeof(buf)),
              "FormatTeamOdf rejects out-of-range team numbers 0 and 16");
        auto resHit = vrv::autobuild::ResolveBuild("ivtank_vsr", 1, 55, [](const char *odf, int &cost) {
            if (std::string(odf) == "ivtank_vsr:1") { cost = 66; return true; }
            return false;
        });
        Check(resHit.usesTeamClone && resHit.odf == "ivtank_vsr:1" && resHit.scrapCost == 66,
              "ResolveBuild uses team clone and live customCost when present");
        auto resMiss = vrv::autobuild::ResolveBuild("ivtank_vsr", 1, 55, [](const char *, int &) { return false; });
        Check(!resMiss.usesTeamClone && resMiss.odf == "ivtank_vsr" && resMiss.scrapCost == 55,
              "ResolveBuild falls back cleanly to base ODF and default cost when no clone exists");
    }

    std::printf("PASS: %d session-fixes checks (weapon refresh, constructor scout, turret priority, idle auto-defend, goto marker, radar routes & autobuild loadouts).\n", checks);
    return 0;
}
