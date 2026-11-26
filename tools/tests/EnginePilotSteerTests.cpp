#include "EnginePilotSteer.h"
#include "PilotInput185.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <vector>
using namespace vrv::pilotsteer;
static int checks=0;
static void Check(bool ok,const char* text) {++checks;if(!ok){printf("FAIL: %s\n",text);exit(1);}}
static int __cdecl Absolute(int value) {return value<0?-value:value;}

// Execute the real native optional smoothing + signed-16-bit clamp body.
__declspec(naked) static int Input(void*,int,void*,void*) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov ebx,[esp+20]
        mov edi,[esp+24]
        mov ebp,[esp+28]
        mov esi,-32767
        call dword ptr [esp+32]
        mov eax,edi
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
// Native airborne yaw lane; Run/Crawl use the same two omega fields and
// saved steer. This calls the actual production bridge before that lane.
__declspec(naked) static unsigned Yaw(void*,void*,float,float,void*,void*) {
    __asm {
        push ebx
        push esi
        push edi
        sub esp,0x40
        mov edi,[esp+0x50]
        mov esi,[esp+0x54]
        mov eax,[esp+0x58]
        mov [esp+0x2c],eax
        movss xmm7,[esp+0x5c]
        call dword ptr [esp+0x60]
        call dword ptr [esp+0x64]
        mov eax,[edi+0x330]
        add esp,0x40
        pop edi
        pop esi
        pop ebx
        ret
    }
}
static float Float(unsigned value) {float out;memcpy(&out,&value,4);return out;}
__declspec(naked) static int PitchValue(int,void*) {
    __asm {
        mov eax,[esp+4]
        call dword ptr [esp+8]
        ret
    }
}
__declspec(naked) static void* InvokePreservingEbx(void*) {
    __asm {
        push ebx
        call dword ptr [esp+8]
        mov eax,ebx
        pop ebx
        ret
    }
}
__declspec(naked) static unsigned InvokeByteRead(void*) {
    __asm {
        xor eax,eax
        call dword ptr [esp+4]
        and eax,0xff
        ret
    }
}

