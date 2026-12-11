#include "WorkshopBootstrap.h"
#include "FrameGuard.h"
#include "FrameAttribution.h"
#include "PresentationDiskCache.h"
#include "RuntimeProjectionCache.h"
#include "BuildProvenance.h"
#include "ClassicWrecks.h"
#include "GamePrefs.h"
#include "ClassicAudioHost.h"
#include "CrosshairHost.h"
#include "GaugeHud.h"
#include "HitmarkerHost.h"
#include "AnnouncerHost.h"
#include "KillfeedHost.h"
#include "FontToolHost.h"
#include "HudTunerHost.h"
#include "ProfilePath.h"
#include "TargetHud.h"
#include "MortarBallistics.h"
#include "EngineHud.h"
#include "VrvLog.h"
#include "RuntimeData.h"
#include "ParallelScrap.h"
#include "EngineParallelScrap.h"
#include "RuntimeAi.h"
#include "RuntimeFx.h"
#include "WeaponFx.h"
#include "EngineWeaponRefresh.h"
#include "CombatVisualsProfile.h"
#include "Bz2ClassicHost.h"
#include "ExtrasHost.h"
#include "RuntimeSources.h"
#include "RuntimeSession.h"
#include "BaseLayout.h"
#include "NativeJet.h"
#include "EngineJet.h"
#include "MapUtils.h"
#include "VrvPreferences.h"
#include "ShellPages.h"
#include "PlayNowMenu.h"
#include "InstantLaunch.h"
#include "InstantMemory.h"
#include "EditorLoad.h"
#include "MyMapsHost.h"
#include "AutoStart.h"
#include "MeshLod.h"
#include "WreckModel.h"
#include "WireIcon.h"
#include "EngineLodGate.h"
#include <ScriptUtils.h>
#include <Windows.h>
#include "EngineMessages.h"
#include <filesystem>
#include <fstream>
#include <future>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace {
bool runtimeUiPending=false;
std::unique_ptr<vrv::runtime::RuntimeSession> activeRuntimeSession;
vrv::projcache::CacheLease activeCacheLease;
const char moduleAnchor=0;
// The game window's client area (what the target camera view is placed in):
// this process's largest visible window, else the screen.
struct GameWindow { DWORD process; LONG width,height; HWND window; };
BOOL CALLBACK LargerGameWindow(HWND window,LPARAM data)
{
    auto& found=*reinterpret_cast<GameWindow*>(data);
    DWORD process=0; GetWindowThreadProcessId(window,&process);
    RECT client;
    if(process==found.process && IsWindowVisible(window) && GetClientRect(window,&client) &&
       (client.right*client.bottom>found.width*found.height)) { found.width=client.right; found.height=client.bottom; found.window=window; }
    return TRUE;
}
// EnumWindows walks every top-level window of the desktop: 1-33 ms in game,
// far too slow for the 30 ms UI tick that asks for it while the Killfeed shows
// (T-639, measured). The window found answers again while it is still this
// process's, visible and of a usable size; anything else searches again.
// (VRV's only own window, the HUD cursor arrow, is never the largest.)
void GameClientSize(int& width,int& height)
{
    static HWND known=nullptr;
    const DWORD self=GetCurrentProcessId();
    RECT client={0,0,0,0}; DWORD process=0;
    if(!(known && IsWindow(known) && GetWindowThreadProcessId(known,&process) && process==self && IsWindowVisible(known) &&
         GetClientRect(known,&client) && client.right>=320 && client.bottom>=240)) {
        GameWindow found={self,0,0,nullptr};
        EnumWindows(LargerGameWindow,reinterpret_cast<LPARAM>(&found));
        known=found.window; client.right=found.width; client.bottom=found.height;
    }
    width=(client.right>=320)?client.right:GetSystemMetrics(SM_CXSCREEN);
    height=(client.bottom>=240)?client.bottom:GetSystemMetrics(SM_CYSCREEN);
}
// The UI scale the game started with (TargetHud.h LaunchHudScale): launch.ini
// is in the game's My Documents folder, the profile's or its parent (the
// profile is VRV's own sub folder); 0 without one.
float LaunchHudScale()
{
    std::wstring profile=vrv::profile::Folder();
    // The path ends in a separator: its parent would be the folder itself.
    while(!profile.empty() && (profile.back()==L'\\' || profile.back()==L'/')) profile.pop_back();
    std::filesystem::path folder(profile);
    for(int up=0;up<2;++up,folder=folder.parent_path()) {
        std::error_code error;
        const auto file=folder/L"launch.ini";
        if(!std::filesystem::is_regular_file(file,error)) continue;
        std::ifstream in(file,std::ios::binary);
        const std::string text((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
        const float scale=vrv::hud::LaunchHudScale(text);
        if(scale>0.0f) return scale;
    }
    return 0.0f;
}
// The player's target camera view settings (gameprefs.TargetView*, the
// game's own variables); a value out of reason keeps the game's default.
// The HUD layout panel's values (HudTunerHost.h) are set only at the
// mission's first UI tick, after the mission's start, so there its file
// counts already (Stored); later the game's variables have them.
vrv::hud::TargetView CurrentTargetView(bool Stored=true)
{
    auto view=vrv::hud::DefaultTargetView();
    const struct { const char* name; float* value; float low,high; } prefs[]={
        {"gameprefs.TargetViewWidthMult",&view.widthMult,0.01f,1.0f},{"gameprefs.TargetViewHeightMult",&view.heightMult,0.01f,1.0f},
        {"gameprefs.TargetViewXMult",&view.xMult,0.0f,1.0f},{"gameprefs.TargetViewXDiff",&view.xDiff,-20000.0f,20000.0f},
        {"gameprefs.TargetViewYMult",&view.yMult,0.0f,1.0f},{"gameprefs.TargetViewYDiff",&view.yDiff,-20000.0f,20000.0f}};
    const auto mine=Stored?vrv::hudtune::Stored():vrv::hudtune::Values();
    for(const auto& pref:prefs) {
        const auto stored=mine.find(pref.name);
        const float value=stored!=mine.end()?stored->second:IFace_GetFloat(pref.name);
        if(value>=pref.low && value<=pref.high) *pref.value=value;
    }
    return view;
}
std::filesystem::path ModulePath(HMODULE module)
{
    std::wstring path(32768,L'\0');
    const auto length=GetModuleFileNameW(module,&path[0],static_cast<DWORD>(path.size()));
    if(!length || length>=path.size()) throw std::runtime_error("module path unavailable");
    path.resize(length);
    return std::filesystem::path(path);
}
thread_local const std::function<void(const std::string&, bool, const std::string&)>* gVfsBytesTracker=nullptr;
std::string ReadResource(const std::string& name)
{
    size_t length=0;
    LoadFile(name.c_str(),nullptr,length);
    if(!length || length>vrv::runtime::MaxFileBytes) throw std::runtime_error("missing or oversized resource: "+name);
    std::string text(length,'\0');
    if(!LoadFile(name.c_str(),&text[0],length)) throw std::runtime_error("cannot load resource: "+name);
    text.resize(length);
    // P1-04: Derive dependency digest directly from exact immutable LoadFile bytes
    // BEFORE stripping any SDK trailing terminator (zero duplicate VFS reads).
    if(gVfsBytesTracker) (*gVfsBytesTracker)(name,true,text);
    // Some SDK versions include the final terminator in the returned size.
    if(!text.empty() && text.back()=='\0') text.pop_back();
    return text;
}
std::string ReadBinaryResource(const std::string& name,size_t maximum)
{
    if(!DoesFileExist(name.c_str())) {
        if(gVfsBytesTracker) (*gVfsBytesTracker)(name,false,std::string());
        return {};
    }
    size_t length=0; LoadFile(name.c_str(),nullptr,length);
    if(!length || length>maximum) return {};
    std::string bytes(length,'\0');
    if(!LoadFile(name.c_str(),&bytes[0],length)||length>bytes.size()) return {};
    bytes.resize(length);
    if(gVfsBytesTracker) (*gVfsBytesTracker)(name,true,bytes);
    return bytes;
}
std::string ReadRadioResource(const std::string& name)
{
    auto bytes=ReadBinaryResource(name,vrv::runtime::MaxFileBytes);
    // LoadFile may include a terminator; RIFF carries its exact binary length.
    if(bytes.size()>=8 && bytes.substr(0,4)=="RIFF") {
        unsigned size=0; for(int i=0;i<4;++i) size|=static_cast<unsigned char>(bytes[4+i])<<(8*i);
        if(size<=bytes.size()-8) bytes.resize(size+8);
    }
    return bytes;
}
void PlainDirectory(const std::filesystem::path& path)
{
    std::error_code error;
    std::filesystem::create_directory(path,error);
    if(error) throw std::runtime_error("cannot create runtime directory");
    const auto attributes=GetFileAttributesW(path.c_str());
    if(attributes==INVALID_FILE_ATTRIBUTES || !(attributes&FILE_ATTRIBUTE_DIRECTORY) || (attributes&FILE_ATTRIBUTE_REPARSE_POINT))
        throw std::runtime_error("runtime directory is not a plain directory");
}
void WriteFile(const std::filesystem::path& path, const std::string& data)
{
    // CREATE_NEW refuses preexisting files, including links. Only newly created
    // session directories are used; dependency and previous output stay intact.
    HANDLE file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE) throw std::runtime_error("cannot create runtime file");
    DWORD written=0;
    const bool ok=::WriteFile(file,data.data(),static_cast<DWORD>(data.size()),&written,nullptr) && written==data.size();
    CloseHandle(file);
    if(!ok) throw std::runtime_error("cannot write runtime file");
}
// A file the live session declared and created, written again: opened
// without following a reparse point and checked before it is truncated.
void RewriteOwnedFile(const std::filesystem::path& path,const std::string& text)
{
    HANDLE file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
    if(file==INVALID_HANDLE_VALUE) throw std::runtime_error("cannot open owned runtime file");
    BY_HANDLE_FILE_INFORMATION info={};LARGE_INTEGER zero={};DWORD written=0;
    const bool ok=GetFileInformationByHandle(file,&info) && !(info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY)) &&
        SetFilePointerEx(file,zero,nullptr,FILE_BEGIN) && SetEndOfFile(file) &&
        ::WriteFile(file,text.data(),static_cast<DWORD>(text.size()),&written,nullptr) && written==text.size();
    CloseHandle(file);
    if(!ok) throw std::runtime_error("cannot update owned runtime file");
}
// A file of the LOD store, whole or not at all: that folder outlives the session.
bool WriteStoreFile(const std::filesystem::path& path,const std::string& data)
{
    auto temporary=path;
    temporary+=L".tmp";
    std::error_code error;
    std::filesystem::remove(temporary,error);
    try {
        WriteFile(temporary,data);
    } catch(const std::exception&) {
        return false;
    }
    if(MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING)) return true;
    std::filesystem::remove(temporary,error);
    return false;
}
// The LOD lines for this mission's ODFs, the meshes kept in <profile>\LodCache
// (made the first time, at most a few seconds). True when that folder is to be
// mounted. Only looks: anything wrong here leaves the game's own full models.
// Concurrent extractors (ParallelScrap.h, T-791): the switch the player set
// before the game, default off. Instant Action keeps it in vrv.match.*; MPI
// carries it as a session integer so every machine agrees (ivar56, written
// with the double HP/ammo pair in ProjectMpiStatsRoll; ivar124 is AI Commander).
bool ParallelScrapWanted()
{
    if(IsNetworkOn()) return GetVarItemInt(vrv::runtime::kMpiConcurrentScrapVar) != 0;
    return IFace_GetInteger("vrv.match.concurrentextractor") != 0;
}
// Every scrap-making ODF in the projection gets RunParallel = true, so each
// deployed scavenger on a pool (and each recycler) pays its own share.
int ProjectParallelScrap(const std::map<std::string,std::string>& sourceOdfs,std::map<std::string,std::string>& projected)
{
    using namespace vrv::parallelscrap;
    int files=0, sections=0;
    for(const auto& source:sourceOdfs) {
        const auto it=projected.find(source.first);
        std::string text=(it!=projected.end()) ? it->second : source.second;
        const Edit edit=Project(text);
        if(!edit.sections) continue;
        projected[source.first]=std::move(text);
        ++files; sections+=edit.sections;
    }
    VrvLog("Parallel extractors: %d scrap-making ODF(s), %d section(s) pay their scrap at the same time",files,sections);
    return files;
}
bool ApplyLocalLodGate(bool wantLods)
{
    if(auto* image=vrv::messages::VerifiedImage(GetModuleHandleW(nullptr))) {
        const unsigned char targetLimit=wantLods?vrv::lodgate::kOpen:vrv::lodgate::kStock[vrv::lodgate::kLimitAt];
        return vrv::lodgate::SetLimit(image,targetLimit,[](unsigned char* at,unsigned char value) {
            DWORD old=0;
            if(!VirtualProtect(at,1,PAGE_EXECUTE_READWRITE,&old)) return false;
            *at=value;
            FlushInstructionCache(GetCurrentProcess(),at,1);
            DWORD ignored=0;
            VirtualProtect(at,1,old,&ignored);
            return true;
        });
    }
    return false;
}
bool PrepareLods(const std::map<std::string,std::string>& sourceOdfs,std::map<std::string,std::string>& projected)
{
#ifdef VRV_TEST_HOOKS
    // Before/after captures from one test build (T-683).
    char off[8]="";size_t offSize=0;
    if(getenv_s(&offSize,off,sizeof(off),"VRV_LOD_OFF")==0 && offSize>1) {
        VrvLog("LOD models: off for a test");
        return false;
    }
#endif
    const bool wantLods=VrvPreferences::LodModels();
    const bool network=IsNetworkOn();
    // MPI parity: keep [Lod1]/[Lod2] ODF projection uniform across all network
    // peers so local graphics settings never cause asset checksum kicks; toggle
    // local LOD rendering via the engine's client-only LOD gate instead.
    if(!wantLods && !network) {
        VrvLog("LOD models: off in the player's settings");
        return false;
    }
    try {
        const auto folder=std::filesystem::path(vrv::profile::Folder())/L"LodCache";
        PlainDirectory(folder);
        const auto listPath=folder/L"lods.list";
        vrv::meshlod::Store store;
        std::string listed;
        {
            std::ifstream list(listPath,std::ios::binary);
            listed.assign(std::istreambuf_iterator<char>(list),std::istreambuf_iterator<char>());
        }
        vrv::meshlod::StoreLoad(listed,store);
        store.size=[](const std::string& name) {
            if(!DoesFileExist(name.c_str())) return size_t(0);
            size_t length=0;LoadFile(name.c_str(),nullptr,length);
            return length>vrv::runtime::MaxFileBytes ? size_t(0) : length;
        };
        store.write=[&folder](const std::string& name,const std::string& bytes) {return WriteStoreFile(folder/name,bytes);};
        store.has=[&folder](const std::string& name) {std::error_code error;return std::filesystem::exists(folder/name,error);};
        int logged=0;
        const auto stats=vrv::meshlod::ProjectLods(sourceOdfs,projected,
            [](const std::string& name) {
                if(!DoesFileExist(name.c_str())) return std::string();
                size_t length=0;LoadFile(name.c_str(),nullptr,length);
                if(!length || length>vrv::runtime::MaxFileBytes) return std::string();
                std::string bytes(length,'\0');
                if(!LoadFile(name.c_str(),&bytes[0],length)) return std::string();
                bytes.resize(length);
                return bytes;
            },store,[&logged](const std::string& line) {if(logged++<40) VrvLog("LOD models: %s",line.c_str());});
        if(store.changed && !WriteStoreFile(listPath,vrv::meshlod::StoreText(store))) VrvLog("LOD models: the list could not be kept");
        const bool open=ApplyLocalLodGate(wantLods);
        VrvLog("LOD models: %d classes, %d models (%d made now, %d refused; triangles %u -> %u, %u; %u MB written), %s",
            stats.odfs,stats.models,stats.made,stats.refused,static_cast<unsigned>(stats.triangles),static_cast<unsigned>(stats.lod1),static_cast<unsigned>(stats.lod2),
            static_cast<unsigned>(stats.bytes/(1024*1024)),!wantLods?"uniform MPI ODFs kept, stock local detail gate":(open?"drawn at every detail setting":"the engine's switch not found: drawn below High only"));
        return true;
    } catch(const std::exception& error) {
        VrvLog("LOD models: the game's own full models (%s)",error.what());
        return false;
    }
}
std::vector<std::filesystem::path> CurrentSourceRoots()
{
    using namespace vrv::runtime;
    HMODULE module=nullptr;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&moduleAnchor),&module)) throw std::runtime_error("native module identity unavailable");
    const auto executable=ModulePath(nullptr), ownModule=ModulePath(module);
    const auto profile=vrv::profile::Folder();
    if(profile.empty()) throw std::runtime_error("profile path unavailable");
    return AiSourceRoots(ReadResource("vrv_ai_roots.list"),{WorkshopRoot(ownModule),WorkshopRoot(executable)},
        executable.parent_path()/"bz2r_res",std::filesystem::path(profile)/"addon");
}
std::map<std::string,std::string> CurrentAiOriginals(const std::set<std::string>& names)
{
    using namespace vrv::runtime;
    std::map<std::string,std::string> originals;
    size_t bytes=0;
    for(const auto& name:names) {
        // Filesystem traversal supplies names only. The clean VFS chooses the
        // actual bytes so addon/dependency search priority remains the engine's.
        auto text=ReadResource(name);
        bytes+=text.size(); if(bytes>64*1024*1024) throw std::runtime_error("AI source data too large");
        originals.emplace(name,std::move(text));
    }
    CompleteAiOriginals(originals,[](const std::string& name) {
        return DoesFileExist(name.c_str()) ? ReadResource(name) : std::string();
    });
    VrvLog("Native runtime discovery: %d current ODF names including archived ancestors",static_cast<int>(originals.size()));
    return originals;
}
// VRV's files in the player's main profile, written there while
// GetOutputPath gave it (ProfilePath.h): its addon folder showed VRV's splash
// screen and Options screen in every other game, the Options without VRV's
// files beside them. Only VRV's own names go; a LocalPrefs.ini only while
// VRV's first line is in it.
void RemoveStrayProfileFiles()
{
    // Folder ends in a separator: the path's parent is the folder itself.
    const auto folder=std::filesystem::path(vrv::profile::Folder()).parent_path();
    if(folder.empty() || _wcsicmp(folder.filename().c_str(),vrv::profile::kFOLDER)!=0) return;
    // Only the game's own folder is the main profile: a VRV folder inside
    // another profile once made that profile's menu files "stray" (T-815).
    if(_wcsicmp(folder.parent_path().filename().c_str(),vrv::profile::kGAME_FOLDER)!=0) return;
    const auto addon=folder.parent_path()/L"addon";
    std::error_code error;
    if(!std::filesystem::is_directory(addon,error)) return;
    int removed=0;
    const struct { const wchar_t* folder; const wchar_t* files[56]; } owned[]={
        {L"VRV Menu",{L"bzshell_option.cfg",L"bzshell_option.cfg.tmp",L"vrv_menu_values.cfg",L"vrv_playnow_roll.cfg",
            L"vrv_play_values.cfg",L"vrv_mpi_values.cfg",L"vrv_playnow_roll.cfg.tmp",L"vrv_play_values.cfg.tmp",
            L"vrv_last_map.cfg",L"vrv_last_map.cfg.tmp",L"vrv_shell_prefs.cfg",L"vrv_shell_prefs.cfg.tmp",
            L"vrv_instant_values.cfg",L"vrv_instant_values.cfg.tmp"}},
        {L"VRV Splash",{L"intro.dds",L"intro.txt"}},
        {L"VRV Boxes",{L"bzgame_info.cfg",L"bzgame_stats.cfg",L"bzgame_info.cfg.tmp",L"bzgame_stats.cfg.tmp"}},
        {L"VRV Radar",{L"ihrad00.dds",L"ihrad00.dds.tmp"}},
        {L"VRV Crosshair",{L"ir_cann.dds",L"ir_com.dds",L"ir_horn.dds",L"ir_mag.dds",L"ir_mort.dds",L"ir_rckt.dds",L"ir_shad.dds",
            L"sr_cann.dds",L"sr_mort.dds",L"sr_rcksp.dds",L"ir_cann.dds.tmp",L"ir_com.dds.tmp",L"ir_horn.dds.tmp",L"ir_mag.dds.tmp",
            L"ir_mort.dds.tmp",L"ir_rckt.dds.tmp",L"ir_shad.dds.tmp",L"sr_cann.dds.tmp",L"sr_mort.dds.tmp",L"sr_rcksp.dds.tmp",
            L"sprite.stb",L"sprite.stb.tmp",L"vrv_crosshair_made.txt",L"vrv_crosshair_made.txt.tmp",L"cursor.dds",L"cursor.dds.tmp",
            L"vrv_cursor.dds",L"vrv_cursor.dds.tmp",
            L"vrv_cursor_8.dds",L"vrv_cursor_8.dds.tmp",L"vrv_cursor_16.dds",L"vrv_cursor_16.dds.tmp",
            L"vrv_cursor_24.dds",L"vrv_cursor_24.dds.tmp",L"vrv_cursor_32.dds",L"vrv_cursor_32.dds.tmp",
            L"vrv_cursor_40.dds",L"vrv_cursor_40.dds.tmp",L"vrv_cursor_48.dds",L"vrv_cursor_48.dds.tmp",
            L"vrv_cursor_56.dds",L"vrv_cursor_56.dds.tmp",L"vrv_cursor_64.dds",L"vrv_cursor_64.dds.tmp",
            L"vrv_cursor_72.dds",L"vrv_cursor_72.dds.tmp",L"vrv_cursor_80.dds",L"vrv_cursor_80.dds.tmp",
            L"vrv_cursor_88.dds",L"vrv_cursor_88.dds.tmp",L"vrv_cursor_96.dds",L"vrv_cursor_96.dds.tmp"}}};
    for(const auto& entry:owned) {
        const auto directory=addon/entry.folder;
        if(!std::filesystem::is_directory(directory,error)) continue;
        for(const auto* name:entry.files) if(name && std::filesystem::remove(directory/name,error)) ++removed;
        RemoveDirectoryW(directory.c_str());
    }
    const auto prefs=addon/L"LocalPrefs.ini";
    std::string first;
    {
        std::ifstream in(prefs,std::ios::binary);
        std::getline(in,first);
    }
    if(!first.compare(0,strlen(VrvPreferences::kLIMIT_MARK),VrvPreferences::kLIMIT_MARK) && std::filesystem::remove(prefs,error)) ++removed;
    if(removed) VrvLog("Profile: %d VRV file(s) removed from the main profile's addon folder",removed);
}
// A network game loads every object kind it can meet before it starts: the
// kinds its asset check list names (network.session.svar8, VSR's
// MPIVSRCheck.odf and STVSRCheck.odf) and what they build, recursively. A
// kind first loaded in play stalls every machine (game log "UHOH: MP
// late-loading"; the owner felt the jet jerk at its first puff and the game
// hitch at the first wreck of each kind, 2026-10-22). VRV's wrecks of those
// kinds, and the carriers of its own effects (RuntimeFx.h
// ProjectPreloadCarriers), are preloaded with them, as the stock mission
// preloads its recyclers. The jets' sounds are preloaded in every game: the
// first burn read them from disk.
void PreloadLocalObjects()
{
	// Load the native weapon through a craft only after the projection mount,
	// so its inherited scout class cannot cache the original before VRV edits.
	if(DoesFileExist("vrv_nativejet_carrier.odf")) PreloadODF("vrv_nativejet_carrier");
	// PreloadODF accepts game objects. The powerup loads its weapon and that
	// weapon's ordnance; loading either leaf as an object produces class errors.
	if(DoesFileExist("vrv_aplmsl.odf")) PreloadODF("vrv_aplmsl");
	// The first free pod is built during a simulation turn, not mission setup.
	// Warm its projected object class before that first minute-boundary build.
	if(DoesFileExist("vrv_free_servicepod.odf")) PreloadODF("vrv_free_servicepod");
	// GBD 2.0.200: preload Factory Dropoff and Flag Stands to prevent late-loading hiccups in MP.
	for(const char* common : {"ibdrop","fbdrop","ebdrop","cbdrop","ioflag01","foflag01"})
	{
		char odfFile[48];
		sprintf_s(odfFile, "%s.odf", common);
		if(DoesFileExist(odfFile)) PreloadODF(common);
	}
}

