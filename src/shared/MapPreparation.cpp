// A VRV-owned startup mission prepares local map overlays before any playable
// mission's object reader runs. Subscribed map and terrain files stay read only.
#include <ScriptUtils.h>
#include "EngineMessages.h"
#include "EngineCrosshairSharp.h"
#include "HudSharpPrefs.h"
#include "EngineDyndataGuard.h"
#include "MenuKeys.h"
#include "LoadBar.h"
#include "EngineParallelScrap.h"
#include "EngineBuildFacing.h"
#include "OldMenuKeys.h"
#include "MapCompatibility.h"
#include "Chillzone.h"
#include "PreparationShell.h"
#include "SplashScreen.h"
#include "RuntimeData.h"
#include "ProfilePath.h"
#include "NewUserDefaults.h"
#include "RuntimeSources.h"
#include "RuntimeSession.h"
#include "SceneSaveAssets.h"
#include "VrvLog.h"
#include "BuildProvenance.h"
#include "AutoStart.h"
#include "GuideLinks.h"
#include "PlayRoll.h"
#include "PlayNowMenu.h"
#include "InstantMemory.h"
#include "GamePrefs.h"
#include "GaugeHud.h"
#include "CursorAsset.h"
#include "Extras.h"
#include "ClassicAudioHost.h"
#include "MapCreator.h"
#include "MapCreatorHost.h"
#include "EngineCheats.h"
#include "MyMapsHost.h"
#include "PortableMapHost.h"
#include <objbase.h>
#include <algorithm>
#include <fstream>
#include <future>
#include <iterator>
#include <memory>
#include <vector>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "ole32.lib")

