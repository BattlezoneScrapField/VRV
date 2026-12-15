#include "WeaponFx.h"
#include "EngineWeaponRefresh.h"
#include "RuntimeFx.h"
#include "TurretPriority.h"
#include "IdleAutoDefend.h"
#include "GotoMarker.h"
#include "EngineMapRoutes.h"
#include "AutoBuildLoadout.h"
#include "ArcNoMorph.h"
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

    // 3. TurretPriority: Combat (0) > Service (1) > Building (2) > Pilot (3) — pilots ALWAYS lowest priority
    {
        using namespace vrv::turretprio;
        Check(kClassIdTorpedo == 3u && kClassIdPerson == 5u,
              "Verified 2.0.185 class IDs: Torpedo=3, Person=5");
        Check(ClassifyTarget(0x57494e47u, 1u, true, false, true) == Tier::Combat, "Piloted Wingman is Combat");
        Check(ClassifyTarget(0x57494e47u, 1u, true, false, false) == Tier::Service, "Empty Wingman is Service");
        Check(ClassifyTarget(kFourccTurret, 8u, false, true, false) == Tier::Combat, "Gun Tower / Spire is Combat");
        Check(ClassifyTarget(kFourccWeaponMine, 7u, false, false, false) == Tier::Combat, "Weapon Mine is Combat");
        Check(ClassifyTarget(0u, kClassIdTorpedo, false, false, false) == Tier::Combat, "Torpedo (classId 3) is Combat");
        Check(ClassifyTarget(0u, kClassIdPerson, false, false, false) == Tier::Pilot, "Person by classId 5 is Pilot");
        Check(ClassifyTarget(0u, 0u, false, false, false, true) == Tier::Pilot, "Person by vtable IsPerson is Pilot");
        Check(ClassifyTarget(kFourccScavenger, 1u, true, false, true) == Tier::Service, "Scavenger is Service");
        Check(ClassifyTarget(kFourccConstructor, 1u, true, false, true) == Tier::Service, "Constructor is Service");
        Check(ClassifyTarget(kFourccService, 1u, true, false, true) == Tier::Service, "Service Truck is Service");
        Check(ClassifyTarget(kFourccRecyclerVeh, 1u, true, false, true) == Tier::Service, "Recycler is Service");
        Check(ClassifyTarget(0x5047454eu, 8u, false, true, false) == Tier::Building, "Building is Building");
        Check(IsBetterCandidate(Tier::Combat, 10000.0f, Tier::Service, 100.0f, true),
              "Combat outranks closer Service");
        Check(IsBetterCandidate(Tier::Service, 10000.0f, Tier::Building, 100.0f, true),
              "Service outranks closer Building");
        Check(IsBetterCandidate(Tier::Building, 10000.0f, Tier::Pilot, 100.0f, true),
              "Building outranks closer Pilot");
        Check(IsBetterCandidate(Tier::Combat, 10000.0f, Tier::Pilot, 10.0f, true),
              "Combat outranks much closer Pilot");
        Check(!IsBetterCandidate(Tier::Pilot, 10.0f, Tier::Building, 10000.0f, true),
              "Closer Pilot never outranks Building");
        Check(!IsBetterCandidate(Tier::Pilot, 10.0f, Tier::Combat, 10000.0f, true),
              "Closer Pilot never outranks Combat");
        Check(ShouldPreempt(Tier::Service, Tier::Combat), "Combat target preempts Service target");
        Check(ShouldPreempt(Tier::Building, Tier::Combat), "Combat target preempts Building target");
        Check(ShouldPreempt(Tier::Pilot, Tier::Combat), "Combat target preempts Pilot target");
        Check(ShouldPreempt(Tier::Building, Tier::Service), "Service target preempts Building target");
        Check(ShouldPreempt(Tier::Pilot, Tier::Service), "Service target preempts Pilot target");
        Check(ShouldPreempt(Tier::Pilot, Tier::Building), "Building target preempts Pilot target");
        Check(!ShouldPreempt(Tier::Combat, Tier::Combat), "Combat target is not preempted by another Combat target");
        Check(!ShouldPreempt(Tier::Combat, Tier::Service), "Service never preempts Combat");
        Check(!ShouldPreempt(Tier::Combat, Tier::Pilot), "Pilot never preempts Combat");
        Check(!ShouldPreempt(Tier::Service, Tier::Pilot), "Pilot never preempts Service");
        Check(!ShouldPreempt(Tier::Service, Tier::Building), "Building never preempts Service");
        // DLL-side class-label classifier used by the AI target pickers.
        Check(ClassifyClassLabel("CLASS_SCAVENGER", false, false, true, true) == Tier::Service,
              "Class label: scavenger is Service");
        Check(ClassifyClassLabel("CLASS_SERVICEH", false, false, true, true) == Tier::Service,
              "Class label: heavy service truck is Service");
        Check(ClassifyClassLabel("CLASS_CONSTRUCTIONRIG", false, false, true, true) == Tier::Service,
              "Class label: constructor is Service");
        Check(ClassifyClassLabel("CLASS_TUG", false, false, true, true) == Tier::Service,
              "Class label: tug is Service");
        Check(ClassifyClassLabel("CLASS_ASSAULTTANK", false, false, true, true) == Tier::Combat,
              "Class label: piloted assault tank is Combat");
        Check(ClassifyClassLabel("CLASS_TURRET", false, true, false, false) == Tier::Combat,
              "Class label: gun tower is Combat even with the building flag");
        Check(ClassifyClassLabel("CLASS_TURRETTANK", false, false, true, true) == Tier::Combat,
              "Class label: mobile turret is Combat");
        Check(ClassifyClassLabel("CLASS_FACTORY", false, true, false, false) == Tier::Building,
              "Class label: factory is Building");
        Check(ClassifyClassLabel("CLASS_EXTRACTOR", false, true, false, false) == Tier::Building,
              "Class label: extractor is Building");
        Check(ClassifyClassLabel("CLASS_DEPLOYBUILDING", false, true, false, false) == Tier::Service,
              "Class label: deploy building is Service");
        Check(ClassifyClassLabel("CLASS_PERSON", true, false, false, false) == Tier::Pilot,
              "Class label: pilot is Pilot");
        Check(ClassifyClassLabel("CLASS_WINGMAN", false, false, true, false) == Tier::Service,
              "Class label: empty combat craft is Service");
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

    // 5a. T-1093: which route legs get the 3D mark. A scavenger's trip to a
    // scrap pool is marked like a Go To; build sites only in All.
    {
        using namespace vrv::gotomarker;
        Check(MarksLeg(0, kLegGoTo, true, false), "Move marks the last Go To point");
        Check(!MarksLeg(0, kLegGoTo, false, false), "Move skips queued Go To points");
        Check(MarksLeg(0, kLegPool, true, false), "Move marks a scavenger's pool trip");
        Check(!MarksLeg(0, kLegBuild, true, false), "Move skips build sites");
        Check(!MarksLeg(0, kLegGoTo, true, true), "Move skips a unit target");
        Check(MarksLeg(1, kLegGoTo, false, false), "Waypt marks queued Go To points");
        Check(MarksLeg(1, kLegPool, true, false), "Waypt marks a scavenger's pool trip");
        Check(!MarksLeg(1, kLegBuild, true, false), "Waypt skips build sites");
        Check(!MarksLeg(1, kLegPool, true, true), "Waypt skips a unit target");
        Check(MarksLeg(2, kLegBuild, false, false), "All marks build sites");
        Check(MarksLeg(2, kLegPool, true, false), "All marks pool trips");
        Check(!MarksLeg(2, kLegGoTo, true, true), "All skips a unit target");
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

        // Styled 3D Goto Marker passes: all ring/crosshair/arrow/icon/beam/anim/label options fit cleanly
        {
            vrv::gotomarker::Mesh sg, ss, sl;
            vrv::gotomarker::IconMesh si;
            vrv::gotomarker::Style offStyle{};
            offStyle.enabled = false;
            Check(!vrv::gotomarker::BuildStyledWorldMarkerPasses(
                      { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 2, 0, 1.0f, true, 0.0f,
                      offStyle, 0.5f, 0.5f, flat, sg, ss, si, sl),
                  "BuildStyledWorldMarkerPasses returns false when disabled");

            // Worst-case geometry density: F10 + Dbl ring + Str crosshair + Glow + Cone Beam + Halo arrow + Star crest
            vrv::gotomarker::Style heavy{};
            heavy.ringStyle = 4;   // Dbl
            heavy.crossStyle = 6;  // Str (8-ray star)
            heavy.glowOn = true;
            heavy.beamStyle = 4;   // Cone
            heavy.beamHeightPct = 200;
            heavy.beamAlphaPct = 70;
            heavy.arrowStyle = 6;  // Hlo (10-seg halo)
            heavy.iconMode = 4;    // Star crest
            heavy.animMode = 4;    // Wave
            heavy.labelOn = true;
            heavy.labelBackPct = 60;
            const bool okHeavy = vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 10, 0, 1.0f, false, 1.25f,
                heavy, 0.5f, 0.5f, flat, sg, ss, si, sl);
            Check(okHeavy &&
                  sg.vertexCount > 120 && sg.vertexCount <= 280 && sg.indexCount <= 420 &&
                  ss.vertexCount >= 56 && ss.vertexCount <= 280 && ss.indexCount <= 420 &&
                  si.vertexCount == 0 &&
                  sl.vertexCount > 100 && sl.vertexCount <= 280 && sl.indexCount == 336,
                  "BuildStyledWorldMarkerPasses fits worst-case F10 + Dbl + Str + Cone + Halo + Star cleanly in 4 passes");

            // Test every ring style (0..7), crosshair style (0..6), arrow style (0..6), beam (0..4), icon (0..4)
            for (int ring = 0; ring <= 7; ++ring) {
                vrv::gotomarker::Style st{};
                st.glowOn = false; st.crossStyle = 0; st.arrowStyle = 0; st.iconMode = 0; st.labelOn = false;
                st.ringStyle = ring;
                const bool built = vrv::gotomarker::BuildStyledWorldMarkerPasses(
                    { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 1, 0, 1.0f, true, 0.5f,
                    st, 0.5f, 0.5f, flat, sg, ss, si, sl);
                Check(built == (ring > 0) && (ring == 0 ? sg.vertexCount == 0 : sg.vertexCount > 0),
                      "each 3DMark outer shape (Off/Sg8/Sg4/Sld/Dbl/Hex/Sqr/Tri) builds expected ground geometry");
            }
            for (int crossSt = 0; crossSt <= 6; ++crossSt) {
                vrv::gotomarker::Style st{};
                st.glowOn = false; st.ringStyle = 0; st.arrowStyle = 0; st.iconMode = 0; st.labelOn = false;
                st.crossStyle = crossSt;
                const bool built = vrv::gotomarker::BuildStyledWorldMarkerPasses(
                    { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 1, 0, 1.0f, true, 0.5f,
                    st, 0.5f, 0.5f, flat, sg, ss, si, sl);
                Check(built == (crossSt > 0) && (crossSt == 0 ? sg.vertexCount == 0 : sg.vertexCount > 0),
                      "each 3DMark crosshair style (Off/Pls/X/Dia/Dot/Rng/Str) builds expected ground geometry");
            }
            for (int arr = 0; arr <= 6; ++arr) {
                vrv::gotomarker::Style st{};
                st.glowOn = false; st.ringStyle = 0; st.crossStyle = 0; st.iconMode = 0; st.labelOn = false;
                st.arrowStyle = arr;
                const bool built = vrv::gotomarker::BuildStyledWorldMarkerPasses(
                    { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 1, 0, 1.0f, true, 0.5f,
                    st, 0.5f, 0.5f, flat, sg, ss, si, sl);
                Check(built == (arr > 0) && (arr == 0 ? ss.vertexCount == 0 : ss.vertexCount > 0),
                      "each 3DMark pointer style (Off/Arr/Chv/Pin/Spk/Orb/Hlo) builds expected sky geometry");
            }
            for (int beam = 0; beam <= 4; ++beam) {
                vrv::gotomarker::Style st{};
                st.glowOn = false; st.ringStyle = 0; st.crossStyle = 0; st.arrowStyle = 0; st.iconMode = 0; st.labelOn = false;
                st.beamStyle = beam;
                const bool built = vrv::gotomarker::BuildStyledWorldMarkerPasses(
                    { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 1, 0, 1.0f, true, 0.5f,
                    st, 0.5f, 0.5f, flat, sg, ss, si, sl);
                Check(built == (beam > 0) && (beam == 0 ? ss.vertexCount == 0 : ss.vertexCount == 8),
                      "each 3DMark beam style (Off/Thin/Med/Wide/Cone) builds expected light pillar");
            }
            for (int ic = 2; ic <= 4; ++ic) {
                vrv::gotomarker::Style st{};
                st.glowOn = false; st.ringStyle = 0; st.crossStyle = 0; st.arrowStyle = 0; st.labelOn = false;
                st.iconMode = ic;
                const bool built = vrv::gotomarker::BuildStyledWorldMarkerPasses(
                    { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 1, 0, 1.0f, true, 0.5f,
                    st, 0.5f, 0.5f, flat, sg, ss, si, sl);
                Check(built && ss.vertexCount > 0 && si.vertexCount == 0,
                      "geometric icon crests (Diam/Hex/Star) emit procedural sky geometry");
            }

            // Independent layer colors (red ring, yellow arrow, purple label) & label lift
            vrv::gotomarker::Style layerCol{};
            layerCol.glowOn = false; layerCol.crossStyle = 0; layerCol.iconMode = 0;
            layerCol.color = 2;      // Grn main
            layerCol.ringColor = 5;  // Red ring
            layerCol.arrowColor = 4; // Yel arrow
            layerCol.labelColor = 7; // Pur label
            layerCol.labelBackPct = 0;
            layerCol.labelLiftPct = 150;
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 2, 0, 1.0f, false, 0.0f,
                layerCol, 0.5f, 0.5f, flat, sg, ss, si, sl);
            Check(sg.vertices[0].r > 0.95f && sg.vertices[0].g < 0.30f &&
                  ss.vertices[0].r > 0.95f && ss.vertices[0].g > 0.85f && ss.vertices[0].b < 0.25f &&
                  sl.vertices[0].b > 0.95f && sl.vertices[0].r > 0.70f,
                  "3DMark ring, arrow and label accept independent per-layer colours");

            // Icon tint modes: True (1) stays white RGB=1,1,1; Match (2) matches main red RGB; labelBackPct=0 skips badge quad
            vrv::gotomarker::Style trueTint{};
            trueTint.color = 5; // Red
            trueTint.iconMode = 1;
            trueTint.iconTintMode = 1; // True
            trueTint.labelBackPct = 0;
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 10, 0, 1.0f, true, 0.0f,
                trueTint, 0.5f, 0.5f, flat, sg, ss, si, sl);
            Check(si.vertexCount == 4 && si.vertices[0].r > 0.99f && si.vertices[0].g > 0.99f && si.vertices[0].b > 0.99f &&
                  sl.indexCount == 324,
                  "True icon tint keeps natural white vertex RGB and labelBackPct=0 omits dark badge quad");

            vrv::gotomarker::Style matchTint = trueTint;
            matchTint.iconTintMode = 2; // Match
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 2, 0, 1.0f, true, 0.0f,
                matchTint, 0.5f, 0.5f, flat, sg, ss, si, sl);
            Check(si.vertexCount == 4 && si.vertices[0].r > 0.95f && si.vertices[0].g < 0.30f,
                  "Match icon tint applies saturated main color to unit sprite");

            // Animation Spin rotates outer ring vertices between t=0 and t=1; Pulse moves arrow height
            vrv::gotomarker::Style animSt{};
            animSt.animMode = 3; animSt.glowOn = false; animSt.crossStyle = 0; animSt.iconMode = 0; animSt.labelOn = false;
            vrv::gotomarker::Mesh ag0, as0, ag1, as1;
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 1, 0, 1.0f, false, 0.0f,
                animSt, 0.5f, 0.5f, flat, ag0, as0, si, sl);
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 100.0f, 10.0f, 100.0f }, { 0.0f, 40.0f, 0.0f }, 1, 0, 1.0f, false, 0.6f,
                animSt, 0.5f, 0.5f, flat, ag1, as1, si, sl);
            Check(std::fabs(ag0.vertices[0].x - ag1.vertices[0].x) > 0.05f &&
                  std::fabs(as0.vertices[0].y - as1.vertices[0].y) > 0.05f,
                  "Spin rotates outer ring and Pulse bobs arrow height over time");

            // distScalePct=0 stays constant size at near vs far camera; distScalePct=100 grows with distance
            vrv::gotomarker::Style fixedDist{};
            fixedDist.glowOn = false; fixedDist.crossStyle = 0; fixedDist.arrowStyle = 0; fixedDist.iconMode = 0; fixedDist.labelOn = false;
            fixedDist.distScalePct = 0;
            vrv::gotomarker::Mesh dn, df;
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 0.0f, 10.0f, 0.0f }, { 0.0f, 30.0f, 30.0f }, 1, 0, 1.0f, false, 0.0f,
                fixedDist, 0.5f, 0.5f, flat, dn, ss, si, sl);
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 0.0f, 10.0f, 0.0f }, { 0.0f, 150.0f, 150.0f }, 1, 0, 1.0f, false, 0.0f,
                fixedDist, 0.5f, 0.5f, flat, df, ss, si, sl);
            const float rNear = std::hypot(dn.vertices[0].x, dn.vertices[0].z);
            const float rFar  = std::hypot(df.vertices[0].x, df.vertices[0].z);
            Check(std::fabs(rNear - rFar) < 0.01f, "distScalePct=0 keeps constant world radius regardless of camera distance");
            fixedDist.distScalePct = 150;
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 0.0f, 10.0f, 0.0f }, { 0.0f, 30.0f, 30.0f }, 1, 0, 1.0f, false, 0.0f,
                fixedDist, 0.5f, 0.5f, flat, dn, ss, si, sl);
            vrv::gotomarker::BuildStyledWorldMarkerPasses(
                { 0.0f, 10.0f, 0.0f }, { 0.0f, 150.0f, 150.0f }, 1, 0, 1.0f, false, 0.0f,
                fixedDist, 0.5f, 0.5f, flat, df, ss, si, sl);
            Check(std::hypot(df.vertices[0].x, df.vertices[0].z) > std::hypot(dn.vertices[0].x, dn.vertices[0].z) * 1.5f,
                  "distScalePct>0 scales 3D marker larger as camera pulls back");

            // Styled Target Order Rings (all 8 shapes) & Click Ground Pulse customization
            const float redCol[4] = { 1.0f, 0.2f, 0.2f, 0.9f };
            for (int rstyle = 0; rstyle <= 7; ++rstyle) {
                vrv::marker::Mesh rm;
                Check(vrv::marker::BuildStyledOrderRing({ 100.0f, 10.0f, 100.0f }, 6.0f, redCol,
                          rstyle, 1.2f, 3, 0.7f, 0.5f, 0.5f, flat, rm) &&
                      rm.vertexCount > 0 && rm.vertexCount <= 280 && rm.indexCount <= 420,
                      "BuildStyledOrderRing builds all 8 target ring shapes cleanly inside mesh capacity");
            }
            vrv::marker::GroundPulse gp{ { 100.0f, 10.0f, 100.0f }, 1000, true };
            vrv::marker::PulseStyle psOff{}; psOff.enabled = false;
            vrv::marker::Mesh pm;
            Check(!vrv::marker::BuildGroundPulse(gp, 1100, { 100.0f, 40.0f, 60.0f }, 0.5f, 0.5f, flat, pm, psOff),
                  "BuildGroundPulse returns false when pulse.on is Off");
            vrv::marker::PulseStyle psRed{}; psRed.color = 5; psRed.sizePct = 150; psRed.durationMs = 1200;
            Check(vrv::marker::BuildGroundPulse(gp, 1900, { 100.0f, 40.0f, 60.0f }, 0.5f, 0.5f, flat, pm, psRed) &&
                  pm.vertexCount > 0 && pm.vertices[0].r > 0.6f && pm.vertices[0].g < 0.3f,
                  "BuildGroundPulse honors custom duration, size and Red colour");
        }

        // Styled 2D polylines, marker shapes, ARGB palette packing & live Settings store
        {
            std::vector<vrv::gotomarker::Line2D> solid, dot, dshDot, crossX, diam, sq, rng2d, tri2d, dot2d, str2d;
            vrv::gotomarker::BuildStyledPolyline2D(px, py, 3, 0, 6.0f, 5.0f, solid);
            vrv::gotomarker::BuildStyledPolyline2D(px, py, 3, 2, 6.0f, 5.0f, dot);
            vrv::gotomarker::BuildStyledPolyline2D(px, py, 3, 3, 6.0f, 5.0f, dshDot);
            vrv::gotomarker::BuildMarker2D(60.0f, 40.0f, 5.0f, 1, 2, crossX);
            vrv::gotomarker::BuildMarker2D(60.0f, 40.0f, 5.0f, 2, 2, diam);
            vrv::gotomarker::BuildMarker2D(60.0f, 40.0f, 5.0f, 3, 2, sq);
            vrv::gotomarker::BuildMarker2D(60.0f, 40.0f, 5.0f, 4, 2, rng2d);
            vrv::gotomarker::BuildMarker2D(60.0f, 40.0f, 5.0f, 5, 2, tri2d);
            vrv::gotomarker::BuildMarker2D(60.0f, 40.0f, 5.0f, 6, 2, dot2d);
            vrv::gotomarker::BuildMarker2D(60.0f, 40.0f, 5.0f, 7, 2, str2d);
            Check(solid.size() == 2, "Solid style emits one segment per polyline span");
            Check(dot.size() >= 6 && dshDot.size() >= 6, "Dot and Dash-dot styles emit patterned 2D segments");
            Check(crossX.size() == 4 && diam.size() == 8 && sq.size() == 8 &&
                  rng2d.size() == 16 && tri2d.size() == 6 && dot2d.size() >= 5 && str2d.size() == 8,
                  "all 8 radar 2D destination shapes emit expected bar counts");

            float rgba[4]{};
            vrv::radarroutes::ResolveRgba(5, 0, false, 100, rgba);
            Check((vrv::radarroutes::PackArgb(rgba) & 0xFF000000u) == 0xFF000000u &&
                  ((vrv::radarroutes::PackArgb(rgba) >> 16) & 0xFFu) == 0xFFu,
                  "PackArgb uses BZCC native 0xAARRGGBB byte order");

            vrv::radarroutes::Settings rset{};
            rset.cockpitOn = false;
            vrv::radarroutes::SetSettings(rset);
            vrv::radarroutes::Settings rcopy{};
            vrv::radarroutes::CopySettings(rcopy);
            Check(!rcopy.cockpitOn, "radarroutes Settings round-trips cleanly");
            std::vector<vrv::gotomarker::Line3D> suppressed;
            vrv::gotomarker::BuildCockpitRadarRoutes(snap, 0.0f, 0.0f, 200.0f, suppressed, rcopy);
            Check(suppressed.empty(), "cockpitOn=false suppresses cockpit radar routes");
            vrv::radarroutes::ResetSettings();
        }

        // EngineMapRoutes::Adapter installs cleanly both before and after satmap wraps WorldToMap (0x1a91c1 -> E9)
        {
            unsigned char *img = static_cast<unsigned char *>(
                VirtualAlloc(nullptr, vrv::messages::EngineImageSize, MEM_RESERVE, PAGE_NOACCESS));
            Check(img != nullptr, "reserve mock 2.0.185 image for EngineMapRoutes");
            for (DWORD pg : { 0u, 0x1a8000u, 0x1a9000u, 0x280000u, 0x48d000u }) {
                Check(VirtualAlloc(img + pg, 4096, MEM_COMMIT, PAGE_EXECUTE_READWRITE) != nullptr,
                      "commit mock EngineMapRoutes page");
            }
            auto *dos = reinterpret_cast<IMAGE_DOS_HEADER *>(img);
            dos->e_magic = IMAGE_DOS_SIGNATURE;
            dos->e_lfanew = 0x100;
            auto *nt = reinterpret_cast<IMAGE_NT_HEADERS32 *>(img + 0x100);
            nt->Signature = IMAGE_NT_SIGNATURE;
            nt->FileHeader.Machine = IMAGE_FILE_MACHINE_I386;
            nt->FileHeader.TimeDateStamp = vrv::messages::EngineTimestamp;
            nt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR32_MAGIC;
            nt->OptionalHeader.SizeOfImage = vrv::messages::EngineImageSize;

            const unsigned char callBytes[5] = { 0xe8, 0x60, 0xed, 0xff, 0xff };
            const unsigned char w2mPrologue[5] = { 0x55, 0x8b, 0xec, 0x51, 0x51 };
            const unsigned char drawLine[6] = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x0c };
            std::memcpy(img + vrv::maproutes::kCallSiteRva, callBytes, 5);
            std::memcpy(img + vrv::maproutes::kWorldToMapRva, w2mPrologue, 5);
            const unsigned char w2mOp[4] = { 0xf3, 0x0f, 0x10, 0x0d };
            std::memcpy(img + vrv::maproutes::kWorldToMapRva + 5, w2mOp, 4);
            const auto scaleY = static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(img + vrv::maproutes::kMapScaleYRva));
            std::memcpy(img + vrv::maproutes::kWorldToMapRva + 9, &scaleY, 4);
            std::memcpy(img + vrv::maproutes::kDrawLine2DRva, drawLine, 6);

            vrv::maproutes::Adapter mockAdapter;
            Check(mockAdapter.Install(reinterpret_cast<HMODULE>(img)),
                  "EngineMapRoutes installs on stock unpatched WorldToMap");
            Check(mockAdapter.Remove() && std::memcmp(img + vrv::maproutes::kCallSiteRva, callBytes, 5) == 0,
                  "EngineMapRoutes removes cleanly and restores 0x1a8e54");

            // Simulate SatelliteMinimapHost wrapping WorldToMap with E9 jump first:
            img[vrv::maproutes::kWorldToMapRva] = 0xe9;
            img[vrv::maproutes::kWorldToMapRva + 1] = 0x12;
            img[vrv::maproutes::kWorldToMapRva + 2] = 0x34;
            img[vrv::maproutes::kWorldToMapRva + 3] = 0x56;
            img[vrv::maproutes::kWorldToMapRva + 4] = 0x00;
            Check(mockAdapter.Install(reinterpret_cast<HMODULE>(img)),
                  "EngineMapRoutes installs cleanly even after satmap wraps WorldToMap with E9");
            Check(mockAdapter.Remove(), "EngineMapRoutes removes cleanly after satmap-wrapped install");

            // Corrupted +5 body must still be rejected:
            img[vrv::maproutes::kWorldToMapRva + 5] = 0x90;
            Check(!mockAdapter.Install(reinterpret_cast<HMODULE>(img)),
                  "EngineMapRoutes rejects mismatched WorldToMap +5 body bytes");
            VirtualFree(img, 0, MEM_RELEASE);
        }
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

    // 7. ArcNoMorph: Scion MorphTanks carrying Arc Cannon never morph and resume orders cleanly
    {
        Check(vrv::arcnomorph::IsArcWeaponOdf("garc_c") &&
              vrv::arcnomorph::IsArcWeaponOdf("garcvsr_c") &&
              vrv::arcnomorph::IsArcWeaponOdf("GARC_A") &&
              vrv::arcnomorph::IsArcWeaponOdf("arccannon") &&
              !vrv::arcnomorph::IsArcWeaponOdf("giongn_c") &&
              !vrv::arcnomorph::IsArcWeaponOdf("gsonicvsr_c"),
              "IsArcWeaponOdf matches stock/VSR Arc Cannon ODFs and rejects other weapons");

        vrv::arcnomorph::Tracker tr;
        vrv::arcnomorph::PendingOrder res{};
        // Human-piloted Scion craft is untouched
        Check(tr.Step(10, true, true, true, true, false, vrv::arcnomorph::kCmdAttack, 99, 0, 0, 0, 0, res) ==
                  vrv::arcnomorph::ActionNone,
              "ArcNoMorph leaves human-piloted Scion craft untouched");

        // AI Scion Warrior attacking target 99 while morphed: forced unmorph + attack saved
        Check(tr.Step(10, true, false, true, true, false, vrv::arcnomorph::kCmdAttack, 99, 0, 0, 0, 0, res) ==
                  vrv::arcnomorph::ActionForceUnmorph,
              "ArcNoMorph forces unmorph on morphed AI Scion Warrior with Arc Cannon");
        // Still unmorphing
        Check(tr.Step(10, true, false, true, true, false, vrv::arcnomorph::kCmdMorphSetUndeploy, 0, 0, 0, 0, 0, res) ==
                  vrv::arcnomorph::ActionNone,
              "ArcNoMorph waits while CMD_MORPH_SETUNDEPLOYED runs");
        // Unmorph done -> resumes Attack(99)
        Check(tr.Step(10, true, false, true, false, false, vrv::arcnomorph::kCmdNone, 0, 0, 0, 0, 0, res) ==
                  vrv::arcnomorph::ActionResumeOrder && res.active && res.cmd == vrv::arcnomorph::kCmdAttack && res.who == 99,
              "ArcNoMorph resumes interrupted Attack target after unmorphing");
        // Already locked & unmorphed -> zero repeated commands
        Check(tr.Step(10, true, false, true, false, false, vrv::arcnomorph::kCmdAttack, 99, 0, 0, 0, 0, res) ==
                  vrv::arcnomorph::ActionNone,
              "ArcNoMorph issues no repeated commands once locked unmorphed");
        // If Arc Cannon is replaced with non-Arc weapon -> unlocks morph cleanly
        Check(tr.Step(10, true, false, false, false, false, vrv::arcnomorph::kCmdNone, 0, 0, 0, 0, 0, res) ==
                  vrv::arcnomorph::ActionUnlock,
              "ArcNoMorph unlocks morph if unit swaps away from Arc Cannon");
    }

    std::printf("PASS: %d session-fixes checks (weapon refresh, constructor scout, turret priority, idle auto-defend, goto marker, radar routes, autobuild loadouts & arc no-morph).\n", checks);
    return 0;
}