void PreloadAssets()
{
    PreloadLocalObjects();
    for(const char* sound:{"jet_isdf.wav","jet_scion.wav","jet_hadean.wav","jet_cerberi.wav"})
        if(DoesFileExist(sound)) PreloadAudioMessage(sound);
    if(!IsNetworkOn()) return;
    if(DoesFileExist("vrv_runtime_preload.list")) {
        const auto entries=vrv::runtime::Lines(ReadResource("vrv_runtime_preload.list"));
        if(entries.empty() || entries[0]!="VRV_PRELOAD1") throw std::runtime_error("invalid native preload manifest");
        std::set<std::string> names;
        for(size_t i=1;i<entries.size();++i) {
            const auto name=vrv::runtime::Lower(vrv::runtime::Trim(entries[i]));
            if(name.empty()) continue;
            if(!vrv::runtime::SafeOdfName(name) || name.size()>63 ||
               (name.compare(0,10,"vrv_wreck_") && name.compare(0,12,"vrv_preload_")) || !DoesFileExist(name.c_str()))
                throw std::runtime_error("invalid or missing native preload resource: "+name);
            names.insert(name.substr(0,name.size()-4));
            if(names.size()>4096) throw std::runtime_error("native preload inventory too large");
        }
        int completeWrecks=0,completeCarriers=0;
        // Validate all declared resources before caching any of them.
        for(const auto& name:names) {
            PreloadODF(name.c_str());
            if(name.compare(0,10,"vrv_wreck_")==0) ++completeWrecks;else ++completeCarriers;
        }
        VrvLog("Network preload: complete projection; %d wrecks, %d effect carriers",completeWrecks,completeCarriers);
        return;
    }
    std::vector<std::string> work;
    std::set<std::string> seen;
    const auto add=[&](std::string name) {
        for(auto& c:name) c=static_cast<char>(tolower(static_cast<unsigned char>(c)));
        if(name.size()>4 && name.compare(name.size()-4,4,".odf")==0) name.resize(name.size()-4);
        if(!name.empty() && name.size()<48 && seen.insert(name).second) work.push_back(name);
    };
    const char* list=GetVarItemStr("network.session.svar8");
    const std::string checks=(list!=nullptr)?list:"";
    if(!checks.empty() && DoesFileExist(checks.c_str()) && OpenODF(checks.c_str())) {
        for(int n=1;n<4096;++n) {
            char key[16],item[64]="";
            sprintf_s(key,"Check%d",n);
            if(!GetODFString(checks.c_str(),"Check",key,sizeof(item),item) || !item[0]) break;
            add(item);
        }
        CloseODF(checks.c_str());
    }
    // Every race's recycler of the session (svar5 with the race's letter).
    const char* recycler=GetVarItemStr("network.session.svar5");
    if((recycler!=nullptr) && recycler[0])
        for(const char race:{'i','f','e','c'}) { std::string name(recycler); name[0]=race; add(name); }
    for(size_t i=0;(i<work.size()) && (i<4096);++i) {
        const CachedODFInfo* info=GetCachedODFInfo(work[i].c_str());
        if((info==nullptr) || !info->exists) continue;
        for(const auto& item:info->buildItems) if(item[0]) add(item);
    }
    int wrecks=0,carriers=0;
    for(const auto& name:seen) {
        const std::string wreck="vrv_wreck_"+name;
        if(DoesFileExist((wreck+".odf").c_str())) { PreloadODF(wreck.c_str()); ++wrecks; }
    }
    for(const char* effect:vrv::runtime::kPreloadEffects) {
        const auto carrier=vrv::runtime::PreloadCarrierName(effect);
        if(DoesFileExist((carrier+".odf").c_str())) { PreloadODF(carrier.c_str()); ++carriers; }
    }
    VrvLog("Network preload: %d kinds from the check list '%s' and the recyclers; %d wrecks, %d effect carriers",
        static_cast<int>(seen.size()),checks.c_str(),wrecks,carriers);
}
// The page's copy from before T-848 (ShellPages.h): in addon, the stock game
// runs it after Deactivate and aborts. It goes once this start's index holds
// the page from VRV Shell; until then the shell may open it.
static void DropOldShellOptions(const std::filesystem::path& profile,const std::filesystem::path& shell)
{
    namespace pages=vrv::shellpages;
    std::error_code error;
    const auto old=profile/pages::kOLD_FOLDER/pages::kPAGE;
    const bool oldThere=std::filesystem::exists(old,error);
    if(!pages::MayDropOld(oldThere,DoesFileExist(pages::kREADY)!=0,std::filesystem::exists(shell/pages::kPAGE,error))) {
        if(oldThere) VrvLog("Main menu Options: the old copy in addon\\VRV Menu stays until the next start (this start's file list holds it)");
        return;
    }
    const bool gone=std::filesystem::remove(old,error);
    std::filesystem::remove(std::filesystem::path(old.wstring()+L".tmp"),error);
    VrvLog(gone?"Main menu Options: the old copy in addon\\VRV Menu removed; the page is in VRV Shell, which only VRV mounts"
        :"Main menu Options: the old copy in addon\\VRV Menu could not be removed");
}
// The main menu's Options with VRV's settings (RuntimeData.h
// ProjectShellOptions), in the profile's VRV Shell folder (ShellPages.h,
// T-848): VRV's config mounts it first as the game starts, so the menu has
// them from the next start on. The values file comes first, as the projected
// screen runs it.
void WriteShellOptions()
{
    using namespace vrv::runtime;
    namespace pages=vrv::shellpages;
    try {
        if(!DoesFileExist("vrv_shell_options.cfg") || !DoesFileExist("bzshell_option.cfg")) return;
        wchar_t folder[1100];
        if(!VrvPreferences::MenuFolder(folder,_countof(folder))) throw std::runtime_error("profile path unavailable");
        const std::filesystem::path menu(folder);
        if(!std::filesystem::exists(menu/L"vrv_menu_values.cfg")) {
            // A network game does not read the profile.
            if(IsNetworkOn()) return;
            int profile[VrvPreferences::COUNT];
            VrvPreferences::Load(profile);
            if(!VrvPreferences::StoreMenu(profile)) throw std::runtime_error("cannot write the menu values");
        }
        // The HUD's colours for the next mission (GamePrefs.h): the menu makes
        // VRV's stream over the game's files, its folder there first.
        std::string text=ProjectShellOptions(ReadResource("bzshell_option.cfg"));
        const auto profile=vrv::profile::Folder();
        if(profile.empty()) throw std::runtime_error("profile path unavailable");
        std::error_code made;
        const auto colours=std::filesystem::path(profile)/L"Runtime"/vrv::gameprefs::kCOLOUR_FOLDER;
        if(std::filesystem::create_directories(colours,made),std::filesystem::is_directory(colours,made))
            text=std::string(vrv::gameprefs::kCOLOUR_STREAM)+" // VRV\r\n"+text;
        const auto shell=std::filesystem::path(profile)/pages::kFOLDER;
        std::filesystem::create_directories(shell,made);
        if(!std::filesystem::is_directory(shell,made)) throw std::runtime_error("cannot make the VRV Shell folder");
        const auto path=shell/pages::kPAGE, temporary=std::filesystem::path(path.wstring()+L".tmp");
        bool same=false;
        {
            std::ifstream old(path,std::ios::binary);
            same=old && std::string((std::istreambuf_iterator<char>(old)),std::istreambuf_iterator<char>())==text;
        }
        if(!same) {
            {
                std::ofstream out(temporary,std::ios::binary|std::ios::trunc);
                out<<text;
                if(!out) throw std::runtime_error("cannot write the options screen");
            }
            if(!MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
                std::error_code ignored; std::filesystem::remove(temporary,ignored);
                throw std::runtime_error("cannot replace the options screen");
            }
            VrvLog("Main menu Options: VRV's settings written for the next game start");
        }
        // After the page: an indexed marker proves the page was indexed too.
        const auto ready=shell/pages::kREADY_FILE;
        if(!std::filesystem::exists(ready,made)) {
            std::ofstream out(ready,std::ios::binary|std::ios::trunc);
            out<<"VRV: the main menu's Options page in this folder; only VRV's Workshop config mounts it (T-848).\r\n";
        }
        DropOldShellOptions(std::filesystem::path(profile),shell);
    } catch(const std::exception& error) {
        VrvLog("Main menu Options unavailable: %s",error.what());
    }
}

