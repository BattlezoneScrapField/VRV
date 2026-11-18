#pragma once
// Local presentation and solo director settings. No simulation randomness.
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "CameraPodPhysics.h"
#include "VideoDepthSettings.h"

namespace vrv { namespace video {
enum Hud { Reticle,MapRadar,CockpitRadar,TargetView,Gauges,Weapons,Groups,Commands,
    Selection,Objectives,Chat,Score,Killfeed,Overlays,WorldLabels,HudCount };
enum Action { HudToggle,Freeze,Slower,Faster,NormalTime,CameraHome,Level,
    RollLeft,RollRight,ZoomIn,ZoomOut,AiPause,SpeedOne,SpeedTwo,SpeedThree,
    CaptureStart,CaptureStop,CaptureToggle,ActionCount };
enum { Shift=256,Control=512,Alt=1024 };
inline constexpr const char* HudNames[]={"Reticle","Map radar","Cockpit radar","Target camera",
    "Hull / ammo / scrap","Weapon list","Squads / bases","Command menu","Selection / action info",
    "Objectives / info","Chat","Scoreboard / timer","Killfeed","VRV combat overlays","World labels / selection brackets"};
inline constexpr const char* ActionNames[]={"Filming HUD profile","Freeze / resume world","Slower world","Faster world",
    "Normal world time","Camera return to start","Level horizon","Roll left (hold)","Roll right (hold)","Zoom in (hold)","Zoom out (hold)","Pause / resume VRV AI script",
    "Camera speed preset 1","Camera speed preset 2","Camera speed preset 3",
    "Start frame recording","Stop frame recording","Start / stop frame recording"};
// Shift+F5 remains the familiar HUD key. Director keys avoid stock weapons,
// squad keys, P spectator cycling and Space cinematic skipping. Frame recording
// adds Ctrl+F11 / Ctrl+Shift+F11 / Alt+F11, none of which the game itself uses.
inline constexpr int DefaultKeys[]={Shift+0x74,Control+0x77,Control+0x76,Control+0x78,
    Control+0x79,Alt+0x24,Alt+'L',Alt+'Q',Alt+'E',Alt+0x6b,Alt+0x6d,Control+0x75,'Z','X','C',
    Control+0x7a,Control+Shift+0x7a,Alt+0x7a};
struct Row {std::string key,label;float low,high,initial,step;int section;};
inline const std::vector<Row>& Rows() {
    static const std::vector<Row> rows=[] {
        std::vector<Row> out;
        for(int profile=0;profile<2;++profile) {
            const std::string p=profile?"pod.":"free.";const int section=profile*2;
            const auto add=[&](const char* key,const char* label,float lo,float hi,float def,float step,int extra=0) {
                out.push_back({p+key,label,lo,hi,def,step,section+extra});};
            add("enabled","Enhanced camera",0,1,1,1);
            add("speed","Movement metres / second",.1f,2000,profile?30.f:60.f,5);
            add("boost","Shift speed multiplier",1,20,4,.25f);
            add("precision","Ctrl speed multiplier",.01f,1,.15f,.05f);
            add("accel","Acceleration seconds (0 = instant)",0,5,.15f,.05f);
            add("brake","Braking seconds (0 = instant)",0,5,.2f,.05f);
            add("moveSmooth","Position smoothing seconds (0 = instant)",0,3,0,.05f);
            add("angleSmooth","Rotation smoothing seconds",0,3,.12f,.02f);
            add("sensitivity","Mouse degrees per count",.001f,2,.08f,.01f);
            add("yawRate","Keyboard yaw degrees / second",1,360,90,5);
            add("pitchRate","Keyboard pitch degrees / second",1,360,70,5);
            add("vertical","Vertical speed multiplier",.1f,10,1,.1f);
            add("worldUp","Vertical movement in world space",0,1,1,1);
            add("ground","Keep camera above terrain",0,1,1,1);
            add("fov","Field of view degrees",10,140,75,1,1);
            add("fovRate","Zoom degrees / second",1,120,25,1,1);
            add("zoomSmooth","Zoom smoothing seconds (0 = instant)",0,3,.12f,.02f,1);
            add("rollRate","Roll degrees / second",1,180,45,1,1);
            add("rollSmooth","Roll smoothing seconds",0,3,.15f,.05f,1);
            add("pitchMin","Minimum pitch degrees",-89,0,-89,1,1);
            add("pitchMax","Maximum pitch degrees",0,89,89,1,1);
            add("yawOffset","Yaw framing offset degrees",-180,180,0,1,1);
            add("pitchOffset","Pitch framing offset degrees",-89,89,0,1,1);
            add("tilt","Fixed camera tilt degrees",-180,180,0,1,1);
            add("invert","Invert mouse pitch",0,1,0,1,1);
            add("horizon","Lock horizon / disable manual roll",0,1,0,1,1);
            // Free camera only: the Camera Pod keeps its upright stock limits.
            if(!profile)add("pitchWrap","Cross the poles / full vertical loop",0,1,0,1,1);
        }
        for(int h=0;h<HudCount;++h)out.push_back({"hud."+std::to_string(h),HudNames[h],0,1,h<=MapRadar?1.f:0.f,1,4});
        out.push_back({"free.cleanHud","Clean screen automatically in freeview",0,1,1,1,0});
        for(int a=0;a<CaptureStart;++a)out.push_back({"key."+std::to_string(a),ActionNames[a],0,2047,static_cast<float>(DefaultKeys[a]),1,5});
        out.push_back({"time.enabled","Solo Camera Pod time controls",0,1,1,1,6});
        out.push_back({"time.minimum","Minimum time multiplier",.01f,1,.05f,.01f,6});
        out.push_back({"time.maximum","Maximum time multiplier",1,8,4,.25f,6});
        for(int i=0;i<3;++i)out.push_back({"speed.preset."+std::to_string(i),"Camera speed preset "+std::to_string(i+1)+" metres / second",.1f,2000,i==0?10.f:i==1?60.f:200.f,5,7});
        for(int i=0;i<podphysics::FieldCount;++i) {
            const auto& f=podphysics::Fields[i];out.push_back({podphysics::Key(i),f.label,-1,f.maximum,-1,f.step,i<9?8:9});
        }
        out.push_back({"physics.gravity","Pod gravity (metres / second squared)",-1,1000,-1,1,9});
        out.push_back({"capture.depth.enabled","Record Z-depth layer",0,1,0,1,10});
        out.push_back({"capture.depth.encoding","Z encoding: 0 raw / 1 distance / 2 range",0,2,1,1,10});
        out.push_back({"capture.depth.near","Z range near (engine distance)",0,1000000,.1f,.1f,10});
        out.push_back({"capture.depth.far","Z range far / infinite background",.1f,10000000,1000,10,10});
        out.push_back({"capture.depth.invert","Invert normalized Z (raw / range only)",0,1,0,1,10});
        out.push_back({"capture.depth.samples","MSAA: 0 first / 1 minimum / 2 maximum",0,2,0,1,10});
        // Exact rational presets 24, 25, 29.97, 30, 50, 60, 120 and 240 fps. -1
        // takes the numerator/denominator rows instead of a preset. Preset 5
        // stays the 60 fps default, so an existing saved profile keeps its rate.
        out.push_back({"capture.fps","Frame rate preset 0-7 (24/25/29.97/30/50/60/120/240), -1 custom",-1,7,5,1,11});
        out.push_back({"capture.fps.numerator","Custom frame rate numerator",1,240000,60000,1,11});
        out.push_back({"capture.fps.denominator","Custom frame rate denominator",1,10000,1001,1,11});
        out.push_back({"capture.layer.world","Record world layer",0,1,1,1,11});
        out.push_back({"capture.layer.objects","Record object layer",0,1,1,1,11});
        out.push_back({"capture.layer.effects","Record cut-out effect layer",0,1,1,1,11});
        out.push_back({"capture.layer.other","Record other / HUD layer",0,1,1,1,11});
        out.push_back({"capture.audio","Record separate synchronised sound",0,1,1,1,11});
        out.push_back({"capture.camera","Record 3D camera",0,1,1,1,11});
        out.push_back({"capture.hdr","Keep linear HDR layer values (EXR)",0,1,0,1,11});
        out.push_back({"capture.ordered","Record ordered passes (needed for separate layers)",0,1,1,1,11});
        // Recording shortcuts sit with the capture settings they start; the
        // binding rows are recognised by their key prefix, not by the tab.
        for(int a=CaptureStart;a<ActionCount;++a)out.push_back({"key."+std::to_string(a),ActionNames[a],0,2047,static_cast<float>(DefaultKeys[a]),1,11});
        return out;
    }();return rows;
}
struct Config {
    std::map<std::string,float> values;
    // The player types an absolute path whose last component is the take
    // folder. Export creates that folder and its layer subdirectories.
    std::string path;
    // A relative path, a reserved character or a bare drive/directory would
    // make the take folder ambiguous, so it is refused before export runs.
    // Reserved device names, empty, dot and dot-dot components and a trailing
    // space or dot are refused too: Windows would silently use another folder.
    static bool ValidPath(const std::string& text) {
        if(text.empty()||text.size()>512)return false;
        for(const unsigned char c:text)if(c<32||c=='"'||c=='<'||c=='>'||c=='|'||c=='?'||c=='*')return false;
        if(text.back()=='\\'||text.back()=='/')return false;
        const bool unc=text.size()>2&&(text[0]=='\\'||text[0]=='/')&&(text[1]=='\\'||text[1]=='/');
        const bool drive=text.size()>2&&std::isalpha(static_cast<unsigned char>(text[0]))&&text[1]==':'&&(text[2]=='\\'||text[2]=='/');
        if(!unc&&!drive)return false;
        static const char* const reserved[]={"CON","PRN","AUX","NUL","COM1","COM2","COM3","COM4","COM5",
            "COM6","COM7","COM8","COM9","LPT1","LPT2","LPT3","LPT4","LPT5","LPT6","LPT7","LPT8","LPT9"};
        std::string name;
        for(size_t i=unc?2:3;i<=text.size();++i) {
            const char c=i<text.size()?text[i]:'\\';
            if(c=='\\'||c=='/') {
                if(name.empty()||name=="."||name=="..")return false;
                if(name.back()==' '||name.back()=='.')return false;
                std::string upper;for(const char letter:name)upper+=static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
                for(const char* device:reserved)if(upper==device)return false;
                name.clear();continue;
            }
            if(c==':')return false;
            name+=c;
        }
        return true;
    }
    bool ChangePath(const std::string& value,std::string& reason) {
        if(!ValidPath(value)){reason="Enter an absolute output folder whose last name is the take folder, such as D:\\capture\\take name.";return false;}
        path=value;reason.clear();return true;
    }
    float Get(const std::string& key) const {
        for(const auto& row:Rows())if(row.key==key) {
            const auto i=values.find(key);const float v=i==values.end()?row.initial:i->second;
            return std::isfinite(v)?(std::max)(row.low,(std::min)(row.high,v)):row.initial;
        }return 0;
    }
    frames::DepthSettings DepthOptions()const {
        frames::DepthSettings out;out.enabled=Get("capture.depth.enabled")!=0;out.encoding=static_cast<frames::DepthEncoding>(static_cast<int>(std::lround(Get("capture.depth.encoding"))));
        out.nearDistance=Get("capture.depth.near");out.farDistance=Get("capture.depth.far");out.invert=Get("capture.depth.invert")!=0;out.samples=static_cast<frames::DepthSamples>(static_cast<int>(std::lround(Get("capture.depth.samples"))));out.Validate();return out;
    }
    bool ChangeDepth(const std::string& key,float value,std::string& reason) {
        if(key.compare(0,14,"capture.depth.")!=0)return false;
        bool known=false;for(const auto& row:Rows())if(row.key==key)known=true;
        if(!known||!std::isfinite(value)){reason="Invalid depth setting or value.";return false;}
        auto previous=values;values[key]=value;
        try{DepthOptions();reason.clear();return true;}catch(const std::exception& error){values=std::move(previous);reason=error.what();return false;}
    }
    int Key(int a)const{return static_cast<int>(Get("key."+std::to_string(a)));}
    bool Keep(int h)const{return Get("hud."+std::to_string(h))!=0;}
    bool HudVisible(int h,bool manual,bool freeview)const{
        return h<0||h>=HudCount||(!(freeview&&Get("free.cleanHud")!=0)&&(!manual||Keep(h)));
    }
    bool SelectSpeed(bool pod,int preset){
        if(preset<0 || preset>=3)return false;
        values[pod?"pod.speed":"free.speed"]=Get("speed.preset."+std::to_string(preset));return true;
    }
};
inline std::string Save(const Config& c) {
    std::ostringstream out;out<<"VRV-video 1\n";out.precision(9);
    for(const auto& r:Rows())out<<r.key<<' '<<c.Get(r.key)<<'\n';
    out<<"capture.path="<<c.path<<'\n';return out.str();
}
inline bool Parse(const std::string& text,Config& c) {
    std::istringstream in(text);std::string line;if(!std::getline(in,line))return false;
    if(!line.empty()&&line.back()=='\r')line.pop_back();if(line!="VRV-video 1")return false;
    Config next;while(std::getline(in,line)) {
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.compare(0,13,"capture.path=")==0) {
            const std::string value=line.substr(13);
            if(!value.empty()&&!Config::ValidPath(value))return false;
            next.path=value;continue;
        }
        std::istringstream row(line);std::string key,extra;float value=0;
        if(!(row>>key>>value)||row>>extra||!std::isfinite(value))return false;
        for(const auto&r:Rows())if(r.key==key){next.values[key]=(std::max)(r.low,(std::min)(r.high,value));break;}
    }try{next.DepthOptions();}catch(const std::exception&){return false;}c=std::move(next);return true;
}
inline bool Matches(int binding,int key,int modifiers) {return binding && (binding&255)==key && (binding&~255)==modifiers;}
struct Vec {double x=0,y=0,z=0;Vec operator+(Vec b)const{return{x+b.x,y+b.y,z+b.z};}Vec operator-(Vec b)const{return{x-b.x,y-b.y,z-b.z};}Vec operator*(double f)const{return{x*f,y*f,z*f};}};
inline double Length(Vec v){return std::sqrt(v.x*v.x+v.y*v.y+v.z*v.z);}
inline double Blend(double seconds,double dt){return seconds<=0?1:-std::expm1(-dt/seconds);}
inline double Wrap(double a){return std::remainder(a,360.);}
inline constexpr double Radians=3.14159265358979323846/180.;
struct Input {double forward=0,side=0,up=0,mouseX=0,mouseY=0,yaw=0,pitch=0,roll=0,zoom=0;bool boost=false,precision=false;};
struct Rig {
    bool ready=false;Vec position,target,velocity,home;double yaw=0,pitch=0,shownYaw=0,shownPitch=0,roll=0,shownRoll=0,fov=75,shownFov=75,homeYaw=0,homePitch=0;
    void Start(const float* pose) {
        position=target=home={pose[12],pose[13],pose[14]};velocity={};
        yaw=shownYaw=homeYaw=std::atan2(pose[8],pose[10])/Radians;
        pitch=shownPitch=homePitch=std::asin((std::max)(-1.,(std::min)(1.,static_cast<double>(pose[9]))))/Radians;
        roll=shownRoll=0;ready=true;
    }
    void Home(){position=target=home;velocity={};yaw=shownYaw=homeYaw;pitch=shownPitch=homePitch;roll=shownRoll=0;}
    // Zoom eases towards fov, so a lens change never snaps in one frame.
    void SetFov(double value){fov=shownFov=(std::max)(10.,(std::min)(140.,value));}
    void Step(const Config& c,bool pod,const Input& in,double dt,float* pose) {
        if(!ready)Start(pose);if(!std::isfinite(dt)||dt<=0)return;dt=(std::min)(dt,.1);
        const std::string p=pod?"pod.":"free.";const auto get=[&](const char* key){return c.Get(p+key);};
        // Yaw and its shown value stay continuous: wrapping the target would
        // make the smooth path turn the short way, so a flick over half a turn
        // would spin the camera backwards (T-897). Only the engine-facing
        // field is wrapped.
        yaw+=in.mouseX*get("sensitivity")+in.yaw*get("yawRate")*dt;
        const double aimed=pitch-in.mouseY*get("sensitivity")*(get("invert")?-1:1)+in.pitch*get("pitchRate")*dt;
        pitch=get("pitchWrap")?aimed:(std::max)(static_cast<double>(get("pitchMin")),(std::min)(static_cast<double>(get("pitchMax")),aimed));
        roll=get("horizon")?0:Wrap(roll+in.roll*get("rollRate")*dt);
        const double a=Blend(get("angleSmooth"),dt);shownYaw+=(yaw-shownYaw)*a;shownPitch+=(pitch-shownPitch)*a;
        shownRoll=Wrap(shownRoll+Wrap(roll-shownRoll)*Blend(get("rollSmooth"),dt));
        const double y=shownYaw*Radians,t=shownPitch*Radians;
        Vec front{std::sin(y)*std::cos(t),std::sin(t),std::cos(y)*std::cos(t)},right{std::cos(y),0,-std::sin(y)},up{-std::sin(y)*std::sin(t),std::cos(t),-std::cos(y)*std::sin(t)};
        const double length=Length({in.side,in.up,in.forward}),normalizer=length>1?1/length:1;
        Vec direction=(front*in.forward+right*in.side+(get("worldUp")?Vec{0,1,0}:up)*(in.up*get("vertical")))*normalizer;
        const double speed=get("speed")*(in.boost?get("boost"):1)*(in.precision?get("precision"):1);
        velocity=velocity+(direction*speed-velocity)*Blend(length>0?get("accel"):get("brake"),dt);
        target=target+velocity*dt;position=position+(target-position)*Blend(get("moveSmooth"),dt);
        fov=(std::max)(10.,(std::min)(140.,fov+in.zoom*get("fovRate")*dt));shownFov+=(fov-shownFov)*Blend(get("zoomSmooth"),dt);
        const double aimedPitch=shownPitch+get("pitchOffset");
        const double fy=(shownYaw+get("yawOffset"))*Radians,fp=(get("pitchWrap")?aimedPitch:(std::max)(-89.,(std::min)(89.,aimedPitch)))*Radians,fr=(shownRoll+get("tilt"))*Radians;
        front={std::sin(fy)*std::cos(fp),std::sin(fp),std::cos(fy)*std::cos(fp)};right={std::cos(fy),0,-std::sin(fy)};up={-std::sin(fy)*std::sin(fp),std::cos(fp),-std::cos(fy)*std::sin(fp)};
        const Vec rr=right*std::cos(fr)+up*std::sin(fr),uu=up*std::cos(fr)-right*std::sin(fr);
        const Vec v[]={rr,uu,front,position};for(int i=0;i<4;++i){pose[i*4]=static_cast<float>(v[i].x);pose[i*4+1]=static_cast<float>(v[i].y);pose[i*4+2]=static_cast<float>(v[i].z);pose[i*4+3]=i==3?1.f:0.f;}
    }
};
// Accumulated offset stays in the engine clock. Undoing it would fast-forward
// the whole battle to wall time. A native pause adds its own offset instead.
inline double TimeOffset(double now,double previous,double scale,bool paused) {
    if(paused||!std::isfinite(now)||!std::isfinite(previous)||!std::isfinite(scale)||scale<0||scale>8)return 0;
    return (1-scale)*(std::max)(0.,now-previous);
}
struct TimeScaleClock {
    bool owned=false;
    void Apply(double now,double& previous,double& offset,double& correction,double scale,bool paused) {
        if(paused||!std::isfinite(now)||!std::isfinite(previous)||!std::isfinite(offset)||!std::isfinite(scale)||scale<0||scale>8)return;
        if(scale==1&&!owned)return;
        // Native Update derives both simulation time and frame delta here.
        // Scaling only the offset leaves animation/prediction on wall time.
        correction=0;
        if(scale==1){owned=false;return;}
        owned=true;
        const double dt=(std::max)(0.,now-previous);
        offset+=TimeOffset(now,previous,scale,false);
        previous=now-dt*scale;
    }
};
} }
