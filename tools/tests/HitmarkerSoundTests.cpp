#include "HitmarkerSound.h"
#include <cstdio>
#include <cstdlib>
#include <set>
using namespace vrv::hitmarker::sound;
static int checks=0;
static void Check(bool ok,const char*why){++checks;if(!ok){fprintf(stderr,"FAIL sound: %s\n",why);exit(1);}}
static double Frequency(const Pcm&p,float playback) {
    int crossings=0;const size_t first=p.samples.size()/5,last=p.samples.size()*4/5;
    for(size_t i=first+1;i<last;++i)if(p.samples[i-1]<=0&&p.samples[i]>0)++crossings;
    return crossings*playback/(last-first);
}
int main(){
    Settings cfg;for(const auto&v:cfg.voice)Check(!Active(v),"old profiles default to all variations off");
    cfg.voice[0].pitch=true;cfg.voice[0].pitchMin=75;cfg.voice[0].pitchMax=125;
    cfg.voice[1].stretch=true;cfg.voice[1].stretchMin=150;cfg.voice[1].stretchMax=180;
    cfg.voice[2].cutoff=true;cfg.voice[2].cutoffMin=25;cfg.voice[2].cutoffMax=60;
    Settings loaded;Check(Load(Save(cfg),loaded)&&Same(cfg,loaded),"all three sounds and independent effects round-trip");
    const auto old=Save(loaded);Check(!Load("VRV-HITMARK-SOUNDS 9\n",loaded)&&Save(loaded)==old,"invalid version preserves caller settings");
    Check(!Load("VRV-HITMARK-SOUNDS 1\nkill.pitch=2\n",loaded),"invalid switch is rejected");
    Check(!Load("VRV-HITMARK-SOUNDS 1\nkill.cutoff.min=NaN\n",loaded),"non-numeric settings are rejected");
    std::mt19937 rng(123);std::set<int> pitches,lengths,cuts;
    Variation all;all.pitch=all.stretch=all.cutoff=true;
    for(int i=0;i<1000;++i){const auto p=Choose(all,rng);Check(p.pitch>=90&&p.pitch<=110&&p.stretch>=90&&p.stretch<=110&&p.cutoff>=40&&p.cutoff<=120,"every independent random draw stays within its configured range");pitches.insert(p.pitch);lengths.insert(p.stretch);cuts.insert(p.cutoff);}
    Check(pitches.size()>10&&lengths.size()>10&&cuts.size()>40,"each control varies across repeated plays");
    for(int mask=0;mask<8;++mask){Variation v;v.pitch=(mask&1)!=0;v.stretch=(mask&2)!=0;v.cutoff=(mask&4)!=0;const auto p=Choose(v,rng);Check((v.pitch||p.pitch==100)&&(v.stretch||p.stretch==100)&&(v.cutoff||p.cutoff==0),"each disabled effect stays neutral when the other effects vary");}
    Pcm sine;sine.rate=11025;sine.samples.resize(11025);
    for(size_t i=0;i<sine.samples.size();++i)sine.samples[i]=static_cast<int16_t>(std::lround(12000*std::sin(2*3.141592653589793*440*i/sine.rate)));
    Pcm decoded;Check(Decode(Encode(sine),decoded)&&decoded.samples==sine.samples&&decoded.rate==sine.rate,"PCM16 RIFF preserves samples and native sample rate");
    Check(!Decode("RIFF",decoded),"truncated input is rejected");
    auto corrupt=Encode(sine);corrupt[22]=2;Check(!Decode(corrupt,decoded),"unsupported stereo is rejected instead of silently changed");
    for(int pitch:{50,75,100,125,200})for(int length:{50,75,100,150,200}){
        Pcm rendered;float rate=0;Check(Render(sine,{pitch,length,0},rendered,rate),"all legal independent pitch and stretch combinations render");
        Check(std::abs(rendered.samples.size()/rate-length/100.0)<0.001,"full duration follows stretch independently of pitch");
        const double expected=440*pitch/100.0;Check(std::abs(Frequency(rendered,rate)-expected)<expected*0.04+4,"waveform retains requested pitch while full duration changes");
        Pcm cut;float cutRate=0;Check(Render(sine,{pitch,length,100},cut,cutRate)&&std::abs(cut.samples.size()/cutRate-0.1)<0.001,"independent cutoff caps every pitch/stretch combination at its requested time");
        Check(cut.samples.back()==0,"cutoff ends with a short fade to zero");
    }
    Pcm identity;float rate=0;Check(Render(sine,{},identity,rate)&&identity.samples==sine.samples&&rate==sine.rate,"neutral effects preserve the exact source waveform");
    Check(!Render(sine,{0,100,0},identity,rate)&&!Render(sine,{100,100,-1},identity,rate),"invalid effect requests cannot reach audio playback");
    Check(Stretch({},11025,1).empty()&&Stretch(sine.samples,11025,5).empty(),"empty and oversized transformations are bounded");
    printf("PASS: %d independent Hitmarker audio waveform/settings checks.\n",checks);
}