// /fast and /mpi-fast (AutoStart.h): the start this process's map
// preparation armed has happened once it reaches a mission, so the menu after
// it stays a menu. Only the sessions of this process are touched.
void DisarmAutoStart()
{
    try {
        const auto folder=vrv::profile::Folder();
        if(folder.empty()) return;
        const auto cache=std::filesystem::path(folder)/L"MapRuntime";
        std::error_code error;
        if(!std::filesystem::is_directory(cache,error)) return;
        const std::wstring prefix=L"Session-"+std::to_wstring(GetCurrentProcessId())+L"-";
        for(const auto& entry:std::filesystem::directory_iterator(cache,error)) {
            if(!entry.is_directory(error) || entry.path().filename().wstring().compare(0,prefix.size(),prefix)) continue;
            const auto file=entry.path()/vrv::autostart::kFILE;
            std::ifstream in(file,std::ios::binary);
            if(!in) continue;
            const std::string text((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
            in.close();
            if(!vrv::autostart::Armed(text)) continue;
            std::ofstream out(file,std::ios::binary|std::ios::trunc);
            out<<vrv::autostart::File(vrv::autostart::Mode::None);
            if(out) VrvLog("Autostart: done; the menu stays a menu from now on");
            else VrvLog("Autostart: cannot disarm %s",file.u8string().c_str());
        }
    } catch(const std::exception& error) {
        VrvLog("Autostart: %s",error.what());
    }
}
// Rewrites the menu's files in this process's mounted sessions (PlayNowMenu.h).
void RefreshSessions(const std::map<std::string,std::string>& files)
{
    try {
        vrv::playnow::RefreshSessions(files);
    } catch(const std::exception& error) {
        VrvLog("Menu files in the trip's overlay not refreshed: %s",error.what());
    }
}
// PLAY NOW (PlayNowMenu.h): the presets go to the profile and the next game
// is drawn, for the menu's roll file, which the main screen's PLAY NOW starts
// at once. The presets change only on Play Presets, which every way out of
// passes through the menu trip (MapPreparation.cpp), and that draws again.
// T-836: an Instant Action launch (the screen's Launch sets vrv.ia.pending)
// writes its settings into the profile's menu folder, for the screen to put
// back next time and for the new-player defaults. A PLAY NOW roll and a
// network game are not the player's Instant Action screen. Runs after
// MenuReady, whose guard file makes the variable.
std::string RememberInstantAction()
{
    using namespace vrv::instantmemory;
    if(IFace_GetInteger(kPENDING)!=1) return {};
    IFace_SetInteger(kPENDING,0);
    if(IFace_GetInteger("vrv.play.pending")==1 || IsNetworkOn()) return {};
    try {
        // T-857: the screen's own variables read "" and 0 by now; the engine
        // keeps the launched map, difficulty and forces (InstantLaunch.h).
        Launched launched;
        launched.map=vrv::instantlaunch::LaunchedName();
        const char* from="launch";
        if(!SafeMap(launched.map)) {const char* mission=GetMissionFilename();launched.map=mission?mission:"";from="map file";}
        launched.difficulty=GetInstantDifficulty();
        launched.computerForce=GetInstantCompForce();
        launched.playerForce=GetInstantMyForce();
        const auto values=Capture([](const char* name){return IFace_GetInteger(name);},
            [](const char* name){char value[256]="";IFace_GetString(name,value,sizeof(value));return std::string(value);},launched);
        const auto text=Text(values);
        vrv::playnow::ReplaceFile(vrv::playnow::MenuFolder()/kFILE,text);
        VrvLog("Instant Action: these settings are remembered for the screen (%s): map %s (%s), difficulty %d, forces %d/%d",
            kFILE,values.map.empty()?"none":values.map.c_str(),from,launched.difficulty,launched.playerForce,launched.computerForce);
        return text;
    } catch(const std::exception& error) {VrvLog("Instant Action settings not remembered: %s",error.what());return {};}
}
void WritePlayNow()
{
    DisarmAutoStart();
    // A guide button's trip returns to Map Creator; after a game the menu
    // opens on its main screen again.
    RefreshSessions({{vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::Main)}});
    try {
        if(!DoesFileExist("vrv_playnow_maps.txt")) return;
        if(!vrv::playnow::MenuReady()) {VrvLog("PLAY NOW: the menu's preset variables are absent (another main menu?)");return;}
        const std::string instant=RememberInstantAction();
        vrv::playnow::NoteStartedGame();
        const auto saved=vrv::playnow::Persist();
        const auto roll=vrv::playroll::RollFile(vrv::playnow::DrawNext(saved.play));
        vrv::playnow::ReplaceFile(vrv::playnow::MenuFolder()/L"vrv_playnow_roll.cfg",roll);
        // This game's map, which Play Presets shows for Same as last.
        const auto lastMap=vrv::playnow::LastMapText();
        vrv::playnow::ReplaceFile(vrv::playnow::MenuFolder()/L"vrv_last_map.cfg",lastMap);
        // A menu trip of this process mounted copies in front of the profile:
        // keep them current, or the menu would show the presets of the trip.
        std::map<std::string,std::string> current={{"vrv_play_values.cfg",saved.play},{"vrv_playnow_roll.cfg",roll},{"vrv_last_map.cfg",lastMap}};
        if(!saved.mpi.empty()) current.emplace("vrv_mpi_values.cfg",saved.mpi);
        if(!instant.empty()) current.emplace(vrv::instantmemory::kFILE,instant);
        RefreshSessions(current);
    } catch(const std::exception& error) {
        VrvLog("PLAY NOW roll unavailable: %s",error.what());
    }
}
}

float RuntimeHudScale()
{
    const float effective=vrv::hud::EffectiveHudScale(GetModuleHandleW(nullptr));
    if(effective>0) return effective;
    const float launch=LaunchHudScale();
    return launch>0.0f?launch:vrv::hud::UiScale(IFace_GetInteger("options.graphics.gameuiscale"));
}

void RuntimeClientSize(int& Width,int& Height) { GameClientSize(Width,Height); }

// A map opened from Map Creator for editing (vrv.maps.edit, set by its Edit
// button): the editor needs the game's editor cheat. UnitOrders::TestCheats
// switches all of VRV's test cheats on in the first turn (TakeMapCreatorCheats),
// so the player only presses Ctrl+E; the menu cannot send a cheat into the
// mission. A sandbox map played from the menu gets none of them: no cheats and
// no editor for a player who never switched them on (T-787).
//
// T-837: such a map, and any map loaded while the editor was open (the
// editor's project list, game.load, a restart from Mirror/Shape; EditorLoad.h's
// marker, read here before the mission makes its objects), is an editing
// session: Instant plays it as a sandbox (MapEditing), so its strategy does
// not build a recycler and computers into the map at every load and the next
// save does not keep them (owner, 12.11.2026).
static bool mapCreatorCheats=false;
static bool mapEditing=false;
static void NoteMapCreatorStart()
{
    mapCreatorCheats=false;
    mapEditing=false;
    if(IsNetworkOn()) return;
    // T-1009: the request is ours and only the shell sets it, so it is read
    // even when the menu files are not mounted yet -- this runs at BuildMission,
    // before Load and AddPlayer, and the nested budget/AddPlayer callbacks must
    // not build a recycler for an editing session.
    const bool menuEdit=IFace_GetInteger("vrv.maps.edit")==1;
    const bool launchEdit=vrv::editorload::TakeLaunchRequest();
    if(menuEdit || launchEdit) {
        if(menuEdit) IFace_SetInteger("vrv.maps.edit",0);
        mapCreatorCheats=true;
        mapEditing=true;
        VrvLog("Map editing: explicit %s request; test cheats go on in the first turn, no strategy",launchEdit?"command-line":"Map Creator");
        return;
    }
    if(vrv::editorload::Pending()) {
        mapEditing=true;
        VrvLog("Map editing: the editor was open at this load; the map plays without its strategy");
    }
}
bool TakeMapCreatorCheats()
{
    const bool take=mapCreatorCheats;
    mapCreatorCheats=false;
    return take;
}
bool MapEditing() { return mapEditing; }
bool EditingSession()
{
    // The consumed answer, or the request still in the variable (a callback
    // before BuildMission); NoteMapCreatorStart clears the variable when it
    // takes it, so a later mission cannot inherit it.
    return mapEditing || IFace_GetInteger("vrv.maps.edit")==1;
}

// The target's bars after the HUD layout panel moved the target camera view
// (T-474). The game reads its gameprefs every frame, but the bars are files
// the mission's start made for one place (TargetHud.h) and a control cannot
// move. So once the view has kept still a moment, its bars are made again:
// their files in a runtime session of their own, a stream over the
// mission's (VrvTargetHud1, 2, ... each in its own), and their window takes
// the last one's place; UnitOrders::TargetHud lights the new one. The engine
// finds only files its streams indexed, so the stream comes from a file the
// mission's own session made for it (kTARGET_MOUNT), written again at one
// size each time. Each generation's files stay until the mission's end,
// when its stream goes before the mission's own.
namespace {
const char kTARGET_MOUNT[]="vrv_target_mount.cfg";
const size_t kTARGET_MOUNT_BYTES=1024;
const int kTARGET_SETTLE=10; // UI ticks (30 ms) the view keeps still before the bars follow
struct TargetBars {
    int state=-1;              // -1 not looked at, 0 no bars to follow this mission, 1 they follow
    int generation=0;          // 0: the mission's own window
    std::string root="VrvTargetHud", stream;
    vrv::hud::TargetView built=vrv::hud::DefaultTargetView(), seen=built;
    int still=0;
    std::vector<std::unique_ptr<vrv::runtime::RuntimeSession>> sessions;
};
TargetBars targetBars;
// The hitmarker's own files (HitmarkerHost.cpp): the mission's in its stream,
// and later generations over it as the player changes their settings.
struct HitmarkerStream {
    std::string stream;
    std::string activeCfg;
    std::vector<std::string> priorStreams;
    std::vector<std::unique_ptr<vrv::runtime::RuntimeSession>> sessions;
    std::map<std::string, std::pair<std::size_t, std::uint64_t>> writtenDigests;
};
HitmarkerStream hitmarkers;
HitmarkerStream hitmarkerSounds;
std::vector<std::string> hitmarkerSoundNames;
size_t hitmarkerSoundCount=0;
size_t hitmarkerSoundBytes=0;
HitmarkerStream killfeedFiles;
HitmarkerStream damageDirectionFiles;
HitmarkerStream avionicsFiles;
HitmarkerStream fontToolFiles;
void ExecMount(const std::string& text);
void DropPresentation(HitmarkerStream& files)
{
    if(!files.stream.empty() && activeRuntimeSession) {
        try {
            const auto drop=[](const std::string& stream){ExecMount("ConfigureFileSystem() { SetActiveStream(\"vrv_runtime\"); DeleteStream(\""+stream+"\"); }");};
            drop(files.stream);
            for(auto it=files.priorStreams.rbegin();it!=files.priorStreams.rend();++it)drop(*it);
        }
        catch(const std::exception& error) {
            VrvLog("Cosmetic stream stays mounted (%s); its indexed files are retained",error.what());
            for(auto& session:files.sessions)session->RetainFiles();
            return;
        }
    }
    for(auto& session:files.sessions) session->RemoveFilesOnRelease();
    files=HitmarkerStream();
}
void DropHitmarker(){DropPresentation(hitmarkers);DropPresentation(hitmarkerSounds);if(hitmarkerSounds.stream.empty()){hitmarkerSoundNames.clear();hitmarkerSoundCount=hitmarkerSoundBytes=0;}}
void DropKillfeed(){DropPresentation(killfeedFiles);}
void DropDamageDirection(){DropPresentation(damageDirectionFiles);}
void DropAvionics(){DropPresentation(avionicsFiles);}
void DropFontTool(){DropPresentation(fontToolFiles);}
bool SameView(const vrv::hud::TargetView& a,const vrv::hud::TargetView& b)
{
    return a.widthMult==b.widthMult && a.heightMult==b.heightMult && a.xMult==b.xMult && a.xDiff==b.xDiff && a.yMult==b.yMult && a.yDiff==b.yDiff;
}
// The settings pages' preview groups (GamePrefs.h SwatchGroups), run before
// the panel's file the same way, at a size of their own.
const char kPREFS_MOUNT[]="vrv_prefs_mount.cfg";
const size_t kPREFS_MOUNT_BYTES=4096;
// The mount file's text padded to its size (a comment), and what it says done.
std::string MountText(const std::string& text,size_t bytes=kTARGET_MOUNT_BYTES)
{
    if(text.size()+4>bytes) throw std::runtime_error("mount file text too long");
    return text+"\r\n//"+std::string(bytes-text.size()-4,' ');
}
void ExecMount(const std::string& text)
{
    RewriteOwnedFile(activeRuntimeSession->Path()/kTARGET_MOUNT,MountText(text));
    IFace_Exec(kTARGET_MOUNT);
}
// Before the mission's own stream goes: the bars' stream first, then their
// files may go with it.
void DropTargetBars()
{
    bool dropped=targetBars.stream.empty();
    if(!dropped && activeRuntimeSession) {
        try {
            ExecMount("ConfigureFileSystem() { SetActiveStream(\"vrv_runtime\"); DeleteStream(\""+targetBars.stream+"\"); }");
            dropped=true;
        } catch(const std::exception& error) { VrvLog("Target HUD: the bars' stream stays (%s); their files too",error.what()); }
    }
    for(auto& session:targetBars.sessions) if(dropped) session->RemoveFilesOnRelease();
    targetBars=TargetBars();
}
}

bool ExecRuntimeCfg(const std::string& Text)
{
    if(!activeRuntimeSession || !DoesFileExist(kPREFS_MOUNT)) return false;
    try {
        RewriteOwnedFile(activeRuntimeSession->Path()/kPREFS_MOUNT,MountText(Text,kPREFS_MOUNT_BYTES));
        IFace_Exec(kPREFS_MOUNT);
        return true;
    } catch(const std::exception& error) { VrvLog("Runtime cfg: not run (%s)",error.what()); return false; }
}

const char* TargetHudRoot(int* Generation)
{
    if(Generation) *Generation=targetBars.generation;
    return targetBars.root.c_str();
}
bool RuntimeTargetViewRect(int& left,int& top,int& right,int& bottom)
{
    if(!activeRuntimeSession)return false;
    int width=0,height=0;GameClientSize(width,height);if(width<=0||height<=0)return false;
    const auto rect=vrv::hud::TargetViewRect(CurrentTargetView(false),width,height);
    left=rect.x;top=rect.y;right=rect.x+rect.w;bottom=rect.y+rect.h+static_cast<int>(16*RuntimeHudScale());return true;
}

