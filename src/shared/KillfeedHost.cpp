#include <ScriptUtils.h>
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include "KillfeedHost.h"
#include "KillfeedUi.h"
#include "CrosshairHost.h"
#include "CrosshairSize.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include "MapUtils.h"
#include "ProfilePath.h"
#include "WorkshopBootstrap.h"
#include "VrvLog.h"

namespace vrv { namespace killfeed {
namespace {
namespace fs=std::filesystem;
const char*const Root="|VrvKillfeed",*const Panel="|VrvKillfeedSettings";
struct Weapon {std::string id,ord,category,name,reticle;};
struct State {
    Settings settings;Queue queue,preview;Attribution attribution;Icons icons;
    std::map<std::string,Weapon> weapons;
    std::vector<Reticle> sprites,reticles;std::string reticleStyle,cacheFamily,fallbackTexture;
    std::map<std::string,std::string> hudCache;
    fs::path folder;bool started=false,made=false,open=false,ready=false,dirty=true,buildFailed=false;
    bool keys[9]={};int section=0,row=0,generation=0,trace=200;
    uint64_t synthetic=0;double last=-1;Layout layout;std::string signature,status="Killfeed OFF. Choose a preset, load it, then enable.";
};
State&S(){static State state;return state;}
std::string Read(const fs::path&p){std::ifstream in(p,std::ios::binary);return in?std::string(std::istreambuf_iterator<char>(in),{}):std::string();}
bool Write(const fs::path&p,const std::string&text){if(p.empty())return false;std::error_code ec;fs::create_directories(p.parent_path(),ec);if(ec)return false;
    const auto temp=fs::path(p.wstring()+L".tmp");{std::ofstream out(temp,std::ios::binary|std::ios::trunc);if(!out.write(text.data(),text.size()))return false;}
    return MoveFileExW(temp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;}
std::string Resource(const char*name){size_t n=0;if(!DoesFileExist(name))return {};LoadFile(name,nullptr,n);if(!n||n>65536)return {};std::string out(n,'\0');if(!LoadFile(name,&out[0],n))return {};out.resize(n);return out;}
void SaveNow(){if(!Write(S().folder/L"settings.txt",Save(S().settings)))S().status="Settings save failed; current changes are temporary.";}
void Reset(){S().queue.Reset();S().preview.Reset();S().attribution.Reset();S().signature.clear();}
void ReadIcons(){State&s=S();s.icons=Icons();
    for(const auto&text:{Resource("vrv_killfeed_icons.txt"),Read(s.folder/L"icons.txt")}){std::istringstream in(text);std::string line,key,texture;
        while(std::getline(in,line)){if(line.empty()||line[0]=='#')continue;std::istringstream row(line);if(!(row>>key>>texture))continue;
            key=Id(key);texture=Id(texture);if(key.empty()||texture.empty())continue;
            if(DoesFileExist((texture+".dds").c_str())||DoesFileExist((texture+".tga").c_str()))s.icons.Add(key,texture);}}
    s.sprites=ReadReticles(Resource("sprite.stb"));s.dirty=true;
}
Snapshot Capture(int h){Snapshot out;if(!h)return out;char odf[64]={},cls[64]={},base[64]={},name[64]={};
    GetObjInfo(h,Get_CFG,odf);CleanODFName(odf);GetObjInfo(h,Get_GOClass,cls);out.craft=Id(odf);
    const bool human=IsPlayer(h)!=0;
    if(human){const char*raw=GetPlayerName(h);if(raw)out.name=std::string(raw,strnlen(raw,128));}
    if(out.name.empty()&&!out.craft.empty()){GetODFStringInherited(odf,"GameObjectClass","unitName",name,sizeof(name));out.name=name;}
    const bool person=IsPerson(h)!=0,building=IsBuilding(h)!=0;
    const auto target=hitmarker::TargetOf(person,building,IsCraftButNotPerson(h)!=0,cls);
    if(out.name.empty()){static const char*const names[]={"AI Combat Unit","Service Unit","AI Pilot","Building","Extractor","Unknown Unit"};out.name=human?"Unknown Player":names[target];}
    out.name=SafeName(out.name);out.craftIcon=S().icons.Find("craft."+out.craft);
    if(!out.craftIcon&&!out.craft.empty()){GetODFStringInherited(odf,"GameObjectClass","baseName",base,sizeof(base));out.craftIcon=S().icons.Find("craft."+Id(base));}
    if(!out.craftIcon&&!out.craft.empty()){char texture[64]={};GetODFStringInherited(odf,"GameObjectClass","unitIcon",texture,sizeof(texture));out.craftIcon=S().icons.FindTexture(texture);}
    if(!out.craftIcon){if(person)out.craftIcon=S().icons.Find("craft.pilot");else if(building)out.craftIcon=S().icons.Find("craft.building");}
    out.known=!out.craft.empty();return out;
}
std::string NativeOdfId(const char* raw){
    if(!raw)return {};const size_t length=strnlen(raw,64);if(!length||length>=64)return {};
    char name[64]={};std::memcpy(name,raw,length);CleanODFName(name);return Id(name);
}
std::string CategoryKey(const std::string&category){switch(hitmarker::WeaponCategory(category)){
    case hitmarker::Gun:return "gun";case hitmarker::Cannon:return "cannon";case hitmarker::Rocket:return "rocket";case hitmarker::Mortar:return "mortar";default:return {};}}
Snapshot AtShot(int owner,const std::string&ord){Snapshot snap=Capture(owner);std::vector<Weapon> matches;
    for(int slot=0;slot<5;++slot){char weapon[64]={};if(!GetObjInfo(owner,static_cast<ObjectInfoType>(Get_Weapon0ODF+slot),weapon))continue;
        // Native factory/save instances can append .odf and :team. Normalize
        // the engine name before strict IDs and inherited weapon lookups.
        CleanODFName(weapon);
        const auto id=Id(weapon);if(id.empty())continue;auto it=S().weapons.find(id);
        if(it==S().weapons.end()&&S().weapons.size()<256){char source[64]={},category[64]={},name[64]={},reticle[64]={};
            GetODFStringInherited(weapon,"WeaponClass","ordName",source,sizeof(source),"WeaponClass");GetODFStringInherited(weapon,"WeaponClass","wpnCategory",category,sizeof(category),"WeaponClass");
            GetODFStringInherited(weapon,"WeaponClass","wpnName",name,sizeof(name),"WeaponClass");
            GetODFStringInherited(weapon,"WeaponClass","wpnReticle",reticle,sizeof(reticle),"WeaponClass");
            it=S().weapons.emplace(id,Weapon{id,NativeOdfId(source),CategoryKey(category),name,Id(reticle)}).first;}
        if(it!=S().weapons.end()&&(it->second.ord==ord||it->second.id==ord) && std::none_of(matches.begin(),matches.end(),[&](const Weapon&w){return w.id==id;}))matches.push_back(it->second);
    }
    if(matches.size()==1){const Weapon&w=matches.front();snap.weapon=w.name.empty()?w.id:SafeName(w.name);snap.reticle=w.reticle;snap.weaponIcon=S().icons.Find("weapon."+w.id);if(!snap.weaponIcon)snap.weaponIcon=S().icons.Find("category."+w.category);}
    else if(!matches.empty()){const auto&category=matches.front().category;if(!category.empty()&&std::all_of(matches.begin(),matches.end(),[&](const Weapon&w){return w.category==category;})){snap.weapon=category;snap.weaponIcon=S().icons.Find("category."+category);}
        const auto&reticle=matches.front().reticle;
        if(!reticle.empty()&&std::all_of(matches.begin(),matches.end(),[&](const Weapon&w){return w.reticle==reticle;}))snap.reticle=reticle;
    }
    return snap;
}
void OnShot(int owner,const char*ord,float lifespan){if(GetCurWorld()!=0||!S().settings.On(Enabled)||IsNetworkOn())return;const auto id=NativeOdfId(ord);if(!id.empty())S().attribution.Fire(owner,id,AtShot(owner,id),GetTime(),lifespan);}
void OnOrdnance(int owner,int victim,const char*ord){if(GetCurWorld()==0&&!IsNetworkOn())S().attribution.Hit(owner,victim,NativeOdfId(ord),GetTime());}
void OnDamage(int owner,int victim,int source,float value){if(GetCurWorld()!=0||IsNetworkOn())return;char odf[64]={};if(source)GetObjInfo(source,Get_ODF,odf);CleanODFName(odf);S().attribution.Damage(owner,victim,Id(odf),GetTime(),value);}
void OnObject(int h,bool added){S().attribution.Forget(h,added);}
bool NonCombat(int h){char cls[64]={};GetObjInfo(h,Get_GOClass,cls);return !strcmp(cls,"CLASS_SCRAP")||!strcmp(cls,"CLASS_POWERUP")||!strcmp(cls,"CLASS_SCRAPDEPOSIT");}
void OnKill(const combat::Kill&k,int victim,int killer){State&s=S();if(GetCurWorld()!=0||!s.started||NonCombat(victim))return;
    const bool network=IsNetworkOn();const bool spectator=GetPlayerHandle(GetLocalPlayerTeamNumber())==0;
    if(!Eligible(s.settings,k,network,spectator))return;
    Entry e;e.event=k;e.victim=Capture(victim);
    if(network){
        // The local death itself is known; attacker equipment and hidden AI
        // identity are deliberately omitted until a public-visibility contract exists.
        e.killer.name="Unknown cause";
        if(k.killer.human&&k.killer.id)e.killer.name=Capture(killer).name;
    }else {
        e.killer=s.attribution.Kill(victim,killer,k.time);
        // The confirmed callback still identifies its killer object when a
        // projectile/weapon snapshot is unavailable. Retain that object's real
        // craft icon; never invent a weapon or read the selected weapon mask.
        if(!e.killer.known){e.killer=k.killer.id?Capture(killer):Snapshot();if(!k.killer.id)e.killer.name="Environment";}
    }
    if(s.queue.Push(std::move(e),s.settings,network,spectator)&&s.settings.On(Trace)&&s.trace-->0)
        VrvLog("Killfeed: life=%llu result=%s at=%.3f actor=%llu victim=%llu network=%d rows=%u",k.lifetime,ResultName(ResultOf(k)),k.time,k.killer.id,k.victim.id,network,(unsigned)s.queue.rows.size());
}
void SyncHooks(){auto&h=combat::Hooks();if(S().settings.On(Enabled)){h.kill=&OnKill;h.ordnance=&OnOrdnance;h.damage=&OnDamage;h.shot=&OnShot;h.object=&OnObject;h.reset=&Reset;}
    else if(h.kill==&OnKill)h=combat::Observers();}
struct Row {int field=-1;std::string label,value,action;};
std::string Value(int i,const Settings&s=S().settings){if(i==Preset)return PresetNames[static_cast<int>(s[Preset])];if(i==Position)return s.On(Position)?"Upper left":"Upper right (below target view)";if((i>=FriendlyColour&&i<=AiColour)||i==OwnColour)return ColourNames[static_cast<int>(s.value[i])];if(i==Font){const char*const fonts[]={"Tiny","Small","Medium"};return fonts[static_cast<int>(s[Font])];}
    if(Fields[i].high==1)return s.value[i]?"On":"Off";std::ostringstream out;out<<s.value[i];return out.str();}
std::vector<Row> PanelRows(){std::vector<Row> out;for(int i=0;i<FieldCount;++i)if(Fields[i].page==S().section)out.push_back({i,Fields[i].label,Value(i,S().settings),""});
    if(S().section==0){out.push_back({-1,"Load chosen preset (Master stays OFF)","Apply","preset"});out.push_back({-1,"Save Custom preset","Save","savecustom"});out.push_back({-1,"Load Custom preset","Load","custom"});out.push_back({-1,"Restore Defaults (OFF)","Reset","defaults"});}
    if(S().section==6){out.push_back({-1,"Preview native row (isolated)","Preview","preview"});out.push_back({-1,"Clear local display and evidence","Clear","clear"});out.push_back({-1,"Reload edited settings.txt","Reload","reload"});out.push_back({-1,"Reload icons.txt mappings","Reload","icons"});}return out;}
void Refresh(){if(!S().made)return;const auto rows=PanelRows();for(int i=0;i<14;++i){const std::string label=i<static_cast<int>(rows.size())?(S().row==i?"> ":"  ")+rows[i].label:"";
    for(const char *side:{"Minus","Plus"}){
        const std::string control="VrvKillfeedSettings."+std::string(side)+std::to_string(i);
        const bool visible=i<(int)rows.size();
        if(IFace_IsActive(control.c_str())!=visible){if(visible)IFace_Activate(control.c_str());else IFace_Deactivate(control.c_str());}
    }
    IFace_SetString(("vrv.kf.label"+std::to_string(i)).c_str(),uitext::Fit(label,430).c_str());IFace_SetString(("vrv.kf.value"+std::to_string(i)).c_str(),i<static_cast<int>(rows.size())?uitext::Fit(rows[i].value,300).c_str():"");}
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
void Action(int row,int direction){auto rows=PanelRows();if(row<0||row>=static_cast<int>(rows.size()))return;State&s=S();s.row=row;const auto&item=rows[row];
    if(item.field>=0){const int field=item.field;const auto&f=Fields[field];s.settings.Set(field,f.high==1?!s.settings.value[field]:s.settings.value[field]+direction*f.step);
        if(field==Preset){SaveNow();Refresh();return;}Changed();}
    else if(item.action=="savecustom"){s.status=Write(s.folder/L"custom.txt",Save(s.settings))?"Custom preset saved.":"Custom preset save failed.";}
    else if(item.action=="preset"||item.action=="defaults"||item.action=="custom"||item.action=="reload"){
        Settings next;bool valid=true;if(item.action=="custom"||(item.action=="preset"&&s.settings[Preset]==3))valid=Load(Read(s.folder/L"custom.txt"),next);
        else if(item.action=="reload")valid=Load(Read(s.folder/L"settings.txt"),next);else next=MakePreset(item.action=="defaults"?0:static_cast<int>(s.settings[Preset]));
        if(valid){s.settings=next;if(item.action!="reload")s.settings.Set(Enabled,0);Reset();s.dirty=true;SaveNow();SyncHooks();s.status=s.settings.On(Enabled)?"Settings loaded; Killfeed enabled.":"Settings loaded; Master OFF.";}else s.status="Missing or invalid versioned settings; existing settings retained.";
    }else if(item.action=="clear"){Reset();s.status="Local display cleared.";}
    else if(item.action=="icons"){ReadIcons();Reset();s.status=std::to_string(s.icons.entries.size()-1)+" usable native/custom icon references.";}
    else if(item.action=="preview"){s.preview.Reset();Entry e;e.preview=true;e.event.lifetime=++s.synthetic;e.event.time=GetTime();e.event.victim={2,false,false,false,6};e.event.killer={1,true,true,true,1};e.event.confirmed=e.event.hostile=true;e.event.target=hitmarker::kCOMBAT;
        e.killer={"PREVIEW Player","ivscout","AT-Stab",s.icons.Find("craft.ivscout"),s.icons.Find("category.cannon"),true,"gatstab"};e.victim={"PREVIEW AI Tank","ivtank","",s.icons.Find("craft.ivtank"),0,true};s.preview.Push(e,s.settings);s.status="PREVIEW only: no gameplay event, damage or scoring.";}
    Refresh();
}
void ResetDefaults(bool all){State&s=S();const Settings defaults;if(all)s.settings=defaults;else{for(int i=0;i<FieldCount;++i)if(Fields[i].page==s.section)s.settings.Set(i,defaults.value[i]);s.settings.Set(Preset,3);}
    Reset();s.dirty=true;SyncHooks();s.status=all?"All Killfeed defaults restored; Master OFF.":"This page reset to defaults; other pages kept.";SaveNow();Refresh();}
void Pressed(int code){if(code==1){Hide();gameprefs::Show(5);}else if(code==2||code==3)ResetDefaults(code==3);else if(code>=10&&code<10+PageCount){S().section=code-10;S().row=0;Refresh();}else if(code>=100&&code<128)Action((code-100)/2,code%2?1:-1);}
void HideVariants(){for(int r=0;r<10;++r)for(int p=0;p<4;++p)IFace_Deactivate((std::string(Root)+'.'+Leaf(r,p)).c_str());}
void HideHud(){if(S().ready)IFace_Deactivate(Root);S().signature.clear();}
bool BuildHud(const Layout&layout){State&s=S();HideHud();s.buildFailed=false;const auto cfg="vrv_killfeed_hud"+std::to_string(s.generation+1)+".cfg";
    const std::string family=Save(s.settings)+s.reticleStyle+":"+std::to_string(layout.scale)+":"+
        std::to_string(layout.cfgScale)+":"+std::to_string(layout.rowHeight)+":"+std::to_string(layout.limitWidth);
    const std::string key=std::to_string(layout.width)+":"+std::to_string(layout.killerWidth)+":"+std::to_string(layout.victimWidth);
    if(s.dirty||family!=s.cacheFamily){s.cacheFamily=family;s.hudCache.clear();s.fallbackTexture.clear();}
    if(const auto found=s.hudCache.find(key);found!=s.hudCache.end()){
        if(!UseKillfeedFiles(found->second)){s.status="Cached Killfeed layout unavailable; reload settings.";s.buildFailed=true;s.dirty=false;return false;}
        s.ready=true;s.dirty=false;s.layout=layout;s.signature.clear();IFace_Deactivate(Root);return true;
    }
    if(s.hudCache.size()>=64){s.status="Killfeed layout cache limit; reload settings to rebuild.";s.buildFailed=true;return false;}
    // Only a new style exports textures. Auto-fit reuses indexed images and
    // at most64 bucketed CFG variants; steady frames never remount files.
    static uint64_t textureSerial=0;const bool newAssets=s.fallbackTexture.empty();
    const auto textureGeneration=newAssets?++textureSerial:textureSerial;
    std::map<std::string,std::string> files;++s.generation;
    if(newAssets){
        s.reticles=s.sprites;for(auto&r:s.reticles)r.texture.clear();
        s.fallbackTexture="vrv_kf_unknown"+std::to_string(textureGeneration);
        files.emplace(s.fallbackTexture+".dds",NeutralReticleTexture());
    }
    if(newAssets&&s.settings.On(WeaponReticle)&&s.settings.On(WeaponIcon))for(const char*sheet:crosshair::kRETICLES){
        if(std::none_of(s.reticles.begin(),s.reticles.end(),[&](const Reticle&r){return r.sheet==sheet;}))continue;
        crosshair::Picture picture;if(!crosshair::ReticleSheet(sheet,picture)||picture.w<=0||picture.h<=0||picture.rgba.size()!=static_cast<size_t>(picture.w)*picture.h*4)continue;
        const std::string texture="vrv_kfr"+std::to_string(textureGeneration)+"_"+sheet;
        files.emplace(texture+".dds",crosshair::PictureDds(picture));
        for(auto&r:s.reticles)if(r.sheet==sheet){const int right=(r.u+r.w)*picture.w/r.tw,bottom=(r.v+r.h)*picture.h/r.th;
            r.u=r.u*picture.w/r.tw;r.v=r.v*picture.h/r.th;r.w=right-r.u;r.h=bottom-r.v;r.tw=picture.w;r.th=picture.h;
            if(r.w>0&&r.h>0)r.texture=texture;}
    }
    files.emplace(cfg,HudConfig(s.settings,layout,s.icons,s.reticles,s.fallbackTexture));
    if(!MountKillfeedFiles(files,cfg,s.generation)){s.status="HUD stream unavailable; retry with Advanced > Reload icons.";s.dirty=false;s.buildFailed=true;s.cacheFamily.clear();s.hudCache.clear();s.fallbackTexture.clear();return false;}
    s.hudCache[key]=cfg;s.ready=true;s.dirty=false;s.layout=layout;s.signature.clear();IFace_Deactivate(Root);return true;}
void Render(){State&s=S();const Queue&queue=s.preview.rows.empty()?s.queue:s.preview;
    if(queue.rows.empty()||IFace_GetInteger("options.entered")||IFace_IsActive("EditMenu")){HideHud();return;}
    const auto style=s.settings.On(WeaponReticle)&&s.settings.On(WeaponIcon)?crosshair::ReticleStyle():std::string();
    if(style!=s.reticleStyle){s.reticleStyle=style;s.dirty=true;}
    if(s.buildFailed&&!s.dirty){HideHud();return;}
    Viewport vp;if(!Vrv185GetHudViewport(vp.left,vp.top,vp.right,vp.bottom)){HideHud();return;}
    Viewport reserved;RuntimeTargetViewRect(reserved.left,reserved.top,reserved.right,reserved.bottom);
    const double now=GetTime();std::vector<const Entry*> visible;
    for(const auto&e:queue.rows){if(e.result==PlayerHullLost&&now-e.event.time<.4)continue;if(Phase(s.settings,now-e.event.time)>=0)visible.push_back(&e);}
    if(!s.settings.On(Newest))std::reverse(visible.begin(),visible.end());if(visible.empty()){HideHud();return;}
    int killerChars=1,victimChars=1;
    for(const auto* entry:visible){killerChars=(std::max)(killerChars,static_cast<int>(entry->killer.name.size()));
        int suffix=0;if(s.settings.On(Indicator)){if(entry->result==PlayerHullLost||entry->event.sniped)suffix=7;else if(entry->event.suicide)suffix=7;else if(entry->event.allied)suffix=5;}
        victimChars=(std::max)(victimChars,static_cast<int>(entry->victim.name.size())+suffix);}
    const auto l=Place(s.settings,vp,RuntimeHudScale(),reserved,killerChars,victimChars);if(!l.valid){HideHud();return;}
    if(s.dirty||!s.ready||l.width!=s.layout.width||l.rowHeight!=s.layout.rowHeight||l.scale!=s.layout.scale||l.cfgScale!=s.layout.cfgScale||
       l.killerWidth!=s.layout.killerWidth||l.victimWidth!=s.layout.victimWidth)if(!BuildHud(l))return;
    std::string signature=std::to_string(l.x)+','+std::to_string(l.y);
    for(const auto*e:visible)signature+=':'+std::to_string(e->event.lifetime)+'/'+std::to_string(Phase(s.settings,now-e->event.time));
    if(signature==s.signature)return;
    if(!Vrv185IFaceSetPosition(Root,l.x,l.y)){HideHud();return;}
    IFace_Activate(Root);HideVariants();
    for(size_t r=0;r<visible.size()&&r<10;++r){const Entry&e=*visible[r];const int p=Phase(s.settings,now-e.event.time);const std::string branch=std::string(Root)+'.'+Leaf(static_cast<int>(r),p);
        const std::string ownBorder=branch+".OwnBorder";
        const int kc=NameColour(s.settings,e.event.killer,e.event.allied||e.event.suicide),vc=NameColour(s.settings,e.event.victim,e.event.allied||e.event.suicide);
        const size_t killerLimit=static_cast<size_t>((std::min)(static_cast<int>(s.settings[NameLength]),l.killerWidth/l.glyph));
        const size_t victimLimit=static_cast<size_t>((std::min)(static_cast<int>(s.settings[NameLength]),l.victimWidth/l.glyph));
        std::string victim=e.victim.name;if(s.settings.On(Indicator)){if(e.result==PlayerHullLost)victim+=" [hull]";else if(e.event.sniped)victim+=" [snipe]";else if(e.event.suicide)victim+=" [self]";else if(e.event.allied)victim+=" [TK]";}
        IFace_SetString(("vrv.kf.killer"+std::to_string(r)).c_str(),SafeName(e.killer.name,killerLimit).c_str());IFace_SetString(("vrv.kf.victim"+std::to_string(r)).c_str(),SafeName(victim,victimLimit).c_str());
        const int reticle=s.settings.On(WeaponReticle)?FindReticle(s.reticles,e.killer.reticle):-1;
        const auto cause=!s.settings.On(WeaponReticle)&&s.settings.On(WeaponName)&&!e.killer.weaponIcon&&!e.killer.weapon.empty()?SafeName(e.killer.weapon,static_cast<size_t>((std::max)(3,l.icon/7))):std::string();
        IFace_SetString(("vrv.kf.cause"+std::to_string(r)).c_str(),cause.c_str());
        IFace_Activate(branch.c_str());
        if(OwnKillHighlight(s.settings,e))IFace_Activate(ownBorder.c_str());else IFace_Deactivate(ownBorder.c_str());
        for(int c=0;c<8;++c){IFace_Deactivate((branch+".KName"+std::to_string(c)).c_str());IFace_Deactivate((branch+".VName"+std::to_string(c)).c_str());}
        for(int slot=0;slot<3;++slot)for(size_t i=0;i<s.icons.entries.size();++i)if(IconSlot(s.icons.entries[i],slot))IFace_Deactivate((branch+'.'+IconControl(slot,static_cast<int>(i))).c_str());
        for(size_t i=0;i<s.reticles.size();++i)if(!s.reticles[i].texture.empty())IFace_Deactivate((branch+".Ret"+std::to_string(i)).c_str());
        IFace_Deactivate((branch+".Cause").c_str());
        IFace_Activate((branch+".KName"+std::to_string(kc)).c_str());IFace_Activate((branch+".VName"+std::to_string(vc)).c_str());
        const int chosen[]={e.killer.craftIcon,s.settings.On(WeaponReticle)?0:e.killer.weaponIcon,e.victim.craftIcon};const bool show[]={s.settings.On(KillerIcon),s.settings.On(WeaponIcon),s.settings.On(VictimIcon)};
        for(int slot=0;slot<3;++slot)if(show[slot]&&(slot!=1||reticle<0)&&(slot!=1||chosen[slot]||s.settings.On(UnknownWeapon)))IFace_Activate((branch+'.'+IconControl(slot,chosen[slot])).c_str());
        if(s.settings.On(WeaponIcon)&&reticle>=0)IFace_Activate((branch+".Ret"+std::to_string(reticle)).c_str());
        if(!cause.empty()&&s.settings.On(WeaponIcon)&&(!e.killer.weapon.empty()||s.settings.On(UnknownWeapon))){IFace_Deactivate((branch+".W0").c_str());IFace_Activate((branch+".Cause").c_str());}
        if(!s.settings.On(ReducedMotion)&&s.settings[Slide]>0)Vrv185IFaceSetPosition(branch.c_str(),static_cast<int>((1-Alpha(s.settings,now-e.event.time))*s.settings[Slide]*l.scale),static_cast<int>(r)*l.rowHeight);
    }s.signature=signature;
}
} // namespace
std::string PanelConfig(){return SettingsPanelConfig();}
void Begin(){if(GetCurWorld()!=0)return;Release();State&s=S();const auto profile=vrv::profile::Folder();if(profile.empty())return;s.folder=fs::path(profile)/L"Killfeed";s.started=true;
    const auto text=Read(s.folder/L"settings.txt");if(!text.empty()&&!Load(text,s.settings))s.status="Invalid settings version; Killfeed remains OFF.";ReadIcons();SyncHooks();}
void Release(){if(GetCurWorld()!=0)return;if(combat::Hooks().kill==&OnKill)combat::Hooks()=combat::Observers();if(S().made)IFace_Deactivate(Panel);HideHud();S()=State();}
void Open(){State&s=S();if(!s.started)return;if(!s.made){if(!DoesFileExist("vrv_killfeed.cfg"))return;IFace_Exec("vrv_killfeed.cfg");s.made=true;}
    IFace_Deactivate("|VrvGamePrefs");IFace_Deactivate("|VrvHudTuner");IFace_Deactivate("|VrvAnnouncer");s.open=true;s.row=0;for(bool&key:s.keys)key=true;IFace_SetInteger("vrv.kf.press",0);IFace_Activate(Panel);Refresh();}
bool Shown(){return S().made&&S().open&&IFace_IsActive(Panel+1);}
void Hide(){if(S().made)IFace_Deactivate(Panel);S().open=false;}
void Update(){State&s=S();if(!s.started||GetCurWorld()!=0)return;const double now=GetTime();if(s.last>=0&&now<s.last)Reset();s.last=now;
    if(Shown()){const int code=IFace_GetInteger("vrv.kf.press");if(code){IFace_SetInteger("vrv.kf.press",0);Pressed(code);}}
    if(!s.settings.On(Enabled)&&s.preview.rows.empty()){HideHud();return;}s.queue.Tick(now,s.settings);s.preview.Tick(now,s.settings);Render();}
void Keyboard(const hudtune::Keys&k){const bool down[]={k.up,k.down,k.left,k.right,k.enter,k.pageUp,k.pageDown,k.back,k.toggle};for(int i=0;i<9;++i){if(down[i]&&!S().keys[i]){
    if(i<2){const int n=static_cast<int>(PanelRows().size());S().row=(S().row+n+(i?1:-1))%n;Refresh();}else if(i<5)Action(S().row,i==2?-1:1);else if(i<7){S().section=(S().section+PageCount+(i==5?-1:1))%PageCount;S().row=0;Refresh();}else Hide();}S().keys[i]=down[i];}}
void Click(int x,int y,int width,int height){const float scale=RuntimeHudScale();if(width<=0||height<=0||!(scale>0))return;float xx=0,yy=0;hudtune::ToPanel(x,y,width,height,scale,xx,yy);
    const int code=gameprefs::EditorHit(PanelButtons(),xx,yy);
    if(code){Pressed(code);return;}
    const int row=gameprefs::EditorRowAt(yy,static_cast<int>(PanelRows().size()));
    if(xx>=0 && xx<gameprefs::kEDITOR_MINUS && row>=0){S().row=row;Refresh();}}
} }
