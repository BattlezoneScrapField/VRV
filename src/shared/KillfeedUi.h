#pragma once
#include "Killfeed.h"
#include "KillfeedReticle.h"
#include "GamePrefs.h"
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
        "Show a human losing their hull separately from a confirmed pilot death; it is marked as hull loss.",
        "Include self-inflicted kills.",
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
        "Show a neutral reticle when the weapon or its reticle cannot be identified.",
        "Allow entries whose attacker is unknown or environmental.",
        "Allow spectator presentation in solo play. Does not grant remote network information.",
        "Prefer human deaths when a burst of entries exceeds the row limit.",
        "Write a bounded event trace to the local log for diagnosis.",
        "Use the identified weapon's Crosshairs sprite. Missing evidence uses a neutral reticle; Off uses explicit icon mappings.",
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
inline bool IconSlot(const Icon&i,int slot){return i.key=="unknown" || (slot==1?i.key.rfind("weapon.",0)==0||i.key.rfind("category.",0)==0:i.key.rfind("craft.",0)==0);}
inline std::string IconControl(int slot,int index){return std::string(slot==0?"K":slot==1?"W":"V")+std::to_string(index);}
inline std::string HudConfig(const Settings&s,const Layout&physical,const Icons&icons,const std::vector<Reticle>&reticles={},const std::string&fallback="vrv_kf_unknown"){std::ostringstream out;
    Layout l=physical;
    const auto units=[&](int pixels){return static_cast<int>(std::floor(pixels/physical.cfgScale));};
    l.width=units(l.width);l.rowHeight=units(l.rowHeight);l.icon=units(l.icon);l.nameWidth=units(l.nameWidth);
    const int textSpace=l.width-l.icon*3-24;
    const int columns=physical.killerWidth+physical.victimWidth;
    l.killerWidth=columns>0?textSpace*physical.killerWidth/columns:textSpace/2;
    l.victimWidth=textSpace-l.killerWidth;l.nameWidth=(std::min)(l.killerWidth,l.victimWidth);
    out<<"// Local native-resource Killfeed; no external textures.\nConfigureInterface(){\n";
    for(int p=0;p<4;++p){const int alpha=(p+1)*255/4;
        for(int c=0;c<9;++c){const int*rgb=Colours[c<8?c:7];out<<"DefineColorGroup(\"KfC"<<c<<"P"<<p<<"\"){Foreground(0,"<<rgb[0]<<','<<rgb[1]<<','<<rgb[2]<<','<<alpha<<");";
            // Native background/image emission requires both fill endpoints.
            if(c==8)out<<"Background(0,255,255,255,"<<alpha<<");Gradient(0,255,255,255,"<<alpha<<");";else out<<"Background(0,0,0,0,0);";out<<"}\n";}
        out<<"DefineColorGroup(\"KfB"<<p<<"\"){Foreground(0,26,24,16,"<<static_cast<int>(alpha*s[Opacity]/100)<<");Background(0,26,24,16,"<<static_cast<int>(alpha*s[Opacity]/100)<<");Gradient(0,26,24,16,"<<static_cast<int>(alpha*s[Opacity]/100)<<");}\n";
        const int* ownRgb=Colours[static_cast<int>(s[OwnColour])];const int ownAlpha=static_cast<int>(alpha*s[OwnOpacity]/100);
        out<<"DefineColorGroup(\"KfOwn"<<p<<"\"){Foreground(0,"<<ownRgb[0]<<','<<ownRgb[1]<<','<<ownRgb[2]<<','<<ownAlpha<<");Background(0,"<<ownRgb[0]<<','<<ownRgb[1]<<','<<ownRgb[2]<<','<<ownAlpha<<");Gradient(0,"<<ownRgb[0]<<','<<ownRgb[1]<<','<<ownRgb[2]<<','<<ownAlpha<<");}\n";
    }out<<"}\nConfigureVarSys(){";
    for(int r=0;r<10;++r)for(const char*part:{"killer","victim","cause"})out<<"CreateString(\"vrv.kf."<<part<<r<<"\",\"\");";
    out<<"}\nCreateControl(\"VrvKillfeed\",\"STATIC\"){Geometry(\"LEFT\",\"TOP\");Position(0,0);Size("<<l.width<<','<<l.rowHeight*static_cast<int>(s[Rows])<<");Style(\"TRANSPARENT\",\"INERT\");\n";
    const char*font=s[Font]<1?"TINY":s[Font]<2?"SMALL":"MEDIUM";
    const int nameY=(l.rowHeight-13)/2;
    for(int r=0;r<static_cast<int>(s[Rows]);++r)for(int p=0;p<4;++p){out<<"CreateControl(\""<<Leaf(r,p)<<"\",\"STATIC\"){Position(0,"<<r*l.rowHeight<<");Size("<<l.width<<','<<l.rowHeight<<");Style(\"TRANSPARENT\",\"INERT\");\n";
        if(s.On(Background))out<<"CreateControl(\"Bg\",\"STATIC\"){Position(0,0);Size("<<l.width<<','<<l.rowHeight<<");Style(\"INERT\");ColorGroup(\"KfB"<<p<<"\");}\n";
        const int stroke=std::clamp(static_cast<int>(std::lround(s[OwnThickness]*physical.scale/physical.cfgScale)),1,(std::max)(1,(std::min)(l.width,l.rowHeight)/2));
        out<<"CreateControl(\"OwnBorder\",\"STATIC\"){Position(0,0);Size("<<l.width<<','<<l.rowHeight<<");Style(\"TRANSPARENT\",\"INERT\");\n";
        for(int edge=0;edge<4;++edge){const bool horizontal=edge<2;
            const int x=edge==3?l.width-stroke:0,y=edge==1?l.rowHeight-stroke:0;
            out<<"CreateControl(\"Edge"<<edge<<"\",\"STATIC\"){Position("<<x<<','<<y<<");Size("<<(horizontal?l.width:stroke)<<','<<(horizontal?stroke:l.rowHeight)<<");Style(\"INERT\");ColorGroup(\"KfOwn"<<p<<"\");}\n";
        }out<<"}\n";
        for(int c=0;c<8;++c)for(int n=0;n<2;++n){const int x=n?12+l.killerWidth+l.icon*3:4;
            out<<"CreateControl(\""<<(n?"VName":"KName")<<c<<"\",\"STATIC\"){Position("<<x<<','<<nameY<<");Size("<<(n?l.victimWidth:l.killerWidth)<<",18);Font(\""<<font<<"\");Text(\"%s\");UseVar(\"vrv.kf."<<(n?"victim":"killer")<<r<<"\");JustifyText(\""<<(n?"LEFT":"RIGHT")<<"\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"KfC"<<c<<"P"<<p<<"\");}\n";}
        for(int slot=0;slot<3;++slot)for(size_t i=0;i<icons.entries.size();++i){if(!IconSlot(icons.entries[i],slot))continue;
            out<<"CreateControl(\""<<IconControl(slot,static_cast<int>(i))<<"\",\"STATIC\"){Position("<<8+l.killerWidth+slot*l.icon<<','<<(l.rowHeight-l.icon)/2<<");Size("<<l.icon<<','<<l.icon<<");Style(\"INERT\");ColorGroup(\"KfC"<<((i||slot==1)?8:2)<<"P"<<p<<"\");";
            if(i)out<<"Image(\""<<icons.entries[i].texture<<".tga\");";else if(slot==1)out<<"Image(\""<<fallback<<".dds\");";else out<<"Style(\"TRANSPARENT\");Font(\"TINY\");Text(\"?\");JustifyText(\"CENTER\");";out<<"}\n";
        }
        for(size_t i=0;i<reticles.size();++i){const auto&sprite=reticles[i];if(sprite.texture.empty())continue;
            const int w=sprite.w>=sprite.h?l.icon:(std::max)(1,l.icon*sprite.w/sprite.h);
            const int h=sprite.h>=sprite.w?l.icon:(std::max)(1,l.icon*sprite.h/sprite.w);
            // Native Image takes end coordinates, unlike sprite.stb W/H.
            out<<"CreateControl(\"Ret"<<i<<"\",\"STATIC\"){Position("<<8+l.killerWidth+l.icon+(l.icon-w)/2<<','<<(l.rowHeight-h)/2<<");Size("<<w<<','<<h<<");Style(\"INERT\");ColorGroup(\"KfC8P"<<p<<"\");Image(\""<<sprite.texture<<".dds\","<<sprite.u<<','<<sprite.v<<','<<sprite.u+sprite.w<<','<<sprite.v+sprite.h<<");}\n";
        }
        out<<"CreateControl(\"Cause\",\"STATIC\"){Position("<<8+l.killerWidth+l.icon<<','<<nameY<<");Size("<<l.icon<<",18);Font(\"TINY\");Text(\"%s\");UseVar(\"vrv.kf.cause"<<r<<"\");JustifyText(\"CENTER\");Style(\"TRANSPARENT\",\"INERT\");ColorGroup(\"KfC2P"<<p<<"\");}\n}\n";
    }out<<"}\n";return out.str();
}
inline std::string NeutralReticleTexture(){
    constexpr int side=32;std::vector<unsigned char> rgba(side*side*4,0);
    for(int y=0;y<side;++y)for(int x=0;x<side;++x){
        const int dx=std::abs(2*x-(side-1)),dy=std::abs(2*y-(side-1));
        if(!((dx<=1&&dy>=7&&dy<=23)||(dy<=1&&dx>=7&&dx<=23)||(dx<=1&&dy<=1)))continue;
        auto* pixel=rgba.data()+(y*side+x)*4;pixel[0]=pixel[1]=pixel[2]=pixel[3]=255;
    }
    return hitmarker::Dds(side,side,rgba);
}
inline std::vector<hudtune::Box> PanelButtons(){
    auto out=gameprefs::EditorButtons(14,0);
    for(int i=0;i<PageCount;++i)out.push_back({i*90,hudtune::kTAB_Y,86,gameprefs::kBUTTON_H,10+i});
    return out;
}
inline std::string SettingsPanelConfig(){using namespace gameprefs;std::string out="ConfigureVarSys(){CreateInteger(\"vrv.kf.press\",0);CreateString(\"vrv.kf.status\",\"\");";
    for(int i=0;i<14;++i)out+="CreateString(\"vrv.kf.label"+std::to_string(i)+"\",\"\");CreateString(\"vrv.kf.value"+std::to_string(i)+"\",\"\");";
    out+=gameprefs::HelpVars("vrv.kf");out+="}\n"+gameprefs::PanelWindow("VrvKillfeedSettings","VRV Tactical Killfeed");
    const auto command=[](int code){return "Cmd(\"vrv.kf.press "+std::to_string(code)+"\");";};
    for(int i=0;i<14;++i){const auto n=std::to_string(i);const int y=kEDITOR_TOP+i*kEDITOR_PITCH;
        out+=StaticCfg("Label"+n,0,y,430,13,"%s",("vrv.kf.label"+n).c_str(),"LEFT");
        out+=StaticCfg("Value"+n,435,y,300,13,"%s",("vrv.kf.value"+n).c_str(),"LEFT");
        out+=ButtonCfg("Minus"+n,kEDITOR_MINUS,y,28,"-",command(100+i*2));out+=ButtonCfg("Plus"+n,kEDITOR_PLUS,y,28,"+",command(101+i*2));}
    out+=HelpCfg("vrv.kf");
    out+=StaticCfg("Status",0,hudtune::kSTATUS_Y,hudtune::kPANEL_W,12,"%s","vrv.kf.status","LEFT");
    out+=StaticCfg("Keys",0,hudtune::kNOTE_Y,hudtune::kPANEL_W,13,"Click a label for help. Arrows select/edit; Enter acts; PgUp/PgDn sections. Network: own human deaths only.",nullptr,"LEFT");
    out+=ButtonCfg("ResetPage",0,hudtune::kSLOT_Y,190,"Reset page to defaults",command(2));
    out+=ButtonCfg("ResetAll",194,hudtune::kSLOT_Y,230,"Reset all to defaults",command(3));
    for(int i=0;i<PageCount;++i)out+=ButtonCfg("Tab"+std::to_string(i),i*90,hudtune::kTAB_Y,86,PageNames[i],command(10+i));
    out+=ButtonCfg("Close",hudtune::kCLOSE_X,hudtune::kCLOSE_Y,hudtune::kCLOSE_W,"Back",command(1));return out+"}\n";
}
} }