void FollowTargetView()
{
    if(!activeRuntimeSession || targetBars.state==0) return;
    if(targetBars.state<0) targetBars.state=(DoesFileExist(vrv::hud::kTARGET_HUD_CFG) && DoesFileExist(kTARGET_MOUNT)) ? 1 : 0;
    if(targetBars.state!=1) return;
    const auto view=CurrentTargetView(false);
    if(SameView(view,targetBars.built)) { targetBars.seen=view; targetBars.still=0; return; }
    if(!SameView(view,targetBars.seen)) { targetBars.seen=view; targetBars.still=0; return; }
    if(++targetBars.still<kTARGET_SETTLE) return;
    targetBars.still=0;
    const ULONGLONG started=GetTickCount64();
    const int generation=targetBars.generation+1;
    try {
        int width=0,height=0;
        GameClientSize(width,height);
        const auto rect=vrv::hud::TargetViewRect(view,width,height);
        const std::string root="VrvTargetHud"+std::to_string(generation), cfg="vrv_target_hud"+std::to_string(generation)+".cfg";
        const std::string stream="vrv_runtime_bars"+std::to_string(generation);
        const auto files=vrv::hud::TargetHudFiles(rect,height,RuntimeHudScale(),vrv::hud::kTARGET_THICK,vrv::hud::kTARGET_SEGMENTS,root,cfg);
        std::vector<std::string> names;
        for(const auto& file:files) names.push_back(file.first);
        targetBars.sessions.push_back(std::make_unique<vrv::runtime::RuntimeSession>(activeRuntimeSession->Path().parent_path(),names));
        auto& session=*targetBars.sessions.back();
        session.RetainFiles(); // until its stream is gone
        for(const auto& file:files) WriteFile(session.Path()/file.first,file.second);
        std::string mount="ConfigureFileSystem() { ";
        if(!targetBars.stream.empty()) mount+="SetActiveStream(\"vrv_runtime\"); DeleteStream(\""+targetBars.stream+"\"); ";
        mount+="ConfigureStream(\""+stream+"\") { AddDirRecurse(\"@mydocsdir\\Runtime\\"+session.Path().filename().string()+
            "\"); AddStream(\"vrv_runtime\"); } SetActiveStream(\""+stream+"\"); }";
        ExecMount(mount);
        targetBars.stream=stream;
        if(!DoesFileExist(cfg.c_str())) throw std::runtime_error("the new bars' file is not found");
        IFace_ExecScaled(cfg.c_str(),false);
        IFace_Deactivate(root.c_str());
        IFace_Deactivate(targetBars.root.c_str());
        targetBars.root=root;
        targetBars.generation=generation;
        targetBars.built=view;
        VrvLog("Target HUD: the bars follow the view to %d %d, %d x %d (%s, %llu ms)",rect.x,rect.y,rect.w,rect.h,root.c_str(),GetTickCount64()-started);
    } catch(const std::exception& error) {
        targetBars.state=0;
        VrvLog("Target HUD: the bars stay where they were until the next mission (%s)",error.what());
    }
}

// T-1066: a presentation rebuild writes files and mounts a stream, which the
// customer's log charged 187-297 ms whatever the payload, and it must never add
// that to a frame that is already late. While the guard holds, the caller keeps
// its previous resources and retries after the frames recover; the message is
// rate limited so a long collapse does not fill the log.
static bool PresentationHeld(const char* family)
{
    if(!vrv::perf::Slow()) return false;
    static unsigned long long next=0;
    const unsigned long long now=GetTickCount64();
    if(now>=next) {
        next=now+2000;
        VrvLog("Presentation (%s): waits for the game's frames to recover (%u ms)",family,vrv::perf::FrameMs());
    }
    return true;
}
static std::string PresentationMount(const std::string& stream,const std::string& folder,const std::string& previous,bool retainPrevious)
{
    std::string mount="ConfigureFileSystem() { ";
    if(!previous.empty()&&!retainPrevious)mount+="SetActiveStream(\"vrv_runtime\"); DeleteStream(\""+previous+"\"); ";
    mount+="ConfigureStream(\""+stream+"\") { AddDirRecurse(\"@mydocsdir\\Runtime\\"+folder+"\"); ";
    mount+="AddStream(\""+std::string(retainPrevious&&!previous.empty()?previous:"vrv_runtime")+"\"); } SetActiveStream(\""+stream+"\"); }";
    return mount;
}
static bool MountPresentationFiles(HitmarkerStream& owner,const char* family,const std::map<std::string,std::string>& Files,const std::string& Cfg,int Generation,bool retainPrevious=false)
{
    // The family's first stream is always made, so the panel appears even on a
    // machine that never recovers; only the later rebuilds wait.
    const bool firstMount = owner.sessions.empty();
    if(!firstMount && (PresentationHeld(family) || !vrv::prescache::recoveryPacer.TryAcquire(vrv::motion::Trace::Now(), false))) return false;
    if(!activeRuntimeSession) return false;
    vrv::perf::AttrScope vfsAttr(vrv::perf::AttrBucket::FilesystemVfs);
    const std::uint64_t tStart = vrv::motion::Trace::Now();
    try {
        const std::string stream=std::string("vrv_")+family+std::to_string(Generation);
        std::vector<std::string> names;
        names.reserve(Files.size());
        for(const auto& file:Files) names.push_back(file.first);
        owner.sessions.push_back(std::make_unique<vrv::runtime::RuntimeSession>(activeRuntimeSession->Path().parent_path(),names));
        auto& session=*owner.sessions.back();
        session.RetainFiles();
        for(const auto& file:Files) WriteFile(session.Path()/file.first,file.second);
        const std::uint64_t tWritten = vrv::motion::Trace::Now();
        ExecMount(PresentationMount(stream,session.Path().filename().string(),owner.stream,retainPrevious));
        if(retainPrevious&&!owner.stream.empty())owner.priorStreams.push_back(owner.stream);
        owner.stream=stream;
        const std::uint64_t tIndexed = vrv::motion::Trace::Now();
        if(!DoesFileExist(Cfg.c_str())) throw std::runtime_error("the new presentation file is not found");
        IFace_ExecScaled(Cfg.c_str(),false);
        owner.activeCfg = Cfg;
        const std::uint64_t tDone = vrv::motion::Trace::Now();
        if(tDone >= tStart && (tDone - tStart) >= 20000ull) {
            VrvLog("Presentation (%s): %zu files, %.1f ms write, %.1f ms VFS index, %.1f ms CFG exec",
                family, Files.size(),
                static_cast<double>(tWritten >= tStart ? tWritten - tStart : 0) / 1000.0,
                static_cast<double>(tIndexed >= tWritten ? tIndexed - tWritten : 0) / 1000.0,
                static_cast<double>(tDone >= tIndexed ? tDone - tIndexed : 0) / 1000.0);
        }
        return true;
    } catch(const std::exception& error) {
        VrvLog("Presentation (%s): the files could not be mounted (%s)",family,error.what());
        return false;
    }
}
// Accumulating cosmetic streams (Killfeed, Hitmarkers) retain earlier generated
// textures/CFGs across generations. Reuse ONE RuntimeSession folder and ONE flat
// VFS stream (vrv_<family> -> vrv_runtime), deduplicate unchanged file writes via
// content digest, and measure write / VFS index / native CFG exec independently.
static bool MountAccumulatingFiles(HitmarkerStream& owner,const char* family,const std::map<std::string,std::string>& Files,const std::string& Cfg)
{
    const bool firstMount = owner.sessions.empty();
    if(!firstMount && (PresentationHeld(family) || !vrv::prescache::recoveryPacer.TryAcquire(vrv::motion::Trace::Now(), false))) return false;
    if(!activeRuntimeSession) return false;
    vrv::perf::AttrScope vfsAttr(vrv::perf::AttrBucket::FilesystemVfs);
    const std::uint64_t tStart = vrv::motion::Trace::Now();
    try {
        const std::string stream=std::string("vrv_")+family;
        std::vector<std::string> names;
        names.reserve(Files.size());
        for(const auto& file:Files) names.push_back(file.first);
        size_t filesWritten = 0, filesSkipped = 0;
        if(owner.sessions.empty()) {
            owner.sessions.push_back(std::make_unique<vrv::runtime::RuntimeSession>(activeRuntimeSession->Path().parent_path(),names));
            owner.sessions.front()->RetainFiles();
            auto& session=*owner.sessions.front();
            for(const auto& file:Files) {
                WriteFile(session.Path()/file.first,file.second);
                owner.writtenDigests[file.first] = { file.second.size(), vrv::prescache::Fnv1a64(file.second) };
                ++filesWritten;
            }
        } else {
            auto& session=*owner.sessions.front();
            std::set<std::string> preexisting;
            for(const auto& file:Files) if(session.OwnsFile(file.first)) preexisting.insert(file.first);
            session.AdoptFiles(names);
            for(const auto& file:Files) {
                const auto digest = std::make_pair(file.second.size(), vrv::prescache::Fnv1a64(file.second));
                const auto prevIt = owner.writtenDigests.find(file.first);
                const auto path=session.Path()/file.first;
                if(prevIt != owner.writtenDigests.end() && prevIt->second == digest && preexisting.count(file.first)) {
                    ++filesSkipped;
                    continue;
                }
                if(preexisting.count(file.first) && std::filesystem::exists(path)) RewriteOwnedFile(path,file.second);
                else WriteFile(path,file.second);
                owner.writtenDigests[file.first] = digest;
                ++filesWritten;
            }
        }
        auto& session=*owner.sessions.front();
        const std::uint64_t tWritten = vrv::motion::Trace::Now();
        if(filesWritten > 0 || owner.stream != stream) {
            ExecMount(PresentationMount(stream,session.Path().filename().string(),owner.stream,false));
            owner.stream=stream;
        }
        const std::uint64_t tIndexed = vrv::motion::Trace::Now();
        if(!DoesFileExist(Cfg.c_str())) throw std::runtime_error("the new presentation file is not found");
        IFace_ExecScaled(Cfg.c_str(),false);
        owner.activeCfg = Cfg;
        const std::uint64_t tDone = vrv::motion::Trace::Now();
        if(tDone >= tStart && (tDone - tStart) >= 20000ull) {
            VrvLog("Presentation (%s): %zu written (%zu unchanged), %.1f ms write, %.1f ms VFS index, %.1f ms CFG exec",
                family, filesWritten, filesSkipped,
                static_cast<double>(tWritten >= tStart ? tWritten - tStart : 0) / 1000.0,
                static_cast<double>(tIndexed >= tWritten ? tIndexed - tWritten : 0) / 1000.0,
                static_cast<double>(tDone >= tIndexed ? tDone - tIndexed : 0) / 1000.0);
        }
        return true;
    } catch(const std::exception& error) {
        VrvLog("Presentation (%s): the files could not be mounted (%s)",family,error.what());
        return false;
    }
}
bool MountHitmarkerFiles(const std::map<std::string,std::string>& files,const std::string& cfg,int){return MountAccumulatingFiles(hitmarkers,"hitmarkers",files,cfg);}
bool MountHitmarkerSound(const std::string& bytes,std::string& name)
{
    if(!hitmarkerSounds.sessions.empty() && PresentationHeld("hitsounds")) return false;
    if(!activeRuntimeSession||bytes.empty()||hitmarkerSoundCount>=2048||bytes.size()>64*1024*1024-hitmarkerSoundBytes)return false;
    try {
        if(hitmarkerSounds.sessions.empty()) {
            static unsigned serial=0;
            const auto prefix="vrv_hitsound_"+std::to_string(GetCurrentProcessId())+'_'+std::to_string(GetTickCount64())+'_'+std::to_string(++serial)+'_';
            hitmarkerSoundNames.clear();
            for(size_t i=0;i<2048;++i)hitmarkerSoundNames.push_back(prefix+std::to_string(i)+".wav");
            hitmarkerSounds.sessions.push_back(std::make_unique<vrv::runtime::RuntimeSession>(activeRuntimeSession->Path().parent_path(),hitmarkerSoundNames));
            hitmarkerSounds.sessions.front()->RetainFiles();
        }
        auto&session=*hitmarkerSounds.sessions.front();
        const auto&file=hitmarkerSoundNames[hitmarkerSoundCount];WriteFile(session.Path()/file,bytes);
        // Re-index stable owned files; never replace or remove a playing WAV.
        ExecMount(PresentationMount("vrv_hitsounds",session.Path().filename().string(),hitmarkerSounds.stream,false));
        hitmarkerSounds.stream="vrv_hitsounds";
        if(!DoesFileExist(file.c_str()))throw std::runtime_error("derived Hitmarker WAV is not indexed");
        name=file;++hitmarkerSoundCount;hitmarkerSoundBytes+=bytes.size();return true;
    }catch(const std::exception&error){VrvLog("Hitmarker sound variant unavailable (%s)",error.what());return false;}
}
bool UseKillfeedFiles(const std::string& cfg)
{
    if(!activeRuntimeSession||killfeedFiles.stream.empty())return false;
    try {
        ExecMount("ConfigureFileSystem() { SetActiveStream(\""+killfeedFiles.stream+"\"); }");
        if(!DoesFileExist(cfg.c_str())){killfeedFiles.activeCfg.clear();return false;}
        // P1-07: If this exact Killfeed CFG is already the live native control
        // tree in memory, reuse persistent controls without re-running IFace_ExecScaled.
        if(killfeedFiles.activeCfg==cfg) return true;
        const std::uint64_t t0=vrv::motion::Trace::Now();
        IFace_ExecScaled(cfg.c_str(),false);
        killfeedFiles.activeCfg=cfg;
        const std::uint64_t t1=vrv::motion::Trace::Now();
        if(t1>=t0 && (t1-t0)>=20000ull)
            VrvLog("Presentation (killfeed cached): %s, %.1f ms CFG exec",cfg.c_str(),static_cast<double>(t1-t0)/1000.0);
        return true;
    }catch(const std::exception& error){VrvLog("Killfeed cached layout unavailable (%s)",error.what());return false;}
}
bool MountKillfeedFiles(const std::map<std::string,std::string>& files,const std::string& cfg,int){return MountAccumulatingFiles(killfeedFiles,"killfeed",files,cfg);}
bool MountDamageDirectionFiles(const std::map<std::string,std::string>& files,const std::string& cfg,int generation){return MountPresentationFiles(damageDirectionFiles,"damage_direction",files,cfg,generation);}
bool MountAvionicsFiles(const std::map<std::string,std::string>& files,const std::string& cfg,int){return MountAccumulatingFiles(avionicsFiles,"avionics",files,cfg);}
// The track tone sits in the avionics stream. Make it the active stream again
// before the engine opens the WAV, as the killfeed does for its cached layout
// (probe 13.11.2026: in play DoesFileExist gave 0 and StartAudio2D2 failed).
bool UseAvionicsFiles(const std::string& file)
{
    if(!activeRuntimeSession||avionicsFiles.stream.empty())return false;
    try {
        ExecMount("ConfigureFileSystem() { SetActiveStream(\""+avionicsFiles.stream+"\"); }");
        return DoesFileExist(file.c_str());
    }catch(const std::exception& error){VrvLog("Avionics tone unavailable (%s)",error.what());return false;}
}
bool MountFontToolFiles(const std::map<std::string,std::string>& files,const std::string& cfg,int generation){return MountPresentationFiles(fontToolFiles,"fonttool",files,cfg,generation);}

