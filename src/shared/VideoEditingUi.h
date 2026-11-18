#pragma once
#include "VideoEditing.h"
#include "HudTuner.h"
namespace vrv { namespace video {
inline constexpr const char* Window="|VrvVideoEditor",*Press="vrv.video.press";
inline constexpr int UiRows=15,UiTop=28,UiPitch=18;
inline constexpr int PanelWidth=820,PanelHeight=432;
inline constexpr const char* Sections[]={"Free","Lens","Pod","Pod lens","HUD","Hotkeys","Time","Speeds","Physics","Forces","Depth","Capture"};
inline constexpr int SectionCount=sizeof(Sections)/sizeof(Sections[0]),TabWidth=658/SectionCount;
inline constexpr int QuickAmounts[]={50,10,5,1,-1,-5,-10,-50};
struct Button {std::string name,text;int x,y,w,code;};
inline const std::vector<Button>& Buttons() {
    static const auto buttons=[] {
        std::vector<Button> out;
        for(int i=0;i<UiRows;++i) {
            const auto n=std::to_string(i);const int y=UiTop+i*UiPitch;
            out.push_back({"Minus"+n,"-",610,y,42,100+i*3});
            out.push_back({"Plus"+n,"+/Bind",656,y,42,101+i*3});
            out.push_back({"Reset"+n,"Reset",704,y,65,102+i*3});
        }
        out.push_back({"ResetPage","Reset this section",0,380,170,2});
        out.push_back({"ResetAll","Reset video settings",180,380,170,3});
        out.push_back({"Preview","Toggle filming HUD",360,380,190,4});
        out.push_back({"BoardPod","Enter Camera Pod",560,380,170,5});
        for(int i=0;i<8;++i)out.push_back({"Quick"+std::to_string(i),(QuickAmounts[i]>0?"+":"")+std::to_string(QuickAmounts[i]),120+i*74,360,70,30+i});
        for(int i=0;i<SectionCount;++i)out.push_back({"Tab"+std::to_string(i),Sections[i],i*TabWidth,404,TabWidth-2,10+i});
        // Shown only on the Capture tab; Refresh activates them there.
        out.push_back({"EditPath","Folder...",716,360,100,6});
        out.push_back({"Record","Record",740,380,80,7});
        out.push_back({"Close","Back",740,404,80,1});return out;
    }();return buttons;
}
inline bool ToPanel(int px,int py,int width,int height,float scale,float& x,float& y) {
    if(width<=0||height<=0||!std::isfinite(scale)||scale<=0)return false;
    x=(px-(width-PanelWidth*scale)*.5f)/scale;
    y=(py-(height-PanelHeight*scale)*.5f)/scale;return true;
}
inline int HitCode(float x,float y) {
    for(const auto& b:Buttons())if(x>=b.x&&x<b.x+b.w&&y>=b.y&&y<b.y+12)return b.code;
    return 0;
}
inline std::string UiCfg() {
    std::string out="ConfigureVarSys(){CreateInteger(\"vrv.video.press\",0);CreateString(\"vrv.video.status\",\"\");CreateString(\"vrv.video.title\",\"\");CreateString(\"vrv.video.help2\",\"\");";
    for(int i=0;i<UiRows;++i)out+="CreateString(\"vrv.video.row"+std::to_string(i)+"\",\"\");";
    out+="}\r\nCreateControl(\"VrvVideoEditor\",\"WINDOW\"){Geometry(\"HCENTRE\",\"VCENTRE\");Position(0,0);Size("+std::to_string(PanelWidth)+","+std::to_string(PanelHeight)+");BorderSize(10);BevelSize(5);Style(\"OUTLINE\");";
    const auto label=[&](const std::string&name,int x,int y,int w,const std::string&text,const char* var=nullptr){
        return "CreateControl(\""+name+"\",\"STATIC\"){Position("+std::to_string(x)+","+std::to_string(y)+");Size("+std::to_string(w)+",14);Font(\"TINY\");Style(\"TRANSPARENT\");Text(\""+text+"\");"+(var?"UseVar(\""+std::string(var)+"\");":"")+"}";};
    const auto button=[&](const std::string& name,int x,int y,int w,const std::string&text,int code){
        return "CreateControl(\""+name+"\",\"BUTTON\"){Position("+std::to_string(x)+","+std::to_string(y)+");Size("+std::to_string(w)+",12);Font(\"TINY\");Style(\"ROLLOVER\",\"OUTLINE\");Text(\""+text+"\");NotifyParent(\"Button::Press\",\""+name+"\");}OnEvent(\""+name+"\"){Cmd(\"vrv.video.press "+std::to_string(code)+"\");}";};
    out+=label("Title",0,5,820,"%s","vrv.video.title");
    for(int i=0;i<UiRows;++i) {
        const auto n=std::to_string(i),var="vrv.video.row"+n;const int y=UiTop+i*UiPitch;
        out+=label("Row"+n,0,y,604,"%s",var.c_str());
    }
    out+=label("Help",0,300,820,"WASD move; R/F up/down; mouse / arrows aim; Shift fast; Ctrl precise.");
    out+=label("Help2",0,316,820,"%s","vrv.video.help2");
    out+=label("Status",0,342,820,"%s","vrv.video.status");
    out+=label("QuickLabel",0,360,116,"Selected value:");
    for(const auto& b:Buttons())out+=button(b.name,b.x,b.y,b.w,b.text,b.code);
    return out+"}\r\nCmd(\"iface.deactivate VrvVideoEditor\");\r\n";
}
} }
