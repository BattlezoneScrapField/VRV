#pragma once
// Bounded, local HUD state. Only confirmed combat::Kill events enter this queue.
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>
#include "CombatEvents.h"

namespace vrv { namespace killfeed {
enum Field { Enabled,Preset,Rows,Lifetime,Scale,Position,MarginX,MarginY,Newest,
    Humans,Pilots,Combat,Service,Buildings,Other,VehicleLoss,SelfKills,TeamKills,Environment,
    MyKills,MyDeaths,FriendlyEvents,EnemyEvents,AiVsAi,HumanVsAi,PvpOnly,
    FriendlyColour,EnemyColour,NeutralColour,AiColour,FfaNeutral,TeamAccent,
    NameLength,Font,IconSize,RowGap,Background,Opacity,WeaponIcon,KillerIcon,VictimIcon,WeaponName,Indicator,Compact,
    FadeIn,FadeOut,Slide,ReducedMotion,UnknownWeapon,UnknownKiller,Spectators,Priority,Trace,WeaponReticle,Width,RowHeight,AutoFit,OwnHighlight,OwnColour,OwnOpacity,OwnThickness,FieldCount };
struct FieldDef {const char*key;const char*label;int page;double low,high,step,initial;};
inline const FieldDef Fields[FieldCount]={
    {"enabled","Enable Killfeed",0,0,1,1,0},{"preset","Selected preset",0,0,3,1,0},
    {"rows","Maximum rows",0,1,10,1,5},{"lifetime","Entry lifetime seconds",0,1,20,.5,5},
    {"scale","UI scale percent",7,50,200,10,100},{"position","Position (0 upper right, 1 upper left)",0,0,1,1,0},
    {"margin.x","Horizontal margin",7,0,300,5,20},{"margin.y","Vertical margin",7,0,300,5,20},{"newest","Newest first",0,0,1,1,1},
    {"human","Human deaths",1,0,1,1,1},{"pilot","AI pilot deaths",1,0,1,1,1},{"combat","Combat units",1,0,1,1,1},
    {"service","Service units",1,0,1,1,1},{"building","Buildings",1,0,1,1,1},{"other","Other destructible objects",1,0,1,1,0},
    {"vehicle","Human hull loss (pilot not confirmed dead)",1,0,1,1,1},{"self","Self kills",1,0,1,1,1},
    {"teamkill","Team kills",1,0,1,1,1},{"environment","Environmental / unknown causes",1,0,1,1,1},
    {"scope.mine","My kills",2,0,1,1,1},{"scope.deaths","My deaths",2,0,1,1,1},
    {"scope.friendly","Friendly events",2,0,1,1,1},{"scope.enemy","Enemy events",2,0,1,1,1},
    {"scope.aiai","AI versus AI",2,0,1,1,1},{"scope.humanai","Human versus AI",2,0,1,1,1},{"scope.pvp","PvP only",2,0,1,1,0},
    {"colour.friendly","Friendly name colour",3,0,7,1,0},{"colour.enemy","Enemy name colour",3,0,7,1,1},
    {"colour.neutral","Neutral name colour",3,0,7,1,2},{"colour.ai","AI name colour",3,0,7,1,3},
    {"colour.ffa","Neutral colours for unaffiliated actors",3,0,1,1,1},{"colour.teamkill","Accent teamkill / selfkill",3,0,1,1,1},
    {"name.length","Maximum name characters",4,6,32,1,22},{"font","Name font (Tiny / Small / Medium)",4,0,2,1,0},
    {"icon.size","Icon size logical pixels",7,12,40,2,24},{"row.gap","Row spacing",7,0,12,1,4},
    {"background","Show background",4,0,1,1,1},{"opacity","Background opacity percent",4,0,100,5,45},
    {"icon.weapon","Show weapon icon",4,0,1,1,1},{"icon.killer","Show killer craft icon",4,0,1,1,1},
    {"icon.victim","Show victim craft icon",4,0,1,1,1},{"weapon.name","Weapon name fallback",4,0,1,1,1},
    {"indicator","Destruction / death indicator",4,0,1,1,1},{"compact","Compact rows",4,0,1,1,0},
    {"fade.in","Fade in seconds",5,0,1,.05,.1},{"fade.out","Fade out seconds",5,0,2,.1,.4},
    {"slide","Row slide logical pixels",5,0,12,1,0},{"motion.reduced","Reduced motion",5,0,1,1,0},
    {"unknown.weapon","Unknown weapon fallback",6,0,1,1,1},{"unknown.killer","Show unknown killer",6,0,1,1,1},
    {"spectator","Spectator presentation (solo only)",6,0,1,1,0},{"priority","Prefer human deaths in bursts",6,0,1,1,1},
    {"trace","Bounded event trace",6,0,1,1,0},
    {"weapon.reticle","Use weapon reticle from Crosshairs",4,0,1,1,1},
    {"width","Maximum row width logical pixels",7,160,1200,20,420},
    {"row.height","Row height logical pixels",7,18,96,2,28},
    {"width.fit","Fit width to visible names",7,0,1,1,1},
    {"highlight.mine","Highlight my kills",3,0,1,1,1},
    {"highlight.colour","Own kill border colour",3,0,7,1,1},
    {"highlight.opacity","Own kill border opacity percent",3,0,100,5,100},
    {"highlight.width","Own kill border thickness",3,1,4,1,1}
};
// An On/Off field. Fade in (0..1 s in 0.05 steps) is a number, not a switch.
inline bool IsSwitch(int i){return i>=0 && i<FieldCount && Fields[i].low==0 && Fields[i].high==1 && Fields[i].step==1;}
// A field the panel shows as a number, with the -100..+100 buttons (T-649, T-609);
// switches and the named choices (preset, colours, font) are not numbers.
inline bool NumberField(int i){return i>=0 && i<FieldCount && !IsSwitch(i) && i!=Preset && !(i>=FriendlyColour && i<=AiColour) && i!=OwnColour && i!=Font;}
inline const char*const PresetNames[]={"Solo Testing","Competitive 5v5","All Events","Custom"};
inline const char*const PageNames[]={"General","Events","Scope","Colours","Appearance","Timing","Advanced","Geometry"};
inline constexpr int PageCount=static_cast<int>(sizeof(PageNames)/sizeof(PageNames[0]));
struct Settings {
    std::array<double,FieldCount> value{};
    Settings(){for(int i=0;i<FieldCount;++i)value[i]=Fields[i].initial;}
    double operator[](Field f)const{return value[f];}
    bool On(Field f)const{return value[f]!=0;}
    void Set(int f,double v){if(f<0 || f>=FieldCount || !std::isfinite(v))return;value[f]=std::clamp(v,Fields[f].low,Fields[f].high);if(Fields[f].step>=1)value[f]=std::round(value[f]);}
};
inline Settings MakePreset(int preset){Settings s;s.Set(Preset,preset);if(preset==1){
    for(Field f:{Pilots,Combat,Service,Buildings,Other,VehicleLoss,AiVsAi,HumanVsAi})s.Set(f,0);
    s.Set(PvpOnly,1);
}else if(preset==2)s.Set(Other,1);return s;}
inline std::string Save(const Settings&s){std::ostringstream out;out<<"VRV-KILLFEED 1\n";for(int i=0;i<FieldCount;++i)out<<Fields[i].key<<'='<<s.value[i]<<'\n';return out.str();}
inline bool Load(const std::string&text,Settings&out){if(text.size()>32768)return false;std::istringstream in(text);std::string line;if(!std::getline(in,line))return false;if(!line.empty()&&line.back()=='\r')line.pop_back();if(line!="VRV-KILLFEED 1")return false;
    Settings s;while(std::getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();if(line.empty()||line[0]=='#')continue;const auto eq=line.find('=');if(eq==std::string::npos)return false;
        const auto key=line.substr(0,eq);int field=-1;for(int i=0;i<FieldCount;++i)if(key==Fields[i].key){field=i;break;}if(field<0)continue;
        try{size_t end=0;const auto raw=line.substr(eq+1);const double v=std::stod(raw,&end);if(end!=raw.size()||!std::isfinite(v))return false;s.Set(field,v);}catch(...){return false;}}
    out=s;return true;
}
// IFace variable text is data, never a format string or generated CFG code.
// Native fonts do not guarantee Unicode: one '?' per unsupported codepoint.
inline std::string SafeName(const std::string&text,size_t limit=32){limit=std::clamp<size_t>(limit,3,64);std::string out;bool cut=false;
    for(size_t i=0;i<text.size() && i<512;){const unsigned char c=static_cast<unsigned char>(text[i++]);if(c<32 || c==127)continue;
        if(c=='^'){if(i<text.size() && text[i]>='0'&&text[i]<='9')++i;continue;}
        char next=static_cast<char>(c);if(c>=128){next='?';while(i<text.size()&&(static_cast<unsigned char>(text[i])&0xc0)==0x80)++i;}
        if(c=='%'||c=='"'||c=='\\'||c=='{'||c=='}'||c==';')next='_';if(out.size()>=limit){cut=true;break;}out+=next;}
    if(text.size()>512)cut=true;if(cut && out.size()>=3)out.replace(out.size()-3,3,"...");return out.empty()?"Unknown":out;
}
inline std::string Id(std::string s){if(s.size()>63)return {};for(char&c:s){if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');if(!(c>='a'&&c<='z')&&!(c>='0'&&c<='9')&&c!='_'&&c!='-'&&c!='.')return {};}
    if(s.size()>4&&s.substr(s.size()-4)==".odf")s.resize(s.size()-4);if(s.find("..")!=std::string::npos)return {};return s;}
struct Icon {std::string key,texture;};
// The registry, then each kind a mission's kills bring (T-647). A row has a control
// per icon, so they come as they are needed.
constexpr size_t kMAX_ICONS=256;
struct Icons {
    std::vector<Icon> entries={{"unknown",""}};
    // The caller validates the referenced native resource once at admission.
    bool Add(const std::string&key,const std::string&texture){if(entries.size()>=kMAX_ICONS||Id(key).empty()||Id(texture).empty())return false;for(auto&e:entries)if(e.key==key){e.texture=texture;return true;}entries.push_back({key,texture});return true;}
    int Find(const std::string&key)const{for(size_t i=1;i<entries.size();++i)if(entries[i].key==key)return static_cast<int>(i);return 0;}
    int FindTexture(std::string texture)const{texture=Id(texture);if(texture.size()>4&&(texture.substr(texture.size()-4)==".tga"||texture.substr(texture.size()-4)==".dds"))texture.resize(texture.size()-4);
        for(size_t i=1;i<entries.size();++i)if(entries[i].texture==texture&&entries[i].key.rfind("craft.",0)==0)return static_cast<int>(i);return 0;}
};
enum Result {HumanDied,AiPilotDied,PlayerHullLost,CombatLost,ServiceLost,BuildingLost,OtherLost};
inline Result ResultOf(const combat::Kill&k){if(k.humanDeath)return HumanDied;if(k.victim.human)return PlayerHullLost;if(k.sniped||k.target==hitmarker::kPILOT)return AiPilotDied;
    if(k.target==hitmarker::kCOMBAT)return CombatLost;if(k.target==hitmarker::kSERVICE || k.target==hitmarker::kEXTRACTOR)return ServiceLost;if(k.target==hitmarker::kBUILDING)return BuildingLost;return OtherLost;}
inline const char*ResultName(Result r){static const char*const names[]={"KILLED","PILOT KILLED","HULL LOST","DESTROYED","SERVICE LOST","BUILDING LOST","DESTROYED"};return names[static_cast<int>(r)];}
inline const char* OutcomeLabel(const combat::Kill&event){const auto k=combat::WithCredit(event);
    if(k.bailed)return "Bailed";
    if((k.humanDeath||k.target==hitmarker::kPILOT)&&(k.suicide||!k.killer.id))return "Died";
    return "";}
inline bool Eligible(const Settings&s,const combat::Kill&event,bool network,bool spectator=false){
    const auto k=combat::WithCredit(event);
    if(!s.On(Enabled)||!k.confirmed||!k.lifetime||!std::isfinite(k.time)||k.time<0)return false;
    // No trustworthy public kill-visibility flag exists in the current adapter.
    // Even All Events cannot reveal hidden enemy deaths or private equipment.
    if(network && (!k.victim.local || (!k.humanDeath&&!k.bailed) || spectator))return false;
    if(spectator&&!s.On(Spectators))return false;
    if(k.victim.human&&!k.victim.id)return false;
    if(k.suicide&&!s.On(SelfKills))return false;if(k.allied&&!k.suicide&&!s.On(TeamKills))return false;
    if(!k.killer.id && (!s.On(Environment)||!s.On(UnknownKiller)))return false;
    const Result r=ResultOf(k);const Field filter[]={Humans,Pilots,VehicleLoss,Combat,Service,Buildings,Other};if(!s.On(filter[r]))return false;
    if(s.On(PvpOnly)&&(!k.victim.human||(!k.killer.human && k.killer.id)))return false;
    if(!k.victim.human&&!k.killer.human&&!s.On(AiVsAi))return false;
    if(k.victim.human!=k.killer.human && k.killer.id && !s.On(HumanVsAi))return false;
    if(OutcomeLabel(k)[0]){if(k.victim.local)return s.On(MyDeaths);return k.victim.friendly?s.On(FriendlyEvents):s.On(EnemyEvents);}
    if(k.killer.local)return s.On(MyKills);if(k.victim.local)return s.On(MyDeaths);
    return k.killer.friendly||k.victim.friendly?s.On(FriendlyEvents):s.On(EnemyEvents);
}
struct Snapshot {std::string name,craft,weapon;int craftIcon=0,weaponIcon=0;bool known=false;std::string reticle;int methodIcon=0;};
inline bool HasWeaponEvidence(const Snapshot& s){return !s.weapon.empty()||!s.reticle.empty()||s.weaponIcon>0||s.methodIcon>0;}
struct Shot {int owner=0;std::string ordnance;Snapshot attacker;double at=0,until=0;};
struct Impact {int owner=0;Snapshot attacker;double at=0;bool ordnance=false;};
struct Attribution {
    std::vector<Shot> shots;std::map<int,Impact> impacts;
    void Reset(){shots.clear();impacts.clear();}
    void Forget(int h,bool added){impacts.erase(h);if(added){shots.erase(std::remove_if(shots.begin(),shots.end(),[&](const Shot&s){return s.owner==h;}),shots.end());for(auto it=impacts.begin();it!=impacts.end();)if(it->second.owner==h)it=impacts.erase(it);else ++it;}}
    void Fire(int owner,const std::string&ord,Snapshot snap,double now,double lifespan){if(!owner||ord.empty()||!std::isfinite(now)||!std::isfinite(lifespan)||lifespan<0)return;
        shots.erase(std::remove_if(shots.begin(),shots.end(),[&](const Shot&s){return now>s.until||now<s.at;}),shots.end());
        const double until=now+std::clamp(lifespan,0.,120.);
        for(auto&s:shots)if(s.owner==owner&&s.ordnance==ord&&s.attacker.name==snap.name&&s.attacker.craft==snap.craft&&s.attacker.weapon==snap.weapon&&s.attacker.reticle==snap.reticle){s.until=(std::max)(s.until,until);return;}
        if(shots.size()>=256)shots.erase(shots.begin());shots.push_back({owner,ord,std::move(snap),now,until});}
    Snapshot Find(int owner,const std::string&ord,double now)const{Snapshot result;bool found=false;
        for(const auto&s:shots)if(s.owner==owner&&s.ordnance==ord&&now>=s.at&&now<=s.until){if(found&&(result.craft!=s.attacker.craft||result.weapon!=s.attacker.weapon||result.name!=s.attacker.name||result.reticle!=s.attacker.reticle))return {};result=s.attacker;found=true;}return result;}
    bool HasShot(int owner,const std::string&ord,double now)const{for(const auto&s:shots)if(s.owner==owner&&s.ordnance==ord&&now>=s.at&&now<=s.until)return true;return false;}
    void Hit(int owner,int victim,const std::string&ord,double now){if(!victim)return;impacts.erase(victim);if(impacts.size()>=128)impacts.erase(impacts.begin());impacts[victim]={owner,Find(owner,ord,now),now,true};}
    void Damage(int owner,int victim,const std::string&source,double now,float amount){if(!victim)return;
        if(!std::isfinite(amount)||amount<0){impacts.erase(victim);return;}
        // Native impact effects (for example xioncar) also issue zero-damage
        // callbacks. They cannot kill and must not erase the real impact.
        if(amount==0)return;
        auto it=impacts.find(victim);
        // Mirror Hitmarker's same-impact fallback: a damage source handle is
        // not always an ordnance object. Consume the preceding exact ordnance
        // witness once when this source cannot independently identify a shot.
        if(it!=impacts.end() && it->second.ordnance && it->second.owner==owner && std::abs(it->second.at-now)<.0001 && !HasWeaponEvidence(Find(owner,source,now))){it->second.ordnance=false;return;}
        Hit(owner,victim,source,now);impacts[victim].ordnance=false;}
    void Source(int owner,int victim,Snapshot snap,double now){
        // An exact native source can fill a missing bullet witness. It must
        // never replace an already identified weapon from this same hit.
        auto it=impacts.find(victim);
        if(it!=impacts.end()&&it->second.owner==owner&&std::abs(it->second.at-now)<.0001&&!HasWeaponEvidence(it->second.attacker))it->second.attacker=std::move(snap);
    }
    // Native death can follow damage on the next tick. Require the engine's
    // killer and the most recent hit, with a bounded two-second delay.
    Snapshot Kill(int victim,int killer,double now){const auto it=impacts.find(victim);Snapshot result;if(it!=impacts.end()){if(it->second.owner==killer&&now>=it->second.at&&now-it->second.at<=2)result=it->second.attacker;impacts.erase(it);}return result;}
};
struct Entry {combat::Kill event;Snapshot killer,victim;Result result=OtherLost;bool preview=false;int combo=0;};
// T-745: consecutive kills by one actor inside a short window, shown before
// the local player's nickname as 2x, 3x, 4x... while the combo is hot. It is a
// local HUD counter: it never touches damage, scores or the simulation.
struct Combo {
    static constexpr double kWindow=4.0;
    struct State {int count=0;double last=-1;};
    std::map<uint64_t,State> actors;
    // The engine can repeat one confirmed callback: its lifetime counts once.
    std::array<uint64_t,256> seen{};size_t cursor=0;
    void Reset(){actors.clear();seen.fill(0);cursor=0;}
    int Hit(uint64_t actor,double now,uint64_t life=0){if(!actor||!std::isfinite(now))return 0;
        if(life){for(auto id:seen)if(id==life){const auto same=actors.find(actor);return same==actors.end()?0:same->second.count;}seen[cursor++%seen.size()]=life;}
        auto it=actors.find(actor);
        if(it==actors.end()){if(actors.size()>=64)actors.erase(actors.begin());it=actors.emplace(actor,State{}).first;}
        State&state=it->second;
        state.count=(state.last>=0&&now>=state.last&&now-state.last<=kWindow)?state.count+1:1;
        state.last=now;return state.count;}
    void Died(uint64_t actor){if(actor)actors.erase(actor);}
    int Active(uint64_t actor,double now)const{if(!actor||!std::isfinite(now))return 0;
        const auto it=actors.find(actor);if(it==actors.end()||now<it->second.last||now-it->second.last>kWindow)return 0;
        return it->second.count>=2?it->second.count:0;}
};
inline std::string ComboText(int count){return count>=2?std::to_string(count)+"x ":std::string();}
inline bool OwnKillHighlight(const Settings& s,const Entry& entry){
    const auto k=combat::WithCredit(entry.event);
    return s.On(OwnHighlight)&&s[OwnOpacity]>0&&k.confirmed&&k.killer.id&&k.killer.local&&!k.suicide;
}
// The live team colours of the actors on screen. The game's current table is
// the authority (game.teamcolors, teamplay or FFA); configured name colours
// remain only for actors without a team or without a readable colour.
// Every team has its own fixed name group (team N -> group N-1), so a new
// team on screen never changes the HUD configuration (T-639: re-executing it
// cost 45-68 ms per row). Only a real colour change rebuilds it.
constexpr int kTEAM_GROUPS=15,kFALLBACK_GROUP=15,kNAME_GROUPS=16;
struct TeamPalette {
    std::array<std::array<int,3>,kTEAM_GROUPS> rgb{};
    std::array<bool,kTEAM_GROUPS> known{};
    void Set(int team,int r,int g,int b){if(team<1||team>kTEAM_GROUPS)return;known[team-1]=r||g||b;rgb[team-1]={r,g,b};}
    int Slot(int id) const {return id>=1&&id<=kTEAM_GROUPS&&known[id-1]?id-1:-1;}
    bool Same(const TeamPalette&o) const {return known==o.known&&rgb==o.rgb;}
    std::string Signature() const {std::string out;for(int i=0;i<kTEAM_GROUPS;++i){if(!known[i])continue;out+=std::to_string(i+1)+':';for(int c=0;c<3;++c)out+=std::to_string(rgb[i][c])+',';out+=';';}return out;}
};
// Groups 0..14 are teams 1..15; group 15 is the fallback (neutral, or the
// teamkill accent) for actors without a team or a readable team colour.
inline int NameColour(const Settings&s,const combat::Actor&a,bool teamAccent=false,const TeamPalette*teams=nullptr){
    if(teams) {const int slot=teams->Slot(a.team);return slot>=0?slot:kFALLBACK_GROUP;}
    if(teamAccent && s.On(TeamAccent))return 4;
    if(!a.id || (!a.team && s.On(FfaNeutral)))return static_cast<int>(s[NeutralColour]);if(!a.human)return static_cast<int>(s[AiColour]);return static_cast<int>(s[a.friendly?FriendlyColour:EnemyColour]);}
struct Queue {
    std::vector<Entry> rows;
    std::array<uint64_t,512> seen{};size_t cursor=0;double last=-1;
    void Reset(){rows.clear();seen.fill(0);cursor=0;last=-1;}
    void Tick(double now,const Settings&s){if(!std::isfinite(now)||now<0 || (last>=0&&now<last)){Reset();return;}last=now;
        rows.erase(std::remove_if(rows.begin(),rows.end(),[&](const Entry&e){return now<e.event.time||now-e.event.time>=s[Lifetime];}),rows.end());
        if(rows.size()>static_cast<size_t>(s[Rows]))rows.resize(static_cast<size_t>(s[Rows]));}
    bool Push(Entry e,const Settings&s,bool network=false,bool spectator=false){if(!e.preview&&!Eligible(s,e.event,network,spectator))return false;
        if(!std::isfinite(e.event.time)||!e.event.lifetime)return false;
        if(last<0 || e.event.time>=last)Tick(e.event.time,s);
        else if(last-e.event.time>=s[Lifetime])return false;
        for(auto id:seen)if(id==e.event.lifetime)return false;seen[cursor++%seen.size()]=e.event.lifetime;
        if(ResultOf(e.event)==HumanDied)rows.erase(std::remove_if(rows.begin(),rows.end(),[&](const Entry&r){return r.result==PlayerHullLost&&r.event.victim.id==e.event.victim.id&&std::abs(r.event.time-e.event.time)<.6;}),rows.end());
        e.result=ResultOf(e.event);e.killer.name=SafeName(e.killer.name,static_cast<size_t>(s[NameLength]));e.victim.name=SafeName(e.victim.name,static_cast<size_t>(s[NameLength]));
        rows.insert(rows.begin(),std::move(e));std::stable_sort(rows.begin(),rows.end(),[](const Entry&a,const Entry&b){return a.event.time>b.event.time;});
        if(rows.size()>static_cast<size_t>(s[Rows])){
            if(s.On(Priority)&&rows.front().result!=HumanDied){auto it=std::find_if(rows.rbegin(),rows.rend(),[](const Entry&r){return r.result!=HumanDied;});if(it!=rows.rend())rows.erase(std::next(it).base());else rows.pop_back();}
            else rows.pop_back();}
        return true;}
};
inline float Alpha(const Settings&s,double age){if(age<0 || age>=s[Lifetime])return 0;if(s.On(ReducedMotion))return 1;double a=1;
    if(s[FadeIn]>0)a=(std::min)(a,age/s[FadeIn]);if(s[FadeOut]>0)a=(std::min)(a,(s[Lifetime]-age)/s[FadeOut]);return static_cast<float>(std::clamp(a,0.,1.));}
inline int Phase(const Settings&s,double age){const float a=Alpha(s,age);return a<=0?-1:(std::min)(3,static_cast<int>(a*4));}
struct Viewport {int left=0,top=0,right=0,bottom=0;};
// All geometry is in physical pixels. cfgScale is the native loader's scale,
// removed only when emitting CFG coordinates; SetPosition already uses pixels.
struct Layout {int x=0,y=0,width=0,rowHeight=0,icon=0,nameWidth=0,killerWidth=0,victimWidth=0,limitWidth=0,glyph=7;float scale=1,cfgScale=1;bool valid=false;};
// One native configuration carries every fitted width (T-639): two glyphs of
// slack, widened only when the configured width would exceed 32 grid entries.
inline int FitWidthStep(const Layout&l){
    return (std::max)(2*l.glyph,(l.limitWidth+30)/31);
}
inline Layout Place(const Settings&s,Viewport vp,float hudScale,Viewport reserved={},int killerChars=0,int victimChars=0){Layout out;if(vp.right<=vp.left||vp.bottom<=vp.top||!std::isfinite(hudScale)||hudScale<=0)return out;
    const int perRow=(vp.bottom-vp.top)/static_cast<int>(s[Rows]);
    out.cfgScale=hudScale;out.glyph=static_cast<int>(std::ceil((s[Font]<1?7:s[Font]<2?8:10)*hudScale));
    const int textHeight=static_cast<int>(std::ceil(18*hudScale));if(perRow<textHeight)return out;
    const double gap=s.On(Compact)?1:s[RowGap];
    const float fit=static_cast<float>(perRow/(s[IconSize]+gap));
    out.scale=(std::min)(std::clamp(hudScale*static_cast<float>(s[Scale]/100),.5f,6.f),(std::max)(.25f,fit));
    const int rowGap=(std::min)(static_cast<int>(gap*out.scale),perRow-textHeight);
    out.icon=(std::min)(static_cast<int>(s[IconSize]*out.scale),perRow-rowGap);
    out.rowHeight=(std::max)((std::max)(out.icon,textHeight)+rowGap,(std::min)(perRow,static_cast<int>(s[RowHeight]*out.scale)));
    const int available=vp.right-vp.left;const int margin=(std::min)(available/8,static_cast<int>(s[MarginX]*out.scale));
    const int padding=static_cast<int>(std::ceil(24*hudScale));
    const int minimum=out.icon*3+padding+4*out.glyph;
    out.limitWidth=(std::min)(available-margin*2,(std::max)(minimum,static_cast<int>(s[Width]*out.scale)));
    const int maximumCharacters=static_cast<int>(s[NameLength]);
    int k=maximumCharacters,v=maximumCharacters;
    if(s.On(AutoFit)&&killerChars>0&&victimChars>0){
        // Exact names: the SMALL and MEDIUM faces are proportional, so every
        // character reserved above the drawn text is dead black in the row
        // (T-919). The native CFG stays bounded by the fitted width grid.
        k=(std::clamp)(killerChars,1,maximumCharacters);
        v=(std::clamp)(victimChars,1,maximumCharacters);
    }
    const int wanted=(k+v)*out.glyph+out.icon*3+padding;
    if(s.On(AutoFit)){
        // A name shorter than the readable floor keeps the floor, so its
        // columns still exist.
        const int fitted=(std::max)(minimum,(std::min)(wanted,out.limitWidth)),step=FitWidthStep(out);
        out.width=(std::min)(out.limitWidth,((fitted+step-1)/step)*step);
    } else out.width=out.limitWidth;
    // The icon follows the widest row, not the fitted one: every auto-fit
    // width shares one native configuration (T-639).
    out.icon=(std::min)(out.icon,(std::max)(8,out.limitWidth/8));
    const int textSpace=out.width-out.icon*3-padding;if(textSpace<4*out.glyph)return out;
    out.killerWidth=std::clamp(textSpace*k/(k+v),2*out.glyph,textSpace-2*out.glyph);
    out.victimWidth=textSpace-out.killerWidth;
    out.nameWidth=(std::min)(out.killerWidth,out.victimWidth);
    out.x=s.On(Position)?vp.left+margin:vp.right-margin-out.width;
    const int height=static_cast<int>(s[Rows])*out.rowHeight;
    out.y=vp.top+(std::min)(static_cast<int>(s[MarginY]*out.scale),(std::max)(0,vp.bottom-vp.top-height));out.valid=height<=vp.bottom-vp.top;
    const auto overlaps=[&](){return reserved.right>reserved.left&&reserved.bottom>reserved.top&&out.x<reserved.right&&out.x+out.width>reserved.left&&out.y<reserved.bottom&&out.y+height>reserved.top;};
    if(out.valid&&overlaps()){
        const int below=reserved.bottom+static_cast<int>(4*out.scale);
        if(below+height<=vp.bottom)out.y=below;
        else {out.x=vp.left+margin;if(overlaps()){const int above=reserved.top-height-static_cast<int>(4*out.scale);if(above>=vp.top)out.y=above;else out.valid=false;}}
    }
    return out;
}
} }