bool PrepareWorkshopRuntimeData()
{
    using namespace vrv::runtime;
    {std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);vrv::combatvisuals::state.impactNames.clear();vrv::combatvisuals::state.blasts.clear();}
    vrv::classic_audio::RestoreClassicDoppler();
    runtimeUiPending=false;
    RemoveStrayProfileFiles();
    WriteShellOptions();
    WritePlayNow();
    NoteMapCreatorStart();
    std::unique_ptr<RuntimeSession> pendingSession;
    // Legacy installs do not carry this manifest and retain their normal path.
    if(!DoesFileExist("vrv_runtime.list")) {
		PreloadLocalObjects();
		return false;
	}
    // What the game made before this mount keeps its classes (ClassicWrecks.h);
    // under a mount still active everything is the projection's.
    if(!activeRuntimeSession) NoteKindsBeforeMount();
    // Where a mission start's time goes, in VRV.log (ROADMAP_0.4.md, 0.4.0).
    const ULONGLONG started=GetTickCount64();
    ULONGLONG mark=started;
    std::string timing;
    const auto lap=[&](const char* what) {
        const ULONGLONG now=GetTickCount64();
        char part[48];
        sprintf_s(part,"%s%s %llu",timing.empty()?"":", ",what,now-mark);
        timing+=part;
        mark=now;
    };
    try {
        if(!DoesFileExist("vrv_runtime_source.cfg")) throw std::runtime_error("source stream config missing");
        DropTargetBars();
        IFace_Exec("vrv_runtime_source.cfg");
        // Release session files and cache lease only after the engine has stopped resolving this projection.
        if(activeRuntimeSession) activeRuntimeSession->RemoveFilesOnRelease();
        activeRuntimeSession.reset();
        activeCacheLease.Release();
        const bool hasAiPolicy=DoesFileExist("vrv_ai_policy.ini");
        const auto sourceRoots=CurrentSourceRoots();
        const auto profileRoot=vrv::profile::Folder();
        if(profileRoot.empty()) throw std::runtime_error("profile path unavailable");
        const auto runtimeRoot=std::filesystem::path(profileRoot)/L"Runtime";
        PlainDirectory(runtimeRoot);
        size_t staleLeasesCleaned=0;
        const auto sweptCache=vrv::projcache::SweepAndPrune(runtimeRoot/vrv::projcache::kCacheFolderName,{},&staleLeasesCleaned);
        if(sweptCache || staleLeasesCleaned)
            VrvLog("Native runtime cache: %zu incomplete/stale cache entry(s) and %zu stale lease(s) cleaned",sweptCache,staleLeasesCleaned);

        // P0-03 / P1-06: Compute strict content-verified dependency key for ProjectionCache-v2.
        const bool networkMode=IsNetworkOn();
        const bool parallelWanted=ParallelScrapWanted();
        const bool wantLods=VrvPreferences::LodModels();
        const bool lodProjected=(wantLods || networkMode);
        const bool classicFxOn=(vrv::extras::Chosen("classicfx") == 1);
        const bool classicFxActive=(classicFxOn && !(networkMode && CountPlayers() > 1));
        bool lodOffEnv=false, weaponFxOffEnv=false;
#ifdef VRV_TEST_HOOKS
        {
            char off[8]=""; size_t offSize=0;
            if(getenv_s(&offSize,off,sizeof(off),"VRV_LOD_OFF")==0 && offSize>1) lodOffEnv=true;
            offSize=0;
            if(getenv_s(&offSize,off,sizeof(off),"VRV_WEAPON_FX_OFF")==0 && offSize>1) weaponFxOffEnv=true;
        }
#endif
        vrv::combatvisuals::ReadProfile();
        const auto visualProfile=vrv::combatvisuals::Current();
        const auto chipsConf=vrv::runtime::weaponfx::MissionChips(networkMode,
            {visualProfile.chips,visualProfile.chipLife,visualProfile.chipSize,visualProfile.chipDensity,visualProfile.chipLimit});
        int clientW=0, clientH=0;
        GameClientSize(clientW,clientH);
        const auto tvSettings=CurrentTargetView();
        const float hudScaleNow=RuntimeHudScale();
        const std::string ownFontNow=vrv::fonttool::OwnFont();
        auto readProfileFile=[&](const wchar_t* leaf) {
            std::ifstream in(std::filesystem::path(profileRoot)/leaf,std::ios::binary);
            return in ? std::string(std::istreambuf_iterator<char>(in),{}) : std::string();
        };
        const std::string extrasBytesNow=readProfileFile(L"VRV-extras.txt");
        const std::string bz2TxtBytesNow=readProfileFile(L"VRV-bz2.txt");
        // P1-04: Audit of VRV-prefs.txt & VRV-extras.txt shows only chips.* (already
        // in depKey) from VRV-prefs.txt and blackout + classicfx (already in depKey)
        // from VRV-extras.txt affect runtime projection outputs; unrelated visual/
        // camera/audio settings must not invalidate the entire 96.7 MB projection cache.
        const bool blackoutActive=vrv::uistyle::Blackout(extrasBytesNow);

        const auto rootFp=vrv::projcache::FingerprintSourceRootsVerified(
            sourceRoots,vrv::projcache::SourceScanMode::RuntimeDiscoveryAndArchives);
        bool cacheEnabled=rootFp.ok;
        if(!rootFp.ok) {
            VrvLog("Native runtime cache: source dependency identity unavailable (%s); failing closed to fresh projection",
                rootFp.error.c_str());
        }

        // P1-03: Single authoritative BZ2 Classic source resolution (zero duplicated
        // directory selection). Runs once and feeds both depKey and cold projection.
        vrv::bz2classic::Source bz2Source;
        vrv::bz2classic::SourceDependencyEvidence bz2Evidence;
        bool bz2Resolved=false;
        if(classicFxActive) {
            vrv::bz2classic::ResolveActiveSource(bz2Source,bz2Evidence);
            bz2Resolved=true;
            if(!bz2Evidence.coverageComplete) {
                cacheEnabled=false;
                VrvLog("Native runtime cache: BZ2 source dependency coverage incomplete (%s); bypassing projection cache",
                    bz2Evidence.incompleteReason.c_str());
            }
        }

        const auto vfsVerifier=[](const std::string& name) -> vrv::projcache::VfsProbeResult {
            vrv::projcache::VfsProbeResult r{};
            if(!DoesFileExist(name.c_str())) {
                r.readable=true;
                r.exists=false;
                return r;
            }
            size_t len=0;
            LoadFile(name.c_str(),nullptr,len);
            if(!len || len>vrv::runtime::MaxFileBytes) {
                r.readable=false;
                return r;
            }
            std::string bytes(len,'\0');
            if(!LoadFile(name.c_str(),&bytes[0],len) || len>bytes.size()) {
                r.readable=false;
                return r;
            }
            bytes.resize(len);
            r.readable=true;
            r.exists=true;
            r.size=static_cast<std::uint64_t>(bytes.size());
            r.sha256=vrv::projcache::detail::Sha256Bytes(bytes);
            return r;
        };

        std::uint64_t criticalVfsProbeUs=0;
        std::string depKey;
        if(cacheEnabled) {
            std::ostringstream dk;
            dk << "schema=" << vrv::projcache::kSchemaHeader
               << "|ver=" << VRV_VERSION_STR << "|build=" << VRV_BUILD_ID_STR
               << "|net=" << (networkMode?1:0) << "|ai=" << (hasAiPolicy?1:0)
               << "|par=" << (parallelWanted?1:0) << "|lodProj=" << (lodProjected?1:0)
               << "|lodOff=" << (lodOffEnv?1:0) << "|wfxOff=" << (weaponFxOffEnv?1:0)
               << "|cfx=" << (classicFxActive?1:0) << "|blackout=" << (blackoutActive?1:0)
               << "|chips=" << (chipsConf.on?1:0) << "," << chipsConf.life << "," << chipsConf.size << "," << chipsConf.density << "," << chipsConf.limit
               << "|win=" << clientW << "x" << clientH << "|scale=" << hudScaleNow
               << "|tv=" << tvSettings.widthMult << "," << tvSettings.heightMult << "," << tvSettings.xMult << "," << tvSettings.xDiff << "," << tvSettings.yMult << "," << tvSettings.yDiff
               << "|font=" << ownFontNow
               << "|bz2txt=" << vrv::projcache::detail::Sha256Bytes(bz2TxtBytesNow)
               << "|bz2sel=" << (bz2Resolved ? bz2Evidence.selectionKey : std::string("off"))
               << "|roots=" << rootFp.digest;
            const std::uint64_t tCrit0=vrv::projcache::detail::SteadyNowUs();
            for(const char* keyFile : {"vrv_ai_roots.list","vrv_ai_policy.ini","vrv_runtime.list","vrv_ui_files.list",
                "bzgame_keys.cfg","vrv_runtime_keys.cfg","bzgame_command.cfg","vrv_runtime_command.cfg",
                "bzgame_base.cfg","bzescape.cfg","bznopause.cfg","bzescape_play.cfg","bznopause_game.cfg",
                "bzescape_load.cfg","bzgame_weapon.cfg","vrv_quiet.wav"}) {
                const auto probe=vfsVerifier(keyFile);
                if(!probe.readable) {
                    cacheEnabled=false;
                    VrvLog("Native runtime cache: critical VFS input unreadable (%s); failing closed",keyFile);
                    break;
                }
                if(probe.exists) dk << "|" << keyFile << "=" << probe.size << ":" << probe.sha256;
                else dk << "|" << keyFile << "=0";
            }
            criticalVfsProbeUs=vrv::projcache::detail::SteadyNowUs()-tCrit0;
            if(cacheEnabled) depKey = dk.str();
        }

        // Attempt cryptographically verified warm cache hit before running any projection!
        auto cacheHit=cacheEnabled ? vrv::projcache::TryLoad(runtimeRoot,depKey,vfsVerifier) : vrv::projcache::LookupStats{};
        if(!cacheEnabled) cacheHit.missReason="source_fingerprint_unavailable";
        if(cacheHit.hit) {
            lap("cache verify");
            vrv::parallelscrap::SetEnabled(parallelWanted ? 1 : 0);
            if(cacheHit.manifest.lodStore) ApplyLocalLodGate(wantLods);
            targetBars.built=targetBars.seen=tvSettings;
            {
                std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);
                vrv::combatvisuals::state.impactNames = cacheHit.manifest.impactNames;
                auto& blasts = vrv::combatvisuals::state.blasts;
                blasts.clear();
                for(const auto& b : cacheHit.manifest.blasts)
                    blasts[b.name] = {b.damage, b.radius, b.mortar, b.source};
            }
            // Stage 9: Prepare tiny per-session mutable overlay (3 rewriteable files + any
            // per-map preloaded weapon-refresh shadow ODFs).
            const std::uint64_t tOverlay0=vrv::projcache::detail::SteadyNowUs();
            std::map<std::string,std::string> overlay;
            overlay.emplace("vrv_nativejet_keys.cfg","// Native Jet bindings are selected by the local player's controls.\r\n");
            overlay.emplace(kTARGET_MOUNT,MountText("// VRV: written again to mount the target bars' later files (WorkshopBootstrap FollowTargetView)."));
            overlay.emplace(kPREFS_MOUNT,MountText("// VRV: written again with the settings pages' preview groups (GamePrefsHost.cpp).",kPREFS_MOUNT_BYTES));

            std::map<std::string,std::string> preloadedSubset;
            for(const auto& item : cacheHit.manifest.files) {
                if(item.name.size() <= 4) continue;
                const auto low = Lower(item.name);
                if(low.compare(low.size()-4, 4, ".odf") != 0) continue;
                const auto stem = low.substr(0, low.size()-4);
                if(stem.compare(0,7,"vrvrfx_")==0 || stem.compare(0,5,"vrvd_")==0) continue;
                if(!vrv::weaponrefresh::IsEntityClassPreloaded(stem)) continue;
                std::string body;
                if(vrv::projcache::detail::ReadAllFile(cacheHit.cacheDir/std::filesystem::u8path(item.name), body)) {
                    preloadedSubset.emplace(item.name, std::move(body));
                }
            }
            const auto refreshPlan=vrv::weaponrefresh::PrepareLive(preloadedSubset);
            for(const auto& kv : preloadedSubset) {
                if(kv.first.compare(0,7,"vrvrfx_")==0) overlay[kv.first] = kv.second;
            }
            if(!refreshPlan.extraBlasts.empty()) {
                std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);
                auto& names=vrv::combatvisuals::state.impactNames;
                auto& blasts=vrv::combatvisuals::state.blasts;
                for(const auto& item:refreshPlan.extraBlasts) {
                    names.push_back(item.first);
                    const auto src=blasts.find(item.second);
                    if(src!=blasts.end()) blasts[item.first]=src->second;
                }
                std::sort(names.begin(),names.end());
                names.erase(std::unique(names.begin(),names.end()),names.end());
            }

            const auto collected=RuntimeSession::Collect(runtimeRoot);
            if(collected) VrvLog("Native runtime cache: %d abandoned sessions removed",static_cast<int>(collected));
            std::vector<std::string> overlayOutputs;
            size_t overlayBytes=0;
            for(const auto& kv : overlay) { overlayOutputs.push_back(kv.first); overlayBytes+=kv.second.size(); }
            pendingSession=std::make_unique<RuntimeSession>(runtimeRoot,overlayOutputs);
            StageRuntimeFiles(*pendingSession,overlay,[](const auto& path,const auto& data) {WriteFile(path,data);});
            const std::uint64_t overlayPrepUs=vrv::projcache::detail::SteadyNowUs()-tOverlay0;
            lap("overlay write");

            // Stage 10: Native mount
            const std::uint64_t tMount0=vrv::projcache::detail::SteadyNowUs();
            const auto leafAscii=pendingSession->Path().filename().string();
            const auto configName=leafAscii+".cfg";
            if(!vrv::fonts::ReserveNames(runtimeRoot/vrv::gameprefs::kCOLOUR_FOLDER/vrv::fonts::kFOLDER))
                VrvLog("Fonts: not every font name could be reserved");
            WriteFile(runtimeRoot/configName,
                "ConfigureFileSystem() { ConfigureStream(\"vrv_runtime\") { "
                "AddDirRecurse(\"@mydocsdir\\Runtime\\"+leafAscii+"\"); "
                "AddDirRecurse(\"@mydocsdir\\Runtime\\"+std::string(vrv::projcache::kCacheFolderAscii)+"\\"+cacheHit.folderAscii+"\"); "
                "AddDirRecurse(\"@mydocsdir\\Runtime\\Colours\\Fonts\"); "+
                std::string(cacheHit.manifest.lodStore?"AddDirRecurse(\"@mydocsdir\\LodCache\"); ":"")+
                "AddStream(\"base\"); } SetActiveStream(\"vrv_runtime\"); }");
            IFace_Exec("vrv_runtime_loader.cfg");
            if(!DoesFileExist(configName.c_str())) throw std::runtime_error("runtime config not indexed");
            IFace_Exec(configName.c_str());
            bool valid=false;
            if(OpenODF("vrv_runtime_probe.odf")) {
                int value=0;
                valid=GetODFInt("vrv_runtime_probe.odf","VRV","value",&value,0) && value==719;
                CloseODF("vrv_runtime_probe.odf");
            }
            if(!valid) { IFace_Exec("vrv_runtime_source.cfg"); throw std::runtime_error("cached runtime mount could not be verified"); }
            const std::uint64_t nativeMountUs=vrv::projcache::detail::SteadyNowUs()-tMount0;

            // Stage 11: Native weapon refresh
            const std::uint64_t tWpnRef0=vrv::projcache::detail::SteadyNowUs();
            const auto refreshed=vrv::weaponrefresh::ApplyLive(refreshPlan);
            if(refreshed.ordnances || refreshed.explosions || refreshed.weapons)
                VrvLog("Native weapon refresh: %d ordnance, %d explosion, %d weapon preloaded class(es)",
                    refreshed.ordnances,refreshed.explosions,refreshed.weapons);
            const std::uint64_t weaponRefreshUs=vrv::projcache::detail::SteadyNowUs()-tWpnRef0;

            // Stage 12: Audio purge and preload
            const std::uint64_t tAudio0=vrv::projcache::detail::SteadyNowUs();
            for(const auto& rName : cacheHit.manifest.radioPurgeNames) {
                PurgeAudioMessage(rName.c_str());
                PreloadAudioMessage(rName.c_str());
            }
            const std::uint64_t audioPurgePreloadUs=vrv::projcache::detail::SteadyNowUs()-tAudio0;
            lap("mount");

            // Stage 13: Remaining native preload
            const std::uint64_t tPreload0=vrv::projcache::detail::SteadyNowUs();
            PreloadAssets();
            const std::uint64_t remainingPreloadUs=vrv::projcache::detail::SteadyNowUs()-tPreload0;
            lap("preload");

            VrvLog("Native runtime cache: HIT (%zu files reused, %.1f MB cached, %.2f MB overlay written, %zu VFS + %zu ext deps verified, hwSha=%d, scratch=%zu KB); stages(ms): rootEnum=%.1f srcHash=%.1f arcHash=%.1f critVfs=%.1f outEnum=%.1f outHash=%.1f vfsDep=%.1f extDep=%.1f overlay=%.1f mount=%.1f wpnRef=%.1f audio=%.1f preload=%.1f; total %llu",
                cacheHit.reusedFiles, cacheHit.reusedBytes/1048576.0, overlayBytes/1048576.0,
                cacheHit.manifest.vfsDeps.size(), cacheHit.manifest.extDeps.size(),
                rootFp.hardwareSha256 ? 1 : 0, (std::max)(rootFp.peakScratchBytes, cacheHit.peakScratchBytes) / 1024,
                rootFp.rootEnumUs / 1000.0, rootFp.sourceContentHashUs / 1000.0, rootFp.archiveHashUs / 1000.0,
                criticalVfsProbeUs / 1000.0, cacheHit.outputSetEnumUs / 1000.0, cacheHit.cachedOutputHashUs / 1000.0,
                cacheHit.effectiveVfsVerifyUs / 1000.0, cacheHit.externalDepVerifyUs / 1000.0,
                overlayPrepUs / 1000.0, nativeMountUs / 1000.0, weaponRefreshUs / 1000.0,
                audioPurgePreloadUs / 1000.0, remainingPreloadUs / 1000.0,
                GetTickCount64()-started);
            pendingSession->RetainFiles();
            activeRuntimeSession=std::move(pendingSession);
            activeCacheLease=std::move(cacheHit.lease);
            runtimeUiPending=true;
            return true;
        }

        // P1-04: Track every effective VFS and external disk input directly from the
        // exact immutable bytes already consumed by each generator (zero duplicate VFS reads).
        std::map<std::string,vrv::projcache::VfsDep> trackedVfs;
        std::map<std::string,vrv::projcache::ExtDep> trackedExt;
        bool depTrackingComplete=cacheEnabled;
        std::string depTrackingFailReason = cacheEnabled ? std::string() : std::string("cache_disabled");
        auto trackVfsBytes=[&](const std::string& rawName, bool exists, const std::string& rawBytes) {
            if(!depTrackingComplete || rawName.empty()) return;
            const std::string key=Lower(rawName);
            if(trackedVfs.count(key)) return;
            if(!exists) {
                trackedVfs.emplace(key,vrv::projcache::VfsDep{rawName,false,0,""});
            } else {
                trackedVfs.emplace(key,vrv::projcache::VfsDep{
                    rawName,true,static_cast<std::uint64_t>(rawBytes.size()),
                    vrv::projcache::detail::Sha256Bytes(rawBytes)
                });
            }
        };
        auto trackVfs=[&](const std::string& rawName) {
            if(!depTrackingComplete || rawName.empty()) return;
            const std::string key=Lower(rawName);
            if(trackedVfs.count(key)) return;
            const auto probe=vfsVerifier(rawName);
            if(!probe.readable) { depTrackingComplete=false; depTrackingFailReason="vfs_unreadable:"+rawName; return; }
            trackedVfs.emplace(key,vrv::projcache::VfsDep{rawName,probe.exists,probe.size,probe.sha256});
        };
        auto trackExtBytes=[&](const std::filesystem::path& extPath, const std::string& bytes) {
            if(!depTrackingComplete || extPath.empty()) return;
            const std::string key=extPath.u8string();
            if(trackedExt.count(key)) return;
            trackedExt.emplace(key,vrv::projcache::ExtDep{
                key,true,static_cast<std::uint64_t>(bytes.size()),
                vrv::projcache::detail::Sha256Bytes(bytes)
            });
        };
        auto trackExt=[&](const std::filesystem::path& extPath) {
            if(!depTrackingComplete || extPath.empty()) return;
            const std::string key=extPath.u8string();
            if(trackedExt.count(key)) return;
            std::uint64_t sz=0;
            std::string sha;
            const auto st=vrv::projcache::detail::StreamHashFile(extPath,sz,sha);
            if(st==vrv::projcache::detail::FileHashStatus::NotFound) {
                trackedExt.emplace(key,vrv::projcache::ExtDep{key,false,0,""});
            } else if(st==vrv::projcache::detail::FileHashStatus::Ok) {
                trackedExt.emplace(key,vrv::projcache::ExtDep{key,true,sz,sha});
            } else {
                depTrackingComplete=false;
                depTrackingFailReason="ext_unreadable:"+key;
            }
        };

        const std::function<void(const std::string&, bool, const std::string&)> vfsBytesTrackerFn=trackVfsBytes;
        struct VfsTrackerScope {
            const std::function<void(const std::string&, bool, const std::string&)>* prev;
            explicit VfsTrackerScope(const std::function<void(const std::string&, bool, const std::string&)>* fn) : prev(gVfsBytesTracker) { gVfsBytesTracker=fn; }
            ~VfsTrackerScope() { gVfsBytesTracker=prev; }
        } vfsTrackerScope(&vfsBytesTrackerFn);

        const auto discovered=DiscoverSources(sourceRoots,PlanSources|(hasAiPolicy?ObjectSources:0u));
        std::map<std::string,std::string> aips;
        for(const auto& name:discovered.plans) { aips.emplace(name,ReadResource(name)); }
        // VFS reads stay on this thread. The worker only transforms the
        // immutable plan texts while ODFs, models, audio and UI are prepared.
        const auto projectPlans=[&aips] {return vrv::layout::ProjectAips(aips);};
        std::future<std::map<std::string,std::string>> plans;
        try {plans=std::async(std::launch::async,projectPlans);}
        catch(const std::system_error&) {} // If a worker cannot start, project at the usual mount boundary.
        lap("source scan/AIP read");
        std::map<std::string,std::string> projected;
        // Every ODF the game has, for the weapon effects after the death effects.
        std::map<std::string,std::string> sourceOdfs;
        size_t total=0;
        if(hasAiPolicy) {
            sourceOdfs=CurrentAiOriginals(discovered.objects);
            const auto& originals=sourceOdfs;
            projected=ProjectAi(originals,ReadResource("vrv_ai_policy.ini"));
            const auto readGame=[&](const std::string& name) {
                return ReadBinaryResource(name,vrv::runtime::MaxFileBytes);
            };
            const auto readAudio=[&](const std::string& name) {
                const auto lower=Lower(name);
                if(lower.size()>=4 && lower.compare(lower.size()-4,4,".wav")==0) return ReadRadioResource(name);
                return readGame(name);
            };
            VrvLog("Deploy zones: %d deployable/constructor ODF(s) no longer run extra build-zone rejection",ProjectDeployZone(originals,projected));
            VrvLog("GBD 2.0.200 ODF fixes: %d stock definition(s) patched deterministically",ProjectGbd200Fixes(originals,projected));
            VrvLog("Weapon audio: %d file(s) projected from the engine's current VFS",ProjectWeaponAudio(originals,projected,readAudio));
            // Classic wrecks in place of the engine's crash models (ClassicWrecks.h).
            VrvLog("Native classic wrecks: %d hover craft",ProjectWrecks(originals,projected,
                [&](const std::string& name) {
                    if(projected.count(name)) return true;
                    if(!DoesFileExist(name.c_str())) { trackVfsBytes(name,false,{}); return false; }
                    const auto lower=Lower(name);
                    if(lower.size()>=4 && lower.compare(lower.size()-4,4,".msh")==0) {
                        size_t length=0;LoadFile(name.c_str(),nullptr,length);
                        return length>52 && length<=MaxFileBytes;
                    }
                    return true;
                },[&](const std::string& base,float scale) {
                    char size[32];snprintf(size,sizeof(size),"%.9g",scale);
                    const auto name="vrv_wm_"+base.substr(0,base.size()-4)+"_"+size+".msh";
                    if(name.size()>63 || !SafeName(name,".msh")) return std::string();
                    if(projected.count(name)) return name;
                    std::string why;
                    auto bytes=vrv::wreckmodel::Bake(readGame(base),scale,why);
                    if(bytes.empty()) {VrvLog("Wreck mesh %s: %s",base.c_str(),why.c_str());return std::string();}
                    projected.emplace(name,std::move(bytes));
                    return name;
                }));
            lap("ai");
            const auto readWreck=[&](const std::string& name) {
                const auto found=projected.find(name);
                return found==projected.end()?readGame(name):found->second;
            };
            // Each wreck burns on a hard point its own mesh has.
            VrvLog("Native pilot response: %d person definition(s)",ProjectPilotMotion(originals,projected,readGame));
            if(!IsNetworkOn()) VrvLog("Death ragdoll: %d pilot and walker models",ProjectDeathBodies(originals,projected,
                [&](const std::string& name){
                    const bool ex=DoesFileExist(name.c_str())!=0;
                    if(!ex) trackVfsBytes(name,false,{});
                    return ex;
                },readGame));
            VrvLog("Native mine lifetime: %d trigger-only definition(s), 600 seconds; shooting mines/flares keep source timers",ProjectMineLifetime(originals,projected,readGame));
            VrvLog("Native Armory empty scouts: %d race definition(s)",ProjectArmoryScouts(originals,projected));
            VrvLog("Native Constructor empty scouts: %d definition(s)",ProjectConstructorScouts(originals,projected));
            VrvLog("Native Constructor build lists: %d rig(s) wired with Empty Scout",ProjectConstructorBuildItems(originals,projected,readGame));
            VrvLog("Drivable craft: %d constructor/APC/artillery/bomber/service definition(s) offer Pick Me Up",ProjectDrivable(originals,projected,readGame));
            VrvLog("Editor Camera Pods: %d visible, boardable race definition(s)",ProjectEditorCameraPods(originals,projected));
            VrvLog("Native wreck fire points from meshes: %d",ProjectWreckFire(projected,readWreck));
            lap("fire");
            // A player craft without a fifth weapon slot gets a real one from
            // a weapon node its own mesh already carries, so the native Jet
            // never shares the Special's hardpoint (RuntimeFx.h).
            VrvLog("Native jet hardpoints: %d craft",ProjectJetHardpoints(projected,readGame));
            lap("jet");
            // Burnt-out wrecks: dark copies of the craft's meshes and materials.
            VrvLog("Native dark wrecks: %d",ProjectDarkWrecks(projected,readWreck));
            lap("dark");
            // A wreck's end by its weight (hover craft, tracked craft), and a
            // walker's death the heaviest.
            const auto crash=DoesFileExist("xvchxpl.odf")?ReadResource("xvchxpl.odf"):(trackVfsBytes("xvchxpl.odf",false,{}),std::string());
            for(int tier=1;tier<=2;++tier) projected.emplace(WreckExplosionName(tier)+".odf",ProjectWreckExplosion(crash,tier));
            projected.emplace(std::string(kWalkerExplosion)+".odf",ProjectWreckExplosion(
                DoesFileExist("xvehxpl.odf")?ReadResource("xvehxpl.odf"):(trackVfsBytes("xvehxpl.odf",false,{}),crash),3,kWalkerExplosion));
            // Normalize oversized mod craft wireframe icons (e.g. Hadean/Cerberi
            // full-bleed wire_*.dds) to match stock ISDF/Scion bottom-right bounds
            // so they stay cleanly below Tactical Radar without shrinking stock races.
            {
                std::set<std::string> wireStems;
                const auto addStem = [&](std::string s) {
                    s = Lower(TrimQuotes(s));
                    if(s.size() > 4 && s.compare(s.size() - 4, 4, ".odf") == 0) s.resize(s.size() - 4);
                    if(s.empty() || s.size() > 48) return;
                    wireStems.insert(s);
                    if(const size_t vsr = s.rfind("_vsr"); vsr != std::string::npos && vsr > 0) {
                        const std::string base = s.substr(0, vsr);
                        wireStems.insert(base);
                        if(base.back() != 'u') wireStems.insert(base + "u");
                    } else if(s.back() != 'u') {
                        wireStems.insert(s + "u");
                    }
                };
                for(const auto& entry : originals) {
                    if(entry.first.size() <= 4) continue;
                    addStem(entry.first);
                    const auto ls = Lines(entry.second);
                    addStem(Get(ls, "gameobjectclass", "basename"));
                    addStem(Get(ls, "gameobjectclass", "classlabel"));
                }
                int wireFixed = 0;
                for(const auto& stem : wireStems) {
                    const std::string file = "wire_" + stem + ".dds";
                    if(projected.count(file) || !SafeName(file, ".dds")) continue;
                    const std::string raw = readGame(file);
                    if(raw.empty()) continue;
                    std::string packed = vrv::wireicon::NormalizeDds(raw);
                    if(!packed.empty()) {
                        projected.emplace(file, std::move(packed));
                        ++wireFixed;
                    }
                }
                if(wireFixed > 0) VrvLog("Native HUD: normalized %d oversized wire_*.dds icon(s) to ISDF/Scion bounds", wireFixed);
            }
            // VRV's own effects ride on never-built carriers a network game preloads.
            VrvLog("Native effect carriers: %d",ProjectPreloadCarriers(projected));
            projected.emplace("vrv_runtime_preload.list",ProjectPreloadList(projected));
        } else for(const auto& line:Lines(ReadResource("vrv_runtime.list"))) {
            const auto recipeName=Trim(line);
            if(recipeName.empty()) continue;
            if(!SafeName(recipeName,".vrvpatch") || projected.size()>=4096) throw std::runtime_error("invalid runtime manifest");
            const auto recipe=ReadResource(recipeName), source=RecipeSource(recipe);
            auto output=ProjectOdf(ReadResource(source),recipe);
            total+=output.size();
            if(total>64*1024*1024) throw std::runtime_error("runtime bundle too large");
            if(!projected.emplace(source,std::move(output)).second) throw std::runtime_error("duplicate runtime source");
        }
        if(ProjectServicePods(sourceOdfs,projected)) {
            // The requested stock recording, independently of the player's
            // optional sound pack. Only Service Pods refer to this alias.
            const auto podWavePath=ModulePath(nullptr).parent_path()/L"bz2r_res"/L"datapak"/L"audio"/L"weapon.wav";
            std::string bytes;
            if(!vrv::projcache::detail::ReadAllFile(podWavePath,bytes) ||
               bytes.size()<12 || bytes.size()>MaxFileBytes || bytes.substr(0,4)!="RIFF" || bytes.substr(8,4)!="WAVE")
                throw std::runtime_error("stock Service Pod pickup recording unavailable");
            trackExtBytes(podWavePath,bytes);
            projected["vrv_servicepod_pickup.wav"]=std::move(bytes);
        }
        const auto radio=ProjectRadio(projected,ReadRadioResource("vrv_quiet.wav"),ReadRadioResource);
        for(const auto& file:radio) if(!projected.emplace(file).second) throw std::runtime_error("radio resource collision");
        // The classic destruction passage's copy of the installed sound, with
        // room above it for its Doppler rise (ClassicWrecks.h, T-519).
        ProjectClassicPassage(projected,ReadRadioResource);
        lap("radio");
        // Craft deaths: ship bits that bounce like confetti, a harder kick (RuntimeFx.h).
        const auto deaths=ProjectDeathFx([&](const std::string& name) {
            if(!DoesFileExist(name.c_str())) { trackVfsBytes(name,false,{}); return std::string(); }
            return ReadResource(name);
        });
        for(const auto& file:deaths) if(!projected.emplace(file).second) throw std::runtime_error("death effect collision");
        VrvLog("Native death effects: %d explosion(s) with bouncing ship bits",static_cast<int>(deaths.size()));
        // BZ2 Effects (VRV Extras): Battlezone II's own sections and textures, from the
        // player's own BZ2 (Bz2ClassicHost.h, T-663, P1-03). The weapon effects below leave those files alone.
        if(!sourceOdfs.empty()) {
            try {
                vrv::bz2classic::Project(sourceOdfs,projected,bz2Resolved?&bz2Source:nullptr,bz2Resolved?&bz2Evidence:nullptr);
            } catch(const std::exception& error) {
                depTrackingComplete=false;
                depTrackingFailReason="bz2_project_exception";
                VrvLog("BZ2 Effects: the game's own (%s)",error.what());
            }
            lap("bz2");
        }
        // Weapon effects nearer BZ2: bigger flashes, trails and hits, embers off craft (WeaponFx.h, T-661).
        if(!sourceOdfs.empty()) {
            bool weaponFx=true;
#ifdef VRV_TEST_HOOKS
            // Before/after captures from one test build (T-661).
            char off[8]="";size_t offSize=0;
            if(getenv_s(&offSize,off,sizeof(off),"VRV_WEAPON_FX_OFF")==0 && offSize>1) weaponFx=false;
#endif
            // Only looks: an ODF it cannot read leaves the game's own effects, never the rest of the projection.
            try {
                vrv::combatvisuals::ReadProfile();
                const auto visual=vrv::combatvisuals::Current();
                const auto chips=vrv::runtime::weaponfx::MissionChips(IsNetworkOn(),{visual.chips,visual.chipLife,visual.chipSize,visual.chipDensity,visual.chipLimit});
                std::vector<std::string> impacts;std::map<std::string,vrv::runtime::weaponfx::BlastInfo> blastInfo;
                const auto readFxOdf=[&](const std::string& name) {
                    if(!DoesFileExist(name.c_str())) { trackVfsBytes(name,false,{}); return std::string(); }
                    return ReadResource(name);
                };
                const int weapons=weaponFx ? vrv::runtime::weaponfx::ProjectWeaponFx(sourceOdfs,projected,
                    readFxOdf,&impacts,chips,&blastInfo) : 0;
                // T-842: each blast's weapon category for its decals; installed ODFs only, so on every peer the same.
                const int sources=vrv::runtime::weaponfx::ProjectDecalSources(sourceOdfs,projected,
                    readFxOdf,impacts,blastInfo);
                VrvLog("Native decal sources: %d explosion copie(s) and ordnance file(s) so a blast's decals follow its weapon category",sources);
                {
                    std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);
                    vrv::combatvisuals::state.impactNames.reserve(vrv::combatvisuals::state.impactNames.size()+impacts.size());
                    vrv::combatvisuals::state.impactNames.insert(vrv::combatvisuals::state.impactNames.end(),impacts.begin(),impacts.end());
                    std::sort(vrv::combatvisuals::state.impactNames.begin(),vrv::combatvisuals::state.impactNames.end());
                    vrv::combatvisuals::state.impactNames.erase(std::unique(vrv::combatvisuals::state.impactNames.begin(),
                        vrv::combatvisuals::state.impactNames.end()),vrv::combatvisuals::state.impactNames.end());
                    // T-832: each blast's strength, for its scorch mark.
                    auto& blasts=vrv::combatvisuals::state.blasts;blasts.clear();
                    for(const auto& blast:blastInfo)blasts[blast.first]={blast.second.damage,blast.second.radius,blast.second.mortar,blast.second.source};
                }
                VrvLog("Native impact chips: %s, %.1fs, %.0f%% size, %.0f%% density, %d per class",chips.on?"on":"off",chips.life,chips.size*100,chips.density*100,chips.limit);
                VrvLog("Native weapon effects: %d weapon, ordnance and explosion file(s)%s",weapons,weaponFx ? "" : " (off for a test)");
            } catch(const std::exception& error) {
                VrvLog("Native weapon effects: the game's own (%s)",error.what());
            }
            lap("weaponfx");
        }
        // Concurrent extractors (ParallelScrap.h, T-791): before the LOD pass,
        // which reads the same projected files back.
        if(!sourceOdfs.empty()) {
            const bool parallelWanted = ParallelScrapWanted();
            vrv::parallelscrap::SetEnabled(parallelWanted ? 1 : 0);
            if(parallelWanted) ProjectParallelScrap(sourceOdfs,projected);
            else VrvLog("Parallel extractors: off in the player's settings; the scrap bar keeps its sequence");
            lap("scrap");
        }
        // Coarser models for far objects (MeshLod.h, T-677, T-679, T-683).
        const bool lodStore=!sourceOdfs.empty() && PrepareLods(sourceOdfs,projected);
        lap("lod");
        // T-993 / T-995: Hadean AutoBuild lives on slot 11 (key F), leaving key 0
        // (buildItem10) native. Keep Hadean [FactoryClass] buildItem1..10 intact so
        // VRV Orders and AutoBuild see every factory unit.
        VrvLog("Hadean factory build items kept native (AutoBuild uses slot 11 F)");
        projected.emplace("bzgame_keys.cfg",ProjectKeys(ReadResource("bzgame_keys.cfg"),ReadResource("vrv_runtime_keys.cfg")));
        projected.emplace("vrv_nativejet_keys.cfg","// Native Jet bindings are selected by the local player's controls.\r\n");
        const auto commandSource=ReadResource("bzgame_command.cfg"), commandRows=ReadResource("vrv_runtime_command.cfg");
        const auto command=ProjectCommand(commandSource,commandRows);
        projected.emplace("bzgame_command.cfg",command);
        // The rows the mission puts on the HUD's own panel (EnsureWorkshopRuntimeUi),
        // where its rows sit elsewhere than the game's (BZ1 User Interface, T-496).
        const auto rows=CommandRows(commandSource,commandRows);
        if(rows!=commandRows) projected.emplace("vrv_runtime_command.cfg",rows);
        if(DoesFileExist("bzgame_base.cfg")) {
            auto satellite=SatelliteBaseButton(ReadResource("bzgame_base.cfg"));
            if(!satellite.empty())projected.emplace("vrv_satellite_button.cfg",std::move(satellite));
        }
        projected.emplace("bzescape.cfg",ProjectEscape(ReadResource("bzescape.cfg"),false));
        projected.emplace("bznopause.cfg",ProjectEscape(ReadResource("bznopause.cfg"),true));
        if(DoesFileExist("bzescape_play.cfg")) projected.emplace("bzescape_play.cfg",ProjectPlayPage(ReadResource("bzescape_play.cfg")));
        if(DoesFileExist("bznopause_game.cfg")) projected.emplace("bznopause_game.cfg",ProjectNoPauseGame(ReadResource("bznopause_game.cfg")));
        if(DoesFileExist("bzescape_load.cfg")) projected.emplace("bzescape_load.cfg",ProjectEscapeLoad(ReadResource("bzescape_load.cfg")));
        // The jet's and shield's bands along the hull and ammo gauge
        // (GaugeHud.h) and the target's bars along its camera view, for this
        // window and the player's view settings (TargetHud.h), at the HUD
        // scale the game started with.
        {
            int width=0,height=0;
            GameClientSize(width,height);
            const auto settings=CurrentTargetView();
            const auto view=vrv::hud::TargetViewRect(settings,width,height);
            // The bars follow the view later from here (FollowTargetView).
            projected.emplace(kTARGET_MOUNT,MountText("// VRV: written again to mount the target bars' later files (WorkshopBootstrap FollowTargetView)."));
            // The settings pages of Ctrl+. and their preview's groups (GamePrefs.h).
            projected.emplace(kPREFS_MOUNT,MountText("// VRV: written again with the settings pages' preview groups (GamePrefsHost.cpp).",kPREFS_MOUNT_BYTES));
            projected.emplace(vrv::gameprefs::kPANEL_FILE,vrv::gameprefs::PanelCfg({},{},vrv::fonttool::OwnFont()));
            projected.emplace("vrv_announcer.cfg",vrv::announcer::PanelConfig());
            projected.emplace("vrv_fonttool.cfg",vrv::fonttool::PanelConfig());
            projected.emplace("vrv_killfeed.cfg",vrv::killfeed::PanelConfig());
            projected.emplace("vrv_hiteditor.cfg",vrv::hitmarker::EditorPanelConfig());
            targetBars.built=targetBars.seen=settings;
            const int step=IFace_GetInteger("options.graphics.gameuiscale");
            const float launch=LaunchHudScale();
            const float scale=RuntimeHudScale();
            // The bands by the HUD's own hull and ammo bars where it has them
            // (BZ1 User Interface, T-496), else by the game's ring.
            vrv::hud::GaugeBars bars{};
            const std::string weapon=DoesFileExist("bzgame_weapon.cfg")?ReadResource("bzgame_weapon.cfg"):std::string();
            const bool ownBars=!weapon.empty() && vrv::hud::StatusBars(weapon,bars);
            // T-1013: the weapon panel gets one row taller, so the four weapon
            // rows rise and the Portable Service Pod row takes the free strip
            // at its bottom; the craft wireframe above the panel rises with it
            // (GaugeHud.h GrowWeaponPanel, PspHudFiles).
            vrv::hud::WeaponPanelRow psp{};
            if(!weapon.empty()) {
                const std::string grown=vrv::hud::GrowWeaponPanel(weapon);
                if(grown!=weapon) projected.emplace("bzgame_weapon.cfg",grown);
                vrv::hud::WeaponPanelRect(grown,psp);
            }
            for(auto& file:vrv::hud::GaugeHudFiles(scale,ownBars?&bars:nullptr)) projected.emplace(std::move(file));
            for(auto& file:vrv::hud::PspHudFiles(scale,psp)) projected.emplace(std::move(file));
            VrvLog("Native HUD: the Portable Service Pod row on the weapon panel (%d x %d at %d, %d)",psp.w,vrv::hud::kPSP_ROW_H,psp.x,psp.y);
            for(auto& file:vrv::hud::TargetHudFiles(view,height,scale)) projected.emplace(std::move(file));
            // T-1017: project the mortar elevation ladder directly into the mission
            // runtime stream so MortarLadder::Deploy never fails on addon mount timing.
            projected.emplace(vrv::mortarladder::kCfg,vrv::mortarladder::MarkCfg(scale));
            projected.emplace(vrv::mortarladder::kMarkImage,vrv::mortarladder::MarkTga());
            VrvLog("Native HUD: jet and shield bands %s, target view at %d %d, %d x %d, in a %d x %d window; UI scale %.2f (launch.ini %.2f, gameuiscale %d)",
                ownBars?"by the HUD's own bars":"by the game's ring",view.x,view.y,view.w,view.h,width,height,scale,launch,step);
        }
        vrv::uistyle::ProjectFiles(projected,DoesFileExist("vrv_ui_files.list")?ReadResource("vrv_ui_files.list"):std::string(),
            [&](const std::string& name){
                auto raw=ReadBinaryResource(name,vrv::runtime::MaxFileBytes);
                if(!raw.empty() && raw.back()=='\0') raw.pop_back();
                return raw;
            },
            extrasBytesNow);
        const auto unitIconAliases=vrv::uistyle::ProjectUnitIconAliases(projected,
            [&](const std::string& name){
                const bool ex=DoesFileExist(name.c_str())!=0;
                if(!ex) trackVfsBytes(name,false,{});
                else trackVfs(name);
                return ex;
            },
            [&](const std::string& name){return ReadBinaryResource(name,1024U*1024U);});
        if(unitIconAliases) VrvLog("Native HUD: %zu missing unit icons aliased from installed textures",unitIconAliases);
        projected.emplace("vrv_runtime_probe.odf","[VRV]\r\nvalue = 719\r\n");
        lap("ui");
        auto layouts=plans.valid()?plans.get():projectPlans();
        for(auto& file:layouts) {
            projected.emplace(file.first,std::move(file.second));
            // AIP Lua callbacks are keyed by the exact AIP basename.
            const auto split=file.first.find('_',9);
            const auto source=file.first.substr(split+1);
            const auto sourceLua=source.substr(0,source.size()-4)+".lua";
            if(DoesFileExist(sourceLua.c_str()))
                projected.emplace(file.first.substr(0,file.first.size()-4)+".lua",ReadResource(sourceLua));
            else
                trackVfsBytes(sourceLua,false,{});
        }
        lap("AIP wait/aliases");
        VrvLog("Native base layout: %d projected AIP variants",static_cast<int>(layouts.size()));
        // Stage fresh shadow ODFs for any Weapon/Ordnance/Explosion already loaded during
        // LoadObjects (before vrv_runtime mounts) so minigun and other preloaded weapons
        // receive VRV/BZ2 particles and trails instead of stale stock caches.
        const auto refreshPlan=vrv::weaponrefresh::PrepareLive(projected);
        if(!refreshPlan.extraBlasts.empty()) {
            std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);
            auto& names=vrv::combatvisuals::state.impactNames;
            auto& blasts=vrv::combatvisuals::state.blasts;
            for(const auto& item:refreshPlan.extraBlasts) {
                names.push_back(item.first);
                const auto src=blasts.find(item.second);
                if(src!=blasts.end()) blasts[item.first]=src->second;
            }
            std::sort(names.begin(),names.end());
            names.erase(std::unique(names.begin(),names.end()),names.end());
        }
        // Read every original before mounting output. Refreshing the same game
        // session can never read back its own silenced ODFs as source data.
        total=0;
        // Installed AIP projections add about 49 MB to the existing bounded
        // AI/audio/UI bundle. Keep an explicit aggregate cap for both parts.
        for(const auto& file:projected) { total+=file.second.size(); if(total>128*1024*1024) throw std::runtime_error("runtime bundle too large"); }
        const size_t projectedCount=projected.size();
        // P1-04: Partition by std::move (eliminating ~96.7 MB duplicate heap copy on x86!).
        std::map<std::string,std::string> cacheableFiles;
        std::map<std::string,std::string> overlayFiles;
        for(auto& file : projected) {
            if(file.first == "vrv_nativejet_keys.cfg" || file.first == kTARGET_MOUNT ||
               file.first == kPREFS_MOUNT || file.first.compare(0,7,"vrvrfx_") == 0) {
                overlayFiles.emplace(file.first, std::move(file.second));
            } else {
                cacheableFiles.emplace(file.first, std::move(file.second));
            }
        }
        projected.clear();
        std::vector<std::string> radioPurgeNames;
        for(const auto& file : radio) {
            if(file.first.compare(0,10,"vrv_voice_") != 0) radioPurgeNames.push_back(file.first);
        }
        std::vector<std::string> cachedImpacts;
        std::vector<vrv::projcache::CachedBlast> cachedBlasts;
        {
            std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);
            // P1-06: Strip mission-specific vrvrfx_* shadow names from BOTH
            // cachedImpacts and cachedBlasts so warm hits never inherit stale
            // preloaded shadow names from another map.
            for(const auto& imp : vrv::combatvisuals::state.impactNames) {
                if(imp.compare(0,7,"vrvrfx_") == 0) continue;
                cachedImpacts.push_back(imp);
            }
            for(const auto& kv : vrv::combatvisuals::state.blasts) {
                if(kv.first.compare(0,7,"vrvrfx_") == 0) continue;
                cachedBlasts.push_back({kv.first, kv.second.damage, kv.second.radius, kv.second.mortar, kv.second.source});
            }
        }
        // Track external dependencies for LodCache and active BZ2 Classic PAKs (P0-03 / P1-06).
        if(lodStore && depTrackingComplete) {
            const auto lodDir=std::filesystem::path(profileRoot)/L"LodCache";
            trackExt(lodDir/L"lods.list");
            std::error_code lodEc;
            for(std::filesystem::directory_iterator lit(lodDir,lodEc), lend; !lodEc && lit!=lend; lit.increment(lodEc)) {
                if(lit->is_regular_file(lodEc) && Lower(lit->path().extension().u8string())==".msh") {
                    trackExt(lit->path());
                }
            }
            if(lodEc) { depTrackingComplete=false; depTrackingFailReason="lodcache_enum_failed"; }
        }
        if(classicFxActive && depTrackingComplete) {
            if(!bz2Resolved || !bz2Evidence.coverageComplete) {
                depTrackingComplete=false;
                depTrackingFailReason="bz2_coverage_incomplete";
                VrvLog("Native runtime cache: BZ2 effective dependency coverage incomplete (%s); bypassing cache publish",
                    bz2Evidence.incompleteReason.empty()?"unresolved":bz2Evidence.incompleteReason.c_str());
            } else {
                for(const auto& pakPath : bz2Evidence.trackedCandidatePaks) trackExt(pakPath);
                for(const auto& loosePath : bz2Evidence.consumedLooseFiles) trackExt(loosePath);
            }
        }
        std::vector<vrv::projcache::VfsDep> vfsDepList;
        std::vector<vrv::projcache::ExtDep> extDepList;
        if(depTrackingComplete) {
            vfsDepList.reserve(trackedVfs.size());
            for(auto& kv : trackedVfs) vfsDepList.push_back(std::move(kv.second));
            extDepList.reserve(trackedExt.size());
            for(auto& kv : trackedExt) extDepList.push_back(std::move(kv.second));
        }

        const auto collected=RuntimeSession::Collect(runtimeRoot);
        if(collected) VrvLog("Native runtime cache: %d abandoned sessions removed",static_cast<int>(collected));

        auto published=(cacheEnabled && depTrackingComplete)
            ? vrv::projcache::Publish(runtimeRoot,depKey,cacheableFiles,radioPurgeNames,cachedImpacts,cachedBlasts,lodStore,vfsDepList,extDepList)
            : vrv::projcache::PublishStats{};
        std::string extraCacheMount;
        if(published.ok) {
            std::vector<std::string> overlayOutputs;
            for(const auto& file : overlayFiles) overlayOutputs.push_back(file.first);
            pendingSession=std::make_unique<RuntimeSession>(runtimeRoot,overlayOutputs);
            StageRuntimeFiles(*pendingSession,overlayFiles,[](const auto& path,const auto& data) {WriteFile(path,data);});
            extraCacheMount = "AddDirRecurse(\"@mydocsdir\\Runtime\\" + std::string(vrv::projcache::kCacheFolderAscii) + "\\" + published.folderAscii + "\"); ";
            VrvLog("Native runtime cache: MISS (%s) -> published %zu files (%.1f MB, %zu VFS + %zu ext deps)",
                cacheHit.missReason, published.writtenFiles, published.writtenBytes/1048576.0,
                vfsDepList.size(), extDepList.size());
        } else {
            const char* pubReason = (!cacheEnabled || !depTrackingComplete)
                ? (depTrackingFailReason.empty() ? "dep_tracking_incomplete" : depTrackingFailReason.c_str())
                : ((published.errorReason && published.errorReason[0]) ? published.errorReason : "unknown_publish_failure");
            VrvLog("Native runtime cache: MISS (%s) -> publish bypassed/failed (%s); using ephemeral session",
                cacheHit.missReason, pubReason);
            // Merge overlayFiles back into cacheableFiles by move (zero duplicate heap copy).
            for(auto& kv : overlayFiles) cacheableFiles.emplace(kv.first, std::move(kv.second));
            overlayFiles.clear();
            std::vector<std::string> outputs;
            outputs.reserve(cacheableFiles.size());
            for(const auto& file:cacheableFiles) outputs.push_back(file.first);
            pendingSession=std::make_unique<RuntimeSession>(runtimeRoot,outputs);
            StageRuntimeFiles(*pendingSession,cacheableFiles,[](const auto& path,const auto& data) {WriteFile(path,data);});
        }
        const auto& session=pendingSession->Path();
        lap("write");
        const std::uint64_t tColdMount0=vrv::projcache::detail::SteadyNowUs();
        const auto leafAscii=session.filename().string();
        const auto configName=leafAscii+".cfg";
        // The engine opens every font's file again when the display changes, which it
        // does at the end of each mission load. A file the active stream cannot see leaves
        // that font without its atlas and all its text solid blocks (T-691). A start of the
        // game has the player's fonts in vrv_map_ready; after Apply + Restart only
        // Runtime\Colours\Fonts has them, so the mission's stream lists that folder.
        // Every name is there before this mount: a font the player picks in this
        // mission loads at once (T-694, FontTool.h ReserveNames).
        if(!vrv::fonts::ReserveNames(runtimeRoot/vrv::gameprefs::kCOLOUR_FOLDER/vrv::fonts::kFOLDER)) VrvLog("Fonts: not every font name could be reserved");
        WriteFile(runtimeRoot/configName,"ConfigureFileSystem() { ConfigureStream(\"vrv_runtime\") { AddDirRecurse(\"@mydocsdir\\Runtime\\"+leafAscii+"\"); "+
            extraCacheMount+
            "AddDirRecurse(\"@mydocsdir\\Runtime\\Colours\\Fonts\"); "+
            std::string(lodStore?"AddDirRecurse(\"@mydocsdir\\LodCache\"); ":"")+"AddStream(\"base\"); } SetActiveStream(\"vrv_runtime\"); }");
        // IFace_Exec accepts resource names, not arbitrary absolute paths.
        // The loader indexes only Runtime's config files, never old sessions.
        IFace_Exec("vrv_runtime_loader.cfg");
        if(!DoesFileExist(configName.c_str())) throw std::runtime_error("runtime config not indexed");
        IFace_Exec(configName.c_str());
        bool valid=false;
        if(OpenODF("vrv_runtime_probe.odf")) {
            int value=0;
            valid=GetODFInt("vrv_runtime_probe.odf","VRV","value",&value,0) && value==719;
            CloseODF("vrv_runtime_probe.odf");
        }
        if(!valid) { IFace_Exec("vrv_runtime_source.cfg"); throw std::runtime_error("runtime mount could not be verified"); }
        const std::uint64_t coldMountUs=vrv::projcache::detail::SteadyNowUs()-tColdMount0;
        const std::uint64_t tColdWpnRef0=vrv::projcache::detail::SteadyNowUs();
        const auto refreshed=vrv::weaponrefresh::ApplyLive(refreshPlan);
        if(refreshed.ordnances || refreshed.explosions || refreshed.weapons)
            VrvLog("Native weapon refresh: %d ordnance, %d explosion, %d weapon preloaded class(es)",
                refreshed.ordnances,refreshed.explosions,refreshed.weapons);
        const std::uint64_t coldWpnRefUs=vrv::projcache::detail::SteadyNowUs()-tColdWpnRef0;
        const std::uint64_t tColdAudio0=vrv::projcache::detail::SteadyNowUs();
        for(const auto& file:radio) if(file.first.compare(0,10,"vrv_voice_")!=0) {
            PurgeAudioMessage(file.first.c_str());
            PreloadAudioMessage(file.first.c_str());
        }
        const std::uint64_t coldAudioUs=vrv::projcache::detail::SteadyNowUs()-tColdAudio0;
        VrvLog("Native runtime radio: %d quiet resources and preserved player voices",static_cast<int>(radio.size()/2));
        lap("mount");
        VrvLog("Native runtime data: %d originals projected and mounted",static_cast<int>(projectedCount));
        const std::uint64_t tColdPreload0=vrv::projcache::detail::SteadyNowUs();
        PreloadAssets();
        const std::uint64_t coldPreloadUs=vrv::projcache::detail::SteadyNowUs()-tColdPreload0;
        lap("preload");
        VrvLog("Native runtime timing (ms): %s; coldStages(ms): rootEnum=%.1f srcHash=%.1f arcHash=%.1f critVfs=%.1f mount=%.1f wpnRef=%.1f audio=%.1f preload=%.1f; total %llu (%.1f MB written)",
            timing.c_str(),
            rootFp.rootEnumUs / 1000.0, rootFp.sourceContentHashUs / 1000.0, rootFp.archiveHashUs / 1000.0,
            criticalVfsProbeUs / 1000.0, coldMountUs / 1000.0, coldWpnRefUs / 1000.0,
            coldAudioUs / 1000.0, coldPreloadUs / 1000.0,
            GetTickCount64()-started,total/1048576.0);
        pendingSession->RetainFiles();
        activeRuntimeSession=std::move(pendingSession);
        if(published.ok) activeCacheLease=std::move(published.lease);
        runtimeUiPending=true;
        return true;
    } catch(const std::exception& error) {
        if(DoesFileExist("vrv_runtime_source.cfg")) IFace_Exec("vrv_runtime_source.cfg");
        else if(pendingSession) pendingSession->RetainFiles();
        pendingSession.reset();
        VrvLog("Native runtime data unavailable: %s",error.what());
        return false;
    }
}

