#pragma once
#include "RuntimeFx.h"
#include "WreckModel.h"
namespace vrv { namespace runtime {
// A save constructs its objects before the mission DLL runs. Build their
// synthetic definitions with the same projectors in the startup map overlay,
// which stays mounted when the mission's temporary runtime stream is released.
inline std::map<std::string,std::string> ProjectSceneSaveAssets(
    const std::map<std::string,std::string>& originals,const std::string& policy,
    const std::function<std::string(const std::string&)>& read,
    const std::function<bool(const std::string&)>& exists) {
    auto projected=policy.empty()?originals:ProjectAi(originals,policy);
    const auto mixed=[&](const std::string& name) {
        const auto found=projected.find(name);return found==projected.end()?read(name):found->second;
    };
    const auto present=[&](const std::string& name){return projected.count(name)!=0||exists(name);};
    ProjectWrecks(originals,projected,present,[&](const std::string& base,float scale) {
        char size[32];snprintf(size,sizeof(size),"%.9g",scale);
        const auto name="vrv_wm_"+base.substr(0,base.size()-4)+"_"+size+".msh";
        if(name.size()>63||!SafeName(name,".msh"))return std::string();
        if(!projected.count(name)) {
            std::string why;auto bytes=vrv::wreckmodel::Bake(read(base),scale,why);
            if(bytes.empty())return std::string();projected.emplace(name,std::move(bytes));
        }return name;
    });
    ProjectArmoryScouts(originals,projected);ProjectConstructorScouts(originals,projected);ProjectEditorCameraPods(originals,projected);
    ProjectDeathBodies(originals,projected,present,mixed);
    ProjectWreckFire(projected,mixed);ProjectDarkWrecks(projected,mixed);
    const auto crash=read("xvchxpl.odf");
    for(int tier=1;tier<=2;++tier)projected.emplace(WreckExplosionName(tier)+".odf",ProjectWreckExplosion(crash,tier));
    const auto walker=read("xvehxpl.odf");
    projected.emplace(std::string(kWalkerExplosion)+".odf",ProjectWreckExplosion(walker.empty()?crash:walker,3,kWalkerExplosion));
    std::vector<std::string> servicePodDefinitions;
    if(ProjectServicePods(originals,projected,&servicePodDefinitions)) {
        const auto wave=read("vrv_servicepod_pickup.wav");
        // Without the recording there is nothing to fix: keep the stock
        // definitions out of the overlay so their stock sound stays in force.
        if(wave.empty()) servicePodDefinitions.clear();
        else {
            projected.emplace("vrv_servicepod_pickup.wav",wave);
            // The overlay copy starts from the stock definition, not from the
            // AI policy projection: only the recording changes, no balance
            // field rides into the startup overlay with it.
            for(const auto& name:servicePodDefinitions) {
                const auto original=originals.find(name);
                if(original==originals.end()) continue;
                auto lines=Lines(original->second);
                Set(lines,"powerupclass","soundpickup","\"vrv_servicepod_pickup.wav\"");
                projected[name]=Join(lines);
            }
        }
    }
    // Original-name ODFs are balance projections for the next mission, not
    // bootstrap overrides. A Service Pod is the exception: its only projected
    // field is the pickup recording, and a saved pod is constructed from this
    // ODF before the mission DLL runs, so without it a loaded pod falls back
    // to the stock sound (T-915). Models/materials are generated wreck
    // dependencies.
    std::map<std::string,std::string> result;
    for(auto& file:projected) {
        const auto& name=file.first;
        const bool servicePod=std::find(servicePodDefinitions.begin(),servicePodDefinitions.end(),name)!=servicePodDefinitions.end();
        if((SafeOdfName(name)&&(!originals.count(name)||servicePod))||SafeName(name,".msh")||SafeName(name,".material")||name=="vrv_servicepod_pickup.wav")
            result.emplace(name,std::move(file.second));
    }
    return result;
}
} }
