#include "KillfeedUi.h"
#include "KillfeedSprites.h"
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <regex>
#include <fstream>
#include <iterator>
using namespace vrv::killfeed;
namespace combat=vrv::combat;
static int checks=0;
static void Check(bool ok,const char*why){++checks;if(!ok){std::fprintf(stderr,"FAIL Killfeed: %s\n",why);std::exit(1);}}
static Entry Event(uint64_t life,double time){Entry e;e.event.lifetime=life;e.event.time=time;e.event.confirmed=e.event.hostile=true;e.event.target=vrv::hitmarker::kCOMBAT;
    e.event.killer={1,true,true,true,1};e.event.victim={life+100,false,false,false,6};e.killer.name="Player";e.victim.name="AI Tank";return e;}
int main(int argc,char**argv){Settings s;Check(!s.On(Enabled),"default OFF");Settings loaded;Check(Load(Save(s),loaded)&&loaded.value==s.value,"all default fields persist");
    if(argc>2&&argv[2][0]){std::ifstream input(argv[2],std::ios::binary);const std::string bytes(std::istreambuf_iterator<char>(input),{});auto nativeSprites=ReadReticles(bytes);
        Check(!nativeSprites.empty(),"installed native binary sprite table is readable");
        for(auto&r:nativeSprites)r.texture=r.sheet;
        const int at=FindReticle(nativeSprites,"gatstab");Check(at>=0,"native table contains the AT-Stab reticle");const auto&r=nativeSprites[at];
        Check(r.sheet=="ir_cann"&&r.u==0&&r.v==0&&r.w*4==r.tw&&r.h*4==r.th,"installed AT-Stab occupies exactly the first sheet quarter on each axis");
        for(const char*sheet:vrv::crosshair::kRETICLES)Check(std::any_of(nativeSprites.begin(),nativeSprites.end(),[&](const Reticle&sprite){return sprite.sheet==sheet;}),"all ten installed reticle sheets participate in the native table");
        std::printf("PASS: %zu native reticle sprite rectangles\n",nativeSprites.size());
    }
    Check(s.On(WeaponReticle)&&Load("VRV-KILLFEED 1\nenabled=1\n",loaded)&&loaded.On(WeaponReticle),"weapon reticles default on for new and existing version-one settings");
    auto sprites=ReadReticles(TestSprites());Check(sprites.size()==4&&sprites[0].name=="gatstab"&&sprites[0].sheet=="ir_cann"&&sprites[0].u==0&&sprites[0].w==32,"AT-Stab reads the correct native table cell");
    Check(ReadReticles(TestSprites()+"x").empty()&&ReadReticles(std::string(65537,'x')).empty(),"truncated and oversized binary tables rejected");
    Check(ReadReticles(TestSprite("unsafe;cmd","ir_cann",0,0,32,32)).empty()&&ReadReticles(TestSprite("other","badfile",0,0,32,32)).empty(),"unsafe names and sheets outside Crosshairs rejected");
    Check(ReadReticles(TestSprite("bad","ir_cann",120,0,32,32)).empty()&&ReadReticles(TestSprite("bad","ir_cann",0,0,0,32)).empty(),"invalid sprite bounds cannot sample another cell");
    for(auto&r:sprites)r.texture="selected_sheet";
    Check(FindReticle(sprites,"gmaggun")==3&&FindReticle(sprites,"gplstab")==1&&FindReticle(sprites,"missing")==-1&&FindReticle(sprites,"")==-1,"animated sprites use their initial frame; unknowns do not guess");
    const auto reticleCfg=HudConfig(s,Place(s,{0,0,1920,1080},1),Icons(),sprites);
    Check(reticleCfg.find("Image(\"selected_sheet.dds\",32,0,64,32)")!=std::string::npos&&reticleCfg.find("Size(24,12)")!=std::string::npos,"native Image uses end coordinates; wide-reticle aspect survives CFG emission");
    for(int i=0;i<FieldCount;++i){s.Set(i,Fields[i].high);Check(s.value[i]==Fields[i].high,"each upper setting bound");}Check(Load(Save(s),loaded)&&loaded.value==s.value,"all custom fields persist");
    Check(!Load("VRV-KILLFEED 2\n",loaded),"future version rejected");Check(!Load("VRV-KILLFEED 1\nrows=nan\n",loaded),"nonfinite rejected");
    Check(!Load("VRV-KILLFEED 1\nrows=2;evil\n",loaded),"numeric injection rejected");Check(Load("VRV-KILLFEED 1\nrows=999\n",loaded)&&loaded[Rows]==10,"saved rows bounded");
    for(int preset=0;preset<3;++preset)Check(!MakePreset(preset).On(Enabled),"preset application is explicit and stays OFF");
    s=MakePreset(0);s.Set(Enabled,1);Queue q;auto e=Event(1,10);Check(q.Push(e,s),"real solo AI kill eligible");Check(!q.Push(e,s),"same lifetime dedup");
    e=Event(2,10.1);e.event.victim={2,true,false,false,2};Check(q.Push(e,s)&&q.rows.front().result==PlayerHullLost,"human hull is not a human death");
    e=Event(3,10.2);e.event.victim={2,true,false,false,2};e.event.humanDeath=true;Check(q.Push(e,s)&&q.rows.front().result==HumanDied,"human pilot death accepted");
    Check(q.rows.size()==2,"human death replaces paired hull entry");Check(combat::HumanDeath(true,false,true)&&!combat::HumanDeath(true,false,false),"snipe versus ejection contract");
    Check(!combat::HumanDeath(false,true,true),"AI pilot is not human");e=Event(4,10.3);e.event.sniped=true;Check(ResultOf(e.event)==AiPilotDied,"AI snipe is pilot death");
    q.Reset();for(int i=0;i<100;++i)q.Push(Event(100+i,20+i*.001),s);Check(q.rows.size()==5&&q.rows.front().event.lifetime==199,"burst bounded newest first");
    q.Tick(30,s);Check(q.rows.empty(),"expired rows removed");q.Push(Event(300,40),s);q.Tick(1,s);Check(q.rows.empty(),"save/load rewind clears cosmetic evidence");
    Check(q.Push(Event(300,1),s),"same handle in reset session accepted");q.Push(Event(301,1.2),s);q.Push(Event(302,1.1),s);Check(q.rows.front().event.lifetime==301,"out-of-order delivery sorted by event time");
    Check(!q.Push(Event(301,1.2),s),"out-of-order delivery cannot reset dedup");
    auto k=Event(900,50).event;Check(!Eligible(s,k,true),"network hidden AI kill suppressed");k.victim={2,true,false,false,2};k.humanDeath=true;Check(!Eligible(s,k,true),"remote human death is not public by assumption");
    k.victim.local=true;Check(Eligible(s,k,true),"own confirmed network death is observable");Check(!Eligible(s,k,true,true),"network spectator policy fails closed");
    k.humanDeath=false;Check(!Eligible(s,k,true),"own hull loss is not a public human-death confirmation");
    for(auto pair:{std::pair<Field,vrv::hitmarker::TargetKind>{Combat,vrv::hitmarker::kCOMBAT},{Service,vrv::hitmarker::kSERVICE},{Pilots,vrv::hitmarker::kPILOT},{Buildings,vrv::hitmarker::kBUILDING},{Other,vrv::hitmarker::kOTHER}}){
        Settings f=s;f.Set(pair.first,0);auto target=Event(1000,50).event;target.target=pair.second;Check(!Eligible(f,target,false),"target switch filters its own class");}
    k=Event(900,50).event;k.suicide=true;s.Set(SelfKills,0);Check(!Eligible(s,k,false),"suicide filter");s.Set(SelfKills,1);k.suicide=false;k.allied=true;s.Set(TeamKills,0);Check(!Eligible(s,k,false),"teamkill filter");
    k=Event(900,50).event;k.killer={};s.Set(UnknownKiller,0);Check(!Eligible(s,k,false),"unknown killer filter");
    s=MakePreset(1);s.Set(Enabled,1);Check(!Eligible(s,Event(901,50).event,false),"competitive preset excludes routine AI");
    k=Event(902,50).event;k.victim={22,true,false,false,2};k.humanDeath=true;Check(Eligible(s,k,false),"competitive preset genuine human death");
    Check(NameColour(s,{1,true,false,true,9})==s[FriendlyColour],"friend colour does not assume Team1");Check(NameColour(s,{2,true,false,false,1})==s[EnemyColour],"enemy Team1 remains enemy colour");
    Check(NameColour(s,{3,false,false,false,6})==s[AiColour],"AI colour configurable separately");
    Check(SafeName("bad%sn\\\"{;}\x1b\n").find_first_of("%\\\"{};\x1b\n")==std::string::npos,"nickname cannot inject format or CFG/control codes");
    Check(SafeName("^1Player") == "Player","colour escape stripped");Check(SafeName("\xd0\x98\xd0\xb3\xd1\x80\xd0\xbe\xd0\xba")=="?????","unsupported UTF8 has safe glyph fallback");
    Check(SafeName(std::string(200,'a'),12)==std::string(9,'a')+"...","visible name truncation");Check(Id("../evil").empty()&&Id("a;cmd").empty(),"catalog path and command injection rejected");
    Icons icons;Check(icons.Add("weapon.custom_rocket","native_rocket"),"custom mapping without compilation");Check(icons.Find("weapon.custom_rocket")==1,"custom exact weapon mapping");
    Check(!icons.Add("weapon.bad","../escape"),"unsafe asset path rejected");for(int i=0;i<100;++i)icons.Add("craft.unit"+std::to_string(i),"native");Check(icons.entries.size()==64,"icon catalog bounded");
    s=MakePreset(0);s.Set(Enabled,1);Check(Alpha(s,-1)==0&&Alpha(s,s[Lifetime])==0,"alpha outside lifetime");Check(Alpha(s,1)==1&&Alpha(s,4.9)<1,"fade follows elapsed seconds");s.Set(ReducedMotion,1);Check(Alpha(s,.01)==1,"reduced motion is immediate");
    for(auto vp:{Viewport{0,0,1920,1080},Viewport{0,0,3440,1440},Viewport{100,40,1380,760},Viewport{0,0,640,480}}){auto l=Place(s,vp,1);Check(l.valid&&l.x>=vp.left&&l.x+l.width<=vp.right&&l.y>=vp.top,"placement stays inside actual viewport");}
    Check(!Place(s,{0,0,0,0},1).valid,"invalid viewport hidden");
    const auto safe=Place(s,{0,0,1920,1080},1,{1440,40,1920,360});
    Check(safe.valid&&(safe.y>=360 || safe.x+safe.width<=1440),"native target camera gets a stable reserved safe area");
    Settings large=s;large.Set(Rows,10);large.Set(Scale,200);large.Set(IconSize,40);large.Set(RowGap,12);
    const auto fitted=Place(large,{0,0,640,480},2);
    Check(fitted.valid&&fitted.rowHeight*10<=480&&fitted.x+fitted.width<=640,"large valid settings fit small viewports instead of silently losing all rows");
    Check(!Place(large,{0,0,640,480},5).valid,"impossible native font height hides HUD instead of overlapping rows");
    Icons native;native.Add("craft.ivscout","icon_ivscout");native.Add("category.gun","hp_gun");const auto cfg=HudConfig(s,Place(s,{0,0,1920,1080},1),native);
    Check(cfg.find("icon_ivscout.tga")!=std::string::npos&&cfg.find("hp_gun.tga")!=std::string::npos,"HUD draws actual native assets");Check(cfg.find("%s")!=std::string::npos&&cfg.find("UseVar")!=std::string::npos,"names are runtime variable data");
    const auto iconStart=cfg.find("CreateControl(\"K1\"");
    const auto iconBody=cfg.substr(iconStart,cfg.find('}',iconStart)-iconStart);
    Check(iconBody.find("TRANSPARENT")==std::string::npos,"native image controls must draw their background image");
    for(size_t at=cfg.find("CreateControl(");at!=std::string::npos;){
        const auto next=cfg.find("CreateControl(",at+1);
        Check(cfg.substr(at,next==std::string::npos?next:next-at).find("INERT")!=std::string::npos,"every display-only HUD control lets native mouse input pass through");
        at=next;
    }
    const auto unknownStart=cfg.find("CreateControl(\"K0\"");
    const auto unknownBody=cfg.substr(unknownStart,cfg.find('}',unknownStart)-unknownStart);
    Check(unknownBody.find("KfC2P")!=std::string::npos&&unknownBody.find("TRANSPARENT")!=std::string::npos,"unknown glyph has neutral foreground without an opaque white box");
    Check(cfg.find("KfC8P3\"){Foreground(0,245,245,245,255);Background(0,255,255,255,255);")!=std::string::npos,"full-opacity native images have a visible white background tint");
    Check(native.FindTexture("ICON_IVSCOUT.TGA")==native.Find("craft.ivscout"),"inherited unitIcon extension and case normalize to admitted craft texture");
    Check(!native.FindTexture("../icon_ivscout.tga")&&!native.FindTexture("hp_gun.tga"),"untrusted paths and weapon textures cannot impersonate admitted craft icons");
    // CFG dimensions are scaled by IFace_ExecScaled(false), whereas Place and
    // native SetPosition use physical pixels. Check the composed boundary.
    for(float scale:{.75f,1.f,1.5f,1.8f,2.f,3.f})for(int side=0;side<2;++side){
        Settings setting=s;setting.Set(Position,side);
        const auto layout=Place(setting,{0,0,1920,1080},scale,{1440,40,1920,360});
        const auto scaledCfg=HudConfig(setting,layout,native);std::smatch dimensions;
        Check(std::regex_search(scaledCfg,dimensions,std::regex("CreateControl\\(\"VrvKillfeed\",\"STATIC\"\\)\\{[^\\n]*Size\\(([0-9]+),([0-9]+)\\)")),"native HUD root dimensions found");
        const double width=std::stoi(dimensions[1])*scale,height=std::stoi(dimensions[2])*scale;
        Check(layout.x+width<=1921&&layout.y+height<=1081,"composed native scaling keeps full row and victim inside viewport");
        Check(std::abs(width-layout.width)<=scale,"native CFG applies HUD scale exactly once");
    }
    Settings geometry;geometry.Set(AutoFit,0);geometry.Set(Width,300);
    const auto narrow=Place(geometry,{0,0,1920,1080},1);geometry.Set(Width,600);
    const auto wide=Place(geometry,{0,0,1920,1080},1);
    Check(narrow.width==300&&wide.width==600,"manual width controls the actual rendered row");
    geometry.Set(RowHeight,48);const auto tall=Place(geometry,{0,0,1920,1080},1);
    Check(tall.rowHeight==48&&tall.rowHeight>narrow.rowHeight,"row height changes the rendered geometry");
    geometry.Set(AutoFit,1);const auto content=Place(geometry,{0,0,1920,1080},1,{},4,9);
    const auto longNames=Place(geometry,{0,0,1920,1080},1,{},32,32);
    Check(content.width<longNames.width&&content.killerWidth<content.victimWidth,"auto-fit follows each name column instead of reserving two maximum names");
    Check(content.x+content.width==longNames.x+longNames.width,"different content lengths keep the same right edge");
    Check(content.width<=wide.width&&content.killerWidth+content.victimWidth+content.icon*3+24==content.width,"fitted columns stay inside the configured width");
    const auto extreme=Place(geometry,{0,0,1920,1080},1,{},2147483647,2147483647);
    Check(extreme.valid&&extreme.width<=600,"untrusted character counts clamp before bucket arithmetic");
    const auto neutral=NeutralReticleTexture();Check(neutral.size()==148+32*32*4&&neutral.substr(0,4)=="DDS ","neutral reticle is an original bounded DDS");
    int lit=0;bool white=true;for(size_t i=148;i<neutral.size();i+=4)if(neutral[i+3]){++lit;white=white&&static_cast<unsigned char>(neutral[i])==255&&static_cast<unsigned char>(neutral[i+1])==255&&static_cast<unsigned char>(neutral[i+2])==255;}
    Check(white&&lit>20&&lit<512,"neutral reticle has visible white strokes and transparent surroundings");
    const auto weaponStart=cfg.find("CreateControl(\"W0\"");
    const auto weaponBody=cfg.substr(weaponStart,cfg.find('}',weaponStart)-weaponStart);
    Check(weaponBody.find("Image(\"vrv_kf_unknown.dds\")")!=std::string::npos&&weaponBody.find("Text(\"?\")")==std::string::npos,"unknown weapon renders a reticle, never a question-mark glyph");
    Settings own;auto ownEntry=Event(5001,1);
    Check(OwnKillHighlight(own,ownEntry),"confirmed own kill is highlighted by default");
    ownEntry.event.killer.local=false;Check(!OwnKillHighlight(own,ownEntry),"other actors do not inherit own-kill highlight");ownEntry.event.killer.local=true;
    ownEntry.event.suicide=true;Check(!OwnKillHighlight(own,ownEntry),"self kill is not highlighted as an own frag");ownEntry.event.suicide=false;
    ownEntry.event.confirmed=false;Check(!OwnKillHighlight(own,ownEntry),"unconfirmed event cannot show own-kill highlight");ownEntry.event.confirmed=true;
    own.Set(OwnHighlight,0);Check(!OwnKillHighlight(own,ownEntry),"own-kill highlight switch is independent");own.Set(OwnHighlight,1);own.Set(OwnOpacity,0);
    Check(!OwnKillHighlight(own,ownEntry),"zero own-kill opacity hides the outline");
    Check(cfg.find("DefineColorGroup(\"KfOwn3\"){Foreground(0,255,85,75,255);Background(0,255,85,75,255);Gradient(0,255,85,75,255);")!=std::string::npos,
        "own-kill border has red native fill endpoints at full opacity");
    Check(cfg.find("CreateControl(\"OwnBorder\",\"STATIC\")")!=std::string::npos&&cfg.find("ColorGroup(\"KfOwn0\")")!=std::string::npos,
        "own-kill border is present in the faded native row tree");
    int braces=0;bool balanced=true;for(char c:cfg){if(c=='{')++braces;if(c=='}')--braces;balanced=balanced&&braces>=0;}Check(balanced&&braces==0,"complete bounded HUD tree");
    std::array<int,PageCount> count{};for(auto&f:Fields)++count[f.page];count[0]+=4;count[6]+=4;for(int n:count)Check(n<=14,"each settings page fits visible rows");
    const auto panel=SettingsPanelConfig();Check(panel.find("VrvKillfeedSettings")!=std::string::npos,"settings panel generated");
    Attribution a;Snapshot shot{"Shooter","ivscout","Rocket",1,2,true};a.Fire(1,"rocket",shot,10,5);shot.craft="ivtank";
    a.Hit(1,2,"rocket",11);a.Damage(1,2,"",11,10);const auto hit=a.Kill(2,1,11);Check(hit.craft=="ivscout"&&hit.weapon=="Rocket","weapon/craft snapshot survives equipment change before impact");
    a.Fire(1,"rocket",shot,11,5);Check(!a.Find(1,"rocket",12).known,"overlapping shots from different craft fail closed");
    a.Forget(1,false);Check(a.shots.size()==2,"dead owner does not erase already-fired projectile evidence");a.Forget(1,true);Check(a.shots.empty(),"reused owner handle cannot inherit old shots");
    a.Fire(1,"rocket",shot,20,1);Check(!a.Find(1,"rocket",22).known,"expired projectile evidence rejected");a.Hit(1,2,"rocket",20);Check(!a.Kill(2,9,20).known,"actual killer must match evidence");
    a.Hit(1,2,"rocket",20);Check(!a.Kill(2,1,20.1).known,"previous attack cannot name a later kill weapon");a.Hit(1,2,"rocket",20);a.Damage(1,2,"",20,-1);Check(!a.Kill(2,1,20).known,"healing invalidates damage attribution");
    a.Reset();Check(a.shots.empty()&&a.impacts.empty(),"session reset clears attribution");
    a.Fire(1,"rocket",shot,30,5);a.Hit(1,2,"rocket",31);a.Damage(1,2,"unmapped_source",31,10);
    Check(a.Kill(2,1,31).weapon=="Rocket","same-impact ordnance witness survives an unresolved damage-source handle");
    a.Hit(1,2,"rocket",31);a.Damage(1,2,"unmapped_source",31,10);a.Damage(1,2,"unmapped_source",31,10);
    Check(!a.Kill(2,1,31).known,"ordnance witness is consumed once and cannot name a second source-less damage event");
    a.Reset();
    shot.reticle="gatstab";a.Fire(1,"same_ord",shot,30,5);shot.reticle="gplstab";a.Fire(1,"same_ord",shot,30,5);
    Check(!a.Find(1,"same_ord",31).known,"same-name weapons with distinct reticles cannot merge into false attribution");
    std::printf("PASS: %d Killfeed event, attribution, settings and HUD checks\n",checks);
}