// The HUD's colours for the next mission (GamePrefs.h kCOLOUR_STREAM): a
// restart does not pass the main menu, whose Options screen makes the same
// stream (WriteShellOptions). Only while there are colours of the player's.
static void MountColours()
{
    const auto profile=vrv::profile::Folder();
    if(profile.empty() || !DoesFileExist("vrv_runtime_loader.cfg")) return;
    const auto runtime=std::filesystem::path(profile)/L"Runtime";
    std::error_code error;
    if(!std::filesystem::exists(runtime/vrv::gameprefs::kCOLOUR_FOLDER/L"bzgame_init.cfg",error)) return;
    try {
        // The same text every time, and WriteFile refuses a file already there:
        // kept from the last mission's end, made again only when it differs.
        const auto stream=runtime/L"vrv_colours.cfg";
        std::string old;
        {
            std::ifstream in(stream,std::ios::binary);
            if(in) old.assign(std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>());
        }
        if(old!=vrv::gameprefs::kCOLOUR_STREAM) {
            std::filesystem::remove(stream,error);
            WriteFile(stream,vrv::gameprefs::kCOLOUR_STREAM);
        }
        // The loader indexes Runtime's config files over the game's.
        IFace_Exec("vrv_runtime_loader.cfg");
        if(!DoesFileExist("vrv_colours.cfg")) throw std::runtime_error("colour stream config not indexed");
        IFace_Exec("vrv_colours.cfg");
        VrvLog("HUD colours: the next mission reads the player's (Runtime\\Colours)");
    } catch(const std::exception& failed) {VrvLog("HUD colours: the next mission has the game's own (%s)",failed.what());}
    // The Font Tool's role lines (FontTool.h) only for the files this mount
    // indexed: a font file the engine cannot find aborts the game.
    try {
        const auto colours=runtime/vrv::gameprefs::kCOLOUR_FOLDER;
        const auto applied=vrv::fonts::ReadApplied(colours/vrv::fonts::kFOLDER);
        const auto roles=vrv::fonts::Resolvable(applied,[](const std::string& name){return DoesFileExist(name.c_str())!=0;});
        if(vrv::fonts::ReprojectFolder(colours,roles)) VrvLog("Fonts: the next mission's font lines made again (%d of the applied roles indexed)",
            static_cast<int>(std::count(std::begin(roles.on),std::end(roles.on),true)));
    } catch(const std::exception& failed) {VrvLog("Fonts: the font lines were not made again (%s)",failed.what());}
}

