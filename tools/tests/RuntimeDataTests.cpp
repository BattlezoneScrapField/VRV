#include "RuntimeData.h"
#include "UiStyle.h"
#include "GamePrefs.h"
#include "RuntimeAi.h"
#include "RuntimeFx.h"
#include "SceneSaveAssets.h"
#include "WeaponFx.h"
#include <algorithm>
#include <cstring>
#include "RuntimeSources.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <regex>
#include <tuple>
#include <type_traits>
#include <vector>
using namespace vrv::runtime;
static int checks=0;
// Printed at once: the checks before main's try would end the run without a word.
static void CheckAt(bool ok,int line) {
    ++checks;
    if(ok) return;
    const std::string what="check "+std::to_string(checks)+" at line "+std::to_string(line);
    std::cerr<<"FAIL: "<<what<<std::endl;
    throw std::runtime_error(what);
}
#define Check(ok) CheckAt((ok),__LINE__)
template<class F> void Reject(F action) { bool rejected=false; try { action(); } catch(const std::exception&) { rejected=true; } Check(rejected); }
// Run this same oracle against the exact old three-argument implementation.
// It has no fallback, so the observable bike-wreck expectation must fail.
template<class F> int WreckFallback(F project,const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected,const std::function<bool(const std::string&)>& exists,
    const std::function<std::string(const std::string&,float)>& bake) {
    if constexpr(std::is_invocable_r_v<int,F,decltype(originals),decltype(projected),decltype(exists),decltype(bake)>)
        return project(originals,projected,exists,bake);
    else return project(originals,projected,exists);
}
static std::string Read(const std::filesystem::path& p) {
    std::ifstream file(p,std::ios::binary); if(!file) throw std::runtime_error("missing fixture: "+p.string());
    return std::string(std::istreambuf_iterator<char>(file),{});
}
int main(int argc,char** argv) {
    {
        using vrv::runtime::ProjectDeathBodies;
        const std::map<std::string,std::string> source{
            {"pilot.odf","[GameObjectClass]\nclassLabel = \"person\"\ngeometryName = \"pilot.fbx\"\ngeometryScale = 1.25\n"},
            {"variant.odf","[GameObjectClass]\nclassLabel = \"pilot\"\n"},
            {"missing.odf","[GameObjectClass]\nclassLabel = \"person\"\ngeometryName = \"missing.fbx\"\n"},
            {"builder.odf","[GameObjectClass]\nclassLabel = \"constructionrig\"\ngeometryName = \"builder.fbx\"\n"},
            {"builder_variant.odf","[GameObjectClass]\nclassLabel = \"builder\"\n"},
            {"tank.odf","[GameObjectClass]\nclassLabel = \"wingman\"\ngeometryName = \"pilot.fbx\"\n"}
        };
        std::map<std::string,std::string> projected;
        const auto read=[](const std::string&){return std::string{};};
        Check(ProjectDeathBodies(source,projected,[](const std::string& name){return name=="pilot.msh";},read)==2);
        const auto& variant=projected.at("vrv_body_variant.odf");
        Check(variant.find("geometryName = \"pilot.fbx\"")!=std::string::npos &&
            variant.find("geometryScale = 1.25")!=std::string::npos && variant.find("HitMask = 0")!=std::string::npos &&
            variant.find("canInteract = false")!=std::string::npos && variant.find("canCollide = false")!=std::string::npos);
        Check(ProjectDeathBodies(source,projected,[](const std::string&){return true;},read)==3 && projected.size()==5);
        Check(projected.at("vrv_body_builder_variant.odf").find("geometryName = \"builder.fbx\"")!=std::string::npos);
    }
    {
        std::map<std::string,std::string> source;
        for(char race:{'i','f','e'}) {
            source[std::string(1,race)+"vcamr_vsr.odf"]="[GameObjectClass]\nclassLabel=\"commvehicle\"\n";
            source[std::string(1,race)+"vscout_vsr.odf"]="[GameObjectClass]\nclassLabel=\"wingman\"\ngeometryName=\"original.xsi\"\n";
        }
        source["nativepod.odf"]="[GameObjectClass]\nclassLabel=\"servicepod\"\n[PowerupClass]\nsoundPickup=\"keep.wav\"\n";
        source["fvsent_vsr.odf"]="[GameObjectClass]\nclassLabel=\"hover\"\ngeometryName=\"original.xsi\"\n";
        const auto assets=ProjectSceneSaveAssets(source,"",[](const std::string& name){return name=="vrv_servicepod_pickup.wav"?std::string("RIFFfixture"):std::string();},
            [](const std::string& name){return name=="original.xsi"||name=="original.msh";});
        for(const char* saved:{"ivrv_cam_pod.odf","fvrv_cam_pod.odf","evrv_cam_pod.odf","ivrv_armory_i.odf","vrv_armory_i.odf","vrv_free_servicepod.odf","vrv_wreck_fvsent_vsr.odf"})
            Check(assets.count(saved)==1); // Actual names present in the owner's saved scene.
        Check(IniValue(ParseIni(assets.at("ivrv_cam_pod.odf")),"gameobjectclass","classlabel")=="\"ivcamr_vsr\"");
        for(char race:{'i','f','e'}) {
            const auto pod=ParseIni(assets.at(std::string(1,race)+"vrv_cam_pod.odf"));
            for(const char* key:{"ishidden","isstealth"})Check(IniValue(pod,"gameobjectclass",key)=="true");
            for(const char* key:{"candetect","canselect","caninteract","cancollide"})Check(IniValue(pod,"gameobjectclass",key)=="false");
            Check(IniValue(pod,"deployableclass","isstealthdeployed")=="true");
            Check(IniValue(pod,"deployableclass","scanteamlimitdeployed")=="0");
        }
        Check(IniValue(ParseIni(assets.at("ivrv_armory_i.odf")),"gameobjectclass","classlabel")=="\"ivscout_vsr\"");
        Check(IniValue(ParseIni(assets.at("vrv_wreck_fvsent_vsr.odf")),"gameobjectclass","classlabel")=="\"powerup\"");
        Check(assets.at("vrv_servicepod_pickup.wav")=="RIFFfixture");
        for(const auto& original:source)if(original.first!="nativepod.odf")Check(!assets.count(original.first));
        // T-915: a saved pod is constructed from its original ODF before the
        // mission DLL runs, so the startup overlay carries that definition with
        // the VRV recording; every other original-name ODF stays out.
        Check(assets.count("nativepod.odf")==1&&assets.at("nativepod.odf")!=source.at("nativepod.odf")&&
            Get(Lines(assets.at("nativepod.odf")),"powerupclass","soundpickup")=="\"vrv_servicepod_pickup.wav\""&&
            Get(Lines(assets.at("nativepod.odf")),"gameobjectclass","classlabel")=="\"servicepod\"");
        Check(!assets.count("bzgame_keys.cfg")&&!assets.count("bzescape.cfg"));
    }
    {
        // T-915: the overlay's pod definition must be the stock one with only
        // the recording changed. The AI policy projection also rewrites pod
        // ODFs, and a save must not receive those balance fields through the
        // startup overlay.
        const std::map<std::string,std::string> source={
            {"pod.odf","[GameObjectClass]\nclassLabel=\"servicepod\"\n[PowerUpClass]\nsoundPickup=\"pickup01.wav\"\n"}};
        const std::string policy=
            "[VRVAIPolicy]\nversion=1\n"
            "[class.combat]\nivtank=1\n[class.scavenger]\nivscav=1\n[class.service]\nservicepod=1\n"
            "[class.turret]\nivturr=1\n[class.quiet]\nivdrop=1\n[plainprocesses]\nwingman=1\n"
            "[craft.combat]\nainame=\"CombatAI\"\n[craft.scavenger]\nainame=\"ScavAI\"\n"
            "[craft.service]\nainame=\"ServiceAI\"\n[craft.turret]\nainame=\"TurretAI\"\n"
            "[quiet]\ngomsg=\"vrv_quiet.wav\"\n[commander]\nainame=\"CommanderAI\"\n";
        const auto assets=ProjectSceneSaveAssets(source,policy,[](const std::string& name){return name=="vrv_servicepod_pickup.wav"?std::string("RIFFfixture"):std::string();},
            [](const std::string&){return false;});
        Check(assets.count("pod.odf")==1);
        const auto lines=Lines(assets.at("pod.odf"));
        Check(Get(lines,"powerupclass","soundpickup")=="\"vrv_servicepod_pickup.wav\""&&
            ParseIni(assets.at("pod.odf")).count("craftclass")==0&&Get(lines,"gameobjectclass","classlabel")=="\"servicepod\"");
    }
    {
        // T-915: without the VRV recording the overlay must not point a pod at
        // a missing wave; the stock definition and its stock sound stay in
        // force.
        const std::map<std::string,std::string> source={
            {"pod.odf","[GameObjectClass]\nclassLabel=\"servicepod\"\n[PowerUpClass]\nsoundPickup=\"pickup01.wav\"\n"}};
        const auto assets=ProjectSceneSaveAssets(source,"",[](const std::string&){return std::string();},
            [](const std::string&){return false;});
        Check(!assets.count("pod.odf")&&!assets.count("vrv_servicepod_pickup.wav"));
    }
    {
        const std::map<std::string,std::string> scouts={{"ivscout.odf","base"},{"ivscout_vsr.odf","variant"},{"fvscout.odf","scion"},{"evscout.odf","hadean"},{"cvscout.odf","cerberi"}};
        std::map<std::string,std::string> aliases;Check(ProjectArmoryScouts(scouts,aliases)==4);
        Check(aliases.count("ivrv_armory_i.odf")==1);
        Check(IniValue(ParseIni(aliases.at("ivrv_armory_i.odf")),"gameobjectclass","classlabel")=="\"ivscout_vsr\"");
        Check(IniValue(ParseIni(aliases.at("vrv_armory_i.odf")),"gameobjectclass","classlabel")=="\"ivscout_vsr\"");
        // T-910 hands the alias out at the Armory's front bay; the stock
        // definition stays free and quick so an engine-side use never charges
        // the bonus.
        Check(IniValue(ParseIni(aliases.at("vrv_armory_i.odf")),"gameobjectclass","scrapcost")=="0"&&
            IniValue(ParseIni(aliases.at("vrv_armory_i.odf")),"gameobjectclass","buildtime")=="1.0f");
        for(char race:{'i','f','e','c'}) {
            const auto name=vrv::armoryscouts::Alias(race)+".odf";
            Check(name[0]==race && aliases.count(name)==1);
        }
        for(const auto& alias:aliases) {
            const auto label=IniValue(ParseIni(alias.second),"gameobjectclass","unitname");
            Check(label.find(alias.first.find("armory_f")!=std::string::npos?"Stronghold (Scion)":"Armory (")!=std::string::npos);
        }
    }
    {
        const std::map<std::string,std::string> constructors = {
            {"ivscout.odf","[GameObjectClass]\nclassLabel=wingman\nscrapCost=50\n"},
            {"ivscout_vsr.odf","[GameObjectClass]\nclassLabel=ivscout\nscrapCost=40\n"},
            {"ivscoutm_vsr.odf","[GameObjectClass]\nclassLabel=ivscout_vsr\nscrapCost=20\n"},
            {"ivcons.odf","[GameObjectClass]\nclassLabel=constructionrig\n[ConstructionRigClass]\n"
                "buildItem1=ibpgen\nbuildItem2=ibfact\nbuildItem3=ibcbun\nbuildItem4=ibarmo\nbuildItem5=ibsbay\n"
                "buildItem6=ibgtow\nbuildItem7=ibtrain\nbuildItem8=ibtcen\nbuildItem9=ibbomb\n"},
            {"ivcons_vsr.odf","[GameObjectClass]\nclassLabel=ivcons\n[ConstructionRigClass]\n"
                "buildItem6=ibgtow_vsr\nbuildItem10=ibport_vsr\n"},
            {"ivconsgroup.odf","[GameObjectClass]\nclassLabel=ivcons\n[BuildGroup6]\n"
                "buildLabel=\"Defense\"\nbuildItem1=ibgtow\nbuildItem2=ibrtow\n"},
            {"ivrecy.odf","[GameObjectClass]\nclassLabel=recyclervehicle\n"}
        };
        std::map<std::string,std::string> menu;
        Check(ProjectConstructorScouts(constructors,menu)==2 && menu.size()==2);
        Check(!menu.count("ivcons.odf") && !menu.count("ivcons_vsr.odf") && !menu.count("ivconsgroup.odf"));
        const auto stock=ParseIni(menu.at("ivrvscouts.odf"));
        const auto vsr=ParseIni(menu.at("ivrvscoutv.odf"));
        Check(IniValue(stock,"gameobjectclass","classlabel")=="\"ivscout\"" &&
            IniValue(vsr,"gameobjectclass","classlabel")=="\"ivscoutm_vsr\"" &&
            IniValue(vsr,"gameobjectclass","unitname")=="\"Empty Scout\"");
        Check(IniValue(stock,"gameobjectclass","scrapcost")=="20" && IniValue(vsr,"gameobjectclass","scrapcost")=="20",
            "the empty scout costs its own 20, the price the row shows");
        const auto saved=ProjectSceneSaveAssets(constructors,"",[](const std::string&){return std::string();},
            [](const std::string&){return false;});
        Check(saved.at("ivrvscoutv.odf")==menu.at("ivrvscoutv.odf") && !saved.count("ivcons_vsr.odf"));
    }
    {
        // T-1081/T-1082: every support craft offers Pick Me Up and lets a player
        // in; constructors and service trucks carry a pilot, whatever their own
        // files say. Computer variants and other classes stay as they are.
        const std::map<std::string,std::string> craft = {
            {"ivcons.odf","[GameObjectClass]\nclassLabel=constructionrig\nneedPilot=false\n[CraftClass]\ncanRescue=false\n"},
            {"ivcons_vsr.odf","[GameObjectClass]\nclassLabel=ivcons\n[CraftClass]\nAIOnly=true\n"},
            {"cvcons.odf","[GameObjectClass]\nclassLabel=constructionrigt\n"},
            {"ivserv.odf","[GameObjectClass]\nclassLabel=serviceh\n"},
            {"fvserv.odf","[GameObjectClass]\nclassLabel=service\n"},
            {"ivapc.odf","[GameObjectClass]\nclassLabel=apc\n"},
            {"ivbomb.odf","[GameObjectClass]\nclassLabel=bomber\n"},
            {"fvartl_vsr.odf","[GameObjectClass]\nclassLabel=artillery\n[CraftClass]\ncanRescue=false\n"},
            {"ivconscpu.odf","[GameObjectClass]\nclassLabel=ivcons\n"},
            {"ivtank.odf","[GameObjectClass]\nclassLabel=wingman\n"},
            {"ivrecy.odf","[GameObjectClass]\nclassLabel=recyclervehicle\n"}
        };
        std::map<std::string,std::string> drivable;
        Check(ProjectDrivable(craft,drivable)==8 && drivable.size()==8);
        Check(!drivable.count("ivconscpu.odf") && !drivable.count("ivtank.odf") && !drivable.count("ivrecy.odf"));
        for(const auto& file:drivable) {
            const auto ini=ParseIni(file.second);
            Check(IniValue(ini,"craftclass","canrescue")=="true" && IniValue(ini,"craftclass","aionly")=="false");
            const bool crewed=file.first.find("cons")!=std::string::npos || file.first.find("serv")!=std::string::npos;
            Check(IniValue(ini,"gameobjectclass","needpilot")==(crewed?"true":""));
        }
        // The file's own line is replaced, never left beside the new one.
        Check(drivable.at("ivcons.odf").find("needPilot=false")==std::string::npos &&
            drivable.at("fvartl_vsr.odf").find("canRescue=false")==std::string::npos &&
            drivable.at("ivcons_vsr.odf").find("AIOnly=true")==std::string::npos);
        // What an earlier projection changed is kept.
        std::map<std::string,std::string> layered={{"ivapc.odf","[GameObjectClass]\nclassLabel=apc\nunitName=\"Kept\"\n"}};
        Check(ProjectDrivable(craft,layered)==8 && layered.at("ivapc.odf").find("\"Kept\"")!=std::string::npos &&
            IniValue(ParseIni(layered.at("ivapc.odf")),"craftclass","canrescue")=="true");
    }
    {
        std::map<std::string,std::string> cameras,output;
        for(char race:{'i','f','e'})cameras[std::string(1,race)+"vcamr_vsr.odf"]="[GameObjectClass]\nclassLabel=\"camerapod_vsr\"\n";
        Check(ProjectEditorCameraPods(cameras,output)==3 && output.size()==3);
        for(char race:{'i','f','e'}){
            const auto alias=vrv::editorpods::Alias(race);const auto ini=ParseIni(output.at(alias+".odf"));
            Check(alias[0]==race && IniValue(ini,"gameobjectclass","classlabel")=="\""+std::string(1,race)+"vcamr_vsr\"");
            for(const char* key:{"caninteract","canselect","cancollide","candetect"})Check(IniValue(ini,"gameobjectclass",key)=="false");
            Check(IniValue(ini,"gameobjectclass","ishidden")=="true" && IniValue(ini,"gameobjectclass","isstealth")=="true");
            Check(IniValue(ini,"gameobjectclass","playeronly")=="true" && IniValue(ini,"gameobjectclass","deployonbuild")=="false");
            Check(IniValue(ini,"gameobjectclass","weaponname1").empty() && IniValue(ini,"gameobjectclass","weaponname2").empty()); // inherit SITE/Blink, no replacement
        }
        Check(!output.count("ivcamr_vsr.odf") && !output.count("camerapod_vsr.odf"));
    }
    {
        std::map<std::string,std::string> mines,output;
        for(const char* root:{"mine","proximity","tripmine","magnet","weaponmine","satchel","flare"})
            mines[std::string(root)+"_test.odf"]=std::string("[GameObjectClass]\nclassLabel=\"")+root+"\"\nlifeSpan=40\n[MineClass]\nlifeSpan=60\nxplBlast=\"keep\"\n";
        mines["variant.odf"]="[GameObjectClass]\nclassLabel=\"proximity_test\"\n[MineClass]\nlifeSpan=12\n";
        mines["grenade.odf"]="[GameObjectClass]\nclassLabel=\"grenade\"\n[OrdnanceClass]\nlifeSpan=3\n";
        mines["solar_variant.odf"]="[GameObjectClass]\nclassLabel=\"weaponmine_test\"\n";
        mines["flame_variant.odf"]="[GameObjectClass]\nclassLabel=\"flare_test\"\n[MineClass]\nlifeSpan=180\n";
        Check(ProjectMineLifetime(mines,output,{})==5);
        for(const char* fire:{"magnet_test.odf","weaponmine_test.odf","flare_test.odf","solar_variant.odf","flame_variant.odf"})Check(!output.count(fire));
        Check(!output.count("grenade.odf"));
        for(const auto& file:output) {
            const auto ini=ParseIni(file.second);
            Check(IniValue(ini,"mineclass","lifespan")=="600");
            Check(IniValue(ini,"gameobjectclass","lifespan")=="600");
        }
        Check(IniValue(ParseIni(output.at("proximity_test.odf")),"mineclass","xplblast")=="\"keep\"");
        const auto once=output;Check(ProjectMineLifetime(mines,output,{})==5 && output==once);
    }
    try {
        {
            int probes=0,reads=0;
            Check(vrv::uistyle::ReadOptional("empty.cfg",[&](const char*,char* bytes,size_t& count){++probes;Check(!bytes);count=0;return false;}).empty());
            Check(probes==1);
            const std::string resource="CreateControl(\"Live\", \"BUTTON\") {}";
            const auto loaded=vrv::uistyle::ReadOptional("live.cfg",[&](const char*,char* bytes,size_t& count){
                count=resource.size()+1;if(bytes){++reads;memcpy(bytes,resource.c_str(),count);}return true;});
            Check(loaded==resource && reads==1);
            Reject([&]{vrv::uistyle::ReadOptional("large.cfg",[](const char*,char*,size_t& count){count=16U*1024U*1024U+1;return true;});});
            // A 1920x1080 32-bit image (8 MB) is read: the cap is above it.
            Check(vrv::uistyle::ReadOptional("image.tga",[](const char*,char* bytes,size_t& count){count=8U*1024U*1024U;if(bytes)memset(bytes,1,count);return true;}).size()==8U*1024U*1024U);
            Reject([&]{vrv::uistyle::ReadOptional("broken.cfg",[](const char*,char* bytes,size_t& count){count=1;return bytes==nullptr;});});
            const std::string native="CreateControl(\"Flat\", \"BUTTON\") {BevelSize(5);Style(\"RADIO\");}\nCmd(\"shell.background instant.tga BackStarField.tga\");";
            const auto flat=vrv::uistyle::Project(native);
            Check(flat.find("BevelSize(5)")==flat.npos && flat.find("BevelSize(0)")!=flat.npos);
            Check(flat.find("Style(\"RADIO\")")!=flat.npos && flat.find("Style(\"ROLLOVER\")")!=flat.npos);
            Check(flat.find("vrv_ui_plain.tga vrv_ui_plain.tga")!=flat.npos);
            Check(vrv::uistyle::Project(flat)==flat);
            Check(vrv::uistyle::Project("Cmd(\"shell.background vrv_ui_main.tga old.tga\");").find("vrv_ui_main.tga vrv_ui_main.tga")!=std::string::npos);
            for(const char* name:{"DEFAULT","BLACKBLUE","LISTBOX","VRVBUTTON"})for(int shade:{0,50,240,255}) {
                const auto colour=[&](int state){return "Background("+std::to_string(state)+", "+std::to_string(shade)+", "+std::to_string(shade)+", "+std::to_string(shade)+", 255);";};
                const auto text="DefineColorGroup(\""+std::string(name)+"\"){"+colour(0)+colour(1)+colour(4)+"}";
                const auto hover=vrv::uistyle::Project(text);
                if(shade)Check(hover.find(colour(0))!=hover.npos && hover.find(colour(1))!=hover.npos && hover.find(colour(4))!=hover.npos);
                else Check(hover.find(colour(0))==hover.npos && hover.find("Background(0, 8, 8, 8, 255)")!=hover.npos);
                Check(hover.find(colour(2))==hover.npos && hover.find("Background(2,")!=hover.npos && hover.find("Background(3,")!=hover.npos);
                Check(vrv::uistyle::Project(hover)==hover);
            }
            std::map<std::string,std::string> files={{"owned.cfg",native}};
            vrv::uistyle::ProjectFiles(files,"stock.cfg\r\nmissing.cfg\n",[&](const std::string& name){return name=="stock.cfg"?native:std::string();});
            Check(files.at("stock.cfg")==flat && files.at("owned.cfg")==flat && !files.count("missing.cfg"));
            Reject([&]{vrv::uistyle::ProjectFiles(files,"../outside.cfg",[](const std::string&){return std::string();});});
            Check(vrv::uistyle::Project("Cmd(\"shell.background login.tga\");").find("vrv_ui_plain.tga vrv_ui_plain.tga")!=std::string::npos);
            const auto themed=vrv::uistyle::Project("DefineColorGroup(\"LISTBOX\") {Background(0,0,0,0,255); Background(1,200,120,40,255); Gradient(0,0,0,0,255);}");
            Check(themed.find("Background(0, 24, 14, 8, 255)")!=themed.npos);
            const auto invisible=vrv::uistyle::Project("DefineColorGroup(\"DEFAULT\") {Background(0,0,0,0,0);}");
            Check(invisible.find("Background(0, 0, 0, 0, 0)")!=invisible.npos);
            Check(!vrv::uistyle::Blackout("bad")&&!vrv::uistyle::Blackout("VRV-extras 1\nblackout 0\n"));
            std::map<std::string,std::string> black;
            vrv::uistyle::ProjectFiles(black,"",[](const std::string&){return std::string();},"VRV-extras 1\nblackout 1\n");
            // Without the packaged wallpaper both screens take the shade.
            Check(black.at("vrv_ui_main.tga")==black.at("vrv_ui_plain.tga"));
            const auto& pixels=black.at("vrv_ui_plain.tga");Check(pixels.size()==18+64*64*4);
            // 40% of #43321F: BGRA (12, 20, 26, 255), not black.
            for(size_t i=18;i<pixels.size();i+=4)Check(pixels[i]==12&&pixels[i+1]==20&&pixels[i+2]==26&&static_cast<unsigned char>(pixels[i+3])==255);
            // Blackout's main screen is the black wallpaper, the pages the shade.
            std::map<std::string,std::string> paper;
            vrv::uistyle::ProjectFiles(paper,"",[](const std::string& name){return name=="vrv_ui_black.tga"?std::string("WALLPAPER"):std::string();},"VRV-extras 1\nblackout 1\n");
            Check(paper.at("vrv_ui_main.tga")=="WALLPAPER" && paper.at("vrv_ui_plain.tga")==pixels);
            // Without Blackout neither file is replaced: the supplied images stand.
            std::map<std::string,std::string> lit;
            vrv::uistyle::ProjectFiles(lit,"",[](const std::string&){return std::string();},"VRV-extras 1\nblackout 0\n");
            Check(!lit.count("vrv_ui_main.tga")&&!lit.count("vrv_ui_plain.tga")&&!lit.count("vrv_ui_black.tga"));
            const std::string icon = "DDS " + std::string(144,'\0');
            const auto iconRead = [&](const std::string& name) {
                if(name=="icon_fvcons.dds"||name=="icon_ivscav.dds")return icon;
                if(name=="icon_fvtank.dds")return std::string("broken");
                return std::string();
            };
            const auto iconExists = [&](const std::string& name) {
                return name=="icon_ivscav_vsr.tga" || !iconRead(name).empty();
            };
            Check(vrv::uistyle::ProjectUnitIconAliases(lit,iconExists,iconRead)==3);
            Check(lit.at("icon_fvcons_vsr.dds")==icon);
            Check(lit.at("icon_ibscav.dds")==icon && lit.at("icon_ibscav_vsr.dds")==icon);
            Check(!lit.count("icon_ivscav_vsr.dds") && !lit.count("icon_fvtank_vsr.dds"));
            Check(vrv::uistyle::ProjectUnitIconAliases(lit,iconExists,iconRead)==0);
            const std::map<std::string,std::string> odfs={
                {"pod.odf","[GameObjectClass]\nclassLabel=\"servicepod\"\n[PowerUpClass]\nsoundPickup=\"pickup01.wav\"\nsoundReject=\"reject.wav\"\n"},
                {"variant.odf","[GameObjectClass]\nclassLabel=\"pod\"\n"},
                {"crate.odf","[GameObjectClass]\nclassLabel=\"repairkit\"\n[PowerUpClass]\nsoundPickup=\"crate.wav\"\n"}};
            std::map<std::string,std::string> pods={{"crate.odf",odfs.at("crate.odf")}};
            Check(ProjectServicePods(odfs,pods)==2);
            Check(pods.count("vrv_free_servicepod.odf")==1 && Get(Lines(pods.at("vrv_free_servicepod.odf")),"gameobjectclass","classlabel")=="\"servicepod\"");
            Check(Get(Lines(pods.at("vrv_free_servicepod.odf")),"gameobjectclass","infoname")=="\"pod.inf\"" &&
                Get(Lines(pods.at("vrv_free_servicepod.odf")),"gameobjectclass","ignoremissinginf")=="true"); // T-813: no missing-card message
            Check(Get(Lines(pods.at("pod.odf")),"gameobjectclass","infoname").empty() && Get(Lines(pods.at("pod.odf")),"gameobjectclass","ignoremissinginf").empty());
            {
                const std::map<std::string,std::string> carded={{"pod.odf","[GameObjectClass]\nclassLabel=\"servicepod\"\ninfoName=\"apserv.inf\"\n"}};
                std::map<std::string,std::string> cardedPods;Check(ProjectServicePods(carded,cardedPods)==1);
                Check(Get(Lines(cardedPods.at("vrv_free_servicepod.odf")),"gameobjectclass","infoname")=="\"apserv.inf\"");
            }
            Check(Get(Lines(pods.at("pod.odf")),"powerupclass","soundpickup")=="\"vrv_servicepod_pickup.wav\"");
            Check(Get(Lines(pods.at("pod.odf")),"powerupclass","soundreject")=="\"reject.wav\"");
            Check(Get(Lines(pods.at("variant.odf")),"powerupclass","soundpickup")=="\"vrv_servicepod_pickup.wav\"");
            Check(pods.at("crate.odf")==odfs.at("crate.odf"));
            const auto once=pods;Check(ProjectServicePods(odfs,pods)==2 && pods==once);
            std::vector<std::string> changed;std::map<std::string,std::string> reported;
            Check(ProjectServicePods(odfs,reported,&changed)==2&&changed.size()==2&&
                std::count(changed.begin(),changed.end(),"pod.odf")==1&&std::count(changed.begin(),changed.end(),"variant.odf")==1&&
                !std::count(changed.begin(),changed.end(),"crate.odf"));
        }
        Check(SafeName("ivtank_vsr.vrvpatch",".vrvpatch"));
        for(const auto& name:{"../ivtank.odf","C:ivtank.odf","a\\ivtank.odf","a/ivtank.odf","..odf","ivtank.exe"}) Check(!SafeName(name,".odf"));
        const std::string source="// preserved\n[GameObjectClass]\nclassLabel=\"wingman\"\naiName=\"TankFriend\"\n[CraftClass]\nGOmsg=\"a//b.wav\" // comment\ncanHunt=0\ncanHunt=0\nselectMsg=\"untouched.wav\"\n[Other]\ncanHunt=0\n";
        const std::string recipe="[VRVRecipe]\nsource=ivtank.odf\n[Set.GameObjectClass]\naiName=\"AttachWingman\"\n[Set.CraftClass]\ncanHunt=1\ngoMsg=\"vrv_quiet.wav\"\n[Remember.CraftClass]\ngoMsg=1\n";
        const auto projected=ProjectOdf(source,recipe);
        const auto lines=Lines(projected);
        Check(Get(lines,"vrvradio","gomsg")=="\"a//b.wav\"");
        Check(Get(lines,"craftclass","gomsg")=="\"vrv_quiet.wav\"");
        Check(Get(lines,"craftclass","canhunt")=="1");
        Check(Get(lines,"other","canhunt")=="0");
        Check(Get(lines,"craftclass","selectmsg")=="\"untouched.wav\"");
        Check(projected.find("// preserved")!=projected.npos);
        Check(Get(lines,"gameobjectclass","ainame")=="\"AttachWingman\"");
        Check(Get(Lines(ProjectOdf("[Other]\nkeep=7\n",recipe)),"craftclass","canhunt")=="1");
        // T-985: a BuildGroup recipe appends a whole factory/armory submenu.
        const auto grouped=ProjectOdf(source,recipe+"[BuildGroup.Hedoux]\nbuildLabel=\"Hedoux\"\nbuildItem1=evatank\nbuildItem2=evatanku\n");
        Check(Get(Lines(grouped),"hedoux","buildlabel")=="\"Hedoux\"");
        Check(Get(Lines(grouped),"hedoux","builditem1")=="evatank" && Get(Lines(grouped),"hedoux","builditem2")=="evatanku");
        Check(Get(Lines(grouped),"craftclass","canhunt")=="1");
        // A Hadean factory gets groups 1..9; the old slot 10 (key 0) moves to 9.
        const std::map<std::string,std::string> factory{{"ebfact2.odf",
            "[GameObjectClass]\nclassLabel = \"factory\"\n[FactoryClass]\nbuildItem1 = evmort\nbuildItem5 = evmislw\n"
            "buildItem6 = evatanku\nbuildItem7 = evatanks\nbuildItem8 = evkami\nbuildItem9 = evartl2\nbuildItem10 = evwalk\n"}};
        // T-986: deployables (DeployBuildingClass / DeployBuildingHClass) and
        // constructors disable the extra build-zone check without duplicating
        // existing sections, and weapon audio projection skips NULL fireSound,
        // preserves binary WAV bytes and prior projections, and avoids double-prefixing.
        const std::map<std::string,std::string> rigs{
            {"evcons.odf","[GameObjectClass]\nclassLabel = \"constructionrig\"\n[ConstructionRigClass]\nbuildItem1 = ebpgen\n"},
            {"evcons_vsr.odf","[GameObjectClass]\nclassLabel = \"evcons\"\n"},
            {"evrecy_vsr.odf","[GameObjectClass]\nclassLabel = \"evrecy\"\n[DeployBuildingClass]\ndeployName = \"ebrecym_vsr\"\nDoExtraBuildzoneCheck = true\n"},
            {"fvrecy_h.odf","[GameObjectClass]\nclassLabel = \"recyclervehicleh\"\n[DeployBuildingHClass]\ndeployName = \"fbrecy\"\n"},
            {"evscav.odf","[GameObjectClass]\nclassLabel = \"scavenger\"\n"},
            {"evscav_vsr.odf","[GameObjectClass]\nclassLabel = \"evscav\"\n"},
            {"ivtank.odf","[GameObjectClass]\nclassLabel = \"wingman\"\n"}};
        std::map<std::string,std::string> zones;
        Check(ProjectDeployZone(rigs,zones)==6 && zones.count("evcons.odf") && zones.count("evcons_vsr.odf") &&
            zones.count("evrecy_vsr.odf") && zones.count("fvrecy_h.odf") && zones.count("evscav.odf") &&
            zones.count("evscav_vsr.odf") && !zones.count("ivtank.odf"));
        Check(Get(Lines(zones.at("evcons.odf")),"deploybuildingclass","doextrabuildzonecheck")=="false");
        Check(Get(Lines(zones.at("evcons_vsr.odf")),"deploybuildingclass","doextrabuildzonecheck")=="false");
        Check(Get(Lines(zones.at("evrecy_vsr.odf")),"deploybuildingclass","doextrabuildzonecheck")=="false");
        Check(zones.at("evrecy_vsr.odf").find("[DeployBuildingClass]")==zones.at("evrecy_vsr.odf").rfind("[DeployBuildingClass]"));
        Check(Get(Lines(zones.at("fvrecy_h.odf")),"deploybuildinghclass","doextrabuildzonecheck")=="false");
        Check(Get(Lines(zones.at("evscav_vsr.odf")),"deploybuildingclass","doextrabuildzonecheck")=="false");
        {
            const std::map<std::string,std::string> audioOriginals{
                {"GCPHCG_A.ODF","[WeaponClass]\nclassLabel = \"machinegun\"\nfireSound = \"hadchaina.wav\"\n"},
                {"gcphcg_c.odf","[WeaponClass]\nclassLabel = \"machinegun\"\nfireSound = \"hadchain.wav\"\n"},
                {"child.odf","[WeaponClass]\nclassLabel = \"gcphcg_c\"\n"},
                {"zchild.odf","[WeaponClass]\nclassLabel = \"gcphcg_c\"\n"},
                {"zchild_a.odf","[WeaponClass]\nclassLabel = \"gcphcg_a\"\n"},
                {"gblinkcampod.odf","[WeaponClass]\nclassLabel = \"cannon\"\nfireSound = \"NULL\"\n"}};
            const std::string wave("RIFF\x10\x00\x00\x00WAVEdata\x01\x00",18);
            const std::string waveA("RIFF\x0c\x00\x00\x00WAVE\x00\x00\x00\x00",16);
            std::map<std::string,std::string> audio{{"gcphcg_c.odf","[WeaponClass]\nclassLabel = \"machinegun\"\nfireSound = \"hadchain.wav\"\nshotDelay = 0.2\n"}};
            const auto reader=[&](const std::string& name){
                if(name=="hadchain.wav")return wave;
                if(name=="hadchaina.wav")return waveA;
                return std::string();
            };
            Check(ProjectWeaponAudio(audioOriginals,audio,reader)==7);
            Check(audio.count("vrv_audio_hadchain.wav") && audio.at("vrv_audio_hadchain.wav")==wave);
            Check(audio.count("vrv_audio_hadchaina.wav") && audio.at("vrv_audio_hadchaina.wav")==waveA);
            Check(Get(Lines(audio.at("gcphcg_c.odf")),"weaponclass","firesound")=="\"vrv_audio_hadchain.wav\"");
            Check(Get(Lines(audio.at("gcphcg_c.odf")),"weaponclass","shotdelay")=="0.2");
            Check(Get(Lines(audio.at("child.odf")),"weaponclass","firesound")=="\"vrv_audio_hadchain.wav\"");
            Check(Get(Lines(audio.at("zchild.odf")),"weaponclass","firesound")=="\"vrv_audio_hadchain.wav\"");
            Check(Get(Lines(audio.at("zchild_a.odf")),"weaponclass","firesound")=="\"vrv_audio_hadchaina.wav\"");
            Check(!audio.count("gblinkcampod.odf") && !audio.count("vrv_audio_null"));
            const auto once=audio;
            Check(ProjectWeaponAudio(audioOriginals,audio,reader)==5 && audio==once);
            std::map<std::string,std::string> invalidAudio;
            Check(ProjectWeaponAudio(audioOriginals,invalidAudio,[](const std::string&){return std::string();})==0 && invalidAudio.empty());
            std::map<std::string,std::string> aliasTaken{{"vrv_audio_hadchain.wav","[Other]\nkeep=1\n"}};
            Check(ProjectWeaponAudio(audioOriginals,aliasTaken,reader)==6);
            Check(aliasTaken.at("vrv_audio_hadchain.wav")=="[Other]\nkeep=1\n");
            Check(Get(Lines(aliasTaken.at("child.odf")),"weaponclass","firesound")=="\"vrv_audio_hadchain.wav\"");
        }
        std::map<std::string,std::string> factories;
        Check(ProjectHadeanFactories(factory,factories)==1 && factories.count("ebfact2.odf"));
        const auto flines=Lines(factories.at("ebfact2.odf"));
        Check(Get(flines,"buildgroup6","builditem1")=="evatanku" && Get(flines,"buildgroup7","builditem1")=="evatanks" &&
            Get(flines,"buildgroup7","builditem3")=="evartl2");
        Check(Get(flines,"buildgroup9","builditem1")=="evwalk" && Get(flines,"factoryclass","builditem6")=="\"\"" &&
            Get(flines,"factoryclass","builditem7")=="\"\"" && Get(flines,"factoryclass","builditem8")=="\"\"" &&
            Get(flines,"factoryclass","builditem9")=="\"\"" && Get(flines,"factoryclass","builditem10")=="\"\"");
        const std::map<std::string,std::string> upperFactory{{"EBFACT2.ODF",
            "[GameObjectClass]\nclassLabel = \"factory\"\n[FactoryClass]\nbuildItem6 = evatank\n"}};
        std::map<std::string,std::string> upperFactories;
        Check(ProjectHadeanFactories(upperFactory,upperFactories)==1 && upperFactories.count("EBFACT2.ODF"));
        Check(Get(Lines(upperFactories.at("EBFACT2.ODF")),"buildgroup6","builditem1")=="evatank");
        Check(Get(Lines(upperFactories.at("EBFACT2.ODF")),"buildgroup6","builditem2").empty());
        {
            const std::map<std::string,std::string> normalFactory{{"ebfact.odf",
                "[GameObjectClass]\nclassLabel=\"factory\"\n[FactoryClass]\nbuildItem6=evatankl\nbuildItem7=evartl\n[BuildGroup1]\nbuildLabel=\"Old\"\nbuildItem1=evmort\n[Lod1]\ngeometryName=\"old_lod.xsi\"\n"},
                {"evatanku.odf","[GameObjectClass]\nclassLabel=\"evatank\"\n"}};
            std::map<std::string,std::string> normalProjected;
            Check(ProjectHadeanFactories(normalFactory,normalProjected)==1);
            const auto firstPass=normalProjected.at("ebfact.odf");
            ProjectHadeanFactories(normalFactory,normalProjected);
            Check(normalProjected.at("ebfact.odf")==firstPass);
            const auto normal=Lines(normalProjected.at("ebfact.odf"));
            Check(Get(normal,"buildgroup6","builditem1")=="evatankl" && Get(normal,"buildgroup6","builditem2")=="evatanku");
            Check(Get(normal,"buildgroup7","builditem1")=="evartl");
            Check(Get(normal,"buildgroup7","builditem2").empty());
            Check(Get(normal,"buildgroup1","builditem1").empty());
            Check(Get(normal,"buildgroup1","buildlabel").empty());
            Check(Get(normal,"lod1","geometryname")=="\"old_lod.xsi\"");
            Check(normalProjected.at("ebfact.odf").find("[BuildGroup1]")==std::string::npos);
            Check(normalProjected.at("ebfact.odf").find("[Lod1]")!=std::string::npos);
        }
        // T-987: VSR Hadean factories inherit classLabel from ebfact/ebfact2
        // (not literal "factory") and use _vsr unit suffixes; key 0 must still
        // be freed so AutoBuild never overlaps Krahanos (buildItem10).
        {
            const std::map<std::string,std::string> vsrFactory{
                {"ebfact2.odf","[GameObjectClass]\nclassLabel=\"factory\"\n[FactoryClass]\nbuildItem6=evatanku\nbuildItem7=evatanks\nbuildItem8=evkami\nbuildItem9=evartl2\nbuildItem10=evwalk\n"},
                {"ebfact2_vsr.odf","[GameObjectClass]\nclassLabel=\"ebfact2\"\n[FactoryClass]\nbuildItem1=evmort_vsr\nbuildItem6=evatanku_vsr\nbuildItem7=evatanks_vsr\nbuildItem8=evkami_vsr\nbuildItem9=evartl2_vsr\nbuildItem10=evwalk_vsr\n"},
                {"ebfact2cpuinsane_vsr.odf","[GameObjectClass]\nclassLabel=\"ebfact2_vsr\"\n[FactoryClass]\nbuildItem6=evatankucpuinsane_vsr\nbuildItem10=evwalkcpuinsane_vsr\n"},
                {"evatanks_vsr.odf","[GameObjectClass]\nclassLabel=\"evatank\"\n"}};
            std::map<std::string,std::string> vsrOut;
            Check(ProjectHadeanFactories(vsrFactory,vsrOut)==2 && vsrOut.count("ebfact2_vsr.odf") && !vsrOut.count("ebfact2cpuinsane_vsr.odf"));
            const auto vlines=Lines(vsrOut.at("ebfact2_vsr.odf"));
            Check(Get(vlines,"buildgroup6","builditem1")=="evatanku_vsr" && Get(vlines,"buildgroup6","builditem2")=="evatanks_vsr");
            Check(Get(vlines,"buildgroup7","builditem1")=="evatanks_vsr" && Get(vlines,"buildgroup7","builditem3")=="evartl2_vsr");
            Check(Get(vlines,"buildgroup9","builditem1")=="evwalk_vsr" && Get(vlines,"factoryclass","builditem10")=="\"\"");
        }
        Reject([&]{ProjectOdf(source,recipe+"[Unknown]\nx=1\n");});
        Reject([&]{ProjectOdf(source,"[VRVRecipe]\nsource=../a.odf\n");});
        Reject([&]{ProjectOdf(source,recipe+"[Set.CraftClass]\ncanHunt=2\n");});
        Reject([]{Lines(std::string(MaxFileBytes+1,'a'));});
        Reject([]{Lines(std::string("x\0y",3));});
        Reject([]{ProjectKeys("valid",std::string(MaxFileBytes,'a'));});
        Reject([]{ProjectKeys("valid",std::string("x\0y",3));});
        const auto keys=ProjectKeys("Bind(\"F1\",\"help\");\n// VRV key bindings\nobsolete\n","// VRV key bindings\nnew\n");
        Check(keys.find("help")!=keys.npos && keys.find("obsolete")==keys.npos);
        Check(ProjectKeys(keys,"// VRV key bindings\nnew\n")==keys);
        const auto videoKeys=ProjectKeys("Bind(\"+shift F5\", \"view.interface\");\nBind(\"+shift F12\",\"view.set.freeeye\");\n", "// VRV key bindings\n");
        Check(videoKeys.find("view.interface")==videoKeys.npos && videoKeys.find("view.set.freeeye")!=videoKeys.npos);
        const std::string panel="CreateControl(\"CommandPanel\",\"WINDOW\")\n{\nOnEvent(\"PressCommand0\") { Cmd(\"control.command.item0.trigger\"); }\n}\n";
        Check(ProjectCommand(panel,"OWN_ROWS").find("OWN_ROWS")!=std::string::npos);
        const auto routed=ProjectCommand(panel+"OnEvent(\"PressCommand5\") {Cmd(\"control.command.item5.trigger\");}\nOnEvent(\"PressCommand7\") {Cmd(\"control.command.item7.trigger\");}\n","OWN_ROWS");
        Check(routed.find("script.vrv.tactical.key5")!=std::string::npos&&routed.find("script.vrv.tactical.key7")!=std::string::npos&&routed.find("control.command.item0.trigger")!=std::string::npos);
        Reject([&]{ProjectCommand(panel+panel,"ROWS");});
        Reject([&]{ProjectCommand("unknown","ROWS");});
        Reject([&]{ProjectCommand(panel+"// VRV COMMAND ROOTS BEGIN","ROWS");});
        // A panel whose rows sit at fixed places (BZ1 User Interface, T-496):
        // VRV's rows move onto its rows, after the panel.
        std::string fixed="DefineControlType(\"CommandPanelButton\", \"BUTTON\")\n{\n    Size(170, 16);\n    Geom(\"LEFT\", \"TOP\");\n}\n"
            "DefineControlType(\"CommandPanelItemBG_RightCap\", \"STATIC\") {}\nCreateControl(\"CommandPanel\", \"STATIC\")\n{\n    Geom(\"LEFT\", \"TOP\");\n"
            "    Pos(2, 62); // the panel's own\n    CreateControl(\"Back\", \"STATIC\") { Pos(0, 0); }\n";
        for(int key=1;key<=10;++key) fixed+="    CreateControl(\"Command"+std::to_string(key%10)+"\", \"CommandPanelButton\")\n    {\n        Pos(0, "+std::to_string(4+12*key)+");\n"
            "        NotifyParent(\"Button::Press\", \"PressCommand"+std::to_string(key%10)+"\");\n        CreateControl(\"Key\", \"CommandPanelKey\") { Pos(9, 9); }\n    }\n";
        fixed+="    OnEvent(\"PressCommand7\")\n    {\n        Cmd(\"control.command.item7.trigger\");\n    }\n    OnEvent(\"PressCommand0\")\n    {\n        Cmd(\"control.command.item0.trigger\");\n    }\n\n"
            "    CreateControl(\"PersistentBasePanel\", \"STATIC\") { Pos(0, -60); }\n}\nCreateControl(\"RequirePopup\", \"LISTBOX\") {}\n";
        fixed="DefineControlType(\"CommandPanelKey4\", \"STATIC\") {}\n"+fixed;
        const std::string own="CreateControl(\"VrvCommand4\", \"STATIC\")\n{\n\tPos(10, 177); Size(230, 16);\n\tCreateControl(\"Key\", \"CommandPanelKey\") { Text(\"4\"); }\n"
            "\tCreateControl(\"BG2\", \"CommandPanelItemBG2\") {}\n}\n"
            "CreateControl(\"VrvCommand0PodOn\", \"STATIC\")\n{\n\tPos(10, 279); Size(230, 16); Style(\"TRANSPARENT\");\n\tCreateControl(\"Key\", \"CommandPanelKey\") {Text(\"0\");}\n}\n"
            "CreateControl(\"VrvCommand0On\", \"STATIC\")\n{\n\tPos(10, 279); Size(230, 16); Style(\"TRANSPARENT\");\n\tCreateControl(\"Key\", \"CommandPanelKey\") {Text(\"0\");}\n}\n"
            "CreateControl(\"VrvCommandFOn\", \"STATIC\")\n{\n\tPos(10, 296); Size(230, 16); Style(\"TRANSPARENT\");\n\tCreateControl(\"Key\", \"CommandPanelKey\") {Text(\"F\");}\n}\n"
            "CreateControl(\"VrvTacticalRefresh\", \"STATIC\") { Size(1,1); }\n";
        const auto onRows=ProjectCommand(fixed,own);
        Check(onRows.find("Pos(2, 114); Size(170, 16);")!=onRows.npos && onRows.find("Pos(2, 186); Size(170, 16); Style(\"TRANSPARENT\");")!=onRows.npos &&
              onRows.find("Pos(2, 198); Size(170, 16); Style(\"TRANSPARENT\");")!=onRows.npos && onRows.find("{Text(\"F\");}")!=onRows.npos);
        Check(onRows.find("Pos(10,")==onRows.npos && onRows.find("\"CommandPanelItemBG_RightCap\") {}\n}")!=onRows.npos && onRows.find("CommandPanelItemBG2")==onRows.npos);
        Check(onRows.find("PersistentBasePanel")<onRows.find("VrvCommand4") && onRows.find("VrvTacticalRefresh")<onRows.find("RequirePopup"));
        // The panel's own key 4; 0 has none, its text stays.
        Check(onRows.find("\"CommandPanelKey4\") {}")!=onRows.npos && onRows.find("Text(\"4\")")==onRows.npos && onRows.find("{Text(\"0\");}")!=onRows.npos);
        Check(onRows.find("script.vrv.tactical.key7")!=onRows.npos && onRows.find("control.command.item0.trigger")!=onRows.npos);
        // The rows the mission runs on the HUD's panel: moved there too, as
        // written for the game's.
        const auto rowsOnly=CommandRows(fixed,own);
        Check(rowsOnly.find("Pos(2, 114); Size(170, 16);")!=rowsOnly.npos && rowsOnly.find("CommandPanelItemBG2")==rowsOnly.npos && rowsOnly.find("CommandPanel\"")==rowsOnly.npos);
        Check(CommandRows(panel,own)==own);
        const std::string base="CreateControl(\"BasePanel\", \"STATIC\") { Size(208, 54); "
            "CreateControl(\"Base2\", \"BUTTON\") { Pos(130, 0); } "
            "CreateControl(\"Base3\", \"BUTTON\") { Pos(170, 0); } ";
        const auto stockSat=SatelliteBaseButton(base+"}");
        Check(stockSat.find("CreateControl(\"VrvSatellite\", \"STATIC\")")!=stockSat.npos && stockSat.find("Size(38, 54)")!=stockSat.npos &&
              stockSat.find("NotifyParent(\"Button::Press\", \"VrvSatellite\")")!=stockSat.npos && stockSat.find("Text(\"4\")")!=stockSat.npos &&
              stockSat.find("vrv_bzcsat64.dds")!=stockSat.npos && stockSat.find("script.vrv.tactical.satellite")!=stockSat.npos);
        const auto vsrSat=SatelliteBaseButton(base+"CreateControl(\"Base4\", \"BasePanelButton\") { Align(\"<Base3\"); Image(\"icon_base_sat.tga\"); } }");
        Check(vsrSat.find("Image(\"icon_base_sat.tga\");")!=vsrSat.npos && vsrSat.find("VrvCommand4Satellite")==vsrSat.npos);
        Check(SatelliteBaseButton("unrelated UI").empty());
        // The game's panel at the right edge (Mirrored UI, T-504): VRV's rows
        // there too, by the panel's Pos; the game's own panel keeps them.
        const std::string gamePanel="CreateControl(\"CommandPanel\", \"STATIC\")\n{\n\tPos(10, 86);\n\tSize(185, 209);\n\tCreateControl(\"Cancel\", \"CommandPanelButton\") { Pos(0, 0); }\n"
            "\tOnEvent(\"PressCommand0\")\n\t{\n\t\tCmd(\"control.command.item0.trigger\");\n\t}\n}\n";
        const std::string right=std::regex_replace(gamePanel,std::regex("\tPos\\(10, 86\\);"),"\tPos(0, 90);\n\tGeom(\"RIGHT\");");
        Check(CommandRows(gamePanel,own)==own && ProjectCommand(gamePanel,own).find("Pos(10, 177); Size(230, 16);")!=std::string::npos);
        const auto rightRows=CommandRows(right,own);
        Check(rightRows.find("Geom(\"RIGHT\"); Pos(0, 181); Size(230, 16);")!=rightRows.npos && rightRows.find("Geom(\"RIGHT\"); Pos(0, 283); Size(230, 16); Style(\"TRANSPARENT\");")!=rightRows.npos &&
            rightRows.find("Pos(10,")==rightRows.npos);
        const auto rightPanel=ProjectCommand(right,own);
        Check(rightPanel.find("Geom(\"RIGHT\"); Pos(0, 181); Size(230, 16);")!=rightPanel.npos && rightPanel.find("Pos(10, 177)")==rightPanel.npos);
        Reject([&]{CommandRows(std::regex_replace(right,std::regex("\tPos\\(0, 90\\);\n"),""),own);});
        Reject([&]{CommandRows(panel+panel,own);});
        Reject([&]{ProjectCommand(fixed,"CreateControl(\"VrvCommand5\", \"STATIC\") { Pos(10, 180); Size(230, 16); }\n");});
        Reject([&]{ProjectCommand(std::regex_replace(fixed,std::regex("BG_RightCap"),"BG_Other"),own);});
        Reject([&]{ProjectCommand(std::regex_replace(fixed,std::regex("\"Command3\""),"\"Command33\""),own);});
        std::string escape="Exec(\"bzescape_play.cfg\");\nCreateControl(\"EscapePanel\",\"WINDOW\") {\n";
        for(const auto& event:{"Control::ActivateSelf","Control::DeactivateSelf","Play","Graphic","Sound","Load","Input","Game"}) escape+="OnEvent(\""+std::string(event)+"\") { Cmd(\"original.}\"); // { ignored\n }\n";
        escape+="}\n";
        for(bool network:{false,true}) {
            const auto out=ProjectEscape(escape,network);
            Check(out.find("Cmd(\"original.}\");")!=out.npos);
            Check(out.find("script.vrv.escape.enter")!=out.npos);
            Check(out.find("Exec(\"vrv_escape_heal.cfg\");")!=out.npos);
            Check(out.find("Exec(\"vrv_escape_graphic.cfg\");")!=out.npos);
            Check(out.find("FadeIn(\"|VrvEscapeAces\");")!=out.npos);
            // The LOD models switch is shown by the UI timer (UnitOrders::RefreshEscape).
            Check(out.find("|VrvEscapeGraphic")==out.npos);
            Check(out.find("FadeIn(\"|VrvEscapeNetwork\");")!=out.npos == network);
            if(network) {
                const auto start=out.find("OnEvent(\"Game\")");
                Check(out.substr(start,ClosingBrace(out,out.find('{',start))-start).find("FadeIn(\"|VrvEscapeNetwork\");")!=out.npos);
            }
            Reject([&]{ProjectEscape(out,network);});
        }
        Reject([&]{ProjectEscape(escape+"OnEvent(\"Play\") {}",false);});
        Reject([&]{ProjectEscape("unknown",false);});
        // The main menu's options screen: VRV's pages and values after the
        // game's pages, the block with the Play tab, the pages out with every
        // tab, the shown mark on opening; read back, the same file again.
        std::string options="Exec(\"bzescape_play.cfg\");\nExec(\"bzescape_input.cfg\");\nCreateControl(\"OptionPanel\",\"WINDOW\") {\n";
        for(const auto& event:{"Control::ActivateSelf","Control::DeactivateSelf","Play","Graphic","Sound","Load","Input","Back"}) options+="OnEvent(\""+std::string(event)+"\") { Cmd(\"original.}\"); // { ignored\n }\n";
        options+="}\n";
        {
            const auto out=ProjectShellOptions(options);
            Check(out.find("Exec(\"bzescape_input.cfg\");\r\nExec(\"vrv_shell_options.cfg\"); // VRV\r\nExec(\"vrv_menu_values.cfg\"); // VRV\r\nExec(\"vrv_shell_prefs.cfg\"); // VRV")!=out.npos);
            Check(out.find("Cmd(\"original.}\");")!=out.npos);
            const auto event=[&](const char* name) { const auto start=out.find(std::string("OnEvent(\"")+name+"\")"); return out.substr(start,ClosingBrace(out,out.find('{',start))-start); };
            Check(event("Play").find("FadeIn(\"|VrvShellPlay\");")!=out.npos && event("Play").find("FadeOut(\"|VrvShellOrders\");")!=out.npos);
            for(const auto* tab:{"Graphic","Sound","Load","Input","Back"})
                Check(event(tab).find("FadeOut(\"|VrvShellPlay\");")!=out.npos && event(tab).find("FadeOut(\"|VrvShellScreen\");")!=out.npos &&
                    event(tab).find("FadeOut(\"|VrvShellPrefs3\");")!=out.npos);
            Check(event("Control::ActivateSelf").find("Activate(\"|VrvShellPlay\");")!=out.npos &&
                event("Control::ActivateSelf").find("Cmd(\"vrv.menu.shown 1\");")!=out.npos && event("Control::ActivateSelf").find("Cmd(\"vrv.prefs.menu.shown 1\");")!=out.npos &&
                event("Control::ActivateSelf").find("Deactivate(\"|VrvShellPrefs1\");")!=out.npos);
            Check(event("Control::DeactivateSelf").find("Deactivate(\"|VrvShellHeal\");")!=out.npos &&
                event("Control::DeactivateSelf").find("vrv.menu.shown")==out.npos);
            for(int page=1;page<vrv::hudtune::kPAGES;++page) {
                const std::string root=vrv::gameprefs::kMENU_WINDOWS[page];
                for(const char* name:{"Control::ActivateSelf","Control::DeactivateSelf","Play","Graphic","Sound","Load","Input","Back"}) {
                    const std::string action=std::string(name).find("Control::")==0?"Deactivate":"FadeOut";
                    Check(event(name).find(action+"(\"|"+root+"\");")!=out.npos);
                }
            }
            Check(ProjectShellOptions(out)==out);
            const auto fresh=ProjectShellOptions(options,false);
            Check(fresh.find("Exec(\"vrv_shell_prefs.cfg\"); // VRV")!=fresh.npos &&
                fresh.find("Exec(\"vrv_menu_values.cfg\");")==fresh.npos);
            Check(ProjectShellOptions(fresh,false)==fresh);
        }
        Reject([&]{ProjectShellOptions(options+"OnEvent(\"Back\") {}");});
        Reject([&]{ProjectShellOptions("unknown");});
        Reject([&]{ProjectShellOptions(options+"Exec(\"vrv_shell_options.cfg\");\n");});
        // The editor's Object tool: VRV's objects at the end of the stock
        // Vehicle, Building and PowerUp lists, none in the others; read back,
        // the same file again.
        {
            std::string object1="CreateControl(\"ObjectListBox\", \"WINDOW\")\n{\n";
            for(int list=1;list<=5;++list) object1+="\tCreateControl(\"ObjectList"+std::to_string(list)+"\", \"LISTBOX\")\n\t{\n\t\tAddTextItem(\"stock"+std::to_string(list)+"\", \"Stock}\"); // { ignored\n\t\t//SetSelected(0);\n\t}\n";
            object1+="}\n";
            const std::string items="// list|odf|label\n1|evtank|Hadean_Tank\n2|ebrecy|Hadean_Recycler\n4|apammo|Hadean_Ammo\n1|cvtank|Cerberi_Tank\n5|Pool_mire2|VRV Pool mire2\n";
            const auto out=ProjectEditorObjects(object1,items);
            const auto list=[&](int n) { const auto start=out.find("\"ObjectList"+std::to_string(n)+"\""); return out.substr(start,ClosingBrace(out,out.find('{',start))-start); };
            Check(list(1).find("AddTextItem(\"evtank\", \"Hadean_Tank\"); // VRV")!=out.npos && list(1).find("cvtank")!=out.npos);
            Check(list(1).find("evtank")>list(1).find("stock1") && list(1).find("cvtank")>list(1).find("evtank"));
            Check(list(2).find("ebrecy")!=out.npos && list(2).find("evtank")==out.npos);
            Check(list(4).find("apammo")!=out.npos);
            // T-837: the generated pools go beside the stock ones in Resources.
            Check(list(5).find("AddTextItem(\"Pool_mire2\", \"VRV Pool mire2\"); // VRV")!=out.npos && list(5).find("Pool_mire2")>list(5).find("stock5"));
            Check(list(3).find("// VRV")==out.npos && list(2).find("Pool_mire2")==out.npos);
            Check(out.find("VrvPoolButton")!=out.npos && out.find("Cmd(\"vrv.editor.pool.press 1\")")!=out.npos);
            Check(out.find("VrvPoolButton")>out.find("\"ObjectList5\""));
            Check(ProjectEditorObjects(out,items)==out);
            Reject([&]{ProjectEditorObjects(object1,"3|evtank|Hadean_Tank\n");});
            Reject([&]{ProjectEditorObjects(object1,"1|../evtank|Hadean_Tank\n");});
            Reject([&]{ProjectEditorObjects(object1,"1|evtank|Hadean \"Tank\"\n");});
            Reject([&]{ProjectEditorObjects(object1,"// nothing\n");});
            Reject([&]{ProjectEditorObjects("unknown",items);});
            Reject([&]{ProjectEditorObjects(object1+object1,items);});
        }
        Reject([]{ClosingBrace("{ // no end",0);});
        Check(Section("[CraftClass] // current source comment")=="craftclass");
        std::map<std::string,Ini> inheritance={{"root",ParseIni("[GameObjectClass]\nclassLabel=\"wingman\"\n")},{"variant",ParseIni("[GameObjectClass]\nclassLabel=\"root\"\n")}};
        Check(RootClass(inheritance,"variant")=="wingman");
        inheritance["root"]=ParseIni("[GameObjectClass]\nclassLabel=\"variant\"\n");
        Check(RootClass(inheritance,"variant").empty());
        Reject([]{ProjectAi({},"[VRVAiPolicy]\nversion=2\n");});
        Reject([]{ProjectAi({},"[VRVAiPolicy]\nversion=1\n");});
        Reject([]{ParseIni("[Policy]\nkey=1\nkey=2\n",true);});
        const std::string quiet="RIFF"+std::string(40,'\0'), spoken="RIFF"+std::string("voice\0bytes",11);
        const auto radio=ProjectRadio({{"unit.odf","[VrvRadio]\ngoMsg=\"voice.wav\"\notherMsg=\"voice.wav\"\nattackMsg=\"../outside.wav\"\n"}},quiet,[&](const std::string& name){Check(name=="voice.wav");return spoken;});
        Check(radio.size()==2 && radio.at("voice.wav")==quiet && radio.at("vrv_voice_voice.wav")==spoken);
        Reject([&]{ProjectRadio({},"invalid",[](const std::string&){return "";});});
        std::map<std::string,std::string> archived={{"variant.odf","[GameObjectClass]\nclassLabel=\"packed_base\"\n"}};
        int archiveReads=0;
        CompleteAiOriginals(archived,[&](const std::string& name) {
            ++archiveReads;
            return name=="packed_base.odf" ? "[GameObjectClass]\nclassLabel=\"wingman\"\n" : "";
        });
        Check(archived.size()==2 && archiveReads==2);
        Check(RootClass({{"variant",ParseIni(archived.at("variant.odf"))},{"packed_base",ParseIni(archived.at("packed_base.odf"))}},"variant")=="wingman");
        Check(SafeOdfName("projectile(not used).odf"));
        Check(!SafeOdfName("../outside.odf"));
        Check(WorkshopRoot(std::filesystem::path("X:/Steam/steamapps/workshop/content/624970/123456/VRV/Missions/Instant.dll")).filename()=="624970");
        Check(WorkshopRoot(std::filesystem::path("X:/Steam/steamapps/common/BZ2R/battlezone2.exe")).filename()=="624970");
        Check(WorkshopRoot(std::filesystem::path("X:/unrelated/Instant.dll")).empty());
        // The Esc Play page names the taunt switch Talkative AI.
        {
            const std::string page="CreateControl(\"TauntsOnOff\", \"WINDOW\")\n{\n\tText(\"DM/IA/MPI Taunts:\");\n\tUseVar(\"options.play.taunts\");\n}\n";
            const auto named=ProjectPlayPage(page);
            Check(named.find("Text(\"Talkative AI (computer taunts):\");")!=named.npos && named.find("DM/IA/MPI")==named.npos &&
                named.find("UseVar(\"options.play.taunts\");")!=named.npos);
            Check(ProjectPlayPage(named)==named && ProjectPlayPage("CreateControl(\"Other\", \"WINDOW\")\n")=="CreateControl(\"Other\", \"WINDOW\")\r\n");
        }
        // Classic wrecks: a wreck powerup with the craft's model for every hover
        // craft that makes a crash; the craft's own crash is turned off, on top
        // of what the AI projection already wrote.
        {
            const std::map<std::string,std::string> originals={
                {"ivscout.odf","[GameObjectClass]\ngeometryName = \"ivscout00.fbx\"\nclassLabel = \"wingman\"\ncollisionName = \"ivscout_collision.fbx\"\ncollisionScale = 0.8\nmass = 2000\n"
                    "effectHard1 = \"hp_emit_1\"\neffectHard2 = \"HP_DUST_1\"\nunitName = \"Scout\"\n"},
                {"ivscout_vsr.odf","[GameObjectClass]\nclassLabel = \"ivscout\"\ngeometryScale = 1.2\n[CraftClass]\nhealth=5\n"},
                {"ivwalk.odf","[GameObjectClass]\ngeometryName = \"ivwalk00.fbx\"\nclassLabel = \"walker\"\n"},
                {"ivatank.odf","[GameObjectClass]\ngeometryName = \"ivatank00.fbx\"\nclassLabel = \"assaulttank\"\n"},
                {"ivtorp.odf","[GameObjectClass]\ngeometryName = \"ivtorp.fbx\"\nclassLabel = \"wingman\"\nUseVehicleCrashOnDeath = 0\n"},
                {"ivscout_quiet.odf","[GameObjectClass]\nclassLabel = \"ivscout\"\nUseVehicleCrashOnDeath = false\n"},
                {"apammo.odf","[GameObjectClass]\ngeometryName = \"apammo00.fbx\"\nclassLabel = \"ammopack\"\n"}};
            std::map<std::string,std::string> projected={{"ivscout_vsr.odf","[GameObjectClass]\r\nclassLabel = \"ivscout\"\r\ngeometryScale = 1.2\r\naiName = \"AttachWingman\" // VRV\r\n"},
                {"ivcmdr_vsr.odf","[GameObjectClass]\r\nclassLabel = \"ivscout_vsr\"\r\n"}};
            // Burning: the craft's damageEffect4 ([CraftClass] first, then
            // [GameObjectClass], dmgvhcl4 by default) on its own hover dust
            // hard point, or another hp_ effect point.
            Check(ProjectWrecks(originals,projected)==4 && projected.count("vrv_wreck_ivcmdr_vsr.odf"));
            {
                // Installed packs can list craft whose model never shipped.
                // Keep their native death while preserving scaled wrecks that
                // the engine can actually load or bake from an XSI/FBX.
                const std::map<std::string,std::string> candidates={
                    {"evdrone.odf","[GameObjectClass]\nclassLabel=\"wingman\"\ngeometryName=\"evdrone00.xsi\"\ngeometryScale=0.70\n"},
                    {"ivmbike.odf","[GameObjectClass]\nclassLabel=\"wingman\"\ngeometryName=\"ivmbik00.fbx\"\ngeometryScale=1.10\n"},
                    {"ivsmileplt.odf","[GameObjectClass]\nclassLabel=\"turrettank\"\ngeometryName=\"smileplt.xsi\"\ngeometryScale=3.00\n"},
                    {"fvrbomb.odf","[GameObjectClass]\nclassLabel=\"wingman\"\ngeometryName=\"fvrbomb00.xsi\"\n"},
                    {"ivsmilepltg.odf","[GameObjectClass]\nclassLabel=\"turrettank\"\ngeometryName=\"smilepltg.xsi\"\ngeometryScale=3.00\n"},
                    {"fvrbomb_vsr.odf","[GameObjectClass]\nclassLabel=\"wingman\"\ngeometryName=\"fvrbombvsr00.xsi\"\n"}};
                const std::set<std::string> available={"evdrone00.msh","smilepltg_3.00.msh","fvrbombvsr00.msh"};
                std::map<std::string,std::string> bounded;
                Check(ProjectWrecks(candidates,bounded,[&](const std::string& name){return available.count(name)!=0;})==2);
                Check(bounded.count("vrv_wreck_ivsmilepltg.odf") && bounded.count("vrv_wreck_fvrbomb_vsr.odf") &&
                    !bounded.count("vrv_wreck_evdrone.odf") && !bounded.count("vrv_wreck_ivmbike.odf") &&
                    !bounded.count("vrv_wreck_ivsmileplt.odf") && !bounded.count("vrv_wreck_fvrbomb.odf"));
                Check(Get(Lines(bounded.at("vrv_wreck_ivsmilepltg.odf")),"gameobjectclass","geometryscale")=="3.00" &&
                    !bounded.count("evdrone.odf") && !bounded.count("ivmbike.odf"));
                std::map<std::string,std::string> bakeable;
                Check(ProjectWrecks({*candidates.find("ivmbike.odf")},bakeable,
                    [](const std::string& name){return name=="ivmbik00.fbx";})==1 &&
                    Get(Lines(bakeable.at("vrv_wreck_ivmbike.odf")),"gameobjectclass","geometryscale")=="1.10");
                std::map<std::string,std::string> fallback;
                int made=0;
                const auto exists=[&](const std::string& file){return file=="ivmbik00.msh" || fallback.count(file)!=0;};
                const auto bake=[&](const std::string& file,float scale) {
                    Check(file=="ivmbik00.msh" && fabsf(scale-1.1f)<0.000001f);
                    ++made;fallback["vrv_wm_bike.msh"]="baked fixture";
                    return std::string("vrv_wm_bike.msh");
                };
                const std::map<std::string,std::string> bikes={
                    {"ivmbike.odf","[GameObjectClass]\nclassLabel=wingman\ngeometryName=ivmbik00.fbx\n"},
                    {"ivmbike_vsr.odf","[GameObjectClass]\nclassLabel=ivmbike\ngeometryScale=1.10\n"},
                    {"ivmbikecpuinsane_vsr.odf","[GameObjectClass]\nclassLabel=ivmbike_vsr\n"}};
                Check(WreckFallback(&ProjectWrecks,bikes,fallback,exists,bake)==3 && made==2);
                for(const char* variant:{"ivmbike_vsr","ivmbikecpuinsane_vsr"}) {
                    const auto wreck=Lines(fallback.at(std::string("vrv_wreck_")+variant+".odf"));
                    Check(Get(wreck,"gameobjectclass","geometryname")=="\"vrv_wm_bike.xsi\"" &&
                        Get(wreck,"gameobjectclass","geometryscale")=="1.0" &&
                        Get(Lines(fallback.at(std::string(variant)+".odf")),"vrvwreck","odf")==
                            std::string("\"vrv_wreck_")+variant+"\"");
                }
                std::map<std::string,std::string> failed;
                Check(WreckFallback(&ProjectWrecks,{*candidates.find("ivmbike.odf")},failed,
                    [](const std::string& file){return file=="ivmbik00.msh";},
                    [](const std::string&,float){return std::string();})==0 && failed.empty());
                Check(WreckFallback(&ProjectWrecks,{*candidates.find("ivmbike.odf")},failed,
                    [](const std::string&){return false;},
                    [](const std::string&,float)->std::string {throw std::runtime_error("baked without a base model");})==0);
            }
            Check(Get(Lines(projected.at("vrv_wreck_ivscout_vsr.odf")),"gameobjectclass","effecthard1")=="\"HP_DUST_1\"" &&
                Get(Lines(projected.at("vrv_wreck_ivscout_vsr.odf")),"gameobjectclass","effectname1")=="\"dmgvhcl4\"" &&
                Get(Lines(projected.at("vrv_wreck_ivscout_vsr.odf")),"vrvwreck","burn")=="\"dmgvhcl4\""); // for ProjectWreckFire
            {
                // A network game preloads VRV's own effects through GameObjects
                // naming them (game log "UHOH: MP late-loading non-Gameobject").
                std::map<std::string,std::string> carried=projected;
                Check(ProjectPreloadCarriers(carried)==7 && carried.count("vrv_preload_jet_isdf.odf") && carried.count("vrv_preload_shieldglint.odf") && carried.count("vrv_preload_service_refresh.odf") && carried.count("vrv_preload_walkerxpl.odf"));
                const auto carrier=Lines(carried.at("vrv_preload_jet_scion.odf"));
                Check(Get(carrier,"gameobjectclass","explosionname")=="\"vrv_jet_scion\"" && Get(carrier,"gameobjectclass","classlabel")=="\"powerup\"" &&
                    !Get(carrier,"gameobjectclass","geometryname").empty());
                std::map<std::string,std::string> none={{"ivscout_vsr.odf","[GameObjectClass]\n"}};
                Check(ProjectPreloadCarriers(none)==0 && none.size()==1); // no wreck to copy, no carrier
            }
            {
                std::map<std::string,std::string> burning;
                const std::map<std::string,std::string> fer={
                    {"cvscout.odf","[GameObjectClass]\ngeometryName = \"cvscout00.xsi\"\nclassLabel = \"wingman\"\neffectHard1 = \"hp_trail_1\"\n"
                        "[CraftClass]\ndamageEffect4 = \"dmgvhcl_c4\" // FE:R\n"},
                    {"cvnone.odf","[GameObjectClass]\ngeometryName = \"cvnone00.xsi\"\nclassLabel = \"wingman\"\neffectHard1 = \"hp_dust_1\"\n"
                        "[CraftClass]\ndamageEffect4 = \"NULL\"\n"},
                    {"cvbare.odf","[GameObjectClass]\ngeometryName = \"cvbare00.xsi\"\nclassLabel = \"wingman\"\neffectHard1 = \"tractor_l\"\n"}};
                Check(ProjectWrecks(fer,burning)==3);
                Check(Get(Lines(burning.at("vrv_wreck_cvscout.odf")),"gameobjectclass","effectname1")=="\"dmgvhcl_c4\"" &&
                    Get(Lines(burning.at("vrv_wreck_cvscout.odf")),"gameobjectclass","effecthard1")=="\"hp_trail_1\"");
                Check(Get(Lines(burning.at("vrv_wreck_cvnone.odf")),"gameobjectclass","effectname1").empty() &&
                    Get(Lines(burning.at("vrv_wreck_cvnone.odf")),"vrvwreck","burn").empty()); // NULL: no smoke
                Check(Get(Lines(burning.at("vrv_wreck_cvbare.odf")),"vrvwreck","burn")=="\"dmgvhcl4\""); // its mesh may have a point
                Check(Get(Lines(burning.at("vrv_wreck_cvbare.odf")),"gameobjectclass","effecthard1").empty()); // no hp_ point: none
                Check(Get(Lines(burning.at("vrv_wreck_cvbare.odf")),"gameobjectclass","unitname")=="\"Wreck\""); // a craft without a name
            }
            // The wreck keeps the craft's name, inherited.
            Check(Get(Lines(projected.at("vrv_wreck_ivscout_vsr.odf")),"gameobjectclass","unitname")=="\"Scout\"" &&
                Get(Lines(projected.at("vrv_wreck_ivscout.odf")),"gameobjectclass","unitname")=="\"Scout\"");
            Check(projected.count("vrv_wreck_ivscout.odf") && projected.count("vrv_wreck_ivscout_vsr.odf") &&
                !projected.count("vrv_wreck_ivtorp.odf") && !projected.count("vrv_wreck_apammo.odf"));
            // Weight classes: hover craft 1, tracked craft 2, each with its
            // own end and life; a walker keeps its death animation (no wreck)
            // and dies in the heaviest explosion.
            for(const auto& weight:std::vector<std::tuple<std::string,std::string,std::string,std::string>>{
                {"vrv_wreck_ivscout.odf","1","\"vrv_wreckxpl\"","4.0"},{"vrv_wreck_ivatank.odf","2","\"vrv_wreckxpl2\"","4.5"}}) {
                const auto w=Lines(projected.at(std::get<0>(weight)));
                Check(Get(w,"vrvwreck","tier")==std::get<1>(weight) && Get(w,"gameobjectclass","explosionname")==std::get<2>(weight) &&
                    Get(w,"gameobjectclass","lifespan")==std::get<3>(weight));
            }
            Check(!projected.count("vrv_wreck_ivwalk.odf") &&
                Get(Lines(projected.at("ivwalk.odf")),"gameobjectclass","explosionname")=="\"vrv_walkerxpl\"");
            const auto wreck=Lines(projected.at("vrv_wreck_ivscout_vsr.odf"));
            Check(Get(wreck,"gameobjectclass","classlabel")=="\"powerup\"" && Get(wreck,"gameobjectclass","geometryname")=="\"ivscout00.fbx\"" &&
                Get(wreck,"gameobjectclass","geometryscale")=="1.2" && Get(wreck,"gameobjectclass","lifespan")=="4.0");
            Check(Get(wreck,"gameobjectclass","cancollide")=="true" && Get(wreck,"gameobjectclass","boxcollide")=="true");
            Check(Get(wreck,"gameobjectclass","ignoremissinginf")=="true"); // no "...inf does not exist" when looked at
            Check(Get(wreck,"gameobjectclass","collisionname")=="\"ivscout_collision.fbx\"" &&
                Get(wreck,"gameobjectclass","collisionscale")=="0.8" && Get(wreck,"gameobjectclass","mass")=="2000");
            Check(Get(wreck,"powerupclass","hitmask")=="0" && Get(wreck,"powerupclass","lift_spring")=="0.0" &&
                Get(wreck,"powerupclass","explodeendoflifespan")=="true" && Get(wreck,"gameobjectclass","explosionname")=="\"vrv_wreckxpl\"");
            Check(Get(wreck,"gameobjectclass","maxhealth")=="0"); // blast/weapon damage cannot shorten the lifespan
            for(const char* axis:{"x","y","z"}) {
                Check(Get(wreck,"powerupclass",std::string("stationaryvelocdamp")+axis)=="0.0");
                Check(Get(wreck,"powerupclass",std::string("stationaryalphadamp")+axis)=="0.0");
            }
            const auto craft=Lines(projected.at("ivscout_vsr.odf"));
            Check(Get(craft,"gameobjectclass","usevehiclecrashondeath")=="false" && Get(craft,"gameobjectclass","ainame")=="\"AttachWingman\"");
            Check(Get(Lines(projected.at("ivscout.odf")),"gameobjectclass","usevehiclecrashondeath")=="false" &&
                Get(Lines(projected.at("ivwalk.odf")),"gameobjectclass","usevehiclecrashondeath").empty() && !projected.count("ivtorp.odf"));
            // The craft names its own wreck (ClassicWrecks.cpp reads the line);
            // a walker names none; a craft that keeps its crash off itself
            // inherits no wreck from its ancestor.
            Check(Get(craft,"vrvwreck","odf")=="\"vrv_wreck_ivscout_vsr\"" &&
                Get(Lines(projected.at("ivscout.odf")),"vrvwreck","odf")=="\"vrv_wreck_ivscout\"" &&
                Get(Lines(projected.at("ivatank.odf")),"vrvwreck","odf")=="\"vrv_wreck_ivatank\"" &&
                Get(Lines(projected.at("ivwalk.odf")),"vrvwreck","odf").empty());
            Check(projected.count("ivscout_quiet.odf") && Get(Lines(projected.at("ivscout_quiet.odf")),"vrvwreck","odf")=="\"\"" &&
                !projected.count("vrv_wreck_ivscout_quiet.odf") && projected.at("ivscout.odf").find("[VrvWreck]")!=std::string::npos);
            Check(ProjectWrecks(originals,projected)==0);
        }
        // The wreck's end: the player's crash explosion with its damage, kick
        // and sound, plus fireball, shock ring, dust ring and dust; standalone
        // without the original; never past 16 particle types.
        {
            const auto blast=Lines(ProjectWreckExplosion("[ExplosionClass]\nclassLabel = \"explosion\"\nparticleTypes = 3\n"
                "particleClass1 = \"xvchxpl.flame1\"\nparticleClass2 = \"xvchxpl.flame2\"\nparticleClass3 = \"xvchxpl.smoke\"\n"
                "explSound = \"xsv1.wav\"\ndamageRadius = 10.0\nkickVeloc = 2.0\n[Flame1]\nlifeTime = 0.5\n"));
            Check(Get(blast,"explosionclass","particletypes")=="9" && Get(blast,"explosionclass","particleclass1")=="\"xvchxpl.flame1\"" &&
                Get(blast,"explosionclass","particleclass5")=="\"vrv_wreckxpl.vrvshock\"" &&
                Get(blast,"explosionclass","particleclass8")=="\"vrv_wreckxpl.vrvring\"" &&
                Get(blast,"explosionclass","particleclass9")=="\"vrv_wreckxpl.vrvdust\"");
            Check(Get(blast,"vrvring","renderbase")=="\"draw_planar\"" && Get(blast,"vrvring","texturename")=="\"ring.tga\"" &&
                Get(blast,"vrvring","startcolor")=="\"255 100 0 127\"" && Get(blast,"vrvring","finishradius")=="30.0"); // the stock craft death's ring
            Check(Get(blast,"vrvshock","startcolor")=="\"255 100 0 200\"" && Get(blast,"vrvball","startcolor")=="\"255 100 0 160\"" &&
                Get(blast,"vrvshock","finishcolor")==Get(blast,"vrvring","finishcolor")); // all in the ring's orange
            Check(Get(blast,"explosionclass","damageradius")=="10.0" && Get(blast,"explosionclass","kickveloc")=="2.0" &&
                Get(blast,"explosionclass","explsound")=="\"xsv1.wav\"");
            Check(Get(blast,"vrvshock","renderbase")=="\"draw_sprite\"" && Get(blast,"vrvshock","finishradius")=="40.0" &&
                Get(blast,"vrvball","renderbase")=="\"draw_sphere\"" && Get(blast,"vrvsplash","renderbase")=="\"draw_planar\"" &&
                Get(blast,"flame1","lifetime")=="0.5");
            const auto alone=Lines(ProjectWreckExplosion(""));
            Check(Get(alone,"explosionclass","particletypes")=="6" && Get(alone,"explosionclass","damageradius")=="10.0" &&
                Get(alone,"explosionclass","particleclass2")=="\"vrv_wreckxpl.vrvshock\"");
            const auto full=Lines(ProjectWreckExplosion("[ExplosionClass]\nparticleTypes = 14\n"));
            Check(Get(full,"explosionclass","particletypes")=="16" && Get(full,"explosionclass","particleclass16")=="\"vrv_wreckxpl.vrvshock\"" &&
                Get(full,"explosionclass","particleclass17").empty());
            // Heavier ends: tracked craft x1.5, walkers x2.2 with a light flash;
            // damage, its radius and the kick up, the kick well short of a bomb's.
            const std::string crash="[ExplosionClass]\nparticleTypes = 3\nparticleClass1 = \"xvchxpl.flame1\"\nparticleClass2 = \"xvchxpl.flame2\"\n"
                "particleClass3 = \"xvchxpl.smoke\"\ndamageRadius = 10.0\ndamageValue(N) = 30\ndamageValue(H) = 10\nkickRadius = 20.0\nkickVeloc = 2.0\nkickOmega = 1.0\n";
            const auto light=Lines(ProjectWreckExplosion(crash,1)), medium=Lines(ProjectWreckExplosion(crash,2)), heavy=Lines(ProjectWreckExplosion(crash,3,"vrv_walkerxpl"));
            Check(Get(light,"explosionclass","particleclass4")=="\"vrv_wreckxpl.vrvfireball\"" && Get(light,"explosionclass","damageradius")=="10.0");
            Check(Get(medium,"explosionclass","particleclass4")=="\"vrv_wreckxpl2.vrvfireball\"" && Get(medium,"vrvball","finishradius")=="27.0" &&
                Get(medium,"explosionclass","damageradius")=="15.0" && Get(medium,"explosionclass","kickveloc")=="2.6" &&
                Get(medium,"explosionclass","particlecount9")=="27" && Get(medium,"vrvflash","renderbase").empty());
            Check(Get(heavy,"explosionclass","particleclass5")=="\"vrv_walkerxpl.vrvflash\"" && Get(heavy,"vrvflash","renderbase")=="\"draw_light\"" &&
                Get(heavy,"vrvball","finishradius")=="39.6" && Get(heavy,"vrvshock","lifetime")=="0.9" &&
                Get(heavy,"explosionclass","damageradius")=="20.0" && Get(heavy,"explosionclass","kickradius")=="40.0" &&
                Get(heavy,"explosionclass","kickveloc")=="3.2" && Get(heavy,"explosionclass","particletypes")=="10");
            Check(ProjectWreckExplosion(crash,3).find("damageValue(N) = 75")!=std::string::npos &&
                ProjectWreckExplosion(crash,2).find("damageValue(H) = 15")!=std::string::npos && ProjectWreckExplosion(crash,1).find("damageValue(N) = 30")!=std::string::npos);
        }
        // Dark wrecks: a copy of the craft's mesh naming dark copies of its
        // materials, the names as long as the originals.
        {
            Check(DarkName("ivscout00_1.material")=="vifpbhg55_6.material" && DarkName("ivscout00.fbx")=="vifpbhg55.fbx" &&
                DarkName("fvscout_skel_Wing.material")=="sifpbhg_fxry_Jvat.material" && DarkName(DarkName("ab9.xsi"))=="ab9.xsi");
            auto record=[](const std::string& name){ std::string r("\x3e\x51\x09\x97",4); const uint16_t n=(uint16_t)(name.size()+1);
                r.append((const char*)&n,2); r+=name; r+=std::string(1,'\0'); return r; };
            std::string body=std::string(7,'\x11')+record("ivscout00_1.material")+std::string(5,'\x22')+record("ivscout00_3.material")+
                record("ivscout00_1.material")+std::string("\x3e\xa9\xf1\x47\xbb\xe3",6);
            std::string mesh("DOCB",4); for(uint32_t v:{1u,1u,0u,0u,0u,0u,0u,0u,0u,0u,2105447111u,(uint32_t)body.size()}) mesh.append((const char*)&v,4);
            mesh+=body;
            Check(MeshBytes(mesh+std::string(1,'\0'))==mesh && MeshBytes("DOCX"+mesh.substr(4)).empty()); // LoadFile's terminator off
            std::string dark=mesh; const auto names=DarkenMesh(dark);
            Check(names.size()==2 && names[0]=="ivscout00_1.material" && names[1]=="ivscout00_3.material" && dark.size()==mesh.size());
            Check(dark.find("vifpbhg55_6.material")!=std::string::npos && dark.find("ivscout00_")==std::string::npos &&
                dark.compare(0,52,mesh,0,52)==0); // only the names change
            const auto material=Lines(DarkMaterial("[solid]\ndiffuse = 0.666667  0.666667  0.666667  1.000000\nspecular = 0.8 0.8 0.8 1\n"
                "emissive = 0.5 0.5 0.5 1\nspecularPower = 32.0\n\n[texture]\ndiffuse = ivscou00.dds\nteamColor = ivscou00_c.dds\nemissive = ivscou00_e.dds\nnormal = ivscou00_n.dds\n"));
            Check(Get(material,"texture","teamcolor").empty()); // no team colour on a burnt-out wreck
            Check(Get(material,"solid","diffuse")=="0.133333  0.133333  0.133333  1.000000" && Get(material,"solid","specular")=="0.200000  0.200000  0.200000  1.000000" &&
                Get(material,"solid","emissive")=="0.000000  0.000000  0.000000  1.000000" && Get(material,"solid","specularpower")=="32.0");
            Check(Get(material,"texture","diffuse")=="ivscou00.dds" && Get(material,"texture","emissive").empty() && Get(material,"texture","normal")=="ivscou00_n.dds");
            // Wreck fire: a hard point the wreck's own mesh has; a tracked
            // craft's (and one without a point in its ODF) smoke point first,
            // never the tread's dust; a hover craft keeps its ODF's point.
            {
                std::string hpBody=record("mainbody")+record("hp_dust_1")+std::string(3,'\x33')+record("HP_COM_1")+record("hp_smoke_1")+
                    record("hp_dust_1")+record("hp_vehicle_1")+record("ivscav00_1.material");
                std::string hpMesh("DOCB",4); for(uint32_t v:{1u,1u,0u,0u,0u,0u,0u,0u,0u,0u,2105447111u,(uint32_t)hpBody.size()}) hpMesh.append((const char*)&v,4);
                hpMesh+=hpBody;
                const auto points=MeshHardPoints(hpMesh);
                Check(points.size()==4 && points[0]=="hp_dust_1" && points[1]=="HP_COM_1" && points[2]=="hp_smoke_1" && points[3]=="hp_vehicle_1");
                Check(BurnPoint(points,"hp_dust_1",2)=="hp_smoke_1" && BurnPoint(points,"hp_dust_1",1)=="hp_dust_1" &&
                    BurnPoint(points,"",1)=="hp_smoke_1" && BurnPoint(points,"hp_com_9",1)=="hp_smoke_1"); // the ODF's point not in the mesh
                const std::map<std::string,std::string> units{
                    {"walker.odf","[GameObjectClass]\nclassLabel = \"constructionrig\"\ngeometryName = \"unit.fbx\"\n"},
                    {"pilot.odf","[GameObjectClass]\nclassLabel = \"person\"\ngeometryName = \"unit.fbx\"\n"},
                    {"silent.odf","[GameObjectClass]\nclassLabel = \"walker\"\n[CraftClass]\ndamageEffect4 = \"NULL\"\n"}};
                std::map<std::string,std::string> bodies;
                Check(ProjectDeathBodies(units,bodies,[](const auto& name){return name=="unit.msh";},
                    [&](const auto& name){return name=="unit.msh" ? hpMesh : std::string{};})==3);
                const auto walker=ParseIni(bodies.at("vrv_body_walker.odf"));
                const auto pilot=ParseIni(bodies.at("vrv_body_pilot.odf"));
                Check(IniValue(walker,"gameobjectclass","effecthard1")=="\"hp_smoke_1\"" &&
                    IniValue(walker,"gameobjectclass","effectname1")=="\"dmgvhcl4\"");
                Check(IniValue(walker,"gameobjectclass","lifespan")=="6.0" &&
                    IniValue(pilot,"gameobjectclass","lifespan")=="4.0" && IniValue(pilot,"gameobjectclass","effectname1").empty());
                Check(IniValue(ParseIni(bodies.at("vrv_body_silent.odf")),"gameobjectclass","effectname1").empty());
                Check(BurnPoint({"hp_eyepoint","hp_dust_1","hp_gun_1"},"",2)=="hp_gun_1" && BurnPoint({"hp_eyepoint","hp_dust_1"},"",2)=="hp_dust_1" &&
                    BurnPoint({"hp_eyepoint","hp_trail_1"},"",2)=="hp_trail_1" && BurnPoint({"hp_dummyroot"},"",2).empty() && BurnPoint({},"hp_x",2)=="hp_x");
                std::map<std::string,std::string> fire={
                    {"vrv_wreck_ivscav.odf","[GameObjectClass]\r\ngeometryName = \"ivscav00.xsi\"\r\neffectHard1 = \"hp_dust_1\"\r\neffectName1 = \"dmgvhcl4\"\r\n[VrvWreck]\r\ntier = 2\r\nburn = \"dmgvhcl4\"\r\n"},
                    {"vrv_wreck_ivcons.odf","[GameObjectClass]\r\ngeometryName = \"ivscav00.xsi\"\r\n[VrvWreck]\r\ntier = 1\r\nburn = \"dmgvhcl_c4\"\r\n"},
                    {"vrv_wreck_ivnull.odf","[GameObjectClass]\r\ngeometryName = \"ivscav00.xsi\"\r\n[VrvWreck]\r\ntier = 2\r\n"},
                    {"vrv_wreck_ivgone.odf","[GameObjectClass]\r\ngeometryName = \"ivgone00.xsi\"\r\n[VrvWreck]\r\ntier = 2\r\nburn = \"dmgvhcl4\"\r\n"}};
                int reads=0;
                Check(ProjectWreckFire(fire,[&](const std::string& name) { ++reads; return (name=="ivscav00.msh")?hpMesh+std::string(1,'\0'):std::string(); })==2);
                Check(reads==2); // each mesh read once
                Check(Get(Lines(fire.at("vrv_wreck_ivscav.odf")),"gameobjectclass","effecthard1")=="\"hp_smoke_1\"" &&
                    Get(Lines(fire.at("vrv_wreck_ivscav.odf")),"gameobjectclass","effectname1")=="\"dmgvhcl4\"");
                Check(Get(Lines(fire.at("vrv_wreck_ivcons.odf")),"gameobjectclass","effecthard1")=="\"hp_smoke_1\"" &&
                    Get(Lines(fire.at("vrv_wreck_ivcons.odf")),"gameobjectclass","effectname1")=="\"dmgvhcl_c4\"");
                Check(Get(Lines(fire.at("vrv_wreck_ivnull.odf")),"gameobjectclass","effecthard1").empty() && // damageEffect4 NULL: no fire
                    Get(Lines(fire.at("vrv_wreck_ivgone.odf")),"gameobjectclass","effecthard1").empty()); // no mesh: as the ODF says
            }
            // A player craft with no fifth weapon slot: the engine's forced
            // weapon creation faults when the slot has no node, so the slot is
            // declared only from a weapon node the craft's own mesh carries.
            {
                auto record=[](const std::string& name){ std::string r("\x3e\x51\x09\x97",4); const uint16_t n=(uint16_t)(name.size()+1);
                    r.append((const char*)&n,2); r+=name; r+=std::string(1,'\0'); return r; };
                std::string jetBody=record("mainbody")+record("HP_GUN_1")+record("HP_GUN_2")+record("HP_ROCKET_1")+
                    record("HP_SPECIAL_1")+record("HP_ROCKET_2")+record("HP_LIGHT_1");
                std::string jetMesh("DOCB",4);
                for(uint32_t v:{1u,1u,0u,0u,0u,0u,0u,0u,0u,0u,2105447111u,(uint32_t)jetBody.size()}) jetMesh.append((const char*)&v,4);
                jetMesh+=jetBody;
                std::map<std::string,std::string> craft={
                    {"ivscout.odf","[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"ivscout00.fbx\"\r\n"
                        "weaponHard1 = \"HP_GUN_1\"\r\nweaponHard2 = \"HP_GUN_2\"\r\nweaponHard3 = \"HP_ROCKET_1\"\r\n"
                        "weaponHard4 = \"HP_SPECIAL_1\"\r\nweaponName4 = \"\"\r\n"},
                    {"ivtank.odf","[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"ivscout00.fbx\"\r\n"
                        "weaponHard1 = \"HP_GUN_1\"\r\nweaponHard2 = \"HP_GUN_2\"\r\nweaponHard3 = \"HP_ROCKET_1\"\r\n"
                        "weaponHard4 = \"HP_SPECIAL_1\"\r\nweaponHard5 = \"HP_LIGHT_1\"\r\nweaponName5 = \"\"\r\n"},
                    {"ivscav.odf","[GameObjectClass]\r\nclassLabel = \"scavenger\"\r\ngeometryName = \"ivscout00.fbx\"\r\n"
                        "weaponHard1 = \"HP_GUN_1\"\r\n"},
                    {"ivnone.odf","[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"ivgone00.fbx\"\r\n"
                        "weaponHard1 = \"HP_GUN_1\"\r\n"}};
                const auto read=[&](const std::string& name) {
                    return (name=="ivscout00.msh")?jetMesh+std::string(1,'\0'):std::string(); };
                Check(ProjectJetHardpoints(craft,read)==1);
                std::string mortarBody=record("HP_MORTAR_1")+record("HP_MORTAR_2")+record("HP_SPECIAL_1");
                std::string mortarMesh("DOCB",4);
                for(uint32_t v:{1u,1u,0u,0u,0u,0u,0u,0u,0u,0u,2105447111u,(uint32_t)mortarBody.size()}) mortarMesh.append((const char*)&v,4);
                mortarMesh+=mortarBody;
                const std::string bike=
                    "[GameObjectClass]\nclassLabel=\"wingman\"\ngeometryName=\"ivbike00.fbx\"\n"
                    "weaponHard1=\"HP_MORTAR_1\"\nweaponName1=\"gmortar\"\nweaponHard2=\"HP_SPECIAL_1\"\n"
                    "[CraftClass]\nattackTask=\"MortarBikeAttack\"\n";
                std::map<std::string,std::string> mortarCraft={{"ivbike.odf",bike}};
                const auto readBike=[&](const std::string& name){
                    return name=="ivbike00.msh" ? mortarMesh+std::string(1,'\0') : std::string();
                };
                Check(ProjectJetHardpoints(mortarCraft,readBike)==1);
                const auto mounted=Lines(mortarCraft.at("ivbike.odf"));
                Check(Get(mounted,"gameobjectclass","weaponname1")=="\"gmortar\"" &&
                    Get(mounted,"gameobjectclass","weapongroup1").empty() &&
                    Get(mounted,"gameobjectclass","weaponhard5")=="\"HP_MORTAR_2\"" &&
                    Get(mounted,"gameobjectclass","weapongroup5")=="2");
                auto assigned=Lines(bike);
                Set(assigned,"gameobjectclass","weapongroup1","2");
                mortarCraft={{"ivbike.odf",Join(assigned)}};
                Check(ProjectJetHardpoints(mortarCraft,readBike)==1);
                Check(Get(Lines(mortarCraft.at("ivbike.odf")),"gameobjectclass","weapongroup5")=="3");
                Set(assigned,"gameobjectclass","weapongroup1","3");
                mortarCraft={{"ivbike.odf",Join(assigned)}};
                Check(ProjectJetHardpoints(mortarCraft,readBike)==0 && mortarCraft.at("ivbike.odf")==Join(assigned));
                const auto scout=Lines(craft.at("ivscout.odf"));
                // HP_ROCKET_2 is the one weapon node the ODF does not already use.
                Check(Get(scout,"gameobjectclass","weaponhard5")=="\"HP_ROCKET_2\"" &&
                    Get(scout,"gameobjectclass","weaponname5")=="\"\"" && Get(scout,"gameobjectclass","weaponassault5")=="0");
                Check(Get(scout,"gameobjectclass","weaponhard4")=="\"HP_SPECIAL_1\"" &&
                    Get(scout,"gameobjectclass","weaponhard1")=="\"HP_GUN_1\""); // ordinary hardpoints are untouched
                Check(Get(Lines(craft.at("ivtank.odf")),"gameobjectclass","weaponhard5")=="\"HP_LIGHT_1\""); // a craft that already declares a fifth slot keeps it
                Check(Get(Lines(craft.at("ivscav.odf")),"gameobjectclass","weaponhard5").empty()); // a craft the jet may not push is left alone
                Check(Get(Lines(craft.at("ivnone.odf")),"gameobjectclass","weaponhard5").empty()); // a craft whose mesh is missing gets no invented slot
            }
            std::map<std::string,std::string> wrecks={
                {"vrv_wreck_ivscout.odf","[GameObjectClass]\r\nclassLabel = \"powerup\"\r\ngeometryName = \"ivscout00.fbx\"\r\n"},
                {"vrv_wreck_ivscout_vsr.odf","[GameObjectClass]\r\ngeometryName = \"ivscout00.fbx\"\r\n"},
                {"vrv_wreck_ivnone.odf","[GameObjectClass]\r\ngeometryName = \"ivnone00.fbx\"\r\n"},
                {"vrv_wreckxpl.odf","[ExplosionClass]\r\n"}};
            const auto read=[&](const std::string& name) {
                if(name=="ivscout00.msh") return mesh+std::string(1,'\0');
                if(name=="ivscout00_1.material") return std::string("[solid]\r\ndiffuse = 1 1 1 1\r\n")+std::string(1,'\0');
                if(name=="ivscout00_3.material") return std::string("[solid]\r\nambient = 0.5 0.5 0.5 1\r\n");
                return std::string(); };
            Check(ProjectDarkWrecks(wrecks,read)==2);
            Check(Get(Lines(wrecks.at("vrv_wreck_ivscout.odf")),"gameobjectclass","geometryname")=="\"vifpbhg55.fbx\"" &&
                Get(Lines(wrecks.at("vrv_wreck_ivscout_vsr.odf")),"gameobjectclass","geometryname")=="\"vifpbhg55.fbx\"" &&
                Get(Lines(wrecks.at("vrv_wreck_ivnone.odf")),"gameobjectclass","geometryname")=="\"ivnone00.fbx\""); // no mesh: the craft's look
            Check(wrecks.count("vifpbhg55.msh") && wrecks.at("vifpbhg55.msh")==dark &&
                Get(Lines(wrecks.at("vifpbhg55_6.material")),"solid","diffuse")=="0.200000  0.200000  0.200000  1.000000" &&
                wrecks.count("vifpbhg55_8.material") && wrecks.size()==7);
            std::map<std::string,std::string> scaled={
                {"vrv_wreck_scaled.odf","[GameObjectClass]\ngeometryName = \"ivscout00.fbx\"\ngeometryScale = 1.10\n"}};
            Check(ProjectDarkWrecks(scaled,read)==0 &&
                Get(Lines(scaled.at("vrv_wreck_scaled.odf")),"gameobjectclass","geometryname")=="\"ivscout00.fbx\"");
            const auto scaledRead=[&](const std::string& name) {
                return name=="ivscout00_1.10.msh"?mesh:read(name);
            };
            Check(ProjectDarkWrecks(scaled,scaledRead)==1 && scaled.count("vifpbhg55_1.10.msh") && scaled.count("vifpbhg55.msh") && !scaled.count("vifpbhg55_6.65.msh"));
            Check(Get(Lines(scaled.at("vrv_wreck_scaled.odf")),"gameobjectclass","geometryscale")=="1.10");
        }
        // Craft deaths: ship bits added to the death explosion while particleTypes
        // has room (16 at most), the kick doubled, a second projection a no-op.
        {
            std::string death="[ExplosionClass]\nclassLabel = \"explosion\"\nparticleTypes = 14\n";
            for(int i=1;i<=14;++i) death+="particleClass"+std::to_string(i)+" = \"xvehxpl.flame"+std::to_string(i)+"\"\n";
            death+="kickRadius = 60.0\nkickOmega = 3.0\nkickVeloc = 5.0\n[Flame1]\nsimulateBase = \"sim_smoke\"\n";
            const auto out=ProjectDeathExplosion("xvehxpl.odf",death);const auto d=Lines(out);
            Check(Get(d,"explosionclass","particletypes")=="16");
            Check(Get(d,"explosionclass","particleclass15")=="\"xvehxpl.vrvbits1\"" && Get(d,"explosionclass","particleclass16")=="\"xvehxpl.vrvbits2\"" &&
                Get(d,"vrvsplash","renderbase").empty()); // no room for the splash
            const auto roomy=Lines(ProjectDeathExplosion("xcarxpl.odf","[ExplosionClass]\nparticleTypes = 12\nkickVeloc = 3.0\n"));
            Check(Get(roomy,"explosionclass","particletypes")=="15" && Get(roomy,"explosionclass","particleclass15")=="\"xcarxpl.vrvsplash\"" &&
                Get(roomy,"vrvsplash","renderbase")=="\"draw_planar\"" && Get(roomy,"vrvsplash","texturename")=="\"splash.tga\"");
            // A file projected before the splash: only the splash, the kick as it is.
            const std::string before="[ExplosionClass]\nparticleTypes = 2\nparticleClass1 = \"xcarxpl.vrvbits1\"\nparticleClass2 = \"xcarxpl.vrvbits2\"\n"
                "kickVeloc = 6.0\n[vrvbits1]\nsimulateBase = \"sim_chunk\"\n";
            const auto later=Lines(ProjectDeathExplosion("xcarxpl.odf",before));
            Check(Get(later,"explosionclass","particletypes")=="3" && Get(later,"explosionclass","particleclass3")=="\"xcarxpl.vrvsplash\"" &&
                Get(later,"explosionclass","kickveloc")=="6.0" && ProjectDeathExplosion("xcarxpl.odf",Join(later))==Join(later));
            Check(Get(d,"explosionclass","kickveloc")=="10.0" && Get(d,"explosionclass","kickomega")=="6.0" && Get(d,"explosionclass","kickradius")=="60.0");
            Check(Get(d,"vrvbits1","simulatebase")=="\"sim_chunk\"" && Get(d,"vrvbits1","renderbase")=="\"draw_geom\"" && Get(d,"vrvbits2","geomname")=="\"iochnk03.fbx\"");
            Check(Get(d,"explosionclass","particleclass14")=="\"xvehxpl.flame14\"" && Get(d,"flame1","simulatebase")=="\"sim_smoke\"");
            Check(ProjectDeathExplosion("xvehxpl.odf",out)==out);
            std::string full="[ExplosionClass]\nparticleTypes = 16\nkickVeloc = 2.0\n";
            for(int i=1;i<=16;++i) full+="particleClass"+std::to_string(i)+" = \"x.p\"\n";
            const auto f=Lines(ProjectDeathExplosion("xcarxpl.odf",full));
            Check(Get(f,"explosionclass","particletypes")=="16" && Get(f,"vrvbits1","simulatebase").empty() && Get(f,"explosionclass","kickveloc")=="4.0");
            const auto one=ProjectDeathExplosion("xcarxpl.odf","[ExplosionClass]\nparticleTypes = 15\nkickVeloc = 3.0\n");
            Check(Get(Lines(one),"explosionclass","particletypes")=="16" && !Get(Lines(one),"vrvbits1","geomname").empty() && Get(Lines(one),"vrvbits2","geomname").empty());
            const auto fx=ProjectDeathFx([](const std::string& name){ return name=="xcarxpl.odf" ? std::string("[ExplosionClass]\nparticleTypes = 12\nkickVeloc = 3.0\n") : std::string(); });
            Check(fx.size()==1 && fx.count("xcarxpl.odf") && Get(Lines(fx.at("xcarxpl.odf")),"explosionclass","kickveloc")=="6.0");
        }
        {
            const std::map<std::string,std::string> pilots={
                {"pilot.odf","[GameObjectClass]\nclassLabel=person\nmaxHealth=100\n[PersonClass]\nvelocStrafeRun=2\nvelocForwardRun=5\naccelThrustRun=20\nomegaTurnRun=2\nomegaSpinRun=3\nalphaSteerRun=15\nvelocJumpRun=5\naccelThrustFly=5\n"},
                {"child.odf","[GameObjectClass]\nclassLabel=pilot\n[PersonClass]\naccelThrustRun=120\n"},
                {"tank.odf","[GameObjectClass]\nclassLabel=wingman\n"}};
            std::map<std::string,std::string> output;
            Check(ProjectPilotMotion(pilots,output,{})==2 && output.count("tank.odf")==0);
            const auto pilot=Lines(output.at("pilot.odf")),child=Lines(output.at("child.odf"));
            Check(Get(pilot,"personclass","accelthrustrun")=="80");
            // T-804: the turn cap is the mouse gain; the race's own turning stays.
            Check(Get(pilot,"personclass","omegaturnrun")=="2" && Get(pilot,"personclass","omegaspinrun")=="3" &&
                Get(pilot,"personclass","alphasteerrun")=="15" && Get(child,"personclass","omegaturnrun").empty() &&
                Get(child,"personclass","alphasteerrun").empty());
            Check(Get(child,"personclass","accelthrustrun")=="120");
            Check(Get(pilot,"personclass","velocstraferun")=="2" && Get(pilot,"personclass","velocforwardrun")=="5" &&
                Get(pilot,"personclass","velocjumprun")=="5" && Get(pilot,"personclass","accelthrustfly")=="5" && Get(pilot,"gameobjectclass","maxhealth")=="100");
            std::map<std::string,std::string> native;
            Check(ProjectPilotMotion({},native,[&](const std::string& name){return name=="ispilo.odf"?pilots.at("pilot.odf"):std::string();})==1);
            Check(native.count("ispilo.odf")==1);
        }
        // Weapon effects nearer BZ2 (WeaponFx.h, T-661): bigger flashes, trails
        // and hits, embers off craft and buildings, brighter lights.
        {
            using namespace vrv::runtime::weaponfx;
            const std::string weapon="[WeaponClass]\nordName = \"mini_c\"\nflashName = \"gmini_c.flash\"\n[Flash]\nrenderBase = \"draw_geom\"\nstartRadius = 2.0\nfinishRadius = 0.75\nanimateTime = 0.1\n";
            const auto w=ProjectFile("gmini_c.odf",weapon,kMUZZLE_ROLE);const auto wl=Lines(w);
            Check(w.compare(0,strlen(kMARK),kMARK)==0 && Get(wl,"flash","startradius")=="2.8" && Get(wl,"flash","finishradius")=="1.05" && Get(wl,"flash","animatetime")=="0.1");
            Check(ProjectFile("gmini_c.odf",w,kMUZZLE_ROLE)==w); // once only
            const std::string ordnance="[OrdnanceClass]\nxplGround = \"xhitgnd\"\nxplVehicle = \"xhitcar\"\nxplBuilding = \"xhitcar\"\nrenderName = \"mini_c.render\"\n"
                "[Render]\nrenderBase = \"draw_trail\"\nstartRadius = 0.02\nfinishRadius = 0.05\nsegmentTime = 0.05\n";
            const auto o=Lines(ProjectFile("mini_c.odf",ordnance,kTRAIL_ROLE));
            // Minigun keeps its taper, grows to .85 m, and keeps timing/damage.
            Check(Get(o,"render","startradius")=="0.34" && Get(o,"render","finishradius")=="0.85" && Get(o,"render","segmenttime")=="0.05");
            // T-673: a fat part keeps the shot's shape; smoke and clear parts do not count.
            const auto fat=Lines(ProjectFile("fat.odf","[OrdnanceClass]\n[Core]\nrenderBase = \"draw_trail\"\nstartRadius = 0.05\n[Ball]\nrenderBase = \"draw_sprite\"\nstartRadius = 1.0\n",kTRAIL_ROLE));
            Check(Get(fat,"core","startradius")=="0.065" && Get(fat,"ball","startradius")=="1.3");
            const auto smoky=Lines(ProjectFile("smoky.odf","[OrdnanceClass]\n[Core]\nrenderBase = \"draw_tracer\"\nstartColor = \"120 127 230 250\"\nfinishColor = \"0 0 255 0\"\nstartRadius = 0.1\nfinishRadius = 0.1\n"
                "[Smoke]\nrenderBase = \"draw_trail\"\ntextureBlend = \"srcalpha invsrcalpha modulatealpha\"\nstartColor = \"45 50 80 110\"\nstartRadius = 2.0\n[Clear]\nrenderBase = \"draw_trail\"\nstartColor = \"120 127 230 7\"\nstartRadius = 1.0\n",kTRAIL_ROLE));
            Check(Get(smoky,"core","startradius")=="0.55" && Get(smoky,"core","finishradius")=="0.55");
            // Saturated: the pale minigun's colour, as BZ2's; dark smoke, clear parts, white and grey stay.
            Check(Get(smoky,"core","startcolor")=="\"70 82 255 250\"" && Get(smoky,"smoke","startcolor")=="\"45 50 80 110\"" && Get(smoky,"clear","startcolor")=="\"120 127 230 7\"");
            Check(Saturated("232 155 64 250")=="255 152 30 250" && Saturated("255 255 255 255")=="255 255 255 255" && Saturated("153 153 153 81")=="153 153 153 81" && Saturated("50 45 80 140")=="50 45 80 140" && Saturated("0 127 255")=="0 127 255");
            // A hit on a craft without embers: its spark and light bigger, BZ2's embers back.
            const std::string hit="[ExplosionClass]\nclassLabel = \"explosion\"\nparticleTypes = 3\nparticleClass1 = \"xhitcar.core\"\nparticleCount1 = 1\n"
                "particleClass2 = \"xhitgnd.smoke\"\nparticleCount2 = 1 //2\nparticleClass3 = \"xhitcar.light\"\nparticleCount3 = 1\nexplSound = \"wmgr1.wav\"\ndamageRadius = 0.0\n"
                "[Core]\nsimulateBase = \"sim_smoke\"\nlifeTime = 0.2\nrenderBase = \"draw_twirl\"\ntextureBlend = \"one one modulate\"\nstartRadius = 0.05\nfinishRadius = 0.5\nanimateTime = 0.2\n"
                "[Light]\nrenderBase = \"draw_light\"\nstartRadius = 10.0\nfinishRadius = 7.0\n";
            const auto h=Lines(ProjectFile("xhitcar.odf",hit,kHIT_ROLE));
            Check(Get(h,"core","finishradius")=="0.7" && Get(h,"core","startradius")=="0.07" && Get(h,"core","lifetime")=="0.2" &&
                Get(h,"light","startradius")=="15.0" && Get(h,"light","finishradius")=="10.5");
            Check(Get(h,"explosionclass","particletypes")=="7" && Get(h,"explosionclass","particleclass4")=="\"xhitcar.vrvspark\"" &&
                Get(h,"explosionclass","particleclass5")=="\"xhitcar.vrvsparktrail\"" && Get(h,"explosionclass","particlecount4")=="3" &&
                Get(h,"vrvspark","simulatebase")=="\"sim_ember\"" && Get(h,"vrvspark","texturename")=="\"spark.tga\"" && Get(h,"vrvsparktrail","renderbase")=="\"draw_trail\"");
            Check(Get(h,"explosionclass","explsound")=="\"wmgr1.wav\"" && Get(h,"explosionclass","damageradius")=="0.0" && Get(h,"explosionclass","particlecount2")=="1");
            // T-673: weld sparks after them, tiny, falling and bouncing, a bullet's small count.
            Check(Get(h,"explosionclass","particleclass6")=="\"xhitcar.vrvweld\"" && Get(h,"explosionclass","particleclass7")=="\"xhitcar.vrvweldstreak\"" &&
                Get(h,"explosionclass","particlecount6")=="5" && Get(h,"explosionclass","particlecount7")=="3" && Get(h,"explosionclass","particleveloc6")=="\"6.0 5.0 6.0\"" &&
                Get(h,"vrvweld","simulatebase")=="\"sim_ember\"" && Get(h,"vrvweld","startradius")=="0.09" && Get(h,"vrvweld","lifetime")=="4.0" && Get(h,"vrvweld","maxcount")=="8192" && Get(h,"vrvweldstreak","renderbase")=="\"draw_trail\"" && Get(h,"vrvweldstreak","simulatebase")=="\"sim_ember\"");
            // The same file where a shot lands on the ground: no embers added, the sparks are.
            const auto g=Lines(ProjectFile("xhitcar.odf",hit,kIMPACT_ROLE));
            Check(Get(g,"explosionclass","particletypes")=="5" && Get(g,"vrvspark","simulatebase").empty() && Get(g,"core","finishradius")=="0.7" && Get(g,"explosionclass","particleclass4")=="\"xhitcar.vrvweld\"");
            const Chips customChips{true,6.2f,2.f,.5f,5000};
            const auto custom=Lines(ProjectFile("xhitcar.odf",hit,kIMPACT_ROLE,Simulation(),MissionChips(false,customChips)));
            Check(Get(custom,"vrvweld","lifetime")=="6.2" && Get(custom,"vrvweld","maxcount")=="5000" &&
                Get(custom,"vrvweld","startradius")=="0.12" && Get(custom,"explosionclass","particlecount4")=="3");
            const Chips disabled{false,6.2f,2.f,.5f,5000};
            const auto noChips=Lines(ProjectFile("xhitcar.odf",hit,kIMPACT_ROLE,Simulation(),MissionChips(false,disabled)));
            Check(Get(noChips,"vrvweld","simulatebase").empty() && Get(noChips,"explosionclass","particletypes")=="3");
            Check(ProjectFile("xhitcar.odf",hit,kIMPACT_ROLE,Simulation(),MissionChips(true,customChips))==
                ProjectFile("xhitcar.odf",hit,kIMPACT_ROLE,Simulation(),MissionChips(true,disabled)));
            // Embers it throws already: half again (at most 4 more), none added; smoke a
            // little bigger and longer; lights to 60 m, one above stays.
            const std::string blast="[ExplosionClass]\nparticleTypes = 3\nparticleClass1 = \"xblast.spark\"\nparticleCount1 = 2\nparticleClass2 = \"xblast.smoke\"\nparticleCount2 = 12\n"
                "particleClass3 = \"xblast.flare\"\nparticleCount3 = 1\n[Spark]\nsimulateBase = \"sim_ember\"\nrenderBase = \"draw_twirl\"\nstartRadius = 0.1\n"
                "[Smoke]\nsimulateBase = \"sim_smoke\"\nlifeTime = 1.0\nrenderBase = \"draw_twirl\"\ntextureBlend = \"srcalpha invsrcalpha modulatealpha\"\nstartRadius = 2.0\nfinishRadius = 30.0\nanimateTime = 1.0\n"
                "[Flare]\nrenderBase = \"draw_light\"\nstartRadius = 50.0\nfinishRadius = 70.0\n";
            const auto b=Lines(ProjectFile("xblast.odf",blast,kHIT_ROLE));
            Check(Get(b,"explosionclass","particlecount1")=="3" && Get(b,"explosionclass","particletypes")=="5" && Get(b,"vrvspark","renderbase").empty());
            // A big blast throws more, faster.
            Check(Get(b,"explosionclass","particlecount4")=="14" && Get(b,"explosionclass","particlecount5")=="9" && Get(b,"explosionclass","particleveloc4")=="\"14.0 11.0 14.0\"");
            Check(Get(b,"smoke","startradius")=="2.1" && Get(b,"smoke","finishradius")=="31.5" && Get(b,"smoke","lifetime")=="1.25" && Get(b,"smoke","animatetime")=="1.25");
            Check(Get(b,"flare","startradius")=="60.0" && Get(b,"flare","finishradius")=="70.0");
            const std::string many="[ExplosionClass]\nparticleTypes = 1\nparticleClass1 = \"xmany.spark\"\nparticleCount1 = 20\n[Spark]\nsimulateBase = \"sim_ember\"\n";
            Check(Get(Lines(ProjectFile("xmany.odf",many,kIMPACT_ROLE)),"explosionclass","particlecount1")=="24");
            // Embers borrowed from another file (xleadcar throws xbulcar.spark) count as
            // its own: half again, none added. Unknown borrowed classes are not embers.
            const std::string lead="[ExplosionClass]\nparticleTypes = 2\nparticleClass1 = \"xbulcar.spark\"\nparticleCount1 = 2\n"
                "particleClass2 = \"xleadcar.puff\"\nparticleCount2 = 1\n[Puff]\nrenderBase = \"draw_twirl\"\nstartRadius = 0.5\n";
            const Simulation borrowed=[](const std::string& stem,const std::string& section){
                return stem=="xbulcar" && section=="spark" ? std::string("sim_ember") : std::string(); };
            const auto l=Lines(ProjectFile("xleadcar.odf",lead,kHIT_ROLE,borrowed));
            Check(Get(l,"explosionclass","particlecount1")=="3" && Get(l,"explosionclass","particletypes")=="4" && Get(l,"vrvspark","renderbase").empty());
            const auto l0=Lines(ProjectFile("xleadcar.odf",lead,kHIT_ROLE));
            Check(Get(l0,"explosionclass","particlecount1")=="2" && Get(l0,"explosionclass","particletypes")=="6");
            // A class written past the declared count would come alive: no embers added,
            // and the sparks take its number, so it stays unseen.
            const std::string stray="[ExplosionClass]\nparticleTypes = 1\nparticleClass1 = \"xstray.puff\"\nparticleClass2 = \"xstray.puff\"\n[Puff]\nrenderBase = \"draw_twirl\"\nstartRadius = 0.5\n";
            const auto st=Lines(ProjectFile("xstray.odf",stray,kHIT_ROLE));
            Check(Get(st,"explosionclass","particletypes")=="3" && Get(st,"vrvspark","renderbase").empty() && Get(st,"puff","startradius")=="0.7" && Get(st,"explosionclass","particleclass2")=="\"xstray.vrvweld\"");
            // An inherited particle list gets nothing; 15 classes the point alone; 16 nothing.
            const auto inherit=Lines(ProjectFile("xchild.odf","[ExplosionClass]\nclassLabel = \"xhitcar\"\n[Core]\nrenderBase = \"draw_twirl\"\nstartRadius = 1.0\n",kHIT_ROLE));
            Check(Get(inherit,"vrvspark","simulatebase").empty() && Get(inherit,"vrvweld","simulatebase").empty() && Get(inherit,"explosionclass","particletypes").empty() && Get(inherit,"core","startradius")=="1.4");
            std::string full="[ExplosionClass]\nparticleTypes = 15\n";
            for(int i=1;i<=15;++i) full+="particleClass"+std::to_string(i)+" = \"x.p\"\n";
            const auto full15=Lines(ProjectFile("xfull.odf",full,kHIT_ROLE));
            Check(Get(full15,"explosionclass","particletypes")=="16" && Get(full15,"explosionclass","particleclass16")=="\"xfull.vrvweld\"" && Get(full15,"vrvweldstreak","renderbase").empty() && Get(full15,"vrvspark","renderbase").empty());
            std::string full16=full+"particleClass16 = \"x.p\"\n";
            full16.replace(full16.find("particleTypes = 15"),18,"particleTypes = 16");
            Check(ProjectFile("xfull.odf",full16,kHIT_ROLE)==full16);
            // An explicitly empty impact gains sparks; inherited lists stay untouched.
            const std::string bare="[ExplosionClass]\nparticleTypes = 0\n";
            Check(Get(Lines(ProjectFile("xbare.odf",bare,kIMPACT_ROLE)),"explosionclass","particletypes")=="2");
            // The whole set: the weapon's ordnance and explosions found through it,
            // a name already projected left alone, files that change nothing left out.
            std::map<std::string,std::string> fxOriginals{{"gmini_c.odf",weapon},{"ivtank.odf","[GameObjectClass]\nclassLabel = \"wingman\"\n"},
                {"xhitgnd.odf","[ExplosionClass]\nparticleTypes = 1\nparticleClass1 = \"xhitgnd.smoke\"\n[Smoke]\nrenderBase = \"draw_twirl\"\nstartRadius = 1.0\n"}};
            std::map<std::string,std::string> projectedFx{{"xhitgnd.odf","kept"}};
            std::vector<std::string> asked;
            std::vector<std::string> impactNames;
            const int fxCount=ProjectWeaponFx(fxOriginals,projectedFx,[&](const std::string& name){ asked.push_back(name);
                return name=="mini_c.odf" ? ordnance : name=="xhitcar.odf" ? hit : std::string(); },&impactNames);
            Check(impactNames==std::vector<std::string>({"xhitcar","xhitgnd"}));
            Check(fxCount==3 && projectedFx.size()==4 && projectedFx.at("xhitgnd.odf")=="kept" && !projectedFx.count("ivtank.odf"));
            Check(Get(Lines(projectedFx.at("xhitcar.odf")),"explosionclass","particleclass4")=="\"xhitcar.vrvspark\"" &&
                Get(Lines(projectedFx.at("mini_c.odf")),"render","startradius")=="0.34" && Get(Lines(projectedFx.at("gmini_c.odf")),"flash","startradius")=="2.8");
            Check(std::count(asked.begin(),asked.end(),std::string("xhitcar.odf"))==1);
            // T-673: over a file BZ2 Effects drew: sparks on its hit, a thin shot of BZ2's grown, not
            // saturated; a file projected by anything else stays (the "kept" above).
            std::map<std::string,std::string> bz2Projected{{"xhitcar.odf",std::string(kBZ2_MARK)+" (T-663, Bz2Classic.h)\r\n"+hit},
                {"mini_c.odf",std::string(kBZ2_MARK)+" (T-663, Bz2Classic.h)\r\n[OrdnanceClass]\nxplGround = \"xhitgnd\"\nxplVehicle = \"xhitcar\"\nrenderName = \"mini_c.render\"\n[Render]\nrenderBase = \"draw_trail\"\nstartColor = \"120 127 230 255\"\nstartRadius = 0.05\n"}};
            ProjectWeaponFx(fxOriginals,bz2Projected,[&](const std::string& name){ return name=="mini_c.odf" ? ordnance : name=="xhitcar.odf" ? hit : std::string(); });
            const auto overHit=Lines(bz2Projected.at("xhitcar.odf")),overShot=Lines(bz2Projected.at("mini_c.odf"));
            // T-819: a minigun's BZ2-drawn hit takes its burst too, then the weld sparks.
            Check(Get(overHit,"explosionclass","particleclass4")=="\"xhitcar.vrvminispark\"" && Get(overHit,"explosionclass","particleclass6")=="\"xhitcar.vrvweld\"" &&
                Get(overHit,"explosionclass","particletypes")=="7" && Get(overHit,"vrvspark","renderbase").empty() && Get(overHit,"core","finishradius")=="0.5");
            Check(Get(overShot,"render","startradius")=="0.85" && Get(overShot,"render","startcolor")=="\"120 127 230 255\"" && bz2Projected.at("mini_c.odf").find(kBZ2_MARK)==0);
            const auto emptyHit=Lines(ProjectFile("emptyhit.odf","[ExplosionClass]\nclassLabel=explosion\nparticleTypes=0\ndamageRadius=0\n",kIMPACT_ROLE));
            Check(Get(emptyHit,"explosionclass","particletypes")=="2" && Get(emptyHit,"vrvweld","simulatebase")=="\"sim_ember\"");
            const std::string plasma="[OrdnanceClass]\nrenderName=\"plasma_a.flame\"\nshotSpeed=80\ndamageValue(N)=700\n[Flame]\nrenderBase=draw_twirl_trail\nstartRadius=0.5\n";
            const auto plasmaOut=ProjectFile("plasma_a.odf",plasma,kTRAIL_ROLE);const auto plasmaLines=Lines(plasmaOut);
            Check(Get(plasmaLines,"vrvplasma","rendername1")=="\"plasma_a.flame\"" && Get(plasmaLines,"vrvplasmacore","startradius")=="0.2" && Get(plasmaLines,"vrvplasmaglow","startradius")=="0.75");
            Check(Get(plasmaLines,"ordnanceclass","shotspeed")=="80");
            Check(plasmaOut.find("damageValue(N)=700")!=std::string::npos);
            Check(ProjectFile("plasma_a.odf",plasmaOut,kTRAIL_ROLE)==plasmaOut);
            std::map<std::string,std::string> inheritedFx;
            const std::map<std::string,std::string> inheritedOriginals={{"shot.odf","[OrdnanceClass]\nxplVehicle=child\n"},{"child.odf","[ExplosionClass]\nclassLabel=parent\n"},{"parent.odf",hit}};
            ProjectWeaponFx(inheritedOriginals,inheritedFx,[](const std::string&){return std::string();});
            Check(inheritedFx.count("parent.odf")==1 && Get(Lines(inheritedFx.at("parent.odf")),"vrvweld","simulatebase")=="\"sim_ember\"");
            Check(Get(Lines(inheritedFx.at("parent.odf")),"vrvminispark","simulatebase").empty());
            // T-819: a minigun's hits throw the chain gun's fast sparks and trails,
            // thicker than its; where it lands, dirt chunks; other weapons' hits not.
            {
                const std::string groundHit="[ExplosionClass]\nparticleTypes = 2\nparticleClass1 = \"xhitgnd.smoke\"\nparticleCount1 = 1\nparticleClass2 = \"xhitgnd.light\"\nparticleCount2 = 1\n"
                    "[Smoke]\nrenderBase = \"draw_twirl\"\nstartRadius = 0.2\n[Light]\nrenderBase = \"draw_light\"\nstartRadius = 10.0\n";
                const auto readMini=[&](const std::string& name){return name=="mini_c.odf"||name=="cannon_c.odf"?ordnance:name=="xhitcar.odf"?hit:std::string();};
                std::map<std::string,std::string> miniOriginals{{"gmini_c.odf",weapon},{"xhitgnd.odf",groundHit}},miniFx;
                ProjectWeaponFx(miniOriginals,miniFx,readMini);
                const auto car=Lines(miniFx.at("xhitcar.odf")),gnd=Lines(miniFx.at("xhitgnd.odf"));
                Check(Get(car,"explosionclass","particleclass4")=="\"xhitcar.vrvspark\"" && Get(car,"explosionclass","particleclass6")=="\"xhitcar.vrvminispark\"" &&
                    Get(car,"explosionclass","particleclass7")=="\"xhitcar.vrvminitrail\"" && Get(car,"explosionclass","particleclass8")=="\"xhitcar.vrvweld\"" &&
                    Get(car,"explosionclass","particletypes")=="9");
                Check(Get(car,"explosionclass","particleveloc6")=="\"25.0 25.0 25.0\"" && Get(car,"explosionclass","particlebias6")=="\"0.0 10.0 0.0\"" &&
                    Get(car,"explosionclass","particlecount6")=="3" && Get(car,"explosionclass","particleveloc7")=="\"24.0 28.0 24.0\"");
                Check(Get(car,"vrvminispark","simulatebase")=="\"sim_ember\"" && Get(car,"vrvminispark","startradius")=="0.18" &&
                    Get(car,"vrvminitrail","renderbase")=="\"draw_trail\"" && Get(car,"vrvminitrail","startradius")=="0.06" && Get(car,"vrvminichunk","simulatebase").empty());
                Check(Get(gnd,"explosionclass","particleclass3")=="\"xhitgnd.vrvminispark\"" && Get(gnd,"explosionclass","particleclass5")=="\"xhitgnd.vrvminichunk\"" &&
                    Get(gnd,"vrvminichunk","simulatebase")=="\"sim_chunk\"" && Get(gnd,"explosionclass","particleclass6")=="\"xhitgnd.vrvweld\"" &&
                    Get(gnd,"explosionclass","particletypes")=="7" && Get(gnd,"vrvspark","simulatebase").empty());
                // The thicker sparks are more than the chain gun's 8 cm and 2 cm.
                Check(atof(Get(car,"vrvminispark","startradius").c_str())>.08*2 && atof(Get(car,"vrvminitrail","startradius").c_str())>.02*2);
                std::map<std::string,std::string> cannonOriginals{{"gcannon_c.odf","[WeaponClass]\nordName = \"cannon_c\"\n"}},cannonFx;
                ProjectWeaponFx(cannonOriginals,cannonFx,readMini);
                const auto other=Lines(cannonFx.at("xhitcar.odf"));
                Check(Get(other,"vrvminispark","simulatebase").empty() && Get(other,"explosionclass","particletypes")=="7");
                std::map<std::string,std::string> miniInherited;
                ProjectWeaponFx({{"mini_x.odf","[OrdnanceClass]\nxplVehicle=child\n"},{"child.odf","[ExplosionClass]\nclassLabel=parent\n"},{"parent.odf",hit}},miniInherited,
                    [](const std::string&){return std::string();});
                Check(Get(Lines(miniInherited.at("parent.odf")),"vrvminispark","simulatebase")=="\"sim_ember\"" && !miniInherited.count("child.odf"));
                const auto miniFull=Lines(ProjectFile("xfull.odf",full,kHIT_ROLE,Simulation(),Chips(),true));
                Check(Get(miniFull,"explosionclass","particletypes")=="16" && Get(miniFull,"explosionclass","particleclass16")=="\"xfull.vrvminispark\"" &&
                    Get(miniFull,"vrvminitrail","renderbase").empty() && Get(miniFull,"vrvweld","renderbase").empty());
                Check(ProjectFile("xfull.odf",full16,kHIT_ROLE,Simulation(),Chips(),true)==full16);
                const auto once=ProjectFile("xhitcar.odf",hit,kHIT_ROLE,Simulation(),Chips(),true);
                Check(ProjectFile("xhitcar.odf",once,kHIT_ROLE,Simulation(),Chips(),true)==once);
            }
            // T-832: each blast's strength for its scorch mark: the most damage of
            // its rounds and of itself, its damage radius, a mortar where it lands.
            {
                const std::map<std::string,std::string> blastOriginals{
                    {"gmortar.odf","[WeaponClass]\nordName = \"mortar_x\"\n"},
                    {"mortar_x.odf","[OrdnanceClass]\nclassLabel = \"mortar_base\"\nxplGround = \"xmortgnd\"\nxplVehicle = \"xmortcar\"\n"},
                    {"mortar_base.odf","[OrdnanceClass]\nclassLabel = \"grenade\"\ndamageValue(N) = 400\ndamageValue(H) = 300\n"},
                    {"xmortgnd.odf","[ExplosionClass]\ndamageRadius = 50\ndamageValue(N) = 120\n"},
                    {"xmortcar.odf","[ExplosionClass]\ndamageRadius = 10\n"},
                    {"gcannon.odf","[WeaponClass]\nordName = \"cannon_x\"\n"},
                    {"cannon_x.odf","[OrdnanceClass]\nclassLabel = \"bullet\"\nxplGround = \"xcangnd\"\ndamageValue(N) = 250\ndamageValue(A) = 900000000000\n"},
                    {"xcangnd.odf","[ExplosionClass]\nclassLabel = \"xbase\"\n"},
                    {"xbase.odf","[ExplosionClass]\ndamageRadius = 4\ndamageValue(H) = 600\n"}};
                std::map<std::string,std::string> blastFx;std::map<std::string,BlastInfo> blasts{{"stale",BlastInfo{1,1,true}}};
                ProjectWeaponFx(blastOriginals,blastFx,[](const std::string&){return std::string();},nullptr,Chips(),&blasts);
                Check(!blasts.count("stale") && blasts.count("xmortgnd") && blasts.count("xmortcar") && blasts.count("xcangnd"));
                const auto& gnd=blasts.at("xmortgnd");const auto& car=blasts.at("xmortcar");const auto& can=blasts.at("xcangnd");
                // The mortar's damage comes from its parent ODF, its engine class (grenade) through the chain.
                Check(gnd.damage==400 && gnd.radius==50 && gnd.mortar);
                Check(car.damage==400 && car.radius==10 && !car.mortar);
                // An inherited explosion's damage and radius; a damage past 1e9 is not a number to trust.
                Check(can.damage==600 && can.radius==4 && !can.mortar);
                // Without the map the projection is the same.
                std::map<std::string,std::string> plainFx;
                ProjectWeaponFx(blastOriginals,plainFx,[](const std::string&){return std::string();});
                Check(plainFx==blastFx);
            }
            // T-842: a blast shared by weapon categories keeps its name for the
            // category most of its rounds belong to; every other category gets a
            // copy its rounds name, so each blast's decals know their weapon.
            {
                using vrv::hitmarker::Gun;using vrv::hitmarker::Hand;using vrv::hitmarker::Rocket;using vrv::hitmarker::UnknownWeapon;
                const std::map<std::string,std::string> sourceOriginals{
                    {"gminigun.odf","[WeaponClass]\nordName = \"bul_x\"\nwpnCategory = \"GUN\"\n"},
                    {"gchain.odf","[WeaponClass]\nclassLabel = \"gminigun\"\nordName = \"bul_y\"\n"},
                    {"gblast.odf","[WeaponClass]\nordName = \"bul_h\"\nwpnCategory = \"HAND\"\n"},
                    {"grocket.odf","[WeaponClass]\nordName = \"rock_x\"\nwpnCategory = \"ROCK\"\n"},
                    {"gweird.odf","[WeaponClass]\nordName = \"rock_x\"\nwpnCategory = \"ZZZ\"\n"},
                    {"bul_x.odf","[OrdnanceClass]\nxplGround = \"xbulgnd\"\nxplVehicle = \"xbulcar\"\n"},
                    {"bul_y.odf","[OrdnanceClass]\nxplGround = \"xbulgnd\"\n"},
                    {"bul_h.odf","[OrdnanceClass]\nclassLabel = \"bul_x\"\n"},
                    {"loose.odf","[OrdnanceClass]\nxplGround = \"xbulgnd\"\n"},
                    {"rock_x.odf","[OrdnanceClass]\nxplGround = \"xrockgnd\"\n"},
                    {"xbulgnd.odf","[ExplosionClass]\ndamageRadius = 2\n"},
                    {"xbulcar.odf","[ExplosionClass]\ndamageRadius = 1\n"},
                    {"xrockgnd.odf","[ExplosionClass]\ndamageRadius = 8\n"}};
                const auto none=[](const std::string&){return std::string();};
                std::map<std::string,std::string> sourceFx;std::vector<std::string> sourceImpacts{"xrockgnd","xbulgnd"};
                std::map<std::string,BlastInfo> sourceBlasts{{"xbulgnd",BlastInfo{5,2,false}}};
                const int written=ProjectDecalSources(sourceOriginals,sourceFx,none,sourceImpacts,sourceBlasts);
                // Guns fire two of xbulgnd's rounds (one through its parent's
                // category), hand guns one, a round no weapon fires is Other.
                Check(written==5 && sourceFx.count("vrvd_hand_xbulgnd.odf") && sourceFx.count("vrvd_other_xbulgnd.odf") &&
                    sourceFx.count("vrvd_hand_xbulcar.odf") && sourceFx.count("bul_h.odf") && sourceFx.count("loose.odf"));
                Check(sourceFx.at("vrvd_hand_xbulgnd.odf")==sourceOriginals.at("xbulgnd.odf")); // a copy is the blast itself
                Check(!sourceFx.count("bul_x.odf") && !sourceFx.count("bul_y.odf") && !sourceFx.count("rock_x.odf")); // the owner's rounds stay as they are
                const Doc hand(Lines(sourceFx.at("bul_h.odf"))),loose(Lines(sourceFx.at("loose.odf")));
                Check(Plain(hand.Get("ordnanceclass","xplground"))=="vrvd_hand_xbulgnd" && Plain(hand.Get("ordnanceclass","xplvehicle"))=="vrvd_hand_xbulcar" &&
                    Plain(hand.Get("ordnanceclass","classlabel"))=="bul_x"); // an inherited blast is named in the round's own ODF
                Check(Plain(loose.Get("ordnanceclass","xplground"))=="vrvd_other_xbulgnd"); // a round no weapon fires is Other
                Check(sourceBlasts.at("xbulgnd").source==Gun && sourceBlasts.at("xbulgnd").radius==2 && sourceBlasts.at("vrvd_hand_xbulgnd").source==Hand &&
                    sourceBlasts.at("vrvd_hand_xbulgnd").radius==2 && sourceBlasts.at("vrvd_other_xbulgnd").source==UnknownWeapon); // each copy carries its blast's strength and its own category
                // A tie goes to the lower category; a weapon of an unknown category
                // does not take a round a rocket fires.
                Check(sourceBlasts.at("xbulcar").source==Gun && sourceBlasts.at("xrockgnd").source==Rocket && sourceBlasts.at("vrvd_hand_xbulcar").source==Hand);
                const std::vector<std::string> expectedImpacts{"vrvd_hand_xbulcar","vrvd_hand_xbulgnd","vrvd_other_xbulgnd","xbulgnd","xrockgnd"};
                Check(sourceImpacts==expectedImpacts); // the copies are impacts too, sorted once
                // The same installed files give the same projection on every peer.
                std::map<std::string,std::string> again;std::vector<std::string> againImpacts{"xrockgnd","xbulgnd"};std::map<std::string,BlastInfo> againBlasts;
                ProjectDecalSources(sourceOriginals,again,none,againImpacts,againBlasts);
                Check(again==sourceFx && againImpacts==sourceImpacts); // the projection is deterministic
                // A copy whose name is taken stays with the owner.
                auto taken=sourceOriginals;taken["vrvd_hand_xbulcar.odf"]="[ExplosionClass]\n";
                std::map<std::string,std::string> takenFx;std::vector<std::string> takenImpacts;std::map<std::string,BlastInfo> takenBlasts;
                Check(ProjectDecalSources(taken,takenFx,none,takenImpacts,takenBlasts)==4 && !takenFx.count("vrvd_hand_xbulcar.odf") &&
                    Doc(Lines(takenFx.at("bul_h.odf"))).Get("ordnanceclass","xplvehicle").empty()); // a taken name is not overwritten
                // A round already projected (T-832 fragments) is renamed on top of that text.
                std::map<std::string,std::string> layered{{"loose.odf","[OrdnanceClass]\nxplGround = \"xbulgnd\"\nlifeSpan = 3\n"}};
                std::vector<std::string> layeredImpacts;std::map<std::string,BlastInfo> layeredBlasts;
                ProjectDecalSources(sourceOriginals,layered,none,layeredImpacts,layeredBlasts);
                Check(layered.at("loose.odf").find("lifeSpan = 3")!=std::string::npos && layered.at("loose.odf").find("vrvd_other_xbulgnd")!=std::string::npos); // renaming keeps the projected round's text
            }
            // T-984: a person hit names its own explosion (xplPerson), not the
            // vehicle's. It must register as a hit and carry the gun's profile
            // so a Hadean Particle Gun leaves the same hole as on a craft.
            {
                using vrv::hitmarker::Gun;
                const std::map<std::string,std::string> personOriginals{
                    {"ggcph.odf","[WeaponClass]\nordName = \"cphcg\"\nwpnCategory = \"GUN\"\n"},
                    {"ghand.odf","[WeaponClass]\nordName = \"hand_x\"\nwpnCategory = \"HAND\"\n"},
                    {"cphcg.odf","[OrdnanceClass]\nclassLabel = \"bullet\"\nxplGround = \"xhcggnd\"\nxplVehicle = \"xhcgcar\"\nxplPerson = \"xhcgper\"\n"},
                    {"hand_x.odf","[OrdnanceClass]\nclassLabel = \"bullet\"\nxplVehicle = \"xhcgcar\"\n"},
                    {"xhcggnd.odf","[ExplosionClass]\ndamageRadius = 0\n"},
                    {"xhcgcar.odf","[ExplosionClass]\ndamageRadius = 0\n"},
                    {"xhcgper.odf","[ExplosionClass]\ndamageRadius = 0\n"}};
                const auto none=[](const std::string&){return std::string();};
                std::map<std::string,std::string> personFx;std::vector<std::string> personImpacts;std::map<std::string,BlastInfo> personBlasts;
                ProjectWeaponFx(personOriginals,personFx,none,&personImpacts,Chips(),&personBlasts);
                ProjectDecalSources(personOriginals,personFx,none,personImpacts,personBlasts);
                Check(std::find(personImpacts.begin(),personImpacts.end(),"xhcgper")!=personImpacts.end());
                Check(personBlasts.count("xhcgper") && personBlasts.at("xhcgper").source==Gun);
                Check(personFx.count("vrvd_hand_xhcgcar.odf") && !personFx.count("vrvd_hand_xhcgper.odf"));
                const Doc handPerson(Lines(personFx.at("hand_x.odf")));
                Check(handPerson.Get("ordnanceclass","xplperson").empty());
                std::map<std::string,std::string> personFxAgain;std::vector<std::string> personImpactsAgain{"xhcgcar","xhcggnd"};std::map<std::string,BlastInfo> personBlastsAgain;
                ProjectWeaponFx(personOriginals,personFxAgain,none,&personImpactsAgain,Chips(),&personBlastsAgain);
                ProjectDecalSources(personOriginals,personFxAgain,none,personImpactsAgain,personBlastsAgain);
                Check(personFxAgain==personFx && personImpactsAgain==personImpacts && personBlastsAgain.size()==personBlasts.size());
                for(const auto& b : personBlasts) {
                    const auto at=personBlastsAgain.find(b.first);
                    Check(at!=personBlastsAgain.end() && at->second.damage==b.second.damage && at->second.radius==b.second.radius &&
                        at->second.mortar==b.second.mortar && at->second.source==b.second.source);
                }
                // The T-984 person-hit projection alone did not repair a live pack.
                // An impact registered after PrepareWorkshopRuntimeData must be folded
                // into the observer's names, not replace the stock list.
                std::vector<std::string> mergedImpacts{"xbulgnd","xhcgcar"};
                std::map<std::string,BlastInfo> mergedBlasts;
                std::map<std::string,std::string> mergedFx;
                ProjectWeaponFx(personOriginals,mergedFx,none,&mergedImpacts,Chips(),&mergedBlasts);
                Check(std::find(mergedImpacts.begin(),mergedImpacts.end(),"xhcgper")!=mergedImpacts.end());
                Check(!mergedBlasts.empty());
                ProjectDecalSources(personOriginals,mergedFx,none,mergedImpacts,mergedBlasts);
                Check(!mergedBlasts.empty() && mergedBlasts.count("xhcgcar"));
                // T-988: Hadean child ordnance inheriting xpl* from an external parent
                // and ChargeGun weapons (ordName = NULL, [ChargeGunClass] ordName2..N)
                // must register their explosions and weapon category for bulletholes.
                const std::map<std::string,std::string> hadeanOriginals{
                    {"gcphlaser_gt.odf","[WeaponClass]\nclassLabel = \"gcphlaser\"\nordName = \"heavylaser_gt\"\n"},
                    {"heavylaser_gt.odf","[OrdnanceClass]\nclassLabel = \"heavylaser\"\n"},
                    {"eglase_a.odf","[WeaponClass]\nclassLabel = \"chargegun\"\nordName = NULL\nwpnCategory = \"HAND\"\n[ChargeGunClass]\nordName1 = NULL\nordName2 = \"elase_a\"\n"},
                    {"elase_a.odf","[OrdnanceClass]\nclassLabel = \"beam\"\nxplGround = \"xelasegnd\"\nxplVehicle = \"xelasecar\"\nxplBuilding = \"xelasebld\"\n"},
                    {"xelasegnd.odf","[ExplosionClass]\ndamageRadius = 0\n"},
                    {"xelasecar.odf","[ExplosionClass]\ndamageRadius = 0\n"},
                    {"xelasebld.odf","[ExplosionClass]\ndamageRadius = 0\n"}};
                const auto externalHadean=[](const std::string& name) -> std::string {
                    if(name=="gcphlaser.odf") return "[WeaponClass]\nclassLabel = \"cannon\"\nwpnCategory = \"CANN\"\n";
                    if(name=="heavylaser.odf") return "[OrdnanceClass]\nclassLabel = \"bullet\"\nxplGround = \"xcplasgnda\"\nxplVehicle = \"xcplascargt\"\nxplBuilding = \"xcplasblda\"\ndamageValue(N) = 25\n";
                    if(name=="xcplasgnda.odf" || name=="xcplascargt.odf" || name=="xcplasblda.odf") return "[ExplosionClass]\ndamageRadius = 0\n";
                    return std::string();
                };
                std::map<std::string,std::string> hadFx;std::vector<std::string> hadImpacts;std::map<std::string,BlastInfo> hadBlasts;
                ProjectWeaponFx(hadeanOriginals,hadFx,externalHadean,&hadImpacts,Chips(),&hadBlasts);
                ProjectDecalSources(hadeanOriginals,hadFx,externalHadean,hadImpacts,hadBlasts);
                for(const char* hadeanHit : {"xcplasgnda","xcplascargt","xcplasblda","xelasegnd","xelasecar","xelasebld"})
                    Check(std::find(hadImpacts.begin(),hadImpacts.end(),hadeanHit)!=hadImpacts.end());
                Check(hadBlasts.count("xcplascargt") && hadBlasts.at("xcplascargt").source==vrv::hitmarker::Cannon && hadBlasts.at("xcplascargt").damage>=25.f);
                Check(hadBlasts.count("xelasecar") && hadBlasts.at("xelasecar").source==vrv::hitmarker::Hand);
            }
            // All or nothing: a file it cannot read leaves Projected as it was.
            std::map<std::string,std::string> untouched{{"xhitgnd.odf","kept"}};
            bool threw=false;
            try {
                ProjectWeaponFx(fxOriginals,untouched,[&](const std::string& name) -> std::string {
                    if(name=="xhitcar.odf") throw std::runtime_error("unreadable");
                    return name=="mini_c.odf" ? ordnance : std::string(); });
            } catch(const std::exception&) { threw=true; }
            Check(threw && untouched.size()==1 && untouched.at("xhitgnd.odf")=="kept");
        }
        if(argc==4) {
            const std::filesystem::path originals=argv[1], recipes=argv[2], out=argv[3];
            std::filesystem::create_directory(out);
            auto write=[&](const std::string& name,const std::string& text){std::ofstream file(out/name,std::ios::binary); file<<text; if(!file) throw std::runtime_error("fixture write failed");};
            std::map<std::string,std::string> current;
            for(const auto& name:DiscoverOdfs({originals})) current.emplace(name,Read(originals/name));
            CompleteAiOriginals(current,[&](const std::string& name) {
                const auto packed=originals.parent_path()/"packed"/name;
                return std::filesystem::is_regular_file(packed) ? Read(packed) : std::string();
            });
            Check(current.count("packed_tank.odf")==1);
            const auto policy=Read(recipes/"vrv_ai_policy.ini");
            const auto ai=ProjectAi(current,policy);
            const auto mortarAi=ProjectAi({
                {"ivmbike.odf","[GameObjectClass]\nclassLabel=wingman\n[CraftClass]\nattackTask=MortarBikeAttack\n"},
                {"ivmbike_vsr.odf","[GameObjectClass]\nclassLabel=ivmbike\n[CraftClass]\nUseSelectWeapon=false\n"},
                {"ivmbike_alt.odf","[GameObjectClass]\nclassLabel=ivmbike\n[CraftClass]\nattackTask=HoverAttack\n"},
                {"avbike.odf","[GameObjectClass]\nclassLabel=hover\n[CraftClass]\nsubAttackTask=\"MortarBikeSubAttack\"\n"}
            },policy);
            for(const auto* name:{"ivmbike.odf","ivmbike_vsr.odf","avbike.odf"})
                Check(Get(Lines(mortarAi.at(name)),"craftclass","useselectweapon")=="true");
            Check(Get(Lines(mortarAi.at("ivmbike_alt.odf")),"craftclass","useselectweapon")=="false");
            Check(ai.count("ivarchived_vsr.odf")==1);
            Check(Get(Lines(ai.at("packed_tank.odf")),"craftclass","gomsg")=="\"vrv_quiet.wav\"");
            Check(Get(Lines(ai.at("ivarchived_vsr.odf")),"craftclass","gomsg")=="\"vrv_quiet.wav\"");
            Check(Get(Lines(ai.at("ivarchived_vsr.odf")),"vrvradio","gomsg")=="\"packed.wav\"");
            Check(Get(Lines(ai.at("ivtank_vsr.odf")),"craftclass","attackmsg")=="\"vrv_quiet.wav\"");
            // T-648: a variant fires the DLL's weapon mask whatever its base was cached with.
            Check(Get(Lines(ai.at("ivtank_vsr.odf")),"craftclass","useselectweapon")=="false");
            for(const auto& file:ai) write(file.first,file.second);
            Reject([&]{AiSourceRoots("../outside\n",{originals},originals,originals/"absent");});
            Reject([&]{AiSourceRoots("99999999\n",{originals},originals,originals/"absent");});
            Reject([&]{ProjectAi({{"../unit.odf",""}},policy);});
            const auto tree=out.parent_path()/("discovery-"+out.filename().string());
            const auto workshop=tree/"steamapps"/"workshop"/"content"/"624970";
            const auto dependency=workshop/"123456"/"units"/"nested", stock=tree/"stock", addon=tree/"addon";
            std::filesystem::create_directories(dependency);
            std::filesystem::create_directories(stock); std::filesystem::create_directories(addon);
            {std::ofstream file(dependency/"Unit (new).ODF");file<<"[GameObjectClass]\nclassLabel=\"wingman\"\n";}
            {std::ofstream file(stock/"unit (new).odf");file<<"[GameObjectClass]\nclassLabel=\"wingman\"\n";}
            const auto roots=AiSourceRoots("123456\n",{tree/"absent",workshop},stock,addon);
            Check(roots.size()==3);
            const auto names=DiscoverOdfs(roots);
            Check(names.size()==1 && names.count("unit (new).odf"));
            std::ofstream(dependency/"Example.AIP").put('\n');
            std::ofstream(stock/"example.aip").put('\n');
            std::ofstream(addon/"Start.BZN").put('\n');
            std::filesystem::create_directories(addon/"directory.bzn");
            const auto sources=DiscoverSources(roots,ObjectSources|PlanSources|MapSources);
            Check(sources.objects==names && sources.plans==std::set<std::string>{"example.aip"} &&
                sources.maps==std::set<std::string>{"start.bzn"});
            const auto planOnly=DiscoverSources(roots,PlanSources);
            Check(planOnly.objects.empty() && planOnly.maps.empty() && planOnly.plans==sources.plans);
            write("bzgame_keys.cfg",ProjectKeys(Read(originals/"bzgame_keys.cfg"),Read(recipes/"vrv_runtime_keys.cfg")));
            write("bzgame_command.cfg",ProjectCommand(Read(originals/"bzgame_command.cfg"),Read(recipes/"vrv_runtime_command.cfg")));
            write("bzescape.cfg",ProjectEscape(Read(originals/"bzescape.cfg"),false));
            write("bznopause.cfg",ProjectEscape(Read(originals/"bznopause.cfg"),true));
        }
        // The MPI difficulty row sits in the free band above the page's
        // bottom-anchored VSR buttons; at y 330 it landed under VSR Map
        // Selector and its caption could not be read (owner screenshot).
        {
            const std::string mpi="CreateControl(\"ExtraOptions\", \"WINDOW\")\n{\n\tPosition(-20, 60);\n\tSize(380, 400);\n"
                "\tCreateControl(\"CPUScrapCheat\", \"STATIC\") { Position(0, 300); Size(320, 9); }\n"
                "\tCreateControl(\"VSRMapSelectButton\", \"BUTTON\") { Geometry(\"BOTTOM\", \"LEFT\"); Position(0, -65); Size(100, 9); }\n}\n";
            const auto page=ProjectMpiDifficultyPage(mpi,false);
            Check(page.find("VrvDamageDifficulty")!=page.npos);
            Check(page.find("Position(0,311); Size(380,14);")!=page.npos);
            Check(311+14<=400-65-9);
            Check(page.find("UseVar(\"network.session.ivar115\")")!=page.npos);
            Check(page.find("SetIntegerRange(\"network.session.ivar115\",0,2);")!=page.npos);
            for(int i=0;i<3;++i) Check(page.find("Value("+std::to_string(i)+");")!=page.npos);
            Check(ProjectMpiDifficultyPage(page,false)==page);
            Check(ProjectMpiDifficultyPage(mpi,true).find("INERT")!=page.npos);
            Check(ProjectMpiDifficultyPage(mpi,false).find("ROLLOVER")!=page.npos);
            for(const char* var:{"network.session.ivar122","network.session.ivar123"}) {
                Check(page.find(std::string("UseVar(\"")+var+"\")")!=page.npos);
                Check(page.find(std::string("SetIntegerRange(\"")+var+"\",10,20);")!=page.npos);
            }
            Check(page.find("DoubleHpOff")!=page.npos && page.find("DoubleHpOn")!=page.npos);
            Check(page.find("DoubleAmmoOff")!=page.npos && page.find("DoubleAmmoOn")!=page.npos);
            // T-791: the two ends of the 100..200% range, in the sliders' unit.
            Check(page.find("Text(\"100%%\")")!=page.npos && page.find("Text(\"200%%\")")!=page.npos);
            Check(page.find("Value(10);")!=page.npos && page.find("Value(20);")!=page.npos);
            const std::string roll="Cmd(\"network.session.ivar122 10\");\nCmd(\"network.session.ivar123 0\");\nCmd(\"shell.multi.launch\");";
            // T-821: AI Commander is network.session.ivar124 (Strategy02 MPI,
            // AI_Unit's shell, docs/CONTROLS.md). The roll's session writes,
            // in order, as the shell runs them.
            const std::string aiCommander="ivar124";
            const auto writes=[](const std::string& text) {
                std::vector<std::pair<std::string,int>> found;
                const std::regex line(R"vrv(Cmd\("network\.session\.(ivar[0-9]+) (-?[0-9]+)"\);)vrv");
                for(auto it=std::sregex_iterator(text.begin(),text.end(),line);it!=std::sregex_iterator();++it)
                    found.push_back({(*it)[1].str(),std::stoi((*it)[2].str())});
                return found;
            };
            // T-739: the session integer of each switch, as the shell names it.
            const auto ivar=[](const char* var) { return std::string(var).substr(std::string("network.session.").size()); };
            const std::string scrap=ivar(kMpiConcurrentScrapVar), weapons=ivar(kMpiEnhanceWeaponsVar);
            Check(scrap!=weapons && scrap!=aiCommander && weapons!=aiCommander);
            Check(weapons!="ivar122" && weapons!="ivar123");
            for(int hp=10;hp<=20;hp+=5) for(int ammo=10;ammo<=20;ammo+=5) for(int extractor=0;extractor<2;++extractor) for(int enhance=0;enhance<2;++enhance) {
                const auto configured=ProjectMpiStatsRoll(roll,hp,ammo,extractor!=0,enhance!=0);
                Check(configured.find("ivar122 "+std::to_string(hp)+"\");")!=configured.npos);
                Check(configured.find("ivar123 "+std::to_string(ammo)+"\");")!=configured.npos);
                // T-791/T-739: the extractor and weapon switches travel with the
                // stat pair, the only session integers the roll writes.
                const auto written=writes(configured);
                Check(written.size()==4);
                std::map<std::string,int> once;
                for(const auto& w:written) ++once[w.first];
                Check(once.size()==4 && once[scrap]==1 && once[weapons]==1);
                // T-821: never AI Commander's integer.
                for(const auto& w:written) Check(w.first!=aiCommander);
                // The roll over a live session: AI Commander keeps whatever the
                // map or lobby gave it, each switch takes its own choice.
                for(int commander=0;commander<2;++commander) {
                    std::map<std::string,int> session{{aiCommander,commander},{"ivar122",0},{"ivar123",0},{scrap,1-extractor},{weapons,1-enhance}};
                    for(const auto& w:written) session[w.first]=w.second;
                    Check(session[aiCommander]==commander);
                    Check(session[scrap]==extractor);
                    Check(session[weapons]==enhance);
                }
                Check(configured.find("ivar123 ")<configured.find(scrap+" "));
                Check(configured.find(scrap+" ")<configured.find(weapons+" "));
                Check(configured.find(weapons+" ")<configured.find("shell.multi.launch"));
                Check(ProjectMpiStatsRoll(configured,hp,ammo,extractor!=0,enhance!=0)==configured);
                Check(ProjectMpiStatsRoll(configured,10,10,false,false)==ProjectMpiStatsRoll(roll,10,10,false,false));
                // A roll projected by 0.4.2 before T-821 carries the switch as
                // ivar124; projecting it again drops that line.
                const auto stale="Cmd(\"network.session.ivar124 1\");\n"+roll;
                for(const auto& w:writes(ProjectMpiStatsRoll(stale,hp,ammo,extractor!=0,enhance!=0))) Check(w.first!=aiCommander);
                Check(ProjectMpiStatsRoll(stale,hp,ammo,extractor!=0,enhance!=0)==configured);
            }
            // An older roll without the switch lines gets them (off) from the
            // default arguments, so MPI NOW never runs a stale choice.
            {
                const auto defaulted=writes(ProjectMpiStatsRoll(roll,10,10));
                Check(defaulted.size()==4);
                for(const auto& w:defaulted) if(w.first==scrap || w.first==weapons) Check(w.second==0);
                Check(ProjectMpiStatsRoll(roll,10,10)==ProjectMpiStatsRoll(roll,10,10,false,false));
            }
            Reject([&]{ProjectMpiStatsRoll("",10,20);});
            Reject([&]{ProjectMpiDifficultyPage("CreateControl(\"Other\", \"WINDOW\")",false);});
        }
        // T-1022: GBD 2.0.185 -> 2.0.200 runtime ODF / CFG projections.
        {
            const std::map<std::string,std::string> stockOdfs{
                {"rktbomb_a.odf","[OrdnanceClass]\ndamageValue(S) = 80 // stasis typo\n"},
                {"gbolt_a.odf","[WeaponClass]\nwpnName = \"Lighting\"\n"},
                {"apwrck.odf","[GameObjectClass]\nrequireName1 = \"ibarmo\"\n[PowerUpClass]\nbuildTime = 5.0\n"},
                {"fbrecy.odf","[GameObjectClass]\nprovideNeme4 = \"fbrecy\"\n"},
                {"ivturr.odf","[CraftClass]\nbraccelFactor = 0.05\n"},
                {"fvcons.odf","[ConstructionRigClass]\nbuildItem1 = \"fbkiln\"\n"},
                {"ibrecy.odf","[RecyclerClass]\nscrapHold = 40\n"},
                {"ibgtoww1.odf","[CraftClass]\nrangeScan = 300.0\n"},
                {"gpummel_c.odf","[Flash]\nrenderCount = 6\n"},
                {"flame.odf","[OrdnanceClass]\nrenderName = \"flame.render\n[Render]\nrenderName = \"flame.render\n"},
                {"unrelated.odf","[GameObjectClass]\nclassLabel = \"wingman\"\n"}
            };
            std::map<std::string,std::string> projected;
            ProjectGbd200Fixes(stockOdfs,projected);
            Check(projected.size()==10 && !projected.count("unrelated.odf"));
            Check(projected.at("rktbomb_a.odf").find("damageValue(S) = 800")!=std::string::npos);
            Check(projected.at("gbolt_a.odf").find("\"Lightning\"")!=std::string::npos);
            Check(projected.at("apwrck.odf").find("requireText1 = \"Build Armory\"")!=std::string::npos);
            Check(projected.at("fbrecy.odf").find("provideName4")!=std::string::npos && projected.at("fbrecy.odf").find("provideNeme4")==std::string::npos);
            Check(projected.at("ivturr.odf").find("subAttackClass = \"ADS\"")!=std::string::npos);
            Check(projected.at("fvcons.odf").find("stepSound = \"conswalk.wav\"")!=std::string::npos);
            Check(projected.at("ibrecy.odf").find("deployedMsg = \"ivrecydeploy.wav\"")!=std::string::npos);
            const auto wallTower=Lines(projected.at("ibgtoww1.odf"));
            Check(Get(wallTower,"craftclass","canbailout")=="false");
            Check(Get(wallTower,"gameobjectclass","canbailout").empty());
            Check(projected.at("gpummel_c.odf").find("renderCount = 2")!=std::string::npos);
            const auto flame=Lines(projected.at("flame.odf"));
            Check(Get(flame,"ordnanceclass","rendername")=="\"flame.render\"");
            Check(Get(flame,"render","rendername")=="\"flame.render");
            // Idempotency: running twice yields no further change.
            std::map<std::string,std::string> second;
            ProjectGbd200Fixes(projected,second);
            Check(second.empty());
            const std::map<std::string,std::string> towerOverride{
                {"ibgtoww1.odf","[GameObjectClass]\nCanBailout = false\n[CraftClass]\nCanBailout = true\n"}};
            Check(ProjectGbd200Fixes(towerOverride,second)==0 && second.empty());
            const std::map<std::string,std::string> recyclerOverride{
                {"fbrecy.odf","[GameObjectClass]\nprovideName4 = \"CUSTOM_RECYCLER\"\nprovideNeme4 = \"VIRTUAL_CLASS_THUG_RECYCLER\"\n"}};
            Check(ProjectGbd200Fixes(recyclerOverride,second)==1);
            const auto customRecycler=Lines(second.at("fbrecy.odf"));
            Check(Get(customRecycler,"gameobjectclass","providename4")=="\"CUSTOM_RECYCLER\"");
            Check(Get(customRecycler,"gameobjectclass","provideneme4").empty());
            // MP No-Pause recent chat readability (NOSELECTION) & Escape Load delete button (OUTLINE).
            const std::string np="CreateControl(\"RecentChat\", \"LISTBOX\")\n{\n\tStyle(\"AUTOSCROLL\", \"VSLIDER\");\n}\n";
            const auto npOut=ProjectNoPauseGame(np);
            Check(npOut.find("NOSELECTION")!=std::string::npos && ProjectNoPauseGame(npOut)==npOut);
            const std::string el="CreateControl(\"Delete\", \"BUTTON\")\n{\n\tStyle(\"ROLLOVER\");\n}\n";
            const auto elOut=ProjectEscapeLoad(el);
            Check(elOut.find("OUTLINE")!=std::string::npos && ProjectEscapeLoad(elOut)==elOut);
            // Editor object list Fury MissileTank name fix.
            const std::string ed="CreateControl(\"ObjectList1\", \"LISTBOX\")\n{\n\tAddTextItem(\"fvarch\", \"Fury_Archer\");\n}\n";
            const auto edOut=ProjectEditorObjects(ed,"1|evtank|Hadean_Tank\n");
            Check(edOut.find("Fury_MissileTank")!=std::string::npos && edOut.find("Fury_Archer")==std::string::npos);
        }
        std::cout<<"PASS: "<<checks<<" native runtime checks\n";
        return 0;
    } catch(const std::exception& error) { std::cerr<<error.what()<<"\n"; return 1; }
}
