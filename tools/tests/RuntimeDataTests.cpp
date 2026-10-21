#include "RuntimeData.h"
#include "RuntimeAi.h"
#include "RuntimeFx.h"
#include "RuntimeSources.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
using namespace vrv::runtime;
static int checks=0;
static void Check(bool ok) { ++checks; if(!ok) throw std::runtime_error("check "+std::to_string(checks)); }
template<class F> void Reject(F action) { bool rejected=false; try { action(); } catch(const std::exception&) { rejected=true; } Check(rejected); }
static std::string Read(const std::filesystem::path& p) {
    std::ifstream file(p,std::ios::binary); if(!file) throw std::runtime_error("missing fixture: "+p.string());
    return std::string(std::istreambuf_iterator<char>(file),{});
}
int main(int argc,char** argv) {
    try {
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
        const std::string panel="CreateControl(\"CommandPanel\",\"WINDOW\")\n{\nOnEvent(\"PressCommand0\") { Cmd(\"control.command.item0.trigger\"); }\n}\n";
        Check(ProjectCommand(panel,"OWN_ROWS").find("OWN_ROWS")!=std::string::npos);
        const auto routed=ProjectCommand(panel+"OnEvent(\"PressCommand7\") {Cmd(\"control.command.item7.trigger\");}\n","OWN_ROWS");
        Check(routed.find("script.vrv.tactical.key7")!=std::string::npos&&routed.find("control.command.item0.trigger")!=std::string::npos);
        Reject([&]{ProjectCommand(panel+panel,"ROWS");});
        Reject([&]{ProjectCommand("unknown","ROWS");});
        Reject([&]{ProjectCommand(panel+"// VRV COMMAND ROOTS BEGIN","ROWS");});
        std::string escape="Exec(\"bzescape_play.cfg\");\nCreateControl(\"EscapePanel\",\"WINDOW\") {\n";
        for(const auto& event:{"Control::ActivateSelf","Control::DeactivateSelf","Play","Graphic","Sound","Load","Input","Game"}) escape+="OnEvent(\""+std::string(event)+"\") { Cmd(\"original.}\"); // { ignored\n }\n";
        escape+="}\n";
        for(bool network:{false,true}) {
            const auto out=ProjectEscape(escape,network);
            Check(out.find("Cmd(\"original.}\");")!=out.npos);
            Check(out.find("script.vrv.escape.enter")!=out.npos);
            Check(out.find("Exec(\"vrv_escape_heal.cfg\");")!=out.npos);
            Check(out.find("FadeIn(\"|VrvEscapeAces\");")!=out.npos);
            Check(out.find("FadeIn(\"|VrvEscapeNetwork\");")!=out.npos == network);
            if(network) {
                const auto start=out.find("OnEvent(\"Game\")");
                Check(out.substr(start,ClosingBrace(out,out.find('{',start))-start).find("FadeIn(\"|VrvEscapeNetwork\");")!=out.npos);
            }
            Reject([&]{ProjectEscape(out,network);});
        }
        Reject([&]{ProjectEscape(escape+"OnEvent(\"Play\") {}",false);});
        Reject([&]{ProjectEscape("unknown",false);});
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
                {"ivscout.odf","[GameObjectClass]\ngeometryName = \"ivscout00.fbx\"\nclassLabel = \"wingman\"\n"},
                {"ivscout_vsr.odf","[GameObjectClass]\nclassLabel = \"ivscout\"\ngeometryScale = 1.2\n[CraftClass]\nhealth=5\n"},
                {"ivwalk.odf","[GameObjectClass]\ngeometryName = \"ivwalk00.fbx\"\nclassLabel = \"walker\"\n"},
                {"ivtorp.odf","[GameObjectClass]\ngeometryName = \"ivtorp.fbx\"\nclassLabel = \"wingman\"\nUseVehicleCrashOnDeath = 0\n"},
                {"apammo.odf","[GameObjectClass]\ngeometryName = \"apammo00.fbx\"\nclassLabel = \"ammopack\"\n"}};
            std::map<std::string,std::string> projected={{"ivscout_vsr.odf","[GameObjectClass]\r\nclassLabel = \"ivscout\"\r\ngeometryScale = 1.2\r\naiName = \"AttachWingman\" // VRV\r\n"},
                {"ivcmdr_vsr.odf","[GameObjectClass]\r\nclassLabel = \"ivscout_vsr\"\r\n"}};
            Check(ProjectWrecks(originals,projected)==3 && projected.count("vrv_wreck_ivcmdr_vsr.odf"));
            Check(projected.count("vrv_wreck_ivscout.odf") && projected.count("vrv_wreck_ivscout_vsr.odf") &&
                !projected.count("vrv_wreck_ivwalk.odf") && !projected.count("vrv_wreck_ivtorp.odf") && !projected.count("vrv_wreck_apammo.odf"));
            const auto wreck=Lines(projected.at("vrv_wreck_ivscout_vsr.odf"));
            Check(Get(wreck,"gameobjectclass","classlabel")=="\"powerup\"" && Get(wreck,"gameobjectclass","geometryname")=="\"ivscout00.fbx\"" &&
                Get(wreck,"gameobjectclass","geometryscale")=="1.2" && Get(wreck,"gameobjectclass","lifespan")=="4.0");
            Check(Get(wreck,"powerupclass","hitmask")=="0" && Get(wreck,"powerupclass","lift_spring")=="0.0" &&
                Get(wreck,"powerupclass","explodeendoflifespan")=="true" && Get(wreck,"gameobjectclass","explosionname")=="\"xvchxpl\"");
            const auto craft=Lines(projected.at("ivscout_vsr.odf"));
            Check(Get(craft,"gameobjectclass","usevehiclecrashondeath")=="false" && Get(craft,"gameobjectclass","ainame")=="\"AttachWingman\"");
            Check(Get(Lines(projected.at("ivscout.odf")),"gameobjectclass","usevehiclecrashondeath")=="false" &&
                !projected.count("ivwalk.odf") && !projected.count("ivtorp.odf"));
            Check(ProjectWrecks(originals,projected)==0);
        }
        // Craft deaths: ship bits added to the death explosion while particleTypes
        // has room (16 at most), the kick doubled, a second projection a no-op.
        {
            std::string death="[ExplosionClass]\nclassLabel = \"explosion\"\nparticleTypes = 14\n";
            for(int i=1;i<=14;++i) death+="particleClass"+std::to_string(i)+" = \"xvehxpl.flame"+std::to_string(i)+"\"\n";
            death+="kickRadius = 60.0\nkickOmega = 3.0\nkickVeloc = 5.0\n[Flame1]\nsimulateBase = \"sim_smoke\"\n";
            const auto out=ProjectDeathExplosion("xvehxpl.odf",death);const auto d=Lines(out);
            Check(Get(d,"explosionclass","particletypes")=="16");
            Check(Get(d,"explosionclass","particleclass15")=="\"xvehxpl.vrvbits1\"" && Get(d,"explosionclass","particleclass16")=="\"xvehxpl.vrvbits2\"");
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
            Check(ai.count("ivarchived_vsr.odf")==1);
            Check(Get(Lines(ai.at("packed_tank.odf")),"craftclass","gomsg")=="\"vrv_quiet.wav\"");
            Check(Get(Lines(ai.at("ivarchived_vsr.odf")),"craftclass","gomsg")=="\"vrv_quiet.wav\"");
            Check(Get(Lines(ai.at("ivarchived_vsr.odf")),"vrvradio","gomsg")=="\"packed.wav\"");
            Check(Get(Lines(ai.at("ivtank_vsr.odf")),"craftclass","attackmsg")=="\"vrv_quiet.wav\"");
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
            write("bzgame_keys.cfg",ProjectKeys(Read(originals/"bzgame_keys.cfg"),Read(recipes/"vrv_runtime_keys.cfg")));
            write("bzgame_command.cfg",ProjectCommand(Read(originals/"bzgame_command.cfg"),Read(recipes/"vrv_runtime_command.cfg")));
            write("bzescape.cfg",ProjectEscape(Read(originals/"bzescape.cfg"),false));
            write("bznopause.cfg",ProjectEscape(Read(originals/"bznopause.cfg"),true));
        }
        std::cout<<"PASS: "<<checks<<" native runtime checks\n";
        return 0;
    } catch(const std::exception& error) { std::cerr<<error.what()<<"\n"; return 1; }
}
