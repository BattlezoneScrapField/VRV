#pragma once
// Incoming damage is local presentation. No handles, SDK calls or world writes.
#include "Hitmarker.h" // Existing sRGB DDS writer.
#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace vrv { namespace damagedirection {
enum Edge {Top,Right,Bottom,Left,EdgeCount};
constexpr int FadeLevels=8;
struct Vec {float x=0,y=0,z=0;};
inline bool Finite(Vec a) {return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}
inline float Dot(Vec a,Vec b) {return a.x*b.x+a.y*b.y+a.z*b.z;}
inline bool Unit(Vec a,Vec& result) {
    const float length=Dot(a,a);
    if(!Finite(a)||!std::isfinite(length)||length<1e-10f) return false;
    const float inverse=1/std::sqrt(length);result={a.x*inverse,a.y*inverse,a.z*inverse};return true;
}
using Weights=std::array<float,EdgeCount>;
// Bearings use the viewing camera, so turning the view changes the indicated
// side even if the craft body stays still. Front/back map to top/bottom; an
// oblique hit may light adjacent edges. Purely overhead/below uses camera up.
inline Weights Bearing(Vec towardSource,Vec cameraRight,Vec cameraUp,Vec cameraFront) {
    Vec direction,right,up,front;
    if(!Unit(towardSource,direction)||!Unit(cameraRight,right)||!Unit(cameraUp,up)||!Unit(cameraFront,front)||
       std::fabs(Dot(right,front))>.05f||std::fabs(Dot(right,up))>.05f||std::fabs(Dot(up,front))>.05f) return {};
    float x=Dot(direction,right),z=Dot(direction,front);
    const float planar=std::sqrt(x*x+z*z);
    if(planar<1e-4f) {
        const float y=Dot(direction,up);
        return y>0?Weights{1,0,0,0}:y<0?Weights{0,0,1,0}:Weights{};
    }
    x/=planar;z/=planar;
    const auto visible=[](float component){return component>.35f?(std::min)(1.0f,component):0.0f;};
    return {visible(z),visible(x),visible(-z),visible(-x)};
}
struct Timeline {
    std::array<double,EdgeCount> start{{-1,-1,-1,-1}};
    Weights peak{};
    double last=-1;
    void Reset() {start.fill(-1);peak.fill(0);last=-1;}
    float Alpha(int edge,double now,double duration) const {
        if(edge<0||edge>=EdgeCount||!std::isfinite(now)||!std::isfinite(duration)||duration<=0||start[edge]<0||
           now<start[edge]||now-start[edge]>=duration) return 0;
        return peak[edge]*static_cast<float>(1-(now-start[edge])/duration);
    }
    bool Hit(const Weights& weights,double now,double duration) {
        if(!std::isfinite(now)||now<0||!std::isfinite(duration)||duration<=0) return false;
        for(float weight:weights) if(!std::isfinite(weight)||weight<0||weight>1) return false;
        if(last>=0&&now<last) Reset();
        last=now;bool any=false;
        for(int i=0;i<EdgeCount;++i) if(weights[i]>0) {
            peak[i]=(std::max)(Alpha(i,now,duration),weights[i]);start[i]=now;any=true;
        }
        return any;
    }
    int Frame(int edge,double now,double duration) const {
        const float alpha=Alpha(edge,now,duration);
        return alpha>0?(std::min)(FadeLevels-1,static_cast<int>(std::ceil(alpha*FadeLevels))-1):-1;
    }
};
struct Style {int opacity=70,red=255,green=0,blue=0;};
struct Settings {
    int icons=1,size=100,width=100,height=100,gap=8,shiftX=0,shiftY=0;
    int mask=1,maskStrength=30,coverage=25,maskTime=6,softness=100;
};
struct Setting {const char* key;int Settings::* member;int low,high,initial;};
inline constexpr Setting Fields[]={
    {"damage.icons",&Settings::icons,0,1,1},{"damage.size",&Settings::size,25,300,100},
    {"damage.width",&Settings::width,25,300,100},{"damage.height",&Settings::height,25,300,100},
    {"damage.gap",&Settings::gap,0,256,8},{"damage.shiftx",&Settings::shiftX,-512,512,0},
    {"damage.shifty",&Settings::shiftY,-512,512,0},{"damage.mask",&Settings::mask,0,1,1},
    {"damage.strength",&Settings::maskStrength,0,100,30},{"damage.coverage",&Settings::coverage,5,80,25},
    {"damage.duration",&Settings::maskTime,1,50,6},{"damage.softness",&Settings::softness,10,400,100}
};
inline Settings Clamped(Settings s) {
    for(const auto& f:Fields)s.*(f.member)=std::clamp(s.*(f.member),f.low,f.high);return s;
}
inline Settings SettingsFromValues(const std::map<std::string,float>& values) {
    Settings s;
    for(const auto& f:Fields) {
        const auto found=values.find(f.key);
        if(found!=values.end()&&std::isfinite(found->second))
            s.*(f.member)=static_cast<int>(std::round(std::clamp(found->second,static_cast<float>(f.low),static_cast<float>(f.high))));
    }
    return s;
}
inline bool SameSettings(Settings a,Settings b) {
    for(const auto& f:Fields)if(a.*(f.member)!=b.*(f.member))return false;return true;
}
inline Style Clamped(Style s) {
    s.opacity=std::clamp(s.opacity,0,100);s.red=std::clamp(s.red,0,255);
    s.green=std::clamp(s.green,0,255);s.blue=std::clamp(s.blue,0,255);return s;
}
constexpr const char* EdgeId(Edge e) {return e==Top?"T":e==Right?"R":e==Bottom?"B":"L";}
inline int Width(Edge edge) {return edge==Top||edge==Bottom?64:20;}
inline int Height(Edge edge) {return edge==Top||edge==Bottom?20:64;}
// Original vector geometry rasterized into the same DDS format as the current
// hitmarker. The reference's blue/black atlas background is never a HUD pixel.
inline std::string Texture(Style style,Edge edge,int frame,float scale) {
    if(edge<0||edge>=EdgeCount||frame<0||frame>=FadeLevels||!std::isfinite(scale)||scale<.5f||scale>8) return {};
    style=Clamped(style);
    const int w=static_cast<int>(Width(edge)*scale+.5f),h=static_cast<int>(Height(edge)*scale+.5f);
    std::vector<unsigned char> rgba(static_cast<size_t>(w)*h*4,0);
    const float opacity=style.opacity*.01f*(frame+1)/FadeLevels;
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
        float u=(x+.5f)/w,v=(y+.5f)/h;
        if(edge==Right) {const float old=u;u=v;v=1-old;}
        else if(edge==Bottom) {u=1-u;v=1-v;}
        else if(edge==Left) {const float old=u;u=1-v;v=old;}
        const float side=.28f*v;
        if(u<side||u>1-side||v>.94f) continue;
        const float border=2.0f/(64*scale);
        const bool rim=u-side<border||1-side-u<border||v>.88f;
        const float glow=rim?1.0f:.12f+.65f*v*v;
        auto* pixel=rgba.data()+(static_cast<size_t>(y)*w+x)*4;
        pixel[0]=static_cast<unsigned char>(style.red);pixel[1]=static_cast<unsigned char>(style.green);
        pixel[2]=static_cast<unsigned char>(style.blue);pixel[3]=static_cast<unsigned char>(std::lround(255*opacity*glow));
    }
    return hitmarker::Dds(w,h,rgba);
}
inline std::map<std::string,std::string> Files(Style style,float scale,const std::string& root,const std::string& cfg) {
    std::map<std::string,std::string> files;
    if(!std::isfinite(scale)||scale<.5f||scale>8||root.empty()||cfg.empty()) return files;
    style=Clamped(style);
    const std::string identity=root+"_"+std::to_string(style.opacity)+"_"+std::to_string(style.red)+"_"+
        std::to_string(style.green)+"_"+std::to_string(style.blue)+"_"+std::to_string(static_cast<int>(scale*100))+"_";
    std::string text="// VRV incoming damage indicators: camera-local presentation only.\r\n";
    for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);const std::string window=root+EdgeId(edge);
        text+="CreateControl(\""+window+"\", \"STATIC\") { Geometry(\"LEFT\", \"TOP\"); Position(0,0); Size("+
            std::to_string(Width(edge))+","+std::to_string(Height(edge))+"); Style(\"TRANSPARENT\");\r\n";
        for(int frame=0;frame<FadeLevels;++frame) {
            const std::string texture=identity+EdgeId(edge)+std::to_string(frame);
            files[texture+".dds"]=Texture(style,edge,frame,scale);
            text+="CreateControl(\"F"+std::to_string(frame)+"\", \"STATIC\") { ColorGroup(\"WHITE\"); Position(0,0); Size("+
                std::to_string(Width(edge))+","+std::to_string(Height(edge))+"); Image(\""+texture+".tga\"); }\r\n";
        }
        text+="}\r\n";
        for(int frame=0;frame<FadeLevels;++frame) text+="Cmd(\"iface.deactivate |"+window+".F"+std::to_string(frame)+"\");\r\n";
        text+="Cmd(\"iface.deactivate |"+window+"\");\r\n";
    }
    files[cfg]=std::move(text);return files;
}
struct Rect {int x=0,y=0,w=0,h=0;};
inline Rect Placement(Settings settings,Edge edge,bool mask,float scale,int left,int top,int right,int bottom) {
    if(edge<0||edge>=EdgeCount||!std::isfinite(scale)||scale<.5f||scale>8||left<0||top<0||right>32768||bottom>32768||right<=left||bottom<=top)return {};
    settings=Clamped(settings);const int vw=right-left,vh=bottom-top;
    const bool horizontal=edge==Top||edge==Bottom;
    const float factor=scale*settings.size*.01f;
    int w=static_cast<int>(Width(edge)*factor*(horizontal?settings.width:settings.height)*.01f+.5f);
    int h=static_cast<int>(Height(edge)*factor*(horizontal?settings.height:settings.width)*.01f+.5f);
    if(mask) {
        const int depth=(std::min)(vw,vh)*settings.coverage/100;
        w=horizontal?vw:depth;h=horizontal?depth:vh;
    }
    w=std::clamp(w,1,vw);h=std::clamp(h,1,vh);
    const int gap=mask?0:static_cast<int>(settings.gap*scale+.5f);
    int x=left+(vw-w)/2,y=top+(vh-h)/2;
    if(edge==Top)y=top+gap;else if(edge==Bottom)y=bottom-gap-h;
    else if(edge==Left)x=left+gap;else x=right-gap-w;
    if(!mask){x+=static_cast<int>(settings.shiftX*scale);y+=static_cast<int>(settings.shiftY*scale);}
    return {std::clamp(x,left,right-w),std::clamp(y,top,bottom-h),w,h};
}
// Small reusable alpha masks stretch across the viewport; screen size never
// allocates a screen-sized texture or changes simulation state.
inline std::string MaskTexture(Style style,Settings settings,Edge edge,int frame) {
    if(edge<0||edge>=EdgeCount||frame<0||frame>=FadeLevels)return {};
    style=Clamped(style);settings=Clamped(settings);
    const bool horizontal=edge==Top||edge==Bottom;const int w=horizontal?128:64,h=horizontal?64:128;
    std::vector<unsigned char> pixels(static_cast<size_t>(w)*h*4,0);
    for(int y=0;y<h;++y)for(int x=0;x<w;++x) {
        float inward=horizontal?static_cast<float>(y)/(h-1):static_cast<float>(x)/(w-1);
        if(edge==Bottom||edge==Right)inward=1-inward;
        const float alpha=std::pow(1-inward,settings.softness*.01f)*settings.maskStrength*.01f*(frame+1)/FadeLevels;
        auto* pixel=pixels.data()+(static_cast<size_t>(y)*w+x)*4;
        pixel[0]=static_cast<unsigned char>(style.red);pixel[1]=static_cast<unsigned char>(style.green);
        pixel[2]=static_cast<unsigned char>(style.blue);pixel[3]=static_cast<unsigned char>(std::lround(255*alpha));
    }
    return hitmarker::Dds(w,h,pixels);
}
inline std::map<std::string,std::string> PresentationFiles(Style style,Settings settings,float scale,
    const std::string& root,const std::string& maskRoot,const std::string& cfg,int viewportWidth,int viewportHeight) {
    if(!std::isfinite(scale)||scale<.5f||scale>8||root.empty()||maskRoot.empty()||cfg.empty()||
       viewportWidth<=0||viewportHeight<=0)return {};
    settings=Clamped(settings);std::map<std::string,std::string> files;
    std::string text="// VRV local incoming-damage masks and indicators.\r\n";
    // Masks first, icons above them. Both layers have their own lifetime.
    for(bool mask:{true,false})for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);const auto window=(mask?maskRoot:root)+EdgeId(edge);
        const auto rect=Placement(settings,edge,mask,scale,0,0,viewportWidth,viewportHeight);
        text+="CreateControl(\""+window+"\", \"STATIC\") { Geometry(\"LEFT\", \"TOP\"); Position(0,0); Size("+
            std::to_string((std::max)(1,static_cast<int>(std::lround(rect.w/scale))))+","+std::to_string((std::max)(1,static_cast<int>(std::lround(rect.h/scale))))+"); Style(\"TRANSPARENT\");\r\n";
        for(int frame=0;frame<FadeLevels;++frame) {
            const auto texture=window+"_"+std::to_string(frame);
            files[texture+".dds"]=mask?MaskTexture(style,settings,edge,frame):Texture(style,edge,frame,scale);
            text+="CreateControl(\"F"+std::to_string(frame)+"\", \"STATIC\") { ColorGroup(\"WHITE\"); Position(0,0); Size("+
                std::to_string((std::max)(1,static_cast<int>(std::lround(rect.w/scale))))+","+std::to_string((std::max)(1,static_cast<int>(std::lround(rect.h/scale))))+"); Image(\""+texture+".tga\"); }\r\n";
        }
        text+="}\r\n";
        for(int frame=0;frame<FadeLevels;++frame) text+="Cmd(\"iface.deactivate |"+window+".F"+std::to_string(frame)+"\");\r\n";
        text+="Cmd(\"iface.deactivate |"+window+"\");\r\n";
    }
    files[cfg]=std::move(text);return files;
}
} }