int main(int argc,char** argv) {
    const bool red=argc>2 && !strcmp(argv[2],"red");
    const bool redScale=argc>2 && !strcmp(argv[2],"red-scale");
    if(argc>1 && strcmp(argv[1],"embedded")) {
        std::ifstream file(argv[1],std::ios::binary);
        std::vector<char> bytes((std::istreambuf_iterator<char>(file)),{});
        Check(bytes.size()>4096,"live public185 image readable");
        const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes.data());
        const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
        Check(dos->e_magic==IMAGE_DOS_SIGNATURE && nt->FileHeader.TimeDateStamp==vrv::messages::EngineTimestamp &&
            nt->OptionalHeader.SizeOfImage==vrv::messages::EngineImageSize,"exact supported image identity");
        const auto* sections=IMAGE_FIRST_SECTION(nt);
        const auto matches=[&](DWORD rva,const void* expected,size_t size) {
            for(int i=0;i<nt->FileHeader.NumberOfSections;++i) {
                const auto& s=sections[i];
                if(rva>=s.VirtualAddress && rva-s.VirtualAddress+size<=s.SizeOfRawData) {
                    const size_t at=s.PointerToRawData+rva-s.VirtualAddress;
                    return at+size<=bytes.size() && !memcmp(bytes.data()+at,expected,size);
                }
            }
            return false;
        };
        Check(matches(BeforeRva,PilotInput185,sizeof(PilotInput185)),"embedded input oracle equals supplied live capture");
        Check(matches(SimRva,SimBytes,sizeof(SimBytes)),"simulation boundary equals supplied live capture");
        unsigned char liveEnter[5]={0xbb};
        const DWORD liveTable=0xde0000+AxisTableRva;memcpy(liveEnter+1,&liveTable,4);
        unsigned char liveExit[5]={0xa0};
        const DWORD liveExitByte=0xde0000+ScaleExitByteRva;memcpy(liveExit+1,&liveExitByte,4);
        Check(matches(ScaleEnterRva,liveEnter,sizeof(liveEnter)),"analog loop entry equals supplied live capture");
        Check(matches(ScaleExitRva,liveExit,sizeof(liveExit)),"analog loop exit equals supplied live capture");
    }
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    Check(image!=nullptr,"relocated native fixture allocated");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    memcpy(image+BeforeRva,PilotInput185,sizeof(PilotInput185));
    const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image)-0xde0000);
    for(auto offset:PilotInputRelocs185)*reinterpret_cast<DWORD*>(image+BeforeRva+offset)+=delta;
    memcpy(image+SimRva,SimBytes,sizeof(SimBytes));
    const unsigned char pitch[]={0xf3,0x0f,0x10,0x05};memcpy(image+PitchRva,pitch,4);
    *reinterpret_cast<unsigned char**>(image+PitchRva+4)=image+0x41d27c;image[PitchRva+8]=0xc3;
    image[ScaleEnterRva]=0xbb;*reinterpret_cast<unsigned char**>(image+ScaleEnterRva+1)=image+AxisTableRva;image[ScaleEnterRva+5]=0xc3;
    image[ScaleExitRva]=0xa0;*reinterpret_cast<unsigned char**>(image+ScaleExitRva+1)=image+ScaleExitByteRva;image[ScaleExitRva+5]=0xc3;
    image[ScaleExitByteRva]=0x5a;
    const unsigned char store[]={0xf3,0x0f,0x11,0x44,0x24,0x30};memcpy(image+SimRva-6,store,6);
    *reinterpret_cast<float*>(image+0x41d520)=5.f;*reinterpret_cast<float*>(image+0x41d27c)=1.f;
    *reinterpret_cast<double*>(image+0x466530)=0.4999999997671658;
    *reinterpret_cast<double*>(image+0x466538)=6755399441055744.;
    // Capture's runtime data contains heap pointers; supply fixture ownership.
    unsigned char person[0x8a0]={},other[0x8a0]={},options[0x100]={};
    *reinterpret_cast<unsigned char**>(person)=image+0x3c260c;person[0x2e8]=0x40;
    *reinterpret_cast<unsigned char**>(image+PlayerRva)=person;
    *reinterpret_cast<unsigned char**>(image+0x4c2ec0)=options;
    *reinterpret_cast<unsigned char**>(image+AxisRva)=image+SteerRva;
    *reinterpret_cast<unsigned char**>(image+PitchAxisRva)=image+PitchOutRva;
    auto* steerScale=reinterpret_cast<int*>(image+AxisRva+4);
    auto* pitchScale=reinterpret_cast<int*>(image+PitchAxisRva+4);
    *steerScale=40;*pitchScale=70;
    *reinterpret_cast<int*>(image+AxisRva+0x2c)=2;
    *reinterpret_cast<void**>(image+0x3539c0)=reinterpret_cast<void*>(&Absolute);
    auto* output=reinterpret_cast<int*>(image+SteerRva);*output=0;
    int frame[16]={};auto* ebp=frame+8;
    *reinterpret_cast<void**>(ebp-1)=image+AxisRva+0x3c;
    *reinterpret_cast<void**>(image+AxisRva+0x34)=image+0x100;
    const float dt=0.02f;memcpy(ebp-2,&dt,4);
    // End the native snippets exactly at the reviewed boundaries.
    image[0x19588c]=0xc3;
    image[SimRva+sizeof(SimBytes)]=0xc3;
    const unsigned char yaw[]={0xf3,0x0f,0x10,0x46,0x1c,0xf3,0x0f,0x5c,0x46,0x18,
        0xf3,0x0f,0x59,0xc7,0xf3,0x0f,0x58,0x46,0x18,0xf3,0x0f,0x59,0x44,0x24,0x30,
        0xf3,0x0f,0x11,0x87,0x30,0x03,0,0};
    auto* yawCode=static_cast<unsigned char*>(VirtualAlloc(nullptr,64,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    Check(yawCode!=nullptr,"native yaw lane allocated");memcpy(yawCode,yaw,sizeof(yaw));yawCode[sizeof(yaw)]=0xc3;
    auto module=reinterpret_cast<HMODULE>(image);
    const bool measure=!red && !redScale && argc>2 && !strcmp(argv[2],"measure");
    constexpr double kPi=3.14159265358979323846;
    if(redScale) {
        *steerScale=40;*pitchScale=70;
        Check(InvokePreservingEbx(image+ScaleEnterRva)==image+AxisTableRva,"native loop entry loads axis table");
        Check(*steerScale==40 && *pitchScale==40,"pilot uniform FPS look sensitivity equalizes 40/70 to 40/40");
        return 0;
    }
    if(!red) {
        image[SimRva]^=1;Check(!adapter.Install(module),"mismatched simulation half refuses paired install");image[SimRva]^=1;
        image[ScaleExitRva]^=1;Check(!adapter.Install(module),"mismatched scale-exit half refuses paired install");image[ScaleExitRva]^=1;
        Check(image[BeforeRva]==0xa1 && image[ScaleEnterRva]==0xbb,"failed validation leaves input original");
        Check(adapter.Install(module),"install all production bridges against relocated capture");
        Check(adapter.Install(module),"repeated installation is idempotent");
    }
    float parameters[11]={};parameters[6]=3;parameters[7]=2;
    const auto step=[&](int raw,float throttle,unsigned char* object) {
        const int encoded=Input(image+AxisRva,raw,ebp,image+BeforeRva);
        // Execute the native signed-16-bit wire representation, then normalize
        // as a receiver. Every world uses the same Person::Sim observer.
        const short wire=static_cast<short>(encoded);
        const float steer=static_cast<float>(wire)/32767.f;
        return Float(Yaw(object,parameters,steer,throttle,image+SimRva,yawCode));
    };
    for(float omega:{0.5f,2.f,3.f}) {
        parameters[6]=parameters[7]=omega;
        Check(std::fabs(step(32767*8,0,person)-omega*8)<omega*.003f,"fast flick passes original turn cap at unchanged gain");
        for(int sign:{-1,1}) {
            double sum=0;
            for(int i=0;i<128;++i)sum+=step(sign*129,0,person);
            const double expected=128.*sign*129./32767.*omega;
            Check(std::fabs(sum-expected)<omega*.003,"micro movement carries fractional input without accumulated gain error");
        }
        Check(std::fabs(step(0,0,person))<=omega*Range/32767.f,"zero input adds at most one quantization unit");
    }
    parameters[6]=3;parameters[7]=2;
    Check(std::fabs(step(-32767*8,1,person)+16)<.01f,"forward-turn omega and inversion preserved");
    Check(std::fabs(step(32767*128,0,person)-3*Range)<.001f,"extended transport still clamps at its declared range");
    Check(std::fabs(step(-32767*128,0,person)+3*Range)<.001f,"negative extended transport remains symmetric");
    // AI/other objects have their own uncompressed input; expansion is human only.
    *reinterpret_cast<unsigned char**>(other)=image+0x3c260c;
    Check(std::fabs(Float(Yaw(other,parameters,.25f,0,image+SimRva,yawCode))-.75f)<.00001f,"AI steering stays native");
    *reinterpret_cast<unsigned char**>(image+PlayerRva)=other;
    *output=123;
    Check(Input(image+AxisRva,1234,ebp,image+BeforeRva)==1234,"AI/empty craft input bypasses compression");
    Check(*output==123*Range,"leaving pilot restores previous input units for native craft smoothing");
    *reinterpret_cast<unsigned char**>(other)=image+0x3c260c+4;other[0x2e8]=0x40;
    Check(Input(image+AxisRva,1234,ebp,image+BeforeRva)==1234,"human craft input bypasses compression");
    *reinterpret_cast<unsigned char**>(image+PlayerRva)=person;
    options[0xe8]=1;*output=6400;
    // Native smoothing: dt .02 * 5 = .1. Previous uncompressed = 6400,
    // raw 12800 -> 7040, compressed 110. Check both the native calculation
    // and restoration of its previous output before the normal cache update.
    Check(Input(image+AxisRva,12800,ebp,image+BeforeRva)==110,"native smoothing retains original units and coefficient");
    Check(*output==100,"temporary smoothing units are restored");
    options[0xe8]=0;
    Check(Input(image+AxisRva+0x54,1234,ebp,image+BeforeRva)==1234,"other analog axes retain native input");
    Check(PitchValue(123,image+PitchRva)==123*Range,"relative pitch receives yaw in native units");
    Check(PitchValue(32767,image+PitchRva)==32767,"relative pitch attenuation retains its native limit");
    // T-1001: Pilot uniform FPS look sensitivity uses min(Steer, Pitch) equally
    // for both yaw and pitch during the analog pass, then restores the player's
    // Input -> Movement slider values immediately at loop exit.
    const auto analogScaled=[&](int raw,const int* scalePtr){return (raw*(*scalePtr))/10;};
    *reinterpret_cast<unsigned char**>(image+PlayerRva)=person;
    *steerScale=40;*pitchScale=70;
    Check(InvokePreservingEbx(image+ScaleEnterRva)==image+AxisTableRva,"ScaleEnter preserves native axis table load");
    Check(*steerScale==40 && *pitchScale==40,"pilot uniform FPS look sensitivity equalizes 40/70 to 40/40");
    Check(analogScaled(100,steerScale)==400 && analogScaled(100,pitchScale)==400,"40/70 produces identical yaw and pitch scaled input");
    Check(InvokeByteRead(image+ScaleExitRva)==0x5a,"ScaleExit preserves native byte load");
    Check(*steerScale==40 && *pitchScale==70,"ScaleExit restores player 40/70 slider values");
    *steerScale=70;*pitchScale=40;
    Check(InvokePreservingEbx(image+ScaleEnterRva)==image+AxisTableRva,"ScaleEnter executes for 70/40");
    Check(*steerScale==40 && *pitchScale==40,"pilot uniform FPS look sensitivity equalizes 70/40 to 40/40");
    Check(analogScaled(100,steerScale)==400 && analogScaled(100,pitchScale)==400,"70/40 produces identical yaw and pitch scaled input");
    Check(InvokeByteRead(image+ScaleExitRva)==0x5a,"ScaleExit executes for 70/40");
    Check(*steerScale==70 && *pitchScale==40,"ScaleExit restores player 70/40 slider values");
    *steerScale=50;*pitchScale=50;
    InvokePreservingEbx(image+ScaleEnterRva);
    Check(*steerScale==50 && *pitchScale==50,"equal 50/50 stays 50/50");
    InvokeByteRead(image+ScaleExitRva);
    Check(*steerScale==50 && *pitchScale==50,"equal 50/50 remains 50/50 after exit");
    *reinterpret_cast<unsigned char**>(image+PlayerRva)=other;
    *steerScale=40;*pitchScale=70;
    InvokePreservingEbx(image+ScaleEnterRva);
    Check(*steerScale==40 && *pitchScale==70,"craft/non-pilot keeps independent 40/70 steer and pitch scales");
    InvokeByteRead(image+ScaleExitRva);
    Check(*steerScale==40 && *pitchScale==70,"craft/non-pilot scales stay 40/70 after exit");
    *reinterpret_cast<unsigned char**>(image+PlayerRva)=person;
    *steerScale=40;*pitchScale=70;
    InvokePreservingEbx(image+ScaleEnterRva);
    Check(*steerScale==40 && *pitchScale==40,"mid-loop equalization active before Remove");
    Check(adapter.Remove(),"remove all bridges");
    Check(*steerScale==40 && *pitchScale==70,"removal mid-loop restores player 40/70 scales");
    Check(*output==6400,"removal restores native input units");Check(adapter.Remove(),"repeated removal");
    Check(image[BeforeRva]==0xa1 && !memcmp(image+AfterRva,AfterBytes,5) && !memcmp(image+SimRva,SimBytes,8) &&
        image[ScaleEnterRva]==0xbb && image[ScaleExitRva]==0xa0,"original engine instructions restored");
    Check(Input(image+AxisRva,32767*8,ebp,image+BeforeRva)==32767,"removed adapter restores native cap");
    InvokePreservingEbx(image+ScaleEnterRva);
    Check(*steerScale==40 && *pitchScale==70,"removed adapter restores native unequal scales");
    Check(adapter.Install(module) && adapter.Remove(),"reinstall after mission transition");
    if(measure) {
        // Wave F (T-541): measured response table from the executed production
        // bridge and the captured native lane. Native rate is the pre-fix cap.
        const double nativeRate=step(32767*8,0,person);
        std::vector<unsigned char> baseline(image,image+0x2000000);
        Check(adapter.Install(module),"measurement install against relocated capture");
        int touched=0,changed=0,unexpected=0;
        for(size_t i=0;i<baseline.size();++i) if(baseline[i]!=image[i]) {
            ++changed;
            const bool site=(i>=BeforeRva&&i<BeforeRva+5)||(i>=AfterRva&&i<AfterRva+5)||
                (i>=SimRva&&i<SimRva+8)||(i>=PitchRva&&i<PitchRva+8)||
                (i>=ScaleEnterRva&&i<ScaleEnterRva+5)||(i>=ScaleExitRva&&i<ScaleExitRva+5);
            if(!site)++unexpected;
        }
        if(image[BeforeRva]!=baseline[BeforeRva])++touched;
        if(image[AfterRva]!=baseline[AfterRva])++touched;
        if(image[SimRva]!=baseline[SimRva])++touched;
        if(image[PitchRva]!=baseline[PitchRva])++touched;
        if(image[ScaleEnterRva]!=baseline[ScaleEnterRva])++touched;
        if(image[ScaleExitRva]!=baseline[ScaleExitRva])++touched;
        parameters[6]=parameters[7]=3;
        const double unit=step(64,0,person);
        double lattice=0;
        for(int raw=64;raw<=32767;raw+=64) {
            const double applied=step(raw,0,person),expected=unit*(raw/64);
            const double miss=std::fabs(applied-expected)/expected;if(miss>lattice)lattice=miss;
        }
        const double expanded=step(32767*8,0,person);
        const double repeat=step(32767*8,0,person);
        const double steady=step(32767*8,0,person);
        double wire=0;
        for(int raw=1;raw<=32767;raw+=977) {
            const double applied=step(raw,0,person)/unit;
            const double miss=std::fabs(applied-raw/64.0);if(miss>wire)wire=miss;
        }
        double carry=0,commanded=0;
        for(int i=0;i<128;++i) {
            carry+=step(129,0,person);
            commanded+=unit*(129/64.0);
        }
        const int counts[3]={60,100,144};
        double totals[3]={};
        for(int k=0;k<3;++k) {
            const int total=32767*3;
            for(int i=0;i<counts[k];++i) {
                const int share=total/counts[k]+(i<total%counts[k]?1:0);
                totals[k]+=step(share,0,person);
            }
        }
        const double mean=(totals[0]+totals[1]+totals[2])/3;
        double spread=0;
        for(int k=0;k<3;++k){const double miss=std::fabs(totals[k]-mean)/mean;if(miss>spread)spread=miss;}
        printf("MEASURE: native_rate=%.9f\n",nativeRate);
        printf("MEASURE: expanded_rate=%.9f\n",expanded);
        printf("MEASURE: angular_response_before_deg_s=%.6f\n",nativeRate*180/kPi);
        printf("MEASURE: angular_response_after_deg_s=%.6f\n",expanded*180/kPi);
        printf("MEASURE: angular_response_gain=%.6f\n",expanded/nativeRate);
        printf("MEASURE: first_frame_gain=%.9f\n",repeat/expanded);
        printf("MEASURE: jitter=%.9f\n",std::fabs(steady-repeat));
        printf("MEASURE: latency_frames=%d\n",std::fabs(repeat-expanded)<=1e-9?0:1);
        printf("MEASURE: patched_sites=%d patched_bytes=%d unexpected_bytes=%d\n",touched,changed,unexpected);
        printf("MEASURE: aim_lattice_error=%.12f\n",lattice);
        printf("MEASURE: aim_wire_error_units=%.6f\n",wire);
        printf("MEASURE: aim_carry_residual=%.12f\n",std::fabs(carry-commanded)/unit);
        printf("MEASURE: cadence_60=%.9f\n",totals[0]);
        printf("MEASURE: cadence_100=%.9f\n",totals[1]);
        printf("MEASURE: cadence_144=%.9f\n",totals[2]);
        printf("MEASURE: cadence_spread=%.9f\n",spread);
        Check(adapter.Remove(),"measurement removal");
    }
    VirtualFree(yawCode,0,MEM_RELEASE);VirtualFree(image,0,MEM_RELEASE);
    printf("PASS: %d native pilot flick checks (static capture + executed x86, gameplay unverified).\n",checks);
    return 0;
}