void ReleaseWorkshopRuntimeData()
{
    runtimeUiPending=false;
    if(GetCurWorld()==0)vrv::hitmarker::Release();
    if(!activeRuntimeSession) return;
    vrv::crosshair::ReleasePreview();
    DropHitmarker();
    DropKillfeed();
    DropDamageDirection();
    DropAvionics();
    DropFontTool();
    DropTargetBars();
    IFace_Deactivate("VrvEscapeRouter");
    // Map Creator's My maps with what this mission saved (MyMaps.h): the menu
    // after it lists a map the editor saved just now.
    try {
        int rows=0;
        RefreshSessions({{vrv::mymaps::kLIST,vrv::mymaps::Publish(&rows)}});
        VrvLog("Map Creator: My maps lists %d saved maps",rows);
    } catch(const std::exception& error) {VrvLog("Map Creator: My maps not listed: %s",error.what());}
    if(DoesFileExist("vrv_runtime_source.cfg")) {
        IFace_Exec("vrv_runtime_source.cfg");
        activeRuntimeSession->RemoveFilesOnRelease();
        activeCacheLease.Release();
        MountColours();
    } else {
        // The VFS may still index these files. Leave a recoverable generation
        // rather than deleting beneath the next mission's early resource load.
        activeRuntimeSession->RetainFiles();
        VrvLog("Native runtime release: source config missing; files retained for recovery");
    }
    activeRuntimeSession.reset();
}

