// Execute the production loader against an observable engine resource boundary.
#include <algorithm>
#include <cstdint>
#include <cstdarg>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
namespace vrv { namespace motion { struct Trace { static std::uint64_t Now() { return 0; } }; } }
static bool runtimeUiPending=false, network=false;
static int fixtureWorld=0;
static int GetCurWorld() {return fixtureWorld;}
using ULONGLONG=std::uint64_t;
static ULONGLONG fixtureUiClock=0;
static ULONGLONG GetTickCount64() {return ++fixtureUiClock;}
static std::set<std::string> resources;
static std::vector<std::string> executed, deactivated;
static std::vector<std::string> bindingStages;
struct SessionBoundary {
    bool remove=false;
    void RetainFiles() {remove=false;}
    void RemoveFilesOnRelease() {remove=true;}
    ~SessionBoundary() {executed.emplace_back(remove?"remove-session":"retain-session");}
};
static std::unique_ptr<SessionBoundary> activeRuntimeSession;
static std::string activeResourceStream="vrv_runtime";
static bool DoesFileExist(const char* name) {return resources.count(name)!=0&&(std::string(name)!="cached_feed.cfg"||activeResourceStream=="feed3");}
static bool IsNetworkOn() { return network; }
static void IFace_Exec(const char* name) { executed.emplace_back(std::string("raw:")+name); }
[[maybe_unused]] static void IFace_ExecScaled(const char* name,bool menu) { executed.emplace_back(std::string(menu?"menu:":"hud:")+name); }
static void IFace_Deactivate(const char* name) { deactivated.emplace_back(name); }
static void IFace_SetInteger(const char*,int) {}
static void IFace_ConsoleCmd(const char* name) {if(std::string(name)!="iface.activate VrvEscapeRouter") throw std::runtime_error("unexpected UI command");}
static void VrvLog(const char*,...) {}
struct HitmarkerStream {std::string stream,activeCfg;std::vector<std::string> priorStreams;std::vector<std::unique_ptr<SessionBoundary>> sessions;};
static struct { void Release() {} } activeCacheLease;
static HitmarkerStream killfeedFiles;
static bool mountFailure=false;static std::vector<std::string> mountCommands;
static void ExecMount(const std::string& text){if(mountFailure)throw std::runtime_error("fixture unmount failure");if(text.find("SetActiveStream(\"feed3\")")!=std::string::npos)activeResourceStream="feed3";mountCommands.push_back(text);executed.emplace_back("unmount-cosmetic");}
static void LogInputBindings(const char* stage) {bindingStages.emplace_back(stage);}
// WorkshopBootstrap: the target bars' own stream, when the HUD layout panel moved them.
static bool barsMounted=false;
static void DropTargetBars() {if(barsMounted) executed.emplace_back("drop-bars"); barsMounted=false;}
static bool hitmarkerMounted=false;
static bool audioStoppedBeforeUnmount=false;
static void CheckAudioStopped();
static void DropHitmarker() {CheckAudioStopped();if(hitmarkerMounted) executed.emplace_back("drop-hitmarker"); hitmarkerMounted=false;}
static bool killfeedMounted=false;
static void DropKillfeed() {if(killfeedMounted) executed.emplace_back("drop-killfeed");killfeedMounted=false;}
static bool damageDirectionMounted=false;
static void DropDamageDirection() {if(damageDirectionMounted) executed.emplace_back("drop-damage-direction");damageDirectionMounted=false;}
static bool avionicsMounted=false;
static void DropAvionics() {if(avionicsMounted) executed.emplace_back("drop-avionics");avionicsMounted=false;}
// WorkshopBootstrap: the Font Tool preview's stream (T-629).
static bool fontToolMounted=false;
static void DropFontTool() {if(fontToolMounted) executed.emplace_back("drop-font-tool");fontToolMounted=false;}
// WorkshopBootstrap: the HUD colours' stream for the next mission, while the player has some (T-494).
static bool playerColours=false;
static void MountColours() {if(playerColours) executed.emplace_back("mount-colours");}
namespace vrv { namespace crosshair {
static bool previewMounted=false;
static void ReleasePreview() {if(previewMounted) executed.emplace_back("drop-crosshair-preview"); previewMounted=false;}
} }
namespace vrv { namespace hitmarker {
static int releases=0;
static bool soundPlaying=false;
static void Release() {++releases; soundPlaying=false;}
} }
static void CheckAudioStopped() {audioStoppedBeforeUnmount=!vrv::hitmarker::soundPlaying;}
// MyMaps.h (T-837): the release lists the maps this mission saved for the menu after it.
// ClassicAudioHost.h (T-854): every update keeps the 3D mixer's gain; it changes no UI.
namespace vrv { namespace classic_audio {
static int gainChecks=0;
static void KeepSpatialGain() {++gainChecks;}
} }
namespace vrv { namespace mymaps {
static const char kLIST[] = "vrv_mymaps_list.cfg";
static std::string Publish(int* rows) {if(rows)*rows=0;return "list";}
} }
static int myMapsRefreshes=0;static size_t myMapsAt=0;static bool myMapsWithSession=false;
static void RefreshSessions(const std::map<std::string,std::string>& files)
{if(files.count(vrv::mymaps::kLIST)){++myMapsRefreshes;myMapsAt=executed.size();myMapsWithSession=activeRuntimeSession!=nullptr;}}
#include "runtime_ui_impl.inc"
static int checks=0;
static void Check(bool ok,const char* message) { ++checks; if(!ok) throw std::runtime_error(message); }
static void Reset(bool net) {
    runtimeUiPending=true; network=net; executed.clear(); deactivated.clear();
    bindingStages.clear();
    resources={"vrv_runtime_command.cfg",net?"bznopause.cfg":"bzescape.cfg","vrv_runtime_keys.cfg"};
}
int main() {
    try {
        constexpr size_t fixedControls=32; // T-1081: VrvCommand8Pickup and VrvCommand7Repair
        Reset(false); runtimeUiPending=false;
        EnsureWorkshopRuntimeUi();
        Check(executed.empty()&&deactivated.empty()&&bindingStages.empty(),"legacy/no-preparation must not modify UI");
        Check(vrv::classic_audio::gainChecks==1,"every gameplay update keeps the 3D mixer's gain, prepared or not (T-854)");
        for(bool net:{false,true}) {
            Reset(net);
            EnsureWorkshopRuntimeUi();
            const std::vector<std::string> expected={"hud:vrv_runtime_command.cfg",net?"menu:bznopause.cfg":"menu:bzescape.cfg","raw:vrv_runtime_keys.cfg"};
            Check(executed==expected,"HUD controls and escape screen must use their respective engine scales");
            Check(!runtimeUiPending,"successful UI load consumes preparation once");
            Check(bindingStages==std::vector<std::string>{"after UI"},"the binding diagnostic runs only after successful UI loading");
            Check(deactivated.size()==fixedControls,"all custom controls start inactive");
            for(const char* row:{"VrvCommand4","VrvCommand5Medic","VrvCommand6Medic","VrvCommand6Scout","VrvCommand7Medic","VrvCommand0Pod","VrvCommand0PodOn","VrvCommand0Off","VrvCommand0On","VrvCommandFOff","VrvCommandFOn"})
                Check(std::find(deactivated.begin(),deactivated.end(),row)!=deactivated.end(),"every added command row starts inactive, so its first activation draws it (T-438)");
            Check(std::find(deactivated.begin(),deactivated.end(),"VrvEscapeGraphic")!=deactivated.end(),"the graphic page starts inactive");
            Check(std::find(deactivated.begin(),deactivated.end(),"VrvEscapeCrosshair")!=deactivated.end(),"the crosshair page starts inactive (T-499)");
            Check(std::find(deactivated.begin(),deactivated.end(),"VrvEscapeExtras")!=deactivated.end(),"the extras page starts inactive (T-497)");
            Check(std::all_of(deactivated.begin(),deactivated.end(),[](const std::string& s){return s.compare(0,3,"Vrv")==0;}),"native controls must retain their state");
            EnsureWorkshopRuntimeUi();
            Check(executed==expected&&deactivated.size()==fixedControls,"every later gameplay tick must be a no-op");
            Check(bindingStages.size()==1,"subsequent ticks do not repeat the binding diagnostic");
            const auto required=resources;
            for(const auto& missing:required) {
                Reset(net); resources.erase(missing);
                EnsureWorkshopRuntimeUi();
                Check(executed.empty()&&deactivated.empty()&&bindingStages.empty(),"missing resource must refuse before any UI side effect");
                Check(!runtimeUiPending,"failed generation does not retry each gameplay tick");
            }
        }
        Reset(false);
        resources.insert("vrv_satellite_button.cfg");
        EnsureWorkshopRuntimeUi();
        Check(executed.size()==4 && executed.back()=="hud:vrv_satellite_button.cfg","Satellite recipe uses HUD scale");
        Check(deactivated.size()==fixedControls+1 && deactivated.back()=="|VrvSatellite","new Satellite starts inactive until it can be placed");
        Reset(false);
        vrv::hitmarker::soundPlaying=true;const int priorReleases=vrv::hitmarker::releases;
        ReleaseWorkshopRuntimeData();
        Check(!vrv::hitmarker::soundPlaying&&vrv::hitmarker::releases==priorReleases+1,"legacy teardown releases native sound handles even without a runtime session");
        Check(executed.empty()&&!runtimeUiPending,"legacy release changed the VFS or left UI pending");
        const int priorLists=myMapsRefreshes;
        activeRuntimeSession=std::make_unique<SessionBoundary>();
        resources.insert("vrv_runtime_source.cfg");
        ReleaseWorkshopRuntimeData();
        Check(executed==std::vector<std::string>{"raw:vrv_runtime_source.cfg","remove-session"},"cleanup deleted files before unmounting the VFS");
        Check(myMapsRefreshes==priorLists+1&&myMapsAt==0&&myMapsWithSession,"My maps is listed once, while the mission's session is still mounted (T-837)");
        Check(!activeRuntimeSession,"release retained a live lease");
        ReleaseWorkshopRuntimeData();
        Check(executed.size()==2,"second release changed resources again");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();barsMounted=true;
        resources.insert("vrv_runtime_source.cfg");
        ReleaseWorkshopRuntimeData();
        Check(executed==std::vector<std::string>{"drop-bars","raw:vrv_runtime_source.cfg","remove-session"},
            "the target bars' stream goes before the mission's own (T-474)");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();playerColours=true;
        resources.insert("vrv_runtime_source.cfg");
        ReleaseWorkshopRuntimeData();
        Check(executed==std::vector<std::string>{"raw:vrv_runtime_source.cfg","mount-colours","remove-session"},
            "the colours' stream goes on after the mission's is gone, for a restart too (T-494)");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();
        ReleaseWorkshopRuntimeData();
        Check(executed==std::vector<std::string>{"retain-session"},"missing unmount config deleted mounted files");
        playerColours=false;
        Check(!runtimeUiPending&&!activeRuntimeSession,"failed unmount left UI/lease state active");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();barsMounted=true;
        vrv::crosshair::previewMounted=true;
        resources.insert("vrv_runtime_source.cfg");
        ReleaseWorkshopRuntimeData();
        Check(executed==std::vector<std::string>{"drop-crosshair-preview","drop-bars","raw:vrv_runtime_source.cfg","remove-session"},
            "crosshair preview stream goes before target bars and mission files (T-505)");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();barsMounted=true;hitmarkerMounted=true;
        vrv::hitmarker::soundPlaying=true;audioStoppedBeforeUnmount=false;
        resources.insert("vrv_runtime_source.cfg");
        ReleaseWorkshopRuntimeData();
        Check(audioStoppedBeforeUnmount,"playing sounds stop before their presentation files unmount");
        Check(executed==std::vector<std::string>{"drop-hitmarker","drop-bars","raw:vrv_runtime_source.cfg","remove-session"},
            "hitmarker stream goes before target bars and mission files");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();fontToolMounted=avionicsMounted=damageDirectionMounted=killfeedMounted=hitmarkerMounted=true;
        resources.insert("vrv_runtime_source.cfg");ReleaseWorkshopRuntimeData();
        Check(executed==std::vector<std::string>{"drop-hitmarker","drop-killfeed","drop-damage-direction","drop-avionics","drop-font-tool","raw:vrv_runtime_source.cfg","remove-session"},
            "independent cosmetic streams unmount before releasing mission resources");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();HitmarkerStream overlay;overlay.stream="fixture";overlay.sessions.push_back(std::make_unique<SessionBoundary>());
        mountFailure=true;DropPresentation(overlay);Check(overlay.stream=="fixture"&&!overlay.sessions.front()->remove&&executed.empty(),"failed cosmetic unmount retains indexed resources and its retry state");
        mountFailure=false;DropPresentation(overlay);Check(overlay.stream.empty()&&executed==std::vector<std::string>{"unmount-cosmetic","remove-session"},"successful cosmetic unmount precedes file release");activeRuntimeSession.reset();
        const auto retained=PresentationMount("feed2","owned2","feed1",true);
        Check(retained.find("AddStream(\"feed1\")")!=std::string::npos&&retained.find("DeleteStream")==std::string::npos,
            "new Killfeed layout keeps old indexed textures and cached CFG files reachable");
        const auto replaced=PresentationMount("hit2","owned2","hit1",false);
        Check(replaced.find("DeleteStream(\"hit1\")")!=std::string::npos&&replaced.find("AddStream(\"vrv_runtime\")")!=std::string::npos,
            "other cosmetic families retain their existing replace-index behavior");
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();HitmarkerStream cached;
        cached.stream="feed3";cached.priorStreams={"feed1","feed2"};cached.sessions.push_back(std::make_unique<SessionBoundary>());
        mountCommands.clear();DropPresentation(cached);
        Check(mountCommands.size()==3&&mountCommands[0].find("feed3")!=std::string::npos&&mountCommands[1].find("feed2")!=std::string::npos&&mountCommands[2].find("feed1")!=std::string::npos,
            "cached presentation indexes release newest to oldest before files");
        Check(cached.priorStreams.empty()&&executed.back()=="remove-session","all cached indexes retire before their session files");
        activeRuntimeSession.reset();
        Reset(false);activeRuntimeSession=std::make_unique<SessionBoundary>();killfeedFiles.stream="feed3";
        resources.insert("cached_feed.cfg");activeResourceStream="damage2";
        Check(UseKillfeedFiles("cached_feed.cfg")&&activeResourceStream=="feed3"&&executed.back()=="hud:cached_feed.cfg",
            "cached Killfeed layout restores its named stream after another cosmetic family was active");
        resources.erase("cached_feed.cfg");Check(!UseKillfeedFiles("cached_feed.cfg"),"missing cached CFG is refused instead of claiming a rebuild");
        mountFailure=true;Check(!UseKillfeedFiles("cached_feed.cfg"),"failed cache stream activation reports failure");mountFailure=false;
        activeRuntimeSession.reset();killfeedFiles=HitmarkerStream();
        fixtureWorld=1;const int beforePrediction=vrv::hitmarker::releases;
        ReleaseWorkshopRuntimeData();fixtureWorld=0;
        Check(vrv::hitmarker::releases==beforePrediction,"prediction-world teardown cannot release visual-world audio");
        std::cout<<"PASS: "<<checks<<" native UI lifecycle and preflight checks\n";
        return 0;
    } catch(const std::exception& e) { std::cerr<<e.what()<<"\n"; return 1; }
}
