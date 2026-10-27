// A VRV-owned startup mission prepares local map overlays before any playable
// mission's object reader runs. Subscribed map and terrain files stay read only.
#include <ScriptUtils.h>
#include "EngineMessages.h"
#include "MapCompatibility.h"
#include "PreparationShell.h"
#include "SplashScreen.h"
#include "RuntimeData.h"
#include "ProfilePath.h"
#include "RuntimeSources.h"
#include "RuntimeSession.h"
#include "VrvLog.h"
#include "AutoStart.h"
#include "GuideLinks.h"
#include "PlayNowMenu.h"
#include <fstream>
#include <iterator>
#include <memory>

#pragma comment(lib, "user32.lib")

MisnImport misnImport;
namespace {
MisnExport api{};
bool returned=false;
bool shellReady=false;
// vrv_trip.bzn: the menu's short trip (Trip below), not the startup preparation.
bool trip=false;
// Any other map naming this DLL: Map Creator's starter maps (vrv_new_*,
// tools/New-MapTemplates.ps1) and the maps saved from them. No preparation,
// no return to the shell: the game runs with the editor available.
bool editorHost=false;
bool editorHostShown=false;
bool cheatKeyDown=false;
std::unique_ptr<vrv::runtime::RuntimeSession> session;
const char moduleAnchor=0;
std::filesystem::path ModulePath(HMODULE module) {
    std::wstring value(32768,L'\0');
    const DWORD count=GetModuleFileNameW(module,value.data(),static_cast<DWORD>(value.size()));
    if(!count || count>=value.size()) throw std::runtime_error("map preparation module path unavailable");
    value.resize(count);return value;
}
std::string Resource(const std::string& name,size_t limit=64U*1024U*1024U) {
    size_t count=0;LoadFile(name.c_str(),nullptr,count);
    if(!count || count>limit) throw std::runtime_error("missing or oversized map resource: "+name);
    std::string bytes(count,'\0');
    if(!LoadFile(name.c_str(),bytes.data(),count)) throw std::runtime_error("cannot read map resource: "+name);
    bytes.resize(count);return bytes;
}
void Write(const std::filesystem::path& path,const std::string& bytes) {
    HANDLE file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE) throw std::runtime_error("cannot create map projection");
    DWORD written=0;const bool ok=::WriteFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&written,nullptr) && written==bytes.size();
    CloseHandle(file);if(!ok) throw std::runtime_error("cannot write map projection");
}
void Mount(std::map<std::string,std::string> projected,bool fallback=false) {
    using namespace vrv::runtime;
    const auto folder=vrv::profile::Folder();
    if(folder.empty()) throw std::runtime_error("map preparation profile unavailable");
    const auto cache=std::filesystem::path(folder)/L"MapRuntime";
    std::error_code error;std::filesystem::create_directory(cache,error);
    const auto attrs=GetFileAttributesW(cache.c_str());
    if(error || attrs==INVALID_FILE_ATTRIBUTES || !(attrs&FILE_ATTRIBUTE_DIRECTORY) || (attrs&FILE_ATTRIBUTE_REPARSE_POINT))
        throw std::runtime_error("map runtime is not a plain directory");
    RuntimeSession::Collect(cache);
    projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::Main));
    // /fast, /mpi-fast (AutoStart.h): the menu built after this mission
    // starts the prepared game by itself.
    // Only the private overlay carries it: a later trip replaces that
    // overlay, and an autostart in the map mount would shadow the trip's.
    static const auto start=vrv::autostart::Parse(GetCommandLineW());
    if(fallback && !trip && start!=vrv::autostart::Mode::None && !projected.count(vrv::autostart::kFILE)) {
        projected.emplace(vrv::autostart::kFILE,vrv::autostart::File(start));
        VrvLog("Map preparation: %s requested on the command line",start==vrv::autostart::Mode::MpiNow?"/mpi-fast":"/fast");
        // The start uses the presets as the menu has them now.
        try {
            if(start==vrv::autostart::Mode::PlayNow && DoesFileExist("vrv_playnow_maps.txt") && vrv::playnow::MenuReady()) {
                const auto saved=vrv::playnow::Persist();
                projected.emplace("vrv_playnow_roll.cfg",vrv::playroll::RollFile(vrv::playnow::DrawNext(saved.play)));
            }
        } catch(const std::exception& error) {VrvLog("Map preparation: /fast draws from the last roll (%s)",error.what());}
    }
    std::vector<std::string> outputs;for(const auto& file:projected) outputs.push_back(file.first);
    auto pending=std::make_unique<RuntimeSession>(cache,outputs);
    for(const auto& file:projected) Write(pending->Path()/file.first,file.second);
    const auto config=pending->Path().filename().string()+".cfg";
    Write(cache/config,"ConfigureFileSystem() { ConfigureStream(\""+std::string(fallback?"vrv_map_overlay":"vrv_map_ready")+"\") { AddDirRecurse(\"@mydocsdir\\MapRuntime\\"+
        pending->Path().filename().string()+"\"); } SetActiveStream(\"base\"); }\n");
    IFace_Exec("vrv_map_loader.cfg");
    if(!DoesFileExist(config.c_str())) throw std::runtime_error("map mount configuration is not indexed");
    IFace_Exec(config.c_str());pending->RetainFiles();session=std::move(pending);
    shellReady=true;
}
// The menu's trip (vrv_trip.bzn, a second name of this mission): PLAY NOW,
// MPI NOW and leaving the preset pages pass through here for two seconds.
// The presets as the player left them go to the profile, PLAY NOW draws its
// game from them now, and all of it is mounted in this process's private
// overlay, in front of the profile, so the menu has it at once (a profile
// file written after the game started is not in its file list until the
// next start). vrv.play.trip: 1 save, 2 PLAY NOW, 3 MPI NOW, 5..9 the map
// pool editor (PlayNowMenu.h PoolTrip), which comes back to it, 100 and up a
// Map Creator guide button (GuideLinks.h), which comes back to Map Creator.
void Trip() {
    std::map<std::string,std::string> projected;
    int mode=0;
    try {
        if(!vrv::playnow::MenuReady()) throw std::runtime_error("the menu's preset variables are absent");
        mode=IFace_GetInteger("vrv.play.trip");
        IFace_SetInteger("vrv.play.trip",0);
        const auto saved=vrv::playnow::Persist();
        projected.emplace("vrv_play_values.cfg",saved.play);
        if(!saved.mpi.empty()) projected.emplace("vrv_mpi_values.cfg",saved.mpi);
        if(mode==2) {
            const auto text=vrv::playroll::RollFile(vrv::playnow::DrawNext(saved.play));
            vrv::playnow::ReplaceFile(vrv::playnow::MenuFolder()/L"vrv_playnow_roll.cfg",text);
            projected.emplace("vrv_playnow_roll.cfg",text);
        }
        projected.emplace(vrv::autostart::kFILE,vrv::autostart::File(mode==2?vrv::autostart::Mode::PlayNow:mode==3?vrv::autostart::Mode::MpiNow:vrv::autostart::Mode::None));
        if(const auto* guide=vrv::guides::ForTrip(mode)) {
            // Logged first: should opening the page end the game, the log names it.
            VrvLog("Menu trip: opening guide %s (%s)",guide->title,guide->id);
            const char* how=vrv::guides::Open(*guide);
            projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::MapCreator));
            VrvLog("Menu trip: guide %s (%s) %s",guide->title,guide->id,how?how:"could not be opened");
        }
        else if(mode>=5 && mode<=9) {
            projected.emplace("vrv_pool_list.cfg",vrv::playnow::PoolTrip(mode));
            projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::MapPool));
        }
        else VrvLog("Menu trip: %s",mode==2?"PLAY NOW drawn from the presets as set":mode==3?"MPI NOW":"presets saved");
    } catch(const std::exception& error) {
        VrvLog("Menu trip FAILED: %s",error.what());
    }
    try {Mount(std::move(projected),true);} catch(const std::exception& error) {VrvLog("Menu trip mount FAILED: %s",error.what());}
}
// The game's test cheats, as VRV's mission DLLs switch them with Ctrl+,
// (UnitOrders.cpp kTEST_CHEATS): each command switches its cheat.
const char* const kEDITOR_CHEATS[]={"game.cheat bzbody","game.cheat bztnt","game.cheat bzfree","game.cheat bzradar","game.cheat bzeditor"};
// The editor host's turn: the editor cheat once at the start (a fresh
// mission has every cheat off), what to press on screen, and Ctrl+, as in
// any VRV game.
void EditorHost() {
    if(!editorHostShown) {
        editorHostShown=true;
        IFace_ConsoleCmd("game.cheat bzeditor");
        AddToMessagesBox("Map Creator: Ctrl+E opens the editor. Shift+F9 shows the paths: every path a strategy map needs is here, drag each to its place.");
        AddToMessagesBox("Save under your own name (editor top bar, Save). Ctrl+, switches the test cheats if the editor does not open.");
        VrvLog("Editor host: %s, editor cheat on",GetMissionFilename()?GetMissionFilename():"?");
    }
    const bool down=(GetAsyncKeyState(VK_CONTROL)&0x8000) && (GetAsyncKeyState(VK_OEM_COMMA)&0x8000);
    if(down && !cheatKeyDown) {
        for(const auto* cheat:kEDITOR_CHEATS) IFace_ConsoleCmd(cheat);
        AddToMessagesBox("VRV: test cheats switched (bzbody, bztnt, bzfree, bzradar, bzeditor)");
        VrvLog("Editor host: Ctrl+, switched the test cheats");
    }
    cheatKeyDown=down;
}
void DLLAPI Setup() {
    using namespace vrv::runtime;
    {
        const char* mission=GetMissionFilename();
        if(mission && !_stricmp(mission,"vrv_trip.bzn")) {trip=true;Trip();return;}
        // Only the startup mission prepares; every other map naming this DLL
        // is one being made in the editor.
        if(mission && *mission && _strnicmp(mission,"vrv_prepare",11)) {editorHost=true;VrvLog("Editor host: %s",mission);return;}
    }
    try {
        // Establish a one-pass return before conversion. A bad optional map
        // must not cause a startup loop that repeatedly relaunches this mission.
        Mount({},true);
        // Before the menu first reads the profile's presets.
        vrv::playnow::MigrateStoredPresets();
        if(vrv::maps::ResetPreparationCampaignRoute(GetModuleHandleW(nullptr)))
            VrvLog("Map preparation: temporary campaign route cleared before mission initialization");
        RotateSplashScreen();
        HMODULE module=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&moduleAnchor),&module)) throw std::runtime_error("map preparation module identity unavailable");
        const auto executable=ModulePath(nullptr);
        const auto profile=std::filesystem::path(vrv::profile::Folder());
        if(profile.empty()) throw std::runtime_error("map preparation profile unavailable");
        const auto roots=AiSourceRoots(Resource("vrv_ai_roots.list",MaxFileBytes),
            {WorkshopRoot(ModulePath(module)),WorkshopRoot(executable)},executable.parent_path()/"bz2r_res",profile/"addon");
        std::set<std::string> names;
        for(const auto& root:roots) for(const auto& entry:std::filesystem::recursive_directory_iterator(root)) {
            if(!entry.is_regular_file() || Lower(entry.path().extension().u8string())!=".bzn") continue;
            const auto name=Lower(entry.path().filename().u8string());
            if(SafeName(name,".bzn")) names.insert(name);
            if(names.size()>4096) throw std::runtime_error("too many source maps");
        }
        std::map<std::string,std::string> projected;
        size_t converted=0,aliases=0,total=0;
        for(const auto& name:names) {
            // The VFS owns priority, including addons and map listing markers.
            const auto original=Resource(name);
            const auto result=vrv::maps::Convert(original);
            if(!result.changes.empty()) {
                projected.emplace(name,result.bytes);++converted;
                VrvLog("Map preparation: converted %s (%d reviewed extension records)",name.c_str(),static_cast<int>(result.changes.size()));
            }
            const auto alias=Lower(result.embedded);
            if(!alias.empty() && alias!=name && SafeName(alias,".bzn") && !DoesFileExist(alias.c_str())) {
                auto inserted=projected.emplace(alias,result.bytes);
                if(!inserted.second && inserted.first->second!=result.bytes) throw std::runtime_error("conflicting embedded map filenames: "+alias);
                if(inserted.second) {++aliases;VrvLog("Map preparation: %s also mounted as missing embedded name %s",name.c_str(),alias.c_str());}
                // A renamed map can retain the original terrain basename too.
                // Alias only missing companions, preserving the source bytes.
                const auto from=name.substr(0,name.size()-4),to=alias.substr(0,alias.size()-4);
                for(const char* suffix:{".inf",".trn",".ter",".sky",".wat",".dds","_load.dds",".des",".odf"}) {
                    const auto source=from+suffix,destination=to+suffix;
                    if(DoesFileExist(destination.c_str()) || !DoesFileExist(source.c_str())) continue;
                    const auto bytes=Resource(source);
                    const auto asset=projected.emplace(destination,bytes);
                    if(!asset.second && asset.first->second!=bytes) throw std::runtime_error("conflicting embedded map companion: "+destination);
                    if(asset.second) VrvLog("Map preparation: missing companion %s uses unchanged %s",destination.c_str(),source.c_str());
                }
            }
        }
        for(const char* layout:{"VSRstmpi","VSRffampi"}) for(bool client:{false,true}) {
            const std::string name="bzshell_multi_"+std::string(client?"client_":"")+layout+".cfg";
            if(DoesFileExist(name.c_str())) projected.emplace(name,ProjectMpiDifficultyPage(Resource(name),client));
        }
        // Returning to the shell must select this completed initializer once;
        // only the process's private overlay can outrank the startup recipe.
        projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::Main));
