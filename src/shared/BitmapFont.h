#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace vrv { namespace bitmapfont {
constexpr size_t MetricsBytes=256+256*256,MaxFontBytes=16*1024*1024;
struct Glyph {
    unsigned char code=0;
    int advance=0,x=0,y=0,w=0,h=0;
    std::vector<unsigned char> pixels;
};
struct Face {
    int height=0,ascent=0,descent=0;
    std::vector<Glyph> glyphs;
    std::array<signed char,256> left={};
    std::array<signed char,256*256> kern={};
    const Glyph* Find(unsigned char code)const {
        for(const auto& glyph:glyphs)if(glyph.code==code)return &glyph;
        return nullptr;
    }
};
inline bool Parse(const std::string& bytes,const std::string& metrics,Face& output) {
    if(bytes.size()<8||bytes.size()>MaxFontBytes||bytes.compare(0,4,"FONT")||metrics.size()!=MetricsBytes)return false;
    const auto* data=reinterpret_cast<const unsigned char*>(bytes.data());
    const unsigned count=data[4];
    if(!count||!data[5]||data[6]>data[5]||data[7]>data[5]||bytes.size()<8+count*6)return false;
    Face next;next.height=data[5];next.ascent=data[6];next.descent=data[7];
    for(size_t i=0;i<256;++i)next.left[i]=static_cast<signed char>(metrics[i]);
    for(size_t i=0;i<next.kern.size();++i)next.kern[i]=static_cast<signed char>(metrics[256+i]);
    std::array<bool,256> seen={};
    size_t at=8+count*6;
    for(unsigned i=0;i<count;++i) {
        const auto* row=data+8+i*6;
        if(seen[row[0]]||row[4]<row[2]||row[5]<row[3]||at+2>bytes.size())return false;
        seen[row[0]]=true;
        Glyph glyph;glyph.code=row[0];glyph.advance=row[1];glyph.x=row[2];glyph.y=row[3];
        glyph.w=data[at++];glyph.h=data[at++];
        const size_t pixels=static_cast<size_t>(glyph.w)*glyph.h;
        if(pixels>bytes.size()-at||glyph.advance+next.left[glyph.code]<0)return false;
        // The table's rectangle and pixel payload describe the same bitmap.
        if(row[4]-row[2]!=glyph.w||row[5]-row[3]!=glyph.h)return false;
        glyph.pixels.assign(data+at,data+at+pixels);at+=pixels;
        next.glyphs.push_back(std::move(glyph));
    }
    if(at!=bytes.size())return false;
    output=std::move(next);return true;
}
inline bool Valid(const Face& face) {
    if(face.height<1||face.height>255||face.ascent<0||face.ascent>face.height||face.descent<0||face.descent>face.height||
       face.glyphs.empty()||face.glyphs.size()>255)return false;
    std::array<bool,256> seen={};
    for(const auto& g:face.glyphs) {
        if(seen[g.code]||g.advance<0||g.advance>255||g.advance+face.left[g.code]<0||g.x<0||g.x>255||g.y<0||g.y>255||g.w<0||g.w>255||g.h<0||g.h>255||
           g.x+g.w>255||g.y+g.h>255||g.pixels.size()!=static_cast<size_t>(g.w)*g.h)return false;
        seen[g.code]=true;
    }
    return true;
}
inline bool Serialize(const Face& face,std::string& bytes,std::string& metrics) {
    if(!Valid(face))return false;
    std::string next="FONT";
    auto put=[&](int value){next.push_back(static_cast<char>(value));};
    put(static_cast<int>(face.glyphs.size()));put(face.height);put(face.ascent);put(face.descent);
    for(const auto& g:face.glyphs){put(g.code);put(g.advance);put(g.x);put(g.y);put(g.x+g.w);put(g.y+g.h);}
    for(const auto& g:face.glyphs){put(g.w);put(g.h);for(auto pixel:g.pixels)put(pixel);}
    std::string nextMetrics;nextMetrics.reserve(MetricsBytes);
    for(auto value:face.left)nextMetrics.push_back(static_cast<char>(value));
    for(auto value:face.kern)nextMetrics.push_back(static_cast<char>(value));
    bytes=std::move(next);metrics=std::move(nextMetrics);return true;
}
struct Edit {
    // Pixel units at the selected native scale; the host converts saved HUD units.
    int height=0,spacing=0,shiftX=0,shiftY=0,stroke=0,brightness=100,contrast=100;
    bool mono=true,shadow=false;
    int shadowX=2,shadowY=2,shadowLevel=40,outlineLevel=100;
};
inline int Round(double value){return static_cast<int>(std::lround(value));}
inline unsigned char Shade(int value){return static_cast<unsigned char>(std::clamp(value,0,255));}
inline bool Transform(const Face& source,const Edit& edit,Face& output) {
    if(!Valid(source)||edit.height<1||edit.height>192||edit.spacing<-32||edit.spacing>64||
       edit.shiftX<-32||edit.shiftX>32||edit.shiftY<-32||edit.shiftY>32||edit.stroke<0||edit.stroke>8||
       edit.brightness<0||edit.brightness>300||edit.contrast<0||edit.contrast>300||
       edit.shadowX<-16||edit.shadowX>16||edit.shadowY<-16||edit.shadowY>16||edit.shadowLevel<0||edit.shadowLevel>100||
       edit.outlineLevel<0||edit.outlineLevel>100)return false;
    const double scale=static_cast<double>(edit.height)/source.height;
    const int sx=edit.shadow?edit.shadowX:0,sy=edit.shadow?edit.shadowY:0;
    const int topPad=edit.stroke+(std::max)(0,-sy)+(std::max)(0,-edit.shiftY);
    Face next=source;next.glyphs.clear();
    next.height=edit.height+2*edit.stroke+std::abs(sy)+std::abs(edit.shiftY);
    next.ascent=Round(source.ascent*scale)+topPad;
    next.descent=Round(source.descent*scale)+edit.stroke+(std::max)(0,sy)+(std::max)(0,edit.shiftY);
    const int bearingAdjust=edit.shiftX-edit.stroke-(std::max)(0,-sx);
    for(size_t i=0;i<next.left.size();++i) {
        const int value=Round(source.left[i]*scale)+(std::min)(0,bearingAdjust);
        if(value<-128||value>127)return false;
        next.left[i]=static_cast<signed char>(value);
    }
    for(size_t i=0;i<next.kern.size();++i) {
        const int value=Round(source.kern[i]*scale);
        if(value<-128||value>127)return false;
        next.kern[i]=static_cast<signed char>(value);
    }
    for(const auto& original:source.glyphs) {
        Glyph glyph;glyph.code=original.code;
        glyph.advance=Round(original.advance*scale)+edit.spacing+2*edit.stroke+std::abs(sx)-(std::min)(0,bearingAdjust);
        glyph.x=Round(original.x*scale)+(std::max)(0,bearingAdjust);
        glyph.y=Round(original.y*scale)+topPad-edit.stroke-(std::max)(0,-sy)+edit.shiftY;
        const int w=original.w?(std::max)(1,Round(original.w*scale)):0;
        const int h=original.h?(std::max)(1,Round(original.h*scale)):0;
        glyph.w=w? w+2*edit.stroke+std::abs(sx):0;
        glyph.h=h? h+2*edit.stroke+std::abs(sy):0;
        if(glyph.advance<0||glyph.advance>255||glyph.x<0||glyph.y<0||glyph.x+glyph.w>255||glyph.y+glyph.h>255)return false;
        glyph.pixels.assign(static_cast<size_t>(glyph.w)*glyph.h,0);
        const int originX=edit.stroke+(std::max)(0,-sx),originY=edit.stroke+(std::max)(0,-sy);
        auto blend=[&](int x,int y,int value) {
            if(x<0||y<0||x>=glyph.w||y>=glyph.h)return;
            auto& pixel=glyph.pixels[static_cast<size_t>(y)*glyph.w+x];pixel=(std::max)(pixel,Shade(value));
        };
        for(int y=0;y<h;++y)for(int x=0;x<w;++x) {
            const int oldX=(std::min)(original.w-1,static_cast<int>((static_cast<long long>(x)*original.w)/w));
            const int oldY=(std::min)(original.h-1,static_cast<int>((static_cast<long long>(y)*original.h)/h));
            int value=original.pixels[static_cast<size_t>(oldY)*original.w+oldX];
            if(!value)continue; // transparent glyph padding never becomes a rectangle
            value=std::clamp(Round(value*(edit.brightness/100.0)),0,255);
            value=std::clamp(Round((value-128)*(edit.contrast/100.0)+128),0,255);
            if(edit.mono)value=value>=128?255:0;
            if(!value)continue;
            const int shadow=value*edit.shadowLevel/100,outline=value*edit.outlineLevel/100;
            if(edit.shadow)blend(x+originX+sx,y+originY+sy,edit.mono?(shadow>=128?255:0):shadow);
            for(int dy=-edit.stroke;dy<=edit.stroke;++dy)for(int dx=-edit.stroke;dx<=edit.stroke;++dx)
                blend(x+originX+dx,y+originY+dy,edit.mono?(outline>=128?255:0):outline);
            blend(x+originX,y+originY,value);
        }
        next.glyphs.push_back(std::move(glyph));
    }
    if(!Valid(next))return false;
    output=std::move(next);return true;
}
inline const Glyph* Resolve(const Face& face,unsigned char code){const auto* glyph=face.Find(code);return glyph?glyph:face.Find('?');}
inline int Width(const Face& face,const std::string& text) {
    long long width=0;
    for(size_t i=0;i<text.size();++i) {
        const auto* g=Resolve(face,static_cast<unsigned char>(text[i]));if(!g)continue;
        width+=g->advance+face.left[g->code];
        if(i+1<text.size()){const auto* next=Resolve(face,static_cast<unsigned char>(text[i+1]));if(next)width+=face.kern[g->code*256+next->code];}
    }
    return static_cast<int>(std::clamp(width,0LL,static_cast<long long>((std::numeric_limits<int>::max)())));
}
struct Mask {int w=0,h=0;std::vector<unsigned char> pixels;};
inline bool Raster(const Face& face,const std::string& text,int width,int height,Mask& output) {
    if(!Valid(face)||width<1||width>4096||height<1||height>1024||text.size()>4096)return false;
    Mask mask;mask.w=width;mask.h=height;mask.pixels.assign(static_cast<size_t>(width)*height,0);
    int pen=0;
    for(size_t i=0;i<text.size();++i) {
        const auto* g=Resolve(face,static_cast<unsigned char>(text[i]));if(!g)continue;
        for(int y=0;y<g->h;++y)for(int x=0;x<g->w;++x) {
            const int px=pen+g->x+face.left[g->code]+x,py=g->y+y;
            if(px>=0&&px<width&&py>=0&&py<height) {
                auto& to=mask.pixels[static_cast<size_t>(py)*width+px];to=(std::max)(to,g->pixels[static_cast<size_t>(y)*g->w+x]);
            }
        }
        pen+=g->advance+face.left[g->code];
        if(i+1<text.size()){const auto* next=Resolve(face,static_cast<unsigned char>(text[i+1]));if(next)pen+=face.kern[g->code*256+next->code];}
    }
    output=std::move(mask);return true;
}
} }
