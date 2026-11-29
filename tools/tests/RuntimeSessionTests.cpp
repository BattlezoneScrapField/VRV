// Exercise real filesystem ownership, Windows leases and process interruption.
#include "RuntimeFx.h"
#include "RuntimeSession.h"
#include "UiStyle.h"
#include <fstream>
#include <iostream>
#include <memory>
using namespace vrv::runtime;
static int checks=0;
static void Check(bool ok,const char* reason) {++checks;if(!ok) throw std::runtime_error(reason);}
static void Write(const std::filesystem::path& p,const std::string& s) {
    std::ofstream file(p,std::ios::binary);file<<s;if(!file) throw std::runtime_error("fixture write failed");
}
static std::string Read(const std::filesystem::path& p) {
    std::ifstream file(p,std::ios::binary);return {std::istreambuf_iterator<char>(file),{}};
}
template<class F> static void Reject(F f) {bool bad=false;try{f();}catch(const std::exception&){bad=true;}Check(bad,"invalid inputs accepted");}
static std::filesystem::path Orphan(const std::filesystem::path& root,int id,const std::string& extra="") {
    const auto path=root/("Session-123-456-"+std::to_string(id));
    std::filesystem::create_directory(path);
    Write(path/"vrv_session.manifest","VRV runtime session 1\nunit.odf\nescape.cfg\n");
    Write(path/"unit.odf","owned");
    Write(root/(path.filename().string()+".cfg"),"mount");
    if(!extra.empty()) Write(path/extra,"foreign");
    return path;
}
int wmain(int argc,wchar_t** argv) {
    try {
        if(argc==3 && std::wstring(argv[1])==L"--hold") {
            const std::filesystem::path root=argv[2];
            std::filesystem::path mounted;
            {
                RuntimeSession session(root,{"unit.odf","bzescape.cfg"});mounted=session.Path();
                Write(mounted/"unit.odf","mounted output");
                session.RetainFiles();
            } // Mission DLL unloaded, but the engine still has this mount.
            Write(root/"ready.txt",mounted.filename().string());
            Sleep(INFINITE);return 1;
        }
        if(argc!=2) throw std::runtime_error("expected fixture root");
        const std::filesystem::path root=argv[1];
        std::filesystem::create_directory(root);
        // Exercise the real projection -> ownership writer boundary. The
        // engine previously rejected this list and lost the entire mount.
        std::map<std::string,std::string> projection={
            {"vrv_wreck_ivscout.odf","[GameObjectClass]\nclassLabel=powerup\n"},
            {"vrv_preload_shieldglint.odf","[GameObjectClass]\nclassLabel=powerup\n"}};
        projection.emplace("vrv_runtime_preload.list",ProjectPreloadList(projection));
        std::vector<std::string> outputNames;
        for(const auto& file:projection) outputNames.push_back(file.first);
        std::filesystem::path projectedSession;
        {
            RuntimeSession session(root,outputNames);projectedSession=session.Path();
            for(const auto& file:projection) Write(projectedSession/file.first,file.second);
            Check(Read(projectedSession/"vrv_runtime_preload.list")==projection.at("vrv_runtime_preload.list"),
                "complete generated preload inventory survives real session creation");
            Check(RuntimeSession::Collect(root)==0,"live preload generation was collected");
        }
        Check(!std::filesystem::exists(projectedSession),"preload inventory prevents owned session cleanup");
        {
            std::map<std::string,std::string> batch;
            std::vector<std::string> names;
            for(int i=0;i<128;++i) {
                names.push_back("batch_"+std::to_string(i)+".odf");
                batch.emplace(names.back(),std::to_string(i));
            }
            std::filesystem::path attempted;
            Reject([&]{
                RuntimeSession session(root,names);
                attempted=session.Path();
                StageRuntimeFiles(session,batch,[](const auto& path,const auto& bytes) {
                    if(bytes=="0") throw std::runtime_error("fixture write failure");
                    Write(path,bytes);
                });
            });
            Check(!attempted.empty() && !std::filesystem::exists(attempted),"failed parallel write finishes before cleanup");
            RuntimeSession session(root,names);
            StageRuntimeFiles(session,batch,Write);
            for(const auto& file:batch) Check(Read(session.Path()/file.first)==file.second,"both lanes are complete when staging returns");
        }
        // Blackout Background projects its two TGA backgrounds (UiStyle.h). A
        // session that refuses them loses the whole menu preparation: a profile
        // with Blackout on never left the startup mission (T-800).
        {
            std::map<std::string,std::string> blackout;
            vrv::uistyle::ProjectFiles(blackout,"",[](const std::string&){return std::string();},"VRV-extras 1\nblackout 1\n");
            std::vector<std::string> blackoutNames;
            for(const auto& file:blackout) blackoutNames.push_back(file.first);
            Check(blackout.count("vrv_ui_main.tga") && blackout.count("vrv_ui_plain.tga"),"Blackout projects no backgrounds");
            RuntimeSession session(root,blackoutNames);
            Check(std::filesystem::exists(session.Path()/"vrv_session.manifest"),"Blackout backgrounds were rejected");
        }
        Reject([&]{RuntimeSession invalidSession(root,{"../vrv_ui_main.tga"});});
        Check(RuntimeSession::Collect(root/"linked-root")==0,"linked cache root was collected");
        Check(Read(root/"Session-999-2-1/unit.odf")=="outside sentinel","linked session target changed");
        const auto unknown=root/"Session-1-2-0";
        std::filesystem::create_directory(unknown);Write(unknown/"save.sav","user file");
        const auto old=root/"Session-1-2";
        std::filesystem::create_directory(old);Write(old/"unit.odf","legacy unknown");
        auto active=std::make_unique<RuntimeSession>(root,std::vector<std::string>{"unit.odf","bzescape.cfg","unit (new).odf","voice.wav","vrv_voice_voice.wav","vrv_base_6_plan.aip","vrv_base_6_plan.lua",
            "vifpbhg55.msh","vifpbhg55_6.material","vrv_target_hp_12x6.dds"});
        const auto first=active->Path();
        Write(first/"unit.odf","one");Write(first/"unit (new).odf","two");
        Write(first/"vifpbhg55.msh","dark mesh");Write(first/"vifpbhg55_6.material","dark material");Write(first/"vrv_target_hp_12x6.dds","texture");
        Write(first/"voice.wav","quiet");Write(first/"vrv_voice_voice.wav","original");
        Write(first/"vrv_base_6_plan.aip","local plan");Write(first/"vrv_base_6_plan.lua","local callback");
        Write(root/(first.filename().wstring()+L".cfg"),"mount");
        Check(RuntimeSession::Collect(root)==0,"live lease was removed");
        Check(Read(first/"unit.odf")=="one","live output changed");
        active.reset();
        Check(!std::filesystem::exists(first),"released session was retained");
        Check(!std::filesystem::exists(root/(first.filename().wstring()+L".cfg")),"mount config was retained");
        Check(Read(unknown/"save.sav")=="user file" && Read(old/"unit.odf")=="legacy unknown","unknown cache bytes changed");
        const auto stale=Orphan(root,1);
        Check(RuntimeSession::Collect(root)==1 && !std::filesystem::exists(stale),"abandoned session not removed");
        const auto foreign=Orphan(root,2,"save.sav");
        Check(RuntimeSession::Collect(root)==0,"session with foreign file removed");
        Check(Read(foreign/"unit.odf")=="owned" && Read(foreign/"save.sav")=="foreign","foreign session partially removed");
        const auto invalid=Orphan(root,3);
        Write(invalid/"vrv_session.manifest","VRV runtime session 1\n../outside.odf\n");
        Check(RuntimeSession::Collect(root)==0 && Read(invalid/"unit.odf")=="owned","invalid manifest changed output");
        const auto nested=Orphan(root,4);
        std::filesystem::create_directory(nested/"nested");
        Check(RuntimeSession::Collect(root)==0 && Read(nested/"unit.odf")=="owned","nested session partially removed");
        const auto linkedConfig=Orphan(root,5);
        std::filesystem::remove(root/(linkedConfig.filename().string()+".cfg"));
        std::filesystem::create_directory(root/(linkedConfig.filename().string()+".cfg"));
        Check(RuntimeSession::Collect(root)==0 && Read(linkedConfig/"unit.odf")=="owned","non-file mount target partially removed");
        for(const auto& names:std::vector<std::vector<std::string>>{{},{"../unit.odf"},{"unit.odf","unit.odf"},{"unit.odf","UNIT.odf"},{"save.sav"},{"../voice.wav"},{"voice.wav","VOICE.wav"},
            {"other.list"},{"vrv_session.manifest"},{"../vrv_runtime_preload.list"}})
            Reject([&]{RuntimeSession invalidSession(root,names);});
        std::filesystem::path maximum;
        {
            std::vector<std::string> names={"bzgame_keys.cfg","bzgame_command.cfg","bzescape.cfg","bznopause.cfg","vrv_runtime_probe.odf"};
            for(int i=0;i<4096;++i) names.push_back("unit_"+std::to_string(i)+".odf");
            RuntimeSession session(root,names);maximum=session.Path();
            Check(std::filesystem::exists(maximum/"vrv_session.manifest"),"full AI output plus UI was rejected");
        }
        Check(!std::filesystem::exists(maximum),"maximum interrupted generation was retained");
        std::filesystem::path retained;
        {
            RuntimeSession session(root,{"unit.odf"});retained=session.Path();
            Write(retained/"unit.odf","mounted output");session.RetainFiles();
            Check(RuntimeSession::Collect(root)==0,"live mounted session was collected");
        }
        Check(Read(retained/"unit.odf")=="mounted output","unload deleted a still-mounted generation");
        Check(RuntimeSession::Collect(root)==0 && Read(retained/"unit.odf")=="mounted output",
            "collection deleted an unloaded DLL's still-mounted files while its process lives");
        for(int i=0;i<100;++i) {
            RuntimeSession session(root,{"unit.odf"});Write(session.Path()/"unit.odf","refresh");
            Check(RuntimeSession::Collect(root)==0,"refresh removed live session");
        }
        // T-1028: adopting additional files into one accumulating session keeps
        // manifest ownership valid, deduplicates existing names and cleans all files.
        std::filesystem::path adoptedDir;
        {
            RuntimeSession session(root,{"vrv_killfeed_hud1.cfg","vrv_kf_extractor.dds"});
            adoptedDir=session.Path();
            Write(adoptedDir/"vrv_killfeed_hud1.cfg","gen1");
            Write(adoptedDir/"vrv_kf_extractor.dds","tex1");
            Check(session.OwnsFile("vrv_kf_extractor.dds") && !session.OwnsFile("vrv_killfeed_hud2.cfg"),"initial ownership set matches constructor");
            session.AdoptFiles({"vrv_kf_extractor.dds","vrv_kfm_fbrecy.dds","vrv_killfeed_hud2.cfg"});
            Check(session.OwnsFile("vrv_kfm_fbrecy.dds") && session.OwnsFile("vrv_killfeed_hud2.cfg"),"adopted files recorded in session");
            Write(adoptedDir/"vrv_kfm_fbrecy.dds","meshicon");
            Write(adoptedDir/"vrv_killfeed_hud2.cfg","gen2");
            Reject([&]{session.AdoptFiles({"../escape.cfg"});});
            Reject([&]{session.AdoptFiles({"save.sav"});});
            Reject([&]{session.AdoptFiles({"dup.dds","DUP.dds"});});
            Check(RuntimeSession::Collect(root)==0,"active adopted session was collected");
        }
        Check(!std::filesystem::exists(adoptedDir),"adopted session cleanup removed initial and adopted files cleanly");
        // A killed owner bypasses all C++ destructors. Its partial generation
        // must become collectible while an active second process stays locked.
        std::wstring command=L"\""+std::wstring(argv[0])+L"\" --hold \""+root.wstring()+L"\"";
        STARTUPINFOW startup{};startup.cb=sizeof(startup);PROCESS_INFORMATION process{};
        Check(CreateProcessW(nullptr,&command[0],nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&process)!=0,"child did not start");
        CloseHandle(process.hThread);
        bool ready=false;
        for(int i=0;i<500 && !ready;++i) {ready=std::filesystem::exists(root/"ready.txt");if(!ready && WaitForSingleObject(process.hProcess,10)!=WAIT_TIMEOUT) break;}
        const auto child=root/Read(root/"ready.txt");
        const bool held=ready && RuntimeSession::Collect(root)==0 && std::filesystem::exists(child/"unit.odf");
        TerminateProcess(process.hProcess,0);WaitForSingleObject(process.hProcess,5000);CloseHandle(process.hProcess);
        Check(held,"active other process lease not preserved");
        Check(RuntimeSession::Collect(root)==1 && !std::filesystem::exists(child),"interrupted output not collected");
        Check(Read(unknown/"save.sav")=="user file","interruption cleanup changed user file");
        std::cout<<"PASS: "<<checks<<" runtime session ownership, refresh and interruption checks\n";
        return 0;
    } catch(const std::exception& error) {std::cerr<<error.what()<<'\n';return 1;}
}