MisnImport misnImport;
namespace {
MisnExport api{};
bool returned=false;
bool shellReady=false;
// vrv_trip.bzn: the menu's short trip (Trip below), not the startup preparation.
bool trip=false;
// A guide button's page, opened once the trip is over (OpenGuideLater).
const vrv::guides::Guide* pendingGuide=nullptr;
// Map Creator's new map, opened by the menu after the trip (MapOpenedLater).
bool pendingMap=false;
// Turns since the last abort request (Update asks again while the trip runs).
int abortTurns=0;
// Any other map naming this DLL: Map Creator maps made before the blank and
// its maps named Instant.dll (MapCreatorHost.h, a sandbox with VRV's core).
// No preparation, no return to the shell: the game runs with the editor.
bool editorHost=false;
bool editorHostShown=false;
std::unique_ptr<vrv::runtime::RuntimeSession> session;
const char moduleAnchor=0;
vrv::gameprefs::Groups menuPreviewGroups;
bool shellHudSharpPrimed=false;
int shellHudSharpSeen=1;
void SyncShellGraphicUi() {
    if(!IFace_IsActive("OptionPanel")) {
        shellHudSharpPrimed=false;
        if(IFace_IsActive("VrvShellGraphic")) IFace_Deactivate("|VrvShellGraphic");
        return;
    }
    const bool wantGraphic=IFace_IsActive("EscapeGraphic") && !IFace_IsActive("EscapeGraphic2") && !IFace_IsActive("EscapePlay");
    if((IFace_IsActive("VrvShellGraphic")!=0)!=wantGraphic) {
        if(wantGraphic) IFace_Activate("|VrvShellGraphic");
        else IFace_Deactivate("|VrvShellGraphic");
    }
    if(!shellHudSharpPrimed) {
        const int saved=vrv::hudsharp::LoadFromFolder(vrv::profile::Folder()).enabled!=0?1:0;
        IFace_SetInteger(vrv::hudsharp::kVAR,saved);
        shellHudSharpSeen=saved;
        shellHudSharpPrimed=true;
        vrv::crosshairsharp::adapter.SetHudSharp(saved!=0);
        return;
    }
    const int now=IFace_GetInteger(vrv::hudsharp::kVAR)!=0?1:0;
    if(now!=shellHudSharpSeen) {
        shellHudSharpSeen=now;
        vrv::crosshairsharp::adapter.SetHudSharp(now!=0);
        vrv::hudsharp::StoreToFolder(vrv::profile::Folder(),vrv::hudsharp::Settings{now});
        VrvLog("HUD/MapRadar/Menu filter (shell): %s",now?"pixel-sharp (POINT + snap)":"bilinear (native)");
    }
}
void PaintColourPreview() {
    SyncShellGraphicUi();
    if(!vrv::menukeys::PreviewVisible())return;
    using namespace vrv::gameprefs;
    if(IFace_GetInteger(kMENU_MADE)!=MenuMark())return;
    Values values;
    for(int i=0;i<kLINE_COUNT;++i)if(kLINES[i].target==kLOOK && !IsPreset(kLINES[i]))
        values[kLINES[i].key]=MenuValue(kLINES[i],IFace_GetInteger(MenuVar(i).c_str()));
    const int request=IFace_GetInteger(kMENU_PALETTE);
    if(request) {
        IFace_SetInteger(kMENU_PALETTE,0);
        const bool load=request>=kPALETTE_LOAD;const int slot=request-(load?kPALETTE_LOAD:kPALETTE_SAVE);
        const auto profile=vrv::profile::Folder();
        if(slot>=0 && slot<kPALETTE_SLOTS && !profile.empty()) {
            const auto path=std::filesystem::path(profile)/PaletteFile(slot);
            std::string status;
            if(load) {
                std::ifstream file(path,std::ios::binary);char bytes[4097];file.read(bytes,sizeof(bytes));Look saved;
                if(ReadPalette(std::string(bytes,static_cast<size_t>(file.gcount())),saved)) {
                    PutPalette(values,saved);
                    for(const char* key:kPALETTE_KEYS) {const int line=LineOf(key);IFace_SetInteger(MenuVar(line).c_str(),MenuInt(kLINES[line],ValueOf(values,line)));}
                    IFace_SetInteger(MenuVar(LineOf("colour.preset")).c_str(),PresetOf(saved));
                    status="Loaded palette slot "+std::to_string(slot+1);
                } else status="Slot "+std::to_string(slot+1)+" empty or invalid";
            } else {
                try {vrv::playnow::ReplaceFile(path,PaletteText(LookOf(values)));status="Saved palette slot "+std::to_string(slot+1);}
                catch(const std::exception&){status="Palette slot could not be saved";}
            }
            IFace_SetString(kMENU_PALETTE_STATUS,status.c_str());
        }
    }
    const auto look=LookOf(values);
    const auto argb=[](Rgba c){return 0xff000000U|(static_cast<unsigned>(c.r)<<16)|(static_cast<unsigned>(c.g)<<8)|static_cast<unsigned>(c.b);};
    for(int p=0;p<kPARTS;++p) {
        const auto& s=kSWATCHES[p];
        const auto fore=look.parts[p]?LookColour(menuPreviewGroups,look,s.fore,0,s.foreState):Find(menuPreviewGroups,s.fore,0,s.foreState);
        const auto back=look.parts[p] || (p==2 && look.parts[1])?LookColour(menuPreviewGroups,look,s.back,1,s.backState):Find(menuPreviewGroups,s.back,1,s.backState);
        vrv::menukeys::PaintPreview(p,argb(fore),argb(back));
    }
}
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
// The game's Object tool with VRV's objects in its lists (RuntimeData.h
// ProjectEditorObjects). Empty when a file is missing or the game's lists are
// not the expected ones: the editor then keeps the game's lists.
// T-712/SRC-613: the pool ODFs the editor made into the player's own
// resources are placed with the game's Object tool, so its Resources list
// (ObjectList5, beside the stock pools; T-837 - Building before) carries
// them from the next start. Only the editor's own names (Pool_) and
// names the list accepts (31 chars, ASCII). T-838: T-716's SoundLoop_ ODFs
// are no longer offered (sound points replace them); maps that hold one
// still load it from the same folder.
// T-836: the remembered Instant Action screen (InstantMemory.h) as this game
// can run it: a map it cannot find is dropped with the races. The profile's
// copy when it has one, else the item's placeholder.
std::string InstantValues() {
    std::string text;
    try {if(DoesFileExist(vrv::instantmemory::kFILE)) text=Resource(vrv::instantmemory::kFILE,64U*1024U);}
    catch(const std::exception& error) {VrvLog("Instant Action: remembered settings unreadable: %s",error.what());}
    return vrv::instantmemory::Sanitized(text,[](const std::string& map){return DoesFileExist(map.c_str());});
}
std::string GeneratedEditorObjects() {
    std::string lines;std::vector<std::string> names;
    const auto profile=vrv::profile::Folder();
    if(profile.empty()) return lines;
    const auto folder=std::filesystem::path(profile)/L"addon"/L"VRV Generated";
    std::error_code error;
    if(!std::filesystem::is_directory(folder,error)) return lines;
    for(std::filesystem::directory_iterator it(folder,error),end;!error && it!=end;it.increment(error)) {
        if(!it->is_regular_file(error)) continue;
        std::string name=it->path().filename().string();
        if(name.size()<5 || _stricmp(name.c_str()+name.size()-4,".odf")) continue;
        name.resize(name.size()-4);
        if(name.compare(0,5,"Pool_")) continue;
        if(name.size()>31) continue;
        bool safe=!name.empty();
        for(char c:name) if(!(c>='a' && c<='z') && !(c>='A' && c<='Z') && !(c>='0' && c<='9') && c!='_') safe=false;
        if(safe) names.push_back(name);
    }
    std::sort(names.begin(),names.end());
    for(const auto& name:names) {
        std::string label="VRV "+name;
        for(char& c:label) if(c=='_') c=' ';
        if(label.size()>48) label.resize(48);
        lines+="5|"+name+"|"+label+"\n";
    }
    return lines;
}
std::string EditorObjects() {
    if(!DoesFileExist("bzeditor_object1.cfg") || !DoesFileExist("vrv_editor_objects.txt")) return {};
    try {
        auto text=vrv::runtime::ProjectEditorObjects(Resource("bzeditor_object1.cfg"),Resource("vrv_editor_objects.txt")+GeneratedEditorObjects());
        VrvLog("Map preparation: Hadean, Cerberi and VSR objects added to the editor's Vehicle, Building and PowerUp lists");
        return text;
    } catch(const std::exception& error) {
        VrvLog("Map preparation: editor keeps the game's object lists (%s)",error.what());
        return {};
    }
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
    if(fallback) RuntimeSession::Collect(cache);
    // /fast, /mpi-fast (AutoStart.h): the menu built after this mission
    // starts the prepared game by itself, under the start's cover.
    static const auto start=vrv::autostart::Parse(GetCommandLineW());
    const bool fast=!trip && start!=vrv::autostart::Mode::None;
    if(fallback) projected.emplace(vrv::autostart::kENTRY,fast?vrv::autostart::Entry(vrv::autostart::Page::Start,start):
        vrv::autostart::Entry(trip?vrv::autostart::Page::MapReturn:vrv::autostart::Page::Main));
    if(fast && fallback) {
        VrvLog("Map preparation: %s requested on the command line",start==vrv::autostart::Mode::MpiNow?"/mpi-fast":"/fast");
        // The start uses the presets as the menu has them now.
        try {
            if(start==vrv::autostart::Mode::PlayNow && DoesFileExist("vrv_playnow_maps.txt") && vrv::playnow::MenuReady()) {
                const auto saved=vrv::playnow::Persist();
                projected["vrv_playnow_roll.cfg"]=vrv::playroll::RollFile(vrv::playnow::DrawNext(saved.play));
            }
        } catch(const std::exception& error) {VrvLog("Map preparation: /fast draws from the last roll (%s)",error.what());}
    }
    // Startup and menu/editor trips have no GamePrefsHost. They also select
    // base again, so project the persisted palette into this same overlay.
    // RefreshSessions below updates the first indexed copy on every return.
    if(fallback) {
        vrv::gameprefs::Values prefs;
        std::ifstream in(std::filesystem::path(folder)/L"VRV-prefs.txt",std::ios::binary);
        if(in) vrv::gameprefs::Parse(std::string(std::istreambuf_iterator<char>(in),{}),prefs);
        const auto sources=vrv::gameprefs::ColourSources([](const char* name) {
            return DoesFileExist(name)?Resource(name):std::string();
        });
        menuPreviewGroups.clear();
        const auto previewInit=sources.find("bzgame_init.cfg");
        if(previewInit!=sources.end()) {
            vrv::gameprefs::ParseGroups(previewInit->second,menuPreviewGroups);
            for(const auto& name:vrv::gameprefs::InitFiles(previewInit->second)) {
                const auto file=sources.find(name);if(file!=sources.end())vrv::gameprefs::ParseGroups(file->second,menuPreviewGroups);
            }
        }
        for(const char* name:{"bzgame_scrap.cfg","vrv_shell_colors.cfg"}) {
            const auto file=sources.find(name);if(file!=sources.end())vrv::gameprefs::ParseGroups(file->second,menuPreviewGroups);
        }
        vrv::menukeys::SetPreviewPaint(&PaintColourPreview);
        if(!trip) {
            float game[vrv::gameprefs::kLINE_COUNT],value[vrv::gameprefs::kLINE_COUNT];
            for(int i=0;i<vrv::gameprefs::kLINE_COUNT;++i){game[i]=vrv::gameprefs::kLINES[i].game;value[i]=vrv::gameprefs::ValueOf(prefs,i);}
            projected[vrv::gameprefs::kMENU_FILE]=vrv::gameprefs::MenuCfg(value,game,vrv::gameprefs::PresetOf(vrv::gameprefs::LookOf(prefs)));
        }
        const auto colours=std::filesystem::path(folder)/L"Runtime"/vrv::gameprefs::kCOLOUR_FOLDER;
        std::filesystem::create_directories(colours,error);
        if(error) throw std::runtime_error("cannot create colour runtime folder");
        // The Font Tool's fonts (FontTool.h): the roles whose files are all on
        // disk, copied into this session too so its lines always resolve.
        const auto fontFolder=colours/vrv::fonts::kFOLDER;
        const auto applied=vrv::fonts::ReadApplied(fontFolder);
        const auto fontFiles=vrv::fonts::AppliedFiles(fontFolder,applied.roles);
        const auto roles=vrv::fonts::Resolvable(applied,[&](const std::string& name){return fontFiles.count(name)!=0;});
        for(const auto& file:fontFiles) projected[file.first]=file.second;
        if(roles.Any()) VrvLog("Map preparation: the player's fonts for %d roles",static_cast<int>(std::count(std::begin(roles.on),std::end(roles.on),true)));
        auto colourFiles=vrv::gameprefs::ProjectColours(sources,vrv::gameprefs::LookOf(prefs),roles);
        // T-996: project VRV's default arrow cursor (white outline, HUD-theme
        // or custom interior fill, player's chosen size) before the shell opens
        // unless Basic Cursor is enabled in VRV Extras.
        {
            int extrasChoice[vrv::extras::kSWITCH_COUNT]={};
            std::ifstream extrasIn(std::filesystem::path(folder)/L"VRV-extras.txt",std::ios::binary);
            if(extrasIn) vrv::extras::Parse(std::string(std::istreambuf_iterator<char>(extrasIn),{}),extrasChoice);
            const int cursorSw=vrv::extras::SwitchOf("cursor");
            if(cursorSw<0 || extrasChoice[cursorSw]==0) {
                int xhPack=0, xhSize=vrv::crosshair::kSIZE_OWN, cursorSize=vrv::crosshair::kSIZE_OWN;
                vrv::crosshair::Tint xhTint[vrv::crosshair::kTINT_TARGETS];
                for(int t=0;t<vrv::crosshair::kTINT_TARGETS;++t) xhTint[t]=vrv::crosshair::DefaultTint(t);
                std::ifstream xhIn(std::filesystem::path(folder)/L"VRV-crosshair.txt",std::ios::binary);
                if(xhIn) vrv::crosshair::ParseSettings(std::string(std::istreambuf_iterator<char>(xhIn),{}),xhPack,xhSize,cursorSize,xhTint);
                const int cursorPx=vrv::crosshair::CursorPixels(cursorSize);
                if(DoesFileExist(vrv::crosshair::kDEFAULT_CURSOR_CUR)) {
                    vrv::crosshair::Picture curPic;
                    if(vrv::crosshair::DecodeCur(Resource(vrv::crosshair::kDEFAULT_CURSOR_CUR),cursorPx,curPic)) {
                        const auto look=vrv::gameprefs::PlayLook(prefs);
                        uint8_t tr=0,tg=112,tb=224,fr=200,fg=200,fb=200;
                        vrv::crosshair::ThemeCursorRgb(look.mode,look.hue,look.saturation,look.brightness,look.red,look.green,look.blue,tr,tg,tb);
                        vrv::crosshair::MaskFillRgb(xhTint[vrv::crosshair::kTINT_CURSOR],tr,tg,tb,fr,fg,fb);
                        vrv::crosshair::TintCursorMask(curPic,fr,fg,fb);
                        const std::string curName=vrv::crosshair::CursorDdsName(cursorPx);
                        const std::string curDds=vrv::crosshair::PictureDds(curPic);
                        colourFiles[curName]=curDds;
                        vrv::crosshair::PatchCursorConfig(colourFiles,cursorPx);
                        const auto xhDir=std::filesystem::path(folder)/L"addon"/vrv::crosshair::kFOLDER;
                        std::error_code curErr;
                        std::filesystem::create_directories(xhDir,curErr);
                        if(!curErr) {
                            std::filesystem::remove(xhDir/L"vrv_cursor.dds",curErr);
                            for(int z=1;z<=vrv::crosshair::kSIZE_COUNT;++z) {
                                const auto oldW=vrv::crosshair::CursorDdsNameW(vrv::crosshair::CursorPixels(z));
                                if(oldW!=vrv::crosshair::CursorDdsNameW(cursorPx)) std::filesystem::remove(xhDir/oldW,curErr);
                            }
                            vrv::playnow::ReplaceFile(xhDir/vrv::crosshair::CursorDdsNameW(cursorPx),curDds);
                        }
                    }
                }
            }
        }
        for(const auto& file:colourFiles) {
            // Options selects vrv_colours while the shell is built. Its
            // already indexed files must match the startup overlay too.
            vrv::playnow::ReplaceFile(colours/file.first,file.second);
            projected[file.first]=file.second;
        }
        // T-1013: the engine executes bzgame_weapon.cfg before BuildMission,
        // so grow WeaponPanel (and lift StatusIcon) in the startup/trip
        // overlay and Runtime\Colours as well as at mission start.
        if(DoesFileExist("bzgame_weapon.cfg")) {
            const std::string weapon=Resource("bzgame_weapon.cfg");
            const std::string grown=vrv::hud::GrowWeaponPanel(weapon);
            if(!grown.empty()) {
                const std::string styled=vrv::uistyle::Project(grown);
                vrv::playnow::ReplaceFile(colours/L"bzgame_weapon.cfg",styled);
                projected["bzgame_weapon.cfg"]=styled;
            }
        }
    }
    if(fallback) {
        std::ifstream extrasSettings(std::filesystem::path(folder)/L"VRV-extras.txt",std::ios::binary);
        vrv::uistyle::ProjectFiles(projected,DoesFileExist("vrv_ui_files.list")?Resource("vrv_ui_files.list"):std::string(),
            [](const std::string& name){return vrv::uistyle::ReadOptional(name,[](const char* file,char* bytes,size_t& count){return LoadFile(file,bytes,count);});},
            std::string(std::istreambuf_iterator<char>(extrasSettings),{}));
    } else {
        // The shell already owns the colours, fonts, cursor and wallpaper.
        // Only style the new CFGs shipped with the gameplay overlay.
        for(auto& file:projected)
            if(std::filesystem::path(file.first).extension()==".cfg") file.second=vrv::uistyle::Project(std::move(file.second));
    }
    std::vector<std::string> outputs;for(const auto& file:projected) outputs.push_back(file.first);
    auto pending=std::make_unique<RuntimeSession>(cache,outputs);
    StageRuntimeFiles(*pending,projected,Write);
    const auto config=pending->Path().filename().string()+".cfg";
    Write(cache/config,"ConfigureFileSystem() { ConfigureStream(\""+std::string(fallback?"vrv_map_overlay":"vrv_map_ready")+"\") { AddDirRecurse(\"@mydocsdir\\MapRuntime\\"+
        pending->Path().filename().string()+"\"); } SetActiveStream(\"base\"); }\n");
    IFace_Exec("vrv_map_loader.cfg");
    if(!DoesFileExist(config.c_str())) throw std::runtime_error("map mount configuration is not indexed (is "+cache.u8string()+" the game's @mydocsdir\\MapRuntime?)");
    IFace_Exec(config.c_str());pending->RetainFiles();session=std::move(pending);
    // A name this process mounted before opens that first copy, so the
    // earlier copies take the new text as well (PlayNowMenu.h).
    vrv::playnow::RefreshSessions(projected);
    shellReady=true;
}
// The menu's trip (vrv_trip.bzn, a second name of this mission): leaving the
// preset pages, their own starts and the map pool editor pass through here
// for two seconds. The presets as the player left them go to the profile,
// the next PLAY NOW game is drawn from them, and all of it is mounted in this
// process's private overlay, in front of the profile, so the menu has it at
// once (a profile file written after the game started is not in its file
// list until the next start). The main screen's PLAY NOW and MPI NOW start
// that roll without a trip. vrv.play.trip: 1 save, 2 PLAY NOW (an older
// menu), 3 MPI NOW, 4 Play Presets' PLAY NOW (the slot on screen, not the one
// "Use for PLAY NOW" chose), 5..10 the map pool editor (PlayNowMenu.h
// PoolTrip), which comes back to it, 11 Map Creator's Create (CreateMap),
// which opens the new map, 12 Map Creator's My maps (OpenMyMap), which
// opens a saved map, 100 and up a Map Creator guide button
// (GuideLinks.h), which comes back to Map Creator.
const int kTRIP_CREATE_MAP=11;
// Map Creator's new map (MapCreator.h) from the Start a map page's choices:
// kept in the profile's addon\VRV Maps\<name> for later starts, and mounted
// with the trip, so the menu after it opens the map at once. A name the game
// has already gets a number. Returns the map's file name.
std::string CreateMap(std::map<std::string,std::string>& projected) {
    using namespace vrv::mapcreator;
    Choice choice;
    choice.size=IFace_GetInteger("vrv.maps.size");
    choice.height=IFace_GetInteger("vrv.maps.height");
    choice.world=IFace_GetInteger("vrv.maps.world");
    choice.craft=IFace_GetInteger("vrv.maps.player");
    char wanted[64]={};
    IFace_GetString("vrv.maps.name",wanted,sizeof(wanted));
    const auto base=SafeName(wanted);
    const auto addon=std::filesystem::path(vrv::profile::Folder())/L"addon"/L"VRV Maps";
    if(vrv::profile::Folder().empty()) throw std::runtime_error("profile path unavailable");
    choice.name=base;
    for(int n=2;DoesFileExist((choice.name+".bzn").c_str()) || DoesFileExist((choice.name+".trn").c_str()) ||
        DoesFileExist((choice.name+".ter").c_str()) || std::filesystem::exists(addon/choice.name);++n) {
        if(n>99) throw std::runtime_error("no free name for "+base);
        choice.name=base.substr(0,20)+"_"+std::to_string(n);
    }
    const auto* world=kWORLDS[Clamp(choice.world,Count(kWORLDS))].source;
    if(!DoesFileExist(world)) throw std::runtime_error(std::string("world ")+world+" not installed");
    const std::string blank(kTEMPLATE);
    const auto files=Make(Resource(blank+".bzn"),Resource(blank+".ter"),Resource(blank+".sky"),Resource(world),choice);
    const auto folder=addon/choice.name;
    std::filesystem::create_directories(folder);
    for(const auto& file:{std::make_pair(".bzn",&files.bzn),std::make_pair(".trn",&files.trn),std::make_pair(".inf",&files.inf),
        std::make_pair(".ter",&files.ter),std::make_pair(".sky",&files.sky),std::make_pair(".vrvmeta",&files.meta)}) {
        Write(folder/(choice.name+file.first),*file.second);
        projected.emplace(choice.name+file.first,*file.second);
    }
    VrvLog("Map Creator: new map %s (%d m, ground %d m, %s, %s) in %s",choice.name.c_str(),kSIZES[Clamp(choice.size,Count(kSIZES))],
        kHEIGHTS[Clamp(choice.height,Count(kHEIGHTS))],kWORLDS[Clamp(choice.world,Count(kWORLDS))].label,
        kCRAFTS[Clamp(choice.craft,Count(kCRAFTS))].label,folder.u8string().c_str());
    return choice.name+".bzn";
}
// Map Creator's My maps (MyMaps.h, T-837): the row the player opened, from
// the table written with the list the menu showed. A map the game's file list
// holds by this name with the same .bzn launches as it is; one saved in this
// process (not in the list until the next start) or another file of the same
// name goes with its files into the trip's overlay first. The map then plays
// as an editing session (vrv.maps.edit, WorkshopBootstrap.cpp
// NoteMapCreatorStart). Returns the map's launch name.
std::string gTripListText;
std::string OpenMyMap(std::map<std::string,std::string>& projected,const std::string& table) {
    // The shell list's integer variable holds the selected row's 0-based
    // index (MyMaps.h RowFromSelection); every row below is 1-based.
    const int row=vrv::mymaps::RowFromSelection(IFace_GetInteger("vrv.maps.open"));
    const auto folder=vrv::profile::Folder();
    if(folder.empty()) throw std::runtime_error("profile path unavailable");
    // T-1010: the menu's list can be an older publish than the table this trip
    // reads, and then the row number alone opens another map. The list label
    // carries the map's stem, so the row is matched by stem when it can be.
    int pick=row;
    try {
        const std::string& list=gTripListText;
        const auto stem=vrv::mymaps::RowStem(list,row);
        const int byStem=vrv::mymaps::TableRowByStem(table,stem);
        if(byStem>0) pick=byStem;
    } catch(...) {}
    auto bzn=vrv::mymaps::Pick((std::filesystem::path(folder)/L"addon").wstring(),table,pick);
    if(bzn.empty() && pick!=row) bzn=vrv::mymaps::Pick((std::filesystem::path(folder)/L"addon").wstring(),table,row);
    if(bzn.empty()) throw std::runtime_error("row "+std::to_string(row)+" of My maps is no saved map now");
    const auto launch=vrv::mymaps::Launch(bzn);
    if(launch.empty()) throw std::runtime_error(std::filesystem::path(bzn).filename().u8string()+": the menu launches only names of letters, digits and _");
    std::error_code error;
    const auto size=std::filesystem::file_size(bzn,error);
    size_t indexed=0;
    if(DoesFileExist(launch.c_str())) LoadFile(launch.c_str(),nullptr,indexed);
    const bool known=!error && indexed!=0 && indexed==size;
    int carried=0;
    if(!known) for(const auto& file:vrv::mymaps::Siblings(bzn)) {
        std::ifstream in(std::filesystem::path(file.second),std::ios::binary);
        if(!in) throw std::runtime_error("cannot read "+std::filesystem::path(file.second).filename().u8string());
        projected[file.first]=std::string(std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>());
        ++carried;
    }
    // Map Creator's My maps switch (T-1009): editing (the default) loads the map
    // with no strategy, like /noscript; playing loads it as a game. MapPreparation
    // and AutoStart both carry the answer to the launched mission.
    const int edit=IFace_GetInteger("vrv.maps.editload")!=0?1:0;
    IFace_SetInteger("vrv.maps.edit",edit);
    VrvLog("Map Creator: My maps row %d, %s (%s, %s)",row,std::filesystem::path(bzn).u8string().c_str(),
        known?"in the game's file list":(std::to_string(carried)+" files carried into the trip's overlay").c_str(),
        edit?"editing, no strategy":"playing as a game");
    return launch;
}
// Map Creator's My maps Export button (MyMaps.h kEXPORT_TRIP): the row the
// player picked, from the table written with the list the menu showed. The
// native exporter (PortableMapHost.cpp) writes the package and the menu's
// status cfg; the menu comes back to Map Creator with the result lines.
std::wstring ExportMyMapPath(const std::string &table) {
    const int row=vrv::mymaps::RowFromSelection(IFace_GetInteger("vrv.maps.open"));
    const auto folder=vrv::profile::Folder();
    if(folder.empty()) throw std::runtime_error("profile path unavailable");
    int pick=row;
    try {
        const std::string& list=gTripListText;
        const auto stem=vrv::mymaps::RowStem(list,row);
        const int byStem=vrv::mymaps::TableRowByStem(table,stem);
        if(byStem>0) pick=byStem;
    } catch(...) {}
    auto bzn=vrv::mymaps::Pick((std::filesystem::path(folder)/L"addon").wstring(),table,pick);
    if(bzn.empty() && pick!=row) bzn=vrv::mymaps::Pick((std::filesystem::path(folder)/L"addon").wstring(),table,row);
    if(bzn.empty()) throw std::runtime_error("row "+std::to_string(row)+" of My maps is no saved map now");
    return bzn;
}
void ExportMyMap(std::map<std::string,std::string>& projected,const std::string& table) {
    vrv::portable::MenuExportResult result;
    try {
        const auto bzn=ExportMyMapPath(table);
        result=vrv::portable::ExportForMenu(bzn);
        VrvLog("Map Creator: My maps portable export %s: %s -> %s",std::filesystem::path(bzn).filename().u8string().c_str(),result.status.c_str(),result.output.c_str());
    } catch(const std::exception& error) {
        result.ok=false;result.status="FAILED";result.summary=error.what();
        VrvLog("Map Creator: My maps portable export FAILED: %s",error.what());
    }
    const std::string cfg=vrv::portable::ShellCfgForMenu(result);
    vrv::playnow::ReplaceFile(vrv::playnow::MenuFolder()/L"vrv_mymaps_export.cfg",cfg);
    projected.emplace("vrv_mymaps_export.cfg",cfg);
    projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::MapCreator));
}
void Trip() {
    std::map<std::string,std::string> projected;
    int mode=0;
    try {
        if(!vrv::playnow::MenuReady()) throw std::runtime_error("the menu's preset variables are absent");
        mode=IFace_GetInteger("vrv.play.trip");
        IFace_SetInteger("vrv.play.trip",0);
        // The rows as the menu showed them, before this trip lists the maps again.
        const std::string myMaps=mode==vrv::mymaps::kTRIP?vrv::mymaps::ReadTable():std::string();
        const std::string exportMaps=mode==vrv::mymaps::kEXPORT_TRIP?vrv::mymaps::ReadTable():std::string();
        gTripListText.clear();
        if(mode==vrv::mymaps::kTRIP || mode==vrv::mymaps::kEXPORT_TRIP) try {
            std::ifstream listIn(vrv::playnow::MenuFolder()/vrv::mymaps::kLIST,std::ios::binary);
            gTripListText.assign((std::istreambuf_iterator<char>(listIn)),std::istreambuf_iterator<char>());
        } catch(...) {}
        const auto saved=vrv::playnow::Persist();
        projected.emplace("vrv_play_values.cfg",saved.play);
        if(!saved.mpi.empty()) projected.emplace("vrv_mpi_values.cfg",saved.mpi);
        if(mode==3 && DoesFileExist("vrv_mpinow_roll.cfg")) {
            const int slot=std::clamp(IFace_GetInteger("vrv.mpi.default"),1,10);
            const auto prefix="vrv.mpi."+std::to_string(slot)+".";
            projected.emplace("vrv_mpinow_roll.cfg",vrv::runtime::ProjectMpiStatsRoll(Resource("vrv_mpinow_roll.cfg"),
                IFace_GetInteger((prefix+"doublehp").c_str()),IFace_GetInteger((prefix+"doubleammo").c_str()),
                IFace_GetInteger((prefix+"concurrentextractor").c_str())==1,
                IFace_GetInteger((prefix+"enhanceaiweapons").c_str())==1));
        }
        // Map Creator's My maps as the addon folder is now (MyMaps.h).
        try {projected.emplace(vrv::mymaps::kLIST,vrv::mymaps::Publish());}
        catch(const std::exception& error) {VrvLog("Map Creator: My maps not listed: %s",error.what());}
        // The Instant Action screen as last launched (InstantMemory.h, T-836).
        projected.emplace(vrv::instantmemory::kFILE,InstantValues());
        // Every trip mounts it, so the game after it can rewrite this copy.
        if(DoesFileExist("vrv_playnow_maps.txt")) projected.emplace("vrv_last_map.cfg",vrv::playnow::LastMapText());
        const bool playNow=mode==2 || mode==4;
        std::string selected;
        // The pool first: the roll below draws from the pools as they are now.
        if(mode>=5 && mode<=10) projected.emplace("vrv_pool_list.cfg",vrv::playnow::PoolTrip(mode,&selected));
        // Every trip draws the next PLAY NOW game from the presets as the
        // player left them, so the main screen's PLAY NOW starts it at once
        // (no trip of its own). Play Presets' PLAY NOW plays the slot on
        // screen, not the one "Use for PLAY NOW" chose.
        if(DoesFileExist("vrv_playnow_maps.txt")) {
            int shown=0;
            if(mode==4) {shown=IFace_GetInteger("vrv.play.slot");if(shown<1 || shown>10) shown=0;}
            const auto text=vrv::playroll::RollFile(vrv::playnow::DrawNext(saved.play,shown));
            vrv::playnow::ReplaceFile(vrv::playnow::MenuFolder()/L"vrv_playnow_roll.cfg",text);
            projected.emplace("vrv_playnow_roll.cfg",text);
        }
        // A start goes straight on from the trip (AutoStart.h Page::Start);
        // an older armed copy is disarmed with the rest.
        projected.emplace(vrv::autostart::kFILE,vrv::autostart::File(vrv::autostart::Mode::None));
        if(const auto* guide=vrv::guides::ForTrip(mode)) {
            pendingGuide=guide;
            projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::MapCreator));
            VrvLog("Menu trip: guide %s (%s) opens after the trip",guide->title,guide->id);
        }
        else if(mode==kTRIP_CREATE_MAP) {
            // Should the map not come out, the menu comes back to Map Creator.
            std::string map;
            try {map=CreateMap(projected);} catch(const std::exception& error) {VrvLog("Map Creator: new map FAILED: %s",error.what());}
            projected.emplace(vrv::autostart::kENTRY,map.empty()?vrv::autostart::Entry(vrv::autostart::Page::MapCreator):
                vrv::autostart::Entry(vrv::autostart::Page::OpenMap,vrv::autostart::Mode::None,map));
            pendingMap=!map.empty();
        }
        else if(mode==vrv::mymaps::kTRIP) {
            // A row that cannot open comes back to Map Creator.
            std::string map;
            try {map=OpenMyMap(projected,myMaps);} catch(const std::exception& error) {VrvLog("Map Creator: My maps FAILED: %s",error.what());}
            projected.emplace(vrv::autostart::kENTRY,map.empty()?vrv::autostart::Entry(vrv::autostart::Page::MapCreator):
                vrv::autostart::Entry(vrv::autostart::Page::OpenMap,vrv::autostart::Mode::None,map,
                    IFace_GetInteger("vrv.maps.editload")!=0));
            pendingMap=!map.empty();
        }
        else if(mode==vrv::mymaps::kEXPORT_TRIP) {
            // Export the picked row and come back to Map Creator with its status.
            ExportMyMap(projected,exportMaps);
        }
        else if(mode>=5 && mode<=10) projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::MapPool,vrv::autostart::Mode::None,selected));
        else if(playNow || mode==3) projected.emplace(vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::Start,
            playNow?vrv::autostart::Mode::PlayNow:vrv::autostart::Mode::MpiNow));
        if(!(mode>=5 && mode<=10) && mode!=kTRIP_CREATE_MAP && mode!=vrv::mymaps::kTRIP && mode!=vrv::mymaps::kEXPORT_TRIP && !vrv::guides::ForTrip(mode))
            VrvLog("Menu trip: %s",mode==2?"PLAY NOW drawn from the presets as set":mode==4?"Play Presets' PLAY NOW drawn from the slot on screen":mode==3?"MPI NOW":"presets saved");
    } catch(const std::exception& error) {
        VrvLog("Menu trip FAILED: %s",error.what());
    }
    try {Mount(std::move(projected),true);}
    catch(const std::exception& error) {
        // The trip goes back to the menu all the same, with the files mounted
        // before. Without the abort the empty map ran on to the game's FAILURE
        // screen, a lost campaign mission (T-815, game log 2026-11-10 21:43).
        VrvLog("Menu trip mount FAILED: %s; back to the menu with the files mounted before",error.what());
        pendingMap=false;
        shellReady=true;
    }
}
// A page takes the focus from the game (Steam's browser), and a mission that
// loses it opens the escape menu, which drops a pending abort: the empty trip
// then ran on to the game's FAILURE screen, a campaign debriefing with its
// voice (game log 2026-10-27 18:15:57). So the page opens from a thread of
// its own once the game is back in the menu; the thread holds this DLL
// until it is done.
const DWORD kGUIDE_DELAY_MS=2500;
struct GuideJob {const vrv::guides::Guide* guide;HMODULE module;};
DWORD WINAPI OpenGuideLater(void* parameter) {
    const GuideJob job=*static_cast<GuideJob*>(parameter);
    delete static_cast<GuideJob*>(parameter);
    Sleep(kGUIDE_DELAY_MS);
    const HRESULT com=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
    const char* how=vrv::guides::Open(*job.guide);
    if(SUCCEEDED(com)) CoUninitialize();
    VrvLog("Menu trip: guide %s (%s) %s",job.guide->title,job.guide->id,how?how:"could not be opened");
    FreeLibraryAndExitThread(job.module,0);
}
void OpenGuideAfterTrip(const vrv::guides::Guide& guide) {
    HMODULE module=nullptr;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,reinterpret_cast<LPCWSTR>(&moduleAnchor),&module)) {
        VrvLog("Menu trip: guide %s (%s) not opened, module reference unavailable",guide.title,guide.id);return;
    }
    auto* job=new GuideJob{&guide,module};
    if(HANDLE thread=CreateThread(nullptr,0,OpenGuideLater,job,0,nullptr)) {CloseHandle(thread);return;}
    delete job;FreeLibrary(module);
    VrvLog("Menu trip: guide %s (%s) not opened, no thread",guide.title,guide.id);
}
// The menu runs its entry file each time the game comes back to it, so the
// new map's entry opened the map again after it, and again after a map that
// did not load (game log 2026-10-27: duel_map.bzn tried until the player
// quit). Once the menu has started the map, every copy of the entry comes
// back to Map Creator's page instead.
const DWORD kMAP_OPENED_MS=5000;
DWORD WINAPI MapOpenedLater(void* module) {
    Sleep(kMAP_OPENED_MS);
    vrv::playnow::RefreshSessions({{vrv::autostart::kENTRY,vrv::autostart::Entry(vrv::autostart::Page::MapCreator)}});
    VrvLog("Map Creator: the menu comes back to Map Creator after the new map");
    FreeLibraryAndExitThread(static_cast<HMODULE>(module),0);
}
void MapOpenedAfterTrip() {
    HMODULE module=nullptr;
    if(GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,reinterpret_cast<LPCWSTR>(&moduleAnchor),&module)) {
        if(HANDLE thread=CreateThread(nullptr,0,MapOpenedLater,module,0,nullptr)) {CloseHandle(thread);return;}
        FreeLibrary(module);
    }
    VrvLog("Map Creator: no thread, the menu may open the new map again after it");
}
// The game's test cheats (UnitOrders.cpp kTEST_CHEATS): each command
// switches its cheat, and a local load keeps them as they were (T-837,
// EngineCheats.h): only a cheat that is off gets its command.
const char* const kEDITOR_CHEATS[]={"game.cheat bzbody","game.cheat bztnt","game.cheat bzfree","game.cheat bzradar","game.cheat bzeditor"};
// The editor host's first turn: every test cheat on (the editor among them),
// so Ctrl+E opens the editor at once, and what to do on screen. No Ctrl+,
// here: it would switch them all off again, the editor too.
void EditorHost() {
    if(editorHostShown) return;
    editorHostShown=true;
    // Opened by shell.single.launch, like the preparation: leaving the map
    // went back to the campaign's page (T-450). A load that fails never gets
    // here; the menu's return (AutoStart.h) closes that page as well.
    vrv::maps::ResetPreparationCampaignRoute(GetModuleHandleW(nullptr));
    vrv::mapcreator::RideChosenCraft(vrv::mapcreator::MissionInf());
    const int sent=vrv::cheats::Set(kEDITOR_CHEATS,5,true,[](const char* cheat){return vrv::cheats::State(cheat);},[](const char* cheat){IFace_ConsoleCmd(cheat);});
    VrvLog("Editor host: test cheats on (%d switched, editor cheat %d)",sent,vrv::cheats::State("game.cheat bzeditor"));
    AddToMessagesBox("Map Creator: Ctrl+E opens the editor (cheats are on: bzbody, bztnt, bzfree, bzradar, bzeditor).");
    AddToMessagesBox("Shift+F9 shows the paths: every path a strategy map needs is here, drag each to its place. Save under your own name (editor top bar).");
    VrvLog("Editor host: %s, test cheats on",GetMissionFilename()?GetMissionFilename():"?");
}
// OldMenuKeys.h. The shell has read these pages once already, on its way to this
// mission (bzshell.cfg keeps the names they need, T-691); it reads them again after it.
static void RemoveOldMenuKeys() {
    static bool done=false;
    if(done) return;
    done=true;
    try {
        const auto menu=vrv::playnow::MenuFolder();
        std::error_code error;
        std::vector<std::filesystem::path> pages;
        for(const auto& entry:std::filesystem::directory_iterator(menu,error))
            if(entry.path().extension()==L".cfg") pages.push_back(entry.path());
        int cleaned=0;
        for(const auto& page:pages) {
            std::ifstream in(page,std::ios::binary);
            const std::string text((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
            in.close();
            if(!vrv::oldmenukeys::Holds(text)) continue;
            vrv::playnow::ReplaceFile(page,vrv::oldmenukeys::Clean(text));
            ++cleaned;
        }
        std::filesystem::remove_all(menu/L"Keys",error);
        if(cleaned) VrvLog("Menu keys: the old keys taken out of %d pages",cleaned);
    } catch(const std::exception& failure) {
        VrvLog("Menu keys: the old keys not taken out: %s",failure.what());
    }
}
// The load bar's colour (LoadBar.h): the game's blue through the player's HUD
// colours, read at each load's start; 0 is the game's own. Called from the
// engine's draw, so nothing leaves it but the colour.
unsigned LoadBarColour() {
    try {
        const std::wstring folder=vrv::profile::Folder();
        if(folder.empty()) return 0;
        std::ifstream in(std::filesystem::path(folder)/L"VRV-prefs.txt",std::ios::binary);
        if(!in) return 0;
        vrv::gameprefs::Values prefs;
        vrv::gameprefs::Parse(std::string(std::istreambuf_iterator<char>(in),{}),prefs);
        const auto look=vrv::gameprefs::LookOf(prefs);
        if(vrv::gameprefs::Plain(look)) return 0;
        const auto colour=vrv::gameprefs::Apply(look,{0,63,127,255},true);
        return 0xff000000u|(static_cast<unsigned>(colour.r)<<16)|(static_cast<unsigned>(colour.g)<<8)|static_cast<unsigned>(colour.b);
    } catch(...) {return 0;}
}
std::map<std::string,std::string> StartupShellFiles() {
    using namespace vrv::runtime;
    std::map<std::string,std::string> projected;
    // The menu's PLAY NOW roll and last map as they are, in this session
    // from the start: a game later rewrites mounted copies
    // (RefreshSessions), and a profile file first written after the
    // start is not in the game's file list (a first PLAY NOW in a fresh
    // profile played the packaged roll again after its game).
    for(const char* menu:{"vrv_playnow_roll.cfg","vrv_last_map.cfg"})
        if(DoesFileExist(menu)) {
            auto text=Resource(menu);
            if(std::string(menu)=="vrv_playnow_roll.cfg") text=vrv::playroll::UpgradeRoll(std::move(text));
            projected.emplace(menu,std::move(text));
        }
    // Map Creator's My maps (MyMaps.h) from the first menu on: every
    // later trip and game rewrites this mounted copy.
    try {projected.emplace(vrv::mymaps::kLIST,vrv::mymaps::Publish());}
    catch(const std::exception& error) {VrvLog("Map Creator: My maps not listed: %s",error.what());}
    // The Instant Action screen as last launched (InstantMemory.h, T-836),
    // from the first menu on: an Instant Action game rewrites this copy.
    projected.emplace(vrv::instantmemory::kFILE,InstantValues());
    // Options and the Ctrl+. settings from the very first menu. A file
    // first written into addon during a mission is not indexed until the
    // next process; this existing startup mount makes it available now.
    if(DoesFileExist("vrv_shell_options.cfg") && DoesFileExist(vrv::gameprefs::kMENU_FILE)) {
        auto options=ProjectShellOptions(Resource("bzshell_option.cfg"),DoesFileExist("vrv_menu_values.cfg"));
        const auto colours=std::filesystem::path(vrv::profile::Folder())/L"Runtime"/vrv::gameprefs::kCOLOUR_FOLDER;
        std::error_code error;
        std::filesystem::create_directories(colours,error);
        if(std::filesystem::is_directory(colours,error))
            options=std::string(vrv::gameprefs::kCOLOUR_STREAM)+" // VRV\r\n"+options;
        projected["bzshell_option.cfg"]=std::move(options);
    }
    return projected;
}
void DLLAPI Setup() {
    using namespace vrv::runtime;
    // The startup mission runs before the first game: fill a profile that has
    // no VRV settings yet here, so even a menu-only first start leaves them
    // for the next launch (T-698).
    if(vrv::defaults::Apply()) VrvLog("New-user defaults: ready");
    vrv::classic_audio::RestoreClassicDoppler();
    // T-640: from the first mission of the process (this startup one) on, a
    // destroyed control - in the shell too - deletes only its own item.
    {const std::wstring folder=vrv::profile::Folder();const std::wstring log=folder.empty()?std::wstring():folder+L"VRV.log";
     VrvLog("Control teardown guard: %s",vrv::dyndata::guard.Install(GetModuleHandleW(nullptr),log.c_str())?"active":"unavailable (engine signature or patch conflict)");
     // T-680: the keyboard in the menus, from before the first menu on.
     vrv::menukeys::Install(GetModuleHandleW(nullptr),log.c_str());
     RemoveOldMenuKeys();
     // T-800: the load bar, from the first load after this one on.
     VrvLog("Load bar: %s",vrv::loadbar::Install(GetModuleHandleW(nullptr),&LoadBarColour));
     VrvLog("Parallel scrap green limit: %s",vrv::parallelscrap::InstallLimit(GetModuleHandleW(nullptr)));
     VrvLog("Build preview facing: %s",vrv::buildfacing::Install(GetModuleHandleW(nullptr)));
     VrvLog("Scout placement: %s",vrv::buildfacing::InstallScoutPlacement(GetModuleHandleW(nullptr)));
     VrvLog("Green build zones: %s",vrv::buildfacing::InstallGreenBuildZones(GetModuleHandleW(nullptr)));
     {const bool hudSharp=vrv::hudsharp::LoadFromFolder(folder).enabled!=0;
      vrv::crosshairsharp::adapter.SetHudSharp(hudSharp);
      VrvLog("Crosshair/HUD/Menu sharp sampler (process-wide): %s",vrv::crosshairsharp::adapter.Install(GetModuleHandleW(nullptr))?
          (hudSharp?"active (POINT/CLAMP/MaxLOD=0 + integer snap for reticles, cursor, MapRadar, HUD sprites & menu/UI fonts)"
                   :"active (reticles/cursor sharp; MapRadar, HUD sprites & menu/UI fonts bilinear)")
          :"unavailable (engine version/signature or patch conflict)");}}
    {
        const char* mission=GetMissionFilename();
        if(mission && !_stricmp(mission,"vrv_trip.bzn")) {trip=true;Trip();return;}
        // Only the startup mission prepares; every other map naming this DLL
        // is one being made in the editor.
        if(mission && *mission && _strnicmp(mission,"vrv_prepare",11)) {editorHost=true;VrvLog("Editor host: %s",mission);return;}
    }
    try {
        // Set up the shell, its preferences and the one-pass return before
        // opening map or scene files. The later overlay supplies gameplay data.
        vrv::playnow::MigrateStoredPresets();
        Mount(StartupShellFiles(),true);
        if(vrv::maps::ResetPreparationCampaignRoute(GetModuleHandleW(nullptr)))
            VrvLog("Map preparation: temporary campaign route cleared before mission initialization");
        HMODULE module=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&moduleAnchor),&module)) throw std::runtime_error("map preparation module identity unavailable");
        {
            const auto rep = vrv::provenance::VerifyLoadedModule(module);
            const auto banner = vrv::provenance::FormatProvenanceBanner(
                rep, VRV_VERSION_STR, VRV_BUILD_ID_STR, VRV_GIT_REV_STR, VRV_BUILD_CONFIG_STR, VRV_BUILD_ARCH_STR);
            VrvLog("%s", banner.c_str());
        }
        const auto executable=ModulePath(nullptr);
        const auto profile=std::filesystem::path(vrv::profile::Folder());
        if(profile.empty()) throw std::runtime_error("map preparation profile unavailable");
        const auto roots=AiSourceRoots(Resource("vrv_ai_roots.list",MaxFileBytes),
            {WorkshopRoot(ModulePath(module)),WorkshopRoot(executable)},executable.parent_path()/"bz2r_res",profile/"addon");
        const auto scan=[&roots] {return DiscoverSources(roots,ObjectSources|MapSources);};
        std::future<SourceNames> discovery;
        try {discovery=std::async(std::launch::async,scan);}
        catch(const std::system_error&) {} // A machine unable to start a worker can still load.
        std::map<std::string,std::string> projected;
        // This uses the engine's VFS while the worker walks physical folders.
        if(const auto editor=EditorObjects(); !editor.empty()) projected.emplace("bzeditor_object1.cfg",editor);
        const auto names=discovery.valid()?discovery.get():scan();
        // Scene saves need generated object classes before their mission DLL.
        // The startup overlay has this lifetime already; never mount ordinary
        // balance/UI projections here or rewrite a player's saved file.
        {
            std::map<std::string,std::string> originals;size_t sourceBytes=0;
            const auto textResource=[](const std::string& name) {
                auto text=Resource(name,MaxFileBytes);if(!text.empty()&&text.back()=='\0')text.pop_back();return text;
            };
            for(const auto& name:names.objects) {
                auto text=textResource(name);sourceBytes+=text.size();
                if(sourceBytes>64U*1024U*1024U)throw std::runtime_error("scene source definitions exceed64MiB");
                originals.emplace(name,std::move(text));
            }
            CompleteAiOriginals(originals,[&](const std::string& name){return DoesFileExist(name.c_str())?textResource(name):std::string();});
            const auto assets=ProjectSceneSaveAssets(originals,DoesFileExist("vrv_ai_policy.ini")?textResource("vrv_ai_policy.ini"):std::string(),
                [&](const std::string& name) {
                    if(name=="vrv_servicepod_pickup.wav") {
                        std::ifstream wave(executable.parent_path()/L"bz2r_res"/L"datapak"/L"audio"/L"weapon.wav",std::ios::binary);
                        return std::string(std::istreambuf_iterator<char>(wave),{});
                    }
                    return DoesFileExist(name.c_str())?Resource(name,MaxFileBytes):std::string();
                },[](const std::string& name){return DoesFileExist(name.c_str());});
            projected.insert(assets.begin(),assets.end());
            VrvLog("Scene save assets: %d generated definitions/models prepared before object loading",static_cast<int>(assets.size()));
        }
        size_t converted=0,aliases=0,total=0;
        for(const auto& name:names.maps) {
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
                for(const char* suffix:{".inf",".trn",".ter",".sky",".wat",".dds","_load.dds",".des",".odf",".vrvmeta"}) {
                    const auto source=from+suffix,destination=to+suffix;
                    if(DoesFileExist(destination.c_str()) || !DoesFileExist(source.c_str())) continue;
                    const auto bytes=Resource(source);
                    const auto asset=projected.emplace(destination,bytes);
                    if(!asset.second && asset.first->second!=bytes) throw std::runtime_error("conflicting embedded map companion: "+destination);
                    if(asset.second) VrvLog("Map preparation: missing companion %s uses unchanged %s",destination.c_str(),source.c_str());
                }
            }
            // T-440: A map saved from the blank has no .inf and keeps dllName VrvPrepare.dll
            // (or Instant.dll with the blank's strategy paths). Project it with Strategy02.dll
            // and a generated strategy .inf so it shows in Instant Action and plays as a strategy game.
            const auto base = name.substr(0, name.size() - 4);
            const auto infName = base + ".inf";
            if(base != "vrv_new_blank" && base != "vrv_prepare" && base != "vrv_trip" &&
               !DoesFileExist(infName.c_str()) && !projected.count(infName)) {
                std::string dllFrom;
                std::string currentBytes = projected.count(name) ? projected[name] : result.bytes;
                if(vrv::mapcreator::NeedsStrategyProjection(currentBytes, dllFrom)) {
                    currentBytes = vrv::mapcreator::ProjectStrategyBzn(currentBytes, dllFrom);
                    projected[name] = currentBytes;
                    projected[infName] = vrv::mapcreator::StrategyInf(base);
                    VrvLog("Map preparation: %s projected with Strategy02.dll and generated %s (T-440)", name.c_str(), infName.c_str());
                }
            }
            // Separate VRV metadata sidecar: VRV runtime sees [VRV] and its
            // ExtraOptions, while the stock .inf on disk stays portable.
            const auto metaName = base + ".vrvmeta";
            if(!projected.count(metaName) && DoesFileExist(metaName.c_str()) && (projected.count(infName) || DoesFileExist(infName.c_str()))) {
                const std::string infBytes = projected.count(infName) ? projected[infName] : Resource(infName);
                const std::string metaBytes = Resource(metaName);
                if(infBytes.size() + metaBytes.size() <= 256U * 1024U) {
                    const std::string merged = vrv::mapcreator::VrvInf(infBytes, metaBytes);
                    if(merged != infBytes) { projected[infName] = merged; VrvLog("Map preparation: %s merged separate VRV metadata", infName.c_str()); }
                }
            }
        }
        for(const char* layout:{"VSRstmpi","VSRffampi"}) for(bool client:{false,true}) {
            const std::string name="bzshell_multi_"+std::string(client?"client_":"")+layout+".cfg";
            if(DoesFileExist(name.c_str())) projected.emplace(name,ProjectMpiDifficultyPage(Resource(name),client));
        }
        // Chillzone's own kinds (Chillzone.h, T-493): made here from the
        // installed VSR files, before any map loads, so the map's units are
        // made from them too. Their names are the map's own.
        if(DoesFileExist(vrv::chillzone::kRECIPE)) try {
            std::vector<std::string> missing;
            const auto kinds=vrv::chillzone::Project(vrv::chillzone::ParseRecipe(Resource(vrv::chillzone::kRECIPE)),
                [](const std::string& name) {return DoesFileExist(name.c_str())?Resource(name):std::string();},&missing);
            for(const auto& file:kinds) projected.emplace(file);
            VrvLog("Map preparation: Chillzone's %d own kinds made%s%s",static_cast<int>(kinds.size()),
                missing.empty()?"":"; VSR lacks the parents of ",missing.empty()?"":missing.front().c_str());
        } catch(const std::exception& error) {
            VrvLog("Map preparation: Chillzone's own kinds FAILED: %s",error.what());
        }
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
            static_cast<int>(names.maps.size()),static_cast<int>(converted),static_cast<int>(aliases),static_cast<int>(total));
    } catch(const std::exception& error) {
        VrvLog("Map preparation FAILED: %s",error.what());
        if(!shellReady) try {Mount({},true);}
        catch(const std::exception& fallbackError) {VrvLog("Map preparation: shell recovery failed: %s",fallbackError.what());}
    }
    if(shellReady) QueueSplashRotation();
}
// Turns before the trip asks again to end (about a second).
const int kABORT_RETRY_TURNS=10;
void DLLAPI Update() {
    if(editorHost) {EditorHost();return;}
    if(!shellReady) return;
    if(returned) {
        // Still running: the escape menu took the abort (lost focus, Alt+Tab).
        if(++abortTurns<kABORT_RETRY_TURNS) return;
        VrvLog("Map preparation: still running, asking again to return to the menu");
    }
    else if(pendingGuide) {OpenGuideAfterTrip(*pendingGuide);pendingGuide=nullptr;}
    else if(pendingMap) {MapOpenedAfterTrip();pendingMap=false;}
    returned=true;abortTurns=0;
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
    misnImport=*imports;api={};returned=false;shellReady=false;trip=false;pendingGuide=nullptr;pendingMap=false;abortTurns=0;editorHost=false;editorHostShown=false;
    api.misnImport=&misnImport;api.version=LATEST_DLL_VERSION;api.VersionModifier=LATEST_DLL_VERSION_MODIFIER;
    api.InitialSetup=Setup;api.Save=Data;api.Load=Data;api.PostLoad=Data;
    api.AddObject=Object;api.DeleteObject=Object;api.Update=Update;api.PostRun=Nop;
    api.AddPlayer=AddPlayer;api.DeletePlayer=Player;api.PlayerEjected=Ejected;api.ObjectKilled=Killed;api.ObjectSniped=Killed;
    api.GetNextRandomVehicleODF=Vehicle;api.SetWorld=World;api.ProcessCommand=Command;api.SetRandomSeed=Command;
    return &api;
}
extern "C" __declspec(dllexport) int __cdecl VrvCrosshairSharpControl(int action, int value) {
    if(action == 0) return vrv::crosshairsharp::adapter.Active() ? 1 : 0;
    if(action == 1) {
        const bool next = value != 0;
        const bool changed = vrv::crosshairsharp::adapter.HudSharp() != next;
        vrv::crosshairsharp::adapter.SetHudSharp(next);
        shellHudSharpSeen = next ? 1 : 0;
        return changed ? 1 : 0;
    }
    if(action == 2) return vrv::crosshairsharp::adapter.HudSharp() ? 1 : 0;
    return 0;
}
