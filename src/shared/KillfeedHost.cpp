#include <ScriptUtils.h>
#include <Windows.h>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include <tuple>
#include "KillfeedHost.h"
#include "KillfeedUi.h"
#include "FrameGuard.h"
#include "PresentationDiskCache.h"
#include "HostPolicy.h"
#include "CrosshairHost.h"
#include "CrosshairSize.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include "MapUtils.h"
#include "MeshIcon.h"
#include "ProfilePath.h"
#include "WorkshopBootstrap.h"
#include "VrvLog.h"

namespace vrv { namespace killfeed {
namespace {
namespace fs=std::filesystem;
const char*const Root="|VrvKillfeed",*const Panel="|VrvKillfeedSettings";
struct Weapon {std::string id,ord,category,name,reticle,object;};
// A decoded, tinted Crosshairs sheet and its texture size: the bytes BuildHud
// exports unchanged, the size rescales the sprite table's subrectangles.
struct Raster {std::string bytes;int w=0,h=0;};
struct DefinitionField {bool found=false;std::string text;};
struct EncounteredKind {
    std::string odf;
    hitmarker::TargetKind target;
    bool person, building;
};
using DefinitionKey=std::tuple<std::string,std::string,std::string,std::string,size_t>;
struct State {
    std::map<DefinitionKey,DefinitionField> definitions;
    Settings settings;Queue queue,preview;Attribution attribution;Icons icons;Combo combo;
    std::map<std::string,Weapon> weapons;
    std::map<std::string,std::vector<std::string>> explosions;
    std::map<std::string,bool> extractorUpgrades;
    std::vector<Reticle> sprites,reticles;std::string reticleStyle,assetFamily,cacheFamily,activeCfg;bool assetsReady=false;
    std::map<std::string,Raster> sheetRasters;std::string warmStyle;
    std::map<std::string,std::string> hudCache;
    std::set<std::string> deathTextures;
    // palette: the colours in the executed configuration; recolour: a changed
    // table seen on screen since recolourSince, rebuilt once it stays the same.
    TeamPalette palette,recolour;double recolourSince=-1;
    // T-647: what each kind no registry line names has found (above 0: its icon, 0:
    // no file, kNO_PICTURE: not drawable either), pictures drawn and not yet mounted,
    // how many icons the executed configuration knows, the kinds met as they appeared
    // and when one last brought an icon.
    std::map<std::string,int> kinds;std::map<std::string,std::string> drawn;size_t builtIcons=0;std::set<std::string> met;double metAt=0;
    std::map<std::string,std::string> depSignatures; // P0-05: per-mission VFS dependency digest cache for MakeCachedMeshIcon
    // The executed configuration's frame geometry and, per row slot, the
    // child controls Render has shown (T-639: rows toggle only those).
    Geometry geometry;int builtRows=0;bool builtNetworkOnly=false;std::array<std::vector<std::string>,10> shown;
    fs::path folder;bool started=false,made=false,open=false,ready=false,dirty=true,buildFailed=false;
    std::deque<EncounteredKind> pendingKinds;
    bool keys[9]={};int section=0,row=0,generation=0,trace=400;
    uint64_t synthetic=0;double last=-1;Layout layout;std::string signature,status="Killfeed OFF. Choose a preset, load it, then enable.";
};
State&S(){static State state;return state;}
std::string Read(const fs::path&p){std::ifstream in(p,std::ios::binary);return in?std::string(std::istreambuf_iterator<char>(in),{}):std::string();}
bool Write(const fs::path&p,const std::string&text){if(p.empty())return false;std::error_code ec;fs::create_directories(p.parent_path(),ec);if(ec)return false;
    const auto temp=fs::path(p.wstring()+L".tmp");{std::ofstream out(temp,std::ios::binary|std::ios::trunc);if(!out.write(text.data(),text.size()))return false;}
    return MoveFileExW(temp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;}
std::string Resource(const char*name){size_t n=0;if(!DoesFileExist(name))return {};LoadFile(name,nullptr,n);if(!n||n>65536)return {};std::string out(n,'\0');if(!LoadFile(name,&out[0],n))return {};out.resize(n);return out;}
void SaveNow(){if(!Write(S().folder/L"settings.txt",Save(S().settings)))S().status="Settings save failed; current changes are temporary.";}
void Reset(){S().queue.Reset();S().preview.Reset();S().attribution.Reset();S().combo.Reset();S().signature.clear();}
void ReadIcons(){State&s=S();s.icons=Icons();s.kinds.clear();s.met.clear();s.pendingKinds.clear();s.definitions.clear();s.depSignatures.clear();
    s.icons.Add("craft.extractor","vrv_kf_extractor");
    s.icons.Add("craft.extractor_upgraded","vrv_kf_extractor_u");
    s.icons.Add("craft.environment","vrv_kf_environment");
    s.icons.Add("craft.generic","vrv_kf_craft");
    s.extractorUpgrades.clear();
    for(const auto&text:{Resource("vrv_killfeed_icons.txt"),Read(s.folder/L"icons.txt")}){std::istringstream in(text);std::string line,key,texture;
        while(std::getline(in,line)){if(line.empty()||line[0]=='#')continue;std::istringstream row(line);if(!(row>>key>>texture))continue;
            key=Id(key);texture=Id(texture);if(key.empty()||texture.empty())continue;
            if(DoesFileExist((texture+".dds").c_str())||DoesFileExist((texture+".tga").c_str()))s.icons.Add(key,texture);}}    s.sprites=ReadReticles(Resource("sprite.stb"));s.sheetRasters.clear();s.warmStyle.clear();s.assetsReady=false;s.dirty=true;}
// ODF definitions are immutable during a mission; names and loadouts of
// individual craft are still captured live. The cache is dropped wherever the
// mission's other ODF-derived findings are (ReadIcons). Cache failed lookups
// too, with the exact requested buffer size and inheritance section in the key.
bool DefinitionText(const char* odf,const char* section,const char* key,char* out,size_t bytes,const char* base="GameObjectClass") {
    auto& cache=S().definitions;
    const DefinitionKey id{odf,section,key,base,bytes};
    const auto at=cache.find(id);
    if(at!=cache.end()){
        if(bytes){const size_t n=(std::min)(at->second.text.size(),bytes-1);std::memcpy(out,at->second.text.data(),n);out[n]=0;}
        return at->second.found;
    }
    const bool found=GetODFStringInherited(odf,section,key,out,bytes,base);
    if(cache.size()<2048 && bytes<=256)cache.emplace(id,DefinitionField{found,std::string(out,strnlen(out,bytes))});
    return found;
}
bool UpgradedExtractor(const std::string&odf){
    if(odf.empty())return false;auto&cache=S().extractorUpgrades;
    if(const auto found=cache.find(odf);found!=cache.end())return found->second;
    char count[64]={};DefinitionText(odf.c_str(),"GameObjectClass","provideCount",count,sizeof(count));
    int providers=0;try{size_t end=0;providers=std::stoi(count,&end);if(end!=std::strlen(count))providers=0;}catch(...){providers=0;}
    bool upgraded=false;
    for(int i=1;i<=std::clamp(providers,0,32);++i){char tag[64]={};
        DefinitionText(odf.c_str(),"GameObjectClass",("provideName"+std::to_string(i)).c_str(),tag,sizeof(tag));
        if(Id(tag)=="virtual_class_extractor_upgraded"){upgraded=true;break;}}
    if(cache.size()<256)cache.emplace(odf,upgraded);return upgraded;
}
crosshair::Picture ExtractorPicture(bool upgraded){
    crosshair::Picture picture;picture.w=picture.h=32;picture.rgba.assign(32*32*4,0);
    for(int y=2;y<30;++y)for(int x=2;x<30;++x)if(x<5||x>=27||y<5||y>=27){
        const int at=(y*32+x)*4;picture.rgba[at]=255;picture.rgba[at+1]=upgraded?48:215;picture.rgba[at+2]=upgraded?32:0;picture.rgba[at+3]=255;}
    return picture;
}
// A file of the game or its packs, whole; empty when there is none.
std::string GameFile(const std::string&name){size_t n=0;if(!DoesFileExist(name.c_str()))return {};LoadFile(name.c_str(),nullptr,n);if(!n||n>64*1024*1024)return {};
    std::string out(n,'\0');if(!LoadFile(name.c_str(),&out[0],n))return {};out.resize(n);return out;}
constexpr int kNO_PICTURE=-1;
// Seconds with no new kind before the empty feed's configuration takes them in.
constexpr double kMET_SETTLE=1;
// The icon of a kind the registry does not name (T-647). Its unitIcon or icon_<baseName>
// when the game or a pack has the file: no Hadean or Cerberi ODF names one, their packs have
// them all. With draw, a picture from its mesh: that reads files, so only at a kill and
// once a kind, never at a shot. A new icon reaches the screen with the next rebuild (OnKill).
bool WriteCache(const fs::path&p,const std::string&data){if(p.empty())return false;std::error_code ec;fs::create_directories(p.parent_path(),ec);if(ec)return false;
    const auto temp=fs::path(p.wstring()+L"."+std::to_wstring(GetCurrentProcessId())+L".tmp");
    {std::ofstream out(temp,std::ios::binary|std::ios::trunc);if(!out.write(data.data(),data.size()))return false;}
    return MoveFileExW(temp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING)!=0;}
uint64_t HashBytes(const std::string&data){return vrv::prescache::Fnv1a64(data.data(),data.size());}
std::string AssetSignature(const std::string& bytes) {
    return std::to_string(bytes.size()) + ":" + std::to_string(HashBytes(bytes));
}
bool GameFileInto(const std::string&name,std::string&buf){buf.clear();size_t n=0;if(!DoesFileExist(name.c_str()))return false;LoadFile(name.c_str(),nullptr,n);if(!n||n>64*1024*1024)return false;
    buf.resize(n);if(!LoadFile(name.c_str(),&buf[0],n)){buf.clear();return false;}buf.resize(n);return true;}
bool IconDependency(const std::string& name) {
    return name.size() <= 128 && name.find("..")==name.npos &&
        (name.size()>=4 && (name.compare(name.size()-4,4,".dds")==0 ||
         (name.size()>=9 && name.compare(name.size()-9,9,".material")==0))) &&
        std::all_of(name.begin(),name.end(),[](char c) {
            return (c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c=='-'||c=='.';
        });
}
bool MakeCachedMeshIcon(const fs::path& folder,const std::string& stem,const std::string& mesh,std::string& dds,bool& cachedIcon,std::map<std::string,std::string>* depSigCache=nullptr) {
    cachedIcon=false;
    if(mesh.empty())return false;
    if(folder.empty())return meshicon::Make(mesh,&GameFile,dds);
    // Keep at most 256 records. A slot collision is a miss. Version the
    // record so a change to the rasterizer can invalidate older pictures.
    const auto path=folder/L"meshcache-v2"/(std::to_string(HashBytes(stem)%256)+".bin");
    const auto key="VRV mesh icon 2 "+stem+" "+AssetSignature(mesh)+"\n";
    constexpr size_t maxBytes=64*1024,maxDependencies=128;
    constexpr size_t iconDdsBytes=148+4*(4*meshicon::kSIDE*meshicon::kSIDE-1)/3;
    std::string scratch;
    const auto depSig=[&](const std::string& name) -> std::string {
        if(depSigCache) {
            const auto it=depSigCache->find(name);
            if(it!=depSigCache->end()) return it->second;
        }
        GameFileInto(name,scratch);
        auto sig=AssetSignature(scratch);
        if(depSigCache && depSigCache->size()<512) depSigCache->emplace(name,sig);
        return sig;
    };
    std::ifstream input(path,std::ios::binary|std::ios::ate);
    const auto size=input.tellg();
    if(size>0 && size<=static_cast<std::streamoff>(maxBytes)) {
        std::string cached(static_cast<size_t>(size),'\0');
        input.seekg(0);
        if(input.read(cached.data(),static_cast<std::streamsize>(size)) && cached.compare(0,key.size(),key)==0) {
            size_t at=key.size(),count=0;
            while(at<cached.size()) {
                if(cached[at]=='\n') {
                    if(cached.size()-at-1==iconDdsBytes && cached.compare(at+1,4,"DDS ")==0) {
                        dds=cached.substr(at+1);
                        cachedIcon=true;
                        return true;
                    }
                    break;
                }
                const auto end=cached.find('\n',at),separator=cached.find('|',at);
                if(end==cached.npos||separator>=end||++count>maxDependencies)break;
                const auto name=cached.substr(at,separator-at);
                if(!IconDependency(name)||depSig(name)!=cached.substr(separator+1,end-separator-1))break;
                at=end+1;
            }
        }
    }
    input.close();
    std::string record=key;
    bool cacheable=true;
    size_t count=0;
    if(!meshicon::Make(mesh,[&](const std::string& name) {
        auto bytes=GameFile(name);
        if(cacheable && ++count<=maxDependencies && IconDependency(name)) {
            const auto sig=AssetSignature(bytes);
            if(depSigCache && depSigCache->size()<512) (*depSigCache)[name]=sig;
            record+=name+"|"+sig+"\n";
        }
        else cacheable=false;
        return bytes;
    },dds))return false;
    if(cacheable && record.size()+1+dds.size()<=maxBytes) WriteCache(path,record+"\n"+dds);
    return true;
}
int KindIcon(const std::string&craft,bool draw){State&s=S();if(craft.empty())return 0;
    const auto seen=s.kinds.find(craft);
    if(seen!=s.kinds.end()&&(seen->second!=0||!draw))return (std::max)(seen->second,0);
    char base[64]={},unit[64]={};DefinitionText(craft.c_str(),"GameObjectClass","baseName",base,sizeof(base));
    const auto id=Id(base).empty()?craft:Id(base);int icon=s.icons.Find("craft."+id);
    // One picture, one set of a row's controls: kinds that look the same share them.
    const auto share=[&](const std::string&texture){int found=s.icons.FindTexture(texture);if(!found&&s.icons.Add("craft."+id,texture))found=s.icons.Find("craft."+id);return found;};
    if(!icon&&seen==s.kinds.end()){DefinitionText(craft.c_str(),"GameObjectClass","unitIcon",unit,sizeof(unit));
        for(const auto&name:{meshicon::Stem(Id(unit)),"icon_"+id,"icon_"+craft}){
            if(name.empty()||(!DoesFileExist((name+".dds").c_str())&&!DoesFileExist((name+".tga").c_str())))continue;
            icon=share(name);break;}}
    if(!icon&&draw){char geometry[64]={};DefinitionText(craft.c_str(),"GameObjectClass","geometryName",geometry,sizeof(geometry));
        const auto stem=meshicon::Stem(Id(geometry));const auto texture="vrv_kfm_"+stem;
        if(!stem.empty()&&s.icons.FindTexture(texture))icon=s.icons.FindTexture(texture);
        else if(!stem.empty()&&s.icons.entries.size()<kMAX_ICONS){const auto started=GetTickCount64();std::string dds;
            const auto meshBytes=GameFile(stem+".msh");
            bool cached=false;
            if(MakeCachedMeshIcon(s.folder,stem,meshBytes,dds,cached,&s.depSignatures)){
                icon=share(texture);s.drawn[texture+".dds"]=std::move(dds);
                const auto elapsed=GetTickCount64()-started;
                if(!cached)VrvLog("Killfeed: %s drawn from %s.msh in %llu ms",id.c_str(),stem.c_str(),elapsed);
                else if(elapsed>=50)VrvLog("Killfeed: %s cache hit for %s.msh in %llu ms",id.c_str(),stem.c_str(),elapsed);}}
        if(!icon){VrvLog("Killfeed: no picture for %s (mesh '%s')",craft.c_str(),stem.c_str());icon=kNO_PICTURE;}}
    s.kinds[craft]=icon;return (std::max)(icon,0);}
// At a kill: what has only a generic building or nothing gets its own picture.
void DrawKind(Snapshot&snap){if(snap.craft.empty()||(snap.craftIcon&&snap.craftIcon!=S().icons.Find("craft.building")&&snap.craftIcon!=S().icons.Find("craft.generic")))return;
    if(const int icon=KindIcon(snap.craft,true))snap.craftIcon=icon;}
// What no one killed, the Environment: a mountain, pixel by pixel, with no smoothing
// (T-662). Sixteen squares across, each of two texels; sRGB, so its colours stay as they are.
crosshair::Picture EnvironmentPicture(){
    static const char*const art[16]={
        "................",
        "................",
        ".........KK.....",
        "........KSSK....",
        ".......KSSSSK...",
        "......KSSLSDDK..",
        "..KK.KLSLLLDDDK.",
        ".KSSKKLLLLLLDDDK",
        "KSSLDKLLLLLLDDDK",
        "KLLLDDKLLLLDDDDK",
        "KLLLLDDLLLLDDDDK",
        "KLLLLLDDLLDDDDDK",
        "KKKKKKKKKKKKKKKK",
        "................",
        "................",
        "................"};
    crosshair::Picture picture;picture.w=picture.h=32;picture.srgb=true;picture.rgba.assign(32*32*4,0);
    for(int y=0;y<32;++y)for(int x=0;x<32;++x){const char c=art[y/2][x/2];if(c=='.')continue;
        const uint8_t snow[3]={240,245,250},light[3]={170,152,128},dark[3]={108,92,78},line[3]={52,44,38};
        const uint8_t*colour=c=='S'?snow:c=='L'?light:c=='D'?dark:line;
        std::memcpy(&picture.rgba[(y*32+x)*4],colour,3);picture.rgba[(y*32+x)*4+3]=255;}
    return picture;
}
// A neutral craft glyph for a row whose kind has no icon file and no readable
// mesh. The user reported "?"; a craft is never drawn as a font character.
crosshair::Picture CraftPicture(){
    static const char*const art[16]={
        "................",
        "................",
        "................",
        "......KKKK......",
        ".....KSSSSK.....",
        "....KSSSSSSK....",
        "...KSSSSSSSSK...",
        "..KLLLLLLLLLLK..",
        "..KLLDDDDDDLLK..",
        "..KLLDDDDDDLLK..",
        "..KLLLLLLLLLLK..",
        "...KKLLLLLLKK...",
        "....KLLLLLLK....",
        "................",
        "................",
        "................"};
    crosshair::Picture picture;picture.w=picture.h=32;picture.srgb=true;picture.rgba.assign(32*32*4,0);
    for(int y=0;y<32;++y)for(int x=0;x<32;++x){const char c=art[y/2][x/2];if(c=='.')continue;
        const uint8_t snow[3]={240,245,250},light[3]={170,152,128},dark[3]={108,92,78},line[3]={52,44,38};
        const uint8_t*colour=c=='S'?snow:c=='L'?light:c=='D'?dark:line;
        std::memcpy(&picture.rgba[(y*32+x)*4],colour,3);picture.rgba[(y*32+x)*4+3]=255;}
    return picture;
}
int CraftIcon(const std::string& craft, hitmarker::TargetKind target, bool person, bool building) {
    auto& icons = S().icons;
    int icon=target==hitmarker::kEXTRACTOR
        ?icons.Find(UpgradedExtractor(craft)?"craft.extractor_upgraded":"craft.extractor")
        :icons.Find("craft."+craft);
    if(!icon&&!craft.empty()) {
        char base[64]={};DefinitionText(craft.c_str(),"GameObjectClass","baseName",base,sizeof(base));
        icon=icons.Find("craft."+Id(base));
    }
    if(!icon&&!craft.empty()) {
        char texture[64]={};DefinitionText(craft.c_str(),"GameObjectClass","unitIcon",texture,sizeof(texture));
        icon=icons.FindTexture(texture);
    }
    if(!icon) icon=KindIcon(craft,false);
    if(icon) return icon;
    if(person||target==hitmarker::kPILOT) return icons.Find("craft.pilot");
    if(building||target==hitmarker::kBUILDING) return icons.Find("craft.building");
    return icons.Find("craft.generic");
}
Snapshot Capture(int h){Snapshot out;if(!h)return out;char odf[64]={},cls[64]={},name[64]={};
    GetObjInfo(h,Get_CFG,odf);CleanODFName(odf);GetObjInfo(h,Get_GOClass,cls);out.craft=Id(odf);
    const bool human=IsPlayer(h)!=0;
    if(human){const char*raw=GetPlayerName(h);if(raw)out.name=std::string(raw,strnlen(raw,128));}
    if(out.name.empty()&&!out.craft.empty()){DefinitionText(odf,"GameObjectClass","unitName",name,sizeof(name));out.name=name;}
    const bool person=IsPerson(h)!=0,building=IsBuilding(h)!=0;
    const auto target=hitmarker::KillTarget(hitmarker::TargetOf(person,building,IsCraftButNotPerson(h)!=0,cls),cls);
    if(out.name.empty()){static const char*const names[]={"AI Combat Unit","Service Unit","AI Pilot","Building","Extractor","Unknown Unit"};out.name=human?"Unknown Player":names[target];}
    out.name=SafeName(out.name);
    out.craftIcon=CraftIcon(out.craft,target,person,building);
    out.known=!out.craft.empty();return out;
}
std::string NativeOdfId(const char* raw){
    if(!raw)return {};const size_t length=strnlen(raw,64);if(!length||length>=64)return {};
    char name[64]={};std::memcpy(name,raw,length);CleanODFName(name);return Id(name);
}
std::string CategoryKey(const std::string&category){switch(hitmarker::WeaponCategory(category)){
    case hitmarker::Gun:return "gun";case hitmarker::Cannon:return "cannon";case hitmarker::Rocket:return "rocket";case hitmarker::Mortar:return "mortar";default:return {};}}
std::string DamageSourceOdf(int source){char odf[64]={};if(!source)return {};
#if defined(VRV_PUBLIC_185)
    Vrv185GetEntityOdf(source,odf,sizeof(odf));
#else
    GetObjInfo(source,Get_ODF,odf);
#endif
    return NativeOdfId(odf);
}
bool OrdnanceExplosion(const std::string&ord,const std::string&source){
    if(ord.empty()||source.empty())return false;auto&cache=S().explosions;
    auto it=cache.find(ord);
    if(it==cache.end()){
        std::vector<std::string> names;
        for(const char*key:{"xplGround","xplVehicle","xplBuilding","xplPerson"}){char name[64]={};
            DefinitionText(ord.c_str(),"OrdnanceClass",key,name,sizeof(name),"OrdnanceClass");
            const auto id=NativeOdfId(name);if(!id.empty())names.push_back(id);}
        if(cache.size()>=256)return std::find(names.begin(),names.end(),source)!=names.end();
        it=cache.emplace(ord,std::move(names)).first;
    }
    return std::find(it->second.begin(),it->second.end(),source)!=it->second.end();
}
const Weapon* ReadWeapon(const std::string&id){
    if(id.empty())return nullptr;auto it=S().weapons.find(id);
    if(it==S().weapons.end()&&S().weapons.size()<256){char source[64]={},category[64]={},name[64]={},reticle[64]={},object[64]={};
        DefinitionText(id.c_str(),"WeaponClass","ordName",source,sizeof(source),"WeaponClass");
        DefinitionText(id.c_str(),"WeaponClass","wpnCategory",category,sizeof(category),"WeaponClass");
        DefinitionText(id.c_str(),"WeaponClass","wpnName",name,sizeof(name),"WeaponClass");
        DefinitionText(id.c_str(),"WeaponClass","wpnReticle",reticle,sizeof(reticle),"WeaponClass");
        DefinitionText(id.c_str(),"DispenserClass","objectClass",object,sizeof(object),"WeaponClass");
        it=S().weapons.emplace(id,Weapon{id,NativeOdfId(source),CategoryKey(category),name,Id(reticle),NativeOdfId(object)}).first;
    }
    return it==S().weapons.end()?nullptr:&it->second;
}
bool DispensedSource(std::string object,const std::string&source){
    // Follow actual native dispenser/payload ODFs, including MITS/Seeker's
    // second stage. A matching category or selected slot is not evidence.
    std::set<std::string> seen;
    for(int depth=0;depth<4&&!object.empty()&&seen.insert(object).second;++depth){
        if(object==source)return true;char payload[64]={};
        DefinitionText(object.c_str(),"TripMineClass","payloadName",payload,sizeof(payload));
        object=NativeOdfId(payload);
    }return false;
}
void DescribeWeapon(Snapshot&snap,const Weapon&w){
    snap.weapon=w.name.empty()?w.id:SafeName(w.name);snap.reticle=w.reticle;snap.weaponIcon=S().icons.Find("weapon."+w.id);
    if(!snap.weaponIcon)snap.weaponIcon=S().icons.Find("category."+w.category);
}
Snapshot AtShot(int owner,const std::string&ord){Snapshot snap=Capture(owner);std::vector<Weapon> matches;
    if(ord.empty())return snap;
    for(int slot=0;slot<5;++slot){char weapon[64]={};if(!GetObjInfo(owner,static_cast<ObjectInfoType>(Get_Weapon0ODF+slot),weapon))continue;
        // Native factory/save instances can append .odf and :team. Normalize
        // the engine name before strict IDs and inherited weapon lookups.
        CleanODFName(weapon);
        const auto id=Id(weapon);const auto*w=ReadWeapon(id);
        if(w&&(w->ord==ord||w->id==ord||DispensedSource(w->object,ord)||OrdnanceExplosion(w->ord,ord))&&std::none_of(matches.begin(),matches.end(),[&](const Weapon&old){return old.id==id;}))matches.push_back(*w);
    }
    if(matches.size()==1)DescribeWeapon(snap,matches.front());
    else if(!matches.empty()){const auto&category=matches.front().category;if(!category.empty()&&std::all_of(matches.begin(),matches.end(),[&](const Weapon&w){return w.category==category;})){snap.weapon=category;snap.weaponIcon=S().icons.Find("category."+category);}
        const auto&reticle=matches.front().reticle;
        if(!reticle.empty()&&std::all_of(matches.begin(),matches.end(),[&](const Weapon&w){return w.reticle==reticle;}))snap.reticle=reticle;
    }
    return snap;
}
Snapshot AtSource(int owner,int source,std::string id={}){
    if(!source&&owner){char cls[64]={};GetObjInfo(owner,Get_GOClass,cls);if(combat::SourceOf(cls)==combat::MineSource){source=owner;id=DamageSourceOdf(source);}}
    char cls[64]={};Snapshot snap;bool recorded=false;
    // Blast source has its own native Entity ODF. Recover the launch snapshot
    // through the actual ordnance's xpl* fields, including splash-only victims.
    for(const auto&shot:S().attribution.shots)if(shot.owner==owner&&GetTime()>=shot.at&&GetTime()<=shot.until&&
        (shot.ordnance==id||OrdnanceExplosion(shot.ordnance,id))){
        if(recorded&&(snap.craft!=shot.attacker.craft||snap.weapon!=shot.attacker.weapon||snap.reticle!=shot.attacker.reticle)){snap=Snapshot();break;}
        snap=shot.attacker;recorded=true;
    }
    if(!recorded)snap=AtShot(owner,id);
    // Mines are gameobjects, so their damage can arrive without PostBulletInit.
    // Use the exact native mine identity (or inherited base), not a SPEC guess.
    if(source)GetObjInfo(source,Get_GOClass,cls);
    if(combat::SourceOf(cls)==combat::MineSource){
        std::string weapon=combat::MineWeapon(id.c_str());
        if(weapon.empty()){char base[64]={};DefinitionText(id.c_str(),"GameObjectClass","baseName",base,sizeof(base));weapon=combat::MineWeapon(NativeOdfId(base).c_str());}
        if(!HasWeaponEvidence(snap)&&!weapon.empty())if(const auto*w=ReadWeapon(weapon))DescribeWeapon(snap,*w);
    }
    char ownerClass[64]={};if(owner)GetObjInfo(owner,Get_GOClass,ownerClass);
    const auto kind=combat::SourceOf(ownerClass);
    if(kind==combat::BomberSource){snap.methodIcon=S().icons.Find("weapon.bomber");if(snap.weapon.empty())snap.weapon="Bomber";}
    else if(kind==combat::TowerSource){
        if(snap.craftIcon==S().icons.Find("craft.ibgtow")&&snap.craftIcon)snap.methodIcon=S().icons.Find("weapon.ibgtow");
        else if(snap.craftIcon==S().icons.Find("craft.fbspir")&&snap.craftIcon)snap.methodIcon=S().icons.Find("weapon.fbspir");
        if(snap.weapon.empty())snap.weapon=snap.name;
    }
    return snap;
}
void OnShot(int owner,const char*ord,float lifespan){if(GetCurWorld()!=0||!S().settings.On(Enabled))return;const auto id=NativeOdfId(ord);if(!id.empty())S().attribution.Fire(owner,id,AtShot(owner,id),GetTime(),lifespan);}
void OnOrdnance(int owner,int victim,const char*ord){if(GetCurWorld()!=0||!S().settings.On(Enabled))return;
    auto&a=S().attribution;const auto id=NativeOdfId(ord);const auto now=GetTime();
    const bool observed=a.HasShot(owner,id,now);a.Hit(owner,victim,id,now);
    // The native hit itself supplies the actual ordnance even if no bullet
    // initialization was observed (pre-enable shots and non-bullet weapons).
    // Match that exact ODF against equipped weapons; never read selection.
    // A conflicting recorded launch remains ambiguous, rather than being
    // silently replaced by the attacker's newer equipment at impact time.
    if(!observed&&!id.empty())a.Source(owner,victim,AtShot(owner,id),now);
}
void OnDamage(int owner,int victim,int source,float value){
    if(GetCurWorld()!=0||!S().settings.On(Enabled)||value==0)return;
    auto& attribution=S().attribution;
    const auto now=GetTime();
    if(!std::isfinite(value)||value<0){attribution.Damage(owner,victim,{},now,value);return;}
    auto odf=DamageSourceOdf(source);
    attribution.Damage(owner,victim,odf,now,value);
    attribution.Source(owner,victim,AtSource(owner,source,std::move(odf)),now);
}
bool NonCombat(int h){char cls[64]={};GetObjInfo(h,Get_GOClass,cls);return hitmarker::NeverKilled(cls);}
// Object creation runs on the simulation path. Keep only the kind and its
// classification for the UI, since the object can be gone by the next tick.
void MeetKind(int h) {
    State& s=S();
    if(GetCurWorld()!=0||!s.started||!s.settings.On(Enabled)||IsNetworkOn()||!GetTeamNum(h)||s.met.size()>=kMAX_ICONS) return;
    char odf[64]={},cls[64]={};
    GetObjInfo(h,Get_CFG,odf);CleanODFName(odf);
    auto kind=Id(odf);
    if(kind.empty()||kind.compare(0,10,"vrv_wreck_")==0||s.met.count(kind)) return;
    GetObjInfo(h,Get_GOClass,cls);
    if(hitmarker::NeverKilled(cls)) return;
    const bool person=IsPerson(h)!=0,building=IsBuilding(h)!=0;
    const auto target=hitmarker::KillTarget(hitmarker::TargetOf(person,building,IsCraftButNotPerson(h)!=0,cls),cls);
    if(target==hitmarker::kOTHER) return;
    s.met.insert(kind);
    s.pendingKinds.push_back({std::move(kind),target,person,building});
}
void OnObject(int h,bool added){S().attribution.Forget(h,added);if(added)MeetKind(h);}
void OnKill(const combat::Kill&event,int victim,int killer){State&s=S();if(GetCurWorld()!=0||!s.started||!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Killfeed)||NonCombat(victim))return;
    combat::Kill k=event;{char cls[64]={};GetObjInfo(victim,Get_GOClass,cls);k.target=hitmarker::KillTarget(k.target,cls);}
    // T-745: the local player's hot combo, counted before the event filters:
    // a hidden row still says the next visible one is 3x. A death clears it.
    if(k.victim.local&&k.victim.id)s.combo.Died(k.victim.id);
    const auto credited=combat::WithCredit(k);
    const int combo=credited.killer.local&&credited.killer.id&&k.confirmed&&!credited.suicide
        ?s.combo.Hit(credited.killer.id,k.time,k.lifetime):0;
    const bool network=IsNetworkOn();const bool spectator=GetPlayerHandle(GetLocalPlayerTeamNumber())==0;
    if(!Eligible(s.settings,k,network,spectator)){
        if(s.settings.On(Trace)&&s.trace-->0){char odf[64]={};GetObjInfo(victim,Get_CFG,odf);VrvLog("Killfeed: not shown: %s result=%s actor=%llu local=%d",odf,ResultName(ResultOf(k)),k.killer.id,(int)k.killer.local);}
        return;}
    Entry e;e.event=k;e.victim=Capture(victim);e.combo=combo;
    if(network){
        // Eligibility limits network rows to the local player's confirmed
        // death or bailout; that player's killer and weapon are shared world-0
        // evidence, while hidden remote deaths are never shown.
        e.killer=s.attribution.Kill(victim,killer,k.time);
        if(!e.killer.known){e.killer=k.killer.id?AtSource(killer,0):Snapshot();if(!k.killer.id){e.killer.name="Environment";e.killer.craftIcon=s.icons.Find("craft.environment");}}
        if(e.killer.name.empty()) e.killer.name=k.killer.human&&k.killer.id?Capture(killer).name:"Unknown cause";
    }else {
        e.killer=s.attribution.Kill(victim,killer,k.time);
        // The confirmed callback still identifies its killer object when a
        // projectile/weapon snapshot is unavailable. Retain that object's real
        // craft icon; never invent a weapon or read the selected weapon mask.
        if(!e.killer.known){e.killer=k.killer.id?AtSource(killer,0):Snapshot();if(!k.killer.id){e.killer.name="Environment";e.killer.craftIcon=s.icons.Find("craft.environment");}}
    }
    if(k.credit.id){const int h=GetPlayerHandle(k.credit.team);if(h&&IsPlayer(h))e.killer.name=Capture(h).name;}
    // T-1078: the first kill of a kind with no picture reads its mesh and
    // rasterizes it (15-172 ms, measured). The frame guard's contract already
    // lists a generated Killfeed icon among the work that never runs on a
    // frame the game has lost, but this path bypassed it. Queue the kind as
    // Object creation does and keep the generic glyph for this row: Prepare
    // draws the picture on the first idle tick once the frames recover, and
    // the row takes it with the next rebuild. Healthy frames are unchanged.
    if(vrv::perf::Slow()) { MeetKind(victim); MeetKind(killer); }
    else { DrawKind(e.victim); DrawKind(e.killer); }
    // The configuration has one control per icon: a kind new to it rebuilds it.
    if(s.icons.entries.size()!=s.builtIcons)s.dirty=true;
    const auto method=e.killer.weapon,reticle=e.killer.reticle,kind=e.victim.craft;
    const auto texture=[&s](int i,const char*none){return i>0&&i<static_cast<int>(s.icons.entries.size())?s.icons.entries[i].texture:std::string(none);};
    const auto icon=texture(e.victim.craftIcon,"?"),killerKind=e.killer.craft,killerIcon=texture(e.killer.craftIcon,"?"),methodIcon=texture(e.killer.methodIcon,"-");
    if(s.queue.Push(std::move(e),s.settings,network,spectator)&&s.settings.On(Trace)&&s.trace-->0)
        VrvLog("Killfeed: life=%llu result=%s at=%.3f actor=%llu victim=%llu network=%d rows=%u weapon=%s reticle=%s kind=%s icon=%s killer=%s killericon=%s method=%s",k.lifetime,ResultName(ResultOf(k)),k.time,k.killer.id,k.victim.id,network,(unsigned)s.queue.rows.size(),method.c_str(),reticle.c_str(),kind.c_str(),icon.c_str(),killerKind.c_str(),killerIcon.c_str(),methodIcon.c_str());
}
void SyncHooks(){auto&h=combat::Hooks();if(S().settings.On(Enabled)){h.kill=&OnKill;h.ordnance=&OnOrdnance;h.damage=&OnDamage;h.shot=&OnShot;h.object=&OnObject;h.reset=&Reset;}
    else if(h.kill==&OnKill)h=combat::Observers();}
struct Row {int field=-1;std::string label,value,action;};
std::string Value(int i,const Settings&s=S().settings){if(i==Preset)return PresetNames[static_cast<int>(s[Preset])];if(i==Position)return s.On(Position)?"Upper left":"Upper right (below target view)";if((i>=FriendlyColour&&i<=AiColour)||i==OwnColour)return ColourNames[static_cast<int>(s.value[i])];if(i==Font){const char*const fonts[]={"Tiny","Small","Medium"};return fonts[static_cast<int>(s[Font])];}
    if(IsSwitch(i))return s.value[i]?"On":"Off";std::ostringstream out;out<<s.value[i];return out.str();}
std::vector<Row> PanelRows(){std::vector<Row> out;for(int i=0;i<FieldCount;++i)if(Fields[i].page==S().section)out.push_back({i,Fields[i].label,Value(i,S().settings),""});
    if(S().section==0){out.push_back({-1,"Load chosen preset (Master stays OFF)","Apply","preset"});out.push_back({-1,"Save Custom preset","Save","savecustom"});out.push_back({-1,"Load Custom preset","Load","custom"});out.push_back({-1,"Restore Defaults (OFF)","Reset","defaults"});}
    if(S().section==6){out.push_back({-1,"Preview native row (isolated)","Preview","preview"});out.push_back({-1,"Clear local display and evidence","Clear","clear"});out.push_back({-1,"Reload edited settings.txt","Reload","reload"});out.push_back({-1,"Reload icons.txt mappings","Reload","icons"});}return out;}
void Refresh(){if(!S().made)return;const auto rows=PanelRows();for(int i=0;i<14;++i){const std::string label=i<static_cast<int>(rows.size())?(S().row==i?"> ":"  ")+rows[i].label:"";
    const bool number=i<(int)rows.size() && NumberField(rows[i].field);
    for(int b=0;b<2+gameprefs::kEDITOR_STEPS;++b){
        const std::string control="VrvKillfeedSettings."+(b<2?std::string(b?"Plus":"Minus")+std::to_string(i):"Step"+std::to_string(gameprefs::EditorStepCode(i,b-2)));
        const bool visible=i<(int)rows.size() && (b<2 || number);
        if(IFace_IsActive(control.c_str())!=visible){if(visible)IFace_Activate(control.c_str());else IFace_Deactivate(control.c_str());}
    }
    IFace_SetString(("vrv.kf.label"+std::to_string(i)).c_str(),uitext::Fit(label,330).c_str());IFace_SetString(("vrv.kf.value"+std::to_string(i)).c_str(),i<static_cast<int>(rows.size())?uitext::Fit(rows[i].value,gameprefs::kEDITOR_TEXT_RIGHT-335).c_str():"");}
    std::string help,defaults="Defaults affect Killfeed only. Page Reset keeps other pages; All Reset turns Master OFF.";
    if(S().row>=0 && S().row<(int)rows.size()) {
        const auto &row=rows[S().row];
        if(row.field>=0){help=FieldHelp(row.field);defaults="Default: "+Value(row.field,Settings())+". Page Reset: "+PageNames[S().section]+". All Reset: Killfeed only.";}
        else if(row.action=="preset")help="Apply the selected template now. Master stays Off until you explicitly enable it.";
        else if(row.action=="savecustom")help="Save these Killfeed settings as the local Custom preset.";
        else if(row.action=="custom")help="Load the saved local Custom preset. Master stays Off until you explicitly enable it.";
        else if(row.action=="defaults")help="Reset every Killfeed setting to its default and turn Master Off.";
        else if(row.action=="preview")help="Show an isolated sample using the current appearance. Does not change damage, scores or real event history.";
        else if(row.action=="clear")help="Clear the local feed, previews and attribution evidence. Saved settings stay as they are.";
        else if(row.action=="reload")help="Read the local Killfeed settings again after an external edit. Invalid settings leave current values intact.";
        else if(row.action=="icons")help="Read local craft and weapon icon mappings again and rebuild the native display.";
    }
    const auto lines=gameprefs::HelpLines(help);
    for(int n=0;n<2;++n)IFace_SetString(("vrv.kf.help"+std::to_string(n)).c_str(),n<(int)lines.size()?iface::Fit(lines[n]).c_str():"");
    IFace_SetString("vrv.kf.defaults",iface::Fit(defaults).c_str());
    IFace_SetString("vrv.kf.status",iface::Fit(S().status).c_str());}
void Changed(){Reset();S().dirty=true;S().settings.Set(Preset,3);SyncHooks();S().status=S().settings.On(Enabled)?"Killfeed enabled; local settings saved.":"Killfeed OFF; local settings saved.";SaveNow();}
// amount: a big step button's -100..+100 in the number's own units (T-649, T-609).
void Action(int row,int direction,int amount=0){auto rows=PanelRows();if(row<0||row>=static_cast<int>(rows.size()))return;State&s=S();s.row=row;const auto&item=rows[row];
    if(amount&&!NumberField(item.field)){Refresh();return;}
    if(item.field>=0){const int field=item.field;const auto&f=Fields[field];s.settings.Set(field,IsSwitch(field)?!s.settings.value[field]:s.settings.value[field]+(amount?amount:direction*f.step));
        if(field==Preset){SaveNow();Refresh();return;}Changed();}
    else if(item.action=="savecustom"){s.status=Write(s.folder/L"custom.txt",Save(s.settings))?"Custom preset saved.":"Custom preset save failed.";}
    else if(item.action=="preset"||item.action=="defaults"||item.action=="custom"||item.action=="reload"){
        Settings next;bool valid=true;if(item.action=="custom"||(item.action=="preset"&&s.settings[Preset]==3))valid=Load(Read(s.folder/L"custom.txt"),next);
        else if(item.action=="reload")valid=Load(Read(s.folder/L"settings.txt"),next);else next=MakePreset(item.action=="defaults"?0:static_cast<int>(s.settings[Preset]));
        if(valid){s.settings=next;if(item.action!="reload")s.settings.Set(Enabled,0);Reset();s.dirty=true;SaveNow();SyncHooks();s.status=s.settings.On(Enabled)?"Settings loaded; Killfeed enabled.":"Settings loaded; Master OFF.";}else s.status="Missing or invalid versioned settings; existing settings retained.";
    }else if(item.action=="clear"){Reset();s.status="Local display cleared.";}
    else if(item.action=="icons"){ReadIcons();Reset();s.status=std::to_string(s.icons.entries.size()-1)+" usable native/custom icon references.";}
    else if(item.action=="preview"){s.preview.Reset();Entry e;e.preview=true;e.event.lifetime=++s.synthetic;e.event.time=GetTime();e.event.victim={2,false,false,false,6};e.event.killer={1,true,true,true,1};e.event.confirmed=e.event.hostile=true;e.event.target=hitmarker::kCOMBAT;
        // T-631: a kill whose weapon the game did not report shows the death skull, never a dash.
        Entry unknown=e;unknown.event.lifetime=++s.synthetic;unknown.event.victim={4,false,false,true,1};unknown.event.killer={3,false,false,false,6};unknown.event.hostile=true;
        unknown.killer={"PREVIEW AI Tank","ivtank","",s.icons.Find("craft.ivtank"),0,true,""};unknown.victim={"PREVIEW AI Scout","ivscout","",s.icons.Find("craft.ivscout"),0,true};s.preview.Push(unknown,s.settings);
        e.killer={"PREVIEW Player","ivscout","AT-Stab",s.icons.Find("craft.ivscout"),s.icons.Find("category.cannon"),true,"gatstab"};e.victim={"PREVIEW AI Tank","ivtank","",s.icons.Find("craft.ivtank"),0,true};s.preview.Push(e,s.settings);s.status="PREVIEW only: no gameplay event, damage or scoring. The skull row: the weapon is unknown.";}
    Refresh();
}
void ResetDefaults(bool all){State&s=S();const Settings defaults;if(all)s.settings=defaults;else{for(int i=0;i<FieldCount;++i)if(Fields[i].page==s.section)s.settings.Set(i,defaults.value[i]);s.settings.Set(Preset,3);}
    Reset();s.dirty=true;SyncHooks();s.status=all?"All Killfeed defaults restored; Master OFF.":"This page reset to defaults; other pages kept.";SaveNow();Refresh();}
void Pressed(int code){if(code==1){Hide();gameprefs::Show(5);}else if(code==2||code==3)ResetDefaults(code==3);else if(code>=10&&code<10+PageCount){S().section=code-10;S().row=0;Refresh();}else if(code>=100&&code<128)Action((code-100)/2,code%2?1:-1);
    else{int row=0,delta=0;if(gameprefs::EditorStep(code,14,row,delta))Action(row,delta<0?-1:1,delta);}}
// Hide the rows on screen: only the controls Render showed, no cascade.
void HideRows(){State&s=S();for(auto&row:s.shown){for(const auto&name:row)IFace_Deactivate(name.c_str());row.clear();}s.signature.clear();}
// Hide the whole tree (before a new configuration, at release).
void HideHud(){State&s=S();if(s.ready)IFace_Deactivate(Root);for(auto&row:s.shown)row.clear();s.signature.clear();}
// Every child of one row leaf (HudConfig) actually emitted for current settings.
std::vector<std::string> LeafChildren(const State&s){
    std::vector<std::string> out;
    const HudControlPlan plan=PlanHudControls(s.settings,s.builtNetworkOnly);
    if(plan.useDeath)out.push_back("Death");
    if(plan.useUnary)out.push_back("OutcomeDeath");
    if(plan.useCause)out.push_back("Cause");
    if(plan.useOwn){out.push_back("OwnLeft");out.push_back("OwnRight");}
    for(size_t j=0;j<s.geometry.widths.size();++j){
        if(plan.useBg)out.push_back("Bg"+std::to_string(j));
        if(plan.useOwn){out.push_back("OwnTop"+std::to_string(j));out.push_back("OwnBottom"+std::to_string(j));}}
    if(plan.useUnary&&plan.useBg)for(int bucket=1;bucket<=16;++bucket)out.push_back("OutcomeBg"+std::to_string(bucket));
    for(int c=0;c<kNAME_GROUPS;++c){
        if(!NameGroupActive(c,&s.palette))continue;
        if(plan.useUnary)out.push_back("Outcome"+std::to_string(c));
        out.push_back("KName"+std::to_string(c));
        out.push_back("VName"+std::to_string(c));
    }
    for(int slot=0;slot<3;++slot)if(plan.slotEnabled[slot])for(size_t i=0;i<s.icons.entries.size();++i){
        if(plan.killerIconZeroOnly&&slot==0&&i!=0)continue;
        if(CanonicalIconControl(s.icons,slot,i)==static_cast<int>(i))out.push_back(IconControl(slot,static_cast<int>(i)));
    }
    if(plan.useReticles)for(size_t i=0;i<s.reticles.size();++i)
        if(CanonicalReticleControl(s.reticles,i)==static_cast<int>(i))out.push_back("Ret"+std::to_string(i));
    return out;
}
// Once after a configuration runs: the root and every row leaf stay shown,
// every child hidden. From then on a row shows and hides single children;
// showing a parent would re-activate all of its children.
void ClearRows(){State&s=S();IFace_Activate(Root);const auto children=LeafChildren(s);
    const int phaseFirst=UsesFadePhases(s.settings)?0:3;
    for(int r=0;r<s.builtRows;++r)for(int p=phaseFirst;p<4;++p){const std::string leaf=std::string(Root)+'.'+Leaf(r,p);IFace_Activate(leaf.c_str());
        for(const auto&child:children)IFace_Deactivate((leaf+'.'+child).c_str());}
    for(auto&row:s.shown)row.clear();s.signature.clear();}
// Show exactly want in row slot r: hide what is no longer wanted, show what is new.
void ShowRow(size_t r,std::vector<std::string> want){auto&shown=S().shown[r];
    for(const auto&name:shown)if(std::find(want.begin(),want.end(),name)==want.end())IFace_Deactivate(name.c_str());
    for(const auto&name:want)if(std::find(shown.begin(),shown.end(),name)==shown.end())IFace_Activate(name.c_str());
    shown=std::move(want);}
// One decode and tint per style, before the first combat row needs them: the
// row then writes prepared bytes instead of starting cold mid-battle (T-636).
const Raster& SheetRaster(const std::string& sheet){State&s=S();
    const auto found=s.sheetRasters.find(sheet);if(found!=s.sheetRasters.end())return found->second;
    Raster raster;
    // P0-05 / P1-06: Check dependency-verified disk cache BEFORE decoding PNGs via
    // WIC or tinting pixels. Signature hashes raw compressed source bytes + settled
    // tint so any pack, addon, or tint change invalidates deterministically while
    // warm starts skip all 10 WIC decodes and 2.6M pixel tints.
    vrv::prescache::DiskBundleCache diskCache;
    std::string srcDepKey;
    if(!s.folder.empty() && !s.warmStyle.empty()) {
        diskCache.rootDir = s.folder / L"reticlecache-v1";
        diskCache.maxSlots = 32;
        std::string srcSig;
        if(crosshair::ReticleSheetSourceSignature(sheet, srcSig) && !srcSig.empty()) {
            srcDepKey = "kf-sheet-v4|" + s.warmStyle + "|" + sheet + "|" + srcSig;
            std::map<std::string, std::string> cached;
            if(diskCache.Load("sheets", srcDepKey, cached)) {
                const auto itDds = cached.find("dds");
                if(itDds != cached.end() && itDds->second.size() >= 128 && itDds->second.compare(0, 4, "DDS ") == 0) {
                    uint32_t h = 0, w = 0;
                    std::memcpy(&h, itDds->second.data() + 12, 4);
                    std::memcpy(&w, itDds->second.data() + 16, 4);
                    if(w > 0 && h > 0 && w <= 2048 && h <= 2048) {
                        raster.w = static_cast<int>(w);
                        raster.h = static_cast<int>(h);
                        raster.bytes = std::move(itDds->second);
                        return s.sheetRasters.emplace(sheet, std::move(raster)).first->second;
                    }
                }
            }
        }
    }
    crosshair::Picture picture;
    if(crosshair::ReticleSheet(sheet,picture)&&picture.w>0&&picture.h>0&&picture.rgba.size()==static_cast<size_t>(picture.w)*picture.h*4){
        std::string depKey = srcDepKey;
        if(depKey.empty() && !s.folder.empty() && !s.warmStyle.empty()) {
            depKey = "kf-sheet-v2|" + s.warmStyle + "|" + sheet + "|" +
                     std::to_string(picture.w) + "x" + std::to_string(picture.h) + "|" +
                     std::to_string(vrv::prescache::Fnv1a64(picture.rgba.data(), picture.rgba.size()));
            std::map<std::string, std::string> cached;
            if(diskCache.Load("sheets", depKey, cached)) {
                const auto itDds = cached.find("dds");
                if(itDds != cached.end() && !itDds->second.empty()) {
                    raster.w = picture.w; raster.h = picture.h; raster.bytes = itDds->second;
                    return s.sheetRasters.emplace(sheet, std::move(raster)).first->second;
                }
            }
        }
        raster.bytes=crosshair::PictureDds(picture);raster.w=picture.w;raster.h=picture.h;
        if(!depKey.empty() && !raster.bytes.empty()) {
            std::map<std::string, std::string> bundle;
            bundle.emplace("dds", raster.bytes);
            diskCache.Store("sheets", depKey, bundle);
        }
    }
    return s.sheetRasters.emplace(sheet,std::move(raster)).first->second;}
void WarmSheets(bool networkOnly=false){State&s=S();const auto style=(!networkOnly&&s.settings.On(WeaponReticle)&&s.settings.On(WeaponIcon))?crosshair::ReticleStyle():std::string();
    if(style==s.warmStyle)return;s.warmStyle=style;s.sheetRasters.clear();if(style.empty())return;
    const ULONGLONG started=GetTickCount64();size_t sheets=0,bytes=0;std::set<std::string> unique;
    for(const auto&r:s.sprites)unique.insert(r.sheet);
    for(const auto&sheet:unique){const auto&raster=SheetRaster(sheet);if(raster.bytes.empty()||raster.bytes.size()>64*1024*1024-bytes)continue;bytes+=raster.bytes.size();++sheets;}
    VrvLog("Killfeed: prepared %zu reticle sheets, %zu bytes in %llu ms (style %s)",sheets,bytes,GetTickCount64()-started,style.c_str());}
bool BuildHud(const Layout&layout,const std::vector<int>&fitWidths){State&s=S();
    // Eligibility already limits network rows to the local player's death or
    // bailout; render the full row set for those rows instead of pruning
    // killer/weapon/reticle controls.
    const bool networkOnly=false;
    WarmSheets(networkOnly);s.buildFailed=false;const auto started=GetTickCount64();const auto cfg="vrv_killfeed_hud"+std::to_string(s.generation+1)+".cfg";
    // Textures depend on the settings and the selected pack/tint, never on the
    // team palette: a new team re-emits the CFG but reuses every indexed sheet.
    const std::string assets=(!networkOnly&&s.settings.On(WeaponReticle)&&s.settings.On(WeaponIcon))?("ret:"+s.reticleStyle):std::string();
    std::string iconSig;
    iconSig.reserve(s.icons.entries.size()*20);
    for(const auto&e:s.icons.entries){iconSig+=e.key;iconSig+='=';iconSig+=e.texture;iconSig+=';';}
    const std::string family=Save(s.settings)+assets+":net="+std::to_string(networkOnly?1:0)+":"+s.palette.Signature()+":"+std::to_string(layout.scale)+":"+
        std::to_string(layout.cfgScale)+":"+std::to_string(layout.rowHeight)+":"+std::to_string(layout.limitWidth)+":"+
        iconSig+":"+std::to_string(s.reticles.size());
    // layout is the frame (the widest row); the fitted widths only add
    // background buckets to the same configuration.
    std::string key=std::to_string(layout.width)+":"+std::to_string(layout.icon);for(int w:fitWidths)key+=","+std::to_string(w);
    // A temporary dirty flag (new team, preview) must not re-export textures:
    // only an actual asset input change does.
    if(assets!=s.assetFamily){s.assetFamily=assets;s.assetsReady=false;}
    if(!s.assetsReady||!s.drawn.empty()||family!=s.cacheFamily){s.cacheFamily=family;s.hudCache.clear();}
    if(const auto found=s.hudCache.find(key);found!=s.hudCache.end()){
        // P1-07: If this exact cached layout is ALREADY the live native control
        // tree in memory, reuse persistent controls directly with 0 IFace_ExecScaled!
        if(s.ready && s.activeCfg==found->second){
            s.geometry=FrameGeometry(s.settings,layout,fitWidths);s.builtRows=static_cast<int>(s.settings[Rows]);s.builtNetworkOnly=networkOnly;
            s.dirty=false;s.layout=layout;HideRows();return true;
        }
        HideHud();
        if(!UseKillfeedFiles(found->second)){s.status="Cached Killfeed layout unavailable; reload settings.";s.buildFailed=true;s.dirty=false;return false;}
        s.activeCfg=found->second;
        s.geometry=FrameGeometry(s.settings,layout,fitWidths);s.builtRows=static_cast<int>(s.settings[Rows]);s.builtNetworkOnly=networkOnly;
        s.ready=true;s.dirty=false;s.layout=layout;ClearRows();return true;
    }
    HideHud();
    if(s.hudCache.size()>=64){s.status="Killfeed layout cache limit; reload settings to rebuild.";s.buildFailed=true;return false;}
    // Only a new style exports textures. Auto-fit reuses indexed images and
    // at most 64 bucketed CFG variants; steady frames never remount files.
    static uint64_t textureSerial=0;const bool newAssets=!s.assetsReady;
    const auto textureGeneration=newAssets?++textureSerial:textureSerial;
    std::map<std::string,std::string> files;++s.generation;
    if(newAssets){
        s.reticles=s.sprites;for(auto&r:s.reticles)r.texture.clear();
        files.emplace("vrv_kf_extractor.dds",crosshair::PictureDds(ExtractorPicture(false)));
        files.emplace("vrv_kf_extractor_u.dds",crosshair::PictureDds(ExtractorPicture(true)));
        files.emplace("vrv_kf_environment.dds",crosshair::PictureDds(EnvironmentPicture()));
        files.emplace("vrv_kf_craft.dds",crosshair::PictureDds(CraftPicture()));
    }
    const auto deathTexture=DeathTexture(layout);
    if(!s.deathTextures.count(deathTexture))files.emplace(deathTexture,crosshair::PictureDds(DeathRaster(layout)));
    std::set<std::string> sheets;for(const auto&r:s.sprites)sheets.insert(r.sheet);
    size_t textureBytes=0;
    if(newAssets&&!networkOnly&&s.settings.On(WeaponReticle)&&s.settings.On(WeaponIcon))for(const auto&sheet:sheets){
        const auto&raster=SheetRaster(sheet);
        if(raster.bytes.empty()||raster.bytes.size()>64*1024*1024-textureBytes)continue;textureBytes+=raster.bytes.size();
        const std::string texture="vrv_kfr"+std::to_string(textureGeneration)+"_"+sheet;
        files.emplace(texture+".dds",raster.bytes);
        for(auto&r:s.reticles)if(r.sheet==sheet){const int right=(r.u+r.w)*raster.w/r.tw,bottom=(r.v+r.h)*raster.h/r.th;
            r.u=r.u*raster.w/r.tw;r.v=r.v*raster.h/r.th;r.w=right-r.u;r.h=bottom-r.v;r.tw=raster.w;r.th=raster.h;
            if(r.w>0&&r.h>0)r.texture=texture;}
    }
    for(const auto&picture:s.drawn)files.insert(picture);
    const std::string hudCfgText=HudConfig(s.settings,layout,s.icons,s.reticles,&s.palette,fitWidths,networkOnly);
    const size_t controlCount=CountHudControls(hudCfgText);
    files.emplace(cfg,hudCfgText);
    if(!MountKillfeedFiles(files,cfg,s.generation)){s.status="HUD stream unavailable; retry with Advanced > Reload icons.";s.dirty=false;s.buildFailed=true;s.cacheFamily.clear();s.hudCache.clear();s.activeCfg.clear();s.assetsReady=false;return false;}
    s.deathTextures.insert(deathTexture);
    s.drawn.clear();s.builtIcons=s.icons.entries.size();
    size_t uploaded=0;for(const auto&file:files)uploaded+=file.second.size();
    VrvLog("Killfeed: mounted %zu files, %zu bytes, %zu controls in %llu ms (%s%s)",files.size(),uploaded,controlCount,GetTickCount64()-started,newAssets?"assets+cfg":"cfg",networkOnly?",network":"");
    s.geometry=FrameGeometry(s.settings,layout,fitWidths);s.builtRows=static_cast<int>(s.settings[Rows]);s.builtNetworkOnly=networkOnly;
    s.assetsReady=true;
    // Recompute family with finalized s.reticles size so subsequent identical checks hit hudCache.
    s.cacheFamily=Save(s.settings)+assets+":net="+std::to_string(networkOnly?1:0)+":"+s.palette.Signature()+":"+std::to_string(layout.scale)+":"+
        std::to_string(layout.cfgScale)+":"+std::to_string(layout.rowHeight)+":"+std::to_string(layout.limitWidth)+":"+
        iconSig+":"+std::to_string(s.reticles.size());
    s.hudCache[key]=cfg;s.activeCfg=cfg;s.ready=true;s.dirty=false;s.layout=layout;ClearRows();return true;}
// The game's current colour of one team (0 0 0: none readable).
std::array<int,3> TeamColour(int team){int r=0,g=0,b=0;if(team<1||team>kTEAM_GROUPS)return {0,0,0};
    GetFFATeamColor(TEAMCOLOR_TYPE_CURRENT,team,r,g,b);
    if(!r&&!g&&!b)GetFFATeamColor(TEAMCOLOR_TYPE_DEFAULT,team,r,g,b);
    return {r,g,b};}
TeamPalette ReadPalette(){TeamPalette palette;for(int team=1;team<=kTEAM_GROUPS;++team){const auto c=TeamColour(team);palette.Set(team,c[0],c[1],c[2]);}return palette;}
// A team on screen whose colour differs from the configured palette (a change
// of game.teamcolors recolours names live).
bool TeamColourChanged(int team){const State&s=S();if(team<1||team>kTEAM_GROUPS)return false;const auto c=TeamColour(team);
    const bool known=c[0]||c[1]||c[2];
    return known!=s.palette.known[team-1]||(known&&c!=s.palette.rgb[team-1]);}
// The game moves its colour table over more than one tick: each step rebuilt
// the configuration (T-639: two 68 ms hitches). The table is read again until
// it stays the same for kRECOLOUR_SETTLE seconds, then rebuilt once.
constexpr double kRECOLOUR_SETTLE=.25;
void SettleTeamColours(bool changed,double now){State&s=S();
    if(!changed){s.recolourSince=-1;return;}
    const auto table=ReadPalette();
    if(s.recolourSince<0||!table.Same(s.recolour)){s.recolour=table;s.recolourSince=now;return;}
    if(now-s.recolourSince<kRECOLOUR_SETTLE)return;
    s.palette=table;s.recolourSince=-1;s.dirty=true;}
// The frame (the widest row) and every fitted width, for the one configuration.
bool Frame(Viewport&vp,Viewport&reserved,Layout&frame){
    if(!Vrv185GetHudViewport(vp.left,vp.top,vp.right,vp.bottom))return false;
    RuntimeTargetViewRect(reserved.left,reserved.top,reserved.right,reserved.bottom);
    frame=Place(S().settings,vp,RuntimeHudScale(),reserved);return frame.valid;}
bool SameFrame(const Layout&a,const Layout&b){return a.width==b.width&&a.rowHeight==b.rowHeight&&a.icon==b.icon&&a.glyph==b.glyph&&a.scale==b.scale&&a.cfgScale==b.cfgScale&&a.limitWidth==b.limitWidth;}
bool Build(const Layout&frame,Viewport vp,Viewport reserved){return BuildHud(frame,FitWidths(S().settings,vp,RuntimeHudScale(),reserved));}
// Before the first row: the configuration (and the first mission's textures)
// is made while the feed is empty, not when a kill appears (T-639).
// The crosshair pack loads after the mission starts: a style that changes
// while the feed is empty rebuilds here too, not at the first kill.
void Prepare(){State&s=S();
    // T-1066: generating one icon cost the customer 15-172 ms and rebuilding the
    // layout mounted a stream for 187-297 ms, and both must not run while the
    // game's frames are already late. The first layout is still made, so the
    // feed appears even on a machine that never recovers; after that the mounted
    // feed keeps drawing itself and a new kind or style waits for the frames.
    if(vrv::perf::Slow() && s.ready) return;
    const bool networkOnly=false;
    const bool usesReticles=!networkOnly&&s.settings.On(WeaponReticle)&&s.settings.On(WeaponIcon);
    const auto style=usesReticles?crosshair::ReticleStyle():std::string();
    // The first UI tick may precede Crosshairs loading its profile. The
    // empty feed has nothing to display yet, so wait for the real style
    // instead of exporting and mounting a layout we immediately replace.
    if(usesReticles&&style.empty())return;
    if(usesReticles&&style!=s.reticleStyle){s.reticleStyle=style;s.dirty=true;}
    if(s.ready&&s.builtNetworkOnly!=networkOnly)s.dirty=true;
    if((s.buildFailed&&!s.dirty)||IFace_GetInteger("options.entered")||IFace_IsActive("EditMenu"))return;
    if(s.pendingKinds.empty()&&s.ready&&!s.dirty)return;
    Viewport vp,reserved;Layout frame;if(!Frame(vp,reserved,frame))return;
    // At most one encountered kind per idle UI tick. The game's full list of
    // race assets is irrelevant to a match that never creates those objects.
    if(!s.pendingKinds.empty()) {
        auto kind=std::move(s.pendingKinds.front());
        s.pendingKinds.pop_front();
        const auto count=s.icons.entries.size();
        Snapshot picture;
        picture.craft=std::move(kind.odf);
        picture.craftIcon=CraftIcon(picture.craft,kind.target,kind.person,kind.building);
        DrawKind(picture);
        if(s.icons.entries.size()!=count) s.metAt=GetTime();
        return;
    }
    if(!s.ready||s.dirty)s.palette=ReadPalette();
    Build(frame,vp,reserved);}
void Render(){State&s=S();const Queue&queue=s.preview.rows.empty()?s.queue:s.preview;
    if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Killfeed)&&s.preview.rows.empty()){HideRows();return;}
    if(queue.rows.empty()){HideRows();if(s.ready&&!s.buildFailed&&s.icons.entries.size()!=s.builtIcons&&GetTime()-s.metAt>=kMET_SETTLE)s.dirty=true;Prepare();return;}
    if(IFace_GetInteger("options.entered")||IFace_IsActive("EditMenu")){HideRows();return;}
    const bool networkOnly=false;
    const bool usesReticles=!networkOnly&&s.settings.On(WeaponReticle)&&s.settings.On(WeaponIcon);
    const auto style=usesReticles?crosshair::ReticleStyle():std::string();
    if(usesReticles&&style!=s.reticleStyle){s.reticleStyle=style;s.dirty=true;}
    if(s.ready&&s.builtNetworkOnly!=networkOnly)s.dirty=true;
    if(s.buildFailed&&!s.dirty){HideRows();return;}
    Viewport vp,reserved;Layout frame;if(!Frame(vp,reserved,frame)){HideRows();return;}
    const double now=GetTime();std::vector<const Entry*> visible;
    for(const auto&e:queue.rows){if(e.result==PlayerHullLost&&!e.event.bailed&&now-e.event.time<.4)continue;if(Phase(s.settings,now-e.event.time)>=0)visible.push_back(&e);}
    if(!s.settings.On(Newest))std::reverse(visible.begin(),visible.end());if(visible.empty()){HideRows();return;}
    if(!s.ready)s.palette=ReadPalette();
    bool recoloured=false;
    for(const auto* e:visible){const auto credited=combat::WithCredit(e->event);recoloured|=TeamColourChanged(credited.killer.team);recoloured|=TeamColourChanged(e->event.victim.team);}
    SettleTeamColours(recoloured,now);
    int killerChars=1,victimChars=1;
    for(const auto* entry:visible){const auto credited=combat::WithCredit(entry->event);
        const std::string combo=credited.killer.local?ComboText(entry->combo):std::string();
        killerChars=(std::max)(killerChars,static_cast<int>(combo.size()+entry->killer.name.size()));
        int suffix=0;if(s.settings.On(Indicator)){if(entry->result==PlayerHullLost||entry->event.sniped)suffix=7;else if(entry->event.suicide)suffix=7;else if(entry->event.allied)suffix=5;}
        victimChars=(std::max)(victimChars,static_cast<int>(entry->victim.name.size())+suffix);}
    const auto l=Place(s.settings,vp,RuntimeHudScale(),reserved,killerChars,victimChars);if(!l.valid){HideRows();return;}
    // T-1066: a rebuild deferred by the slow-frame guard must not run as a
    // failure (BuildHud drops its caches then); keep the mounted feed and
    // rebuild after the frames recover. The first layout still runs.
    if((s.dirty||!s.ready||!SameFrame(frame,s.layout))&&(!vrv::perf::Slow()||!s.ready))
        if(!Build(frame,vp,reserved))return;
    const Geometry&g=s.geometry;const Fit fit=FitIn(g,l);const float cs=g.cfgScale;const int widest=g.Widest();
    std::string signature=std::to_string(l.x)+','+std::to_string(l.y)+','+std::to_string(fit.start)+','+std::to_string(fit.width);
    for(const auto*e:visible)signature+=':'+std::to_string(e->event.lifetime)+'/'+std::to_string(Phase(s.settings,now-e->event.time));
    if(signature==s.signature)return;
    if(!Vrv185IFaceSetPosition(Root,l.x-CfgPixels(fit.start,cs),l.y)){HideRows();return;}
    // Moves a child inside its row leaf (CFG units -> pixels).
    const auto place=[&](const std::string&name,int x,int y){Vrv185IFaceSetPosition(name.c_str(),CfgPixels(x,cs),CfgPixels(y,cs));};
    for(size_t r=0;r<10;++r){std::vector<std::string> want;
        if(r>=visible.size()||static_cast<int>(r)>=s.builtRows){ShowRow(r,std::move(want));continue;}
        const Entry&e=*visible[r];const int p=Phase(s.settings,now-e.event.time);const std::string branch=std::string(Root)+'.'+Leaf(static_cast<int>(r),p)+'.';
        const auto credited=combat::WithCredit(e.event);
        const Layout rowLayout=s.settings.On(AutoFit)?EntryLayout(s.settings,e,vp,RuntimeHudScale(),reserved):l;
        const Fit rowFit=FitIn(g,rowLayout);const int rowShift=rowFit.start+rowFit.width-widest;
        const char* outcome=OutcomeLabel(e.event);const bool unary=outcome[0]!=0;
        const int kc=NameColour(s.settings,credited.killer,credited.allied||credited.suicide,&s.palette),vc=NameColour(s.settings,e.event.victim,credited.allied||credited.suicide,&s.palette);
        const size_t killerLimit=static_cast<size_t>((std::min)(static_cast<int>(s.settings[NameLength]),rowLayout.killerWidth/rowLayout.glyph));
        const size_t victimLimit=static_cast<size_t>((std::min)(static_cast<int>(s.settings[NameLength]),rowLayout.victimWidth/rowLayout.glyph));
        IFace_SetString(("vrv.kf.killer"+std::to_string(r)).c_str(),SafeName(RowKillerText(e),killerLimit).c_str());IFace_SetString(("vrv.kf.victim"+std::to_string(r)).c_str(),SafeName(RowVictimText(s.settings,e),victimLimit).c_str());
        const int reticleRaw=(!s.builtNetworkOnly&&s.settings.On(WeaponReticle))?FindReticle(s.reticles,e.killer.reticle):-1;
        const int reticle=reticleRaw>=0?CanonicalReticleControl(s.reticles,static_cast<size_t>(reticleRaw)):-1;
        // Reticle preference does not erase a known weapon when the selected
        // pack lacks its sprite/sheet. Keep identified art, then its name.
        const int weaponIcon=s.builtNetworkOnly?0:(s.settings.On(WeaponReticle)&&e.killer.methodIcon?e.killer.methodIcon:
            e.killer.weaponIcon?e.killer.weaponIcon:e.killer.methodIcon);
        const auto cause=(!s.builtNetworkOnly&&reticle<0&&s.settings.On(WeaponName)&&!weaponIcon&&!e.killer.weapon.empty())?SafeName(e.killer.weapon,static_cast<size_t>((std::max)(3,l.icon/7))):std::string();
        IFace_SetString(("vrv.kf.cause"+std::to_string(r)).c_str(),cause.c_str());
        if(!s.builtNetworkOnly&&OwnKillHighlight(s.settings,e)&&rowFit.bucket>=0){const auto j=std::to_string(rowFit.bucket);const int w=g.widths[static_cast<size_t>(rowFit.bucket)];
            for(const auto&edge:{branch+"OwnTop"+j,branch+"OwnBottom"+j,branch+"OwnLeft",branch+"OwnRight"})want.push_back(edge);
            place(branch+"OwnTop"+j,rowFit.start,0);place(branch+"OwnBottom"+j,rowFit.start,g.rowHeight-g.stroke);
            place(branch+"OwnLeft",rowFit.start,0);place(branch+"OwnRight",rowFit.start+w-g.stroke,0);}
        if(unary) {
            const int labelChars=static_cast<int>(std::strlen(outcome))+1;
            const int inset=static_cast<int>(std::ceil(12*rowLayout.cfgScale))+rowLayout.icon;
            const auto actorLimit=static_cast<size_t>((std::max)(3,(rowLayout.width-inset)/rowLayout.glyph-labelChars));
            const auto text=SafeName(e.victim.name,actorLimit)+" "+outcome;
            IFace_SetString(("vrv.kf.cause"+std::to_string(r)).c_str(),text.c_str());
            // Unary parts follow the fitted row's right end.
            want.push_back(branch+"Outcome"+std::to_string(vc));place(branch+"Outcome"+std::to_string(vc),4+rowShift,g.nameY);
            want.push_back(branch+"OutcomeDeath");place(branch+"OutcomeDeath",widest-g.icon-4+(g.icon-g.deathW)/2+rowShift,(g.rowHeight-g.deathH)/2);
            if(s.settings.On(Background)){int bucket=OutcomeBackgroundBucket(s.settings,rowLayout,text);
                while(bucket>1&&g.outcome[static_cast<size_t>(bucket-1)]>rowFit.width)--bucket;
                const auto name=branch+"OutcomeBg"+std::to_string(bucket);want.push_back(name);place(name,widest-g.outcome[static_cast<size_t>(bucket-1)]+rowShift,0);}
        } else {
        if(s.settings.On(Background)&&rowFit.bucket>=0){const auto name=branch+"Bg"+std::to_string(rowFit.bucket);want.push_back(name);place(name,rowFit.start,0);}
        want.push_back(branch+"KName"+std::to_string(kc));want.push_back(branch+"VName"+std::to_string(vc));
        const int chosen[]={s.builtNetworkOnly?0:e.killer.craftIcon,weaponIcon,e.victim.craftIcon};const bool show[]={s.settings.On(KillerIcon),!s.builtNetworkOnly&&s.settings.On(WeaponIcon),s.settings.On(VictimIcon)};
        for(int slot=0;slot<3;++slot)if(show[slot]&&(slot!=1||reticle<0)&&(slot!=1||chosen[slot])){
            const int canon=CanonicalIconControl(s.icons,slot,static_cast<size_t>(chosen[slot]));
            if(canon>=0&&!(s.builtNetworkOnly&&slot==0&&canon!=0))want.push_back(branch+IconControl(slot,canon));
        }
        if(s.settings.On(WeaponIcon)&&reticle<0&&!weaponIcon&&cause.empty()&&s.settings.On(UnknownWeapon))want.push_back(branch+"Death");
        if(!s.builtNetworkOnly&&s.settings.On(WeaponIcon)&&reticle>=0)want.push_back(branch+"Ret"+std::to_string(reticle));
        if(!s.builtNetworkOnly&&!cause.empty()&&s.settings.On(WeaponIcon)&&(!e.killer.weapon.empty()||s.settings.On(UnknownWeapon)))want.push_back(branch+"Cause");
        }
        ShowRow(r,std::move(want));
        const int slide=!s.settings.On(ReducedMotion)&&s.settings[Slide]>0?static_cast<int>((1-Alpha(s.settings,now-e.event.time))*s.settings[Slide]*l.scale):0;
        const int rowX=rowLayout.x-l.x+CfgPixels(fit.start,cs)-CfgPixels(rowFit.start,cs)+slide;
        Vrv185IFaceSetPosition(branch.substr(0,branch.size()-1).c_str(),rowX,static_cast<int>(r)*l.rowHeight);
    }s.signature=signature;
}
} // namespace
std::string PanelConfig(){return SettingsPanelConfig();}
void Begin(){if(GetCurWorld()!=0)return;Release();State&s=S();const auto profile=vrv::profile::Folder();if(profile.empty())return;s.folder=fs::path(profile)/L"Killfeed";s.started=true;
    const auto text=Read(s.folder/L"settings.txt");if(!text.empty()&&!Load(text,s.settings))s.status="Invalid settings version; Killfeed remains OFF.";
    else s.status=s.settings.On(Enabled)?"Killfeed enabled; saved settings loaded.":"Killfeed OFF. General > Master enables gameplay entries.";
    ReadIcons();SyncHooks();
    VrvLog("Killfeed settings: master=%d service=%d humanAI=%d aiAI=%d network=%d trace=%d",s.settings.On(Enabled),s.settings.On(Service),s.settings.On(HumanVsAi),s.settings.On(AiVsAi),IsNetworkOn(),s.settings.On(Trace));}
void Release(){if(GetCurWorld()!=0)return;if(combat::Hooks().kill==&OnKill)combat::Hooks()=combat::Observers();if(S().made)IFace_Deactivate(Panel);HideHud();S()=State();}
void Open(){State&s=S();if(!s.started)return;if(!s.made){if(!DoesFileExist("vrv_killfeed.cfg"))return;IFace_Exec("vrv_killfeed.cfg");s.made=true;}
    IFace_Deactivate("|VrvGamePrefs");IFace_Deactivate("|VrvHudTuner");IFace_Deactivate("|VrvAnnouncer");s.open=true;s.row=0;for(bool&key:s.keys)key=true;IFace_SetInteger("vrv.kf.press",0);IFace_Activate(Panel);Refresh();}
bool Shown(){return S().made&&S().open&&IFace_IsActive(Panel+1);}
void Hide(){if(S().made)IFace_Deactivate(Panel);S().open=false;}
void Update(){State&s=S();if(!s.started||GetCurWorld()!=0)return;const double now=GetTime();if(s.last>=0&&now<s.last)Reset();s.last=now;
    if(Shown()){const int code=IFace_GetInteger("vrv.kf.press");if(code){IFace_SetInteger("vrv.kf.press",0);Pressed(code);}}
    if(!s.settings.On(Enabled)&&s.preview.rows.empty()){HideRows();return;}s.queue.Tick(now,s.settings);s.preview.Tick(now,s.settings);Render();}
void Keyboard(const hudtune::Keys&k){const bool down[]={k.up,k.down,k.left,k.right,k.enter,k.pageUp,k.pageDown,k.back,k.toggle};for(int i=0;i<9;++i){if(down[i]&&!S().keys[i]){
    if(i<2){const int n=static_cast<int>(PanelRows().size());S().row=(S().row+n+(i?1:-1))%n;Refresh();}else if(i<5)Action(S().row,i==2?-1:1);else if(i<7){S().section=(S().section+PageCount+(i==5?-1:1))%PageCount;S().row=0;Refresh();}else Hide();}S().keys[i]=down[i];}}
void Click(int x,int y,int width,int height){const float scale=RuntimeHudScale();if(width<=0||height<=0||!(scale>0))return;float xx=0,yy=0;hudtune::ToPanel(x,y,width,height,scale,false,xx,yy);
    const int code=gameprefs::EditorHit(PanelButtons(),xx,yy);
    if(code){Pressed(code);return;}
    const int row=gameprefs::EditorRowAt(yy,static_cast<int>(PanelRows().size()));
    if(xx>=0 && xx<gameprefs::kEDITOR_STEP_X && row>=0){S().row=row;Refresh();}}
} }
