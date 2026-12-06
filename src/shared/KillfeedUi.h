#pragma once
#include "Killfeed.h"
#include "KillfeedReticle.h"
#include "KillfeedDeath.h"
#include "GamePrefs.h"
#include "NativeUiText.h"
namespace vrv { namespace killfeed {
inline const char*const ColourNames[]={"Blue","Red","Neutral","Amber","Purple","Cyan","Green","White"};
inline const int Colours[8][3]={{80,155,255},{255,85,75},{210,210,210},{255,195,80},{210,130,255},{100,220,255},{100,230,140},{245,245,245}};
inline const char* FieldHelp(int field) {
    static const char*const text[]={
        "Master switch for local Killfeed presentation. Off stops new gameplay entries.",
        "Choose a template; Load chosen preset applies it. Choosing alone does not replace your settings.",
        "Maximum visible entries. Older entries leave first when this limit is reached.",
        "Seconds each entry stays visible, including its fade-out.",
        "Size of the feed relative to the game's HUD scale; the available viewport still limits its size.",
        "Upper right sits below the target view. Upper left is an explicit alternative.",
        "Horizontal inset from the chosen side of the screen, in logical HUD pixels.",
        "Vertical inset from the top; the right-side feed also avoids the target view.",
        "Put the latest entry at the top instead of appending below older entries.",
        "Include confirmed human deaths. In network games only your own confirmed human death is available.",
        "Include deaths of AI pilots on foot.",
        "Include destroyed combat vehicles.",
        "Include destroyed service vehicles such as scavengers and constructors.",
        "Include destroyed buildings.",
        "Include other eligible destructible objects.",
        "Show human hull loss and confirmed bailout separately from a pilot death. A bailout is labelled Bailed.",
        "Include self-inflicted deaths and confirmed bailouts.",
        "Include kills of friendly victims.",
        "Include environmental deaths and events without a known attacker.",
        "Include events attributed to your own attacks, subject to the event and target filters.",
        "Include your own deaths, subject to the event filters.",
        "Include friendly events besides your own kills and deaths.",
        "Include enemy events besides your own kills and deaths.",
        "Include AI killing AI in solo play. Does not expose remote network events.",
        "Include human-versus-AI events in solo play.",
        "Require both attacker and victim to be human; other scope filters still apply.",
        "Name colour for friendly actors.","Name colour for enemy actors.",
        "Name colour for neutral or unaffiliated actors.","Name colour for AI actors.",
        "Use the neutral colour for actors without a team affiliation, including free-for-all cases.",
        "Use an accent colour to distinguish self kills and team kills.",
        "Maximum characters shown per actor name; available row space can shorten it further.",
        "Native font for names. Larger fonts require more row width and height.",
        "Craft and weapon icon size before HUD scaling.",
        "Extra vertical spacing between Killfeed entries.",
        "Draw a background behind the Killfeed rows.",
        "Opacity of the row background; does not change name or icon opacity.",
        "Show the attacker's weapon icon between the two craft icons.",
        "Show the attacker's craft icon.","Show the victim's craft icon.",
        "Show the weapon name when no usable weapon icon is mapped.",
        "Label hull loss, pilot snipe, self kill or team kill when that result is known.",
        "Reduce row spacing and size for a more compact feed.",
        "Seconds spent fading an entry in.","Seconds spent fading an entry out before its lifetime ends.",
        "Distance of the entry's slide animation in logical HUD pixels.",
        "Disable row sliding and reduce motion while keeping entries readable.",
        "Show the death skull when the killing weapon is unknown. This marker never identifies a weapon.",
        "Allow entries whose attacker is unknown or environmental.",
        "Allow spectator presentation in solo play. Does not grant remote network information.",
        "Prefer human deaths when a burst of entries exceeds the row limit.",
        "Write a bounded event trace to the local log for diagnosis.",
        "Use the actual killing weapon's table sprite from the active Crosshairs pack. Missing evidence stays unknown; Off uses explicit icon mappings.",
        "Maximum feed width in logical HUD pixels, scaled by UI scale. Names shorten safely when this limit is reached.",
        "Minimum row height in logical HUD pixels. Font, icons and spacing keep their readable minimum size.",
        "Shrink rows to the currently visible names, in bounded small steps. Off uses the configured maximum width.",
        "Outline confirmed kills attributed to you. Other players, friendly AI and self kills do not get this outline.",
        "Colour of your own-kill outline, independent of actor name colours.",
        "Opacity of your own-kill outline. Zero hides it without changing the row background.",
        "Thickness of the own-kill outline in logical HUD pixels, scaled with the feed."
    };
    static_assert(sizeof(text)/sizeof(text[0])==FieldCount,"Every Killfeed field needs semantic help");
    return field>=0 && field<FieldCount?text[field]:"";
}
inline std::string Leaf(int row,int phase){return "R"+std::to_string(row)+"P"+std::to_string(phase);}
inline bool UsesFadePhases(const Settings&s){return !s.On(ReducedMotion)&&(s[FadeIn]>0.0||s[FadeOut]>0.0);}
inline bool UsesOwnHighlight(const Settings&s){return s.On(OwnHighlight)&&s[OwnOpacity]>0.0;}
inline bool UsesDeathControl(const Settings&s){return s.On(WeaponIcon)&&s.On(UnknownWeapon);}
inline bool UsesCauseControl(const Settings&s){return s.On(WeaponIcon)&&s.On(WeaponName);}
inline bool UsesUnaryOutcomes(const Settings&s){return s.On(SelfKills)||s.On(Environment)||s.On(UnknownKiller)||s.On(Humans)||s.On(Pilots)||s.On(VehicleLoss);}
inline bool NameGroupActive(int group,const TeamPalette*teams){
    if(group<0||group>=kNAME_GROUPS)return false;
    if(!teams||group==kFALLBACK_GROUP)return true;
    return group<kTEAM_GROUPS&&teams->known[group];
}
inline size_t CountHudControls(const std::string&cfg){
    size_t n=0;
    for(size_t at=cfg.find("CreateControl(");at!=std::string::npos;at=cfg.find("CreateControl(",at+14))++n;
    return n;
}
inline bool IconSlot(const Icon&i,int slot){return i.key=="unknown" || (slot==1?i.key.rfind("weapon.",0)==0||i.key.rfind("category.",0)==0:i.key.rfind("craft.",0)==0);}
inline std::string IconControl(int slot,int index){return std::string(slot==0?"K":slot==1?"W":"V")+std::to_string(index);}
// Canonical per-slot icon control index: deduplicates keys referencing the exact
// same texture within a slot (e.g. craft.pilot and craft.ispilo -> icon_ispilo).
inline int CanonicalIconControl(const Icons&icons,int slot,size_t index){
    if(index>=icons.entries.size())return -1;
    if(!IconSlot(icons.entries[index],slot)||(slot==1&&index==0))return -1;
    if(index==0)return 0;
    const auto&tex=icons.entries[index].texture;
    for(size_t j=1;j<index;++j){
        if(!IconSlot(icons.entries[j],slot))continue;
        if(icons.entries[j].texture==tex)return static_cast<int>(j);
    }
    return static_cast<int>(index);
}
struct HudControlPlan {
    bool useFade=false;
    bool useOwn=false;
    bool useBg=false;
    bool useDeath=false;
    bool useCause=false;
    bool useUnary=false;
    bool slotEnabled[3]={false,false,false};
    bool killerIconZeroOnly=false;
    bool useReticles=false;
    int phaseFirst=3;
};
// Single source of truth for controls emitted by HudConfig and toggled by LeafChildren.
inline HudControlPlan PlanHudControls(const Settings&s,bool networkOnly=false){
    HudControlPlan p;
    p.useFade=UsesFadePhases(s);
    p.useOwn=!networkOnly&&UsesOwnHighlight(s);
    p.useBg=s.On(Background);
    p.useDeath=UsesDeathControl(s);
    p.useCause=!networkOnly&&UsesCauseControl(s);
    p.useUnary=UsesUnaryOutcomes(s);
    p.slotEnabled[0]=s.On(KillerIcon);
    p.slotEnabled[1]=!networkOnly&&s.On(WeaponIcon);
    p.slotEnabled[2]=s.On(VictimIcon);
    p.killerIconZeroOnly=networkOnly;
    p.useReticles=!networkOnly&&s.On(WeaponIcon)&&s.On(WeaponReticle);
    p.phaseFirst=p.useFade?0:3;
    return p;
}
inline std::string RowKillerText(const Entry& e){return (combat::WithCredit(e.event).killer.local?ComboText(e.combo):std::string())+e.killer.name;}
inline std::string RowVictimText(const Settings& s,const Entry& e){
    std::string name=e.victim.name;
    if(s.On(Indicator)){
        const auto credited=combat::WithCredit(e.event);
        if(e.result==PlayerHullLost)name+=" [hull]";else if(e.event.sniped)name+=" [snipe]";
        else if(credited.suicide)name+=" [self]";else if(credited.allied)name+=" [TK]";
    }
    return name;
}
inline Layout EntryLayout(const Settings& s,const Entry& e,Viewport vp,float hudScale,Viewport reserved={}){
    return Place(s,vp,hudScale,reserved,(std::max)(1,static_cast<int>(RowKillerText(e).size())),
        (std::max)(1,static_cast<int>(RowVictimText(s,e).size())));
}
inline std::pair<int,int> DeathDimensions(const Layout&l){
    const int width=(std::max)(1,static_cast<int>(std::floor(l.icon/l.cfgScale)));
    return {width,(std::max)(1,static_cast<int>(std::lround(width*18./34)))};
}
inline crosshair::Picture DeathRaster(const Layout&l){const auto size=DeathDimensions(l);
    return crosshair::Nearest(DeathPicture(),(std::max)(1,static_cast<int>(size.first*l.cfgScale)),(std::max)(1,static_cast<int>(size.second*l.cfgScale)));
}
inline std::string DeathTexture(const Layout&l){const auto size=DeathDimensions(l);
    return "vrv_kf_death_"+std::to_string((std::max)(1,static_cast<int>(size.first*l.cfgScale)))+"x"+std::to_string((std::max)(1,static_cast<int>(size.second*l.cfgScale)))+".dds";
}
inline int OutcomeBackgroundBucket(const Settings&s,const Layout&l,const std::string&text){
    const int pixels=s[Font]<1?static_cast<int>(std::ceil(uitext::Width(text)*l.cfgScale)):static_cast<int>(text.size())*l.glyph;
    return std::clamp((pixels+4*l.glyph-1)/(4*l.glyph),1,16);
}
inline int OutcomeBackgroundWidth(const Layout&l,int bucket){
    return (std::min)(l.width,l.icon+static_cast<int>(std::ceil(12*l.cfgScale))+bucket*4*l.glyph);
}
// One native configuration per frame (settings, viewport, UI scale), never per
// row: re-executing it cost 45-68 ms whenever a row appeared or expired with a
// new name width or team (T-639, measured in game). The name boxes are as wide
// as the widest row and meet at a fixed split inside each row leaf. Each
// fitted row moves that leaf and picks its own background/outline width;
// its unary parts follow its right end (native SetPosition, pixels).
struct Geometry {
    int width=0,rowHeight=0,icon=0,text=0,nameY=0,stroke=1,deathW=1,deathH=1;
    std::vector<int> widths,outcome; // CFG units: fitted row widths (ascending); OutcomeBg1..16 widths
    float cfgScale=1;
    int Widest() const {return widths.empty()?0:widths.back();}
};
inline int CfgUnits(int pixels,float cfgScale){return static_cast<int>(std::floor(pixels/cfgScale));}
inline int CfgPixels(int units,float cfgScale){return static_cast<int>(std::lround(units*cfgScale));}
// Every width auto-fit can give (exact names rounded up the pixel grid), so
// each has an exact background and outline in the one configuration.
inline std::vector<int> FitWidths(const Settings&s,Viewport vp,float hudScale,Viewport reserved={}){
    std::vector<int> out;if(!s.On(AutoFit))return out;
    const int most=(std::max)(1,static_cast<int>(s[NameLength]));
    for(int k=1;k<=most;++k)for(int v=1;v<=most;++v){const auto l=Place(s,vp,hudScale,reserved,k,v);if(l.valid)out.push_back(l.width);}
    return out;
}
// frame is the widest row: Place without name lengths.
inline Geometry FrameGeometry(const Settings&s,const Layout&frame,std::vector<int> widthsPx={}){
    Geometry g;g.cfgScale=frame.cfgScale;
    const int widest=CfgUnits(frame.width,frame.cfgScale);
    g.rowHeight=CfgUnits(frame.rowHeight,frame.cfgScale);g.icon=CfgUnits(frame.icon,frame.cfgScale);
    g.text=(std::max)(0,widest-g.icon*3-24);g.width=g.text*2+g.icon*3+24;g.nameY=(g.rowHeight-13)/2;
    g.stroke=std::clamp(static_cast<int>(std::lround(s[OwnThickness]*frame.scale/frame.cfgScale)),1,(std::max)(1,(std::min)(widest,g.rowHeight)/2));
    const auto death=DeathDimensions(frame);g.deathW=death.first;g.deathH=death.second;
    widthsPx.push_back(frame.width);
    for(int px:widthsPx){const int w=(std::min)(widest,CfgUnits(px,frame.cfgScale));
        if(w>0&&std::find(g.widths.begin(),g.widths.end(),w)==g.widths.end())g.widths.push_back(w);}
    std::sort(g.widths.begin(),g.widths.end());
    if(g.widths.size()>32)g.widths.erase(g.widths.begin(),g.widths.end()-32);
    for(int bucket=1;bucket<=16;++bucket)g.outcome.push_back(CfgUnits(OutcomeBackgroundWidth(frame,bucket),frame.cfgScale));
    return g;
}
// A fitted row inside the frame, in CFG units: where it starts (its killer
// column ends at the split 4+text), its width and its background bucket.
struct Fit {int start=0,width=0,bucket=-1;};
inline Fit FitIn(const Geometry&g,const Layout&l){Fit f;
    f.width=(std::min)(g.Widest(),CfgUnits(l.width,g.cfgScale));
    const int textSpace=(std::max)(0,f.width-g.icon*3-24),columns=l.killerWidth+l.victimWidth;
    const int killer=columns>0?textSpace*l.killerWidth/columns:textSpace/2;
    f.start=std::clamp(g.text-killer,0,g.text);
    for(size_t i=0;i<g.widths.size();++i)if(g.widths[i]>=f.width){f.bucket=static_cast<int>(i);break;}
    if(f.bucket<0&&!g.widths.empty())f.bucket=static_cast<int>(g.widths.size())-1;
    return f;
}
inline std::string HudConfig(const Settings&s,const Layout&frame,const Icons&icons,const std::vector<Reticle>&reticles={},const TeamPalette*teams=nullptr,const std::vector<int>&fitWidths={},bool networkOnly=false){std::ostringstream out;
    const Geometry g=FrameGeometry(s,frame,fitWidths);const int widest=g.Widest();
    const HudControlPlan plan=PlanHudControls(s,networkOnly);
    const int rowCount=static_cast<int>(s[Rows]);
    out<<"// Native-resource Killfeed with the supplied alpha death sprite.\nConfigureInterface(){\n";
    for(int p=0;p<4;++p){const int alpha=(p+1)*255/4;
        for(int c : {2, 8}){const int*rgb=Colours[c<8?c:7];
            out<<"DefineColorGroup(\"KfC"<<c<<"P"<<p<<"\"){Foreground(0,"<<rgb[0]<<','<<rgb[1]<<','<<rgb[2]<<','<<alpha<<");";
            // Native background/image emission requires both fill endpoints.
            if(c==8)out<<"Background(0,255,255,255,"<<alpha<<");Gradient(0,255,255,255,"<<alpha<<");";else out<<"Background(0,0,0,0,0);";out<<"}\n";}
        // Name groups: only active known teams plus fallback when a live TeamPalette is supplied.
        for(int c=0;c<kNAME_GROUPS;++c){if(!NameGroupActive(c,teams))continue;
            const int*rgb=c==kFALLBACK_GROUP?Colours[s.On(TeamAccent)?4:static_cast<int>(s[NeutralColour])]:Colours[c%8];
            if(teams&&c<kTEAM_GROUPS&&teams->known[c])rgb=teams->rgb[c].data();
            out<<"DefineColorGroup(\"KfN"<<c<<"P"<<p<<"\"){Foreground(0,"<<rgb[0]<<','<<rgb[1]<<','<<rgb[2]<<','<<alpha<<");Background(0,0,0,0,0);}\n";}
        if(plan.useBg)out<<"DefineColorGroup(\"KfB"<<p<<"\"){Foreground(0,26,24,16,"<<static_cast<int>(alpha*s[Opacity]/100)<<");Background(0,26,24,16,"<<static_cast<int>(alpha*s[Opacity]/100)<<");Gradient(0,26,24,16,"<<static_cast<int>(alpha*s[Opacity]/100)<<");}\n";
        if(plan.useOwn){const int* ownRgb=Colours[static_cast<int>(s[OwnColour])];const int ownAlpha=static_cast<int>(alpha*s[OwnOpacity]/100);
            out<<"DefineColorGroup(\"KfOwn"<<p<<"\"){Foreground(0,"<<ownRgb[0]<<','<<ownRgb[1]<<','<<ownRgb[2]<<','<<ownAlpha<<");Background(0,"<<ownRgb[0]<<','<<ownRgb[1]<<','<<ownRgb[2]<<','<<ownAlpha<<");Gradient(0,"<<ownRgb[0]<<','<<ownRgb[1]<<','<<ownRgb[2]<<','<<ownAlpha<<");}\n";}
    }out<<"}\nConfigureVarSys(){";
    for(int r=0;r<rowCount;++r)for(const char*part:{"killer","victim","cause"})out<<"CreateString(\"vrv.kf."<<part<<r<<"\",\"\");";
    out<<"}\nCreateControl(\"VrvKillfeed\",\"STATIC\"){Geometry(\"LEFT\",\"TOP\");Position(0,0);Size("<<g.width<<','<<g.rowHeight*rowCount<<");Style(\"TRANSPARENT\",\"INERT\");\n";
    const char*font=s[Font]<1?"TINY":s[Font]<2?"SMALL":"MEDIUM";
    const int split=4+g.text;
    for(int r=0;r<rowCount;++r)for(int p=plan.phaseFirst;p<4;++p){out<<"CreateControl(\""<<Leaf(r,p)<<"\",\"STATIC\"){Position(0,"<<r*g.rowHeight<<");Size("<<g.width<<','<<g.rowHeight<<");Style(\"TRANSPARENT\",\"INERT\");\n";
        // Fitted widths: background and the own-kill outline (moved to the row).
        for(size_t j=0;j<g.widths.size();++j){const int w=g.widths[j];
            if(plan.useBg)out<<"CreateControl(\"Bg"<<j<<"\",\"STATIC\"){Position(0,0);Size("<<w<<','<<g.rowHeight<<");Style(\"INERT\");ColorGroup(\"KfB"<<p<<"\");}\n";
            if(plan.useOwn){
                out<<"CreateControl(\"OwnTop"<<j<<"\",\"STATIC\"){Position(0,0);Size("<<w<<','<<g.stroke<<");Style(\"INERT\");ColorGroup(\"KfOwn"<<p<<"\");}\n";
                out<<"CreateControl(\"OwnBottom"<<j<<"\",\"STATIC\"){Position(0,"<<g.rowHeight-g.stroke<<");Size("<<w<<','<<g.stroke<<");Style(\"INERT\");ColorGroup(\"KfOwn"<<p<<"\");}\n";}}
        if(plan.useOwn){
            out<<"CreateControl(\"OwnLeft\",\"STATIC\"){Position(0,0);Size("<<g.stroke<<','<<g.rowHeight<<");Style(\"INERT\");ColorGroup(\"KfOwn"<<p<<"\");}\n";
            out<<"CreateControl(\"OwnRight\",\"STATIC\"){Position("<<widest-g.stroke<<",0);Size("<<g.stroke<<','<<g.rowHeight<<");Style(\"INERT\");ColorGroup(\"KfOwn"<<p<<"\");}\n";}
        // Unary parts sit at the widest row's end; Render moves them to the row's.
        if(plan.useUnary&&plan.useBg)for(int bucket=1;bucket<=16;++bucket){const int width=g.outcome[bucket-1];
            out<<"CreateControl(\"OutcomeBg"<<bucket<<"\",\"STATIC\"){Position("<<widest-width<<",0);Size("<<width<<','<<g.rowHeight<<");Style(\"INERT\");ColorGroup(\"KfB"<<p<<"\");}\n";}
        const auto skull=[&](const char*name,int x){out<<"CreateControl(\""<<name<<"\",\"STATIC\"){Position("<<x+(g.icon-g.deathW)/2<<','<<(g.rowHeight-g.deathH)/2<<");Size("<<g.deathW<<','<<g.deathH<<");Style(\"INERT\");ColorGroup(\"KfC8P"<<p<<"\");Image(\""<<DeathTexture(frame)<<"\");}\n";};
        if(plan.useDeath)skull("Death",8+g.text+g.icon);
        if(plan.useUnary)skull("OutcomeDeath",widest-g.icon-4);
        // Reserve the full outcome label beside the explicit death icon.
        if(plan.useUnary)for(int c=0;c<kNAME_GROUPS;++c){if(!NameGroupActive(c,teams))continue;
            out<<"CreateControl(\"Outcome"<<c<<"\",\"STATIC\"){Position(4,"<<g.nameY<<");Size("<<widest-g.icon-12<<",18);Font(\""<<font<<"\");Text(\"%s\");UseVar(\"vrv.kf.cause"<<r<<"\");JustifyText(\"RIGHT\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"KfN"<<c<<"P"<<p<<"\");}\n";}
        for(int c=0;c<kNAME_GROUPS;++c){if(!NameGroupActive(c,teams))continue;
            for(int n=0;n<2;++n){const int x=n?split+8+g.icon*3:4;
            out<<"CreateControl(\""<<(n?"VName":"KName")<<c<<"\",\"STATIC\"){Position("<<x<<','<<g.nameY<<");Size("<<g.text<<",18);Font(\""<<font<<"\");Text(\"%s\");UseVar(\"vrv.kf."<<(n?"victim":"killer")<<r<<"\");JustifyText(\""<<(n?"LEFT":"RIGHT")<<"\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"KfN"<<c<<"P"<<p<<"\");}\n";}}
        for(int slot=0;slot<3;++slot){if(!plan.slotEnabled[slot])continue;
            for(size_t i=0;i<icons.entries.size();++i){
                if(plan.killerIconZeroOnly&&slot==0&&i!=0)continue;
                if(CanonicalIconControl(icons,slot,i)!=static_cast<int>(i))continue;
                out<<"CreateControl(\""<<IconControl(slot,static_cast<int>(i))<<"\",\"STATIC\"){Position("<<split+4+slot*g.icon<<','<<(g.rowHeight-g.icon)/2<<");Size("<<g.icon<<','<<g.icon<<");Style(\"INERT\");ColorGroup(\"KfC"<<((i||slot==1)?8:2)<<"P"<<p<<"\");";
                if(i)out<<"Image(\""<<icons.entries[i].texture<<".tga\");";else out<<"Style(\"TRANSPARENT\");Font(\"TINY\");Text(\"-\");JustifyText(\"CENTER\");";out<<"}\n";}}
        if(plan.useReticles)for(size_t i=0;i<reticles.size();++i){
            if(CanonicalReticleControl(reticles,i)!=static_cast<int>(i))continue;
            const auto&sprite=reticles[i];
            const int w=sprite.w>=sprite.h?g.icon:(std::max)(1,g.icon*sprite.w/sprite.h);
            const int h=sprite.h>=sprite.w?g.icon:(std::max)(1,g.icon*sprite.h/sprite.w);
            // Native Image takes end coordinates, unlike sprite.stb W/H.
            out<<"CreateControl(\"Ret"<<i<<"\",\"STATIC\"){Position("<<split+4+g.icon+(g.icon-w)/2<<','<<(g.rowHeight-h)/2<<");Size("<<w<<','<<h<<");Style(\"INERT\");ColorGroup(\"KfC8P"<<p<<"\");Image(\""<<sprite.texture<<".dds\","<<sprite.u<<','<<sprite.v<<','<<sprite.u+sprite.w<<','<<sprite.v+sprite.h<<");}\n";
        }
        if(plan.useCause)out<<"CreateControl(\"Cause\",\"STATIC\"){Position("<<split+4+g.icon<<','<<g.nameY<<");Size("<<g.icon<<",18);Font(\"TINY\");Text(\"%s\");UseVar(\"vrv.kf.cause"<<r<<"\");JustifyText(\"CENTER\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"KfC2P"<<p<<"\");}\n";
        out<<"}\n";
    }out<<"}\n";return out.str();
}
inline std::vector<hudtune::Box> PanelButtons(){
    auto out=gameprefs::EditorStepButtons(14,0);
    for(int i=0;i<PageCount;++i)out.push_back({i*90,hudtune::kTAB_Y,86,gameprefs::kBUTTON_H,10+i});
    return out;
}
inline std::string SettingsPanelConfig(){using namespace gameprefs;std::string out="ConfigureVarSys(){CreateInteger(\"vrv.kf.press\",0);CreateString(\"vrv.kf.status\",\"\");";
    for(int i=0;i<14;++i)out+="CreateString(\"vrv.kf.label"+std::to_string(i)+"\",\"\");CreateString(\"vrv.kf.value"+std::to_string(i)+"\",\"\");";
    out+=gameprefs::HelpVars("vrv.kf");out+="}\n"+gameprefs::PanelWindow("VrvKillfeedSettings","VRV Tactical Killfeed");
    const auto command=[](int code){return "Cmd(\"vrv.kf.press "+std::to_string(code)+"\");";};
    for(int i=0;i<14;++i){const auto n=std::to_string(i);const int y=kEDITOR_TOP+i*kEDITOR_PITCH;
        out+=StaticCfg("Label"+n,0,y,330,13,"%s",("vrv.kf.label"+n).c_str(),"LEFT");
        out+=StaticCfg("Value"+n,335,y,kEDITOR_TEXT_RIGHT-335,13,"%s",("vrv.kf.value"+n).c_str(),"LEFT");
        out+=EditorRowCfg(i,"vrv.kf.press");}
    out+=HelpCfg("vrv.kf");
    out+=StaticCfg("Status",0,hudtune::kSTATUS_Y,hudtune::kPANEL_W,12,"%s","vrv.kf.status","LEFT");
    out+=StaticCfg("Keys",0,hudtune::kNOTE_Y,hudtune::kPANEL_W,13,"Click a label for help. Arrows select/edit; Enter acts; PgUp/PgDn sections. Network: own human deaths only.",nullptr,"LEFT");
    out+=ButtonCfg("ResetPage",0,hudtune::kSLOT_Y,190,"Reset page to defaults",command(2));
    out+=ButtonCfg("ResetAll",194,hudtune::kSLOT_Y,230,"Reset all to defaults",command(3));
    for(int i=0;i<PageCount;++i)out+=ButtonCfg("Tab"+std::to_string(i),i*90,hudtune::kTAB_Y,86,PageNames[i],command(10+i));
    out+=ButtonCfg("Close",hudtune::kCLOSE_X,hudtune::kCLOSE_Y,hudtune::kCLOSE_W,"Back",command(1));return out+"}\n";
}
} }
