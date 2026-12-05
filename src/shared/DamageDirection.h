#pragma once
// Incoming damage is local presentation. No handles, SDK calls or world writes.
#include "Hitmarker.h" // Existing sRGB DDS writer.
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <utility>

namespace vrv { namespace damagedirection {
enum Edge {Top,Right,Bottom,Left,EdgeCount};
// 24 fade levels (~40 steps/sec at default 0.6s duration) for smooth render-FPS
// fade transitions across edge icons, edge fade masks, and reticle aim arrows.
constexpr int FadeLevels=24;
// Sub-tick render clock: interpolates smoothly between discrete simulation
// ticks using monotonic wall time, capped to one tick window so pausing never
// drifts ahead and loading a save resets cleanly.
struct SmoothClock {
    double simAnchor=-1.0;
    double presented=-1.0;
    double wallAnchor=0.0;
    void Reset() {simAnchor=-1.0;presented=-1.0;wallAnchor=0.0;}
    void Anchor(double simNow,double wallNow) {
        if(!std::isfinite(simNow)||simNow<0)return;
        if(!std::isfinite(wallNow))wallNow=wallAnchor;
        if(simAnchor<0||simNow<simAnchor) {
            simAnchor=simNow;presented=simNow;wallAnchor=wallNow;return;
        }
        if(simNow>simAnchor) {
            simAnchor=simNow;wallAnchor=wallNow;
            if(simNow>presented)presented=simNow;
        } else {
            wallAnchor=wallNow;
        }
    }
    double Sample(double simNow,double wallNow,bool paused=false,double maxAhead=0.12) {
        if(!std::isfinite(simNow)||simNow<0)return 0.0;
        if(!std::isfinite(wallNow))wallNow=wallAnchor;
        if(simAnchor<0||simNow<simAnchor) {
            simAnchor=simNow;presented=simNow;wallAnchor=wallNow;return simNow;
        }
        if(simNow>simAnchor) {
            simAnchor=simNow;wallAnchor=wallNow;
        }
        double extra=0.0;
        if(!paused&&wallNow>wallAnchor&&maxAhead>0)extra=(std::min)(wallNow-wallAnchor,maxAhead);
        const double candidate=simAnchor+extra;
        if(candidate>presented)presented=candidate;
        return presented;
    }
};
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
// A hit lights its side by how much it hurts (T-656): a quarter of the craft's hull in
// one hit or more is full strength, and a smaller one is that share of it. Hits from one
// side add up, so the side taking the most fire is the brightest whatever the weapon.
constexpr float FullStrengthShare=.25f;
// The faintest a hit shows: a scratch can still be seen, if you look for it.
constexpr float FaintestHit=.15f;
inline float HitStrength(float amount,float maxHealth) {
    if(!std::isfinite(amount)||amount<=0) return 0;
    if(!std::isfinite(maxHealth)||maxHealth<=0) return 1;
    return (std::min)(1.0f,amount/maxHealth/FullStrengthShare);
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
            peak[i]=(std::min)(1.0f,(std::max)(FaintestHit,Alpha(i,now,duration)+weights[i]));start[i]=now;any=true;
        }
        return any;
    }
    int Frame(int edge,double now,double duration) const {
        const float alpha=Alpha(edge,now,duration);
        return alpha>0?(std::min)(FadeLevels-1,static_cast<int>(std::ceil(alpha*FadeLevels))-1):-1;
    }
    bool AnyActive(double now,double duration) const {
        for(int i=0;i<EdgeCount;++i)if(Alpha(i,now,duration)>0)return true;
        return false;
    }
};
struct Style {int opacity=70,red=255,green=0,blue=0;};
struct Settings {
    int icons=1,size=100,width=100,height=100,gap=8,shiftX=0,shiftY=0;
    int mask=1,maskStrength=30,coverage=25,maskTime=6,softness=100;
    // Third layer: arrows around the real reticle, each at its own bearing.
    int aim=1,aimSize=100,aimLength=100,aimThickness=100,aimRadius=48;
    int aimShiftX=0,aimShiftY=0,aimAlpha=80,aimTime=6;
};
struct Setting {const char* key;int Settings::* member;int low,high,initial;};
inline constexpr Setting Fields[]={
    {"damage.icons",&Settings::icons,0,1,1},{"damage.size",&Settings::size,25,300,100},
    {"damage.width",&Settings::width,25,300,100},{"damage.height",&Settings::height,25,300,100},
    {"damage.gap",&Settings::gap,0,256,8},{"damage.shiftx",&Settings::shiftX,-512,512,0},
    {"damage.shifty",&Settings::shiftY,-512,512,0},{"damage.mask",&Settings::mask,0,1,1},
    {"damage.strength",&Settings::maskStrength,0,100,30},{"damage.coverage",&Settings::coverage,5,80,25},
    {"damage.duration",&Settings::maskTime,1,50,6},{"damage.softness",&Settings::softness,10,400,100},
    {"damage.aim",&Settings::aim,0,1,1},{"damage.aimsize",&Settings::aimSize,25,300,100},
    {"damage.aimlength",&Settings::aimLength,25,300,100},{"damage.aimthick",&Settings::aimThickness,25,300,100},
    {"damage.aimradius",&Settings::aimRadius,8,400,48},{"damage.aimshiftx",&Settings::aimShiftX,-256,256,0},
    {"damage.aimshifty",&Settings::aimShiftY,-256,256,0},{"damage.aimalpha",&Settings::aimAlpha,0,100,80},
    {"damage.aimtime",&Settings::aimTime,1,50,6}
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
        const bool dark=u-side<border*.5f||1-side-u<border*.5f||v<border*.5f||v>.915f;
        const float glow=dark||rim?1.0f:.12f+.65f*v*v;
        auto* pixel=rgba.data()+(static_cast<size_t>(y)*w+x)*4;
        pixel[0]=static_cast<unsigned char>(dark?0:style.red);pixel[1]=static_cast<unsigned char>(dark?0:style.green);
        pixel[2]=static_cast<unsigned char>(dark?0:style.blue);pixel[3]=static_cast<unsigned char>(std::lround(255*opacity*glow));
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
// Around the crosshair: a small arrow on the damaged side, pointing away
// from the reticle towards the source. Its own pixels: the boxes are placed
// at the real reticle each presentation tick. Large arrows use a bounded
// raster stretched within each window; no texture joins another arrow.
inline int AimWidthPx(Edge edge,Settings settings,float scale) {
    if(edge<0||edge>=EdgeCount||!std::isfinite(scale)||scale<.5f||scale>8)return 0;
    settings=Clamped(settings);
    const bool horizontal=edge==Top||edge==Bottom;
    const double size=settings.aimSize*.01*scale;
    const double length=settings.aimLength*.01,thick=settings.aimThickness*.01;
    const double width=(horizontal?34.0:22.0)*size*(horizontal?thick:length);
    return (std::max)(1,static_cast<int>(std::lround(width)));
}
inline int AimHeightPx(Edge edge,Settings settings,float scale) {
    if(edge<0||edge>=EdgeCount||!std::isfinite(scale)||scale<.5f||scale>8)return 0;
    settings=Clamped(settings);
    const bool horizontal=edge==Top||edge==Bottom;
    const double size=settings.aimSize*.01*scale;
    const double length=settings.aimLength*.01,thick=settings.aimThickness*.01;
    const double height=(horizontal?22.0:34.0)*size*(horizontal?length:thick);
    return (std::max)(1,static_cast<int>(std::lround(height)));
}
inline Rect AimFootprint(Settings settings,Edge edge,float scale,int width,int height) {
    const int w=AimWidthPx(edge,settings,scale),h=AimHeightPx(edge,settings,scale);
    if(!w||!h||width<scale||height<scale||width>32768||height>32768)return {};
    // Native CFG sizes are integral HUD units, while positions are physical
    // pixels. Use the same rounded footprint for bounds and generated sizes.
    const auto fit=[scale](int desired,int extent) {
        const int units=std::clamp(static_cast<int>(std::lround(desired/scale)),1,
            static_cast<int>(std::floor(extent/scale)));
        return static_cast<int>(std::lround(units*scale));
    };
    return {0,0,fit(w,width),fit(h,height)};
}
inline Rect AimPlacement(const Settings& raw,Edge edge,float scale,float reticleX,float reticleY,
    int left,int top,int right,int bottom) {
    const Settings settings=Clamped(raw);
    if(edge<0||edge>=EdgeCount||!std::isfinite(scale)||scale<.5f||scale>8||
       !std::isfinite(reticleX)||!std::isfinite(reticleY)||reticleX<left||reticleY<top||
       reticleX>=right||reticleY>=bottom||left<0||top<0||right>32768||bottom>32768||
       right<=left||bottom<=top)return {};
    const auto footprint=AimFootprint(settings,edge,scale,right-left,bottom-top);
    const int w=footprint.w,h=footprint.h;if(!w||!h)return {};
    const float radius=settings.aimRadius*scale;
    const float shiftX=settings.aimShiftX*scale,shiftY=settings.aimShiftY*scale;
    float centerX=reticleX+shiftX,centerY=reticleY+shiftY;
    if(edge==Top)centerY-=radius;else if(edge==Bottom)centerY+=radius;
    else if(edge==Left)centerX-=radius;else centerX+=radius;
    int x=static_cast<int>(std::lround(centerX-w*.5f)),y=static_cast<int>(std::lround(centerY-h*.5f));
    return {std::clamp(x,left,right-w),std::clamp(y,top,bottom-h),w,h};
}
// The arrow's own vector art: a dark rim around the shared colour keeps it
// readable over the fade mask. Production rasters stay within 4..256 pixels.
inline std::string AimTexture(Style style,int alpha,Edge edge,int frame,int w,int h) {
    if(edge<0||edge>=EdgeCount||frame<0||frame>=FadeLevels||w<4||h<4||w>2048||h>2048)return {};
    style=Clamped(style);alpha=std::clamp(alpha,0,100);
    std::vector<unsigned char> rgba(static_cast<size_t>(w)*h*4,0);
    const float opacity=alpha*.01f*(frame+1)/FadeLevels;
    const float border=(std::max)(1.0f,2.0f*w/64.0f);
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
        float u=(x+.5f)/w,v=(y+.5f)/h;
        if(edge==Right) {const float old=u;u=v;v=1-old;}
        else if(edge==Bottom) {u=1-u;v=1-v;}
        else if(edge==Left) {const float old=u;u=1-v;v=old;}
        const float half=.36f*(v-.08f)/.74f;
        if(v<.06f||v>.9f||half<=0) continue;
        const float distance=std::fabs(u-.5f);
        if(distance>half) continue;
        const bool dark=distance>half-border/(std::max)(1,w)||v<.16f||v>.86f;
        auto* pixel=rgba.data()+(static_cast<size_t>(y)*w+x)*4;
        pixel[0]=static_cast<unsigned char>(dark?0:style.red);pixel[1]=static_cast<unsigned char>(dark?0:style.green);
        pixel[2]=static_cast<unsigned char>(dark?0:style.blue);pixel[3]=static_cast<unsigned char>(std::lround(255*opacity));
    }
    return hitmarker::Dds(w,h,rgba);
}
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
    const float softness=settings.softness*.01f;
    const float scaleAlpha=settings.maskStrength*.01f*(frame+1)/FadeLevels;
    const int steps=horizontal?h:w;
    unsigned char lut[64]={};
    for(int s=0;s<steps;++s) {
        float inward=static_cast<float>(s)/(steps-1);
        if(edge==Bottom||edge==Right)inward=1-inward;
        lut[s]=static_cast<unsigned char>(std::lround(255*std::pow(1-inward,softness)*scaleAlpha));
    }
    const unsigned char r=static_cast<unsigned char>(style.red);
    const unsigned char g=static_cast<unsigned char>(style.green);
    const unsigned char b=static_cast<unsigned char>(style.blue);
    for(int y=0;y<h;++y)for(int x=0;x<w;++x) {
        auto* pixel=pixels.data()+(static_cast<size_t>(y)*w+x)*4;
        pixel[0]=r;pixel[1]=g;pixel[2]=b;pixel[3]=lut[horizontal?y:x];
    }
    return hitmarker::Dds(w,h,pixels);
}
// Border texels reproduce the old image's edge sampling within each atlas tile.
constexpr int FadeAtlasColumns(int width,int height) {
    return width>256?3:height>256?8:4;
}
struct FadeTile {
    int x,y,w,h;
    std::string Crop() const {
        return ","+std::to_string(x)+","+std::to_string(y)+","+std::to_string(x+w)+","+std::to_string(y+h);
    }
};
inline FadeTile TileAt(int width,int height,int frame) {
    const int columns=FadeAtlasColumns(width,height);
    return {(frame%columns)*(width+2)+1,(frame/columns)*(height+2)+1,width,height};
}
template<class Frame> std::string FadeAtlas(int width,int height,bool wrap,Frame makeFrame) {
    constexpr size_t ddsHeader=148;
    const int columns=FadeAtlasColumns(width,height);
    const int atlasWidth=columns*(width+2);
    const int atlasHeight=((FadeLevels+columns-1)/columns)*(height+2);
    if(width<=0||height<=0||atlasWidth>2048||atlasHeight>2048) return {};
    const size_t rowBytes=static_cast<size_t>(width)*4;
    std::vector<unsigned char> atlas(static_cast<size_t>(atlasWidth)*atlasHeight*4);
    for(int frame=0;frame<FadeLevels;++frame) {
        const auto tile=TileAt(width,height,frame);
        const auto source=makeFrame(frame);
        if(source.size()!=ddsHeader+rowBytes*height) return {};
        for(int y=-1;y<=height;++y) {
            const int srcY=wrap?(y+height)%height:std::clamp(y,0,height-1);
            const char* row=source.data()+ddsHeader+rowBytes*srcY;
            auto* target=atlas.data()+(static_cast<size_t>(tile.y+y)*atlasWidth+tile.x)*4;
            std::memcpy(target,row,rowBytes);
            std::memcpy(target-4,wrap?row+rowBytes-4:row,4);
            std::memcpy(target+rowBytes,wrap?row:row+rowBytes-4,4);
        }
    }
    return hitmarker::Dds(atlasWidth,atlasHeight,atlas);
}
inline std::map<std::string,std::string> PresentationFiles(Style style,Settings settings,float scale,
    const std::string& root,const std::string& maskRoot,const std::string& aimRoot,const std::string& cfg,
    int viewportWidth,int viewportHeight) {
    if(!std::isfinite(scale)||scale<.5f||scale>8||root.empty()||maskRoot.empty()||aimRoot.empty()||cfg.empty()||
       viewportWidth<=0||viewportHeight<=0)return {};
    settings=Clamped(settings);std::map<std::string,std::string> files;
    std::string text="// VRV local incoming-damage masks and indicators.\r\n";
    // Masks first, icons above them. Both layers have their own lifetime.
    for(bool mask:{true,false})for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);const auto window=(mask?maskRoot:root)+EdgeId(edge);
        const auto rect=Placement(settings,edge,mask,scale,0,0,viewportWidth,viewportHeight);
        const bool horizontal=edge==Top||edge==Bottom;
        const int tw=mask?(horizontal?128:64):static_cast<int>(Width(edge)*scale+.5f);
        const int th=mask?(horizontal?64:128):static_cast<int>(Height(edge)*scale+.5f);
        auto atlas=FadeAtlas(tw,th,!mask,[&](int frame){return mask?MaskTexture(style,settings,edge,frame):Texture(style,edge,frame,scale);});
        if(atlas.empty()) return {};
        files.emplace(window+".dds",std::move(atlas));
        text+="CreateControl(\""+window+"\", \"STATIC\") { Geometry(\"LEFT\", \"TOP\"); Position(0,0); Size("+
            std::to_string((std::max)(1,static_cast<int>(std::lround(rect.w/scale))))+","+std::to_string((std::max)(1,static_cast<int>(std::lround(rect.h/scale))))+"); Style(\"TRANSPARENT\",\"INERT\");\r\n";
        for(int frame=0;frame<FadeLevels;++frame) {
            text+="CreateControl(\"F"+std::to_string(frame)+"\", \"STATIC\") { ColorGroup(\"WHITE\"); Position(0,0); Size("+
                std::to_string((std::max)(1,static_cast<int>(std::lround(rect.w/scale))))+","+std::to_string((std::max)(1,static_cast<int>(std::lround(rect.h/scale))))+"); Style(\"INERT\"); Image(\""+window+".tga\"";
            text+=TileAt(tw,th,frame).Crop()+"); }\r\n";
        }
        text+="}\r\n";
        for(int frame=0;frame<FadeLevels;++frame) text+="Cmd(\"iface.deactivate |"+window+".F"+std::to_string(frame)+"\");\r\n";
        text+="Cmd(\"iface.deactivate |"+window+"\");\r\n";
    }
    // The around-crosshair arrows: four independent windows, one per bearing.
    for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);const std::string window=aimRoot+EdgeId(edge);
        const auto rect=AimFootprint(settings,edge,scale,viewportWidth,viewportHeight);
        if(!rect.w||!rect.h)return {};
        const int w=rect.w,h=rect.h;
        const int tw=std::clamp(w,4,256),th=std::clamp(h,4,256);
        auto atlas=FadeAtlas(tw,th,true,[&](int frame){return AimTexture(style,settings.aimAlpha,edge,frame,tw,th);});
        if(atlas.empty()) return {};
        files.emplace(window+".dds",std::move(atlas));
        text+="CreateControl(\""+window+"\", \"STATIC\") { Geometry(\"LEFT\", \"TOP\"); Position(0,0); Size("+
            std::to_string((std::max)(1,static_cast<int>(std::lround(w/scale))))+","+
            std::to_string((std::max)(1,static_cast<int>(std::lround(h/scale))))+"); Style(\"TRANSPARENT\",\"INERT\");\r\n";
        for(int frame=0;frame<FadeLevels;++frame) {
            text+="CreateControl(\"F"+std::to_string(frame)+"\", \"STATIC\") { ColorGroup(\"WHITE\"); Position(0,0); Size("+
                std::to_string((std::max)(1,static_cast<int>(std::lround(w/scale))))+","+
                std::to_string((std::max)(1,static_cast<int>(std::lround(h/scale))))+"); Style(\"INERT\"); Image(\""+window+".tga\""+TileAt(tw,th,frame).Crop()+"); }\r\n";
        }
        text+="}\r\n";
        for(int frame=0;frame<FadeLevels;++frame) text+="Cmd(\"iface.deactivate |"+window+".F"+std::to_string(frame)+"\");\r\n";
        text+="Cmd(\"iface.deactivate |"+window+"\");\r\n";
    }
    files[cfg]=std::move(text);return files;
}
} }
