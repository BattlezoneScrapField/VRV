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
int main(int argc,char**argv){Settings s;Check(!s.On(Enabled),"default OFF");
    Combo combo;
    Check(combo.Hit(1,10)==1&&combo.Active(1,10)==0,"the first kill is no multiplier");
    Check(combo.Hit(1,12)==2&&combo.Active(1,12)==2,"the second quick kill is 2x");
    Check(ComboText(2)=="2x "&&ComboText(5)=="5x "&&ComboText(1).empty(),"the feed prefixes 2x and up");
    Check(combo.Hit(1,12.5)==3&&combo.Active(1,12.5)==3,"a third quick kill is 3x");
    Check(combo.Hit(1,20)==1&&combo.Active(1,20)==0,"a cold gap starts the combo again");
    combo.Hit(1,21);Check(combo.Active(1,21)==2,"a new pair inside the window is hot");
    combo.Died(1);Check(combo.Active(1,21)==0,"death clears the multiplier");
    combo.Hit(1,30);combo.Reset();Check(combo.Active(1,30)==0,"save/load clears the multiplier");
    Check(combo.Hit(1,31,900)==1&&combo.Hit(1,31.1,900)==1&&combo.Active(1,31.1)==0,"a repeated confirmed callback does not inflate the combo");Settings loaded;Check(Load(Save(s),loaded)&&loaded.value==s.value,"all default fields persist");
    const auto death=DeathPicture();int covered=0,clear=0,soft=0;
    Check(death.w==34&&death.h==18,"complete supplied 32x16 skull has a clear one-pixel guard instead of cropped edges");
    for(size_t i=0;i<death.rgba.size();i+=4){const auto alpha=death.rgba[i+3];covered+=alpha>0;clear+=alpha==0;soft+=alpha>0&&alpha<255;
        Check(death.rgba[i]==255&&death.rgba[i+1]==255&&death.rgba[i+2]==255,"transparent death glyph never contains an opaque black matte or black antialias fringe");}
    Check(covered>50&&clear>50&&soft==0,"NOAA death texture uses only fully covered or empty pixels");
    for(int y=0;y<death.h;++y)for(int x=0;x<death.w;++x)if(!x||!y||x==death.w-1||y==death.h-1)
        Check(death.rgba[(y*death.w+x)*4+3]==0,"complete skull is surrounded by a transparent guard");
    for(float hud:{.75f,1.f,1.5f,1.8f,2.f,3.f}){
        const auto layout=Place(s,{0,0,1920,1080},hud);const auto logical=DeathDimensions(layout);const auto raster=DeathRaster(layout);
        Check(raster.w==static_cast<int>(logical.first*hud)&&raster.h==static_cast<int>(logical.second*hud),"native death raster matches the physical control size without engine upscaling");
        for(size_t i=3;i<raster.rgba.size();i+=4)Check(raster.rgba[i]==0||raster.rgba[i]==255,"nearest resampling never introduces antialias alpha");
        const std::string outcome="vacuum34_1 Bailed";const int bucket=OutcomeBackgroundBucket(s,layout,outcome);
        const int width=OutcomeBackgroundWidth(layout,bucket);
        Check(width<layout.width&&width>=vrv::uitext::Width(outcome)*hud+layout.icon,"unary background fits its actual name and outcome instead of two actor columns");
    }
    auto bail=Event(7000,10).event;bail.victim=bail.killer;bail.bailed=bail.suicide=true;
    Settings outcomes;outcomes.Set(Enabled,1);
    Check(std::string(OutcomeLabel(bail))=="Bailed"&&Eligible(outcomes,bail,false)&&Eligible(outcomes,bail,true),"confirmed local bailout has explicit text in solo and MPI without claiming pilot death");
    outcomes.Set(MyKills,0);Check(Eligible(outcomes,bail,false),"bailout follows own deaths, not positive own kills");
    outcomes.Set(MyDeaths,0);Check(!Eligible(outcomes,bail,false),"own death scope hides bailouts");outcomes.Set(MyDeaths,1);
    outcomes.Set(SelfKills,0);Check(!Eligible(outcomes,bail,false),"self-kill filter hides bailout");outcomes.Set(SelfKills,1);
    bail.victim.local=bail.killer.local=false;Check(!Eligible(outcomes,bail,true),"MPI does not reveal another player's bailout");
    bail.bailed=false;bail.humanDeath=true;bail.killer={};Check(std::string(OutcomeLabel(bail))=="Died","unattributed actual pilot death has Died text");
    bail.killer=bail.victim;bail.suicide=true;Check(std::string(OutcomeLabel(bail))=="Died","confirmed suicide has Died text");
    bail.suicide=false;bail.killer.id=999;Check(!OutcomeLabel(bail)[0],"hostile death retains normal killing weapon presentation");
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
    auto truck=Event(5,10.4).event;truck.target=vrv::hitmarker::kSERVICE;
    Check(ResultOf(truck)==ServiceLost,"a service truck death is a service loss, not other");
    Settings service=s;service.Set(Service,0);Check(!Eligible(service,truck,false),"service deaths obey the Service target switch");
    service.Set(Service,1);service.Set(Other,0);Check(Eligible(service,truck,false),"service deaths are not filtered by the Other switch");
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
    TeamPalette teams;teams.Set(1,32,96,255);teams.Set(6,255,32,32);
    Check(teams.Slot(1)==0&&teams.Slot(6)==5&&teams.Slot(2)==-1&&teams.Slot(0)==-1&&teams.Slot(16)==-1,"each team with a readable colour has its own fixed group; others and team 0 fall back");
    Check(NameColour(s,{1,true,false,true,1},false,&teams)==0&&NameColour(s,{2,false,false,false,6},false,&teams)==5,"name colour comes from each actor's live team colour, one fixed group per team");
    Check(NameColour(s,{3,false,false,false,0},false,&teams)==kFALLBACK_GROUP&&NameColour(s,{3,false,false,false,9},false,&teams)==kFALLBACK_GROUP,"an actor without a team keeps the fallback palette rather than an amber team");
    TeamPalette other=teams;other.rgb[5]={1,2,3};Check(!teams.Same(other)&&teams.Signature()!=other.Signature(),"a live team-colour change is detectable");
    Check(SafeName("bad%sn\\\"{;}\x1b\n").find_first_of("%\\\"{};\x1b\n")==std::string::npos,"nickname cannot inject format or CFG/control codes");
    Check(SafeName("^1Player") == "Player","colour escape stripped");Check(SafeName("\xd0\x98\xd0\xb3\xd1\x80\xd0\xbe\xd0\xba")=="?????","unsupported UTF8 has safe glyph fallback");
    Check(SafeName(std::string(200,'a'),12)==std::string(9,'a')+"...","visible name truncation");Check(Id("../evil").empty()&&Id("a;cmd").empty(),"catalog path and command injection rejected");
    Icons icons;Check(icons.Add("weapon.custom_rocket","native_rocket"),"custom mapping without compilation");Check(icons.Find("weapon.custom_rocket")==1,"custom exact weapon mapping");
    Check(!icons.Add("weapon.bad","../escape"),"unsafe asset path rejected");for(int i=0;i<300;++i)icons.Add("craft.unit"+std::to_string(i),"native");Check(icons.entries.size()==kMAX_ICONS,"icon catalog bounded");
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
    const auto teamCfg=HudConfig(s,Place(s,{0,0,1920,1080},1),native,{},&teams);
    Check(teamCfg.find("KfN0P0\"){Foreground(0,32,96,255,")!=std::string::npos&&
        teamCfg.find("KfN5P0\"){Foreground(0,255,32,32,")!=std::string::npos,"team groups carry the game's current colours, not the amber fallback");
    Check(teamCfg.find("KfN0P0\"){Foreground(0,255,195,80,")==std::string::npos,"a known team never renders the fixed amber palette");
    Check(teamCfg.find("CreateControl(\"KName"+std::to_string(kFALLBACK_GROUP)+"\"")!=std::string::npos&&teamCfg.find("KfN"+std::to_string(kFALLBACK_GROUP)+"P3")!=std::string::npos,"every team and the fallback have their own name controls");
    Check(native.FindTexture("ICON_IVSCOUT.TGA")==native.Find("craft.ivscout"),"inherited unitIcon extension and case normalize to admitted craft texture");
    Check(!native.FindTexture("../icon_ivscout.tga")&&!native.FindTexture("hp_gun.tga"),"untrusted paths and weapon textures cannot impersonate admitted craft icons");
    // CFG dimensions are scaled by IFace_ExecScaled(false), whereas Place and
    // native SetPosition use physical pixels. Check the composed boundary.
    for(float scale:{.75f,1.f,1.5f,1.8f,2.f,3.f})for(int side=0;side<2;++side){
        Settings setting=s;setting.Set(Position,side);
        const auto layout=Place(setting,{0,0,1920,1080},scale,{1440,40,1920,360});
        const auto scaledCfg=HudConfig(setting,layout,native);std::smatch dimensions;const auto geometry=FrameGeometry(setting,layout);const auto fit=FitIn(geometry,layout);
        Check(std::regex_search(scaledCfg,dimensions,std::regex("CreateControl\\(\"VrvKillfeed\",\"STATIC\"\\)\\{[^\\n]*Size\\(([0-9]+),([0-9]+)\\)")),"native HUD root dimensions found");
        const double width=std::stoi(dimensions[1])*scale,height=std::stoi(dimensions[2])*scale;
        // The root holds the widest row; it is moved left by the row's start.
        Check(width+scale>=(fit.start+fit.width)*scale&&layout.x+fit.width*scale<=1921&&layout.y+height<=1081,"composed native scaling keeps full row and victim inside viewport");
        Check(std::abs(fit.width*scale-layout.width)<=scale,"native CFG applies HUD scale exactly once");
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
    Check(content.width<=wide.width&&content.killerWidth+content.victimWidth+content.icon*3+24<=content.width&&content.width-(content.killerWidth+content.victimWidth+content.icon*3+24)<2*content.glyph,"fitted columns stay inside the configured width with at most one grid step of slack");
    const auto extreme=Place(geometry,{0,0,1920,1080},1,{},2147483647,2147483647);
    Check(extreme.valid&&extreme.width<=600,"untrusted character counts clamp before bucket arithmetic");
    {   // Owner settings from the empty-black report: PILOT/SENTRY and
        // SENTRY/MISSILE SCOUT at HUD 2.0. Four-character buckets gave 400 and
        // 528 px; exact names leave at most two glyphs of dead black.
        Settings owner;owner.Set(AutoFit,1);owner.Set(Background,1);owner.Set(Font,1);owner.Set(Width,420);owner.Set(Scale,100);owner.Set(IconSize,16);
        const auto pilot=Place(owner,{0,0,1920,1080},2,{},5,6);
        const auto scout=Place(owner,{0,0,1920,1080},2,{},6,13);
        Check(pilot.width==320&&scout.width==448,"T-919: the reported rows take 320/448 px instead of the bucketed 400/528 px");
        Check(pilot.width-((5+6)*pilot.glyph+pilot.icon*3+48)<2*pilot.glyph&&scout.width-((6+13)*scout.glyph+scout.icon*3+48)<2*scout.glyph,"T-919: a proportional row's background is its text plus one grid step");
        Check(Place(owner,{0,0,1920,1080},2,{},4,4).width!=Place(owner,{0,0,1920,1080},2,{},5,5).width,"T-919: names in one four-character bucket keep their own widths");
    }
    {Settings framed;framed.Set(AutoFit,1);framed.Set(Background,1);const Viewport vp{0,0,1920,1080};const auto frame=Place(framed,vp,2);const auto widths=FitWidths(framed,vp,2);
        const auto g=FrameGeometry(framed,frame,widths);bool exact=true,inside=true;
        for(int kc=1;kc<=40;kc+=3)for(int vc=1;vc<=40;vc+=5){const auto l=Place(framed,vp,2,{},kc,vc);const auto f=FitIn(g,l);
            exact=exact&&f.bucket>=0&&g.widths[static_cast<size_t>(f.bucket)]==f.width&&l.icon==frame.icon&&l.rowHeight==frame.rowHeight;
            inside=inside&&f.start>=0&&f.start+f.width<=g.width;}
        Check(exact,"T-639: every auto-fit width has its exact background in the one frame configuration");
        Check(inside&&g.widths.size()>1&&g.widths.size()<=32,"T-639: every framed row lies inside the frame root");
        const auto frameCfg=HudConfig(framed,frame,Icons(),{},nullptr,widths);
        Check(frameCfg.find("CreateControl(\"Bg"+std::to_string(g.widths.size()-1)+"\"")!=std::string::npos&&frameCfg.find("CreateControl(\"OwnBottom"+std::to_string(g.widths.size()-1)+"\"")!=std::string::npos,"the configuration carries every framed background and outline width");}
    const auto weaponStart=cfg.find("CreateControl(\"Death\"");
    const auto weaponBody=cfg.substr(weaponStart,cfg.find('}',weaponStart)-weaponStart);
    Check(weaponBody.find("Image(\"vrv_kf_death_")!=std::string::npos&&cfg.find("CreateControl(\"W0\"")==std::string::npos,"unknown killing weapon uses the supplied death skull and emits no dash control");
    Check(cfg.find("Text(\"?\")")==std::string::npos,"T-578: no native row control falls back to a question mark");
    Settings own;auto ownEntry=Event(5001,1);
    Check(OwnKillHighlight(own,ownEntry),"confirmed own kill is highlighted by default");
    ownEntry.event.killer.local=false;Check(!OwnKillHighlight(own,ownEntry),"other actors do not inherit own-kill highlight");ownEntry.event.killer.local=true;
    ownEntry.event.suicide=true;Check(!OwnKillHighlight(own,ownEntry),"self kill is not highlighted as an own frag");ownEntry.event.suicide=false;
    ownEntry.event.confirmed=false;Check(!OwnKillHighlight(own,ownEntry),"unconfirmed event cannot show own-kill highlight");ownEntry.event.confirmed=true;
    own.Set(OwnHighlight,0);Check(!OwnKillHighlight(own,ownEntry),"own-kill highlight switch is independent");own.Set(OwnHighlight,1);own.Set(OwnOpacity,0);
    Check(!OwnKillHighlight(own,ownEntry),"zero own-kill opacity hides the outline");
    Check(cfg.find("DefineColorGroup(\"KfOwn3\"){Foreground(0,255,85,75,255);Background(0,255,85,75,255);Gradient(0,255,85,75,255);")!=std::string::npos,
        "own-kill border has red native fill endpoints at full opacity");
    Check(cfg.find("CreateControl(\"OwnTop0\",\"STATIC\")")!=std::string::npos&&cfg.find("CreateControl(\"OwnRight\",\"STATIC\")")!=std::string::npos&&cfg.find("ColorGroup(\"KfOwn0\")")!=std::string::npos,
        "own-kill border is present in the faded native row tree");
    int braces=0;bool balanced=true;for(char c:cfg){if(c=='{')++braces;if(c=='}')--braces;balanced=balanced&&braces>=0;}Check(balanced&&braces==0,"complete bounded HUD tree");
    std::array<int,PageCount> count{};for(auto&f:Fields)++count[f.page];count[0]+=4;count[6]+=4;for(int n:count)Check(n<=14,"each settings page fits visible rows");
    const auto panel=SettingsPanelConfig();Check(panel.find("VrvKillfeedSettings")!=std::string::npos,"settings panel generated");
    Attribution a;Snapshot shot{"Shooter","ivscout","Rocket",1,2,true};a.Fire(1,"rocket",shot,10,5);shot.craft="ivtank";
    a.Hit(1,2,"rocket",11);a.Damage(1,2,"",11,10);const auto hit=a.Kill(2,1,11);Check(hit.craft=="ivscout"&&hit.weapon=="Rocket","weapon/craft snapshot survives equipment change before impact");
    a.Fire(1,"rocket",shot,11,5);Check(!a.Find(1,"rocket",12).known,"overlapping shots from different craft fail closed");
    a.Forget(1,false);Check(a.shots.size()==2,"dead owner does not erase already-fired projectile evidence");a.Forget(1,true);Check(a.shots.empty(),"reused owner handle cannot inherit old shots");
    a.Fire(1,"rocket",shot,20,1);Check(!a.Find(1,"rocket",22).known,"expired projectile evidence rejected");a.Hit(1,2,"rocket",20);Check(!a.Kill(2,9,20).known,"actual killer must match evidence");
    a.Hit(1,2,"rocket",20);Check(!a.Kill(2,1,22.1).known,"expired last-hit evidence cannot name a later kill weapon");a.Hit(1,2,"rocket",20);a.Damage(1,2,"",20,-1);Check(!a.Kill(2,1,20).known,"healing invalidates damage attribution");
    a.Reset();Check(a.shots.empty()&&a.impacts.empty(),"session reset clears attribution");
    a.Fire(1,"rocket",shot,30,5);a.Hit(1,2,"rocket",31);a.Damage(0,2,"zero_effect",31,0);
    Check(a.Kill(2,1,31).weapon=="Rocket","zero-damage native impact effect before direct damage cannot erase the real ordnance");
    a.Hit(1,2,"rocket",31);a.Damage(1,2,"unmapped_source",31,10);a.Damage(0,2,"zero_effect",31,0);
    Check(a.Kill(2,1,31).weapon=="Rocket","zero-damage effect after a positive hit cannot hide its killing weapon");
    a.Damage(0,2,"zero_effect",31,0);Check(!a.Kill(2,0,31).known,"zero damage alone never creates a killing-method witness");
    a.Fire(1,"rocket",shot,30,5);a.Hit(1,2,"rocket",31);a.Damage(1,2,"unmapped_source",31,10);
    Check(a.Kill(2,1,31).weapon=="Rocket","same-impact ordnance witness survives an unresolved damage-source handle");
    a.Hit(1,2,"rocket",31);a.Damage(1,2,"unmapped_source",31,10);a.Damage(1,2,"unmapped_source",31,10);
    Check(!a.Kill(2,1,31).known,"ordnance witness is consumed once and cannot name a second source-less damage event");
    Snapshot craftOnly;craftOnly.name="Player";craftOnly.craft="ivscout";craftOnly.known=true;
    a.Fire(1,"craft_only_source",craftOnly,30,5);
    a.Hit(1,2,"rocket",31);a.Damage(1,2,"craft_only_source",31,10);
    Check(a.Kill(2,1,31).weapon=="Rocket","a known craft is not weapon evidence and cannot erase the same-hit killing ordnance");
    a.Reset();
    shot.reticle="gatstab";a.Fire(1,"same_ord",shot,30,5);shot.reticle="gplstab";a.Fire(1,"same_ord",shot,30,5);
    Check(!a.Find(1,"same_ord",31).known,"same-name weapons with distinct reticles cannot merge into false attribution");
    // P1-07: Exhaustive parity & control-reduction matrix across icon, fade, background, and highlight settings.
    {
        const Layout baseLayout = Place(s, {0,0,1920,1080}, 1);
        const auto baseWidths = FitWidths(s, {0,0,1920,1080}, 1);
        const size_t fullNoPalette = CountHudControls(HudConfig(s, baseLayout, native, sprites, nullptr, baseWidths));
        const size_t activePalette = CountHudControls(HudConfig(s, baseLayout, native, sprites, &teams, baseWidths));
        Check(activePalette < fullNoPalette,
              "P1-07: active TeamPalette prunes unreachable team name controls while keeping known teams + fallback");
        for (int bg : {0, 1}) for (int ownH : {0, 1}) for (int fade : {0, 1})
        for (int kIco : {0, 1}) for (int wIco : {0, 1}) for (int vIco : {0, 1}) {
            Settings comb;
            comb.Set(Enabled, 1);
            comb.Set(ReducedMotion, 0);
            comb.Set(Background, bg);
            comb.Set(OwnHighlight, ownH);
            comb.Set(FadeIn, fade ? 0.1 : 0.0);
            comb.Set(FadeOut, fade ? 0.4 : 0.0);
            comb.Set(KillerIcon, kIco);
            comb.Set(WeaponIcon, wIco);
            comb.Set(VictimIcon, vIco);
            const auto c = HudConfig(comb, baseLayout, native, sprites, &teams, baseWidths);
            Check((c.find("CreateControl(\"Bg0\"") != std::string::npos) == (bg != 0), "P1-07 parity: Bg0 matches Background");
            Check((c.find("CreateControl(\"OwnLeft\"") != std::string::npos) == (ownH != 0), "P1-07 parity: OwnLeft matches OwnHighlight");
            Check((c.find("CreateControl(\"R0P0\"") != std::string::npos) == (fade != 0), "P1-07 parity: R0P0 matches Fade");
            Check((c.find("CreateControl(\"K1\"") != std::string::npos) == (kIco != 0), "P1-07 parity: K1 matches KillerIcon");
            Check((c.find("CreateControl(\"V1\"") != std::string::npos) == (vIco != 0), "P1-07 parity: V1 matches VictimIcon");
            Check((c.find("CreateControl(\"W2\"") != std::string::npos) == (wIco != 0), "P1-07 parity: W2 matches WeaponIcon");
            Check((c.find("CreateControl(\"Ret0\"") != std::string::npos) == (wIco != 0), "P1-07 parity: Ret0 matches WeaponIcon+Reticle");
            Check((c.find("CreateControl(\"Death\"") != std::string::npos) == (wIco != 0), "P1-07 parity: Death matches WeaponIcon+UnknownWeapon");
            Check((c.find("CreateControl(\"Cause\"") != std::string::npos) == (wIco != 0), "P1-07 parity: Cause matches WeaponIcon+WeaponName");
            Check(c.find("CreateControl(\"KName0\"") != std::string::npos &&
                  c.find("CreateControl(\"KName5\"") != std::string::npos &&
                  c.find("CreateControl(\"KName15\"") != std::string::npos &&
                  c.find("CreateControl(\"KName3\"") == std::string::npos,
                  "P1-07 parity: known team slots + fallback emitted, unknown inactive team slots omitted");
        }
        // P1-05: Animated reticle subframe pruning, identical reticle/icon deduplication, and network-only pruning.
        auto animSprites = ReadReticles(
            TestSprites() +
            TestSprite("gmaggun.1", "ir_mag", 64, 0, 64, 32) +
            TestSprite("gmaggun.2", "ir_mag", 0, 32, 64, 32) +
            TestSprite("gdup_stab", "ir_cann", 0, 0, 32, 32));
        for (auto& r : animSprites) r.texture = "selected_sheet";
        Check(IsAnimatedSubframe(animSprites, 4) && IsAnimatedSubframe(animSprites, 5) && !IsAnimatedSubframe(animSprites, 3),
              "P1-05: animated subframes (.1/.2 with .0 sibling) detected while .0 remains reachable");
        Check(CanonicalReticleControl(animSprites, 4) == -1 && CanonicalReticleControl(animSprites, 5) == -1,
              "P1-05: unreachable animated subframes produce no canonical Ret control");
        Check(CanonicalReticleControl(animSprites, 6) == 0,
              "P1-05: identical reticle rect deduplicates to canonical control index");
        Icons dupIcons = native;
        dupIcons.Add("craft.pilot_alias", "icon_ivscout");
        Check(CanonicalIconControl(dupIcons, 0, static_cast<size_t>(dupIcons.Find("craft.pilot_alias"))) == dupIcons.Find("craft.ivscout"),
              "P1-05: duplicate craft icon texture deduplicates within slot");
        const auto dedupCfg = HudConfig(s, baseLayout, dupIcons, animSprites, &teams, baseWidths, false);
        Check(dedupCfg.find("CreateControl(\"Ret4\"") == std::string::npos &&
              dedupCfg.find("CreateControl(\"Ret5\"") == std::string::npos &&
              dedupCfg.find("CreateControl(\"Ret6\"") == std::string::npos &&
              dedupCfg.find("CreateControl(\"Ret3\"") != std::string::npos &&
              dedupCfg.find("CreateControl(\"K" + std::to_string(dupIcons.Find("craft.pilot_alias")) + "\"") == std::string::npos,
              "P1-05: HudConfig omits unreachable animated subframes and duplicate reticle/icon controls");
        const auto netCfg = HudConfig(s, baseLayout, dupIcons, animSprites, &teams, baseWidths, true);
        Check(netCfg.find("CreateControl(\"OwnLeft\"") == std::string::npos &&
              netCfg.find("CreateControl(\"Ret0\"") == std::string::npos &&
              netCfg.find("CreateControl(\"W2\"") == std::string::npos &&
              netCfg.find("CreateControl(\"Cause\"") == std::string::npos &&
              netCfg.find("CreateControl(\"K1\"") == std::string::npos &&
              netCfg.find("CreateControl(\"K0\"") != std::string::npos &&
              netCfg.find("CreateControl(\"V1\"") != std::string::npos &&
              netCfg.find("CreateControl(\"Death\"") != std::string::npos &&
              netCfg.find("CreateControl(\"Outcome0\"") != std::string::npos,
              "P1-05: network-only HUD prunes unreachable killer/weapon/reticle/own-highlight controls while keeping local death controls");
        // Measure real-catalog + real-sprite.stb control counts when paths are supplied.
        if (argc > 2 && argv[1][0] && argv[2][0]) {
            Icons realIcons;
            realIcons.Add("craft.extractor", "vrv_kf_extractor");
            realIcons.Add("craft.extractor_upgraded", "vrv_kf_extractor_u");
            realIcons.Add("craft.environment", "vrv_kf_environment");
            realIcons.Add("craft.generic", "vrv_kf_craft");
            std::ifstream catIn(argv[1]);
            std::string line, iconKey, tex;
            while (std::getline(catIn, line)) {
                if (line.empty() || line[0] == '#') continue;
                std::istringstream row(line);
                if (row >> iconKey >> tex) realIcons.Add(Id(iconKey), Id(tex));
            }
            std::ifstream stbIn(argv[2], std::ios::binary);
            auto realSprites = ReadReticles(std::string(std::istreambuf_iterator<char>(stbIn), {}));
            for (auto& r : realSprites) r.texture = "vrv_kfr1_" + r.sheet;
            size_t reachableRets = 0, uniqueRets = 0;
            for (size_t i = 0; i < realSprites.size(); ++i) {
                if (!IsAnimatedSubframe(realSprites, i)) ++reachableRets;
                if (CanonicalReticleControl(realSprites, i) == static_cast<int>(i)) ++uniqueRets;
            }
            Check(uniqueRets < realSprites.size(), "P1-05: real sprite.stb prunes animated subframes and duplicate rects");
            TeamPalette threeTeams;
            threeTeams.Set(1, 32, 96, 255); threeTeams.Set(2, 32, 255, 32); threeTeams.Set(6, 255, 32, 32);
            Settings defS; defS.Set(Enabled, 1);
            const Layout realLayout = Place(defS, {0,0,1920,1080}, 1);
            const auto realWidths = FitWidths(defS, {0,0,1920,1080}, 1);
            const auto cfgFull16 = HudConfig(defS, realLayout, realIcons, realSprites, nullptr, realWidths, false);
            const auto cfgSolo3 = HudConfig(defS, realLayout, realIcons, realSprites, &threeTeams, realWidths, false);
            Settings noFadeS = defS; noFadeS.Set(ReducedMotion, 1);
            const auto cfgNoFade3 = HudConfig(noFadeS, realLayout, realIcons, realSprites, &threeTeams, realWidths, false);
            const auto cfgNet3 = HudConfig(defS, realLayout, realIcons, realSprites, &threeTeams, realWidths, true);
            Check(CountHudControls(cfgNet3) < CountHudControls(cfgSolo3) && CountHudControls(cfgSolo3) < CountHudControls(cfgFull16),
                  "P1-05: monotonic control reduction across fallback -> solo active palette -> network-only");
            std::printf("INFO P1-05 real controls: sprites=%zu reachable=%zu unique=%zu | full16=%zu (%zu B) | solo3=%zu (%zu B) | solo3_nofade=%zu (%zu B) | net3=%zu (%zu B)\n",
                        realSprites.size(), reachableRets, uniqueRets,
                        CountHudControls(cfgFull16), cfgFull16.size(),
                        CountHudControls(cfgSolo3), cfgSolo3.size(),
                        CountHudControls(cfgNoFade3), cfgNoFade3.size(),
                        CountHudControls(cfgNet3), cfgNet3.size());
        }
    }
    std::printf("PASS: %d Killfeed event, attribution, settings and HUD checks\n",checks);
}
