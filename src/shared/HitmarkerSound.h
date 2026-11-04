#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace vrv { namespace hitmarker { namespace sound {
struct Variation {
    bool pitch=false,stretch=false,cutoff=false;
    int pitchMin=90,pitchMax=110,stretchMin=90,stretchMax=110,cutoffMin=40,cutoffMax=120;
};
struct Settings {Variation voice[3];};
struct Field {const char*key,*label;int low,high,step;};
inline constexpr Field Fields[]={
    {"pitch","Random pitch",0,1,1},{"pitch.min","Pitch minimum %",50,200,5},{"pitch.max","Pitch maximum %",50,200,5},
    {"stretch","Random full length",0,1,1},{"stretch.min","Full length minimum %",50,200,5},{"stretch.max","Full length maximum %",50,200,5},
    {"cutoff","Random cutoff",0,1,1},{"cutoff.min","Cutoff minimum ms",5,2000,5},{"cutoff.max","Cutoff maximum ms",5,2000,5}
};
inline int Value(const Variation&s,const std::string&key) {
    if(key=="pitch")return s.pitch;if(key=="pitch.min")return s.pitchMin;if(key=="pitch.max")return s.pitchMax;
    if(key=="stretch")return s.stretch;if(key=="stretch.min")return s.stretchMin;if(key=="stretch.max")return s.stretchMax;
    if(key=="cutoff")return s.cutoff;if(key=="cutoff.min")return s.cutoffMin;if(key=="cutoff.max")return s.cutoffMax;
    return 0;
}
inline void Set(Variation&s,const std::string&key,int v) {
    if(key=="pitch")s.pitch=v!=0;else if(key=="pitch.min")s.pitchMin=v;else if(key=="pitch.max")s.pitchMax=v;
    else if(key=="stretch")s.stretch=v!=0;else if(key=="stretch.min")s.stretchMin=v;else if(key=="stretch.max")s.stretchMax=v;
    else if(key=="cutoff")s.cutoff=v!=0;else if(key=="cutoff.min")s.cutoffMin=v;else if(key=="cutoff.max")s.cutoffMax=v;
    s.pitchMin=std::clamp(s.pitchMin,50,200);s.pitchMax=std::clamp(s.pitchMax,50,200);
    s.stretchMin=std::clamp(s.stretchMin,50,200);s.stretchMax=std::clamp(s.stretchMax,50,200);
    s.cutoffMin=std::clamp(s.cutoffMin,5,2000);s.cutoffMax=std::clamp(s.cutoffMax,5,2000);
    // The edited endpoint wins, so either endpoint remains directly editable.
    if(s.pitchMin>s.pitchMax){if(key=="pitch.max")s.pitchMin=s.pitchMax;else s.pitchMax=s.pitchMin;}
    if(s.stretchMin>s.stretchMax){if(key=="stretch.max")s.stretchMin=s.stretchMax;else s.stretchMax=s.stretchMin;}
    if(s.cutoffMin>s.cutoffMax){if(key=="cutoff.max")s.cutoffMin=s.cutoffMax;else s.cutoffMax=s.cutoffMin;}
}
inline Settings Clamped(Settings s){for(auto&v:s.voice)for(const auto&f:Fields)Set(v,f.key,Value(v,f.key));return s;}
inline std::string Save(const Settings&settings) {
    const auto s=Clamped(settings);std::ostringstream out;out<<"VRV-HITMARK-SOUNDS 1\n";
    const char*names[]={"normal","heavy","kill"};
    for(int k=0;k<3;++k)for(const auto&f:Fields)out<<names[k]<<'.'<<f.key<<'='<<Value(s.voice[k],f.key)<<'\n';
    return out.str();
}
inline bool Same(const Settings&a,const Settings&b){return Save(a)==Save(b);}
inline bool Load(const std::string&text,Settings&out) {
    std::istringstream in(text);std::string line;Settings next;
    if(!std::getline(in,line))return false;if(!line.empty()&&line.back()=='\r')line.pop_back();if(line!="VRV-HITMARK-SOUNDS 1")return false;
    const char*names[]={"normal.","heavy.","kill."};
    while(std::getline(in,line)) {
        if(!line.empty()&&line.back()=='\r')line.pop_back();if(line.empty()||line[0]=='#')continue;
        const auto eq=line.find('=');if(eq==std::string::npos)return false;
        const auto key=line.substr(0,eq);int value=0;std::istringstream n(line.substr(eq+1));if(!(n>>value))return false;n>>std::ws;if(!n.eof())return false;
        bool found=false;for(int k=0;k<3;++k)for(const auto&f:Fields)if(key==std::string(names[k])+f.key){
            if(value<f.low||value>f.high)return false;Set(next.voice[k],f.key,value);found=true;
        }
        if(!found)return false;
    }
    out=next;return true;
}
struct Pick {int pitch=100,stretch=100,cutoff=0;};
inline Pick Choose(const Variation&s,std::mt19937&random) {
    Pick p;if(s.pitch)p.pitch=std::uniform_int_distribution<int>(s.pitchMin,s.pitchMax)(random);
    if(s.stretch)p.stretch=std::uniform_int_distribution<int>(s.stretchMin,s.stretchMax)(random);
    if(s.cutoff)p.cutoff=std::uniform_int_distribution<int>(s.cutoffMin,s.cutoffMax)(random);
    return p;
}
inline bool Active(const Variation&s){return s.pitch||s.stretch||s.cutoff;}
struct Pcm {int rate=0;std::vector<int16_t> samples;};
inline bool Decode(const std::string&bytes,Pcm&out) {
    if(bytes.size()<44||bytes.size()>32*1024*1024||bytes.compare(0,4,"RIFF")||bytes.compare(8,4,"WAVE"))return false;
    const auto u16=[&](size_t p){uint16_t v=0;memcpy(&v,bytes.data()+p,2);return v;};
    const auto u32=[&](size_t p){uint32_t v=0;memcpy(&v,bytes.data()+p,4);return v;};
    Pcm next;size_t data=0,length=0;
    for(size_t at=12;at+8<=bytes.size();) {
        const size_t count=u32(at+4),start=at+8;if(count>bytes.size()-start)return false;
        if(!bytes.compare(at,4,"fmt ")) {
            if(count<16||u16(start)!=1||u16(start+2)!=1||u16(start+12)!=2||u16(start+14)!=16)return false;
            const auto rate=u32(start+4);if(rate<8000||rate>192000||u32(start+8)!=rate*2)return false;next.rate=static_cast<int>(rate);
        }else if(!bytes.compare(at,4,"data")){if(data||!count||count%2)return false;data=start;length=count;}
        at=start+count+(count&1);
    }
    if(!next.rate||!data||length/2>static_cast<size_t>(next.rate)*8)return false;
    next.samples.resize(length/2);memcpy(next.samples.data(),bytes.data()+data,length);out=std::move(next);return true;
}
inline std::string Encode(const Pcm&pcm) {
    if(pcm.rate<8000||pcm.rate>192000||pcm.samples.empty()||pcm.samples.size()>8*192000*4)return {};
    std::string out(44+pcm.samples.size()*2,'\0');memcpy(&out[0],"RIFF",4);memcpy(&out[8],"WAVEfmt ",8);memcpy(&out[36],"data",4);
    const auto put32=[&](size_t at,uint32_t v){memcpy(&out[at],&v,4);};const auto put16=[&](size_t at,uint16_t v){memcpy(&out[at],&v,2);};
    put32(4,static_cast<uint32_t>(out.size()-8));put32(16,16);put16(20,1);put16(22,1);put32(24,pcm.rate);put32(28,pcm.rate*2);put16(32,2);put16(34,16);put32(40,static_cast<uint32_t>(pcm.samples.size()*2));
    memcpy(&out[44],pcm.samples.data(),pcm.samples.size()*2);return out;
}
// Waveform-similarity overlap-add. Align overlapping windows rather than
// resampling the waveform: duration changes while its periods retain pitch.
inline std::vector<int16_t> Stretch(const std::vector<int16_t>&in,int rate,double factor) {
    if(in.empty()||rate<8000||rate>192000||!std::isfinite(factor)||factor<0.25||factor>4||in.size()>static_cast<size_t>(rate)*8)return {};
    if(std::abs(factor-1)<0.00001)return in;
    const size_t count=static_cast<size_t>(std::llround(in.size()*factor));if(!count)return {};
    const int window=(std::min)(rate/50,static_cast<int>(in.size()));const int hop=(std::max)(1,window/2);
    const int seek=rate/200,step=(std::max)(1,rate/22050),stride=(std::max)(1,rate/11025);
    std::vector<int16_t> out(count);std::copy_n(in.begin(),(std::min)(count,static_cast<size_t>(window)),out.begin());
    for(size_t at=hop;at<count;at+=hop) {
        const int expected=std::clamp(static_cast<int>(std::llround(at/factor)),0,static_cast<int>(in.size())-window);
        int best=expected;double bestScore=-2;
        const int overlap=(std::min)(hop,static_cast<int>(count-at));
        const auto score=[&](int pos){double cross=0,a=1,b=1;for(int i=0;i<overlap;i+=stride){const double x=out[at+i],y=in[pos+i];cross+=x*y;a+=x*x;b+=y*y;}return cross/std::sqrt(a*b);};
        bestScore=score(best);
        const int low=(std::max)(0,expected-seek),high=(std::min)(static_cast<int>(in.size())-window,expected+seek);
        for(int pos=low;pos<=high;pos+=step){const double s=score(pos);if(s>bestScore+0.000001){bestScore=s;best=pos;}}
        const int n=(std::min)(window,static_cast<int>(count-at));
        for(int i=0;i<n;++i){const double mix=i<hop?i/static_cast<double>(hop):1;out[at+i]=static_cast<int16_t>(std::lround(out[at+i]*(1-mix)+in[best+i]*mix));}
    }
    return out;
}
inline bool Render(const Pcm&source,const Pick&p,Pcm&out,float&playRate) {
    if(p.pitch<50||p.pitch>200||p.stretch<50||p.stretch>200||p.cutoff<0||p.cutoff>2000)return false;
    Pcm result;result.rate=source.rate;
    // Native rate changes pitch AND speed. Compensate its speed in the
    // waveform, leaving full-clip duration controlled only by stretch.
    result.samples=Stretch(source.samples,source.rate,p.pitch*p.stretch/10000.0);
    if(result.samples.empty())return false;playRate=source.rate*p.pitch/100.f;
    if(p.cutoff) {
        const auto limit=static_cast<size_t>(std::llround(playRate*p.cutoff/1000.0));
        if(limit<result.samples.size()) {
            result.samples.resize(limit);const size_t fade=(std::min)(limit,static_cast<size_t>(playRate*0.002f));
            for(size_t i=0;i<fade;++i)result.samples[limit-fade+i]=static_cast<int16_t>(result.samples[limit-fade+i]*(fade-1-i)/static_cast<double>((std::max)(size_t(1),fade)));
        }
    }
    if(result.samples.empty())return false;out=std::move(result);return true;
}
} } }
