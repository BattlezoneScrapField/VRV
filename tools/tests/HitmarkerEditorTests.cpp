#define NOMINMAX
#include <Windows.h>
#pragma comment(lib,"user32.lib")
#include "Hitmarker.h"
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include "SettingsLayoutChecks.h"
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <process.h>
namespace fs=std::filesystem;
static fs::path editorTestRoot;static int persisted=0,checks=0;
namespace vrv {namespace profile {std::wstring Folder(){return editorTestRoot.wstring();}} namespace gameprefs {
void SaveHitmarkers(const hitmarker::Settings&){++persisted;}bool Show(int){return true;}void Hide(){}
} }
static std::set<std::string> active;
static std::string Strip(const char*n){return n&&n[0]=='|'?n+1:n?n:"";}
bool DoesFileExist(const char*){return true;}void IFace_Exec(const char*){}
void IFace_Activate(const char*n){active.insert(Strip(n));}void IFace_Deactivate(const char*n){active.erase(Strip(n));}
bool IFace_IsActive(const char*n){return active.count(Strip(n))!=0;}
static std::map<std::string,std::string> uiStrings;
void IFace_SetString(const char*key,const char*value){uiStrings[key]=value;}void IFace_SetInteger(const char*,int){}int IFace_GetInteger(const char*){return 0;}
int GetLocalPlayerTeamNumber(){return 1;}int GetPlayerHandle(int){return 1;}double GetTime(){return 10;}
float RuntimeHudScale(){return 1;}
namespace vrv {namespace hitmarker {
struct State {Settings settings;std::string soundError;struct Weapon {WeaponKind category=UnknownWeapon;};std::map<std::string,Weapon> catalog;bool started=true,previewing=false,previewPinned=false;float previewX=0,previewY=0,scale=1;Timeline timeline;};
State&S(){static State state;return state;}
bool PrepareStyle(const Style&){return true;}void Hide(){}void Show(){}void CatalogWeapons(int){}
static int audioPreviews=0;void Play(Kind){++audioPreviews;}
void SetSettings(const Settings&s){S().settings=s;}void ResetEvidence(){S().timeline=Timeline();}
void EditorHide();
static HWND FixtureActiveWindow(){return reinterpret_cast<HWND>(1);}
static BOOL FixtureClientRect(HWND,LPRECT r){*r=RECT{0,0,1920,1080};return TRUE;}
#define GetActiveWindow FixtureActiveWindow
#define GetClientRect FixtureClientRect
#include "HitmarkerEditor.inc"
#undef GetClientRect
#undef GetActiveWindow
} }
using namespace vrv::hitmarker;
void Check(bool ok,const char*why){++checks;if(!ok){std::fprintf(stderr,"FAIL Hitmarker editor: %s\n",why);std::exit(1);}}
int main(){editorTestRoot=fs::temp_directory_path()/("VRV-editor-reset-"+std::to_string(_getpid()));fs::create_directories(editorTestRoot);
    const auto cfg=EditorPanelConfig();Check(cfg.find("Reset page to defaults")!=std::string::npos&&cfg.find("Reset profile to defaults")!=std::string::npos,"permanent explicit reset buttons exist");
    auto buttons=vrv::gameprefs::EditorButtons(kEDITOR_ROWS,0,474,506);
    for(int i=0;i<kEDITOR_SECTIONS;++i)buttons.push_back({i*94,vrv::hudtune::kTAB_Y,92,12,10+i});
    for(int i=0;i<3;++i)buttons.push_back({340+i*75,280,72,12,20+i});buttons.push_back({570,280,244,12,23});
    CheckSettingsLayout(cfg,buttons,Check);
    E().made=true;
    for(int section=0;section<kEDITOR_SECTIONS;++section){E().section=section;const auto rows=EditorRows();
        for(int i=0;i<kEDITOR_ROWS;++i)for(const char *side:{"Minus","Plus"})active.insert("VrvHitEditor."+std::string(side)+std::to_string(i));
        for(size_t row=0;row<rows.size();++row){const auto before=SaveStyles(S().settings,S().settings.profiles);const int saved=persisted;
            EditorClick(40,30+static_cast<int>(row)*18,820,420);
            Check(E().row==static_cast<int>(row),"label click selects the actual editor row");
            Check(!uiStrings["vrv.hitedit.help0"].empty()&&!uiStrings["vrv.hitedit.defaults"].empty(),"every editor row explains its meaning and reset scope");
            Check(persisted==saved&&SaveStyles(S().settings,S().settings.profiles)==before,"reading help does not edit or persist a style");}
        for(int i=0;i<kEDITOR_ROWS;++i)for(const char *side:{"Minus","Plus"})
            Check((active.count("VrvHitEditor."+std::string(side)+std::to_string(i))!=0)==(i<(int)rows.size()),"only populated editor rows expose edit buttons");}
    for(int section=0;section<kEDITOR_SECTIONS;++section){E().section=section;Check(EditorRows().size()<=kEDITOR_ROWS,"reset actions and geometry fit visible rows");}
    E().profile=0;E().section=0;S().settings.size=25;S().settings.fadeOut=75;S().settings.colour[0]=5;
    EditorClick(60,vrv::hudtune::kSLOT_Y+5,820,420);const Style defaults;Check(S().settings.size==defaults.size&&S().settings.fadeOut==75&&S().settings.colour[0]==5,"geometry page reset preserves colour and fade pages");
    Check(persisted==1&&fs::exists(editorTestRoot/L"VRV-hitmarkers.txt"),"page reset reaches production atomic persistence");
    auto&gun=S().settings.profiles.categories[Gun];gun.custom=true;gun.style.size=25;gun.style.fadeOut=75;
    auto&rocket=S().settings.profiles.categories[Rocket];rocket.custom=true;rocket.style.size=175;
    E().profile=1;E().section=0;EditorClick(60,vrv::hudtune::kSLOT_Y+5,820,420);
    Check(S().settings.profiles.categories[Gun].style.size==defaults.size&&S().settings.profiles.categories[Gun].style.fadeOut==75,"category page reset affects only that category/page");
    Check(S().settings.profiles.categories[Rocket].style.size==175&&S().settings.fadeOut==75,"other profiles and shared style remain intact");
    EditorClick(240,vrv::hudtune::kSLOT_Y+5,820,420);Check(S().settings.profiles.categories[Gun].style.fadeOut==defaults.fadeOut&&S().settings.profiles.categories[Rocket].style.size==175,"profile reset restores all selected profile pages only");
    S().settings.profiles.weapons["custom_rocket"].custom=true;S().settings.profiles.weapons["custom_rocket"].style.size=25;
    E().weapons={"custom_rocket"};E().profile=WeaponCount+1;EditorPress(3);
    Check(S().settings.profiles.weapons["custom_rocket"].style.size==defaults.size&&S().settings.profiles.categories[Rocket].style.size==175,"individual weapon reset preserves category overrides");
    for(int section=0;section<4;++section){Style custom;for(const auto&f:StyleFields)SetStyleValue(custom,f.key,f.high);const Style before=custom;ResetStyleSection(custom,section);
        for(const auto&f:StyleFields)Check(StyleValue(custom,f.key)==StyleValue(f.section==section?defaults:before,f.key),"section reset follows declared field ownership");}
    E().made=true;E().section=4;S().settings.soundSettings.voice[1].stretch=true;
    const auto visual=SaveStyles(S().settings,S().settings.profiles);
    const auto rows=EditorRows();
    for(size_t i=0;i<rows.size();++i)if(rows[i].key=="audio.pitch")EditorEdit(static_cast<int>(i),1);
    Check(S().settings.soundSettings.voice[0].pitch&&!S().settings.soundSettings.voice[2].pitch&&S().settings.soundSettings.voice[1].stretch,"Normal pitch edit preserves Heavy stretch and Kill settings");
    sound::Settings reloaded;std::ifstream savedAudio(editorTestRoot/L"VRV-hitmark-sounds.txt",std::ios::binary);const std::string audioText((std::istreambuf_iterator<char>(savedAudio)),{});savedAudio.close();
    Check(sound::Load(audioText,reloaded)&&sound::Same(reloaded,S().settings.soundSettings),"audio changes reach the actual atomic profile file and reload independently");
    Check(audioPreviews>0&&SaveStyles(S().settings,S().settings.profiles)==visual,"audio edit previews its sound while preserving every visual profile");
    EditorPress(2);Check(!S().settings.soundSettings.voice[0].pitch&&S().settings.soundSettings.voice[1].stretch,"sound page reset affects only its own sound");
    EditorPress(3);Check(S().settings.soundSettings.voice[1].stretch,"hidden visual-profile reset cannot reset other sounds from an audio page");
    const auto resolved=fs::absolute(editorTestRoot).lexically_normal();Check(fs::equivalent(resolved.parent_path(),fs::temp_directory_path())&&!fs::is_symlink(resolved)&&resolved.filename().wstring().find(L"VRV-editor-reset-")==0,"cleanup stays inside allocated fixture root");fs::remove_all(resolved);
    std::printf("PASS: %d production Hitmarker editor reset checks\n",checks);
}
