#ifndef VRV_RUNTIME_FX_H
#define VRV_RUNTIME_FX_H
#include "RuntimeAi.h"
#include "ArmoryScouts.h"
#include "ConstructorScout.h"
#include "EditorCameraPods.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <functional>
#include <iterator>
#include <vector>

namespace vrv { namespace runtime {
// Editor-only variants keep the native spectator's invisibility and movement.
// Board through the camera settings action; other teams cannot select them.
inline int ProjectEditorCameraPods(const std::map<std::string,std::string>& originals,std::map<std::string,std::string>& projected){
    int count=0;
    for(char race:{'i','f','e'}){
        const std::string parent=std::string(1,race)+"vcamr_vsr";if(!originals.count(parent+".odf"))continue;
        projected[editorpods::Alias(race)+".odf"]=Join({"[GameObjectClass]","classLabel = \""+parent+"\"","unitName = \"Camera Pod (empty)\"",
            "ignoreMissingInf = true","isHidden = true","isStealth = true","canDetect = false","canSelect = false","canInteract = false","canCollide = false",
            "playerOnly = true","scanTeamLimit = 0","DeployOnBuild = false","[DeployableClass]","isStealthDeployed = true","ScanTeamLimitDeployed = 0"});
        ++count;
    }
    return count;
}
// Private ODF aliases distinguish Armory stock from recycler-built empties,
// including after save/join, boarding, capture and the player's renaming.
inline int ProjectArmoryScouts(const std::map<std::string,std::string>& originals,std::map<std::string,std::string>& projected) {
    int count=0;
    for(char race='a';race<='z';++race) {
        std::string scout=std::string(1,race)+"vscout_vsr";
        if(!originals.count(scout+".odf"))scout=std::string(1,race)+"vscout";
        if(!originals.count(scout+".odf"))continue;
        const std::string label=race=='i'?"ISDF":race=='f'?"Scion":race=='e'?"Hadean":race=='c'?"Cerberi":std::string(1,static_cast<char>(race-'a'+'A'));
        const std::string producer=race=='f'?"Stronghold":"Armory";
        // The Armory delivers its empty scout through its own production, so the
        // alias has to stay free and quick; otherwise the bonus would charge
        // the scout's stock scrap and time.
        const auto definition=Join({"[GameObjectClass]","classLabel = \""+scout+"\"","unitName = \""+producer+" ("+label+") Empty scout\"","infoName = \""+scout+".inf\"","ignoreMissingInf = true","scrapCost = 0","buildTime = 1.0f"});
        projected[armoryscouts::Alias(race)+".odf"]=definition;
        // Keep already-created legacy stock loadable; new deliveries always
        // use the alias whose first byte preserves the actual race.
        projected[std::string("vrv_armory_")+race+".odf"]=definition;
        ++count;
    }
    return count;
}

// Construction uses a private scout ODF so its empty handoff is distinguishable
// from the race's ordinary scout. The rig's inherited build menu stays intact
// until ProjectConstructorBuildItems appends the alias into a free slot.
// scrapCost is explicit (20) and buildTime carries the Recycler's exact scout
// buildTime; buildSupport/buildRequire are "N" so the Constructor can build it
// at any level spot the player picks with its native laser build animation.
inline int ProjectConstructorScouts(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected) {
    std::map<std::string,Ini> parsed;
    for(const auto& file:originals) {
        if(file.first.size()>4 && Lower(file.first.substr(file.first.size()-4))==".odf")
            parsed[Lower(file.first.substr(0,file.first.size()-4))]=ParseIni(file.second);
    }
    int count=0;
    for(char race='a';race<='z';++race) {
        const std::string scout=std::string(1,race)+"vscout";
        for(bool vsr:{false,true}) {
            const std::vector<std::string> candidates=vsr?
                std::vector<std::string>{scout+"m_vsr",scout+"_vsr",scout+"m",scout}:
                std::vector<std::string>{scout+"m",scout,scout+"m_vsr",scout+"_vsr"};
            for(const auto& parent:candidates) {
                if(!originals.count(parent+".odf"))continue;
                std::string buildTime=Unquote(InheritedIniValue(parsed,parent,"gameobjectclass","buildtime"));
                const float bt=static_cast<float>(atof(buildTime.c_str()));
                if(!(std::isfinite(bt) && bt>0.0f && bt<600.0f)) buildTime=vsr?"10.0":"15.0";
                projected[constructorscout::Alias(race,vsr)+".odf"]=Join({
                    "[GameObjectClass]","classLabel = \""+parent+"\"","unitName = \"Empty Scout\"",
                    "infoName = \""+parent+".inf\"","ignoreMissingInf = true","scrapCost = 20",
                    "buildTime = "+buildTime,"buildSupport = \"N\"","buildRequire = \"N\""});
                ++count;
                break;
            }
        }
    }
    return count;
}
// Appends the race's Empty Scout alias into the first free buildItem1..10 slot
// of every player ConstructionRig / ConstructionRigT ODF (skipping CPU rigs and
// any rig that already lists an empty scout or fills all 10 slots). That lets
// the engine's native placement hologram, build laser animation, and exact
// Recycler buildTime work at the player's chosen location.
inline int ProjectConstructorBuildItems(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected,const std::function<std::string(const std::string&)>& read={}) {
    auto sources=originals;
    CompleteAiOriginals(sources,read?read:[](const std::string&){return std::string();});
    std::map<std::string,Ini> parsed;
    for(const auto& file:sources) {
        if(file.first.size()>4 && Lower(file.first.substr(file.first.size()-4))==".odf")
            parsed[Lower(file.first.substr(0,file.first.size()-4))]=ParseIni(file.second);
    }
    int count=0;
    for(const auto& file:originals) {
        if(file.first.size()<=4 || Lower(file.first.substr(file.first.size()-4))!=".odf")continue;
        const auto name=Lower(file.first.substr(0,file.first.size()-4));
        if(name.empty() || name[0]<'a' || name[0]>'z')continue;
        if(name.find("cpu")!=std::string::npos)continue;
        const auto root=RootClass(parsed,name);
        if(root!="constructionrig" && root!="constructionrigt")continue;
        const bool vsr=name.find("vsr")!=std::string::npos;
        std::string alias=constructorscout::Alias(name[0],vsr);
        if(!projected.count(alias+".odf")) {
            const std::string alt=constructorscout::Alias(name[0],!vsr);
            if(projected.count(alt+".odf")) alias=alt;
            else continue;
        }
        bool alreadyHas=false;
        int freeSlot=0;
        for(int slot=1;slot<=10;++slot) {
            const std::string key="builditem"+std::to_string(slot);
            std::string val=Unquote(InheritedIniValue(parsed,name,"constructionrigclass",key));
            if(val.empty()) val=Unquote(InheritedIniValue(parsed,name,"constructionrigtclass",key));
            if(!val.empty()) {
                if(constructorscout::IsAlias(val.c_str())) { alreadyHas=true; break; }
                continue;
            }
            // Never step on a BuildGroup<slot> submenu either (e.g. mod group menus).
            const std::string groupSec="buildgroup"+std::to_string(slot);
            bool hasGroup=false;
            std::string walk=name;
            for(int depth=0;depth<16 && !walk.empty();++depth) {
                const auto it=parsed.find(walk);
                if(it==parsed.end())break;
                if(it->second.count(groupSec)) { hasGroup=true; break; }
                const auto next=Lower(Unquote(IniValue(it->second,"gameobjectclass","classlabel")));
                if(next.empty() || next==walk)break;
                walk=next;
            }
            if(hasGroup)continue;
            if(freeSlot==0) freeSlot=slot;
        }
        if(alreadyHas || freeSlot==0)continue;
        const auto previous=projected.find(file.first);
        auto lines=Lines(previous==projected.end()?file.second:previous->second);
        const auto ownIt=parsed.find(name);
        const std::string targetSec=(ownIt!=parsed.end() && ownIt->second.count("constructionrigtclass") &&
            !ownIt->second.count("constructionrigclass"))?"ConstructionRigTClass":"ConstructionRigClass";
        Set(lines,targetSec,"buildItem"+std::to_string(freeSlot),"\""+alias+"\"");
        projected[file.first]=Join(lines);
        ++count;
    }
    return count;
}
// T-1081: the engine classes a player could never sit in (constructors, APC,
// artillery such as the Archer, bombers, service trucks) become drivable.
// Their class defaults switch off "Pick Me Up" (canRescue = false); this lets
// the command panel offer it and keeps a mod from barring players (AIOnly).
// Constructors and service trucks get a crew (needPilot = true, T-1082, the
// owner's call): their class default is unmanned, so a player stepping out
// left nobody and a sniped one had no pilot to lose. The pilot cost a factory
// charges is its own ODF value (class+0x66c), not tied to needPilot.
// Computer variants (a name with "cpu") are left alone; every peer projects
// the same installed ODFs, so a network game sees one rule.
inline bool DrivableRoot(const std::string& root) {
    return root=="constructionrig" || root=="constructionrigt" || root=="apc" || root=="bomber" ||
        root=="artillery" || root=="service" || root=="serviceh";
}
inline int ProjectDrivable(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected,const std::function<std::string(const std::string&)>& read={}) {
    auto sources=originals;
    CompleteAiOriginals(sources,read?read:[](const std::string&){return std::string();});
    std::map<std::string,Ini> parsed;
    for(const auto& file:sources)
        if(file.first.size()>4 && Lower(file.first.substr(file.first.size()-4))==".odf")
            parsed[Lower(file.first.substr(0,file.first.size()-4))]=ParseIni(file.second);
    int count=0;
    for(const auto& file:sources) {
        if(file.first.size()<=4 || Lower(file.first.substr(file.first.size()-4))!=".odf")continue;
        const auto name=Lower(file.first.substr(0,file.first.size()-4));
        if(name.empty() || name.find("cpu")!=std::string::npos)continue;
        const auto root=RootClass(parsed,name);
        if(!DrivableRoot(root))continue;
        const auto previous=projected.find(file.first);
        auto lines=Lines(previous==projected.end()?file.second:previous->second);
        Set(lines,"CraftClass","canRescue","true");
        Set(lines,"CraftClass","AIOnly","false");
        if(root=="constructionrig" || root=="constructionrigt" || root=="service" || root=="serviceh")
            Set(lines,"GameObjectClass","needPilot","true");
        projected[file.first]=Join(lines);
        ++count;
    }
    return count;
}
// Only dormant, trigger-operated mines get ten minutes. A WeaponMine shoots
// repeatedly and a Flare applies its effect continuously: retain their native
// balance timers (including inherited variants). A grenade's fuse is separate.
inline int ProjectMineLifetime(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected,const std::function<std::string(const std::string&)>& read) {
    auto sources=originals;
    CompleteAiOriginals(sources,read?read:[](const std::string&){return std::string();});
    std::map<std::string,Ini> parsed;
    for(const auto& file:sources)parsed[Lower(file.first.substr(0,file.first.size()-4))]=ParseIni(file.second);
    int count=0;
    for(const auto& file:sources) {
        const auto name=Lower(file.first.substr(0,file.first.size()-4)),root=RootClass(parsed,name);
        // Only dormant trigger-only mines get 600s; active continuous-effect
        // mines (magnet / activated MITS / MFF stage 2, weaponmine, flare) keep
        // their stock balance timers.
        if(root!="mine" && root!="proximity" && root!="tripmine" && root!="satchel")continue;
        const auto previous=projected.find(file.first);
        auto lines=Lines(previous==projected.end()?file.second:previous->second);
        Set(lines,"mineclass","lifespan","600");
        const float objectLife=static_cast<float>(atof(Unquote(InheritedIniValue(parsed,name,"gameobjectclass","lifespan")).c_str()));
        if(std::isfinite(objectLife) && objectLife>0 && objectLife<600)Set(lines,"gameobjectclass","lifespan","600");
        projected[file.first]=Join(lines);++count;
    }
    return count;
}
// Native Person physics owns movement, collision and prediction. Raise its
// ground response rather than writing velocity from the DLL; keep every
// race's speeds, airborne/Jet physics and jump heights intact.
// Turning stays the race's own (T-804): the mouse sets a steer value that the
// engine clamps to +-1 and multiplies by omegaSpinRun/omegaTurnRun, so the cap
// is also the gain. Raising them to 12 made every mouse move 4-6x faster
// (owner, 10.11.2026: "X sensitivity 10x, sniping impossible"), and a faster
// alphaSteerRun took the last smoothing away. A higher turn cap needs the
// mouse-to-steer gain lowered for pilots in the same step: EnginePilotSteer.h
// now widens the native input transport without changing these ODF values.
inline int ProjectPilotMotion(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected,const std::function<std::string(const std::string&)>& read) {
    auto sources=originals;
    for(const char* name:{"ispilo.odf","fspilo.odf","espilo.odf","cspilo.odf"})
        if(!sources.count(name) && read) {auto text=read(name);if(!text.empty())sources.emplace(name,std::move(text));}
    CompleteAiOriginals(sources,read?read:[](const std::string&){return std::string();});
    std::map<std::string,Ini> parsed;
    for(const auto& file:sources)parsed[Lower(file.first.substr(0,file.first.size()-4))]=ParseIni(file.second);
    struct Floor {const char* key;float value;};
    const Floor floors[]={{"accelthrustrun",80},{"alphadamprun",30},{"alphatrackrun",80}};
    int count=0;
    for(const auto& file:sources) {
        const auto name=Lower(file.first.substr(0,file.first.size()-4));
        if(RootClass(parsed,name)!="person")continue;
        const auto previous=projected.find(file.first);
        auto lines=Lines(previous==projected.end()?file.second:previous->second);bool changed=false;
        for(const auto& floor:floors) {
            const auto text=InheritedIniValue(parsed,name,"personclass",floor.key);
            const float current=static_cast<float>(atof(Unquote(text).c_str()));
            if(std::isfinite(current) && current>=floor.value)continue;
            Set(lines,"personclass",floor.key,std::to_string(static_cast<int>(floor.value)));changed=true;
        }
        if(changed){projected[file.first]=Join(lines);++count;}
    }
    return count;
}
// Non-interactive model carriers for death poses of installed pilot and
// walker classes, including inherited race variants.
static const char *const kWalkerRoots[] = { "iv_walker", "fv_walker", "walker" };

inline std::string MeshBytes(std::string bytes);
inline std::vector<std::string> MeshHardPoints(const std::string& bytes);
inline std::string BurnPoint(const std::vector<std::string>& points, const std::string& current, int tier);

inline int ProjectDeathBodies(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected,const std::function<bool(const std::string&)>& exists,
    const std::function<std::string(const std::string&)>& read) {
    std::map<std::string,Ini> parsed;
    std::map<std::string,std::string> smokePoints;
    for(const auto& file : originals)
        if(SafeOdfName(file.first)) parsed.emplace(Lower(file.first.substr(0,file.first.size()-4)),ParseIni(file.second));
    int count = 0;
    for(const auto& entry : parsed) {
        const auto& name = entry.first;
        const auto kind = RootClass(parsed,name);
        const bool walker = kind == "constructionrig" ||
            std::find(std::begin(kWalkerRoots), std::end(kWalkerRoots), kind) != std::end(kWalkerRoots);
        if(!walker && kind != "person") continue;
        const std::string carrier = "vrv_body_" + name + ".odf";
        if(carrier.size() > 63 || !SafeOdfName(carrier)) continue;
        const auto geometry = InheritedIniValue(parsed,name,"gameobjectclass","geometryname");
        const auto model = Unquote(geometry);
        const auto dot = model.find_last_of('.');
        if(dot == std::string::npos || (!exists(model) && !exists(model.substr(0,dot) + ".msh"))) continue;
        auto lines = std::vector<std::string>{
            "[GameObjectClass]", "classLabel = \"powerup\"", "geometryName = " + geometry,
            "canSelect = false", "canCollide = false", "canDetect = false", "canInteract = false",
            "radarSignature = 0", "heatSignature = 0", "imageSignature = 0", "ignoreMissingInf = true",
            "maxHealth = 0", walker ? "lifeSpan = 6.0" : "lifeSpan = 4.0", "aiName = \"PowerUpProcess\"",
            "[PowerUpClass]", "HitMask = 0", "PowerupClassProvides = 0", "ExplodeEndOfLifespan = false",
            "FLOAT_HEIGHT = 0.0", "LIFT_SPRING = 0.0", "LIFT_DAMP = 0.0"
        };
        const auto scale = InheritedIniValue(parsed,name,"gameobjectclass","geometryscale");
        if(!scale.empty()) lines.insert(lines.begin() + 3,"geometryScale = " + scale);
        if(walker) {
            auto burn = Unquote(InheritedIniValue(parsed,name,"craftclass","damageeffect4"));
            if(burn.empty()) burn = Unquote(InheritedIniValue(parsed,name,"gameobjectclass","damageeffect4"));
            if(burn.empty()) burn = "dmgvhcl4";
            auto [point, inserted] = smokePoints.try_emplace(model);
            if(inserted) point->second = BurnPoint(MeshHardPoints(MeshBytes(read(model.substr(0,dot) + ".msh"))), "", 3);
            if(!point->second.empty() && Lower(burn) != "null") {
                const auto section = std::find(lines.begin(), lines.end(), "[PowerUpClass]");
                lines.insert(section, {"effectHard1 = \"" + point->second + "\"", "effectName1 = \"" + burn + "\""});
            }
        }
        if(projected.emplace(carrier,Join(lines)).second) ++count;
    }
    return count;
}

inline int ProjectServicePods(const std::map<std::string,std::string>& originals,std::map<std::string,std::string>& projected,
    std::vector<std::string>* changedOriginals=nullptr) {
    std::map<std::string,Ini> parsed;
    for(const auto& file:originals)parsed[Lower(file.first.substr(0,file.first.size()-4))]=ParseIni(file.second);
    int count=0;
    for(const auto& file:originals) {
        const auto name=Lower(file.first.substr(0,file.first.size()-4));
        if(RootClass(parsed,name)!="servicepod")continue;
        const auto current=projected.find(file.first);
        auto lines=Lines(current==projected.end()?file.second:current->second);
        Set(lines,"powerupclass","soundpickup","\"vrv_servicepod_pickup.wav\"");
        // A stable alias for the bays' free pods, from this installed mod's
        // actual service-pod definition rather than a race-specific guess.
        if(!projected.count("vrv_free_servicepod.odf")) {
            // Without a card of its own the engine wants one named after the
            // alias: "Interactable ODF 'vrv_free_servicepod.odf' attempted to
            // use info 'vrv_free_servicepod.inf' which does not exist" (T-813).
            // The alias shows its source's card; a source without one stays quiet.
            auto alias=lines;
            if(Get(alias,"gameobjectclass","infoname").empty())Set(alias,"gameobjectclass","infoname","\""+name+".inf\"");
            Set(alias,"gameobjectclass","ignoremissinginf","true");
            projected["vrv_free_servicepod.odf"]=Join(alias);
        }
        projected[file.first]=Join(lines);
        if(changedOriginals)changedOriginals->push_back(file.first);
        ++count;
    }
    return count;
}
// Craft deaths as in the first Battlezone II: ship bits fly far, then bounce
// and tumble across the ground like confetti, and the blast throws the wreck
// further. The engine's own chunks and crash explode where they touch the
// ground ([ExplosionClass] ChunkExplodeHeight, BZ2 1.3 change log), so the
// bits are particles: chunk meshes on sim_chunk (fall, bounce at half speed,
// spin), seen only, never simulated. Projected from the player's own
// explosion ODFs: the race explosion tables send every craft and vehicle
// death to these two.
static const char *const kDeathExplosions[] = { "xcarxpl.odf", "xvehxpl.odf" };
static const int kMAX_PARTICLE_TYPES = 16; // [ExplosionClass] particleTypes, engine limit
static const float kDEATH_KICK_SCALE = 2.0f; // kickVeloc and kickOmega

struct DeathBits { const char *section, *geom; int count; float scale, life; const char *veloc, *bias; float pitch, yaw, roll; };
static const DeathBits kDeathBits[] = {
    { "vrvbits1", "iochnk01.fbx", 4, 1.0f, 6.0f, "30.0 24.0 30.0", "0.0 18.0 0.0", 120.0f, 200.0f, 90.0f },
    { "vrvbits2", "iochnk03.fbx", 8, 0.6f, 5.0f, "45.0 32.0 45.0", "0.0 22.0 0.0", 260.0f, 180.0f, 220.0f },
};

inline std::string Number(float value) {
    char text[32];
    snprintf(text, sizeof(text), "%.1f", value);
    return text;
}

// A dust splash spreading over the ground where the craft dies (draw_planar,
// splash.tga), smaller than the wreck's at its end.
static const char *const kDeathSplash[] = { "simulateBase = \"sim_null\"", "lifeTime = 1.4", "renderBase = \"draw_planar\"",
    "textureName = \"splash.tga\"", "textureBlend = \"srcalpha invsrcalpha modulatealpha\"", "startColor = \"140 120 95 220\"",
    "finishColor = \"140 120 95 0\"", "startRadius = 2.0", "finishRadius = 20.0", "animateTime = 1.4", nullptr };

// One death explosion with the bits and the splash added (while
// particleTypes has room) and a harder kick. What a file already has is left
// as it is: one projected before the splash gets only the splash.
inline std::string ProjectDeathExplosion(const std::string &name, const std::string &original) {
    auto lines = Lines(original);
    const bool hasBits = !Get(lines, "vrvbits1", "simulatebase").empty();
    if(hasBits && !Get(lines, "vrvsplash", "renderbase").empty()) return original;
    if(!hasBits)
        for(const char *key : { "kickveloc", "kickomega" }) {
            const auto value = Get(lines, "explosionclass", key);
            if(!value.empty()) Set(lines, "explosionclass", key, Number((float)atof(value.c_str()) * kDEATH_KICK_SCALE));
        }
    int types = 0;
    for(int i = 1; i <= kMAX_PARTICLE_TYPES; ++i)
        if(!Get(lines, "explosionclass", "particleclass" + std::to_string(i)).empty()) types = i;
    const int declared = atoi(Get(lines, "explosionclass", "particletypes").c_str());
    if(declared > types) types = declared;
    const int room = kMAX_PARTICLE_TYPES - types;
    const std::string stem = Lower(name.substr(0, name.size() - 4));
    int added = 0;
    for(const DeathBits &bits : kDeathBits) {
        if(hasBits || (added >= room)) break;
        const std::string n = std::to_string(types + ++added);
        Set(lines, "explosionclass", "particleclass" + n, "\"" + stem + "." + bits.section + "\"");
        Set(lines, "explosionclass", "particlecount" + n, std::to_string(bits.count));
        Set(lines, "explosionclass", "particleveloc" + n, std::string("\"") + bits.veloc + "\"");
        Set(lines, "explosionclass", "particlebias" + n, std::string("\"") + bits.bias + "\"");
        Set(lines, "explosionclass", "particleposvar" + n, "\"1.5 1.0 1.5\"");
        Set(lines, "explosionclass", "particleinherit" + n, "\"0.8 0.8 0.8\"");
        lines.push_back("[" + std::string(bits.section) + "]");
        lines.push_back("simulateBase = \"sim_chunk\"");
        lines.push_back("lifeTime = " + Number(bits.life));
        lines.push_back("renderBase = \"draw_geom\"");
        lines.push_back("geomName = \"" + std::string(bits.geom) + "\"");
        lines.push_back("textureName = \"iechunks.tga\"");
        lines.push_back("textureBlend = \"srcalpha invsrcalpha modulatealpha\"");
        lines.push_back("ForceDrawTransparent = false");
        lines.push_back("startColor = \"255 255 255 255\"");
        lines.push_back("finishColor = \"255 255 255 255\"");
        lines.push_back("startRadius = " + Number(bits.scale));
        lines.push_back("finishRadius = " + Number(bits.scale));
        lines.push_back("animateTime = " + Number(bits.life));
        lines.push_back("AddPitch = " + Number(bits.pitch));
        lines.push_back("AddYaw = " + Number(bits.yaw));
        lines.push_back("AddRoll = " + Number(bits.roll));
    }
    if(added < room) {
        const std::string n = std::to_string(types + ++added);
        Set(lines, "explosionclass", "particleclass" + n, "\"" + stem + ".vrvsplash\"");
        Set(lines, "explosionclass", "particlecount" + n, "1");
        Set(lines, "explosionclass", "particleveloc" + n, "\"0.0 0.0 0.0\"");
        lines.push_back("[vrvsplash]");
        for(const char *const *line = kDeathSplash; *line; ++line) lines.push_back(*line);
    }
    if(hasBits && !added) return original;
    if(added) Set(lines, "explosionclass", "particletypes", std::to_string(types + added));
    return Join(lines);
}

// The wreck's end (ClassicWrecks.h), vrv_wreckxpl.odf: the crash explosion
// the player has (xvchxpl.odf; its damage, kick and sound unchanged) made a
// show (the rings and the ball in the stock fire ring's orange): a
// fireball, a wispy shock ring that always faces the viewer
// (draw_sprite, ring.tga), a glowing ball swelling out (draw_sphere,
// vsmoke.tga, like the stock craft death's shock), a dust splash spreading
// along the ground under it (draw_planar, splash.tga), the craft death's
// fire ring over the ground (draw_planar, ring.tga), and dust thrown out
// along it. Without the original the same effects stand on the stock
// crash's numbers.
static const char *const kWreckExplosion = "vrv_wreckxpl";
struct WreckBlast { const char *section; int count; const char *veloc, *posVar; const char *const *body; };
static const char *const kWreckFireball[] = { "simulateBase = \"sim_smoke\"", "lifeTime = 0.9", "renderBase = \"draw_twirl\"",
    "textureName = \"flame.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 230 190 255\"",
    "finishColor = \"255 40 0 0\"", "startRadius = 5.0", "finishRadius = 9.0", "animateTime = 0.9", "rotationRate = 1.5", nullptr };
static const char *const kWreckShock[] = { "simulateBase = \"sim_null\"", "lifeTime = 0.7", "renderBase = \"draw_sprite\"",
    "textureName = \"ring.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 100 0 200\"",
    "finishColor = \"255 5 40 0\"", "startRadius = 3.0", "finishRadius = 40.0", "animateTime = 0.7", nullptr };
static const char *const kWreckBall[] = { "simulateBase = \"sim_null\"", "lifeTime = 0.5", "renderBase = \"draw_sphere\"",
    "textureName = \"vsmoke.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 100 0 160\"",
    "finishColor = \"255 5 40 0\"", "startRadius = 2.0", "finishRadius = 18.0", "animateTime = 0.5", nullptr };
static const char *const kWreckSplash[] = { "simulateBase = \"sim_null\"", "lifeTime = 1.6", "renderBase = \"draw_planar\"",
    "textureName = \"splash.tga\"", "textureBlend = \"srcalpha invsrcalpha modulatealpha\"", "startColor = \"150 130 105 230\"",
    "finishColor = \"150 130 105 0\"", "startRadius = 3.0", "finishRadius = 30.0", "animateTime = 1.6", nullptr };
static const char *const kWreckDust[] = { "simulateBase = \"sim_smoke\"", "lifeTime = 2.4", "renderBase = \"draw_twirl\"",
    "textureName = \"smoke2.tga\"", "textureBlend = \"srcalpha invsrcalpha modulatealpha\"", "startColor = \"120 105 85 200\"",
    "finishColor = \"120 105 85 0\"", "startRadius = 3.0", "finishRadius = 9.0", "animateTime = 2.4", "rotationRate = 0.8", nullptr };
// The fire ring a craft's death draws over the ground: the stock xcarxpl.odf
// [Ring], its numbers as they are (the owner asked for the same one).
static const char *const kWreckRing[] = { "simulateBase = \"sim_null\"", "lifeTime = 0.5", "renderBase = \"draw_planar\"",
    "textureName = \"ring.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 100 0 127\"",
    "finishColor = \"255 5 40 0\"", "startRadius = 2.0", "finishRadius = 30.0", "animateTime = 0.5", nullptr };
static const WreckBlast kWreckBlast[] = {
    { "vrvfireball", 3, "6.0 4.0 6.0", "3.0 1.0 3.0", kWreckFireball },
    { "vrvshock", 1, "0.0 0.0 0.0", "0.0 0.0 0.0", kWreckShock },
    { "vrvball", 1, "0.0 0.0 0.0", "0.0 0.0 0.0", kWreckBall },
    { "vrvsplash", 1, "0.0 0.0 0.0", "0.0 0.0 0.0", kWreckSplash },
    { "vrvring", 1, "0.0 0.0 0.0", "0.0 0.0 0.0", kWreckRing },
    { "vrvdust", 18, "22.0 1.5 22.0", "4.0 0.5 4.0", kWreckDust },
};
// Wreck weight classes: 1 hover craft, 2 tracked craft, 3 walkers. A
// heavier wreck lasts longer and ends in a bigger blast: its effects (size,
// count, length) and its damage and kick scaled up, and a walker's with the
// light flash of a craft's death, like a small bomb; the kick stays well
// short of a bomb's (the owner: "not an omega kick").
struct WreckWeight { const char *life; float size, time, count, damage, damageRadius, kick; };
static const WreckWeight kWreckWeights[4] = {
    { "4.0", 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { "4.0", 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { "4.5", 1.5f, 1.15f, 1.5f, 1.5f, 1.5f, 1.3f },
    { "5.0", 2.2f, 1.3f, 2.0f, 2.5f, 2.0f, 1.6f } };
static const char *const kWreckFlash[] = { "simulateBase = \"sim_smoke\"", "lifeTime = 2.0", "renderBase = \"draw_light\"",
    "startColor = \"255 140 20 2500\"", "finishColor = \"255 0 0 0\"", "startRadius = 100.0", "finishRadius = 20.0",
    "animateTime = 2.0", "attenuateConstant = 1.0", "attenuateLinear = 0.0", "attenuateQuadratic = 15.0", "lensFlare = 0", nullptr };
inline std::string WreckExplosionName(int tier) {
    return (tier <= 1) ? std::string(kWreckExplosion) : std::string(kWreckExplosion) + std::to_string(tier);
}
// Walkers keep their own death (they fall in their death animation, no
// wreck); their explosion is the vehicle death's (xvehxpl.odf) made the
// heaviest, like a small bomb.
static const char *const kWalkerExplosion = "vrv_walkerxpl";
inline void ScaleValue(std::vector<std::string> &lines, const std::string &section, const std::string &key, float factor) {
    const auto value = Get(lines, section, key);
    if(!value.empty()) Set(lines, section, key, Number((float)atof(Unquote(value).c_str()) * factor));
}
inline std::string ProjectWreckExplosion(const std::string &original, int tier = 1, const std::string &named = std::string()) {
    const WreckWeight &weight = kWreckWeights[(tier < 1) ? 1 : (tier > 3) ? 3 : tier];
    const std::string name = named.empty() ? WreckExplosionName(tier) : named;
    auto lines = Lines(!original.empty() ? original : std::string("[ExplosionClass]\nclassLabel = \"explosion\"\n"
        "explSound = \"xsv1.wav\"\ndamageRadius = 10.0\ndamageValue(N) = 30\ndamageValue(L) = 20\ndamageValue(H) = 10\n"
        "damageValue(S) = 20\ndamageValue(D) = 30\ndamageValue(A) = 10\nkickRadius = 20.0\nkickOmega = 1.0\nkickVeloc = 2.0\n"));
    int types = 0;
    for(int i = 1; i <= kMAX_PARTICLE_TYPES; ++i)
        if(!Get(lines, "explosionclass", "particleclass" + std::to_string(i)).empty()) types = i;
    const int declared = atoi(Get(lines, "explosionclass", "particletypes").c_str());
    if(declared > types) types = declared;
    std::vector<WreckBlast> blasts(std::begin(kWreckBlast), std::end(kWreckBlast));
    if(tier >= 3) blasts.insert(blasts.begin() + 1, WreckBlast{ "vrvflash", 1, "0.0 0.0 0.0", "0.0 0.0 0.0", kWreckFlash });
    int added = 0;
    for(const WreckBlast &blast : blasts) {
        if(types + added >= kMAX_PARTICLE_TYPES) break;
        const std::string n = std::to_string(types + ++added);
        Set(lines, "explosionclass", "particleclass" + n, "\"" + name + "." + blast.section + "\"");
        Set(lines, "explosionclass", "particlecount" + n, std::to_string((int)(blast.count * weight.count + 0.5f)));
        Set(lines, "explosionclass", "particleveloc" + n, std::string("\"") + blast.veloc + "\"");
        Set(lines, "explosionclass", "particleposvar" + n, std::string("\"") + blast.posVar + "\"");
        Set(lines, "explosionclass", "particleinherit" + n, "\"0.0 0.0 0.0\"");
        lines.push_back("[" + std::string(blast.section) + "]");
        for(const char *const *line = blast.body; *line; ++line) lines.push_back(*line);
        if(tier < 2) continue;
        for(const char *key : { "startradius", "finishradius" }) ScaleValue(lines, blast.section, key, weight.size);
        for(const char *key : { "lifetime", "animatetime" }) ScaleValue(lines, blast.section, key, weight.time);
    }
    Set(lines, "explosionclass", "particletypes", std::to_string(types + added));
    if(tier >= 2) {
        ScaleValue(lines, "explosionclass", "damageradius", weight.damageRadius);
        ScaleValue(lines, "explosionclass", "kickradius", weight.damageRadius);
        for(const char *key : { "kickveloc", "kickomega" }) ScaleValue(lines, "explosionclass", key, weight.kick);
        // damageValue(N) and the like: keys the ini helpers do not address.
        std::string section;
        for(auto &line : lines) {
            const auto s = Section(line);
            if(!s.empty()) { section = s; continue; }
            const auto at = line.find('=');
            if((section != "explosionclass") || (at == std::string::npos) || Lower(Trim(line.substr(0, at))).compare(0, 12, "damagevalue(")) continue;
            line = Trim(line.substr(0, at)) + " = " + std::to_string((int)(atof(Value(line).c_str()) * weight.damage + 0.5f));
        }
    }
    return Join(lines);
}

// Classic wrecks (ClassicWrecks.h): for each hover craft, tracked craft and
// walker that may make the engine's crash model, vrv_wreck_<odf>, a powerup
// with the craft's model that falls freely, tumbles and slides (no lift, no
// upright tracking, little damping), that nobody can pick up (HitMask 0)
// and that explodes as a crash does at the end of its lifespan; the craft
// itself makes no crash any more and names its wreck ([VrvWreck] odf, which
// ClassicWrecks.cpp reads). Craft already projected keep their projection.
// Every craft root in the installed data has one of these (counted over VSR,
// its packs and bz2r_res, 2026-10-22): the ISDF bomber and the hover scout
// variant ("aircraft") were missing.
static const char *const kHoverRoots[] = { "aircraft", "apc", "artillery", "assaulthover", "bomber", "commvehicleh", "constructionrig",
    "deployable", "deploybuildingh", "hover", "howitzer", "minelayer", "morphtank", "recyclervehicleh", "sav", "scavengerh",
    "serviceh", "tug", "turrettank", "wingman" };
// Tracked craft and walkers get wrecks too (the owner): thrown over and
// ending in a bigger blast by their weight (WreckWeight above).
static const char *const kTrackedRoots[] = { "assaulttank", "recyclervehicle", "scavenger", "service" };
inline int WreckTier(const std::string &root) {
    if(std::find(std::begin(kHoverRoots), std::end(kHoverRoots), root) != std::end(kHoverRoots)) return 1;
    if(std::find(std::begin(kTrackedRoots), std::end(kTrackedRoots), root) != std::end(kTrackedRoots)) return 2;
    if(std::find(std::begin(kWalkerRoots), std::end(kWalkerRoots), root) != std::end(kWalkerRoots)) return 3;
    return 0;
}
inline bool NoFlag(const std::string &value) {
    const auto v = Lower(Unquote(Trim(value)));
    return !v.empty() && ((v[0] == '0') || (v[0] == 'f') || (v[0] == 'n'));
}
// A craft's [VrvWreck] odf line: the wreck it leaves (an ODF name without
// .odf), empty for none.
inline void SetWreckLine(std::vector<std::string> &craft, const std::string &wreck) {
    if(std::none_of(craft.begin(), craft.end(), [](const std::string &line) { return Section(line) == "vrvwreck"; }))
        craft.push_back("[VrvWreck]");
    Set(craft, "vrvwreck", "odf", "\"" + wreck + "\"");
}
inline int ProjectWrecks(const std::map<std::string, std::string> &originals, std::map<std::string, std::string> &projected,
    const std::function<bool(const std::string&)> &exists = {},
    const std::function<std::string(const std::string&,float)> &bake = {}) {
    // The installed ODFs, with what is already projected over them: the AI
    // projection's own craft (commanders) get their wrecks too.
    std::map<std::string, std::string> texts;
    for(const auto &file : originals)
        if(SafeOdfName(file.first)) texts.emplace(Lower(file.first), file.second);
    for(const auto &file : projected)
        if(SafeOdfName(file.first) && file.first.compare(0, 10, "vrv_wreck_")) texts[Lower(file.first)] = file.second;
    std::map<std::string, Ini> source;
    for(const auto &file : texts) source.emplace(file.first.substr(0, file.first.size() - 4), ParseIni(file.second));
    int wrecks = 0;
    for(const auto &file : texts) {
        const auto name = file.first.substr(0, file.first.size() - 4);
        const auto root = RootClass(source, name);
        const int tier = WreckTier(root);
        if(!tier) continue;
        if(tier >= 3) {
            // A walker: no wreck, the heaviest explosion at its death.
            auto walker = Lines(file.second);
            Set(walker, "gameobjectclass", "explosionname", std::string("\"") + kWalkerExplosion + "\"");
            projected[file.first] = Join(walker);
            continue;
        }
        if(NoFlag(InheritedIniValue(source, name, "gameobjectclass", "usevehiclecrashondeath"))) continue;
        auto geometry = InheritedIniValue(source, name, "gameobjectclass", "geometryname");
        const std::string wreck = "vrv_wreck_" + name + ".odf";
        if(Unquote(geometry).empty() || (wreck.size() > 63) || !SafeOdfName(wreck) || projected.count(wreck)) continue;
        auto scale = InheritedIniValue(source, name, "gameobjectclass", "geometryscale");
        if(exists) {
            // An installed pack may contain an ODF without its model. The
            // engine would preload every generated wreck, including unused
            // craft, then report Missing geometry or load an empty mesh.
            const auto model=Unquote(geometry);
            const auto dot=model.find_last_of('.');
            if(dot==std::string::npos) continue;
            std::string suffix;
            float value=1.0f;
            if(!scale.empty()) {
                value=static_cast<float>(atof(Unquote(scale).c_str()));
                if(!std::isfinite(value) || value<=0 || value>1000) continue;
                if(fabsf(value-1.0f)>0.000001f) {
                    char rounded[32];snprintf(rounded,sizeof(rounded),"_%.2f",value);suffix=rounded;
                }
            }
            // A source XSI/FBX lets the engine bake the scaled cache. A baked
            // MSH works without that source. Neither is supplied by VRV.
            if(!exists(model.substr(0,dot)+suffix+".msh") && !exists(model)) {
                const auto base=model.substr(0,dot)+".msh";
                if(!bake || !exists(base)) continue;
                const auto made=bake(base,value);
                if(!SafeName(made,".msh") || !exists(made)) continue;
                // As with generated LODs, name a source model whose cached
                // .msh is mounted; do not depend on a direct .msh ODF path.
                geometry="\""+made.substr(0,made.size()-4)+".xsi\"";
                // Size is already baked; applying the inherited scale again
                // would enlarge both the visible hull and its physics box.
                scale="1.0";
            }
        }
        std::vector<std::string> lines = { "// VRV: the classic wreck of " + name + " (RuntimeFx.h, ClassicWrecks.h).",
            "[GameObjectClass]", "classLabel = \"powerup\"", "geometryName = " + geometry };
        if(!scale.empty()) lines.push_back("geometryScale = " + scale);
        // Preserve a craft's explicit collision mesh/scale and mass. The
        // engine derives the box from the model when collisionName is absent.
        for(const char* key:{"collisionName","collisionScale","mass"}) {
            const auto value=InheritedIniValue(source,name,"gameobjectclass",Lower(key));
            if(!value.empty()) lines.push_back(std::string(key)+" = "+value);
        }
        lines.push_back("canCollide = true");
        lines.push_back("boxCollide = true");
        // A wreck has no info card: without this, looking at one prints
        // "attempted to use info 'vrv_wreck_....inf' which does not exist".
        lines.push_back("ignoreMissingInf = true");
        // It burns as the engine's crash did: the craft's destroyed-state
        // damage effect (smoke, flame and light, dmgvhcl4 by default) for the
        // whole lifespan, on one of the craft's own effect hard points (an
        // effect renders only on an hp_ piece; hover dust first, it sits in
        // the middle of the hull). A craft without one does not burn.
        auto burn = Unquote(InheritedIniValue(source, name, "craftclass", "damageeffect4"));
        if(burn.empty()) burn = Unquote(InheritedIniValue(source, name, "gameobjectclass", "damageeffect4"));
        if(burn.empty()) burn = "dmgvhcl4";
        std::string piece;
        for(const char *prefix : { "hp_dust", "hp_" })
            for(int i = 1; (i <= 16) && piece.empty(); ++i) {
                const auto hard = Unquote(InheritedIniValue(source, name, "gameobjectclass", "effecthard" + std::to_string(i)));
                if(Lower(hard).compare(0, strlen(prefix), prefix) == 0) piece = hard;
            }
        if(!piece.empty() && (Lower(burn) != "null")) {
            lines.push_back("effectHard1 = \"" + piece + "\"");
            lines.push_back("effectName1 = \"" + burn + "\"");
        }
        // Zero health means indestructible: the killing blast and later shots
        // must not remove the wreck before its lifespan expires.
        lines.push_back("explosionName = \"" + WreckExplosionName(tier) + "\"");
        // It keeps the craft's name, as a dead craft did in the first
        // Battlezone ("Warrior" over the wreck, not "Wreck").
        const auto unitName = InheritedIniValue(source, name, "gameobjectclass", "unitname");
        lines.push_back("unitName = " + (Unquote(unitName).empty() ? std::string("\"Wreck\"") : unitName));
        for(const char *line : { "maxHealth = 0", "canDetect = false", "radarSignature = 0",
                "heatSignature = 0", "imageSignature = 0", "aiName = \"PowerUpProcess\"",
                "[PowerUpClass]", "HitMask = 0", "PowerupClassProvides = 0", "FLOAT_HEIGHT = 0.0", "LIFT_SPRING = 0.0",
                "LIFT_DAMP = 0.0", "SlowFall = false", "FallSpeed = 80.0", "alphaTrack = 0.0", "alphaDamp = 0.0",
                "StationaryAlphaTrackX = 0.0", "StationaryAlphaTrackY = 0.0", "StationaryAlphaTrackZ = 0.0",
                "StationaryAlphaDampX = 0.0", "StationaryAlphaDampY = 0.0", "StationaryAlphaDampZ = 0.0",
                "StationaryVelocDampX = 0.0", "StationaryVelocDampY = 0.0", "StationaryVelocDampZ = 0.0",
                "ExplodeEndOfLifespan = true" })
            lines.push_back(line);
        // The weight class, for the throw (ClassicWrecks.cpp), and what it
        // burns with, for ProjectWreckFire.
        lines.push_back("[VrvWreck]");
        lines.push_back("tier = " + std::to_string(tier));
        if(Lower(burn) != "null") lines.push_back("burn = \"" + burn + "\"");
        lines.insert(lines.begin() + 4, std::string("lifeSpan = ") + kWreckWeights[tier].life);
        projected.emplace(wreck, Join(lines));
        // The craft names its wreck itself (ClassicWrecks.cpp reads the line,
        // Nielk1's advice): a craft without the line dies as the game makes
        // it, so a craft VRV did not project, or one whose crash is on, never
        // loses its crash without a wreck in its place.
        const auto &key = file.first;
        auto craft = Lines(file.second);
        Set(craft, "gameobjectclass", "usevehiclecrashondeath", "false");
        SetWreckLine(craft, wreck.substr(0, wreck.size() - 4));
        projected[key] = Join(craft);
        ++wrecks;
    }
    // A craft that keeps its crash off itself has no wreck: should an
    // ancestor have one, the line it would inherit is emptied.
    for(const auto &file : texts) {
        const auto name = file.first.substr(0, file.first.size() - 4);
        if((WreckTier(RootClass(source, name)) != 1) && (WreckTier(RootClass(source, name)) != 2)) continue;
        if(!NoFlag(InheritedIniValue(source, name, "gameobjectclass", "usevehiclecrashondeath"))) continue;
        bool inherits = false;
        std::string up = name;
        for(int depth = 0; (depth < 8) && !inherits; ++depth) {
            const auto it = source.find(up);
            if(it == source.end()) break;
            up = Lower(Unquote(IniValue(it->second, "gameobjectclass", "classlabel")));
            const auto ancestor = projected.find(up + ".odf");
            inherits = (ancestor != projected.end()) && !Unquote(Get(Lines(ancestor->second), "vrvwreck", "odf")).empty();
        }
        if(!inherits) continue;
        auto craft = Lines(projected.count(file.first) ? projected.at(file.first) : file.second);
        SetWreckLine(craft, "");
        projected[file.first] = Join(craft);
    }
    return wrecks;
}

// Dark wrecks, as burnt-out craft: each wreck shows a copy of its craft's
// baked mesh (DOCB) whose materials are darkened copies of the craft's. A
// .material is text: [solid] diffuse/ambient/specular/emissive colours and
// [texture] maps; the mesh names each material it uses as a 16-bit length
// (with the terminator), the name and a 0 (the four bytes before it are the
// same for every name: no hash). The copies' names keep the length, so the
// mesh changes only in those bytes: the base name's letters turned by 13
// and digits by 5 ("ivscout00_1.material" -> "vifpbhg55_6.material").
static const float kDARK_COLOUR = 0.2f, kDARK_SHINE = 0.25f;
inline char DarkChar(char c) {
    if((c >= 'a') && (c <= 'z')) return (char)('a' + (c - 'a' + 13) % 26);
    if((c >= 'A') && (c <= 'Z')) return (char)('A' + (c - 'A' + 13) % 26);
    if((c >= '0') && (c <= '9')) return (char)('0' + (c - '0' + 5) % 10);
    return c;
}
inline std::string DarkName(const std::string &name) {
    std::string dark = name;
    const auto dot = name.find_last_of('.');
    for(size_t i = 0; i < ((dot == std::string::npos) ? name.size() : dot); ++i) dark[i] = DarkChar(dark[i]);
    return dark;
}
// A baked mesh's exact bytes (LoadFile may add a terminator): DOCB, version
// and layout 1, and the length after the 52-byte header at 48. Empty for
// anything else.
inline std::string MeshBytes(std::string bytes) {
    if((bytes.size() < 52) || bytes.compare(0, 4, "DOCB")) return std::string();
    uint32_t version = 0, layout = 0, length = 0;
    memcpy(&version, &bytes[4], 4); memcpy(&layout, &bytes[8], 4); memcpy(&length, &bytes[48], 4);
    if((version != 1) || (layout != 1) || (length > bytes.size() - 52)) return std::string();
    bytes.resize(52 + (size_t)length);
    return bytes;
}
// Renames every material Mesh names to its dark copy, in place; returns the
// original names (each once), none when the mesh names none.
inline std::vector<std::string> DarkenMesh(std::string &Mesh) {
    std::vector<std::string> names;
    static const std::string kExtension(".material\0", 10);
    for(size_t at = Mesh.find(kExtension); at != std::string::npos; at = Mesh.find(kExtension, at + 1)) {
        const size_t end = at + 9; // the terminator
        for(size_t length = 10; (length <= 255) && (length + 2 <= end); ++length) {
            uint16_t stored = 0;
            memcpy(&stored, &Mesh[end - length - 2], 2);
            if(stored != length + 1) continue;
            const std::string name = Mesh.substr(end - length, length);
            if(!SafeName(name, ".material")) break;
            const std::string dark = DarkName(name);
            memcpy(&Mesh[end - length], dark.data(), length);
            if(std::find(names.begin(), names.end(), name) == names.end()) names.push_back(name);
            break;
        }
    }
    return names;
}
// A material burnt out: its colours a fifth, its shine a quarter, no glow
// (no emissive colour or map) and no team colour (no teamColor mask: the
// team's bright red stayed on a dark wreck, seen in play); its other maps
// as they are.
inline std::string DarkMaterial(const std::string &text) {
    std::vector<std::string> out;
    std::string section;
    for(const auto &line : Lines(text)) {
        const auto s = Section(line);
        if(!s.empty()) { section = s; out.push_back(line); continue; }
        const auto key = Key(line);
        if((section == "texture") && ((key == "emissive") || (key == "teamcolor"))) continue;
        if((section == "solid") && ((key == "diffuse") || (key == "ambient") || (key == "specular") || (key == "emissive"))) {
            float c[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
            if(sscanf_s(Value(line).c_str(), "%f %f %f %f", &c[0], &c[1], &c[2], &c[3]) >= 3) {
                const float scale = (key == "emissive") ? 0.0f : (key == "specular") ? kDARK_SHINE : kDARK_COLOUR;
                char value[96];
                snprintf(value, sizeof(value), "%f  %f  %f  %f", c[0] * scale, c[1] * scale, c[2] * scale, c[3]);
                out.push_back(key + " = " + value);
                continue;
            }
        }
        out.push_back(line);
    }
    return Join(out);
}
// Gives every wreck in Projected its dark mesh and materials (Read gives a
// game file's bytes, empty when it has none). A mesh that cannot be read,
// is no DOCB or names no material keeps the craft's look. Returns the
// wrecks made dark.
inline int ProjectDarkWrecks(std::map<std::string, std::string> &projected, const std::function<std::string(const std::string&)> &read) {
    std::map<std::string, std::string> geometries; // exact scaled mesh -> dark geometry (empty when unavailable)
    std::map<std::string, std::string> files;
    int dark = 0;
    for(auto &file : projected) {
        if(file.first.compare(0, 10, "vrv_wreck_")) continue;
        auto lines = Lines(file.second);
        const auto geometry = Unquote(Get(lines, "gameobjectclass", "geometryname"));
        const auto dot = geometry.find_last_of('.');
        if(geometry.empty() || (dot == std::string::npos) || !SafeName(geometry, geometry.substr(dot))) continue;
        const auto scaleText=Unquote(Get(lines,"gameobjectclass","geometryscale"));
        const float scale=scaleText.empty()?1.0f:static_cast<float>(atof(scaleText.c_str()));
        if(!std::isfinite(scale) || scale<=0 || scale>1000) continue;
        std::string suffix;
        if(fabsf(scale-1.0f)>0.000001f) {char value[32];snprintf(value,sizeof(value),"_%.2f",scale);suffix=value;}
        const std::string meshName=geometry.substr(0,dot)+suffix+".msh";
        auto found = geometries.find(Lower(meshName));
        if(found == geometries.end()) {
            std::string mesh = MeshBytes(read(meshName));
            auto materials = DarkenMesh(mesh);
            std::string unscaled;
            bool hasBounds=true;
            if(!suffix.empty()) {
                // ClassicWrecks reads unscaled mesh bounds, then applies the
                // ODF scale. Keep that mesh alongside the engine's scaled one.
                unscaled=MeshBytes(read(geometry.substr(0,dot)+".msh"));
                const auto baseMaterials=DarkenMesh(unscaled);
                hasBounds=!unscaled.empty() && !baseMaterials.empty();
                for(const auto& material:baseMaterials)
                    if(std::find(materials.begin(),materials.end(),material)==materials.end()) materials.push_back(material);
            }
            std::map<std::string, std::string> made;
            bool whole = !mesh.empty() && !materials.empty() && hasBounds;
            for(const auto &material : materials) {
                auto text = read(material);
                if(!text.empty() && (text.back() == '\0')) text.pop_back(); // LoadFile's terminator
                if(text.empty() || (text.find('\0') != std::string::npos)) { whole = false; break; }
                made.emplace(DarkName(material), DarkMaterial(text));
            }
            std::string darkGeometry;
            if(whole) {
                darkGeometry = DarkName(geometry);
                // Scale suffixes belong to the engine's lookup convention,
                // not the obfuscated model name (1.10 must stay 1.10).
                made.emplace(darkGeometry.substr(0,darkGeometry.find_last_of('.'))+suffix+".msh", mesh);
                if(!unscaled.empty()) made.emplace(darkGeometry.substr(0,darkGeometry.find_last_of('.'))+".msh",unscaled);
                files.insert(made.begin(), made.end());
            }
            found = geometries.emplace(Lower(meshName), darkGeometry).first;
        }
        if(found->second.empty()) continue;
        Set(lines, "gameobjectclass", "geometryname", "\"" + found->second + "\"");
        file.second = Join(lines);
        ++dark;
    }
    projected.insert(files.begin(), files.end());
    return dark;
}

// The hard points (hp_ pieces) a baked mesh names, each once: a 16-bit
// length (with the terminator), the name and a 0, as its materials are.
inline std::vector<std::string> MeshHardPoints(const std::string &Mesh) {
    std::vector<std::string> points;
    for(size_t at = 2; at + 3 < Mesh.size(); ++at) {
        if((Mesh[at] != 'h' && Mesh[at] != 'H') || (Mesh[at + 1] != 'p' && Mesh[at + 1] != 'P') || (Mesh[at + 2] != '_')) continue;
        uint16_t stored = 0;
        memcpy(&stored, &Mesh[at - 2], 2);
        if((stored < 5) || (stored > 64) || (at + stored > Mesh.size()) || (Mesh[at + stored - 1] != '\0')) continue;
        const std::string name = Mesh.substr(at, stored - 1u);
        if(!std::all_of(name.begin(), name.end(), [](unsigned char c) { return std::isalnum(c) || (c == '_'); })) continue;
        if(std::none_of(points.begin(), points.end(), [&](const std::string &p) { return Lower(p) == Lower(name); })) points.push_back(name);
    }
    return points;
}
// Where a wreck burns, of its mesh's hard points: where the craft shows its
// own damage smoke, its centre of mass or centre, then any point on the
// hull; a tread's dust point (under a tracked craft, its flame was hidden:
// the owner saw scavengers die without fire) and the cockpit's eye last. A
// hover craft keeps the point its ODF gives (Current) while the mesh has it.
inline std::string BurnPoint(const std::vector<std::string> &Points, const std::string &Current, int Tier) {
    const auto has = [&](const std::string &name) {
        return std::any_of(Points.begin(), Points.end(), [&](const std::string &p) { return Lower(p) == Lower(name); }); };
    if((Tier == 1) && !Current.empty() && has(Current)) return Current;
    // Ranked by prefix; a point named by none ranks as kOTHER.
    static const char *const kRanks[] = { "hp_smoke", "hp_com", "hp_center", "hp_emit", "hp_special", "hp_light", "hp_gun",
        "hp_cannon", "hp_rocket", "hp_mortar", "hp_shield", "hp_dust", "hp_eyepoint" };
    static const size_t kOTHER = 11; // after hp_shield, before hp_dust
    static const char *const kNever[] = { "hp_dummyroot", "hp_vehicle", "hp_powerup" };
    const auto starts = [](const std::string &low, const char *prefix) { return low.compare(0, strlen(prefix), prefix) == 0; };
    std::string best;
    size_t bestRank = 100;
    for(const auto &point : Points) {
        const auto low = Lower(point);
        if(std::any_of(std::begin(kNever), std::end(kNever), [&](const char *n) { return starts(low, n); })) continue;
        size_t rank = kOTHER;
        for(size_t r = 0; r < std::size(kRanks); ++r)
            if(starts(low, kRanks[r])) { rank = (r < kOTHER) ? r : r + 1; break; }
        if(rank < bestRank) { best = point; bestRank = rank; }
    }
    return best.empty() ? Current : best;
}
// Every wreck that burns ([VrvWreck] burn, ProjectWrecks) on the hard point
// BurnPoint picks from its mesh (Read: a game file's bytes, empty when it has
// none); before ProjectDarkWrecks, which renames the mesh (not its pieces).
// Returns the wrecks whose point changed or was found.
inline int ProjectWreckFire(std::map<std::string, std::string> &projected, const std::function<std::string(const std::string&)> &read) {
    std::map<std::string, std::vector<std::string>> meshes; // lower-case geometry -> its hard points
    int changed = 0;
    for(auto &file : projected) {
        if(file.first.compare(0, 10, "vrv_wreck_")) continue;
        auto lines = Lines(file.second);
        const auto burn = Unquote(Get(lines, "vrvwreck", "burn"));
        const auto geometry = Unquote(Get(lines, "gameobjectclass", "geometryname"));
        const auto dot = geometry.find_last_of('.');
        if(burn.empty() || geometry.empty() || (dot == std::string::npos) || !SafeName(geometry, geometry.substr(dot))) continue;
        auto found = meshes.find(Lower(geometry));
        if(found == meshes.end())
            found = meshes.emplace(Lower(geometry), MeshHardPoints(MeshBytes(read(geometry.substr(0, dot) + ".msh")))).first;
        const auto current = Unquote(Get(lines, "gameobjectclass", "effecthard1"));
        const auto point = BurnPoint(found->second, current, atoi(Get(lines, "vrvwreck", "tier").c_str()));
        if(point.empty() || (point == current)) continue;
        Set(lines, "gameobjectclass", "effecthard1", "\"" + point + "\"");
        Set(lines, "gameobjectclass", "effectname1", "\"" + burn + "\"");
        file.second = Join(lines);
        ++changed;
    }
    return changed;
}

// A craft that has no fifth weapon slot but whose mesh carries an unused
// weapon node gets one declared: the engine's forced weapon creation reads
// [craft+0x4f8]+0x18+4*slot and faults on a slot the ODF never declared
// (RVA2e269c). Stock craft prove the shape: ivtank declares weaponHard5 with
// an empty weaponName5, so the slot exists and nothing is built in it. The
// node must be a weapon point the mesh really has and the ODF does not use;
// otherwise the craft stays as it is.
static const char *const kWeaponNodePrefixes[] = { "hp_gun_", "hp_cannon_", "hp_rocket_", "hp_mortar_", "hp_special_", "hp_shield" };
inline bool WeaponNode(const std::string &name) {
    const auto low = Lower(name);
    for(const char *prefix : kWeaponNodePrefixes)
        if(low.compare(0, strlen(prefix), prefix) == 0) return true;
    return false;
}
inline int ProjectJetHardpoints(std::map<std::string, std::string> &projected, const std::function<std::string(const std::string &)> &read) {
    std::map<std::string, std::vector<std::string>> meshes; // lower-case mesh name -> its hard points
    int changed = 0;
    for(auto &file : projected) {
        if((file.first.size() < 4) || (file.first.compare(file.first.size() - 4, 4, ".odf") != 0)) continue;
        auto lines = Lines(file.second);
        // Only a craft the jet may push gets a slot: the classes UnitOrders
        // accepts, and only where the ODF names no usable fifth node itself.
        const auto label = Lower(Unquote(Get(lines, "gameobjectclass", "classlabel")));
        if(label != "wingman" && label != "hover" && label != "morphtank") continue;
        if(!Get(lines, "gameobjectclass", "weaponhard5").empty()) continue;
        const auto geometry = Unquote(Get(lines, "gameobjectclass", "geometryname"));
        const auto dot = geometry.find_last_of('.');
        if(geometry.empty() || (dot == std::string::npos) || !SafeName(geometry, geometry.substr(dot))) continue;
        auto found = meshes.find(Lower(geometry));
        if(found == meshes.end())
            found = meshes.emplace(Lower(geometry), MeshHardPoints(MeshBytes(read(geometry.substr(0, dot) + ".msh")))).first;
        if(found->second.empty()) continue;
        // Never reuse a node the craft already names on any weaponHard%d or
        // the engine would build two weapons on one point.
        std::vector<std::string> used;
        for(int i = 1; i <= 5; ++i) {
            const auto hard = Unquote(Get(lines, "gameobjectclass", "weaponhard" + std::to_string(i)));
            if(!hard.empty()) used.push_back(Lower(hard));
        }
        std::string node;
        for(const auto &point : found->second) {
            if(!WeaponNode(point)) continue;
            const auto low = Lower(point);
            if(std::find(used.begin(), used.end(), low) != used.end()) continue;
            node = point;
            break;
        }
        if(node.empty()) continue;
        if(IsMortarBikeTask(Get(lines,"craftclass","attacktask")) ||
           IsMortarBikeTask(Get(lines,"craftclass","subattacktask"))) {
            // The Jet node may be a second mortar hardpoint. The native weapon
            // selector would aim with that empty slot if the two share a group.
            // Leave the first four slots' explicit and automatic grouping intact.
            int occupied=0, nextGroup=0;
            for(int slot=1;slot<=4;++slot) {
                const auto suffix=std::to_string(slot);
                if(Unquote(Get(lines,"gameobjectclass","weaponhard"+suffix)).empty()) continue;
                ++occupied;
                const auto group=Unquote(Get(lines,"gameobjectclass","weapongroup"+suffix));
                if(group.size()==1 && group[0]>='0' && group[0]<='4')
                    nextGroup=(std::max)(nextGroup,group[0]-'0'+1);
            }
            nextGroup=(std::max)(nextGroup,occupied);
            if(nextGroup>=4) continue; // The public engine has four native groups.
            Set(lines,"gameobjectclass","weapongroup5",std::to_string(nextGroup));
        }
        Set(lines, "gameobjectclass", "weaponhard5", "\"" + node + "\"");
        Set(lines, "gameobjectclass", "weaponname5", "\"\"");
        Set(lines, "gameobjectclass", "weaponassault5", "0");
        file.second = Join(lines);
        ++changed;
    }
    return changed;
}

// The death explosions the player has, projected; one that is missing (a
// game without it) is left out.
inline std::map<std::string, std::string> ProjectDeathFx(const std::function<std::string(const std::string&)> &read) {
    std::map<std::string, std::string> output;
    for(const char *name : kDeathExplosions) {
        const auto text = read(name);
        if(!text.empty()) output.emplace(name, ProjectDeathExplosion(name, text));
    }
    return output;
}

// The effects VRV builds itself in play (UnitOrders: a jet's puffs by race,
// a shield's glint). A network game loads GameObjects ahead, and an effect
// with the GameObject that names it (game log: "UHOH: MP late-loading
// non-Gameobject ... add a referencing GameObject"). Each effect gets a
// carrier, vrv_preload_<effect without vrv_>: a copy of a wreck naming it as
// its explosion, never built; WorkshopBootstrap preloads the carriers.
static const char *const kPreloadEffects[] = { "vrv_jet_isdf", "vrv_jet_scion", "vrv_jet_hadean", "vrv_jet_cerberi", "vrv_shieldglint", "vrv_service_refresh", kWalkerExplosion };
inline std::string PreloadCarrierName(const std::string &effect) { return "vrv_preload_" + effect.substr(4); }
inline int ProjectPreloadCarriers(std::map<std::string, std::string> &projected) {
    const auto wreck = std::find_if(projected.begin(), projected.end(),
        [](const std::pair<const std::string, std::string> &file) { return file.first.compare(0, 10, "vrv_wreck_") == 0; });
    if(wreck == projected.end()) return 0;
    const std::string text = wreck->second;
    int made = 0;
    for(const char *effect : kPreloadEffects) {
        auto lines = Lines(text);
        Set(lines, "gameobjectclass", "explosionname", "\"" + std::string(effect) + "\"");
        lines.insert(lines.begin(), "// VRV: never built; loading it loads " + std::string(effect) + " (RuntimeFx.h ProjectPreloadCarriers).");
        if(projected.emplace(PreloadCarrierName(effect) + ".odf", Join(lines)).second) ++made;
    }
    return made;
}
// Include variants absent from the session check list or recycler menus.
inline std::string ProjectPreloadList(const std::map<std::string,std::string>& projected) {
    std::set<std::string> names;
    for(const auto& file:projected) {
        const auto name=Lower(file.first);
        if(name.compare(0,10,"vrv_wreck_") && name.compare(0,12,"vrv_preload_")) continue;
        if(!SafeOdfName(name) || name.size()>63) throw std::runtime_error("invalid projected preload name");
        names.insert(name);
    }
    std::string manifest="VRV_PRELOAD1\n";
    for(const auto& name:names) manifest+=name+"\n";
    return manifest;
}
} }
#endif