#if defined(VRV_TEST_HOOKS)
        char probeMap[129]={};size_t length=0;
        if(getenv_s(&length,probeMap,sizeof(probeMap),"VRV_PREPARE_LOAD_TEST")==0 &&
            SafeName(Lower(probeMap),".bzn") && DoesFileExist(probeMap)) {
            projected["bzshell_init.cfg"]="Exec(\"bzgame_init.cfg\");\nCmd(\"shell.single.launch "+std::string(probeMap)+"\");\n";
            VrvLog("TEST map preparation: first playable load %s after startup conversion",probeMap);
        }
#endif
        for(const auto& file:projected) {total+=file.second.size();if(total>128U*1024U*1024U) throw std::runtime_error("map projection exceeds 128 MiB");}
        Mount(std::move(projected));
        VrvLog("Map preparation: ready; %d source names, %d converted, %d aliases (%d bytes)",
            static_cast<int>(names.size()),static_cast<int>(converted),static_cast<int>(aliases),static_cast<int>(total));
    } catch(const std::exception& error) {
        VrvLog("Map preparation FAILED: %s",error.what());
    }
}
void DLLAPI Update() {
    if(editorHost) {EditorHost();return;}
    if(returned || !shellReady) return;returned=true;
    // mission.abort/exit open confirmation; mission.reset restarts the map.
    // This reviewed native boundary requests ABORT without a modal dialog.
    auto* image=vrv::maps::PreparationShellImage(GetModuleHandleW(nullptr));
    if(image) {
        // shell.single.launch gives the loader its normal GUI return path,
        // but leaves campaign page 1 selected. Preparation owns no campaign:
        // return to native page 0 (main), including on a new pilot profile.
        vrv::maps::ResetPreparationCampaignRoute(GetModuleHandleW(nullptr));
        reinterpret_cast<void (__fastcall*)(const char*)>(image+0x11c425)("VRV map preparation complete");
    }
    else VrvLog("Map preparation FAILED: unsupported return-to-shell boundary");
}
void DLLAPI Nop() {}
void DLLAPI Object(Handle) {}
void DLLAPI Player(DPID) {}
void DLLAPI World(int) {}
void DLLAPI Command(unsigned long) {}
bool DLLAPI Data(bool) {return true;}
bool DLLAPI AddPlayer(DPID,int,bool) {return true;}
EjectKillRetCodes DLLAPI Ejected(Handle) {return DoEjectPilot;}
EjectKillRetCodes DLLAPI Killed(Handle,Handle) {return DoEjectPilot;}
const char* DLLAPI Vehicle(int) {return "ivscout";}
}
MisnExport* __cdecl GetMisnAPI(MisnImport* imports) {
    misnImport=*imports;api={};returned=false;shellReady=false;trip=false;editorHost=false;editorHostShown=false;cheatKeyDown=false;
    api.misnImport=&misnImport;api.version=LATEST_DLL_VERSION;api.VersionModifier=LATEST_DLL_VERSION_MODIFIER;
    api.InitialSetup=Setup;api.Save=Data;api.Load=Data;api.PostLoad=Data;
    api.AddObject=Object;api.DeleteObject=Object;api.Update=Update;api.PostRun=Nop;
    api.AddPlayer=AddPlayer;api.DeletePlayer=Player;api.PlayerEjected=Ejected;api.ObjectKilled=Killed;api.ObjectSniped=Killed;
    api.GetNextRandomVehicleODF=Vehicle;api.SetWorld=World;api.ProcessCommand=Command;api.SetRandomSeed=Command;
    return &api;
}