static void LogInputBindings(const char *stage)
{
    if(!DoesFileExist("vrv_input_trace.enable.txt")) return;
    for(const char* action:{"menu_action","menu_cancel","mode_select_1","mode_select_2",
                            "mode_select_3","mode_select_4","mode_select_5","mode_select_6",
                            "mode_select_7","mode_select_8","mode_select_9","mode_select_10"}) {
        char variable[80],value[64]="";
        sprintf_s(variable,"inputbind.%s.value1",action);
        IFace_GetString(variable,value,sizeof(value));
        VrvLog("Input binding %s %s: '%s'",stage,action,value);
    }
}

bool BindNativeJetKeys(int first,int second)
{
    if(!activeRuntimeSession) return false;
    const auto engine=GetModuleHandleW(nullptr);
    if(!vrv::physics::JetBindingsReader(engine)) return false;
    const auto one=vrv::jet::KeyToken(first),two=vrv::jet::KeyToken(second);
    if((first && one.empty()) || (second && two.empty())) return false;
    const auto path=activeRuntimeSession->Path()/L"vrv_nativejet_keys.cfg";
    static std::filesystem::path boundPath;
    static int boundFirst=-1,boundSecond=-1;
    if(boundPath==path && boundFirst==first && boundSecond==second) return true;
    // Recover E Jump from the previous candidate's erroneous Jet remapping.
    // Jet itself now travels in its own native input bit; Alt is never bound
    // to Jump or Special. The owner explicitly requires E as ordinary Jump.
    const std::string text="BindDiscrete(\"jump\",\"E\");\r\n";
    try {
        // This leaf was already declared and created by our live session;
        // it is closed again before the engine executes it.
        RewriteOwnedFile(path,text);
        IFace_ConsoleCmd("inputbind.jump.clear");
        if(!vrv::physics::LoadJetBindings(engine,"vrv_nativejet_keys.cfg"))
            throw std::runtime_error("native input config reader rejected binding file");
        boundPath=path;boundFirst=first;boundSecond=second;
        VrvLog("Native jet keys: %s / %s",one.c_str(),two.c_str());
        LogInputBindings("after Jet");
        return true;
    } catch(const std::exception& error) {VrvLog("Native jet keys unavailable: %s",error.what());return false;}
}

void EnsureWorkshopRuntimeUi()
{
    // T-854: a pilot reload can mute every world sound again (ClassicAudioHost.h).
    vrv::classic_audio::KeepSpatialGain();
    if(!runtimeUiPending) return;
    const ULONGLONG uiStarted=GetTickCount64();
    runtimeUiPending=false;
    const char* escape=IsNetworkOn()?"bznopause.cfg":"bzescape.cfg";
    const char* files[]={"vrv_runtime_command.cfg",escape,"vrv_runtime_keys.cfg"};
    // Check all inputs before executing any; IFace_Exec aborts on a missing file.
    for(const auto* file:files) {
        if(!DoesFileExist(file)) {
            VrvLog("Native runtime UI unavailable: missing %s",file);
            return;
        }
    }
    // The HUD was initialized before BuildMission. Preserve the engine-owned
    // command controls and load only independent VRV additions.
    // These controls belong to different scale domains. Loading the escape
    // screen at HUD scale clips its columns and bottom controls on widescreen.
    IFace_ExecScaled(files[0],false);
    IFace_ExecScaled(files[1],true);
    IFace_Exec(files[2]);
    // The marker is for isolated input diagnosis; this changes no binding.
    LogInputBindings("after UI");
    // Every added row: a root loaded here reads as active but is not drawn
    // until an Activate call, and the panel activates only inactive rows.
    for(const auto* name:{"VrvCommand4","VrvCommand5Medic","VrvCommand6","VrvCommand6Turret","VrvCommand6Medic","VrvCommand6Scavenger","VrvCommand6Apc","VrvCommand6Scout","VrvCommand8Pickup","VrvCommand7Repair",
                         "VrvCommand7","VrvCommand7Medic","VrvCommand8","VrvCommand9","VrvCommand9On","VrvCommand0Pod","VrvCommand0PodOn","VrvCommand0Off","VrvCommand0On","VrvCommandFOff","VrvCommandFOn",
                         "VrvEscapeAces","VrvEscapeGraphic","VrvEscapeOrders","VrvEscapeHeal","VrvEscapeScreen","VrvEscapeJet","VrvEscapeKeys","VrvEscapeCrosshair","VrvEscapeExtras","VrvEscapeNetwork","VrvEscapeHover"}) IFace_Deactivate(name);
    if(DoesFileExist("vrv_satellite_button.cfg")) {
        IFace_ExecScaled("vrv_satellite_button.cfg",false);
        IFace_Deactivate("|VrvSatellite");
    }
    // The Alt jet's HUD by the hull and ammo gauge, at HUD scale like the
    // command panel; UnitOrders::JetHud shows it in local games.
    if(DoesFileExist("vrv_jet_hud.cfg")) {
        IFace_ExecScaled("vrv_jet_hud.cfg",false);
        IFace_Deactivate("VrvJetHud");
        IFace_SetInteger("vrv.jet.hud",1);
    }
    // The shield's HUD (UnitOrders::ShieldHud): the player's band along the
    // hull gauge at HUD scale, and the target's bars along its camera view
    // (TargetHud.h), at HUD scale too (loaded unscaled it never showed).
    if(DoesFileExist("vrv_shield_hud.cfg")) {
        IFace_ExecScaled("vrv_shield_hud.cfg",false);
        IFace_Deactivate("VrvShieldHud");
        if(DoesFileExist("vrv_target_hud.cfg")) {
            IFace_ExecScaled("vrv_target_hud.cfg",false);
            IFace_Deactivate("VrvTargetHud");
        }
        IFace_SetInteger("vrv.shield.hud",1);
    }
    if(DoesFileExist("vrv_untouchable_hud.cfg")) {
        IFace_ExecScaled("vrv_untouchable_hud.cfg",false);
        IFace_Deactivate("VrvUntouchableHud");
    }
    // The pocket service charges (PocketService.h, UnitOrders::PocketHud):
    // two discs by the gauge, at HUD scale.
    if(DoesFileExist("vrv_pocket_hud.cfg")) {
        IFace_ExecScaled("vrv_pocket_hud.cfg",false);
        IFace_Deactivate("VrvPocketHud");
    }
    IFace_ConsoleCmd("iface.activate VrvEscapeRouter");
    VrvLog("Native runtime UI: controls and bindings loaded (%llu ms)",GetTickCount64()-uiStarted);
}
